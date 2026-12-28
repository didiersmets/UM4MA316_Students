#include <stddef.h>

template < typename T >
struct Queue {
    size_t front; // index of the first element in the queue
    size_t length ; // number of items presently in the queue
    size_t capacity ; // capacity of the queue (in nbr of items )
    T * data; // address of the array

    bool is_empty() const {
        return (length == 0);
    }

    size_t queue_length() const{
        return length;
    }

    void enlarge_queue_capacity()  {
        size_t cap = 2*capacity;
        T* tab = new T[cap];
        for (size_t i = 0; i < length; i++) {
            tab[i] = data[(front+i)%capacity];
        }
        delete[] data;
	    data = tab;
        front = 0;
	    capacity = cap;
    }

    void queue_enqueue(const T &src){
	    if (length == capacity) {
		    enlarge_queue_capacity();
	    }
	    data[(front + length)%(capacity)] = src;
        length = length + 1;
    }

    void queue_dequeue(T &dest){
	if (length == 0 ){
		return;
	}
    dest = data[front];
    front = (front +1 )%(capacity); 
	length = length -1;	
    }

};

template <typename T>
Queue<T> *queue_init(size_t capacity) {
    Queue<T> *q = new Queue<T>;
    q->front = 0;
    q->length = 0;
    q->capacity = capacity;
    q->data = new T[capacity];
    return q;
}

template < typename T >
void queue_dispose(Queue<T>* q){
    delete[] q->data;
	delete q;
}
