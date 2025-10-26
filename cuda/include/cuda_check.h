#ifndef CUDA_CHECK_H_
#define CUDA_CHECK_H_

#include <cuda_runtime.h>

#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

#define CUDA_CHECK(call)                                                                                               \
  do {                                                                                                                 \
    cudaError_t error = call;                                                                                          \
    if (error != cudaSuccess) {                                                                                        \
      std::cerr << "CUDA error at " << __FILE__ << ":" << __LINE__ << " - " << cudaGetErrorString(error) << std::endl; \
      exit(EXIT_FAILURE);                                                                                              \
    }                                                                                                                  \
  } while (0)

#endif  // CUDA_CHECK_H_