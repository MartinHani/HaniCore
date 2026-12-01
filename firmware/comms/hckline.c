/*
 * hckline.c - HaniCore VAG / KWP vehicle-mode bootstrap core. SHARED CORE.
 *
 * See hckline.h for the target/core boundary and the evidence classes. Every
 * non-obvious constant here is either OEM PROVEN (read out of the Porsche
 * ME7.1.1 image) or a documented HANICORE EXTENSION.
 *
 * Discipline this file keeps, and every host/image test enforces:
 *   - no SFR access, no <reg167.h>;
 *   - no dynamic allocation, no floating point;
 *   - no unbounded loop (every loop is bounded by a fixed buffer size);
 *   - no blocking - time is passed in, never read from hardware here;
 *   - no unsolicited transmit - the ECU answers, it never speaks first.
 */
#include "hckline.h"

/* The default IDENTIFY payload after 0xF0. "HANICORE" then a one-byte
   capability bitmap of the baud codes we will accept in a GOFAST request.
   A target may override cfg.sig to carry its layout id / version instead. */
static const unsigned char HCKLINE_DEFAULT_SIG[] = {
    'H','A','N','I','C','O','R','E',
    (unsigned char)(HCKLINE_BAUD_124800 | (HCKLINE_BAUD_57600 << 2) |
                    (HCKLINE_BAUD_10400 << 4))  /* informational */
};

/* --------------------------------------------------------------- helpers -- */
static unsigned long elapsed(unsigned long now, unsigned long since)
{
    /* Unsigned wrap is well defined and the deltas here are far below the
       32-bit range, so this is correct across a microsecond-counter wrap. */
    return (unsigned long)(now - since);
}

static void tx_reset(hckline_t HCKL_FAR *k)
{
    k->tx_head = 0u;
    k->tx_tail = 0u;
}

/* Append one byte to the output FIFO. Overflow is impossible for the frames
   this core sends (a KWP reply is a handful of bytes and the FIFO is 64), but
   it is checked rather than assumed: a dropped tail is counted, never wrapped
   silently over live data. */
static void tx_put(hckline_t HCKL_FAR *k, unsigned char b)
{
    unsigned char next = (unsigned char)((k->tx_head + 1u) % HCKLINE_TX_MAX);
    if (next == k->tx_tail) {
        k->frames_bad++;        /* would overflow: drop, do not corrupt */
        return;
    }
    k->tx[k->tx_head] = b;
    k->tx_head = next;
}

static void rx_reset(hckline_t HCKL_FAR *k)
{
    k->rx_len = 0u;
    k->rx_need = 0u;
}

/* A target byte that is ours: the primary KWP address or the alternate one. */
static unsigned char is_ours(const hckline_t HCKL_FAR *k, unsigned char a)
{
    return (unsigned char)((a == k->cfg.ecu_addr) ||
                           (k->cfg.ecu_addr_alt != 0u && a == k->cfg.ecu_addr_alt));
}

static void enter(hckline_t HCKL_FAR *k, unsigned char st, unsigned long now)
{
    k->state = st;
    k->t_state = now;
}

/* ============================================================== KW1281 ====
 * The older VAG block protocol (VCDS-Lite, VAG-COM, 1551/1552, kw1281test),
 * 10400 baud after the 5-baud init (2026-11-24). Captured from the owner's
 * stock 4B0907551F on the bench (key bytes 01 8A; four ident blocks; group
 * reads 29 gg; Basic Settings 28 gg):
 *     block  = len cnt title data... 03        (len counts every byte after
 *              itself, the 03 included)
 *     every byte of a block EXCEPT its 03 is answered by the receiver with
 *     its complement; the sender waits for it before the next byte.
 *     cnt    = running block counter, the answer carries the tester's + 1.
 * Our ECU: key bytes, then the ident blocks (title F6), one each time the
 * tester acknowledges (title 09); then 29/28 group (answer E7 = four cells of
 * type a b, the SAME cells a KWP 21 gg gives), 07 fault codes (FC), 05 clear,
 * 06 end. Anything else: NAK (0A). The ECU's own data comes from the
 * target through the KWP services (hckline_ext), so there is one set of
 * numbers.
 *
 * State, kept in fields the KWP framing leaves unused in this mode:
 *   rx_len   byte index (sending) / position (receiving)
 *   rx_need  block length (sending: bytes stored before the 03)
 *   retry_used  1 = we are sending
 *   bad_run  the block counter       identified  ident blocks sent
 *   rx[]     the block being sent / the request just received; the KWP
 *            service request goes to rx[8..], its answer to rx[16..63].
 */
#ifdef HCKLINE_EXT
#define KW_TITLE_ACK    0x09u
#define KW_TITLE_END    0x06u
#define KW_TITLE_CLEAR  0x05u
#define KW_TITLE_DTC    0x07u
#define KW_TITLE_BASIC  0x28u
#define KW_TITLE_GROUP  0x29u
#define KW_TITLE_NAK    0x0Au
#define KW_TITLE_ACTUATOR 0x04u  /* output test (VCDS-Lite 'Output Tests') */
#define KW_TITLE_ADREAD 0x21u    /* adaptation read / test / save */
#define KW_TITLE_ADTEST 0x22u
#define KW_TITLE_ADSAVE 0x2Au
#define KW_TITLE_ADRESP 0xE6u
#define KW_TITLE_ACTRESP 0xF5u
#define KW_TITLE_ASCII  0xF6u
#define KW_TITLE_CELLS  0xE7u
#define KW_TITLE_DTCR   0xFCu
#define KW_IDENT_BLOCKS 4u
#define KW_TITLE_IDENT  0x00u    /* read ident again: the 'more data' lines (VCDS 'Extra') */
#define KW_REQ  8u      /* rx[] offset of the KWP request we build           */
#define KW_RSP  16u     /* rx[] offset of the answer (48 bytes: to the end)  */

static unsigned char kw_byte(const hckline_t HCKL_FAR *k, unsigned char i)
{
    return (i < k->rx_need) ? k->rx[(unsigned char)(k->kw_s + i)] : 0x03u;
}

/* Send the block stored at rx[s..] (its title already in rx[s+2]). */
static void kw_send(hckline_t HCKL_FAR *k, unsigned char s, unsigned char len)
{
    k->bad_run = (unsigned char)(k->bad_run + 1u);      /* our counter */
    k->kw_s = s;
    k->rx[s] = len;
    k->rx[(unsigned char)(s + 1u)] = k->bad_run;
    k->rx_need = len;
    k->rx_len = 0u;
    k->retry_used = 1u;                                  /* sending */
    tx_put(k, len);
}

static void kw_simple(hckline_t HCKL_FAR *k, unsigned char title)
{
    k->rx[2] = title;
    kw_send(k, 0u, 3u);
}

/* One of the four ident blocks, from the KWP 1A 9B answer (rx[16..63]). */
static void kw_ident_block(hckline_t HCKL_FAR *k, unsigned char i)
{
    unsigned char HCKL_FAR *d = &k->rx[KW_REQ];
    unsigned char HCKL_FAR *r = &k->rx[KW_RSP];
    unsigned int c;
    unsigned char n, j;

    d[0] = 0x1Au;
    d[1] = 0x9Bu;
    if (i == 4u) {
        d[0] = 0xB4u;                         /* the extra text */
    } else {
        (void)hckline_ext(d, 2u, r);
    }
    switch (i) {
    case 0u:            /* the VAG number, 12 characters (r[2..13]); bit 7 of its first
                           character says 'more data via read ident' (kw1281test
                           AsciiDataBlock.MoreDataAvailable): VCDS then asks again
                           (title 00) and shows the answer as 'Extra' */
        k->rx[18] = (unsigned char)(k->rx[18] | 0x80u);
        k->rx[17] = KW_TITLE_ASCII;
        kw_send(k, 15u, 15u);
        return;
    case 1u:            /* the component text, 20 characters (r[28..47]) */
        k->rx[43] = KW_TITLE_ASCII;
        kw_send(k, 41u, 23u);
        return;
    case 2u:            /* the software version, 4 characters (r[14..17]) */
        k->rx[29] = KW_TITLE_ASCII;
        kw_send(k, 27u, 7u);
        return;
    case 4u:            /* an extra line (VCDS-Lite 'Extra', AFTER the coding block): the target's text, <= 20 chars */
        n = hckline_ext(d, 1u, r);            /* d[0] = 0xB4 below */
        if (n < 2u) {
            n = 1u;                           /* nothing: an empty line */
        }
        for (j = (unsigned char)(n - 2u); j != 0xFFu; j--) {   /* r[1..] -> rx[18..] */
            k->rx[(unsigned char)(18u + j)] = k->rx[(unsigned char)(17u + j)];
        }
        k->rx[17] = KW_TITLE_ASCII;
        kw_send(k, 15u, (unsigned char)(n + 2u));
        return;
    default:            /* block 3 = coding x 2 (the stock ECU's 5712 is 2C A0), workshop code (VCDS shows the 4th ident block as Soft. Coding) */
        c = (unsigned int)(((unsigned int)r[20] << 8) | r[21]);
        c = (unsigned int)(c << 1);
        k->rx[20] = 0u;
        k->rx[21] = (unsigned char)(c >> 8);
        k->rx[22] = (unsigned char)(c & 0xFFu);
        k->rx[23] = 0u;
        k->rx[24] = 0u;
        k->rx[19] = KW_TITLE_ASCII;
        kw_send(k, 17u, 8u);
        return;
    }
}

/* one tester block is complete: answer it */
static void kw_process(hckline_t HCKL_FAR *k, unsigned long now)
{
    unsigned char title = k->rx[2];
    unsigned char g = k->rx[3];
    unsigned char HCKL_FAR *d = &k->rx[KW_REQ];
    unsigned char HCKL_FAR *r = &k->rx[KW_RSP];
    unsigned char n, i;

    k->bad_run = k->rx[1];                               /* the tester's counter */
    if (k->identified < KW_IDENT_BLOCKS) {               /* ident phase */
        i = k->identified;
        k->identified++;
        kw_ident_block(k, i);
        return;
    }
    switch (title) {
    case KW_TITLE_ACK:
        kw_simple(k, KW_TITLE_ACK);
        return;
    case KW_TITLE_IDENT:
        kw_ident_block(k, 4u);                           /* the extra line */
        return;
    case KW_TITLE_END:
        d[0] = 0xB3u; d[1] = 0xFFu;                      /* stop an output test */
        (void)hckline_ext(d, 2u, r);
        k->identified = 0u;
        enter(k, HCKLINE_ST_IDLE, now);
        return;
    case KW_TITLE_ACTUATOR:
        /* the target's own output-test sequence (HaniCore private SID 0xB3):
           r = F5 code-hi code-lo for the next actuator, 09 when the list is
           done, nothing = refused */
        d[0] = 0xB3u; d[1] = g;
        n = hckline_ext(d, 2u, r);
        if (n == 3u && r[0] == KW_TITLE_ACTRESP) {
            g = r[1];                       /* r overlaps the block header: */
            n = r[2];                       /* take the values first        */
            k->rx[17] = KW_TITLE_ACTRESP;
            k->rx[18] = g;
            k->rx[19] = n;
            kw_send(k, 15u, 5u);
            return;
        }
        if (n == 1u && r[0] == KW_TITLE_ACK) {
            kw_simple(k, KW_TITLE_ACK);
            return;
        }
        break;
    case KW_TITLE_ADREAD:
    case KW_TITLE_ADTEST:
    case KW_TITLE_ADSAVE:
        /* adaptation (HaniCore private SID 0xB2): op 0 read, 1 test, 2 save;
           the answer is E6 channel value-hi value-lo */
        d[0] = 0xB2u;
        d[1] = (title == KW_TITLE_ADREAD) ? 0u : (title == KW_TITLE_ADTEST) ? 1u : 2u;
        d[2] = g;
        d[3] = k->rx[4];
        d[4] = k->rx[5];
        if (hckline_ext(d, 5u, r) == 17u) {
            /* r = E6 ch value-hi value-lo E7 + four cells (the stock ECU's
               reply has that one byte before the cells, bench capture
               2026-11-24) (the label VCDS shows
               in the four boxes above the channel). r starts one byte before
               the data's place (the header's title): shift up, from the end */
            for (i = 15u; i != 0xFFu; i--) {
                k->rx[(unsigned char)(18u + i)] = k->rx[(unsigned char)(17u + i)];
            }
            k->rx[17] = KW_TITLE_ADRESP;
            kw_send(k, 15u, 19u);
            return;
        }
        break;
    case KW_TITLE_CLEAR:
        d[0] = 0x14u; d[1] = 0xFFu; d[2] = 0x00u;
        (void)hckline_ext(d, 3u, r);
        kw_simple(k, KW_TITLE_ACK);
        return;
    case KW_TITLE_DTC:
        d[0] = 0x18u; d[1] = 0x02u; d[2] = 0xFFu; d[3] = 0x00u;
        n = (hckline_ext(d, 4u, r) >= 2u) ? r[1] : 0u;
        if (n > 4u) {
            n = 4u;
        }
        if (n == 0u) {
            k->rx[18] = 0xFFu; k->rx[19] = 0xFFu; k->rx[20] = 0x88u;
            n = 1u;
        } else {
            for (i = 0u; i < (unsigned char)(3u * n); i++) {
                k->rx[(unsigned char)(18u + i)] = r[(unsigned char)(2u + i)];
            }
        }
        k->rx[17] = KW_TITLE_DTCR;
        kw_send(k, 15u, (unsigned char)(3u * n + 3u));
        return;
    case KW_TITLE_BASIC:
    case KW_TITLE_GROUP:
        if (title == KW_TITLE_BASIC && k->rsrc != g) {
            /* the adaptation starts ONCE per group (the tester polls this block
               every few hundred ms): rsrc remembers the group it started */
            k->rsrc = g;
            d[0] = 0x30u; d[1] = g;
            (void)hckline_ext(d, 2u, r);
        }
        d[0] = 0x21u; d[1] = g;
        if (hckline_ext(d, 2u, r) == 14u) {
            k->rx[17] = KW_TITLE_CELLS;
            kw_send(k, 15u, 15u);
            return;
        }
        break;
    default:
        break;
    }
    kw_simple(k, KW_TITLE_NAK);
}

static void kw_rx(hckline_t HCKL_FAR *k, unsigned char b, unsigned long now)
{
    unsigned char pos = k->rx_len;

    k->t_rx = now;
    if (k->retry_used) {
        /* we are sending: b must be the complement of the byte just sent */
        if (b != (unsigned char)~kw_byte(k, pos)) {
            k->init_fail++;
            enter(k, HCKLINE_ST_IDLE, now);
            return;
        }
        pos++;
        k->rx_len = pos;
        if (pos >= k->rx_need) {
            tx_put(k, 0x03u);                            /* the end byte: no answer */
            k->retry_used = 0u;                          /* now the tester's block */
            k->rx_len = 0u;
            k->rx_need = 0u;
            return;
        }
        tx_put(k, kw_byte(k, pos));
        return;
    }
    /* the tester's block */
    if (pos < 8u) {
        k->rx[pos] = b;
    }
    if (pos == 0u) {
        if (b < 3u) {
            enter(k, HCKLINE_ST_IDLE, now);              /* nonsense */
            return;
        }
        k->rx_need = b;
    }
    if (pos >= k->rx_need) {                             /* the 03: complete */
        k->rx_len = 0u;
        if (b != 0x03u) {
            enter(k, HCKLINE_ST_IDLE, now);
            return;
        }
        k->frames_ok++;
        kw_process(k, now);
        return;
    }
    tx_put(k, (unsigned char)~b);
    k->rx_len = (unsigned char)(pos + 1u);
}

static void kw_start(hckline_t HCKL_FAR *k, unsigned long now)
{
    k->bad_run = 0u;
    k->rsrc = 0u;                                        /* no adaptation started */
    k->identified = 1u;                                  /* block 0 goes now */
    k->t_rx = now;
    k->frames_ok++;
    enter(k, HCKLINE_ST_KW, now);
    kw_ident_block(k, 0u);
}
#else
static void kw_rx(hckline_t HCKL_FAR *k, unsigned char b, unsigned long now)
{
    (void)b;
    enter(k, HCKLINE_ST_IDLE, now);
}
static void kw_start(hckline_t HCKL_FAR *k, unsigned long now)
{
    enter(k, HCKLINE_ST_IDLE, now);
}
#endif /* HCKLINE_EXT */

/* ============================================================ KWP framing ==
 *
 * Accepted request format (ISO 14230, physical addressing only):
 *
 *     [fmt] [tgt] [src] [len?] [data ...] [cksum]
 *
 *   fmt   : bit7 set = addressed; bits5..0 = length, or 0 => a separate length
 *           byte follows src. bit6 (functional) is REJECTED - a broadcast must
 *           never make HaniCore act.
 *   tgt   : must equal cfg.ecu_addr (physical to us).
 *   src   : the tester; remembered for the reply.
 *   cksum : 8-bit sum of every preceding byte.
 *
 * The reply is built the same way with tgt/src swapped.
 */

/* How many bytes the buffered frame needs in total, or 0 if not yet known.
   Returns 0xFF if the header is malformed (caller drops the frame). */
static unsigned int frame_total(const hckline_t HCKL_FAR *k)
{
    unsigned char fmt;
    unsigned char len;

    if (k->rx_len < 1u) {
        return 0u;
    }
    fmt = k->rx[0];
    if ((fmt & 0x80u) == 0u) {
        return 0xFFu;           /* not addressed - not for us */
    }
    if ((fmt & 0x40u) != 0u && k->state != HCKLINE_ST_FAST) {
        return 0xFFu;           /* functional/broadcast - refused (only a
                                   fast-init StartCommunication may be one) */
    }
    len = (unsigned char)(fmt & 0x3Fu);
    if (len != 0u) {
        /* fmt tgt src data[len] cksum */
        return (unsigned int)(3u + len + 1u);
    }
    /* length is in a separate byte after src: fmt tgt src len data[len] cksum */
    if (k->rx_len < 4u) {
        return 0u;              /* need the length byte first */
    }
    len = k->rx[3];
    if (len == 0u || len > (HCKLINE_RX_MAX - 5u)) {
        return 0xFFu;
    }
    return (unsigned int)(4u + len + 1u);
}

/* Pointers into a validated frame. */
static unsigned char frame_data_off(const hckline_t HCKL_FAR *k)
{
    unsigned char fmt = k->rx[0];
    return (unsigned char)(((fmt & 0x3Fu) != 0u) ? 3u : 4u);
}

static unsigned char frame_data_len(const hckline_t HCKL_FAR *k)
{
    unsigned char fmt = k->rx[0];
    if ((fmt & 0x3Fu) != 0u) {
        return (unsigned char)(fmt & 0x3Fu);
    }
    return k->rx[3];
}

static unsigned char checksum(const unsigned char HCKL_FAR *p, unsigned int n)
{
    unsigned int i;
    unsigned char c = 0u;
    for (i = 0u; i < n; i++) {
        c = (unsigned char)(c + p[i]);
    }
    return c;
}

/* Queue a reply carrying the given service payload. Addressed form, length in a
   separate byte when it does not fit in the format nibble. */
static void send_reply(hckline_t HCKL_FAR *k, const unsigned char HCKL_FAR *data, unsigned char n)
{
    /* STATIC, not a local: on the ME7.1.1 the user stack is 256 bytes with a
       margin of tens (me711_stack_proof), and this core is not re-entrant. */
    static unsigned char HCKL_FAR frame[HCKLINE_TX_MAX];
    unsigned int idx = 0u;
    unsigned int i;

    if (n <= 0x3Fu && (unsigned int)(3u + n + 1u) <= HCKLINE_TX_MAX) {
        frame[idx++] = (unsigned char)(0x80u | n);
        frame[idx++] = k->cfg.tester_addr;   /* reply target = tester */
        frame[idx++] = k->rsrc;               /* reply source = the address the tester used */
    } else if ((unsigned int)(4u + n + 1u) <= HCKLINE_TX_MAX) {
        frame[idx++] = 0x80u;                 /* addressed, len in byte */
        frame[idx++] = k->cfg.tester_addr;
        frame[idx++] = k->rsrc;
        frame[idx++] = n;
    } else {
        k->frames_bad++;
        return;
    }
    for (i = 0u; i < n; i++) {
        frame[idx++] = data[i];
    }
    frame[idx] = checksum(frame, idx);
    idx++;

    for (i = 0u; i < idx; i++) {
        tx_put(k, frame[i]);
    }
}

static void send_negative(hckline_t HCKL_FAR *k, unsigned char sid, unsigned char nrc)
{
#if HCKL_FAR_SET
    static unsigned char HCKL_FAR d[3];  /* no stack address into a far
                                            pointer (the 2.7T build) */
#else
    unsigned char d[3];
#endif
    d[0] = HCKLINE_SID_NEG;
    d[1] = sid;
    d[2] = nrc;
    send_reply(k, d, 3u);
    k->nak_sent++;
}

/* ------------------------------------------------------- service dispatch -- */
static void service(hckline_t HCKL_FAR *k, unsigned long now)
{
    unsigned char off = frame_data_off(k);
    unsigned char len = frame_data_len(k);
    const unsigned char HCKL_FAR *d = &k->rx[off];
    unsigned char sid;
    static unsigned char HCKL_FAR resp[HCKLINE_SIG_MAX + 16u];  /* not on the stack */
    const unsigned char *sig;
    unsigned char sig_len;
    unsigned int i;

    if (len < 1u) {
        k->frames_bad++;
        return;
    }
    sid = d[0];

    switch (sid) {
    case HCKLINE_SID_START_COMM:
        /* Comms already up via 5-baud; acknowledge idempotently. */
        resp[0] = (unsigned char)(HCKLINE_SID_START_COMM + HCKLINE_RESP_OFFSET);
        send_reply(k, resp, 1u);
        break;

    case HCKLINE_SID_START_DIAG:
        resp[0] = (unsigned char)(HCKLINE_SID_START_DIAG + HCKLINE_RESP_OFFSET);
        /* echo the session sub-function if present */
        if (len >= 2u) {
            resp[1] = d[1];
            send_reply(k, resp, 2u);
        } else {
            send_reply(k, resp, 1u);
        }
        break;

    case HCKLINE_SID_TESTER_PRES:
        resp[0] = (unsigned char)(HCKLINE_SID_TESTER_PRES + HCKLINE_RESP_OFFSET);
        send_reply(k, resp, 1u);
        break;

    case HCKLINE_SID_IDENTIFY:
        /* Require the "HC" magic so this cannot answer on a partial match. */
        if (len < 3u || d[1] != 'H' || d[2] != 'C') {
            send_negative(k, sid, HCKLINE_NRC_FMT);
            break;
        }
        sig = (k->cfg.sig != 0) ? k->cfg.sig : HCKLINE_DEFAULT_SIG;
        sig_len = (k->cfg.sig != 0) ? k->cfg.sig_len
                                    : (unsigned char)sizeof(HCKLINE_DEFAULT_SIG);
        if (sig_len > HCKLINE_SIG_MAX) {
            sig_len = HCKLINE_SIG_MAX;
        }
        resp[0] = (unsigned char)(HCKLINE_SID_IDENTIFY + HCKLINE_RESP_OFFSET);
        for (i = 0u; i < sig_len; i++) {
            resp[1u + i] = sig[i];
        }
        send_reply(k, resp, (unsigned char)(1u + sig_len));
        k->identified = 1u;     /* the identity gate is now open */
        break;

    case HCKLINE_SID_GOFAST:
        /* Identity gate: never switch baud on an unidentified ECU. */
        if (!k->identified) {
            send_negative(k, sid, HCKLINE_NRC_COND_WRONG);
            break;
        }
        if (len < 2u) {
            send_negative(k, sid, HCKLINE_NRC_FMT);
            break;
        }
        if (d[1] != HCKLINE_BAUD_10400 && d[1] != HCKLINE_BAUD_57600 &&
            d[1] != HCKLINE_BAUD_124800 && d[1] != HCKLINE_BAUD_115200) {
            send_negative(k, sid, HCKLINE_NRC_SUBF_NOT_SUP);
            break;
        }
#ifdef HCKLINE_NO_115200
        /* A 24 MHz CPU cannot make 115200 (S0BG 5 = 125000, 6 = 107143,
           both ~8 % off): refuse it BEFORE the positive answer, so the
           tester keeps the line at the old rate instead of switching into a
           rate this ECU can only miss (2026-10-24, the 2.7T ME7.1 board). */
        if (d[1] == HCKLINE_BAUD_115200) {
            send_negative(k, sid, HCKLINE_NRC_SUBF_NOT_SUP);
            break;
        }
#endif
        /* Positive response at the OLD baud, THEN (once drained) the switch. */
        resp[0] = (unsigned char)(HCKLINE_SID_GOFAST + HCKLINE_RESP_OFFSET);
        resp[1] = d[1];
        send_reply(k, resp, 2u);
        k->baud_pending = 1u;
        k->baud_code = d[1];
        break;

    case HCKLINE_SID_STOP_COMM:
        resp[0] = (unsigned char)(HCKLINE_SID_STOP_COMM + HCKLINE_RESP_OFFSET);
        send_reply(k, resp, 1u);
        /* Return to idle after the reply drains; the target sees tx go empty
           and the state is already SESSION->IDLE-bound. Simplest correct
           behaviour: go idle now; the queued reply still drains from the FIFO. */
        enter(k, HCKLINE_ST_IDLE, now);
        k->identified = 0u;
        break;

    default:
#ifdef HCKLINE_EXT
        /* the target's own services (VAG ID / fault codes / measuring blocks
           for a VCDS-style tester); 0 = not one of them */
        sig_len = hckline_ext(d, len, resp);
        if (sig_len != 0u) {
            send_reply(k, resp, sig_len);
            break;
        }
#endif
        send_negative(k, sid, HCKLINE_NRC_SVC_NOT_SUPP);
        break;
    }
}

/* One bad frame in SESSION. Only a complete, addressed, checksum-valid
   frame refreshes P3 now; a run of HCKLINE_BAD_RUN_MAX bad ones means the
   tester is gone or talking at another rate, and the session ends at once so
   the target can give the line back to TunerStudio. */
static void session_bad(hckline_t HCKL_FAR *k, unsigned long now)
{
    rx_reset(k);
    k->frames_bad++;
    if (k->bad_run != 0u && elapsed(now, k->t_bad) < HCKLINE_BAD_BURST_US) {
        return;                 /* the same burst */
    }
    k->t_bad = now;
    if (++k->bad_run >= HCKLINE_BAD_RUN_MAX) {
        k->bad_run = 0u;
        k->identified = 0u;
        k->sess_drops++;
        enter(k, HCKLINE_ST_IDLE, now);
    }
}

/* ============================================================= public API == */
void hckline_default_cfg(hckline_cfg_t HCKL_FAR *cfg)
{
    cfg->addr        = 0x01u;   /* OEM PROVEN: the only slow-init record here  */
    cfg->sync        = 0x55u;   /* OEM PROVEN                                  */
    cfg->kb1         = 0xEFu;   /* OEM PROVEN                                  */
    cfg->kb2         = 0x8Fu;   /* OEM PROVEN                                  */
    cfg->ecu_addr    = 0x01u;   /* physical KWP address of the engine ECU      */
    cfg->tester_addr = 0xF1u;   /* conventional external-tester address        */
    cfg->ecu_addr_alt = 0x10u;  /* the address every ME7 tester (VCDS) uses for the engine ECU */

    cfg->w1_us       = 60000uL; /* ISO 14230 W1 min                           */
    cfg->w2_us       = 5000uL;  /* ISO 14230 W2 min                           */
    cfg->w3_us       = 1000uL;  /* ISO 14230 W3 (0..20 ms); small             */
    /* ISO 14230 W4 is 50 ms at most, but the tester's clock is a Windows sleep
       behind USB (2026-11-05, 018DC car: LibreTune's 70 came late, the ECU
       restarted with 55 three entries in a row). Late is harmless: nothing
       else can answer here, and a wrong byte still restarts at once. */
    cfg->w4_us       = 200000uL;
    cfg->p2_us       = 50000uL; /* generous request->response ceiling         */
    cfg->p3_us       = 5000000uL;/* 5 s session inactivity -> idle             */

    cfg->kw1281      = 0u;      /* KWP2000 answers the 5-baud init unless the target asks for KW1281 */
    cfg->retries     = 1u;      /* OEM does one complement retry               */

    cfg->sig         = 0;       /* use HCKLINE_DEFAULT_SIG                     */
    cfg->sig_len     = 0u;
}

void hckline_init(hckline_t HCKL_FAR *k, const hckline_cfg_t HCKL_FAR *cfg)
{
    unsigned int i;
    unsigned char HCKL_FAR *p = (unsigned char HCKL_FAR *)k;
    for (i = 0u; i < sizeof(*k); i++) {
        p[i] = 0u;              /* no ?C_INIT on target: clear explicitly */
    }
#if HCKL_FAR_SET
    {   /* a byte copy: a FAR struct assignment calls Keil's near ?C_WCPYFF,
           which far code must never reach (it returns to the wrong segment) */
        const unsigned char HCKL_FAR *s = (const unsigned char HCKL_FAR *)cfg;
        unsigned char HCKL_FAR *d = (unsigned char HCKL_FAR *)&k->cfg;
        for (i = 0u; i < sizeof(*cfg); i++) {
            d[i] = s[i];
        }
    }
#else
    k->cfg = *cfg;
#endif
    k->state = HCKLINE_ST_IDLE;
    k->rsrc = k->cfg.ecu_addr;
}

void hckline_reset(hckline_t HCKL_FAR *k)
{
    k->state = HCKLINE_ST_IDLE;
    k->t_state = 0u;
    k->t_rx = 0u;
    rx_reset(k);
    tx_reset(k);
    k->identified = 0u;
    k->retry_used = 0u;
    k->baud_pending = 0u;
    k->baud_code = 0u;
}

void hckline_on_slow_init(hckline_t HCKL_FAR *k, unsigned char addr, unsigned long now_us)
{
    if (addr != k->cfg.addr) {
        k->wrong_addr++;
        return;                 /* not our address: stay dormant */
    }
    /* A fresh 5-baud attempt always restarts the handshake, even mid-session:
       the tester has power-cycled its adapter. */
    tx_reset(k);
    rx_reset(k);
    k->identified = 0u;
    k->retry_used = 0u;
    k->baud_pending = 0u;
    k->kwm = (unsigned char)(k->cfg.kw1281 != 0u);   /* 1 KW1281 only, 2 auto: KW1281 key bytes */
    enter(k, HCKLINE_ST_SYNC, now_us);
}

void hckline_on_fast_init(hckline_t HCKL_FAR *k, unsigned long now_us)
{
    tx_reset(k);
    rx_reset(k);
    k->identified = 0u;
    k->retry_used = 0u;
    k->baud_pending = 0u;
    k->bad_run = 0u;
    k->kwm = 0u;
    enter(k, HCKLINE_ST_FAST, now_us);
}

void hckline_on_rx(hckline_t HCKL_FAR *k, unsigned char b, unsigned long now_us)
{
    unsigned int total;

    if (k->state == HCKLINE_ST_COMPL) {
        /* Expect the tester complement of keybyte 2. */
        if (k->kwm && k->cfg.kw1281 == 2u && b == (unsigned char)(~k->cfg.kb2)) {
            /* AUTO: the key bytes were KW1281's (01 8A); a tester that answers with
               the complement of the KWP key byte (our tools: 0x70) is a KWP2000
               one - answer it as KWP. VCDS-Lite answers 0x75 (KW1281). */
            k->kwm = 0u;
            enter(k, HCKLINE_ST_ECU_COMPL, now_us);
        } else if (b == (unsigned char)(~(k->kwm ? 0x8Au : k->cfg.kb2))) {
            enter(k, HCKLINE_ST_ECU_COMPL, now_us);   /* send ~addr in tick */
        } else {
            /* Wrong complement: one retry (restart the handshake) then fail. */
            if (!k->retry_used && k->cfg.retries > 0u) {
                k->retry_used = 1u;
                enter(k, HCKLINE_ST_SYNC, now_us);
            } else {
                k->init_fail++;
                enter(k, HCKLINE_ST_IDLE, now_us);
            }
        }
        return;
    }

    if (k->state == HCKLINE_ST_KW) {
        kw_rx(k, b, now_us);
        return;
    }

    if (k->state == HCKLINE_ST_FAST) {
        /* FAST INIT: assemble frames until ONE valid StartCommunication. A
           bad header or checksum only restarts the frame - the tester may
           need a byte or two to align after its wake-up - and nothing but
           StartCommunication is answered (the window ends in tick()). */
        if (k->rx_len != 0u && elapsed(now_us, k->t_byte) > HCKLINE_STALE_US) {
            rx_reset(k);
        }
        k->t_byte = now_us;
        if (k->rx_len >= HCKLINE_RX_MAX) {
            rx_reset(k);
            return;
        }
        k->rx[k->rx_len++] = b;
        total = frame_total(k);
        if (total == 0xFFu) {
            rx_reset(k);
            return;
        }
        if (total == 0u || k->rx_len < total) {
            return;
        }
        if ((is_ours(k, k->rx[1]) || k->rx[1] == HCKLINE_FUNC_ADDR)
            && checksum(k->rx, total - 1u) == k->rx[total - 1u]
            && frame_data_len(k) >= 1u
            && k->rx[frame_data_off(k)] == HCKLINE_SID_START_COMM) {
#if HCKL_FAR_SET
            static unsigned char HCKL_FAR r[3];
#else
            unsigned char r[3];
#endif
            r[0] = (unsigned char)(HCKLINE_SID_START_COMM + HCKLINE_RESP_OFFSET);
            r[1] = k->cfg.kb1;
            r[2] = k->cfg.kb2;
            k->rsrc = is_ours(k, k->rx[1]) ? k->rx[1] : k->cfg.ecu_addr;
            rx_reset(k);
            send_reply(k, r, 3u);
            k->init_ok++;
            k->frames_ok++;
            k->bad_run = 0u;
            k->t_rx = now_us;
            enter(k, HCKLINE_ST_SESSION, now_us);
            return;
        }
        rx_reset(k);            /* not our StartCommunication */
        return;
    }

    if (k->state != HCKLINE_ST_SESSION) {
        /* Bytes arriving in any handshake state other than COMPL are noise
           (or our own un-swallowed echo, which the target must not feed us).
           Ignore them; do not let noise advance the machine. */
        return;
    }

    /* SESSION: assemble a KWP frame. */
    if (k->rx_len != 0u && elapsed(now_us, k->t_byte) > HCKLINE_STALE_US) {
        session_bad(k, now_us); /* a stale partial frame */
        if (k->state != HCKLINE_ST_SESSION) {
            return;
        }
    }
    k->t_byte = now_us;
    if (k->rx_len >= HCKLINE_RX_MAX) {
        session_bad(k, now_us); /* oversize: drop and resync */
        return;
    }
    k->rx[k->rx_len++] = b;

    total = frame_total(k);
    if (total == 0xFFu) {
        session_bad(k, now_us); /* malformed header (functional, bad len) */
        return;
    }
    if (total == 0u) {
        return;                 /* header not complete yet */
    }
    k->rx_need = (unsigned char)total;
    if (k->rx_len < k->rx_need) {
        return;                 /* still gathering */
    }

    /* Complete frame. Validate address and checksum. */
    if (!is_ours(k, k->rx[1])) {
        rx_reset(k);            /* not addressed to us */
        return;
    }
    if (checksum(k->rx, (unsigned int)(k->rx_need - 1u)) != k->rx[k->rx_need - 1u]) {
        session_bad(k, now_us);
        return;
    }

    k->frames_ok++;
    k->bad_run = 0u;
    k->t_rx = now_us;           /* P3 runs from the last VALID frame */
    k->rsrc = k->rx[1];         /* answer from the address the tester used */
    service(k, now_us);
    rx_reset(k);
}

void hckline_tick(hckline_t HCKL_FAR *k, unsigned long now_us)
{
    switch (k->state) {
    case HCKLINE_ST_SYNC:
        if (elapsed(now_us, k->t_state) >= k->cfg.w1_us) {
            tx_put(k, k->cfg.sync);
            enter(k, HCKLINE_ST_KB1, now_us);
        }
        break;

    case HCKLINE_ST_KB1:
        if (elapsed(now_us, k->t_state) >= k->cfg.w2_us) {
            tx_put(k, k->kwm ? 0x01u : k->cfg.kb1);
            enter(k, HCKLINE_ST_KB2, now_us);
        }
        break;

    case HCKLINE_ST_KB2:
        if (elapsed(now_us, k->t_state) >= k->cfg.w3_us) {
            tx_put(k, k->kwm ? 0x8Au : k->cfg.kb2);
            enter(k, HCKLINE_ST_COMPL, now_us);
        }
        break;

    case HCKLINE_ST_COMPL:
        if (elapsed(now_us, k->t_state) >= k->cfg.w4_us) {
            /* No complement in time: one retry, else fail to idle. */
            if (!k->retry_used && k->cfg.retries > 0u) {
                k->retry_used = 1u;
                enter(k, HCKLINE_ST_SYNC, now_us);
            } else {
                k->init_fail++;
                enter(k, HCKLINE_ST_IDLE, now_us);
            }
        }
        break;

    case HCKLINE_ST_ECU_COMPL:
        /* Send the ECU complement of the address (~addr), then the session is
           open. No W-timer here: the OEM sends it as soon as it has the tester
           complement. */
        if (k->kwm) {           /* KW1281: no ECU complement, the ident blocks follow */
            k->init_ok++;
            rx_reset(k);
            kw_start(k, now_us);
            break;
        }
        tx_put(k, (unsigned char)(~k->cfg.addr));
        k->init_ok++;
        rx_reset(k);
        k->t_rx = 0u;           /* P3 from the session's start until a frame */
        k->bad_run = 0u;
        enter(k, HCKLINE_ST_SESSION, now_us);
        break;

    case HCKLINE_ST_SESSION:
        /* P3 inactivity: if nothing has been received for p3_us, drop to idle.
           t_rx is 0 until the first byte; guard with t_state so a silent
           session still times out from when it opened. */
        {
            unsigned long ref = (k->t_rx != 0u) ? k->t_rx : k->t_state;
            if (elapsed(now_us, ref) >= k->cfg.p3_us) {
                k->identified = 0u;
                enter(k, HCKLINE_ST_IDLE, now_us);
            }
        }
        break;

    case HCKLINE_ST_KW:
        if (elapsed(now_us, k->t_rx) >= k->cfg.p3_us) {
            k->identified = 0u;
            enter(k, HCKLINE_ST_IDLE, now_us);
        }
        break;

    case HCKLINE_ST_FAST:
        if (elapsed(now_us, k->t_state) >= HCKLINE_FAST_WAIT_US) {
            k->init_fail++;     /* a wake-up without a StartCommunication */
            rx_reset(k);
            enter(k, HCKLINE_ST_IDLE, now_us);
        }
        break;

    default:
        break;                  /* IDLE, PRIVATE: nothing scheduled */
    }
}

unsigned char hckline_tx_pop(hckline_t HCKL_FAR *k, unsigned char *b)
{
    if (k->tx_tail == k->tx_head) {
        return 0u;
    }
    *b = k->tx[k->tx_tail];
    k->tx_tail = (unsigned char)((k->tx_tail + 1u) % HCKLINE_TX_MAX);
    return 1u;
}

unsigned char hckline_tx_busy(const hckline_t HCKL_FAR *k)
{
    return (unsigned char)(k->tx_tail != k->tx_head);
}

unsigned char hckline_take_baud(hckline_t HCKL_FAR *k, unsigned char *code)
{
    if (!k->baud_pending) {
        return 0u;
    }
    if (hckline_tx_busy(k)) {
        return 0u;              /* answer + echo must leave the wire first */
    }
    *code = k->baud_code;
    k->baud_pending = 0u;
    return 1u;
}

void hckline_enter_private(hckline_t HCKL_FAR *k)
{
    /* The UART is now at the negotiated rate and the K-line carries raw
       HaniCore/TunerStudio framing. The core stops touching the wire. */
    rx_reset(k);
    tx_reset(k);
    k->state = HCKLINE_ST_PRIVATE;
}
