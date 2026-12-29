/* One ordered intrusive queue, task insertion / bounded CC25 dispatch.
   SSC/PEC at 14/15 remain enabled while CPU priority is temporarily 13.
   Queue walks occur with engine interrupts enabled: hc_dl_revision-checked commit.
   All queue/output ownership is near RAM. Diagnostic history is external. */
#include <reg167.h>
#include <intrins.h>
#include "hctarget.h"
#include "hchal.h"
#include "hcengine.h"
#include "hctrigger.h"
#include "hcsafety.h"
#include "hcsched_dry.h"
#include "hcdeadline711.h"
#include "hcdeadline_state.h"
#include "hcrtmon711.h"

#include "hcatomic.h"
/* THE EXECUTOR FAULT LATCH IS NOT DOWNGRADED HERE (2026-12-14, 018DC,
   me711_runtime_fault_proof C2): a corrupt queue or a grossly late edge
   withdraws the plan - but once the supervisor has latched HC_Q_EXECUTOR
   (held until standstill) a late edge of the broken executor wrote
   WITHDRAWN over it, which the planner's re-arm may clear while turning; the
   supervisor latched it again one tick later and counted a second episode.
   hcdeadline_plan711.c's two writers already keep the latch the same way. */
#if TGT_BOARD_VAG_ME75_DC && !TGT_BOARD_VAG_ME75_BFB
#define DL_WITHDRAW() do { if (hc_dl_inhibit != HC_Q_EXECUTOR) hc_dl_inhibit = HC_Q_WITHDRAWN; } while (0)
#else
#define DL_WITHDRAW() (hc_dl_inhibit = HC_Q_WITHDRAWN)
#endif
/* A PENDING WAKE IS KEPT ONLY WITH THE WHOLE CONTROL BYTE RIGHT (2026-12-14,
   018DC, me711_runtime_fault_proof C2): it tested IE/IR alone, so a
   corrupted CC25 PRIORITY - which hc_deadline_health() flags - was never
   rewritten by the re-arm of hc_deadline_cancel(); the next start latched
   the executor fault again. Same instruction count. */
#if TGT_BOARD_VAG_ME75_DC && !TGT_BOARD_VAG_ME75_BFB
#define DL_IC_KEEPS ((CC25IC & 0xFFu) == HC_IC(TGT_ILVL_DEADLINE, TGT_GLVL_DEADLINE))
#else
#define DL_IC_KEEPS ((CC25IC & 0xC0u) == 0x40u)
#endif
#define LOCK(p)   HC_ATOMIC_ENTER(p)       /* the one convention, hcatomic.h */
#define UNLOCK(p) HC_ATOMIC_EXIT(p)
#define INC(x) do { if ((x) != 0xFFFFu) (x)++; } while (0)
#define D HC_DL_DIAG
#define FUEL_CUTS ENG_CUT_ALL

volatile unsigned long hc_dl_q_time[HC_DL_N];
volatile unsigned int hc_dl_q_id[HC_DL_N];
volatile unsigned char hc_dl_q_type[HC_DL_N], hc_dl_q_mask[HC_DL_N], hc_dl_q_next[HC_DL_N];
volatile unsigned char hc_dl_q_head;
volatile unsigned int hc_dl_revision;
unsigned int hc_dl_token, hc_dl_owner[16];
unsigned char hc_dl_reserved_ign, hc_dl_reserved_inj, hc_dl_on_ign, hc_dl_on_inj;
/* coils CC25 switched ON since the supervisor's last output scan: a new
   dwell restarts that coil's ON age however short its OFF was (hcrtmon711.c) */
unsigned char hc_rt_ign_fresh;
/* each class's routed lanes and their port bits, [0] coils [1] injectors:
   resolved with the route table (hchal_me711.c, engine stopped) so the
   every-lane edge needs no per-lane look at ILVL 13 */
unsigned char hc_dl_route_lanes[2], hc_dl_route_phys[2];
unsigned long hc_dl_clock_ticks;
unsigned int hc_dl_clock_last;
volatile unsigned int hc_dl_generation;
volatile unsigned char hc_dl_count;
volatile unsigned char hc_dl_inhibit;
/* Quiesce: the hc_dl_stale_n entries queued when the
   planner lost integrity carry tokens up to hc_dl_stale_id; dispatch refuses
   their ON edges and executes their OFF and backstop edges. Everything
   published after it - the new generation - is admitted at once. The token
   compare is only consulted while such entries exist (<= HC_DL_MAX_AHEAD),
   so the 16-bit token cannot lap it. */
unsigned int hc_dl_stale_id;
unsigned char hc_dl_stale_n;
volatile unsigned int hc_dl_beat;
/* Completed slots stay allocated until their history is consumed. Reusing
   the queue payload avoids a second event buffer and preserves FIFO history. */
unsigned char hc_dl_done_head, hc_dl_done_tail;
volatile unsigned char hc_dl_corrupt;
unsigned char hc_dl_done_channel, hc_dl_cooldown_channel;
#define done_channel hc_dl_done_channel
#define cooldown_channel hc_dl_cooldown_channel
typedef char dl_diag_fits[(sizeof(hc_dl_diag_t) <= TGT_RAM_DEADLINE_LIMIT) ? 1 : -1];

/* Called only under LOCK; a compare checkpoint runs even with an empty queue.
   Therefore a paused main loop cannot lose the capture-clock wrap epoch. */
static unsigned long now_ticks(void)
{
    unsigned int t = T1;
    hc_dl_clock_ticks += (unsigned int)(t - hc_dl_clock_last);
    hc_dl_clock_last = t;
    return hc_dl_clock_ticks;
}

unsigned long hc_deadline_capture_time(void)
{
    unsigned int ps;
    unsigned long n;
    LOCK(ps); n = now_ticks(); UNLOCK(ps);
    return n;
}

#if TGT_HWCMP_IGN
/* A hardware-capable coil ON the executor reached late (a long history unit
   ahead of it - bench analyser 2026-11-27: 126..207 ticks late, 1..11 % of the
   dwells at 4000 rpm) is STARTED LATE, not refused: a dwell 300 us short still
   sparks, a refused one loses the whole spark. Software edges keep 125. */
#define HC_DL_HW_LATE 300uL
#endif
#if TGT_HWCMP_IGN
/* a coil edge the hardware compare can take: every routed coil lane is a
   CAPCOM1 pin (CC0..CC6) - a coil on cavity 7 (CC7) keeps the whole class
   on the software path */
#if !(TGT_IGN_P2_MASK & ~TGT_HWCMP_IGN_LANES & 0x00FFu)
/* every coil pin this board can route is a lane (the 018DC: P2.0..P2.3 =
   CC0..CC3) - no route read per unit (2026-12-14, CC25 CPU) */
#define HW_NODE(t) ((unsigned char)((t)-HC_DL_DWELL) <= (unsigned char)(HC_DL_SPARK-HC_DL_DWELL))
#else
#define HW_NODE(t) (((t)==HC_DL_DWELL || (t)==HC_DL_SPARK)                     && !(hc_dl_route_phys[0] & (0x00FFu ^ TGT_HWCMP_IGN_LANES)))
#endif
#endif

#if TGT_HWCMP_IGN && TGT_DL_ON_LATE < HC_DL_HW_LATE
/* the hardware compare only RAISES the board's limit, for its coils (every
   coil of such a board is a lane, TGT_HWCMP_IGN_LANES). 2026-12-14: this was
   "HW_LATE for a dwell, 125 for the rest" - on the 018DC (TGT_DL_ON_LATE 750,
   a late injection starts late, never lost) it refused every OPEN 125 ticks
   late (me711_deadline_proof "an OPEN late within the limit") */
#define HC_DL_ON_LATE(t) ((t)==HC_DL_DWELL?HC_DL_HW_LATE:TGT_DL_ON_LATE)
#else
#define HC_DL_ON_LATE(t) TGT_DL_ON_LATE
#endif
/* history keeps running while the head is further away than this */
#define HC_DL_HIST_MARGIN ((unsigned int)US_TO_TICKS(60u))

static void arm_next(void)
{
    unsigned long n = now_ticks();
    long left = (hc_dl_q_head >= HC_DL_N) ? HC_DL_CHECKPOINT
                                      : (long)(hc_dl_q_time[hc_dl_q_head] - n);
    unsigned int delay;
#if TGT_HWCMP_IGN
    /* a coil head: wake HC_DL_HW_LEAD ahead to arm it; one already inside
       HC_DL_HW_MIN waits for its own tick (software) - never a wake that
       finds it neither armable nor due */
    if (hc_dl_q_head < HC_DL_N && HW_NODE(hc_dl_q_type[hc_dl_q_head] & 15u)
        && left > (long)HC_DL_HW_MIN)
        left = (left > (long)HC_DL_HW_LEAD) ? left - (long)HC_DL_HW_LEAD : 0L;
    /* armed lanes are verified at the next entry or by the 1 ms supervisor:
       no wake of their own (a verify wake per edge doubled CC25's CPU) */
#endif
    if (left > HC_DL_CHECKPOINT) delay = HC_DL_CHECKPOINT;
    else if (left <= HC_DL_GUARD) delay = HC_DL_GUARD;
    else delay = (unsigned int)left;
    /* NEVER POSTPONE A PENDING WAKE (car 2026-12-07, 018DC no-start). Every
       queue insert calls this; rewriting CC25 = T7 + 12.8 ms on each one, with
       the head far ahead (cranking) and inserts every few teeth, kept CC25
       from firing: no heartbeat for 20 ms, EXEC_DEAD, the crank inhibited.
       A compare that is enabled, not yet requested, still ahead and not
       later than the new one stays. Under LOCK; if T7 reaches it meanwhile
       the hardware raises the request with IE set. */
    if (!hc_dl_corrupt && hc_dl_done_head == HC_DL_NONE && left > (long)HC_DL_GUARD
        && DL_IC_KEEPS && (CCM6 & 0x00F0u) == 0x0040u
        && (int)(CC25 - T7) > 0
        && (int)((unsigned int)(T7 + delay) - CC25) >= 0)
        return;
    CC25IE = 0;
    CC25IR = 0;
    CC25 = (unsigned int)(T7 + delay);
    D.compare_tick = CC25;
    CC25IC = HC_IC(TGT_ILVL_DEADLINE, TGT_GLVL_DEADLINE);
    /* Timer may pass CC25 while it is programmed, or head was already due.
       Request software service instead of waiting an entire timer wrap. */
    /* pending history asks for the level at once - not with the head
       inside HC_DL_HIST_MARGIN: history waits for that edge (dispatch) */
    if (!hc_dl_corrupt && ((hc_dl_done_head != HC_DL_NONE && left > (long)HC_DL_HIST_MARGIN)
        || left <= HC_DL_GUARD
        || (int)(CC25 - T7) <= 0)) CC25IR = 1;
}

/* hc_deadline_bench_port_f(): moved to hcdeadline_plan711.c (FCODE, 2026-12-06 -
   NCODE kept its reserve for the K-line updater); bench outputs only. */

/* Immediate release is the cold abort path. Sync loss and planner overload
   quiesce: committed releases retain their deadlines. */

/* See hcdeadline711.h. Constant time at ILVL 13: no queue walk, no port
   write. The generation step makes every publication planned before it STALE
   and tells the planner to discard its own state at its next tooth. */
void hc_deadline_quiesce(unsigned char reason)
{
    unsigned int ps;
    unsigned char b;
    LOCK(ps);
    if (hc_dl_generation != 0xFFFFu) hc_dl_generation++;
    hc_dl_revision++;
    HC_RT_INC(quiesce_n);
    HC_RT.quiesce_last = reason;
    /* Every entry queued now is stale; an executor fault (the runtime
       supervisor's hc_dl_inhibit) is a separate, latched matter. */
    hc_dl_stale_id = hc_dl_token;
    hc_dl_stale_n = hc_dl_count;
    /* A channel that is not physically ON gives up its reservation and its
       owner ticket: its queued ON will be refused, its stale OFF then owns
       nothing, and the new generation may claim it at once. A channel that
       IS on keeps both, so its committed spark / close executes. */
    hc_dl_reserved_ign &= hc_dl_on_ign;
    hc_dl_reserved_inj &= hc_dl_on_inj;
    for (b = 0u; b < 8u; b++) {
        if (!(hc_dl_on_ign & (unsigned char)(1u << b))) hc_dl_owner[b] = 0u;
        hc_dl_owner[8u+b]=(hc_dl_on_inj&(1u<<b))?hc_dl_active_inj[b]:0u;
    }
    UNLOCK(ps);
}

/* One history unit: counters, one injector channel, or one cooldown check.
   No unit contains a per-output width loop or a long division helper. */
static void bookkeeping(void)
{
    unsigned char i=hc_dl_done_head,type,actual,b,bits;
    unsigned long n,width;
    if(i==HC_DL_NONE) {
        b=cooldown_channel;cooldown_channel=(unsigned char)((b+1u)&7u);
        if((D.cooldown&(1u<<b)) && (long)(hc_deadline_capture_time()-D.inj[b].legal_time)>=0) {
            D.inj[b].flags&=(unsigned int)~8u;D.cooldown&=(unsigned int)~(1u<<b);
        }
        return;
    }
    type=(unsigned char)(hc_dl_q_type[i]&15u);actual=hc_dl_q_mask[i];
    n=hc_dl_q_time[i];
    if((hc_dl_q_type[i]&0xf0u)==0xd0u) {
        D.command_tick=(unsigned int)n;
        if(actual) {
            if(type<=4u) INC(D.executed[type-1u]);
            INC(dry_sched_executed);
        } else INC(D.suppressed);
        if(type==HC_DL_MAXDWELL && actual) {
            hc_ign_ovd_latch|=(unsigned char)(actual&D.ovd_two);
            D.ovd_two|=(unsigned char)(actual&D.ovd_one);D.ovd_one|=actual;
            INC(dry_sched_overdwell);D.reason=HC_DL_OVERDWELL;
        } else if(type==HC_DL_SPARK && actual) {
            D.ovd_one&=(unsigned char)~actual;D.ovd_two&=(unsigned char)~actual;
        }
        hc_dl_q_type[i]=(unsigned char)(0xe0u|type);done_channel=0u;
        if((type==HC_DL_OPEN || type==HC_DL_CLOSE) && actual) return;
    } else {
        /* LANES PER UNIT. 2026-10-24: every lane of the node in one unit (a
           six-injector batch edge was seven units, one division each).
           AT MOST TWO LANES PER UNIT (2026-10-25): a four-injector CLOSE
           in one unit, after its own edge, held a CC25 entry over its
           160 us slice (me711_executor_slice_proof); one lane per unit cost
           a division each. The lanes left stay on the node for the next
           unit. ponytail: the width is taken from the unit's first lane -
           lanes of one CLOSE opened together (one OPEN node); if two with
           different ON times ever share a CLOSE, a later lane's DELIVERED
           width (telemetry only, hc_deadline_publish_diag) is the first's. */
        unsigned char k=0u;
        for(b=0u,bits=actual;bits;b++,bits>>=1) if(bits&1u) {
            if(k==2u) { hc_dl_q_mask[i]=(unsigned char)(actual&(unsigned char)(0xFFu<<b)); return; }
            k++;
            if(type==HC_DL_OPEN) {
                D.inj[b].token=hc_dl_q_id[i];D.inj[b].on_stamp=(unsigned int)n;
                D.inj[b].on_time=n;D.inj[b].flags|=1u;
            } else {
                if(k==1u) width=hc_deadline_ticks_us_f(n-D.inj[b].on_time);
                HC_DL_WIDTH.delivered[b]=width;
                D.inj[b].delivered_us=width>65535uL?65535u:(unsigned int)width;
                D.inj[b].flags=(unsigned int)((D.inj[b].flags&~1u)|8u);
                D.cooldown|=(unsigned int)(1u<<b);
                D.inj[b].next_legal=(unsigned int)(n+HC_DL_OFF_TICKS);
                D.inj[b].legal_time=n+HC_DL_OFF_TICKS;
            }
        }
        hc_dl_q_mask[i]=0u;
    }
    hc_dl_done_head=hc_dl_q_next[i];hc_dl_q_type[i]=0u;
}


void hc_deadline_dispatch(void)
{
    unsigned int ps,id,late,elapsed;
    unsigned long n,command;
    unsigned char total=0u,worked=0u,i,tag,next,type,mask,actual,b,index,bits,c,route,allowed,physical,released,stale;
    /* The head already validated in THIS entry (2026-10-24). Nothing below
       CC25's level can run inside an entry and nothing above it moves the
       head (the crank ISR's quiesce changes the generation, not the list),
       so a head that was not due is the same node, with the same type/tag/
       next, on the next unit: validating it again was ~36 instructions per
       history unit, three units per edge. */
    /* The sentinel is HC_DL_NONE, never a node value (2026-10-28): it was
       254, so a head corrupted to exactly 254 matched it, skipped the
       validation and was dispatched as a node - the executor never flagged
       it (me711_runtime_fault_proof Q1 writes 254). An empty head (NONE)
       needs no validation, so nothing can collide with it. */
    unsigned char checked=HC_DL_NONE;
#if TGT_HWCMP_IGN
    unsigned char hw_now=0u;   /* this edge is being armed early (hctarget.h TGT_HWCMP_IGN) */
#endif
    unsigned int *owner;
    hc_dl_beat++;
    /* Drain due heads before history. After one history unit, check again.
       At most four units (each an edge or one history unit) per entry; pending history or
       another due head requests immediate continuation at the same level.
       Each edge has its own lock; crank/cam can preempt between edges. */
    if((CC25IC&0x7fu)!=HC_IC(TGT_ILVL_DEADLINE,TGT_GLVL_DEADLINE)
        || (CCM6&0x00f0u)!=0x0040u) hc_dl_corrupt=1u;
#if TGT_HWCMP_IGN
    /* armed coil lanes past their tick: once per entry, and only in an
       entry with no history to run - the long history entries must not grow
       (slice budget 160 us); entries are frequent, a lane waits briefly */
    if(hc_dl_done_head==HC_DL_NONE && hc_hw_off_pend) { LOCK(ps); hc_hal_ign_hw_service(); UNLOCK(ps); }
#endif
    while(total<4u) {
        i=hc_dl_q_head;
        /* Only this executor changes the head above planner priority. */
        if(hc_dl_corrupt || (i!=checked && i!=HC_DL_NONE && (i>=HC_DL_N || !hc_dl_count
            || !(type=(unsigned char)((tag=hc_dl_q_type[i])&15u)) || type>HC_DL_BENCH_INJ_P8
            || (tag>=0x90u && tag<0xf0u)
            || ((next=hc_dl_q_next[i])!=HC_DL_NONE && next>=HC_DL_N)))) {
            if(!hc_dl_corrupt) hc_dl_corrupt=1u;
            DL_WITHDRAW();break;
        }
        LOCK(ps);
        n=now_ticks();
        if(i==HC_DL_NONE || (long)(command=n-hc_dl_q_time[i])<0) {
#if TGT_HWCMP_IGN
          /* NOT DUE - unless a coil edge to arm early (one clock test per
             unit, 2026-12-14: a second test and two long compares were ~11 %
             of this function). Only as an entry's FIRST unit: an early coil
             behind an injector close made one entry 168.5 us (budget 160,
             me711_executor_slice_proof); otherwise arm_next() requests this
             level again at once. The window is ONE unsigned compare. */
          if(i==HC_DL_NONE || total || !HW_NODE(type)
             || (unsigned long)(0uL-command-HC_DL_HW_MIN)>(unsigned long)(HC_DL_HW_LEAD-HC_DL_HW_MIN)) {
#endif
            UNLOCK(ps);
            checked=i;      /* not taken: the same node on the next unit */
            if(worked && hc_dl_done_head==HC_DL_NONE) break;
            /* HISTORY NEVER STARTS NEXT TO AN EDGE (2026-12-14): the first
               unit used to run whatever the head - one 151-instruction unit
               begun 4 ticks before an injector close made it and the coil
               2 ticks behind it late (180 us, the layout-dependent late edge
               of me711_runtime_stress). A head inside the margin goes first;
               arm_next() then wakes at its tick, not at once. */
            if(i!=HC_DL_NONE && (long)command>=-(long)HC_DL_HIST_MARGIN) break;
            /* History units back to back while the head is not near
               (2026-10-24): each unit used to re-take the lock, extend the
               clock and re-test the head - about four passes per edge. The
               16-bit look is conservative: a head that is near, overdue or
               beyond half the timer goes back through the full test, and
               arm_next() requests this level again for a head that is due. */
            do { bookkeeping();worked=1u;total++; }
            while(total<4u && hc_dl_done_head!=HC_DL_NONE
                  && (i==HC_DL_NONE || (int)((unsigned int)hc_dl_q_time[i]
                      -(unsigned int)T1)>(int)HC_DL_HIST_MARGIN));
            /* history done: leave - unless the head fell due meanwhile (it
               cost a whole new entry, ~90 instructions of lateness) */
            if(hc_dl_done_head==HC_DL_NONE && (i==HC_DL_NONE
                || (int)((unsigned int)hc_dl_q_time[i]-(unsigned int)T1)>0)) break;
            continue;
#if TGT_HWCMP_IGN
          }
          hw_now=1u;command=0uL;          /* armed early: not late by definition */
#endif
        }
        b=(unsigned char)(tag>>4);
        mask=hc_dl_q_mask[i];id=hc_dl_q_id[i];
        /* Invalidate planner walks for a queue mutation, not an empty
           heartbeat or history-only continuation. */
        hc_dl_revision++;
        hc_dl_q_head=next;
        hc_dl_count--;
        stale=(unsigned char)(hc_dl_stale_n && (int)(id-hc_dl_stale_id)<=0);
        if(stale) hc_dl_stale_n--;
        if(type>=HC_DL_BENCH_IGN) {
            if(D.bench_type==type && D.bench_token==id) {
                hc_deadline_bench_port_f(type,D.bench_mask,0u);
                D.command_tick=T7;D.bench_type=0u;D.bench_done=1u;
            }
            hc_dl_q_type[i]=0u;
            UNLOCK(ps);
            total++;
            continue;
        }
        c=(unsigned char)(type==HC_DL_MAXDWELL?1u:type-1u);
        index=(unsigned char)(c&2u?8u:0u);
        owner=c==3u?hc_dl_active_inj:&hc_dl_owner[index];
        allowed=255u;
        if(!(c&1u)) {
            /* 125 ticks = 4000 CPU clocks (100 us at 40 MHz, 167 us at 24 MHz): the
               executor's own latency, so a CPU-time bound, in ticks on purpose */
            if(command>HC_DL_ON_LATE(type) || (trg_state<TRG_SYNC_CRANK && !hc_prime_on)
                || hc_dl_inhibit || stale
                || (eng_fuelcut&ENG_CUT_LIMP) || (type==HC_DL_OPEN && (eng_fuelcut&FUEL_CUTS))) allowed=0u;
            else if(!index) allowed=(unsigned char)~hc_ign_ovd_latch;
            if(c==2u) allowed&=(unsigned char)~hc_dl_on_inj;
        } else allowed=index?hc_dl_on_inj:hc_dl_on_ign;
        actual=physical=released=0u;
        /* Complete routing was sealed by the task, every ticket still checked. */
        if(b && b<=8u) {
            b--;
            if(id && owner[b]==id) {
                if(c&1u) { owner[b]=0u;if(!index || hc_dl_owner[index+b]==id) released=mask; }
                else released=mask;
                route=hc_hal_actuator_route[index+b];
                if((allowed&mask) && route) { actual=mask;physical=route; }
            }
        } else if(b==15u && id
            && owner[0]==id && owner[1]==id
            && owner[2]==id && owner[3]==id
            && owner[4]==id && owner[5]==id
            && owner[6]==id && owner[7]==id
            /* every ROUTED lane allowed, or none (2026-10-24): a CLOSE's
               allowed set is the lanes that are ON - six on the 2.7T - and a
               refused OPEN's is empty, so "== 255" sent those batch edges
               through the per-lane loop, ~750 instructions at ILVL 13 */
            && (route=hc_dl_route_lanes[index?1u:0u],
                ((allowed&route)==route || !(allowed&route)))) {
            /* the routed lanes are the edge (packed(): every lane) */
            physical=hc_dl_route_phys[index?1u:0u];
            actual=(unsigned char)(allowed&route);
            if(c&1u) {
                owner[0]=owner[1]=owner[2]=owner[3]=0u;
                owner[4]=owner[5]=owner[6]=owner[7]=0u;
                if(!index) released=255u;
                else for(b=0u;b<8u;b++) if(hc_dl_owner[8u+b]==id) released|=(unsigned char)(1u<<b);
            } else released=255u;
        } else {
            /* A pointer walk up to the highest set lane (2026-10-25: the
               2026-10-24 lowest-set-bit table cost more per lane on a dense
               mask - four injectors closing together - and that loop runs at
               ILVL 13: the critical section reached 51 us, budget 50,
               me711_executor_slice_proof). A sparse pair (coils 1 + 6) walks
               six cheap steps. */
            b=0u;bits=id?mask:0u;mask=1u;
            for(;bits;owner++,bits>>=1,mask<<=1,b++) if((bits&1u) && *owner==id) {
                if(c&1u) { *owner=0u;if(!index || hc_dl_owner[index+b]==id) released|=mask; }
                else released|=mask;
                route=hc_hal_actuator_route[index+b];
                if((allowed&mask) && route) { actual|=mask;physical|=route; }
            }
        }
        if(actual) {
#if TGT_HWCMP_IGN
            if(hw_now) {
                /* THE ARM TAKES ITS OWN LOCK (2026-12-14): in the dequeue's
                   lock it made one ILVL-13 stretch ~100 us (budget 83,
                   me711_runtime_stress). Between the two only a level above
                   CC25 runs; of those only the crank's quiesce touches this
                   state - it steps the generation, and an ON queued before a
                   quiesce is refused (its rule). An OFF is armed anyway: its
                   lane kept its ticket. `late` is free until after UNLOCK. */
                late=hc_dl_generation;
                UNLOCK(ps);
                LOCK(ps);
                if(!(c&1u) && (late!=hc_dl_generation || hc_dl_inhibit)) actual=0u;
                else actual=(unsigned char)hc_hal_ign_arm(actual,physical,(unsigned char)(!(c&1u)),(unsigned int)hc_dl_q_time[i]);
                total=2u; }   /* + the total++ below: ONE more unit, its own history
                                 (2026-12-14: ending the entry here cost an extra CC25
                                 entry per coil edge, 150 vs 102 at 5000 rpm - the main
                                 loop lost 2.6 % of the CPU, me75_dc_engine_rate) */
            else
#endif
            actual=(unsigned char)hc_hal_deadline_ports((unsigned char)(index?HC_OUT_INJ1:HC_OUT_IGN1),actual,physical,(unsigned char)(!(c&1u)));
        }
#if TGT_HWCMP_IGN
        hw_now=0u;      /* per unit: a refused early arm (stale, cut) left it set and the NEXT edge - already due - was armed behind T1 */
#endif
        elapsed=(unsigned int)(T1-(unsigned int)n);
        n+=elapsed;command+=elapsed;
        if(c==0u) { hc_dl_on_ign|=actual; hc_rt_ign_fresh|=actual; }
        else if(c==2u) {
            /* released: every lane this OPEN owned. A lane refused here (late,
               cut, inhibited) while OFF still adopts this ticket as a pulse of
               zero width, so its own CLOSE releases the reservation; otherwise
               that CLOSE matches no active ticket and the channel stays
               reserved for good. A still-ON lane cannot reach this (its next
               OPEN is published >= 200 us after the owned CLOSE). */
            owner=hc_dl_active_inj;
            for(bits=(unsigned char)(released&~hc_dl_on_inj);bits;bits>>=1,owner++) if(bits&1u) *owner=id;
            hc_dl_on_inj|=actual;
        }
        else if(c==1u) { hc_dl_on_ign&=(unsigned char)~actual;hc_dl_reserved_ign&=(unsigned char)~released; }
        else { hc_dl_on_inj&=(unsigned char)~actual;hc_dl_reserved_inj&=(unsigned char)~released;if(actual) hc_prime_on=0u; }
        UNLOCK(ps);
        /* Fixed-size trace and history-link commit; only this level writes
           the completed FIFO. No width calculation precedes the next edge. */
        late=command>65535uL?65535u:(unsigned int)command;
        /* the lateness statistics at the edge, not from a per-slot copy
           read back by the history (2026-10-24: 48 bytes of near RAM) */
        if(late>D.max_late) D.max_late=late;
        if(late>125u) INC(D.late);   /* 125 ticks = 4000 CPU clocks, see allowed */
        /* grossly late (2.5 ms, in this board's ticks - it was 3125u, the
           1.25 MHz count) = the executor is broken */
        if(late>US_TO_TICKS(2500u)) { hc_dl_corrupt|=2u;DL_WITHDRAW(); }
        hc_dl_q_time[i]=n;hc_dl_q_mask[i]=actual;
        hc_dl_q_type[i]=(unsigned char)(0xd0u|type);hc_dl_q_next[i]=HC_DL_NONE;
        if(hc_dl_done_head==HC_DL_NONE) hc_dl_done_head=i;
        else hc_dl_q_next[hc_dl_done_tail]=i;
        hc_dl_done_tail=i;total++;
        /* A SPARK THAT RELEASED ITS WHOLE TICKET RETIRES ITS BACKSTOP
           (2026-10-28). The MAXDWELL node of the same ticket would find no
           lane owned and do nothing - a whole CC25 entry (~1400 instructions
           at 24 MHz), three a revolution on the 2.7T: ~6 % of the CPU at
           8500 rpm (bench dlSuppressed, stress rig profile). Nothing above
           this level edits the list (the crank ISR steps the generation, not
           the links), so the walk needs no lock; the unlink is one locked
           commit that steps the revision for the planner's walks. Counted
           as the no-op it replaces (suppressed) with the same stale
           accounting. A late, refused or missing spark keeps its backstop. */
        /* bits = the node walked, c = its predecessor, b = nodes walked:
           this edge is done with all three (the CC25 user stack is at its
           budget - new locals spilled 6 B past it) */
        if(type==HC_DL_SPARK && released
#if TGT_PLAN_FAST_RPM
            && !(hc_dl_paired&released)      /* a paired spark has no backstop node */
#endif
            ) {
            bits=hc_dl_q_head;c=HC_DL_NONE;b=0u;
            while(bits<HC_DL_N && b++<6u) {
                if((hc_dl_q_type[bits]&15u)==HC_DL_MAXDWELL && hc_dl_q_id[bits]==id) {
                    if(!(hc_dl_q_mask[bits]&(unsigned char)~released)) {
                        LOCK(ps);
                        if(c==HC_DL_NONE) hc_dl_q_head=hc_dl_q_next[bits];
                        else hc_dl_q_next[c]=hc_dl_q_next[bits];
                        hc_dl_q_type[bits]=0u;hc_dl_count--;hc_dl_revision++;
                        if(hc_dl_stale_n && (int)(id-hc_dl_stale_id)<=0) hc_dl_stale_n--;
                        INC(D.suppressed);
                        UNLOCK(ps);
                    }
                    break;
                }
                c=bits;bits=hc_dl_q_next[bits];
            }
        }
    }
    dry_sched_queued=hc_dl_count;
    if(!hc_dl_count) hc_dl_stale_n=0u;
    dry_sched_max_latency=D.max_late;dry_sched_late=D.late;
    LOCK(ps);arm_next();UNLOCK(ps);
}

void hc_cc25_isr(void) interrupt TGT_TRAP_CC25INT using DLBANK
{
    hc_deadline_dispatch();
}

unsigned long far hc_deadline_now_f(void) { return now_ticks(); }
void far hc_deadline_arm_f(void) { arm_next(); }
#if TGT_HWCMP_IGN
/* the 1 ms supervisor (far code) corrects a coil lane whose OFF toggle did not happen */
void far hc_hal_ign_hw_service_f(void) { hc_hal_ign_hw_service(); }
#endif


