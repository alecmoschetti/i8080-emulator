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

# Create emulator library
# Creating a library for our emulator code allows both our main driver and the
# unit test application access to the emulator code
add_library(emulator_lib STATIC
    src/branch.c
    src/disas.c
    src/cpu.c
    src/mem.c
    src/logic.c
    src/arithmetic.c
    src/transfer.c
    src/control.c
    src/stack.c
    src/io.c
)
target_compile_definitions(emulator_lib PUBLIC UNIT_TEST)

# Set the include directory as a public interface for dependencies
# Dependencies that link to emulator_lib
# will automatically get the include directory
target_include_directories(emulator_lib PUBLIC include)

# Main build executable
# Add source files to this as needed!
# Modern CMake guide said we shouldn't GLOB files but instead
# explicitly list the source files.
add_executable(emulator src/main.c)
target_link_libraries(emulator emulator_lib)
add_correct_compile_flags(emulator)

# Enable ctest
enable_testing()

# Add Unity library
add_library(Unity STATIC
    third_party/Unity/src/unity.c
)

# Disable clang-tidy from looking at Unity code
set_target_properties(Unity PROPERTIES
    C_CLANG_TIDY ""
)


target_include_directories(Unity PUBLIC
    third_party/Unity/src
)

# Test target
# For other tests in the future, add separate executable as shown below
# Should have one executable per test source file
# because each will have its own main function
add_executable(test_disas tests/test_disas.c)
add_executable(test_mem tests/test_mem.c)
add_executable(test_parity tests/test_parity.c)
add_executable(test_op_add tests/test_op_add.c)
add_executable(test_op_adc tests/test_op_adc.c)
add_executable(test_op_sub tests/test_op_sub.c)
add_executable(test_op_sbb tests/test_op_sbb.c)
add_executable(test_transfer tests/test_transfer.c)
add_executable(test_stack tests/test_stack.c)
add_executable(test_control tests/test_control.c)
add_executable(test_branch tests/test_branch.c)
add_executable(test_io tests/test_io.c)

target_link_libraries(test_disas
    Unity
    emulator_lib
)

target_link_libraries(test_mem
    Unity
    emulator_lib
)

target_link_libraries(test_parity
    Unity
    emulator_lib
)

target_link_libraries(test_op_add
    Unity
    emulator_lib
)

target_link_libraries(test_op_adc
    Unity
    emulator_lib
)

target_link_libraries(test_op_sub
    Unity
    emulator_lib
)

target_link_libraries(test_op_sbb
    Unity
    emulator_lib
)

target_link_libraries(test_transfer
    Unity
    emulator_lib
)

target_link_libraries(test_stack
    Unity
    emulator_lib
)

target_link_libraries(test_control
    Unity
    emulator_lib
)

target_link_libraries(test_io
    Unity
    emulator_lib
)

target_link_libraries(test_mem
    Unity
    emulator_lib
)

target_link_libraries(test_branch
	Unity
	emulator_lib
)

add_correct_compile_flags(test_disas)
add_correct_compile_flags(test_mem)
add_correct_compile_flags(test_parity)
add_correct_compile_flags(test_op_add)
add_correct_compile_flags(test_op_adc)
add_correct_compile_flags(test_op_sub)
add_correct_compile_flags(test_op_sbb)
add_correct_compile_flags(test_transfer)
add_correct_compile_flags(test_stack)
add_correct_compile_flags(test_control)
add_correct_compile_flags(test_io)
add_correct_compile_flags(test_branch)

# Register tests with ctest
add_test(NAME test_disas COMMAND test_disas)
add_test(NAME test_mem COMMAND test_mem)
add_test(NAME test_parity COMMAND test_parity)
add_test(NAME test_op_add COMMAND test_op_add)
add_test(NAME test_op_adc COMMAND test_op_adc)
add_test(NAME test_op_sub COMMAND test_op_sub)
add_test(NAME test_op_sbb COMMAND test_op_sbb)
add_test(NAME test_transfer COMMAND test_transfer)
add_test(NAME test_stack COMMAND test_stack)
add_test(NAME test_control COMMAND test_control)
add_test(NAME test_io COMMAND test_io)
add_test(NAME test_branch COMMAND test_branch)
