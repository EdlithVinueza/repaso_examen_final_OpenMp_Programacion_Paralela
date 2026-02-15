cmake_minimum_required(VERSION 3.16)

project(RepasoOpenMp)


find_package(fmt CONFIG REQUIRED)


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mavx2 -fopenmp")

add_executable(RepasoOpenMp
    main.cpp
    openmp_e1.cpp
    openmp_e2.cpp
    openmp_e3.cpp
    )

target_link_libraries(RepasoOpenMp  PRIVATE 
    fmt::fmt
)

