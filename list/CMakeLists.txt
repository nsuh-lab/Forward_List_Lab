add_library(list INTERFACE)

target_sources(list INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/list.h
)

target_include_directories(list INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(list INTERFACE cxx_std_17)