# Build test programs for an AVR and run them in simavr: `ctest` runs each test program through
# run/simavr-run, which passes its output through and exits with the status the program printed
# last. Needs simavr and python3 on the PATH.
#
# The simulated chip is the ATmega1284P: the same AVR core and avr-gcc ABI as the ATmega128A, with
# 16 KB of RAM instead of 4 KB, so that test fixtures fit (avr-libc iom1284p.h and iom128a.h). The
# tests check how code behaves on AVR (16-bit int, no lock-free 16-bit atomics, 32-bit double),
# not one chip's memory limits; compile for the ATmega128A itself with
# cmake/toolchains/avr-atmega128a.cmake.

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR avr)

set(CMAKE_C_COMPILER avr-gcc)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_C_FLAGS_INIT "-mmcu=atmega1284p")

# Runs after each project() call and defines tools::test_support (avr-sim-support.cmake).
set(CMAKE_PROJECT_INCLUDE ${CMAKE_CURRENT_LIST_DIR}/avr-sim-support.cmake)

# The simulated clock, in Hz; the test support code gets it as F_CPU (avr-sim-support.cmake).
set(TOOLS_AVR_SIM_F_CPU 16000000)

set(CMAKE_CROSSCOMPILING_EMULATOR
    ${CMAKE_CURRENT_LIST_DIR}/../../run/simavr-run --mcu atmega1284p --freq ${TOOLS_AVR_SIM_F_CPU})
