cmake_minimum_required(VERSION 3.28)
project(Codigo_Fonte C)

set(CMAKE_C_STANDARD 99)

include_directories(.)

add_executable(Codigo_Fonte
        algoritmo.c
        algoritmo.h
        funcao.c
        funcao.h
        main.c
        utils.c
        utils.h)
