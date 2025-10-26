#pragma once

#include <cuda_runtime.h>

#include "cuda_check.h"

/// @brief CUDA内存管理类
class CUDAMemory {
 public:
  /// @brief 分配CUDA内存
  /// @tparam T 内存类型
  /// @param [in] count 内存大小, 单位为元素数量
  /// @return T* 内存指针
  template <typename T>
  static T* allocate(size_t count) {
    T* ptr = nullptr;
    CUDA_CHECK(cudaMalloc(&ptr, count * sizeof(T)));
    return ptr;
  }

  /// @brief 释放CUDA内存
  /// @tparam T 内存类型
  /// @param [in] ptr 内存指针
  template <typename T>
  static void free(T* ptr) {
    if (ptr) {
      CUDA_CHECK(cudaFree(ptr));
    }
  }

  /// @brief 从主机拷贝数据到设备
  /// @tparam T 内存类型
  /// @param [in] host 主机内存指针
  /// @param [in, out] device 设备内存指针
  /// @param [in] count 内存大小, 单位为元素数量
  template <typename T>
  static void copyToDevice(const T* host, T* device, size_t count) {
    CUDA_CHECK(cudaMemcpy(device, host, count * sizeof(T), cudaMemcpyHostToDevice));
  }

  /// @brief 从设备拷贝数据到主机
  /// @tparam T 内存类型
  /// @param [in] device 设备内存指针
  /// @param [in, out] host 主机内存指针
  /// @param [in] count 内存大小, 单位为元素数量
  template <typename T>
  static void copyToHost(const T* device, T* host, size_t count) {
    CUDA_CHECK(cudaMemcpy(host, device, count * sizeof(T), cudaMemcpyDeviceToHost));
  }
};
