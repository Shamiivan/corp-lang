cmake_minimum_required(VERSION 3.28)

project(compiler LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE corp_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(REMOVE_ITEM corp_sources "${CMAKE_CURRENT_SOURCE_DIR}/src/corp.cpp")
add_library(corp_core ${corp_sources})
target_compile_features(corp_core PUBLIC cxx_std_20)
target_include_directories(corp_core PUBLIC include)
file(GLOB_RECURSE include_entries CONFIGURE_DEPENDS LIST_DIRECTORIES true
     "${CMAKE_CURRENT_SOURCE_DIR}/include/*")
foreach(entry IN LISTS include_entries)
  if(IS_DIRECTORY "${entry}")
    target_include_directories(corp_core PUBLIC "${entry}")
  endif()
endforeach()

add_executable(corp src/corp.cpp)
target_link_libraries(corp PRIVATE corp_core)

include(CTest)
if(BUILD_TESTING)
  find_package(GTest 1.14.0 EXACT CONFIG QUIET)
  if(NOT GTest_FOUND)
    include(FetchContent)
    set(BUILD_GMOCK OFF)
    set(INSTALL_GTEST OFF)
    FetchContent_Declare(googletest
      URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.14.0
      URL_HASH SHA256=8ad598c73ad796e0d8280b082cebd82a630d73e73cd3c70057938a6501bba5d7
    )
    FetchContent_MakeAvailable(googletest)
  endif()

  add_executable(corp_driver_test tests/driver_test.cpp)
  target_link_libraries(corp_driver_test PRIVATE corp_core GTest::gtest_main)
  include(GoogleTest)
  gtest_discover_tests(corp_driver_test)
endif()
