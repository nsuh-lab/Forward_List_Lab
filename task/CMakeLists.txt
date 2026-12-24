
add_library(task STATIC task.h task.cpp)

target_link_libraries(task PUBLIC list)
target_include_directories(task PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})