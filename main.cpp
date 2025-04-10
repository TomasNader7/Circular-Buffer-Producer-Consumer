#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

int arr[10];
mutex mtx;
condition_variable cv_producer, cv_consumer;
int bufferCount = 0;
int write_index = 0;  // Producer writes here
int read_index = 0;   // Consumer reads here

void producer()
{

    for (int i = 0; i < 100; i++)
    {
        unique_lock<mutex> lock(mtx);
        cv_producer.wait(lock, [] { return bufferCount < 10; });
        bufferCount++;
        cv_consumer.notify_one();

        // Circular buffer
        arr[write_index] = i;        
        write_index = (write_index + 1) % 10; 
        cout << "Produced: " << i << endl;
    }
}

void consumer()
{

    for(int i=0; i<100; i++)
    {
        unique_lock<mutex> lock(mtx);
        cv_consumer.wait(lock, [] { return bufferCount > 0; });
        bufferCount--;
        cv_producer.notify_one();

        // Circular buffer
        int x = arr[read_index];            
        read_index = (read_index + 1) % 10;
        cout << "Consumed: " << x << endl;
 
    }
}



int main() {
    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    cout << "All threads completed." << endl;
    cout << "Buffer count: " << bufferCount << endl;

    return 0;
}