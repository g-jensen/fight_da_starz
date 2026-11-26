#include <stdio.h>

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

void render_state_to_window(game_state *state, window *window, grid *render_grid) {
    render_state_into_grid(state,render_grid);
    window_draw(window,render_grid);
}

void pace_tick(long start_time, long end_time) {
    static long duration;
	duration = (end_time - start_time);
    if (MUS_PER_TICK > duration) {
        musleep(MUS_PER_TICK - duration);
    }
}

KeyEvent read_event(long mus_read_timeout) {
	static optional_char c;
	c = terminal_read_char(mus_read_timeout);
	if (c.some) {
		return key_event_from_char(c.value);
	}
	return EVENT_NOOP;
}

// TODO: add option to hide these messages
void handle_terminal_size(int expected_rows, int expected_cols) {
    int terminal_rows, terminal_cols;
	if (terminal_get_size(&terminal_rows, &terminal_cols) == -1) {
        printf(
            "Couldn't read your terminal size. The expected terminal size is at least (%d,%d). Press ENTER to continue anyway.", 
            expected_rows, expected_cols
        );
        getchar();
    } else {
        #ifdef _DEV
        log_info("got terminal size: %dx%d\n", terminal_rows, terminal_cols);
        #endif
        if (terminal_rows < expected_rows || terminal_cols < expected_cols) {
            printf(
                "Your terminal is too small. A size of at least (%d,%d) is needed. You have (%d,%d). Press ENTER to continue anyway.",
                expected_rows, expected_cols, terminal_rows, terminal_cols
            );
            getchar();
        }
    }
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

    handle_terminal_size(window.rows, window.cols);
    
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
        game_update(&state, read_event(mus_read_timeout));
        render_state_to_window(&state,&window,&render_grid);
        pace_tick(start_time,get_time_mus());
    }

    return 0;
}