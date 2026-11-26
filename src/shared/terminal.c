#include <unistd.h>
#include <errno.h>
#include <stdio.h>

#include "terminal.h"
#include "raw_mode.h"
#include "sys.h"

#ifdef _DEV
#include "../shared/log.h"
#endif

void terminal_hide_cursor() {
    write(STDOUT_FILENO, HIDE_CURSOR, 6);
}

void terminal_show_cursor() {
    write(STDOUT_FILENO, SHOW_CURSOR, 6);
}

void terminal_reset_cursor() {
    write(STDOUT_FILENO, RESET_CURSOR, 3);
}

void terminal_clear_screen() {
    write(STDOUT_FILENO, CLEAR_SCREEN, 4);
    terminal_reset_cursor();
}

void terminal_init() {
    #ifdef _DEV
	log_info("initializing terminal...");
    #endif
    enable_raw_mode();
    terminal_hide_cursor();
    #ifdef _DEV
    log_raw("done\n");
    #endif
}

void terminal_shutdown() {
    terminal_show_cursor();
    terminal_clear_screen();
    disable_raw_mode();
}

optional_char terminal_read_char(long mus_timeout) {
    int nread;
    char c;
    nread = read_timeout(STDIN_FILENO, &c, 1, mus_timeout);
    if (nread == 0) return (optional_char){.some = 0};
    if (nread == -1 && errno != EAGAIN) die("terminal_read_char");
    return (optional_char){.some = 1, .value = c};
}

// TODO: add option to hide these alerts
void alert_terminal_size_fetch_error(int min_rows, int min_cols) {
    printf(
        "Couldn't read your terminal size. The expected terminal size is at least (%d,%d). Press ENTER to continue anyway.", 
        min_cols, min_rows
    );
    getchar();
}

void alert_terminal_too_small(int min_rows, int min_cols, int actual_rows, int actual_cols) {
    printf(
        "Your terminal is too small. A size of at least (%d,%d) is needed. You have (%d,%d). Press ENTER to continue anyway.",
        min_cols, min_rows, actual_cols, actual_rows
    );
    getchar();
}

int terminal_get_size(int *rows, int *cols, int min_rows, int min_cols) {
    if (get_terminal_size(rows, cols) == -1) {
        alert_terminal_size_fetch_error(min_rows, min_cols);
        return -1;
    }
    #ifdef _DEV
    log_info("got terminal size: %dx%d\n", *rows, *cols);
    #endif
    if (*rows < min_rows || *cols < min_cols) {
        alert_terminal_too_small(min_rows, min_cols, *rows, *cols);
        return -1;
    }
    return 0;
}