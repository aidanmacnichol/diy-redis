cmake_minimum_required(VERSION 3.16)
project(diy-redis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hashtable STATIC src/hashtable.cpp)
target_include_directories(hashtable PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(avl STATIC src/avl.cpp)
target_include_directories(avl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
# Don't install gtest when we install our project
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

add_executable(hashtable_test test/unit/hashtable_test.cpp)
target_link_libraries(hashtable_test PRIVATE hashtable GTest::gtest_main)
gtest_discover_tests(hashtable_test)

add_executable(avl_test test/unit/avl_test.cpp)
target_link_libraries(avl_test PRIVATE avl GTest::gtest_main)
gtest_discover_tests(avl_test)
