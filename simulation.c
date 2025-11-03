#include <stdio.h>
#include <stdlib.h>
#include "grid.h"
#include "heap.h"
#include <time.h>
#include <time.h>
#include <unistd.h>



int *random_coords(int lower_bound,int upper_bound){//need to collision check for this and food so same x and y dont repeat in the hash map
    int *pos = malloc(sizeof(int)*2);
    int x = rand() % (upper_bound - lower_bound + 1) + lower_bound;
    int y = rand() % (upper_bound - lower_bound + 1) + lower_bound;
    pos[0] = x;
    pos[1] = y;
    return pos;
}


int create_nest(HashMap *grid, int amount,int lower_bound,int upper_bound){
    int x,y;
    for (int i = 0; i < amount; i++){
        Object *obj = malloc(sizeof(Object));
        int *pos = random_coords(lower_bound,upper_bound);
        x = pos[0];
        y = pos[1];
        free(pos); 
        obj->type = NEST;
        obj->data.nest.nest_id = i;
        grid_insert(grid, x, y, obj);
    }
    return 0;
}


int random_food_placement(HashMap *grid,int amount, int lower_bound, int upper_bound){
    int max_food_value = 10;
    int min_food_value = 1;
    int x,y;
    for (int i = 0; i < amount; i++) {
        int *pos = random_coords(lower_bound,upper_bound);
        x = pos[0];
        y = pos[1];
        free(pos);
        int food_value = rand() % (max_food_value - min_food_value + 1) + min_food_value;
        Object *obj = malloc(sizeof(Object));
        obj->type = FOOD;
        obj->data.food.food_value = food_value;
        obj->type_name = "Food";
        grid_insert(grid, x, y, obj);
    }
    return 0;
}


int random_ant_placement(HashMap *grid, int amount, int lower_bound, int upper_bound){
    int x,y;
    for (int i = 0; i < amount; i++){
        Object *obj = malloc(sizeof(Object));
        int *pos = random_coords(lower_bound,upper_bound);
        x = pos[0];
        y = pos[1];
        free(pos); 
        obj->type = ANT;
        obj->data.ant_group.species = "a";
        obj->data.ant_group.ant_type = "Worker";
        obj->data.ant_group.amount = 150;
        obj->data.ant_group.nest_id = 0;
        grid_insert(grid, x, y, obj);
    }
    return 0;
}


void print_grid(HashMap *map) {
    for (int i = 0; i < map->size; i++) {
        Cell *c = map->buckets[i];
        while (c) {
            Object *obj = c->object;
            if (!obj) { 
                c = c->next; 
                continue; 
            }
            if (obj->type == ANT) {
                printf("Ant %s %s at (%d,%d)\n",
                       obj->data.ant_group.species,
                       obj->data.ant_group.ant_type,
                       c->x, c->y);
            } else if (obj->type == FOOD) {
                printf("Food value %d at (%d,%d)\n",
                       obj->data.food.food_value,
                       c->x, c->y);
            }
            else if (obj->type == NEST){
                printf("Nest id %d at (%d,%d)\n",
                    obj->data.nest.nest_id,
                    c->x, c->y);
            }
            c = c->next;
        }
    }
}

Object *empty_object() {
    Object *obj = malloc(sizeof(Object));
    obj->type_name = NULL;   // no type name yet
    obj->type = FOOD;        // or any default type
    obj->data.food.food_value = 0;  // initialize union field
    return obj;
}

bool grid_borders(int x,int y,int size){
    return(x >= 0 && x <= size && y >=0 && y <= size);
}

int heuristic(int x, int y, int goal_x, int goal_y){
    return abs(x - goal_x) + abs(y - goal_y);
}



int *A_star(int *start, int* goal, int grid_size){ 
    // should work but need to fix visting so it work correctly, now seems to be repeating
    int directions[4][2] = {
    {0, 1},
    {0, -1},
    {1, 0},
    {-1, 0}  
    };

    
    MinHeap* f_g_n = create_heap(10);
    Node start_pos;
    start_pos.x = start[0];
    start_pos.y = start[1];
    start_pos.f = 1;
    start_pos.g = 0;
    heap_push(f_g_n,start_pos);
    HashMap *visited = create_map(10);
    while (!is_empty_heap(f_g_n)){

        Node current_node = heap_pop(f_g_n);
        if (get_cell(visited, current_node.x, current_node.y) != NULL) {
                printf("%d ", current_node.x);
                printf("%d ", current_node.y);
            continue; // rework in to the lowest g(n) so we get the lowest distance + heurestic as g(n) = array of arrays x,y abt 4MB only apparently
        }
        grid_insert(visited,current_node.x,current_node.y,empty_object());
        if (current_node.x == goal[0] && current_node.y == goal[1]){
            printf("found"); 
            return goal;
        }

        for (int i = 0;i< 4;i++){
            int n_x = current_node.x+directions[i][0];
            int n_y = current_node.y+directions[i][1];
            if (get_cell(visited,n_x,n_y) == NULL && grid_borders(n_x,n_y,grid_size) ) {
                Node new_node;
                new_node.x = n_x;
                new_node.y = n_y;
                new_node.g = current_node.g+1;
                new_node.f = new_node.g+heuristic(n_x,n_y,goal[0],goal[1]);
                heap_push(heap,new_node);
            }
        }
    }

}

int run_simulation(void){
    struct timespec start, now;
    clock_gettime(CLOCK_MONOTONIC, &start);

    while (1) {
        clock_gettime(CLOCK_MONOTONIC, &now);
        double elapsed = (now.tv_sec - start.tv_sec)
                       + (now.tv_nsec - start.tv_nsec) / 1e9;

        if (elapsed >= 1.0) {  // every 1 second
            printf("One second passed\n");
            start = now;        // reset timer
        }

        usleep(10000); // prevent 100% CPU (10 ms pause)
    }
    return 0;
}


int main(void) {
    int size = 1000;
    HashMap *grid = create_map(size); // choose number of buckets
    srand(time(NULL));
    random_food_placement(grid,10,1,size);
    random_ant_placement(grid,1,1,size);
    create_nest(grid,1,1,size);
    Cell *c = get_cell(grid, 10, 20);
    int start[2] = {0,0};
    int goal[2] = {500,500};
    int *a = A_star(start,goal,size);
    printf("%d ",a[0]);
    printf("%d ",a[1]);
    print_grid(grid);
    free_map(grid);
    return 0;
}