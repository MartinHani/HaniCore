"""Execute linked 2026-10-04 flash-window masks, including a missing-CC25 control.

This checks interrupt admission at the RAM writer boundary, not flash timing.
Supply the exact frozen bench binary that will be flashed.
"""
import argparse
from pathlib import Path
import re, sys
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402  (puts every tools/ and tests/ module on sys.path)
import c167sim as S

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('image',type=Path,nargs='?');ap.add_argument('-v',action='store_true');a=ap.parse_args()
    import me711_image as PI
    image=(a.image or PI.image()).read_bytes()
    call=image.index(bytes.fromhex('DA380060'))
    # Two linked forms (hcnvm.c HCNV_IE_OFF/BACK): the release word AND/OR, and
    # the updater image's bit-protected BFLDL (a word read-modify-write can
    # lose a request flag the hardware sets mid-instruction). Same offsets:
    # EXTR, then T8IC, CC16IC, CC25IC at +2/+6/+10 either way.
    word=bytes.fromhex('D1A066BEBFFF66B0BFFF66B9BFFF')
    bfld=bytes.fromhex('D1B00ABE40000AB040000AB94000')
    start=image.rfind(word, max(0,call-1024),call)
    is_bfld=start<0
    if is_bfld:
        start=image.rfind(bfld, max(0,call-1024),call)
    assert start>=0,'linked T8/CC16/CC25 interrupt masks absent'
    assert image.find(bytes.fromhex('BF88'),start,call)>=0,'writer IEN boundary missing'
    for ic in (0xF160,0xF172):
        # Linked OR must restore only the saved enable bit after the writer.
        operand=ic.to_bytes(2,'little')
        if is_bfld:
            # JNB <saved>.6, skip; EXTR #1; BFLDL <ic>, #40h, #40h
            bitoff=bytes([0x80+(ic-0xF100)//2])
            assert bytes.fromhex('D1800A')+bitoff+bytes.fromhex('4040') in image[call:call+800]
        else:
            assert bytes.fromhex('66F4400074F4')+operand in image[call:call+800]
    for initial in (0xF4,0xB4,0x74,0x34):
        m=S.Mem(image);c=S.CPU(m,0,0)
        m.w16(0xFE10,0xFC00);m.w16(0xFE12,0xF700);m.w16(0xFF10,0)
        for ic in (0xF160,0xF172,0xF17C):m.w16(ic,initial)
        c.csp,c.ip=(start+0x800000)>>16,start&0xFFFF
        for _ in range(4):c.step()
        for ic in (0xF160,0xF172):
            assert m.r16(ic)==(initial&~0x40),'mask damaged request/priority'
        m.w16(0xF172,m.r16(0xF172)|0x80);m.w16(0xFF10,0x0800)
        c.check_irq();assert not c.irq_taken,'CC25 fetched flash during writer window'
    # Execute the same generated sequence with CC25 masking removed.
    bad=bytearray(image);bad[start+10:start+14]=bytes.fromhex('CC00CC00')
    m=S.Mem(bad);c=S.CPU(m,0,0)
    m.w16(0xFE10,0xFC00);m.w16(0xFE12,0xF700);m.w16(0xFF10,0)
    m.w16(0xF172,0xF4);c.csp,c.ip=(start+0x800000)>>16,start&0xFFFF
    for _ in range(5):c.step()
    m.w16(0xFF10,0x0800);c.check_irq()
    assert c.irq_count.get(0x39)==1,'negative control did not expose unsafe vector fetch'
    print('PASS linked CC16/CC25 masks preserve IR/priority; pending CC25 blocked')
    print('PASS negative control: missing mask admits flash-backed vector 0x39')
    # 2026-10-07: every flash-backed handler the firmware enables, including
    # the planner level (CC26IC 0xF174) and the reply job (S0TBIC 0xF19C),
    # must be masked by the time the writer is called. Run the linked
    # sequence from the masks to the CALLS and look.
    # (CC7/8/9/15 are masked before `start`, the anchor above, and are
    # checked by the persistence forensics gates.)
    # 2026-10-28: and the tick's body (CC28IC 0xF178 per reg167.h,
    # software-requested by T8 since the millisecond moved to level 12).
    flash_backed = {0xF160: 'CC16', 0xF172: 'CC25', 0xF174: 'CC26 planner',
                    0xF176: 'CC27 S5500 exchange', 0xF19C: 'S0TB reply',
                    0xF178: 'CC28 tick body'}
    # 2026-11-04: the vehicle-speed capture (CC14IC 0xFF94) on the boards that
    # link hc_cc14_isr (TGT_VSS_CC14_PIN: the VAG 2.7T and 1.8T)
    try:
        has_cc14 = (' hc_cc14_isr ' in PI.MAP.read_text(errors='replace')
                    and (a.image is None
                         or a.image.resolve() == PI.MAP.with_suffix('.bin').resolve()))
    except OSError:
        has_cc14 = False
    if has_cc14:
        flash_backed[0xFF94] = 'CC14 vehicle speed'
    # 2026-11-28: the throttle slot (CC29IC 0xF184, hctarget.h TGT_DBW_SLOT)
    try:
        tgt = (PI.ROOT / 'firmware' / 'targets' / 'me711' / 'hctarget.h').read_text(errors='replace')
        if (' hc_dbwslot_isr ' in PI.MAP.read_text(errors='replace')
                and re.search(r'^#define\s+TGT_DBW_SLOT\s', tgt, re.M)):
            flash_backed[0xF184] = 'CC29 throttle slot'
        if (' hc_tacho_isr ' in PI.MAP.read_text(errors='replace')
                and re.search(r'^#define\s+TGT_TACHO_CMP\s', tgt, re.M)):
            flash_backed[0xF18C] = 'CC30 tacho edge'
    except OSError:
        pass
    m=S.Mem(image);c=S.CPU(m,0,0)
    m.w16(0xFE10,0xFC00);m.w16(0xFE12,0xF700);m.w16(0xFF10,0)
    for ic in flash_backed: m.w16(ic,0xF4)
    c.csp,c.ip=(start+0x800000)>>16,start&0xFFFF
    for _ in range(400):
        if (c.csp<<16|c.ip)==call+0x800000: break
        c.step()
    open_=[n for ic,n in flash_backed.items() if m.r16(ic)&0x40]
    if '-v' in sys.argv: print({n: hex(m.r16(ic)) for ic, n in flash_backed.items()})
    damaged=[n for ic,n in flash_backed.items() if (m.r16(ic)&0xBF)!=0xB4]
    assert (c.csp<<16|c.ip)==call+0x800000,'did not reach the writer CALLS'
    assert not open_,'flash-backed handler(s) still enabled at the writer call: %s'%open_
    assert not damaged,'mask damaged request/priority: %s'%damaged
    print('PASS every flash-backed handler masked at the writer call: %s'
          % ', '.join(flash_backed.values()))
    return 0
if __name__=='__main__':raise SystemExit(main())
