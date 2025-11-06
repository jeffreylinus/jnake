#ifndef UPDATE_H
#define UPDATE_H

#include <stdbool.h>

enum game_state {
    OVER,
    WINNING,
    QUIT,
    IN_PROGRESS,
};

struct V2i {
    int x;
    int y;
};

struct V2i_Node {
    struct V2i v;
    struct V2i_Node *next;
};


struct state {
    struct V2i direction;
    enum game_state state;
    int board_size;
    int score;
    struct V2i_Node *head;
    bool **free_cells;
    struct V2i food;
};

struct state *init_state(int board_size);
void update_state(char c, struct state *s);

bool oob_check(struct state *s);


#endif