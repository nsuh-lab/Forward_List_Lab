cmake_minimum_required(VERSION 3.14)
set(PROJECT_NAME My_Forward_List)

include(CTest)
enable_testing()

# list library
add_subdirectory(list)

# task library
add_subdirectory(task)

# main executable
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE list task)

# tests
if(BUILD_TESTING)
    # add googletest, version 1.18.0
    add_subdirectory("${PROJECT_SOURCE_DIR}/gtest/googletest-1.18.0")
    #set(GTEST_INCLUDES "${gtest_SOURCE_DIR}/include/gtest")

	add_subdirectory(test)
endif()
