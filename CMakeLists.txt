cmake_minimum_required(VERSION 3.18)
project(example_thrift)

find_package(Thrift REQUIRED)
find_program(THRIFT_COMPILER thrift REQUIRED)

add_custom_command(
  OUTPUT
  ${CMAKE_BINARY_DIR}/SomeName.h
  ${CMAKE_BINARY_DIR}/SomeName.cpp
  ${CMAKE_BINARY_DIR}/somename_types.h
  COMMAND
  ${THRIFT_COMPILER}
    -out ${CMAKE_BINARY_DIR}
    --gen cpp:no_skeleton
    ${CMAKE_SOURCE_DIR}/somename.thrift
  DEPENDS
  ${CMAKE_SOURCE_DIR}/somename.thrift
)
add_library(somename ${CMAKE_BINARY_DIR}/SomeName.cpp)
target_link_libraries(somename thrift::thrift)
target_include_directories(somename PUBLIC ${CMAKE_BINARY_DIR})

add_executable(server SomeName_server.skeleton.cpp)
target_link_libraries(server somename)

add_executable(client client.cpp)
target_link_libraries(client somename)
