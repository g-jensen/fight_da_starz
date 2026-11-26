#pragma once

#include "../shared/point.h"
#include "../shared/core.h"
#include "../shared/sprite.h"
#include "gameobject.h"
#include "resources.h"
#include "key_events.h"

typedef struct game_state {
    int stop;
    game_object *player;
    collidables_buf collidables;
    long long tick_start_mus;
    long long tick_end_mus;
    int fps;
} game_state;

void game_update(game_state *state, KeyEvent event);
void game_init(game_state* state, resources_ref *resources_ref);
