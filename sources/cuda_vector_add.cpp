#include <chrono>
#include <iostream>
#include <vector>

#include "cuda_kernels.h"
#include "cuda_utils.hpp"

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
  const int          n = 1000000;
  std::vector<float> a(n, 1.0f);
  std::vector<float> b(n, 2.0f);
  std::vector<float> c(n);

  // 分配设备内存
  float* d_a = CUDAMemory::allocate<float>(n);
  float* d_b = CUDAMemory::allocate<float>(n);
  float* d_c = CUDAMemory::allocate<float>(n);

  auto start = std::chrono::high_resolution_clock::now();

  // 拷贝数据到设备
  CUDAMemory::copyToDevice(a.data(), d_a, n);
  CUDAMemory::copyToDevice(b.data(), d_b, n);

  // 执行向量加法
  vectorAdd(d_a, d_b, d_c, n);

  // 拷贝结果回主机
  CUDAMemory::copyToHost(d_c, c.data(), n);

  auto end      = std::chrono::high_resolution_clock::now();
  auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

  // 验证结果
  bool correct = true;
  for (int i = 0; i < n; ++i) {
    if (std::abs(c[i] - 3.0f) > 1e-6f) {
      correct = false;
      break;
    }
  }

  std::cout << "Vector Add Test: " << (correct ? "PASSED" : "FAILED") << std::endl;
  std::cout << "Time           : " << duration.count() << " microseconds" << std::endl;

  // 清理
  CUDAMemory::free(d_a);
  CUDAMemory::free(d_b);
  CUDAMemory::free(d_c);

  return EXIT_SUCCESS;
}
