cmake_minimum_required(VERSION 3.23...4.1)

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

# ==========================================
# macOS-specific search path adjustments
# ==========================================
if(APPLE)
    # Force CMake to prioritize standard UNIX paths (Homebrew) over Apple Frameworks
    set(CMAKE_FIND_FRAMEWORK LAST)
    
    # Explicitly add Homebrew directories to the prefix path and include paths
    if(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "arm64")
        list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew") # Apple Silicon
        include_directories("/opt/homebrew/include")   # Fix for <SDL2/SDL_mixer.h>
    else()
        list(APPEND CMAKE_PREFIX_PATH "/usr/local")    # Intel Mac
        include_directories("/usr/local/include")      # Fix for <SDL2/SDL_mixer.h>
    endif()
endif()
# ==========================================

# Integrate SDL2
# Based on wiki.libsdl.org/SDL2/README-cmake
# Look for SDL2 package, look for SDL2 component, fail if none can be found
find_package(SDL2 REQUIRED CONFIG REQUIRED COMPONENTS SDL2)

# Look for SDL2 package, look for SDL2main component, do not fail when SDL2main
# is not available
find_package(SDL2 REQUIRED CONFIG COMPONENTS SDL2main)

# Look for SDL2 Mixer component
find_package(SDL2_mixer REQUIRED CONFIG COMPONENTS SDL2_mixer)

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
    src/hardware.c
    src/platform.c
    src/clock.c
    src/renderer.c
)
target_link_libraries(emulator_lib PUBLIC
    SDL2::SDL2
    SDL2_mixer::SDL2_mixer
)

target_compile_definitions(emulator_lib PUBLIC
    UNIT_TEST
    _POSIX_C_SOURCE=199309L
)

# Set the include directory as a public interface for dependencies
# Dependencies that link to emulator_lib
# will automatically get the include directory
target_include_directories(emulator_lib PUBLIC
    include
    ${SDL2_INCLUDE_DIRS}
)

# Link to the actual SDL2 library
# SDL2::SDL2 is the shared library, SDL2::SDL2-static is the static SDL library
target_link_libraries(emulator_lib PUBLIC SDL2::SDL2)

# Main build executable
add_executable(emulator src/main.c)
#target_compile_definitions(emulator PRIVATE _POSIX_C_SOURCE=199309L)

# SDL2::SDL2main may or may not be available
# It is required by Windows GUI applications, for example
if(TARGET SDL2::SDL2main)
    # It has an implicit dependency on SDL2 functions, so it must be added
    # before SDL2::SDL2
    target_link_libraries(emulator PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(emulator PRIVATE
    emulator_lib
    SDL2_mixer::SDL2_mixer
)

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

# Function that sets up a new test
function(add_emulator_test test_name test_file)
    add_executable(${test_name} ${test_file})
    target_link_libraries(${test_name}
        Unity
        emulator_lib
    )
    add_correct_compile_flags(${test_name})
    add_test(NAME ${test_name} COMMAND ${test_name})
endfunction()

# To add a new test, call the function here:
add_emulator_test(test_disas tests/test_disas.c)
add_emulator_test(test_mem tests/test_mem.c)
add_emulator_test(test_parity tests/test_parity.c)
add_emulator_test(test_aux_carry tests/test_aux_carry.c)
add_emulator_test(test_op_add tests/test_op_add.c)
add_emulator_test(test_op_adc tests/test_op_adc.c)
add_emulator_test(test_op_sub tests/test_op_sub.c)
add_emulator_test(test_op_sbb tests/test_op_sbb.c)
add_emulator_test(test_transfer tests/test_transfer.c)
add_emulator_test(test_stack tests/test_stack.c)
add_emulator_test(test_control tests/test_control.c)
add_emulator_test(test_branch tests/test_branch.c)
add_emulator_test(test_io tests/test_io.c)
add_emulator_test(test_op_inx tests/test_op_inx.c)
add_emulator_test(test_op_dcx tests/test_op_dcx.c)
add_emulator_test(test_op_inr tests/test_op_inr.c)
add_emulator_test(test_op_dcr tests/test_op_dcr.c)
add_emulator_test(test_op_dad tests/test_op_dad.c)
add_emulator_test(test_op_adi tests/test_op_adi.c)
add_emulator_test(test_op_aci tests/test_op_aci.c)
add_emulator_test(test_op_sui tests/test_op_sui.c)
add_emulator_test(test_op_sbi tests/test_op_sbi.c)
add_emulator_test(test_logic tests/test_logic.c)
add_emulator_test(test_interrupts tests/test_interrupts.c)
add_emulator_test(test_shift tests/test_shift.c)

if (DEFINED CPUDIAG)
    # Creates a preprocessor define var of the relative path
    # for the cpudiag.bin test file to be made available in test_cpudiag.c
    # https://cmake.org/cmake/help/latest/prop_tgt/COMPILE_DEFINITIONS.html
    add_emulator_test(test_cpudiag tests/test_cpudiag.c)
    target_compile_definitions(test_cpudiag PRIVATE
        CPUDIAG_BIN_PATH="${CMAKE_SOURCE_DIR}/tests/cpudiag.bin"
    )
endif()
