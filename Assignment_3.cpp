#include <iostream>
using namespace std;

#define SIZE 5

int buffer[SIZE];
int in = 0, out = 0;
int count = 0;

// semaphore variables
int mutex = 1;
int empty = SIZE;
int full = 0;

// wait
void wait(int &s) {
    while (s <= 0);  
    s--;
}

// signal operation
void signal(int &s) {
    s++;
}

// producer
void producer(int id) {
    int item;

    for (int i = 0; i < 3; i++) {

        item = id * 10 + i;

        wait(empty);
        wait(mutex);

        buffer[in] = item;
        cout << "Producer " << id << " produced " << item << endl;

        in = (in + 1) % SIZE;
        count++;

        signal(mutex);
        signal(full);
    }
}

// consumer
void consumer(int id) {
    int item;

    for (int i = 0; i < 3; i++) {

        wait(full);
        wait(mutex);

        item = buffer[out];
        cout << "Consumer " << id << " consumed " << item << endl;

        out = (out + 1) % SIZE;
        count--;

        signal(mutex);
        signal(empty);
    }
}

int main() {

    producer(1);
    consumer(1);

    producer(2);
    consumer(2);

    return 0;
}