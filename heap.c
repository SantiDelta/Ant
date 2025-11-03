#include <stdio.h>
#include <stdlib.h>
#include "heap.h"


static void swap(Node *a, Node *b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

static void heapify_up(MinHeap *heap, int idx) {
    if (idx == 0) return;
    int parent = (idx - 1) / 2;
    if (heap->data[idx].f < heap->data[parent].f) {
        swap(&heap->data[idx], &heap->data[parent]);
        heapify_up(heap, parent);
    }
}

static void heapify_down(MinHeap *heap, int idx) {
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    int smallest = idx;

    if (left < heap->size && heap->data[left].f < heap->data[smallest].f)
        smallest = left;
    if (right < heap->size && heap->data[right].f < heap->data[smallest].f)
        smallest = right;

    if (smallest != idx) {
        swap(&heap->data[idx], &heap->data[smallest]);
        heapify_down(heap, smallest);
    }
}

MinHeap* create_heap(int capacity) {
    MinHeap *heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->data = (Node*)malloc(sizeof(Node) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void heap_push(MinHeap *heap, Node n) {
    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->data = (Node*)realloc(heap->data, sizeof(Node) * heap->capacity);
    }
    heap->data[heap->size] = n;
    heapify_up(heap, heap->size);
    heap->size++;
}

Node heap_pop(MinHeap *heap) {
    Node top = heap->data[0];
    heap->size--;
    heap->data[0] = heap->data[heap->size];
    heapify_down(heap, 0);
    return top;
}

int is_empty_heap(MinHeap *heap) {
    return heap->size == 0;
}

void free_heap(MinHeap *heap) {
    free(heap->data);
    free(heap);
}
