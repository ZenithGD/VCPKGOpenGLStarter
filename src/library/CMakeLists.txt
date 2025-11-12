set(LIBRARY_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/library.cpp)

add_library(library
    ${LIBRARY_SRCS})

target_include_directories(library
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include)