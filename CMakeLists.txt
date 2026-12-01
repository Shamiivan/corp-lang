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
  find_package(Catch2 3 CONFIG QUIET)
  if(NOT Catch2_FOUND)
    include(FetchContent)
    FetchContent_Declare(Catch2
      URL https://codeload.github.com/catchorg/Catch2/tar.gz/refs/tags/v3.8.1
      URL_HASH SHA256=18b3f70ac80fccc340d8c6ff0f339b2ae64944782f8d2fca2bd705cf47cadb79
    )
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
  endif()

  add_executable(corp_driver_test tests/scanner_token_type_test.cpp)
  target_link_libraries(corp_driver_test PRIVATE Catch2::Catch2WithMain corp_core)
  include(Catch)
  catch_discover_tests(corp_driver_test)
endif()
