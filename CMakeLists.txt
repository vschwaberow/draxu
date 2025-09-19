cmake_minimum_required(VERSION 3.24)
project(draxu VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(DRAXU_BUILD_TESTS "Build draxu tests" ON)
option(DRAXU_WARN_AS_ERRORS "Treat warnings as errors" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(FetchContentAll)

add_library(draxu_core
  src/cli.cc
  src/csv_reader.cc
  src/expr.cc
  src/io.cc
  src/json_reader.cc
  src/limits.cc
  src/pipeline.cc
  src/util.cc
  src/writer.cc
)

add_executable(draxu
  src/main.cc
)

target_link_libraries(draxu PRIVATE draxu_core simdjson::simdjson)

target_include_directories(draxu_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_compile_features(draxu PRIVATE cxx_std_23)
target_compile_features(draxu_core PUBLIC cxx_std_23)

include(CheckCXXCompilerFlag)
include(CheckLinkerFlag)

function(draxu_add_compile_options target)
  foreach(flag IN LISTS ARGN)
    string(MAKE_C_IDENTIFIER "${flag}" flag_id)
    check_cxx_compiler_flag("${flag}" ${flag_id})
    if(${flag_id})
      target_compile_options(${target} PRIVATE "${flag}")
    endif()
  endforeach()
endfunction()

function(draxu_add_link_options target)
  foreach(flag IN LISTS ARGN)
    string(MAKE_C_IDENTIFIER "${flag}" flag_id)
    check_linker_flag(CXX "${flag}" ${flag_id})
    if(${flag_id})
      target_link_options(${target} PRIVATE "${flag}")
    endif()
  endforeach()
endfunction()

if(MSVC)
  draxu_add_compile_options(draxu_core /W4 /permissive- /EHsc /guard:cf)
  draxu_add_compile_options(draxu /W4 /permissive- /EHsc /guard:cf)
  if(DRAXU_WARN_AS_ERRORS)
    draxu_add_compile_options(draxu_core /WX)
    draxu_add_compile_options(draxu /WX)
  endif()
else()
  draxu_add_compile_options(draxu_core -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wnull-dereference -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wno-deprecated-literal-operator)
  draxu_add_compile_options(draxu -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wnull-dereference -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wno-deprecated-literal-operator)
  if(DRAXU_WARN_AS_ERRORS)
    draxu_add_compile_options(draxu_core -Werror)
    draxu_add_compile_options(draxu -Werror)
  endif()
  if(APPLE)
    draxu_add_link_options(draxu -Wl,-dead_strip)
  else()
    draxu_add_link_options(draxu -Wl,-z,relro -Wl,-z,now)
  endif()
endif()

FetchContent_MakeAvailable(simdjson googletest)

target_link_libraries(draxu_core PUBLIC simdjson::simdjson fastcsv::fastcsv)

target_link_libraries(draxu PRIVATE draxu_core)

install(TARGETS draxu RUNTIME DESTINATION bin)

if(DRAXU_BUILD_TESTS)
  enable_testing()
  add_executable(draxu_tests
    tests/convert_test.cc
    tests/smoke_select_csv_test.cc
    tests/smoke_select_json_test.cc
  )
  target_link_libraries(draxu_tests PRIVATE draxu_core gtest_main)
  target_compile_features(draxu_tests PRIVATE cxx_std_23)
  if(MSVC)
    draxu_add_compile_options(draxu_tests /W4 /permissive- /EHsc /guard:cf)
    if(DRAXU_WARN_AS_ERRORS)
      draxu_add_compile_options(draxu_tests /WX)
    endif()
  else()
    draxu_add_compile_options(draxu_tests -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wnull-dereference -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wno-deprecated-literal-operator)
    if(DRAXU_WARN_AS_ERRORS)
      draxu_add_compile_options(draxu_tests -Werror)
    endif()
  endif()
  add_test(NAME draxu_tests COMMAND draxu_tests)
endif()
