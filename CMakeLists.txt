set(CMAKE_TOOLCHAIN_FILE "D:/workspace/vcpkg/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
set(VCPKG_TARGET_TRIPLET "x64-windows" CACHE STRING "")

cmake_minimum_required(VERSION 3.15)
project(QuantEngine)

set(CMAKE_CXX_STANDARD 17)

if(MSVC)
    add_compile_options(/utf-8)
    add_definitions(-DNOMINMAX)
endif()

# 查找包
find_package(Arrow REQUIRED)
find_package(Parquet REQUIRED)

# 搜寻源码
file(GLOB_RECURSE ALL_SRCS "src/*.cpp" "main.cpp")

add_executable(${PROJECT_NAME} ${ALL_SRCS})

# 包含路径
target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

# 链接库 - 使用 Arrow:: 前缀的现代写法
target_link_libraries(${PROJECT_NAME} PUBLIC 
    arrow_shared
    parquet_shared
)