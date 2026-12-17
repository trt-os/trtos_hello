// Draws a box with "trtos!" on /dev/fb0.
#include <stdint.h>
#include "trtos_abi.h"

__attribute__((import_module("env"), import_name("trtos_syscall")))
extern int trtos_syscall(int nr, int a, int b, int c, int d, int e);
#define SYS(nr, a, b, c) trtos_syscall(TRTOS_SYS_##nr, (int)(a), (int)(b), (int)(c), 0, 0)

#define W 640
#define H 480
#define RGB(r, g, b) (0xff000000u | (b) << 16 | (g) << 8 | (r))   // memory order R,G,B,A
static uint32_t px[W * H];

static void rect(int x, int y, int w, int h, uint32_t c) {
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++) px[j * W + i] = c;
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
    const int s = 12, tw = 6 * 6 * s - s;
    int size[2];
    int fd = SYS(openat, TRTOS_AT_FDCWD, "/dev/fb0", TRTOS_O_WRONLY);
    if (fd < 0 || SYS(ioctl, fd, TRTOS_FBIOGET_SIZE, size) < 0 || size[0] != W || size[1] != H)
        SYS(exit, 1, 0, 0);
    rect(0, 0, W, H, RGB(0, 0, 0));
    rect(80, 150, 480, 180, RGB(255, 255, 255));
    rect(86, 156, 468, 168, RGB(20, 40, 90));
    for (int n = 0; n < 6; n++)
        for (int y = 0; y < 7; y++)
            for (int x = 0; x < 5; x++)
                if (text[n][y] >> (4 - x) & 1)
                    rect((W - tw) / 2 + (n * 6 + x) * s, (H - 7 * s) / 2 + y * s, s, s, RGB(255, 255, 255));
    SYS(write, fd, px, sizeof px);
    SYS(close, fd, 0, 0);
    SYS(exit, 0, 0, 0);
}
