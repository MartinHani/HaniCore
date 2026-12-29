#!/usr/bin/env python3
r"""
me75_dc_knock_proof.py - knock MONITOR on the ME7.5 DC image (4B0906018DC,
CC650 bus ASIC) in c167sim: the window (MF = P8.0) opened and closed by the
real CC16 handler at each cylinder's TDC + start, the CC650's sensor select
(reg 0x30 bits 4..5) and gain (reg 0x32) for THAT cylinder on the bus for
the whole window, the band in reg 0x34, KI (AN15) attributed to that
cylinder - and the retard only in ACTIVE, on that cylinder.

    set HANICORE_BOARD=vag_me75_dc
    py tests\firmware\engine\me75_dc_knock_proof.py

THE RIG is me711_knock_proof's (the AWT engine: 4 cylinders, 1-3-4-2, 60-2,
quick-start cam LEVEL, sequential COP) with the DC's CC650 beside it: the
image's OWN CC650 core (hccc650_init / hccc650_next, linked in HCASICSTART)
is stepped once per simulated millisecond on a rig-owned state block, and
every value it returns is written to the CC650 register file - the shadow
refresh the CC27 service does on the ECU. The knock driver's own bus writes
(regs 0x30 / 0x32) go through the simulator's bus as on the ECU.

Stock evidence (EXACT TARGET BINARY 4B0906018DC, see
the maintainer's records): select code per
sensor 0, 2, 1, 3 [0x07465E]; gain codes 0,1,2,3,5,6,7 [0x81153F]; reg 0x34
= 0x80 | band [0x070A2A, 0x074484]; KI = AN15 [0x023FC6].

CHECKS
  D1 every cylinder gets windows after cycle sync; each opens at its TDC +
     start and lasts the window length (+/- 1.5 deg), right cylinder;
  D2 at the opening AND at the closing of every window the CC650 holds that
     cylinder's sensor select (reg 0x30: sensor 2 -> 0x20, sensor 1 -> 0x00)
     and gain code (reg 0x32), and the request byte the refresh follows
     (hccc650_kn30) agrees;
  D3 band: reg 0x34 = 0x80 | band code (9 kHz -> 0x86) and nothing ever
     writes the TMCC650 test bits (reg 0x34 bits 4..6);
  D4 KI: a different integrator value per cylinder, read at the close,
     lands in THAT cylinder's knockIkr channel; one sample per window;
  D5 P3 is never touched (on the DC P3.7 is the fuel pump relay and P3.5
     the 68HC05 monitor's FPW line);
  D6 (2026-12-01, the MONITOR-only clamp removed): a knock on cylinder 3 -
     MONITOR moves no spark; ACTIVE is published as ACTIVE, detects it on
     cylinder 3 only, fires cylinder 3 later by its retard at the pin, leaves
     every other cylinder alone, and returns the retard by time once quiet
     (the 2026-11-29..12-01 images, ACTIVE taken as MONITOR, fail D6 ACTIVE);
  D7 knock Off: MF released (DP8.0 input, low), the requests back to 0 and
     the refresh restores reg 0x30 = 0x00, reg 0x34 = 0x83.
  D8 (2026-12-05) THE ZERO TEST (Bosch GGKS Nulltest, stock FDC2.6 = reg
     0x30 bit 6): a window with bit 6 set on the bus and in the request for
     its whole length comes 16 windows after start; its KI is the zero in
     force (knockZero, knockZeroTests), never a cylinder's KI; a reading
     outside 101..221 is refused (knockZeroBad) and the zero stays.
  D9 (2026-12-05) THE GAIN WINDOW (Bosch KRKE): the rig scales KI by the
     gain in reg 0x32 at the opening; a quiet engine starting at x8 is
     stepped up until its reference is inside 61..205 (x32 here), and the
     step in force is published (knockVkr1..4).
CONTROLS (each must FAIL):
  C1 the scheduler's exported geometry rotated by one cylinder - D1's
     attribution;
  C2 the request byte cleared after every arm (a driver that writes the bus
     but not hccc650_kn30 = the pre-2026-11-29 core, which refreshed reg
     0x30 to 0) - D2: the refresh switches the sensor back mid-window.
NOT PHYSICALLY VERIFIED: c167sim; the CC650 is a register file (no filter,
no integrator, no latching model). No knock sensor on the bench.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "lib"))
import hcpaths  # noqa: F401,E402  (puts every tools/ and tests/ module on sys.path)

import c167sim as S                       # noqa: E402
import me711_image as PI                  # noqa: E402
import me711_trigger_test as PT           # noqa: E402
import me711_knock_proof as KP            # noqa: E402

P8, DP8, P3, DP3 = 0xFFD4, 0xFFD6, 0xFFC4, 0xFFC6
CC16, CC16IC = 0xFE60, 0xF160
ADDAT = 0xFEA0
KN = KP.KN
F_ST, F_CYL = KP.F_ST, KP.F_CYL
XSTATE = 0x380000 + 0x7F40                # TGT_RAM_XSTATE
KAD = XSTATE + 6                          # hcx_t.kad[16] (hcxfn711.h)
CFGEXT = 0x380000 + 0x7C40                # TGT_RAM_CFGEXT (ACTIVE extension)
# the rig's own hccc650_t (12 bytes) and the two out-bytes of
# hccc650_next(): the XRAM guard band under the user stack, which no
# call-based rig uses (near addresses: DPP3)
SH, REGP, VALP = 0xE5E0, 0xE5F0, 0xE5F1
SEL = {0: 0x00, 1: 0x20}                  # sensor index -> reg 0x30 (0, 2 << 4)
GAIN = {0: 2, 1: 5}                       # step 2 -> code 2, step 4 -> code 5
SENSOR = {0: 1, 1: 1, 2: 0, 3: 0}         # cylinder index -> page sensor
BAND_PAGE, BAND_REG = 4, 0x86             # 9 kHz -> code 6
CHECKS = FAILS = 0
BUS = []                                  # (clock, reg, value) - every CC650 write
RIG = [None]


def check(name, ok, detail=""):
    global CHECKS, FAILS
    CHECKS += 1
    FAILS += 0 if ok else 1
    print("  [%s] %-62s %s" % ("PASS" if ok else "FAIL", name, detail))
    return ok


_orig_w8 = S.Mem.w8


def _w8(self_, a, v, _o=_orig_w8):
    aa = a & 0xFFFFFF
    if S.ASIC_LO <= aa <= S.ASIC_HI:
        BUS.append((RIG[0].clock if RIG[0] else -1, aa - S.ASIC_LO, v & 0xFF))
    return _o(self_, a, v)


ZT_KI = 148                               # the rig's integrator zero
CODE_STEP = {0: 0, 1: 1, 2: 2, 3: 3, 5: 4, 6: 5, 7: 6}   # reg 0x32 -> step


def ki_per_cyl(c, n):
    # cylinder-unique and quiet: zero + 100..160, inside the gain window
    # (61..205 above the zero), so the gain stays at the page's start
    return 250 + 20 * c + (n % 3)


class DcRig(KP.KnockRig):
    def __init__(self, mode=1, clobber=False, scale=False, zt_ki=ZT_KI, **kw):
        self.clobber = clobber
        self.scale, self.zt_ki, self.zt = scale, zt_ki, []
        self.kn30 = PT.sym("hccc650_kn30") & 0xFFFF
        self.kn34 = PT.sym("hccc650_kn34") & 0xFFFF
        super().__init__(mode=mode, ikr=kw.pop("ikr", ki_per_cyl), **kw)
        RIG[0] = self
        m = self.x.m
        self.w8("CFG_U_KNOCK_BAND", BAND_PAGE)
        m.w16(P3, 0x2FC1)                   # the stock P3 image (pump off)
        m.w16(DP3, 0x00A0)                  # sentinel: P3.5 + P3.7 outputs
        self.p3_0 = (m.r16(P3), m.r16(DP3))
        for i in range(12):
            m.w8(SH + i, 0xEE)
        self.x.call("hccc650_init", SH, 0x01)
        for _ in range(24):                 # stock boot + setup, then RUN
            self.cc650_step()

    def cc650_step(self):
        m = self.x.m
        if self.x.call("hccc650_next", SH, REGP, VALP) & 0xFF:
            reg, val = m.r8(REGP), m.r8(VALP)
            m.asic[reg] = val                  # the bus write CC27 makes
            BUS.append((self.clock, reg, val))

    def regs(self):
        a = self.x.m.asic
        return a[0x30], a[0x32], a[0x34], self.x.m.r8(self.kn30)

    def knock_hw(self, t1, phys):
        m = self.x.m
        m.w16(KP.T7, t1)
        if self.rotate and m.r16(KN + KP.F_GEOM_CYCLE) == 7200:
            tdc = [m.r16(KN + KP.F_GEOM_TDC + 2 * i) for i in range(4)]
            for i in range(4):
                m.w16(KN + KP.F_GEOM_TDC + 2 * i, tdc[(i + 1) % 4])
            self.rotate = False
        st0 = self.kn8(F_ST)
        self.x.call("hc_knock_arm")
        if self.clobber and st0 == 0 and self.kn8(F_ST) == 1:
            m.w8(self.kn30, 0)                 # control C2
        for _ in range(3):
            if not (m.r16(CC16IC) & 0x40):
                break
            d = (t1 - m.r16(CC16)) & 0xFFFF
            if d >= 0x8000:
                break
            st_before = self.kn8(F_ST)
            self.call_isr("hc_cc16_isr")
            mf = m.r16(P8) & 1
            cyl = self.kn8(F_CYL)
            if st_before == 1 and mf:
                self.open_at = (cyl, phys, self.regs(),
                                m.r8(PT.sym("trg_state") & 0xFFFF))
            elif st_before == 2 and not mf and self.open_at:
                c, p0, r_open, sto = self.open_at
                self.win.append((c, p0, phys, (r_open, self.regs()), sto))
                if r_open[3] & 0x40:            # a zero-test window
                    self.zt.append((c, r_open, self.regs()))
                    m.sfr[ADDAT] = self.zt_ki
                else:
                    self.nwin[c] += 1
                    v = self.ikr(c, self.nwin[c])
                    if self.scale:              # the CC650 gain at the opening
                        v = ZT_KI + ((v - ZT_KI) << CODE_STEP.get(r_open[1], 2)) // 4
                    m.sfr[ADDAT] = min(v, 1023)
                    self.fed = getattr(self, "fed", {})
                    self.fed[c] = m.sfr[ADDAT]
                self.open_at = None
        if self.clock >= self.ms_next:
            self.ms_next = self.clock + 1250
            self.x.call("hc_knock_service", (self.clock // 1250) & 0xFFFF)
            self.serve_ki()
            self.cc650_step()


def d1_d5(rotate=False):
    BUS.clear()
    r = DcRig(mode=1, rotate=rotate)
    r.start(10)
    bad, twin_ok, full = KP.attribution(r, r.win)
    tag = " (CONTROL C1)" if rotate else ""
    ok = check("D1: every cylinder windowed after cycle sync" + tag,
               min(full) >= 3, "full-sync windows per cylinder %s" % full)
    ok &= check("D1: open at TDC + start, length as set, right cylinder" + tag,
                not bad and len(r.win) >= 12,
                "%d windows (%d before cycle sync); %s"
                % (len(r.win), twin_ok, "; ".join(bad[:3])))
    if rotate:
        return ok
    d2(r, "")
    w34 = [(c, v) for c, g, v in BUS if g == 0x34]
    test_bits = [v for _c, v in w34 if v & 0x70]
    opens34 = sorted({ro[2] for _c, _p0, _p1, (ro, _rc), st in r.win if st >= 4})
    check("D3: band reg 0x34 = 0x80 | code (9 kHz -> 0x86) at every window",
          opens34 == [BAND_REG] and r.x.m.r8(r.kn34) == BAND_REG,
          "reg 0x34 at the openings %s, request 0x%02X"
          % (["0x%02X" % v for v in opens34], r.x.m.r8(r.kn34)))
    check("D3: no write ever sets the TMCC650 test bits (0x34 bits 4..6)",
          w34 and not test_bits, "%d writes to 0x34, %d with test bits"
          % (len(w34), len(test_bits)))
    got = {c: r.och2(1054 + 2 * c) for c in range(4)}
    fed = getattr(r, "fed", {})
    nclosed = len(r.win)
    samples = r.och2(1028)
    check("D4: KI read at the close lands on THAT cylinder (knockIkr)",
          len(fed) == 4 and all(got[c] == fed[c] for c in range(4)),
          "fed %s got %s" % (fed, got))
    nzt = len(r.zt)
    check("D4: one KI sample per window (a zero-test window is none)",
          nclosed - nzt - 1 <= samples <= nclosed - nzt,
          "%d windows closed, %d zero tests, %d samples" % (nclosed, nzt, samples))
    zt_ok = all((ro[0] & 0x40) and (rc[0] & 0x40) and (rc[3] & 0x40)
                for _c, ro, rc in r.zt)
    check("D8: zero-test window 16 windows in: reg 0x30 bit 6 open to close",
          nzt == 1 and zt_ok,
          "%d zero-test windows; %s" % (nzt, ["0x%02X/0x%02X" % (ro[0], rc[0])
                                              for _c, ro, rc in r.zt]))
    check("D8: its KI is the zero in force (knockZero, knockZeroTests)",
          r.och2(478) == ZT_KI and r.och2(480) == nzt and r.och2(482) == 0,
          "knockZero %d (fed %d) tests %d bad %d"
          % (r.och2(478), ZT_KI, r.och2(480), r.och2(482)))
    m = r.x.m
    check("D5: P3 / DP3 untouched (pump relay P3.7, monitor FPW P3.5)",
          (m.r16(P3), m.r16(DP3)) == r.p3_0 and (m.r16(DP8) & 1) == 1,
          "P3 0x%04X DP3 0x%04X (were 0x%04X 0x%04X), DP8.0 %d"
          % (m.r16(P3), m.r16(DP3), r.p3_0[0], r.p3_0[1], m.r16(DP8) & 1))
    return ok


def d2(r, tag):
    bad = []
    n = 0
    for c, _p0, _p1, (ro, rc), st in r.win:
        if st < 4:
            continue
        n += 1
        s = SENSOR[c]
        want30 = SEL[s] | (ro[3] & 0x40)
        for edge, (r30, r32, _r34, kn30) in (("open", ro), ("close", rc)):
            if r30 != want30 or r32 != GAIN[s] or kn30 != want30:
                bad.append("cyl %d %s: 0x30=0x%02X 0x32=%d req=0x%02X"
                           % (c + 1, edge, r30, r32, kn30))
    return check("D2: CC650 select + gain of THAT cylinder, open to close" + tag,
                 n >= 12 and not bad,
                 "%d windows; %s" % (n, "; ".join(bad[:3]) or
                                     "cyl 1,2 -> 0x30=0x20 0x32=5, cyl 3,4 -> 0x00 / 2"))


def d6():
    """2026-12-01 (owner: knock ready to go): ACTIVE retards on the DC."""
    base = DcRig(mode=1, **KP.FAST)
    base.start(14)
    s_ref = {c: KP.spark_phys(base, c, base.cum - 1440) for c in range(4)}
    mon = DcRig(mode=1, ikr=KP.knock_on(2, 2), **KP.FAST)
    mon.start(14)
    s_mon = {c: KP.spark_phys(mon, c, mon.cum - 1440) for c in range(4)}
    check("D6 MONITOR: a knock on cylinder 3 moves no spark",
          all(s_mon[c] and s_ref[c] and abs(s_mon[c][-1] - s_ref[c][-1]) < 1.0
              for c in range(4)) and mon.och2(1050) == 0,
          "knockRetardX10 %d" % mon.och2(1050))
    a = DcRig(mode=2, ikr=KP.knock_on(2, 2), **KP.FAST)
    a.start(14)
    mode = a.och2(1024) & 0xFF
    cnt = [a.och2(1102 + i, 1) for i in range(4)]
    ret = [a.och2(1094 + i, 1) for i in range(4)]
    s_act = {c: KP.spark_phys(a, c, a.cum - 1440) for c in range(4)}
    check("D6 ACTIVE: knockMode ACTIVE runs as ACTIVE on the DC",
          mode == 2, "knockModeNow %d (2 = ACTIVE)" % mode)
    check("D6 ACTIVE: the knock on cylinder 3 detected there only",
          cnt[2] >= 3 and cnt[0] == cnt[1] == cnt[3] == 0, "counts %s" % cnt)
    d3 = (s_act[2][-1] - s_ref[2][-1]) if s_act[2] and s_ref[2] else None
    want = ret[2] * 0.25
    check("D6 ACTIVE: cylinder 3's spark later by its retard, at the pin",
          d3 is not None and ret[2] > 0
          and want - 3.0 - 1.0 <= d3 <= want + 1.0 and d3 >= 2.0,
          "retard %.2f deg, spark moved %s deg"
          % (want, None if d3 is None else round(d3, 2)))
    others = [abs(s_act[c][-1] - s_ref[c][-1]) if s_act[c] and s_ref[c] else 99
              for c in (0, 1, 3)]
    check("D6 ACTIVE: every other cylinder's spark unchanged",
          max(others) < 1.0 and ret[0] == ret[1] == ret[3] == 0,
          "moves %s, retards %s" % ([round(o, 2) for o in others], ret))
    a.ikr = lambda c, n: 200 + (n * 7 + c * 13) % 21
    q0 = ret[2]
    a.runrevs(6)
    q1 = a.och2(1094 + 2, 1)
    check("D6 ACTIVE: recovery returns the retard by time",
          q1 < q0, "q %d -> %d" % (q0, q1))


def d8_bad():
    r = DcRig(mode=1, zt_ki=40)            # a shorted integrator
    r.start(10)
    check("D8: an implausible zero (40 counts) refused, the start zero stays",
          len(r.zt) >= 1 and r.och2(482) == len(r.zt) and r.och2(480) == 0
          and r.och2(478) == 150,
          "%d zero tests: knockZero %d bad %d taken %d"
          % (len(r.zt), r.och2(478), r.och2(482), r.och2(480)))


def d9():
    # every cylinder quiet: 20 counts above the zero at x8
    r = DcRig(mode=1, scale=True, ikr=lambda c, n: ZT_KI + 20 + (n % 3), **KP.FAST)
    r.start(30)
    vkr = [r.och2(484 + c, 1) for c in range(4)]
    last = {}
    for c, _p0, _p1, (ro, _rc), _st in r.win:
        last[c] = ro[1]
    check("D9: a quiet engine stepped x8 -> x32 per cylinder, at the bus",
          vkr == [4, 4, 4, 4] and all(last.get(c) == 5 for c in range(4)),
          "knockVkr %s, reg 0x32 at the last openings %s" % (vkr, last))


def d10():
    # a zero test reading 177 lands in the zero of ITS gain step only: the
    # seven per-step zeros (hc_kn711_t.zero_g, x2..x128) read 177 once and
    # the start value 150 six times. One shared zero leaves all seven at 150.
    r = DcRig(mode=1, zt_ki=177)
    r.start(10)
    m = r.x.m
    base = 0x380000 + 0x1A00                    # HC_KN711 (hctarget.h)
    w = [m.r16(base + 2 * i) for i in range(0x100)]
    hit = [i for i in range(0x100 - 6)
           if w[i:i + 7].count(150) == 6 and w[i:i + 7].count(177) == 1]
    check("D10: a zero test sets the zero of its own gain step only",
          len(r.zt) >= 1 and r.och2(478) == 177 and len(hit) == 1,
          "%d zero tests, knockZero %d, per-step zero blocks found %d %s"
          % (len(r.zt), r.och2(478), len(hit),
             [w[i:i + 7] for i in hit]))


def d11():
    # OCH 478..491 are SHARED with the updater's status channel (hcupd711.h
    # HC_UPD_OCH 478..495): the knock writes them only while the engine
    # turns. Release 4CE5453C wrote them always - the 'UP' marker at 490 read
    # 0x0202 on the bench and hc_update could not update the ECU.
    # Control: the pre-fix plain image (BENCH_20261204_DC_LOOPFIX/
    # control_knockoch_8880, HANICORE_ME711_BINS) fails D11.
    r = DcRig(mode=1)
    r.start(4)
    m = r.x.m
    ra = PT.sym("trg_rpm") & 0xFFFF
    run = m.r16(ra)
    a = PI.och_addr(478)
    for k in range(14):
        m.w8(a + k, 0xA5)
    m.w16(ra, 0)
    ms = r.clock // 1250
    r.x.call("hc_knock_service", (ms + 200) & 0xFFFF)
    kept = [m.r8(a + k) for k in range(14)]
    m.w16(ra, run or 3000)
    r.x.call("hc_knock_service", (ms + 400) & 0xFFFF)
    zero = r.och2(478)
    check("D11: at standstill the knock leaves the updater's OCH 478..491 alone, "
          "running it publishes there",
          run != 0 and kept == [0xA5] * 14 and zero != 0xA5A5,
          "rpm %d; at rpm 0 %s; running knockZero %d"
          % (run, " ".join("%02X" % v for v in kept), zero))


def d7():
    r = DcRig(mode=1)
    r.start(4)
    r.set_mode(0)
    r.runrevs(2)
    for _ in range(16):
        r.cc650_step()
    m = r.x.m
    r30, _r32, r34, kn30 = r.regs()
    check("D7: Off releases MF and restores the stock CC650 bytes",
          (m.r16(DP8) & 1) == 0 and (m.r16(P8) & 1) == 0 and kn30 == 0
          and m.r8(r.kn34) == 0 and r30 == 0x00 and r34 == 0x83,
          "DP8.0 %d P8.0 %d req30 0x%02X req34 0x%02X reg30 0x%02X reg34 0x%02X"
          % (m.r16(DP8) & 1, m.r16(P8) & 1, kn30, m.r8(r.kn34), r30, r34))


def d12():
    """2026-12-19: the window start is a rpm x LOAD map (Bosch KFMAKR): rows
    15 / 15 / 45 / 45 deg at 50 / 76 / 100 / 130 % rl; at 40 % rl the window
    must open at TDC + 15, at 88 % (half way 76..100) at + 30, at 150 % at
    + 45. A driver that ignores load opens all three at the same angle."""
    res = []
    for rl, want in ((400, 150), (880, 300), (1500, 450)):
        BUS.clear()
        r = DcRig(mode=1, start_rows=[20, 20, 60, 60], rl_x10=rl)
        r.start_x10 = want                  # what attribution() expects
        r.start(10)
        bad, _twin, full = KP.attribution(r, r.win)
        res.append((rl / 10, want / 10, min(full), bad[:2]))
    check("D12: window start by load: TDC+15 / +30 / +45 at 40 / 88 / 150 % rl",
          all(f >= 3 and not b for _rl, _w, f, b in res),
          "; ".join("%g %%: want %g, %d full windows/cyl%s"
                    % (rl, w, f, (", " + b[0]) if b else "")
                    for rl, w, f, b in res))


def main() -> int:
    global CHECKS, FAILS
    meta = PI.metadata() if hasattr(PI, "metadata") else {}
    print("image %s" % PI.image().name)
    if meta and meta.get("board") not in (None, "vag_me75_dc"):
        print("SKIP: not the ME7.5 DC image (board %s)" % meta.get("board"))
        return 0
    try:
        PT.sym("hccc650_kn30")
    except (Exception, SystemExit):
        print("FAIL: hccc650_kn30 not in the map - not a DC image with the "
              "CC650 knock path")
        return 1
    S.Mem.w8 = _w8
    try:
        print("\n-- control C1: the exported geometry rotated by one cylinder --")
        c1 = d1_d5(rotate=True)
        print("\n-- control C2: the request byte cleared after every arm --")
        BUS.clear()
        rc = DcRig(mode=1, clobber=True)
        rc.start(10)
        c2 = d2(rc, " (CONTROL C2)")
        CHECKS, FAILS = 0, 0
        print("  C1 %s, C2 %s" % ("FAILS as it must" if not c1 else "PASSED - blind",
                                  "FAILS as it must" if not c2 else "PASSED - blind"))
        print("\n-- D1..D5 windows, CC650 select/gain/band, KI, P3 --")
        d1_d5()
        print("\n-- D6 MONITOR only --")
        d6()
        print("\n-- D7 off --")
        d7()
        print("\n-- D8 zero test, D9 gain window --")
        d8_bad()
        d9()
        d10()
        print("\n-- D11 OCH 478..491 shared with the updater channel --")
        d11()
        print("\n-- D12 window start by rpm x load --")
        d12()
    finally:
        S.Mem.w8 = _orig_w8
    ok = FAILS == 0 and not c1 and not c2
    print("\n%d checks, %d failed; controls %s -> %s"
          % (CHECKS, FAILS, "fail" if not (c1 or c2) else "DO NOT FAIL",
             "PASS" if ok else "FAIL"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
