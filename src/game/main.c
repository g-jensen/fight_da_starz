#include "game.h"
#include "render.h"
#include "key_events.h"
#include "../shared/grid.h"
#include "../shared/window.h"
#include "../shared/sys.h"
#include "../shared/terminal.h"

#define MS_PER_TICK 34 // ticks per second = 1000/MS_PER_TICK
#define MUS_PER_TICK MS_PER_TICK * 1000

#define WINDOW_DRAWBUF_CAPACITY 256

#ifdef _DEV
#include "../shared/log.h"
#endif

void render_state_to_window(game_state *state, window *window, grid *render_grid, ipoint *grid_offset) {
    render_state_into_grid(state, render_grid);
    window_draw(window, render_grid, grid_offset);
}

void pace_tick(long start_time, long end_time) {
    static long duration;
	duration = (end_time - start_time);
    if (MUS_PER_TICK > duration) {
        musleep(MUS_PER_TICK - duration);
    }
}

KeyEvent read_key_event(long mus_read_timeout) {
	static optional_char c;
	c = terminal_read_char(mus_read_timeout);
	if (c.some) {
		return key_event_from_char(c.value);
	}
	return EVENT_NOOP;
}

int main() {
    #ifdef _DEV
    log_info("dev mode active!\n");
    #endif

    window window;
    window.rows = 25;
    window.cols = 100;
    window_mmap(&window, WINDOW_DRAWBUF_CAPACITY*sizeof(*window.drawBuf.b));
    #ifdef _DEV
    log_info("mapped window drawbuf with capacity: %d\n", WINDOW_DRAWBUF_CAPACITY);
    #endif

    int terminal_rows, terminal_cols;
    ipoint grid_offset = {.y=1};
    if (terminal_get_size(&terminal_rows, &terminal_cols, window.rows, window.cols) == 0) {
        grid_offset.x = (terminal_cols - window.cols)/2;
        grid_offset.y = (terminal_rows - window.rows)/2;
    }

    grid render_grid;
    grid_mmap(&render_grid, window.rows, window.cols);

    resources resources;
    resources_ref resources_ref = resources_load(&resources);
	#ifdef _DEV
    log_info("all resources loaded\n");
    #endif

    game_state state;
    game_init(&state, &resources_ref);
    long mus_read_timeout = 5000;
    long start_time;

    terminal_init();
    atexit(terminal_shutdown);
    while (!state.stop) {
        start_time = get_time_mus();
        game_update(&state, read_key_event(mus_read_timeout));
        render_state_to_window(&state, &window, &render_grid, &grid_offset);
        pace_tick(start_time,get_time_mus());
    }

    return 0;
}