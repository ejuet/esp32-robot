cmake_minimum_required(VERSION 3.21)
project(CRobot C)

set(CMAKE_C_STANDARD 17)


add_executable(MapSystem MapSystem.c lodepng.h lodepng.c PriorityQueue.c PriorityQueue.h)
add_executable(PriorityQueue PriorityQueue.c)