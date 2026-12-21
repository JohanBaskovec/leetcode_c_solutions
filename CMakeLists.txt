cmake_minimum_required(VERSION 3.25)
project(leetcode LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wvla)

option(LC_SANITIZE "Build with AddressSanitizer + UBSan" ON)
if(LC_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
  add_link_options(-fsanitize=address,undefined)
endif()

enable_testing()

file(GLOB_RECURSE LC_LIB_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/lib/*.c)
if(LC_LIB_SOURCES)
  add_library(lc STATIC ${LC_LIB_SOURCES})
  target_include_directories(lc PUBLIC ${PROJECT_SOURCE_DIR}/include)
else()
  add_library(lc INTERFACE)
  target_include_directories(lc INTERFACE ${PROJECT_SOURCE_DIR}/include)
endif()

file(GLOB LC_PROBLEM_TESTS CONFIGURE_DEPENDS
     ${PROJECT_SOURCE_DIR}/src/problems/*/*/test.c)

foreach(test_src IN LISTS LC_PROBLEM_TESTS)
  cmake_path(GET test_src PARENT_PATH problem_dir)
  cmake_path(GET problem_dir FILENAME id)
  cmake_path(GET problem_dir PARENT_PATH difficulty_dir)
  cmake_path(GET difficulty_dir FILENAME difficulty)

  if(TARGET p${id})
    message(FATAL_ERROR "Problem ${id} exists in more than one difficulty folder")
  endif()

  add_executable(p${id} ${test_src})
  target_link_libraries(p${id} PRIVATE lc)

  add_test(NAME ${id} COMMAND p${id})
  set_tests_properties(${id} PROPERTIES LABELS ${difficulty})

  add_custom_target(run_${id} COMMAND p${id} DEPENDS p${id} USES_TERMINAL)
endforeach()
