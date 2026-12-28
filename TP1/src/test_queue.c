#include "circular_buffer_queue.h"
#include <stdlib.h>
#include <stdio.h>

int main(int argc,char* argv[]){
	struct Queue* q = queue_init(sizeof(int),1);
	size_t max = 0;
	for (int i = 0; i < atoi(argv[1]); i++){
		int p = rand();
		if (p%2 == 0){
		       queue_enqueue(q,&p);
		}
		else{
			int s;
			queue_dequeue(q,&s);
		}
		
		if (max < queue_length(q)){
			max = q->length;
		}
	}
	queue_dispose(q);
	printf("%zu\n",max);
	return max;
}
