cmake_minimum_required(VERSION 3.16)
project(vmath)

add_executable(vmath_c test.c)
target_compile_definitions(vmath_c PRIVATE VMATH_IMPLEMENTATION VMATH_STATIC)

if (UNIX)
	target_link_libraries(vmath_c PRIVATE m)
endif()

find_package(glm CONFIG QUIET)

if(glm_FOUND)
	add_executable(vmath test.cpp)
	target_link_libraries(vmath PRIVATE glm::glm)
	target_compile_definitions(vmath PRIVATE VMATH_IMPLEMENTATION VMATH_STATIC)
else()
	message(WARNING "GLM headers not found, not compiling C++ test executable")
endif()
