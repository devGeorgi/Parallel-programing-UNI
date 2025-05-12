// Example showing the usage of a plain parallel construct without
// a worksharing construct: all threads will execute the same code!

// Compile with: gcc -O2 -Wall -fopenmp hello-omp.c -o hello-omp


#include <stdio.h>
#include <stdlib.h>

#include <omp.h>



int main() {
  
  #pragma omp parallel
  {
    printf("Hello world!, I am thread %d of %d\n",
           omp_get_thread_num()+1, omp_get_num_threads());
  
  } // NOTE: implicit barrier sync here
  omp_set_num_threads(4);
  printf("NEXT SET OF THREADS\n");
  #pragma omp parallel
  {
    printf("Hello world!, I am thread %d of %d\n",
           omp_get_thread_num()+1, omp_get_num_threads());
  
  } // NOTE: implicit barrier sync here
    omp_set_num_threads(2);
    printf("NEXT SET OF THREADS\n");
    #pragma omp parallel
    {
        printf("Hello world!, I am thread %d of %d\n",
                 omp_get_thread_num()+1, omp_get_num_threads());
    }
    omp_set_num_threads(1);
    printf("NEXT SET OF THREADS\n");
    #pragma omp parallel
    {
        printf("Hello world!, I am thread %d of %d\n",
                 omp_get_thread_num()+1, omp_get_num_threads());
    }
  return 0;
}