#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>

#include "input.h"
#include "render.h"
#include "setup.h"
#include "update.h"

void mainLoop(struct state *s, struct frame_buffer *f){
    char c = readChar();
    update_state(c, s);
    if (s->state != IN_PROGRESS) return;
    render(s, f);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: ./jnake <board_size> <framerate>");
        return 1;
    }

    char *end_one;
    char *end_two;
    char *arg_size = argv[1];
    char *arg_tickrate = argv[2];
    long board_size = strtol(arg_size, &end_one, 10);
    long tickrate = strtol(arg_tickrate, &end_two, 10);

    if (*end_one != '\0' || *end_two != '\0') {
        fprintf(stderr, "usage: ./jnake <board_size> <framerate>");
        return 1;
    }

    if (board_size < 5) {
        fprintf(stderr, "minimum board size is 5");
        return 1;
    }
    if (tickrate <= 0) {
        fprintf(stderr, "tickrate needs to be greater than 0");
        return 1;
    }

    useconds_t tick_us = 1000000u / tickrate;
    render_init();
    enableRawMode();
    struct frame_buffer *f = init_frame_buffer((size_t) board_size);
    struct state *s = init_state((int) board_size);
    while (s->state == IN_PROGRESS){
        mainLoop(s, f);
        usleep(tick_us);
    }
        
    return 0;
}