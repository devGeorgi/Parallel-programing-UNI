// Simple prefix sum example.
// gcc -O2 -Wall prefix-sum-double.c -o prefix-sum-double -DN=10000000 && ./prefix-sum-double
// gcc -O2 -Wall -fopenmp prefix-sum-double.c -o prefix-sum-double -DN=10000000 && ./prefix-sum-double

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#include <omp.h>

// 0.013652
// 0.007

void get_walltime(double *wct)
{
    struct timeval tp;
    gettimeofday(&tp, NULL);
    *wct = (double)(tp.tv_sec + tp.tv_usec / 1000000.0);
}

int main()
{

    double ts, te;

    // allocate array
    double *a = (double *)malloc(N * sizeof(double));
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

    // compute (inclusive) prefix sum, in-place
    double final_sum = 0;
    double *partial_sums = (double *)malloc((N * sizeof(omp_get_max_threads())));

    #pragma omp parallel
    {
        // get number of chunks
        int tid = omp_get_thread_num();
        int nthreads = omp_get_num_threads();

        // compute chunk size
        int chunk_size = N / nthreads;
        int start = tid * chunk_size;
        int end = (tid + 1) * chunk_size;

        // compute prefix sum for each chunk
        double local_sum = 0;

        for (int i = start; i < end; i++)
        {
            local_sum += a[i];
            a[i] = local_sum;
        }

        // add the local sum to the global sum
        #pragma omp atomic
        sum += local_sum;
    }


    // [1, 2, 3, 4, 5, 6] becomes :  [1, 3, 6, 10, 15, 21]
    // 
    // double sum = 0;
    // for (int i=0;i<N;i++) {
    //   sum += a[i];
    //   a[i] = sum;
    // }

    // get ending time
    get_walltime(&te);

    // check result
    for (int i = 0; i < N; i++)
    {
        if (a[i] != ((double)(i + 1) * (i + 2)) / 2)
        {
            printf("Prefix sum error!\n");
            break;
        }
    }

    // free array
    free(a);

    printf("Exec Time (sec) = %f\n", te - ts);

    return 0;
}
