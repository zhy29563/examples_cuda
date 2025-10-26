#pragma once
#ifndef CUDA_KERNELS_H_
#define CUDA_KERNELS_H_

#include <cuda_runtime.h>

#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

/// @brief 向量加法
/// @param [in] a 输入向量a
/// @param [in] b 输入向量b
/// @param [in, out] c 输出向量c
/// @param [in] n 向量长度
extern "C" void vectorAdd(const float* a, const float* b, float* c, int n);
#endif
