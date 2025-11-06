#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

// if you use raw mode, restore it on fatal error
extern struct termios orig_termios;

void die(const char *msg) {
    perror(msg);
    exit(1);
}
