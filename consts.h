#ifndef CONSTS_H
#define CONSTS_H

#define ANSI_CLEAR_SCREEN     "\x1b[2J"
#define ANSI_CURSOR_HOME      "\x1b[H"
#define ANSI_CLEAR_LINE       "\x1b[2K"
#define ANSI_HIDE_CURSOR      "\x1b[?25l"
#define ANSI_SHOW_CURSOR      "\x1b[?25h"

#define WRITE_BUFFER_RESIZE_FACTOR 2
#define WRITE_BUFFER_INITIAL_SIZE 16
#define DEFAULT_BUFFER_INIT_SIZE 16
#define DEFAULT_BUFFER_RESIZE_FACTOR 2
#define SNAKE_SIZE_START 3

#define CTRL_KEY(k) ((k) & 0x1f)

#define EXIT_KEY CTRL_KEY('x')



#endif