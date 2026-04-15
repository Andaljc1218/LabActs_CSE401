#include <iostream>
#include <pthread.h>
using namespace std;

int thread_count;
double a, b;
long long n;
double global_sum = 0.0;
pthread_mutex_t mutex;

double f(double x) { return x * x; }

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
    pthread_mutex_lock(&mutex);
    global_sum += my_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    cout << "Enter a, b, n, thread_count: ";
    cin >> a >> b >> n >> thread_count;

    pthread_mutex_init(&mutex, NULL);
    pthread_t* threads = new pthread_t[thread_count];
    for (long t = 0; t < thread_count; t++)
        pthread_create(&threads[t], NULL, Trap, (void*)t);
    for (int t = 0; t < thread_count; t++)
        pthread_join(threads[t], NULL);

    cout << "Result (mutex): " << global_sum << endl;
    pthread_mutex_destroy(&mutex);
    delete[] threads;
    return 0;
}