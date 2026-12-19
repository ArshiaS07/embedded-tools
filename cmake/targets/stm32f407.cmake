# Build test programs for the STM32F407 and run them on a board through the debug probe, with
# probe-rs: `ctest` flashes each test program, runs it, prints what it writes over semihosting
# and takes its exit status. Needs the board connected and probe-rs on the PATH.

include(${CMAKE_CURRENT_LIST_DIR}/../toolchains/arm-none-eabi-cortex-m4.cmake)

# Runs after each project() call and defines tools::test_support (stm32f407-support.cmake).
set(CMAKE_PROJECT_INCLUDE ${CMAKE_CURRENT_LIST_DIR}/stm32f407-support.cmake)

set(CMAKE_CROSSCOMPILING_EMULATOR probe-rs run --chip STM32F407IGTx --protocol swd)
