#ifndef DEFINITIONS_H
#define DEFINITIONS_H


typedef enum {
    ANT,
    FOOD,
    NEST
} ObjectType;


//objects to be interacted with
typedef struct {
    char *type_name;
    ObjectType type;
    union {
        struct {
            char *species;
            char *ant_type;
            int amount;
            int nest_id;
        } ant_group;
        struct {
            int food_value;
        } food;

        struct{
            int nest_id;
            int food_stocked;
        } nest;
    } data;
} Object;

//cells in grid
typedef struct Cell Cell;
struct Cell {
    int x;
    int y;
    Object *object;
    Cell *next;
};
#endif