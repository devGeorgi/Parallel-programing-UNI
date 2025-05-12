// Example showing the usage of a plain parallel construct without
// a worksharing construct: all threads will execute the same code!

// Compile with: gcc -O2 -Wall -fopenmp hello-omp.c -o hello-omp


#include <stdio.h>
#include <stdlib.h>

#include <omp.h>

int arraySortedOrNot(int arr[], int n)
{
    // Array has one or no element
    if (n == 0 || n == 1)
        return 1;

    for (int i = 1; i < n; i++) {
        // Unsorted pair found
        if (arr[i - 1] > arr[i] || arr[i-1] == arr[i])
            return 0;
    }

    // No unsorted pair found
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <number_of_threads>\n", argv[0]);
        return 1;
    }

    int size = atoi(argv[1]);
    if (size <= 0) {
        printf("Please enter a positive number\n");
        return 1;
    }

    int *n = malloc(size * sizeof(int));
    // Initialize array in reverse order
    for (int i = 0; i < size; i++) {
        n[i] = size - i;
    }

    int counter = 0;
    omp_set_num_threads(size);

    while (arraySortedOrNot(n, size) == 0) {
        #pragma omp parallel
        {
            int thread_num = omp_get_thread_num();
            #pragma omp critical
            {
                if (counter < size) {
                    n[counter] = thread_num;
                    counter++;
                }
            }
        }
        counter = 0;
    }
    
    for (int i = 0; i < size; i++) {
        printf("Hello from thread %d\n", n[i]);
    }

    free(n);
    return 0;
}