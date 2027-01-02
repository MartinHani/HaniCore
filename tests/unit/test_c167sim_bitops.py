"""c167sim: the bit-to-bit logic forms, MOVBZ/MOVBS flags, byte arithmetic,
V across an interrupt.

Four defects found on 2026-12-31 by running HaniCore's own instructions on a
second, independent CPU model (tests/simulator/c167sim_second_core_proof.py):
  * 2A/5A/6A/7A were read as BAND/BXOR/BOR/BCMP. Keil A166 V5.36 encodes
    BCMP 2A, BOR 5A, BAND 6A, BXOR 7A (the words below are its listing).
  * MOVBZ/MOVBS Rw,Rb left Z and N alone.
  * the byte arithmetic left V from an earlier instruction, never set C on ADDB
    and ignored the carry of ADDCB/SUBCB.
  * the overflow flag was not pushed on interrupt entry nor restored by RETI.
"""
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "lib"))
import c167sim as S  # noqa: E402


def _cpu(code, extra=()):
    img = bytearray(b"\xFF" * 0x100000)
    img[0x040000:0x040000 + len(code)] = code
    for at, b in extra:
        img[at:at + len(b)] = b
    m = S.Mem(bytes(img))
    c = S.CPU(m, 0x84, 0x0000)
    m.sfr[0xFE10] = 0xFC00                                   # CP
    return c, m


@pytest.mark.parametrize("word,fn", [
    ("5AF9F810", lambda d, s: d | s),                        # BOR  R8.0,R9.1
    ("6AF9F810", lambda d, s: d & s),                        # BAND R8.0,R9.1
    ("7AF9F810", lambda d, s: d ^ s),                        # BXOR R8.0,R9.1
    ("2AF9F810", lambda d, s: d),                            # BCMP R8.0,R9.1
])
def test_bit_logic(word, fn):
    for d in (0, 1):
        for s in (0, 1):
            c, _ = _cpu(bytes.fromhex(word))
            c.sr(8, 0x1230 | d)
            c.sr(9, 0x4560 | (s << 1))
            c.step()
            assert c.gr(8) == 0x1230 | fn(d, s), (word, d, s)
            assert (c.z, c.v, c.c, c.n) == (1 - (d | s), d | s, d & s, d ^ s)


def test_bxor_with_ones_toggles():
    """7A8FF800 = BXOR R8.0,ONES.0 - the sign flip of Keil's signed 32-bit
    division (018DC image, 84:C79A)."""
    c, _ = _cpu(bytes.fromhex("7A8FF800"))
    c.sr(8, 3)
    c.step()
    assert c.gr(8) == 2


@pytest.mark.parametrize("word,val,out,z,n", [
    ("C048", 0x00, 0x0000, 1, 0), ("C048", 0x80, 0x0080, 0, 0),    # MOVBZ R8,RL2
    ("D048", 0x00, 0x0000, 1, 0), ("D048", 0x80, 0xFF80, 0, 1),    # MOVBS R8,RL2
])
def test_movbz_movbs_flags(word, val, out, z, n):
    c, _ = _cpu(bytes.fromhex(word))
    c.sr(2, 0x5500 | val)
    c.z, c.n, c.c, c.v = 1 - z, 1 - n, 1, 1
    c.step()
    assert (c.gr(8), c.z, c.n, c.c, c.v) == (out, z, n, 1, 1)


def test_overflow_flag_survives_an_interrupt():
    """CMP R4,R5 | interrupt whose handler does MOV R6,#1 | cc_SLT."""
    c, m = _cpu(bytes.fromhex("4045CC00CC00"),
                [(0x020000 + 0x3E * 4, bytes.fromhex("E016FB88"))])
    c.sr(4, 0x8000)                                          # -32768 < 1
    c.sr(5, 1)
    c.step()
    assert c.v == 1 and c.cond(0xC)
    m.sfr[0xFF10] = 0x0800                                   # IEN
    m.w16(0xF17C, 0x00C4)                                    # T8IC: IR IE ILVL 1
    c.step()
    assert c.irq_taken == 1 and (c.csp, c.ip) == (0x82, 0x3E * 4 + 2)
    c.step()                                                 # RETI
    assert (c.csp, c.ip) == (0x84, 2)
    assert c.v == 1 and c.cond(0xC), "the handler's V leaked into the branch"


def _s8(v):
    return v - 256 if v & 0x80 else v


@pytest.mark.parametrize("word", ["4182", "4980"])          # CMPB RL4,RL1 / RL4,#0
def test_signed_byte_compare(word):
    c, m = _cpu(bytes.fromhex(word))
    for stale in (0, 1):
        for x in range(256):
            for y in ((0,) if word == "4980" else range(0, 256, 3)):
                c.ip = 0
                m.w8(0xFC08, x)
                m.w8(0xFC02, y)
                c.v = stale
                c.step()
                assert c.cond(0xC) == (_s8(x) < _s8(y)), (word, x, y, stale)
                assert c.cond(0x8) == (x < y)


@pytest.mark.parametrize("word,sign", [("0182", 1), ("1182", 1), ("2182", -1), ("3182", -1)])
def test_byte_add_sub_with_carry(word, sign):
    """ADDB, ADDCB, SUBB, SUBCB RL4,RL1"""
    for carry in (0, 1):
        for x, y in ((0xFF, 1), (0x7F, 1), (0, 0), (0, 1), (0x80, 0x80), (0xFF, 0)):
            c, m = _cpu(bytes.fromhex(word))
            m.w8(0xFC08, x)
            m.w8(0xFC02, y)
            c.c, c.z = carry, 0
            c.step()
            with_c = word[0] in "13"
            full = x + sign * (y + (carry if with_c else 0))
            assert m.r8(0xFC08) == full & 0xFF, (word, carry, x, y)
            assert c.c == int(not 0 <= full <= 0xFF), (word, carry, x, y)
            assert c.z == (0 if with_c else int(full & 0xFF == 0))   # sticky
