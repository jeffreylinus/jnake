#include <termios.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "setup.h"
#include "utils.h"

struct termios orig_termios;

void disableRawMode() {
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) != 0)
        die("tcsetattr error");
}

void enableRawMode(){
    if (tcgetattr(STDIN_FILENO, &orig_termios) != 0)
        die("tcgetattr error");
    atexit(disableRawMode);

    struct termios raw = orig_termios;
    cfmakeraw(&raw);
    raw.c_cc[VMIN]  = 0;
    raw.c_cc[VTIME] = 1;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) != 0)
        die("tcgetattr error");
}
