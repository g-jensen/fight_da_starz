#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "render.h"
#include "../shared/sprite.h"

color_param DEFAULT_COLOR_PARAMS[1] = {0};
color DEFAULT_COLOR = {.params = DEFAULT_COLOR_PARAMS, .length = 1};

int render_grid_create(grid *grid, int rows, int cols) {
    grid_mmap(grid, rows, cols);
    grid_fill(grid, DEFAULT_CHAR, &DEFAULT_COLOR);
    return 0;
}

void place_char(ipoint p, grid *grid, char c, color *color) {
    if(!(p.x >= grid->cols || p.y >= grid->rows || p.x < 0 || p.y < 0)){
        grid_set(grid, p.y, p.x, c, color);
    }
}

void place_sprite(ipoint rendered_position, grid *grid, sprite *sprite) {
    ipoint position = {0,0};

    for(size_t i = 0; i < sprite->design.length; i++) {
        if(sprite->design.content[i] == '\n') {
            position.y++;
            position.x = 0;
            continue;
        } else if (sprite->design.content[i] == ' ') {
            position.x++;
            continue;
        }
        place_char(ipoint_sub(ipoint_add(rendered_position, position), sprite->offset), grid, sprite->design.content[i], sprite->color);
        position.x++;
    }
}

ipoint render_position(ipoint p, ipoint center_position, ipoint real_player_position) {
    return ipoint_sub(ipoint_add(p, center_position), real_player_position);
}

void render_format(grid *grid, ipoint position, char* dest, int maxlen, char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsnprintf(dest,maxlen,fmt,args);
    va_end (args);
    sprite sprite = {
        .design = {.content = dest, .length = strlen(dest)}, 
        .offset = {.x = 0, .y = 0},
        .color = &DEFAULT_COLOR
    };
    place_sprite(position, grid, &sprite);
}

void render_state_into_grid(game_state *state, grid *grid) {
    grid_fill(grid, DEFAULT_CHAR, &DEFAULT_COLOR);

    ipoint center_position = floor_ipoint((fpoint){.x = grid->cols/2.f, .y = grid->rows/2.f});
    fpoint player_position = state->player->position;
    ipoint player_rendered_position = center_position;

    for (size_t i = 0; i < state->collidables.length; i++) {
        if (&state->collidables.buffer[i] == state->player) {
            continue;
        }
        fpoint object_position = state->collidables.buffer[i].position;
        ipoint rendered_position = render_position(floor_ipoint(object_position), center_position, floor_ipoint(player_position));
        place_sprite(rendered_position, grid, state->collidables.buffer[i].sprite);
    }

    place_sprite(player_rendered_position, grid, state->player->sprite);

    char fps[32];
    render_format(grid,(ipoint){.x=1,.y=1},fps,32,"FPS: %d",state->fps);

    char pos[32];
    render_format(grid,(ipoint){.x=1,.y=2},pos,32,"POS: (%f,%f)",state->player->position.x,state->player->position.y);

    char vel[32];
    render_format(grid,(ipoint){.x=1,.y=3},vel,32,"VEL: (%f,%f)",state->player->velocity.x,state->player->velocity.y);
    
    char acc[32];
    render_format(grid,(ipoint){.x=1,.y=4},acc,32,"ACC: (%f,%f)",state->player->acceleration.x,state->player->acceleration.y);

    grid_add_border(grid, &DEFAULT_COLOR);
}