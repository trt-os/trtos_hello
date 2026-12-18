// Draws a box with "trtos!" in its window. A client of trtos_wm (protocol: trtos_wm.h): fd 0 = events, fd 1 = requests.
#include <stdint.h>
#include "trtos_sys.h"
#include "trtos_wm.h"

#define MAXW 2048
#define RGB(r, g, b) (0xff000000u | (b) << 16 | (g) << 8 | (r))   // memory order R,G,B,A
static uint32_t msg[4 + MAXW];                      // request header, then one row of pixels
static uint32_t *const line = msg + 4;              // so a row is sent with a single write

// fill the part of row y covered by a w*h rectangle at (x, y0), clipped to the window width W
static void span(int y, int W, int x, int y0, int w, int h, uint32_t c) {
    if (y < y0 || y >= y0 + h) return;
    for (int i = x < 0 ? 0 : x; i < x + w && i < W; i++) line[i] = c;
}

// 5x7 glyphs, one byte per row, bit 4 = leftmost
static const uint8_t T[7] = {0x08, 0x08, 0x1e, 0x08, 0x08, 0x09, 0x06};
static const uint8_t R[7] = {0x00, 0x00, 0x16, 0x19, 0x10, 0x10, 0x10};
static const uint8_t O[7] = {0x00, 0x00, 0x0e, 0x11, 0x11, 0x11, 0x0e};
static const uint8_t S[7] = {0x00, 0x00, 0x0f, 0x10, 0x0e, 0x01, 0x1e};
static const uint8_t X[7] = {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04};

__attribute__((export_name("trtos_start")))
void trtos_start(void) {
    static const uint8_t *const text[6] = {T, R, T, O, S, X};
    struct trtos_wm_msg ev;
    if (SYS(read, 0, &ev, 16) != 16 || ev.type != TRTOS_WM_EV_CONFIGURE || ev.a > MAXW) SYS(exit, 1, 0, 0);
    const int W = ev.a, H = ev.b;
    int s = W / 54 < H / 40 ? W / 54 : H / 40;          // glyph pixel size
    if (s < 1) s = 1;
    const int bw = 40 * s, bh = 15 * s, tw = 35 * s, edge = s / 2 + 1;
    const int bx = (W - bw) / 2, by = (H - bh) / 2;
    msg[0] = TRTOS_WM_REQ_PIXELS;
    msg[2] = 1;
    for (int y = 0; y < H; y++) {
        span(y, W, 0, 0, W, H, RGB(0, 0, 0));
        span(y, W, bx, by, bw, bh, RGB(255, 255, 255));
        span(y, W, bx + edge, by + edge, bw - 2 * edge, bh - 2 * edge, RGB(20, 40, 90));
        for (int n = 0; n < 6; n++)
            for (int gy = 0; gy < 7; gy++)
                for (int gx = 0; gx < 5; gx++)
                    if (text[n][gy] >> (4 - gx) & 1)
                        span(y, W, (W - tw) / 2 + (n * 6 + gx) * s, (H - 7 * s) / 2 + gy * s, s, s, RGB(255, 255, 255));
        msg[1] = y;
        SYS(write, 1, msg, (4 + W) * 4);
    }
    while (SYS(read, 0, &ev, 16) == 16 && ev.type != TRTOS_WM_EV_CLOSE);   // wait to be closed (or for the WM to go away)
    SYS(exit, 0, 0, 0);
}
