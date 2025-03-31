// Simple sum reduction example.
// Compile with: gcc -O2 -Wall -pthread sum-reduction-double-new.c -o sum-reduction-double-new -DN=10000000

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#include <pthread.h>

#define BLOCKSIZE ((N + THREADS - 1) / THREADS)

#define THREADS 8

void get_walltime(double *wct)
{
    struct timeval tp;
    gettimeofday(&tp, NULL);
    *wct = (double)(tp.tv_sec + tp.tv_usec / 1000000.0);
}

struct thread_params
{
    double *pa;
    double n;
    double sum;
}; // Added missing semicolon

void *thread_func(void *args)
{
    // get arguments
    struct thread_params *tp = (struct thread_params *)args;

    double *pa = tp->pa;
    double n = tp->n;
    double sum = 0.0; // Initialize sum to 0

    for (int i = 0; i < n; i++)
    {
        sum += pa[i];
    }

    tp->sum = sum; // Store sum back in structure
    pthread_exit(NULL);
}

int main()
{
    double ts, te;
    double *a;
    struct thread_params tparm[THREADS]; // Declare thread params array
    pthread_t pid[THREADS];              // Declare thread ID array
    double sum = 0.0;                    // Final sum variable

    // allocate array
    a = (double *)malloc(N * sizeof(double));
    if (a == NULL)
    {
        printf("Allocation failed!\n");
        exit(1);
    }

    // init array to 1..N
    for (int i = 0; i < N; i++)
    {
        a[i] = i + 1;
    }

    // get starting time (double, seconds)
    get_walltime(&ts);

    // reduce array to sum
    for (int i = 0; i < THREADS; i++)
    {
        // fill tparm[i]
        tparm[i].pa = a + i * BLOCKSIZE;
        tparm[i].sum = 0.0;

        if (i == (THREADS - 1))
        { // last thread, maybe less than blocksize to do
            tparm[i].n = N - i * BLOCKSIZE;
        }
        else
        {
            tparm[i].n = BLOCKSIZE; // any other thread, always blocksize work to do
        }

        // create i-th thread, pass ptr to tparm[i]
        if (pthread_create(&pid[i], NULL, thread_func, &tparm[i]) != 0)
        {
            printf("Error in thread creation!\n");
            exit(1);
        }
    }

    for (int i = 0; i < THREADS; i++)
    {
        if (pthread_join(pid[i], NULL) != 0)
        {
            printf("Error in thread join!\n");
            exit(1);
        }
    }

    // Sum up all partial sums
    for (int i = 0; i < THREADS; i++)
    {
        sum += tparm[i].sum;
    }

    // get ending time
    get_walltime(&te);

    // check result
    double result = ((double)N * (N + 1)) / 2;

    if (sum != result)
    {
        printf("Reduction error!\n");
    }

    // free array
    free(a);

    printf("Exec Time (sec) = %f\n", te - ts);

    return 0;
}