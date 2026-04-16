cmake_minimum_required(VERSION 3.31...4.1)

# An example of how to create a variable for our CMake file
set(PROJECT_DESC
    "A pure C i8080 emulator that runs Space Invaders")

project(8080Emulator  VERSION 0.1
                      DESCRIPTION "${PROJECT_DESC}"
                      LANGUAGES C)

# Global project requirements
# https://cmake.org/cmake/help/latest/manual/cmake-variables.7.html
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Integrate clang-tidy
find_program(CLANG_TIDY clang-tidy)

if(CLANG_TIDY)
  set(CMAKE_C_CLANG_TIDY clang-tidy)
else()
  message(WARNING "clang-tidy not found!")
endif()

# Integrate clang-format
find_program(CLANG_FORMAT clang-format)

if(CLANG_FORMAT)
    file(GLOB_RECURSE SOURCE_FILES
        "src/*.c" "src/*.h" "include/*.h" "tests/*.c")
    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${SOURCE_FILES})
else()
    message(WARNING "clang-format not found!")
endif()

# Windows Visual Studio invokes clang-cl which links to Microsoft's
# implementation of the C Standard Library (MSVC)
# By default, `clang-cl.exe` is located in %VCINSTALLDIR%\Tools\Llvm\bin\
# and %VCINSTALLDIR%\Tools\Llvn\x64\bin\
# https://learn.microsoft.com/en-us/cpp/build/clang-support-msbuild?view=msvc-170

# Function to help add correct compile option warnings based on which clang
function(add_correct_compile_flags target)
  if(MSVC)
    target_compile_options("${target}" PRIVATE /W4)
  else()
    target_compile_options("${target}" PRIVATE -Wall -Wextra)
  endif()
endfunction()

# Main build executable
# Add source files to this as needed!
# Modern CMake guide said we shouldn't GLOB files but instead
# explicitly list the source files.
add_executable(emulator src/main.c)
target_include_directories(emulator PRIVATE include) # Same as -Iinclude
add_correct_compile_flags(emulator)

# Test target
# Add/edit source files to this as needed!
enable_testing()
add_executable(test_emulator tests/test_cpu.c)

# Unity source files will be placed in `third_party` directory at some point
# thus need to add it to the `target_include_directories` command.
target_include_directories(test_emulator PRIVATE include)
add_correct_compile_flags(test_emulator)
