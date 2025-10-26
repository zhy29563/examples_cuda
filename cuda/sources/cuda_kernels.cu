#include <cuda_runtime.h>

#include "cuda_check.h"
#include "cuda_kernels.h"

__global__ void vectorAddKernel(const float* a, const float* b, float* c, int n) {
  int idx = blockIdx.x * blockDim.x + threadIdx.x;
  if (idx < n) {
    c[idx] = a[idx] + b[idx];
  }
}

__global__ void matrixMultiplyKernel(const float* a, const float* b, float* c, int m, int n, int k) {
  int row = blockIdx.y * blockDim.y + threadIdx.y;
  int col = blockIdx.x * blockDim.x + threadIdx.x;

  if (row < m && col < k) {
    float sum = 0.0f;
    for (int i = 0; i < n; ++i) {
      sum += a[row * n + i] * b[i * k + col];
    }
    c[row * k + col] = sum;
  }
}

extern "C" void vectorAdd(const float* a, const float* b, float* c, int n) {
  const int blockSize = 256;
  const int gridSize  = (n + blockSize - 1) / blockSize;

  vectorAddKernel<<<gridSize, blockSize>>>(a, b, c, n);
  CUDA_CHECK(cudaGetLastError());
  CUDA_CHECK(cudaDeviceSynchronize());
}

extern "C" void matrixMultiply(const float* a, const float* b, float* c, int m, int n, int k) {
  dim3 blockSize(16, 16);
  dim3 gridSize((k + blockSize.x - 1) / blockSize.x, (m + blockSize.y - 1) / blockSize.y);

  matrixMultiplyKernel<<<gridSize, blockSize>>>(a, b, c, m, n, k);
  CUDA_CHECK(cudaGetLastError());
  CUDA_CHECK(cudaDeviceSynchronize());
}