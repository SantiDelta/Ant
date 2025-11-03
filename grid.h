#ifndef GRID_H
#define GRID_H
#include "definitions.h"


typedef struct {
    int size;       // number of buckets
    int count;      // number of cells stored
    Cell **buckets;
} HashMap;

HashMap* create_map(int size);
Cell* grid_insert(HashMap *map, int x, int y, Object *object);
Cell* get_cell(HashMap *map, int x, int y);
int grid_remove(HashMap *map, int x, int y);
void free_map(HashMap *map);

#endif