cmake_minimum_required(VERSION 3.12)
project(image_transform C)

set(CMAKE_C_STANDARD 11)

include_directories(solution/include)

add_executable(image_transform
        solution/src/main.c
        solution/src/image.c
        solution/src/bmp.c
        solution/src/transforms.c
)
