#pragma once

#include "drawbuf.h"
#include "grid.h"
#include "../shared/core.h"
#include "../shared/point.h"

typedef struct window {
    int rows;
    int cols;
    draw_buf drawBuf;
} window;

int window_mmap(window *window, size_t window_drawbuf_capacity);
void window_draw(window *window, grid *grid, ipoint *terminal_size);