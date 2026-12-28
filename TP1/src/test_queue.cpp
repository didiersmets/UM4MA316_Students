#include "circular_buffer_queue.hpp"
#include <stdlib.h>
#include <iostream>


int main(int argc,char* argv[]){
	Queue<int>* q = queue_init<int>(1);
	size_t  max = 0;
	for (int i = 0; i < atoi(argv[1]); i++){
		int p = std::rand();
		if (p%2 == 0){
		       q->queue_enqueue(p);
		}
		else{
			int s;
			q->queue_dequeue(s);
		}
		
		if (max < q->queue_length()){
			max = q->length;
		}
	}
	queue_dispose(q);
    std::cout << max;
	return max;
}
