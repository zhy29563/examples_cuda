# ######################################################################################################################
# CMAKE
# ######################################################################################################################
message(STATUS "======================================================================================================")
message(STATUS "CMAKE_VERSION       = ${CMAKE_VERSION}")
message(STATUS "CMAKE_COMMAND       = ${CMAKE_COMMAND}")
message(STATUS "CMAKE_GENERATOR     = ${CMAKE_GENERATOR}")
message(STATUS "CMAKE_CTEST_COMMAND = ${CMAKE_CTEST_COMMAND}")
message(STATUS "CMAKE_CPACK_COMMAND = ${CMAKE_CPACK_COMMAND}")
message(STATUS "======================================================================================================")

# ######################################################################################################################
# 调试函数
# ######################################################################################################################
function(print_all_directory_variables)
  message(STATUS)
  get_property(_variables DIRECTORY PROPERTY VARIABLES)

  foreach(_variable ${_variables})
    message(STATUS "    ${_variable}=${${_variable}}")
  endforeach()
endfunction()

function(print_directory_variables_with_regex _regex)
  message(STATUS)
  message(STATUS ${_regex})
  get_property(_variables DIRECTORY PROPERTY VARIABLES)

  foreach(_variable ${_variables})
    if(_variable MATCHES "${_regex}")
      message(STATUS "    ${_variable}=${${_variable}}")
    endif()
  endforeach()
endfunction()

# ######################################################################################################################
# 项目设置
# ######################################################################################################################
cmake_minimum_required(VERSION 3.18)
get_filename_component(PROJECT_FOLDER_PATH ${CMAKE_CURRENT_LIST_FILE} PATH)
get_filename_component(PROJECT_FOLDER_NAME ${PROJECT_FOLDER_PATH} NAME)
project(${PROJECT_FOLDER_NAME} VERSION 1.0.0 LANGUAGES CXX)

# ######################################################################################################################
# 编译参数
# ######################################################################################################################
# 指定C语言标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# 指定C++语言标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)


set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 设置默认编译类型为RelWithDebInfo
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Choose the type of build." FORCE)
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# ######################################################################################################################
# 依赖库
# ######################################################################################################################
find_package(CUDAToolkit REQUIRED)
print_directory_variables_with_regex("CUDA")

if(CUDAToolkit_FOUND)
  message(STATUS "Found CUDA Toolkit: ${CUDAToolkit_VERSION}")
  message(STATUS "CUDA Toolkit root : ${CUDAToolkit_ROOT_DIR}")
  message(STATUS "NVCC compiler     : ${CUDAToolkit_NVCC_EXECUTABLE}")

  if(NOT CMAKE_CUDA_COMPILER)
    set(CMAKE_CUDA_COMPILER ${CUDAToolkit_NVCC_EXECUTABLE})
    message(STATUS "Setting CMAKE_CUDA_COMPILER to ${CMAKE_CUDA_COMPILER}")
  endif()

  include(CheckLanguage)
  check_language(CUDA)
  if(CMAKE_CUDA_COMPILER)
    enable_language(CUDA)
    message(STATUS "CUDA compiler found: ${CMAKE_CUDA_COMPILER}")

    # 设置CUDA标准
    set(CMAKE_CUDA_STANDARD 17)
    set(CMAKE_CUDA_STANDARD_REQUIRED ON)
    set(CMAKE_CUDA_EXTENSIONS OFF)
  else()
    message(FATAL_ERROR "CUDA compiler not found. Building without CUDA support.")
  endif()
else()
    message(FATAL_ERROR "CUDAToolkit package not found")
endif()

# ######################################################################################################################
# 编译器选项
# ######################################################################################################################
if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall)
  add_compile_options(-Wextra)
  add_compile_options(-Wpedantic)
endif()

# ######################################################################################################################
# 目标之库
# ######################################################################################################################
file(GLOB_RECURSE CUDA_INC_FILES ${CMAKE_CURRENT_SOURCE_DIR}/cuda/include/*.h*)
file(GLOB_RECURSE CUDA_SCU_FILES ${CMAKE_CURRENT_SOURCE_DIR}/cuda/sources/*.cu)

add_library(cuda_kernel ${CUDA_INC_FILES} ${CUDA_SCU_FILES})
target_include_directories(cuda_kernel PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/cuda/include)
target_link_libraries(cuda_kernel PUBLIC CUDA::cudart)

# ######################################################################################################################
# 目标之可执行文件
# ######################################################################################################################
file(GLOB_RECURSE INC_FILES ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h*)
file(GLOB_RECURSE SRC_FILES ${CMAKE_CURRENT_SOURCE_DIR}/sources/*.cpp)
foreach(SRC_FILE ${SRC_FILES})
  get_filename_component(TARGET_NAME ${SRC_FILE} NAME_WE)
  add_executable(${TARGET_NAME} ${SRC_FILE} ${INC_FILES})

  target_include_directories(${TARGET_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_link_libraries(${TARGET_NAME} PRIVATE CUDA::cudart)
  target_link_libraries(${TARGET_NAME} PRIVATE cuda_kernel)
endforeach()