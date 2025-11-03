#ifndef HEAP_H
#define HEAP_H

typedef struct {
    int x, y;
    int f;
    int g;
} Node;

typedef struct {
    Node *data;
    int size;
    int capacity;
} MinHeap;

MinHeap* create_heap(int capacity);
void heap_push(MinHeap *heap, Node n);
Node heap_pop(MinHeap *heap);
int is_empty_heap(MinHeap *heap);
void free_heap(MinHeap *heap);

#endif