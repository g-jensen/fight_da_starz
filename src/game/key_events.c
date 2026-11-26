#include "key_events.h"
#include "../shared/core.h"

KeyEvent KEY_EVENT_MAP[EVENTS_COUNT] = {
    [KEY(' ')]		= EVENT_PLAYER_UP,
    [KEY('w')]		= EVENT_PLAYER_UP,
    [KEY('a')]		= EVENT_PLAYER_LEFT,
    [KEY('d')]		= EVENT_PLAYER_RIGHT,
    [KEY_CTRL_C]	= EVENT_QUIT,
    [KEY_NOOP]		= EVENT_NOOP,
};

size_t char_to_event_index(char c) {
    if (IS_KEY(c)) {
        return KEY(c);
    }
	if (c == CTRL_KEY('c')) { // can be generalized?
		return KEY_CTRL_C;
	}
    return KEY_NOOP;
}

KeyEvent key_event_from_char(char c) {
	return KEY_EVENT_MAP[char_to_event_index(c)];
}