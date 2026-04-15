#include <iostream>
#include <pthread.h>
#include <cmath>
using namespace std;

int thread_count;
double a, b;
long long n;
double global_sum = 0.0;
int flag = 0; // for busy-waiting

double f(double x) { return x * x; } // change function as needed

void* Trap(void* rank) {
    long my_rank = (long)rank;
    long long my_n = n / thread_count;
    double h = (b - a) / n;
    double my_a = a + my_rank * my_n * h;
    double my_b = my_a + my_n * h;

    double my_sum = (f(my_a) + f(my_b)) / 2.0;
    for (long long i = 1; i < my_n; i++)
        my_sum += f(my_a + i * h);
    my_sum *= h;

    //critical section
    while (flag != my_rank);
    global_sum += my_sum;
    flag = (my_rank + 1) % thread_count;

    return NULL;
}

int main() {
    cout << "Enter a, b, n, thread_count: ";
    cin >> a >> b >> n >> thread_count;

    pthread_t* threads = new pthread_t[thread_count];
    for (long t = 0; t < thread_count; t++)
        pthread_create(&threads[t], NULL, Trap, (void*)t);
    for (int t = 0; t < thread_count; t++)
        pthread_join(threads[t], NULL);

    cout << "Result (busy-waiting): " << global_sum << endl;
    delete[] threads;
    return 0;
}