# Build test programs for the ATmega128A and run them in simavr, on its ATmega128 core at 16 MHz:
# `ctest` runs each test program through run/simavr-run, which passes its output through and
# exits with the status the program printed last. Needs simavr and python3 on the PATH.

include(${CMAKE_CURRENT_LIST_DIR}/../toolchains/avr-atmega128a.cmake)

# Runs after each project() call and defines tools::test_support (atmega128-sim-support.cmake).
set(CMAKE_PROJECT_INCLUDE ${CMAKE_CURRENT_LIST_DIR}/atmega128-sim-support.cmake)

set(CMAKE_CROSSCOMPILING_EMULATOR
    ${CMAKE_CURRENT_LIST_DIR}/../../run/simavr-run --mcu atmega128 --freq 16000000)
