#include <iostream>
using namespace std;

#define SIZE 5

int buffer[SIZE];
int in = 0, out = 0;

int mutex = 1;
int empty = SIZE;
int full = 0;

// wait function
void wait(int &s) {
    while (s <= 0);
    s--;
}

// signal function
void signal(int &s) {
    s++;
}

// producer function
void producer() {
    int item;

    cout << "Enter item to produce: ";
    cin >> item;

    wait(empty);
    wait(mutex);

    buffer[in] = item;
    cout << "Produced: " << item << endl;

    in = (in + 1) % SIZE;

    signal(mutex);
    signal(full);
}

// consumer function
void consumer() {
    wait(full);
    wait(mutex);

    int item = buffer[out];
    cout << "Consumed: " << item << endl;

    out = (out + 1) % SIZE;

    signal(mutex);
    signal(empty);
}

int main() {
    int choice;

    do {
        cout << "\n1. Produce\n2. Consume\n3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: producer(); break;
            case 2: consumer(); break;
            case 3: break;
            default: cout << "Invalid choice\n";
        }

        cout << "Buffer: ";
        for (int i = 0; i < SIZE; i++) {
            cout << buffer[i] << " ";
        }
        cout << endl;

    } while (choice != 3);

    return 0;
}