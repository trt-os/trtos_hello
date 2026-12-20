// Demo window client made with trtos_trtui: a title, a counter and a button. Needs trtos_wm (run alone it exits 1).
#include "trtos_trtui.h"

static trtos_trtui_widget *count;
static int clicks;

static void on_click(trtos_trtui_widget *button, void *user) {
    char text[TRTOS_TRTUI_TEXT] = "CLICKS: ";
    char digits[12];
    int n = 0, i = 8;
    for (int v = ++clicks; v > 0; v /= 10) digits[n++] = '0' + v % 10;
    while (n > 0 && i < TRTOS_TRTUI_TEXT - 1) text[i++] = digits[--n];
    text[i] = 0;
    trtos_trtui_set_text(count, text);
}

__attribute__((export_name("trtos_start")))
void trtos_start(void) {
    if (trtos_trtui_open() < 0) SYS(exit, 1, 0, 0);
    trtos_trtui_widget *root = trtos_trtui_root();
    trtos_trtui_label(root, "TRTOS!", 2);
    count = trtos_trtui_label(root, "CLICKS: 0", 1);
    trtos_trtui_button(root, "CLICK ME", on_click, 0);
    SYS(exit, trtos_trtui_run(), 0, 0);
}
