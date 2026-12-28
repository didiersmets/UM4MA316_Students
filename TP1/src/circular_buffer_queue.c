#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "circular_buffer_queue.h"

bool is_empty(const struct Queue *q){

	return (q->length == 0);
}

size_t queue_length(const struct Queue* q){

	return q->length;
}

struct Queue* queue_init(size_t elem_size, size_t capacity){
	struct Queue* q;
	q = malloc(sizeof(struct Queue));
	q->front = 0;
	q->length = 0;
	q->capacity = capacity;
	q->elem_size = elem_size;
	q->data = malloc(capacity*elem_size);
	return q;
}

void queue_dispose(struct Queue* q){
	free(q->data);
	free(q);
}

static void enlarge_queue_capacity(struct Queue* q){
	q->capacity = q->capacity*2;
	q->data = realloc(q->data,(q->capacity)*(q->elem_size));
	memcpy((char*)q->data + (q->capacity/2)*q->elem_size, (char*)q->data, q->front*q->elem_size);
}

void queue_enqueue(struct Queue* q, const void *src){
	if (q->length == q->capacity) {
		enlarge_queue_capacity(q);
	}
	memcpy((char*)q->data + ((q->front + q->length)%(q->capacity))*q->elem_size,src,1*(q->elem_size));
	q->length += 1;
}

void queue_dequeue(struct Queue* q, void* dest){
	if (q->length == 0 ){
		return;
	}
	memcpy(dest, (char *)q->data+(q->front)*(q->elem_size),q->elem_size);
	q->front = (q->front +1 )%(q->capacity); 
	q->length = q->length -1;	
}
