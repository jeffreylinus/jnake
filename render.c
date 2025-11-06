#include <stdlib.h>
#include <stdio.h>

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "consts.h"
#include "render.h"
#include "update.h"
#include "utils.h"

#define BACKGROUND_CHAR '.'
#define BODY_CHAR '#'
#define HEAD_CHAR '@'
#define APPLE_CHAR 'O'

// ---------------------------------- terminal info

void _getTerminalSize(int *rows, int *cols){
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
        die("failed to get window size");
    } else {
      *cols = ws.ws_col;
      *rows = ws.ws_row;
    }
}

struct window_info initWindowInfo(){
    struct window_info w;
    _getTerminalSize(&w.rows, &w.columns);
    return w;
}

void updateWindowInfo(struct window_info *w) {
    _getTerminalSize(&(w->rows), &(w->columns));
}

struct frame_buffer {
    char **frame;
    size_t size;
};

// ---------------------------------- init

struct frame_buffer *init_frame_buffer(size_t size) {
    struct frame_buffer *f = malloc(sizeof(struct frame_buffer)); 
    f->size = size;
    f->frame = malloc((sizeof(char *)) * size);
    
    for (int i = 0; i < f->size; i++){
        f->frame[i] = malloc(sizeof(char) * size);
    }

    return f;
}

void free_frame_buffer();

// ---------------------------------- main

static inline void draw_background(struct frame_buffer *f) {
    for (size_t i = 0; i < f->size; i++){
        for (size_t j = 0; j < f->size; j++)
            f->frame[i][j] = '.';
    }
}

static inline void draw_snake(struct state *s, struct frame_buffer *f) {
    f->frame[s->head->v.y][s->head->v.x] = HEAD_CHAR;
    struct V2i_Node *cursor = s->head->next;
    while (cursor != NULL) {
        f->frame[cursor->v.y][cursor->v.x] = BODY_CHAR;
        cursor = cursor->next;
    }
}

static inline void draw_apple(struct state *s, struct frame_buffer *f) {
    f->frame[s->food.y][s->food.x] = APPLE_CHAR;
}


void draw_frame(struct state *s, struct frame_buffer *f) {
    draw_background(f);
    draw_snake(s, f);
    draw_apple(s, f);
}

// rendering

/* ---------------- render to terminal ---------------- */

static inline void ansi_hide_cursor(void) { fputs("\x1b[?25l", stdout); }
static inline void ansi_show_cursor(void) { fputs("\x1b[?25h", stdout); }
static inline void ansi_clear_screen(void) { fputs("\x1b[2J", stdout); }
static inline void ansi_home(void) { fputs("\x1b[H", stdout); }

/* Call once at program end */
void render_shutdown(void) {
    ansi_show_cursor();
}

/* Call once at program start */
void render_init(void) {
    setvbuf(stdout, NULL, _IONBF, 0);  // unbuffered for immediate updates
    ansi_hide_cursor();
    ansi_clear_screen();
    atexit(render_shutdown);
}

/* Draw the current state to terminal */
void render(struct state *s, struct frame_buffer *f) {
    draw_frame(s, f);

    ansi_home();
    for (size_t row = 0; row < f->size; row++) {
        fwrite(f->frame[row], 1, f->size, stdout);
        fputs("\r\n", stdout);  // CR then LF: return to col 0, then go down
    }
    fflush(stdout);
}


