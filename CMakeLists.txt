cmake_minimum_required(VERSION 3.15)

# message(STATUS "VCPKG_ROOT: $ENV{VCPKG_ROOT}")

# vcpkg integration - MUST be set before project()
if(DEFINED ENV{VCPKG_ROOT})
    set(VCPKG_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
    if(EXISTS "${VCPKG_TOOLCHAIN_FILE}")
        set(CMAKE_TOOLCHAIN_FILE "${VCPKG_TOOLCHAIN_FILE}" CACHE STRING "Vcpkg toolchain file")
    else()
        message(FATAL_ERROR "VCPKG_ROOT已定义，但未找到vcpkg工具链文件：${VCPKG_TOOLCHAIN_FILE}")
    endif()
else()
    message(FATAL_ERROR "VCPKG_ROOT环境变量未定义。请将其设置为您的vcpkg安装目录。")
endif()

message(STATUS "CMAKE_TOOLCHAIN_FILE: ${CMAKE_TOOLCHAIN_FILE}")
message(STATUS "VCPKG_ROOT: $ENV{VCPKG_ROOT}")

project(RymlDemo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ryml CONFIG REQUIRED)

add_executable(RymlDemo main.cpp)

target_link_libraries(RymlDemo PRIVATE ryml::ryml)
