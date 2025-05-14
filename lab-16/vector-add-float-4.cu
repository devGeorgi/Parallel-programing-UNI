// Sample vector addition performed on CPU.
// Compile with: gcc -Wall -O2 vectoradd-float-cpu.c -o vectoradd-float-cpu -DN=10000000

#include <stdio.h>
#include <stdlib.h>

#define N 10000000

// helper function and macro for error reporting
static void HandleError(cudaError_t err,
                        const char *file,
                        int line)
{
    if (err != cudaSuccess)
    {
        printf("%s in %s at line %d\n", cudaGetErrorString(err),
               file, line);
        exit(EXIT_FAILURE);
    }
}
#define HANDLE_ERROR(err) (HandleError(err, __FILE__, __LINE__))

__global__ void vector_add(float *dev_a, float *dev_b, float *dev_c)
{
    int start = blockIdx.x * blockDim.x + threadIdx.x;
    int stripe = blockDim.x * gridDim.x; 

    for (int i = start; i < N; i+=stripe)
    {
        if (i < N)
        {
            dev_c[i] = dev_a[i] + dev_b[i];
        }
    }
}

int main()
{
    float *a, *b, *c;
    float *dev_a, *dev_b, *dev_c;

    // allocate test arrays
    HANDLE_ERROR(cudaMalloc((void **)&dev_a, N * sizeof(float)));
    HANDLE_ERROR(cudaMalloc((void **)&dev_b, N * sizeof(float)));
    HANDLE_ERROR(cudaMalloc((void **)&dev_c, N * sizeof(float)));

    // allocate test arrays
    a = (float *)malloc(N * sizeof(float));
    if (a == NULL)
    {
        printf("Allocation failed!\n");
        exit(1);
    }
    b = (float *)malloc(N * sizeof(float));
    if (b == NULL)
    {
        printf("Allocation failed!\n");
        free(a);
        exit(1);
    }
    c = (float *)malloc(N * sizeof(float));
    if (c == NULL)
    {
        printf("Allocation failed!\n");
        free(a);
        free(b);
        exit(1);
    }

    // initialize all arrays - cache warm-up
    for (int i = 0; i < N; i++)
    {
        a[i] = 2.0 * i;
        b[i] = -i;
        c[i] = i + 5.0;
    }

    HANDLE_ERROR(cudaMemcpy(dev_a, a, N * sizeof(float), cudaMemcpyHostToDevice));
    HANDLE_ERROR(cudaMemcpy(dev_b, b, N * sizeof(float), cudaMemcpyHostToDevice));

    int threads =256;
    int devId;
    cudaGetDevice(&devId);
    int numSM;
    cudaDeviceGetAttribute(&numSM, cudaDevAttrMultiProcessorCount, devId);
    int blocks = numSM*32; // as a multiple of SMs in GPU

    vector_add<<<blocks, threads>>>(dev_a, dev_b, dev_c);

    HANDLE_ERROR(cudaMemcpy(c, dev_c, N * sizeof(float), cudaMemcpyDeviceToHost));

    HANDLE_ERROR(cudaFree(dev_a));
    HANDLE_ERROR(cudaFree(dev_b));
    HANDLE_ERROR(cudaFree(dev_c));

    // check result - avoid loop removal by compiler
    for (int i = 0; i < N; i++)
    {
        if (c[i] != a[i] + b[i])
        {
            printf("Error!\n");
            break;
        }
    }

    // free arrays
    free(a);
    free(b);
    free(c);

    printf("Last error msg is: %s\n", cudaGetErrorString(cudaGetLastError()));

    return 0;
}