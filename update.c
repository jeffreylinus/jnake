#include "update.h"
#include "consts.h"

#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define UP 0, -1
#define DOWN 0, 1
#define LEFT -1, 0
#define RIGHT 1, 0
struct V2i init_V2i(int x, int y);
struct V2i_Node *init_node(struct V2i p);

bool oob_check(struct state *s) {
    //todo
}

void clear_free_array(struct state *s){
    for (int i = 0; i < s->board_size; i++){
        for (int j = 0; j < s->board_size; j++)
            s->free_cells[i][j] = true;
    }   
}

// ---------------------------------- destructors
void free_V2i_Node(struct V2i_Node *node) {
    free(node);
}


// ---------------------------------- updaters
void update_free_array(struct state *s){
    if (s->head == NULL)
        return;
    clear_free_array(s);
    struct V2i_Node *cursor = s->head;
    while (cursor != NULL) {
        int j = cursor->v.x;
        int i = cursor->v.y;
        s->free_cells[i][j] = false;
        cursor = cursor->next;
    }
}

void switch_direction(char c, struct state *s){
    struct V2i new_dir = s->direction;
    switch (c)
    {
    case 'w':
        new_dir = init_V2i(UP);
        break;
    case 'a':
        new_dir = init_V2i(LEFT);
        break;
    case 's':
        new_dir = init_V2i(DOWN);
        break;
    case 'd':
        new_dir = init_V2i(RIGHT);
        break;
    case 'c':
        s->state = QUIT;
        break;
    default:
        break;
    };
    if (new_dir.x + s->direction.x != 0 || new_dir.y + s->direction.y != 0)
        s->direction = new_dir;
}

static inline bool check_out_of_bounds(struct state *s, struct V2i vec){
    return ( vec.x >= s->board_size || vec.y >= s->board_size || vec.x < 0 || vec.y < 0 );
}

bool head_against_body(struct state *s) {
    for (struct V2i_Node *cur = s->head->next; cur; cur = cur->next)
        if (s->head->v.x == cur->v.x && s->head->v.y == cur->v.y)
            return true;
    return false;
}


bool check_collision(struct state *s){
    if (check_out_of_bounds(s, s->head->v))
        return true;
    if (head_against_body(s))
        return true;
    return false;
}

void check_end(struct state *s){
    if (check_collision(s)) {
        s->state = OVER;
        return;
    }
    if (s->score == (s->board_size * s->board_size)) {
        s->state = WINNING;
        return;
    }
}

bool check_consumption(struct state *s) {
    if (s->food.x == s->head->v.x && s->food.y == s->head->v.y){
        s->food.x = -1;
        s->food.y = -1;
        s->score += 1;
        return true;
    }
    return false;
}

void update_body(struct state *s){
    struct V2i next = init_V2i(s->head->v.x + s->direction.x,
                               s->head->v.y + s->direction.y);
    struct V2i_Node *newHead = init_node(next);
    newHead->next = s->head;
    s->head = newHead;

    if (!check_consumption(s)) {
        struct V2i_Node *prev = NULL, *cur = s->head;
        while (cur->next) { prev = cur; cur = cur->next; }
        if (prev) { prev->next = NULL; free_V2i_Node(cur); }
    }
}



// ---------------------------------- init
struct V2i init_V2i(int x, int y) {
    struct V2i p;
    p.x = x;
    p.y = y;
    return p;
}

void new_apples(struct state *s) {
    int num_cells = s->board_size * s->board_size;
    if (s->food.x != -1 || s->score == num_cells)
        return;
    int point = rand() % (num_cells - s->score);
    for (int i = 0; i < s->board_size; i++){ 
        for (int j = 0; j < s->board_size; j++) {
            if (s->free_cells[i][j] == true){
                if (point == 0){
                    s->food = init_V2i(j, i);
                    return;
                }
                point -= 1;
            }
        }
    }
    return;
}

struct V2i_Node *init_node(struct V2i p){
    struct V2i_Node *n = malloc(sizeof(struct V2i_Node));
    n->next = NULL;
    n->v = p;
    return n;
}

struct V2i_Node *init_body(size_t snake_size, struct V2i head_coord){
    if (snake_size == 0)
        return NULL;
    
    struct V2i_Node *head = init_node(head_coord);
    struct V2i_Node *cursor = head;
    for (int i = 1; i < snake_size; i++){
        struct V2i_Node *nxt = init_node(init_V2i(head_coord.x, head_coord.y + i));
        cursor->next = nxt;
        cursor = nxt;
    }
    return head;
}

void init_free_array(struct state *s){
    s->free_cells = malloc(sizeof(bool *) * s->board_size);
    for (int i = 0; i < s->board_size; i++){
        s->free_cells[i] = calloc(s->board_size, sizeof(bool));
        for (int j = 0; j < s->board_size; j++)
            s->free_cells[i][j] = true;
    }   
}

struct state *init_state(int board_size){
    struct state *s= malloc(sizeof(struct state));
    s->board_size = board_size;
    s->direction = init_V2i(UP);
    s->state = IN_PROGRESS;
    srand(time(NULL));
    init_free_array(s);
    s->head = init_body(SNAKE_SIZE_START, init_V2i(board_size / 2, board_size / 2));
    s->score = SNAKE_SIZE_START;
    s->food = init_V2i(-1, -1);
    update_free_array(s);
    new_apples(s);
    return s;
}


// ---------------------------------- main

void update_state(char c, struct state *s){
    switch_direction(c, s);
    if (s->state == QUIT)
        return;
        
    update_body(s);

    if (check_collision(s)) { s->state = OVER; return; }

    update_free_array(s);
    if (s->score == s->board_size * s->board_size) { s->state = WINNING; return; }

    new_apples(s);
}
