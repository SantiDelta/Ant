#include <stdio.h>
#include <stdlib.h>
#include "grid.h"

#define LOAD_FACTOR 0.7

unsigned int hash(int x, int y, int size) {
    unsigned long long hx = (unsigned long long)x * 73856093ULL;
    unsigned long long hy = (unsigned long long)y * 19349663ULL;
    return (unsigned int)((hx ^ hy) % (unsigned long long)size);
}

HashMap* create_map(int size) {
    HashMap *map = malloc(sizeof(HashMap));
    map->size = size;
    map->count = 0;
    map->buckets = calloc(size, sizeof(Cell*));
    return map;
}

static void resize_map(HashMap *map) {
    int new_size = map->size * 2;
    Cell **new_buckets = calloc(new_size, sizeof(Cell*));

    for (int i = 0; i < map->size; i++) {
        Cell *c = map->buckets[i];
        while (c) {
            Cell *next = c->next;
            unsigned int h = hash(c->x, c->y, new_size);
            c->next = new_buckets[h];
            new_buckets[h] = c;
            c = next;
        }
    }

    free(map->buckets);
    map->buckets = new_buckets;
    map->size = new_size;
}

Cell* grid_insert(HashMap *map, int x, int y, Object *object) {
    if ((double)(map->count + 1) / map->size > LOAD_FACTOR) {
        resize_map(map);
    }

    unsigned int h = hash(x, y, map->size);
    Cell *c = map->buckets[h];

    while (c) {
        if (c->x == x && c->y == y) {
            c->object = object;
            return c;
        }
        c = c->next;
    }

    Cell *new_cell = malloc(sizeof(Cell));  // <-- this was missing
    new_cell->x = x;
    new_cell->y = y;
    new_cell->object = object;
    new_cell->next = map->buckets[h];
    map->buckets[h] = new_cell;
    map->count++;
    return new_cell;
}

Cell* get_cell(HashMap *map, int x, int y) {
    unsigned int h = hash(x, y, map->size);
    Cell *c = map->buckets[h];
    while (c) {
        if (c->x == x && c->y == y) return c;
        c = c->next;
    }
    return NULL;
}

int grid_remove(HashMap *map, int x, int y) {
    unsigned int h = hash(x, y, map->size);
    Cell *c = map->buckets[h];
    Cell *prev = NULL;

    while (c) {
        if (c->x == x && c->y == y) {
            if (prev) prev->next = c->next;
            else map->buckets[h] = c->next;
            free(c);
            map->count--;
            return 1;
        }
        prev = c;
        c = c->next;
    }
    return 0;
}

void free_map(HashMap *map) {
    for (int i = 0; i < map->size; i++) {
        Cell *c = map->buckets[i];
        while (c) {
            Cell *tmp = c;
            c = c->next;
            if (tmp->object) {
                free(tmp->object);
            }
            free(tmp);
        }
    }
    free(map->buckets);
    free(map);
}