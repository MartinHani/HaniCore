#!/usr/bin/env python3
r"""me711_pair_commit_proof.py - a coil's charge and its spark are ONE commit.

    set HANICORE_BOARD=vag_me75_dc
    py tests\firmware\engine\me711_pair_commit_proof.py

THE DEFECT (018DC, simulator 2026-12-13, 7000 rpm with pedal steps): about one
spark in 350 was fired by the coil's MAXDWELL backstop. The dwell start was
published with a backstop and the spark on a LATER planner walk; when the
planner starved between the two, the coil was already charging with no spark
queued. Above TGT_PLAN_FAST_RPM (hctarget.h) hc_plan_fast_f() now puts the
dwell and its own spark into the queue together (Bosch FR ME7 AZUE 5.60: a
spark angle calculated after the dwell started is not used for that ignition).

The linked image, function-call rig, executor and planner as interrupts run
them. Every case runs in the direct walk AND, at 3000 rpm, in the ordered one:
the ordered walk is the negative control inside the image (N1..N2).

  P1  above the threshold every queued dwell ends in its own SPARK node, under
      one ticket, exactly the dwell time later, and no MAXDWELL node exists
  N1  below it every queued dwell still has its MAXDWELL backstop
  P2  the planner held off after the commit (and the position withdrawn while
      the coil charges): the coil fires at its planned time, no overdwell
  N2  at 3000 rpm dwells do stand in the queue without a spark
  P3  the spark lands on the commanded advance (+/- 0.3 deg at steady speed)
  P4  a 20 deg timing drop after the commit changes neither that spark nor its
      dwell; a later one uses the new angle
  P5  knock retard of one cylinder moves that cylinder's spark only
  P6  no cam, sequential page: coil and 360-degree partner share one pair
  P7  a crank-sync quiesce while a paired coil charges: the spark still fires
      at its time and no queued dwell starts after it

THE LATE START (hc_plan_fast_f: less than a whole dwell left - a charge at
least half as long, the spark on its angle, Bosch CW_AZUE bit 0 = 1) is not
reached by this rig: a planner held long enough overflows the capture ring
and quiesces, and an advance step is too small. The car-page simulation
reaches it (evidence WORK_20261213_DC_PAIR st_q7_6400: catch-ups 3, no
overdwell; the image without it: one overdwell in the same steps).
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import me711_trigger_test as PT                 # noqa: E402
import me711_trigger_scheduler_proof as V       # noqa: E402
import me711_heartbeat_gap_proof as HB          # noqa: E402

DWELL, SPARK, OPEN, CLOSE, MAXD = 1, 2, 3, 4, 5
DWELL_X100 = 270
DW_TICKS = DWELL_X100 * HB.TPMS // 1000
ADV = 250
TDC = [0, 540, 180, 360]             # V.Rig's describe_engine()
FAILS = 0


def check(name, ok, detail=""):
    global FAILS
    FAILS += 0 if ok else 1
    print("  [%s] %-66s %s" % ("PASS" if ok else "FAIL", name, detail), flush=True)


def r32(m, a):
    return m.r16(a) | (m.r16(a + 2) << 16)


class Rig(V.Rig):
    def __init__(self, rpm, cam=True, seq=True):
        super().__init__(PT, sync_mode=2 if cam else 1, cam_level=cam, phase_x=360)
        h = V.gen_h()
        u = 0x380000 + 12
        self.x.m.w8(u + V.uoff("CFG_U_INJ_STRATEGY", h), 2 if seq else 0)
        self.x.m.w8(u + V.uoff("CFG_U_IGN_STRATEGY", h), 2 if seq else 1)
        self.x.call("trg_init")
        self.x.call("trg_test_geometry")
        self.p = round(HB.TPMS * 100 / rpm)        # TPMS: ticks per ms x 10
        self.adv = ADV
        self.ret = {}
        self.hold = False
        self.nodes = {}              # (id, type) -> (time, mask)
        self.alone = set()           # tickets seen with a dwell and no spark queued
        self.deg = []                # (extended T1, physical angle)

    def model(self):
        m = self.x.m
        for n, v in (("eng_adv_x10", self.adv), ("eng_dwell_x100", DWELL_X100),
                     ("eng_ti_base_us", 4000), ("eng_deadtime_us", 0), ("eng_fuelcut", 0)):
            m.w16(PT.sym(n) & 0xFFFF, v)
        for n in ("hc_ignition_allowed", "hc_injection_allowed"):
            m.w16(PT.sym(n) & 0xFFFF, 1)
        m.w16(PT.sym("hc_cfg_validation") & 0xFFFF, 0)

    def plan(self):
        if not self.hold:           # held: the request stays pending, as on the CPU
            super().plan()
        self.scan()

    def clk(self):
        m = self.x.m
        t = r32(m, PT.sym("hc_dl_clock_ticks") & 0xFFFF)
        return t + ((self.t - m.r16(PT.sym("hc_dl_clock_last") & 0xFFFF)) & 0xFFFF)

    def queue(self):
        m = self.x.m
        s = lambda n: PT.sym(n) & 0xFFFF            # noqa: E731
        i, out, g = m.r8(s("hc_dl_q_head")), [], 0
        while i != 255 and g < 64:
            out.append((m.r8(s("hc_dl_q_type") + i) & 15, m.r8(s("hc_dl_q_mask") + i),
                        m.r16(s("hc_dl_q_id") + 2 * i), r32(m, s("hc_dl_q_time") + 4 * i)))
            i, g = m.r8(s("hc_dl_q_next") + i), g + 1
        return out

    def scan(self):
        q = self.queue()
        for t, mask, i, when in q:
            self.nodes[(i, t)] = (when, mask)
        sp = {i for t, _m, i, _w in q if t == SPARK}
        self.alone |= {i for t, _m, i, _w in q if t == DWELL and i not in sp}

    def edge(self):
        self.deg.append((self.clk(), self.c))
        del self.deg[:-200]
        super().edge()

    def angle(self, when):
        """engine cycle angle of an executor time, from the teeth around it"""
        per = self.p
        t0, c0 = min(self.deg, key=lambda a: abs(a[0] - when))
        return (c0 - V.TDC_PHYS + (when - t0) * 6.0 / per) % 720

    def u(self, n):
        return self.x.m.r16(PT.sym(n) & 0xFFFF)

    def pairs(self):
        """tickets that had a dwell: {id: {type: (time, mask)}}"""
        out = {}
        for (i, t), v in self.nodes.items():
            out.setdefault(i, {})[t] = v
        return {i: d for i, d in out.items() if DWELL in d}


def spark_errors(r, d, adv):
    """signed error (deg) of each spark against the nearest TDC - adv"""
    out = []
    for p in d.values():
        if SPARK not in p:
            continue
        a = r.angle(p[SPARK][0])
        out.append((min((((a - (t - adv / 10.0) + 180) % 360) - 180 for t in (0, 180)), key=abs),
                    p[SPARK][1]))
    return out


def settled(rpm, **kw):
    r = Rig(rpm, **kw)
    r.start(8)
    r.nodes.clear()
    r.alone.clear()
    return r


def starve(rpm):
    """a dwell queued, then no planner run until its coil is done"""
    r = settled(rpm)
    while not any(n[0] == DWELL for n in r.queue()):
        r.tooth() if r.c % 360 != 342 else r.to_gap()
    tk = [n[2] for n in r.queue() if n[0] == DWELL][0]
    r.nodes.clear()
    r.scan()
    o0, r.hold, on = r.u("dry_sched_overdwell"), True, 0
    while r.clk() < r.nodes[(tk, SPARK)][0] + 3 * r.p:
        r.tooth() if r.c % 360 != 342 else r.to_gap()
        on |= r.x.m.r8(PT.sym("hc_dl_on_ign") & 0xFFFF)
        if on:                      # charging: integrity lost as well
            r.x.call("hc_deadline_quiesce", 1)
    return r.u("dry_sched_overdwell") - o0, on, r.x.m.r8(PT.sym("hc_dl_on_ign") & 0xFFFF)


def main():
    import me711_image as PI
    print("=== paired dwell + spark commit - %s ===" % PI.STEM)
    if "hc_dl_paired" not in PT.MAP:
        print("SKIP: this board's TGT_PLAN_FAST_RPM is 0 (no direct walk in the image)")
        return 0

    r = settled(6500)
    check("the rig reached full cycle sync", r.u16("trg_state") >= 4, "state %d" % r.u16("trg_state"))
    for _ in range(4):
        r.rev()
    d = r.pairs()
    ok = len(d) >= 7 and all(SPARK in p and MAXD not in p and p[SPARK][0] - p[DWELL][0] == DW_TICKS
                             and p[SPARK][1] == p[DWELL][1] for p in d.values())
    check("P1 6500 rpm: every dwell is queued with its own spark, no backstop", ok,
          "%d charges, spark-dwell %s ticks (dwell %d)" % (
              len(d), sorted({p[SPARK][0] - p[DWELL][0] for p in d.values() if SPARK in p}), DW_TICKS))
    e = spark_errors(r, d, ADV)
    check("P3 the sparks land on the commanded advance", len(e) >= 7 and all(abs(x) <= 0.3 for x, _m in e),
          "error %.2f..%.2f deg" % (min(x for x, _ in e), max(x for x, _ in e)))
    check("P1 ... no dwell is ever queued without its spark, nothing overdwelled",
          not r.alone and r.u("dry_sched_overdwell") == 0)

    r = settled(3000)
    for _ in range(4):
        r.rev()
    d = r.pairs()
    check("N1 3000 rpm: the ordered walk keeps the MAXDWELL backstop",
          len(d) >= 7 and all(MAXD in p for p in d.values()), "%d charges" % len(d))

    check("N2 ... and dwells stand in the queue with no spark of their own", len(r.alone) >= 4,
          "%d of %d (the hole a starved planner falls into)" % (len(r.alone), len(d)))
    n, on, left = starve(6500)
    check("P2 planner gone after the commit: charged, fired on time, no overdwell",
          n == 0 and on and not left, "overdwell +%d, charged 0x%02X, left on 0x%02X" % (n, on, left))

    r = settled(6500)
    while True:
        r.tooth() if r.c % 360 != 342 else r.to_gap()
        dw = [q for q in r.queue() if q[0] == DWELL]
        if dw:
            break
    tk = dw[0][2]
    was = r.nodes[(tk, SPARK)]
    r.adv = ADV - 200
    for _ in range(4):
        r.rev() if r.c % 360 == 0 else r.to_gap()
    late = {i: p for i, p in r.pairs().items() if p[DWELL][0] > was[0] + 40 * r.p}
    e = spark_errors(r, late, ADV - 200)
    check("P4 a 20 deg drop after the commit: that spark stays, later ones move",
          r.nodes[(tk, SPARK)] == was and late and all(abs(x) <= 0.3 for x, _m in e)
          and r.u("dry_sched_overdwell") == 0, "%d later sparks, worst %.2f deg" % (
              len(e), max((abs(x) for x, _ in e), default=99)))

    r = settled(6500)
    r.x.m.w8(0x380000 + 0x1A00 + 2, 60)     # HC_KN711.slot_ret[2] (TGT_RAM_KNOCK)
    r.nodes.clear()
    for _ in range(4):
        r.rev()
    e = spark_errors(r, {i: p for i, p in r.pairs().items()}, ADV)
    two = [x for x, m in e if m == 2]
    oth = [x for x, m in e if m != 2]
    check("P5 6 deg of knock retard on cylinder 2 moves only its spark",
          two and oth and all(5.7 <= x <= 6.3 for x in two) and all(abs(x) <= .3 for x in oth),
          "cyl 2 %s, others %s" % ([round(x, 2) for x in two], [round(x, 2) for x in oth]))

    r = settled(6500, cam=False)
    for _ in range(4):
        r.rev()
    d = r.pairs()
    e = spark_errors(r, d, ADV)
    check("P6 no cam: coil and 360-degree partner are one pair",
          r.u16("trg_state") == 3 and len(d) >= 7
          and all(bin(p[DWELL][1]).count("1") == 2 and SPARK in p and MAXD not in p for p in d.values())
          and all(abs(x) <= .3 for x, _m in e), "%d charges, masks %s" % (
              len(d), sorted({p[DWELL][1] for p in d.values()})))

    r = settled(6500)
    while not r.x.m.r8(PT.sym("hc_dl_on_ign") & 0xFFFF):
        r.tooth() if r.c % 360 != 342 else r.to_gap()
    r.hold = True
    r.x.call("hc_deadline_quiesce", 1)
    ex0 = r.u("dry_sched_overdwell")
    i0 = len(r.log)
    for _ in range(2 * DW_TICKS // r.p):
        r.tooth() if r.c % 360 != 342 else r.to_gap()
    masks = [g for _c, g, _e, _p in r.log[i0:]]
    ons = sum(1 for a, b in zip(masks, masks[1:]) if b & ~a)
    check("P7 quiesced while charging: the committed spark fires, nothing new starts",
          masks[-1] == 0 and ons == 0 and r.u("dry_sched_overdwell") == ex0,
          "last mask 0x%02X, new charges %d" % (masks[-1], ons))

    print("\nPAIR COMMIT PROOF %s - %d failed" % ("PASSES" if not FAILS else "FAILS", FAILS))
    return 1 if FAILS else 0


if __name__ == "__main__":
    raise SystemExit(main())
