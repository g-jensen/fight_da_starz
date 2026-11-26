#pragma once

#include <stdlib.h>

typedef enum KeyEvent  {
    EVENT_NOOP,
    EVENT_QUIT,
    EVENT_PLAYER_UP,
    EVENT_PLAYER_LEFT,
    EVENT_PLAYER_RIGHT,
} KeyEvent;

#define KEY_MIN ' '
#define KEY_MAX '~'
#define IS_KEY(c) (KEY_MIN <= c && c <= KEY_MAX)
// ascii ' ' to '~', plus CTRL+C and NOOP (still need to support arrow keys, etc)
#define EVENTS_COUNT ((1+KEY_MAX-KEY_MIN) + 2)
#define KEY(c) c-KEY_MIN
#define KEY_CTRL_C KEY_MAX-KEY_MIN+1
#define KEY_NOOP EVENTS_COUNT-1

extern KeyEvent KEY_EVENT_MAP[EVENTS_COUNT];

KeyEvent key_event_from_char(char c);