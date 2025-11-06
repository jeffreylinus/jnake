#ifndef RENDER_H
#define RENDER_H

#include "update.h"

struct frame_buffer;

struct window_info {
    int rows;
    int columns;
};

struct window_info initWindowInfo();

struct frame_buffer *init_frame_buffer(size_t size);
void updateWindowInfo(struct window_info *w);
void render_init(void);
void render(struct state *s, struct frame_buffer *f);

#endif