cmake_minimum_required(VERSION 3.10)

project(SQLClient)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ODBC REQUIRED)

include_directories(include)
include_directories(${ODBC_INCLUDE_DIRS})

# Create a library for the SQL client
add_library(sql_client_lib src/sql_client.cpp)

# Link ODBC to the library
target_link_libraries(sql_client_lib PUBLIC ${ODBC_LIBRARIES})

# Create the main executable
add_executable(sql_client src/main.cpp)

target_link_libraries(sql_client sql_client_lib)

# Testing
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(sql_client_test tests/sql_client_test.cpp)

target_link_libraries(sql_client_test sql_client_lib gtest_main)

include(GoogleTest)
gtest_discover_tests(sql_client_test)
