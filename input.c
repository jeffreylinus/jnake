#include <stdio.h>
#include <unistd.h>
#include <poll.h>
#include "input.h"
#include "utils.h"


char readChar() {
    struct pollfd poll_in = {
        .fd = STDIN_FILENO,
        .events = POLLIN,
        .revents = 0
    };
    int poll_ret = poll(&poll_in, READ_LENGTH, READ_TIMEOUT);
    if (poll_ret == -1)
        die("poll failure");
    
    
    if (poll_ret > 0 && poll_in.revents & POLLIN) {
        char c = '\0';
        if (read(STDIN_FILENO, &c, READ_LENGTH) < 0)
            die("Read Error");
        return c;
    }
    return '\0';
    
}