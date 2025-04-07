// compile with: 
// gcc -O2 -Wall -fopenmp fib-notasks.c -o fib-notasks && ./fib-notasks

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <unistd.h>


#define N 13


int fibonacci(int n) {
int i,j;

  printf("Computing fib(%d)\n",n);
  
  if (n<2) return n;
  
  #pragma omp task shared(i)
  {
    i = fibonacci(n-1);
  }
  
  #pragma omp task shared(j)
  {
    j = fibonacci(n-2);
  }
  
  #pragma omp taskwait
  
  return i+j;
}


int main() {
  int fib;

  #pragma omp parallel
  {
    #pragma omp single nowait
    {
      fib = fibonacci(N);
    }
  }
  
  printf("fib(%d)= %d\n",N,fib);
  
  return 0;
}