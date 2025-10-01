cmake_minimum_required(VERSION 3.12)
project(jit-calc)

set(CMAKE_CXX_STANDARD 17)

find_package(LLVM REQUIRED CONFIG)

include(AddLLVM)

add_definitions(${LLVM_DEFINITIONS})
include_directories(${LLVM_INCLUDE_DIRS})
link_directories(${LLVM_LIBRARY_DIRS})


llvm_map_components_to_libnames	(
	llvm_libs
	core
	orcjit
	native
)


ADD_EXECUTABLE(jit-calc src/main.cpp)
TARGET_LINK_LIBRARIES(jit-calc PRIVATE LLVM)
