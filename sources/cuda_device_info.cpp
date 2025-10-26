#include <chrono>
#include <iostream>
#include <vector>

#include "cuda_utils.hpp"

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv[]) {
  // 获取设备信息
  int deviceCount;
  CUDA_CHECK(cudaGetDeviceCount(&deviceCount));
  std::cout << "Found " << deviceCount << " CUDA devices" << std::endl;

  for (int i = 0; i < deviceCount; ++i) {
    cudaDeviceProp prop;
    CUDA_CHECK(cudaGetDeviceProperties(&prop, i));
    std::cout << "Device " << i << ": " << std::endl;
    std::cout << "  Name                  : " << prop.name << std::endl;
    std::cout << "  Clock Rate            : " << prop.clockRate / 1000000 << " GHz" << std::endl;
    std::cout << "  Global Memory         : " << prop.totalGlobalMem / (1024 * 1024) << " MB" << std::endl;
    std::cout << "  Compute Capability    : " << prop.major << "." << prop.minor << std::endl;
    std::cout << "  Can Map Host Memory   : " << prop.canMapHostMemory << std::endl;
    std::cout << "  Memory Pools Supported: " << prop.memoryPoolsSupported << std::endl;
  }

  return EXIT_SUCCESS;
}
