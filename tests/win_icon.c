#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "goome.h"

int main(int argc, char **argv)
{
    int secs = argc > 1 ? atoi(argv[1]) : 4, clear = argc > 2 && !strcmp(argv[2], "clear"), err;
    goome *g = goome_open(&(goome_opts){.mode = GOOME_MODE_WINDOW, .title = "goome icon", .width = 200, .height = 120}, &err);
    if (!g) {
        printf("open %s\n", goome_strerror(err));
        return 1;
    }
    uint32_t px[24 * 16];
    for (int i = 0; i < 24 * 16; i++) px[i] = i % 24 < 12 ? 0xFFE5484Du : 0x802F7BF6u;
    goome_bitmap b;
    goome_bitmap_from_argb(px, 24, 16, &b);
    long start = goome_now_ms();
    int set = 0, cleared = 0;
    while (goome_now_ms() - start < secs * 1000L) {
        goome_event ev;
        for (int r = goome_poll(g, &ev, 30); r > 0; r = goome_poll(g, &ev, 0))
            if (ev.type == GOOME_CLOSE || ev.type == GOOME_QUIT) secs = 0;
        goome_canvas *c = goome_begin(g, 0);
        if (c) {
            goome_draw_rect(c, 0, 0, 200, 120, 0xFF203040);
            goome_end(g, c, NULL, 0);
        }
        if (!set) {
            int e = goome_window_icon(g, &b);
            printf("icon %s%s%s\n", goome_strerror(e), e ? " " : "", e ? goome_error(g) : "");
            fflush(stdout);
            set = 1;
        }
        if (clear && !cleared && goome_now_ms() - start > 1500) {
            printf("cleared %s\n", goome_strerror(goome_window_icon(g, NULL)));
            fflush(stdout);
            cleared = 1;
        }
    }
    goome_bitmap_free(&b);
    goome_close(g);
    printf("done\n");
    return 0;
}
