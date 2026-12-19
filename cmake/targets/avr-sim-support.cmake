# The support code linked into every test program for the simulated AVR, as tools::test_support:
# output on USART0 and the exit status line (targets/avr-sim/support.c), the periodic test
# interrupt (targets/test_tick.h), and the 16-bit atomics that avr-gcc calls
# (targets/avr/atomic.c).
# Included after each project() call through CMAKE_PROJECT_INCLUDE, so it defines the target once.

if(NOT TARGET tools_test_support)
    cmake_path(SET tools_targets_dir NORMALIZE ${CMAKE_CURRENT_LIST_DIR}/../../targets)
    set(tools_avr_sim_dir ${tools_targets_dir}/avr-sim)
    set(tools_avr_dir ${tools_targets_dir}/avr)

    # A failed assert prints its message before abort() (avr-libc's assert.h); for every target
    # of the project, so that asserts in library code print too.
    add_compile_definitions(__ASSERT_USE_STDERR)

    add_library(tools_test_support OBJECT ${tools_avr_sim_dir}/support.c
                                          ${tools_avr_sim_dir}/test_tick.c
                                          ${tools_avr_dir}/atomic.c)
    target_include_directories(tools_test_support PUBLIC ${tools_targets_dir})
    target_compile_definitions(tools_test_support PRIVATE F_CPU=${TOOLS_AVR_SIM_F_CPU}UL)
    target_link_options(tools_test_support INTERFACE -Wl,--wrap=main -Wl,--wrap=abort)
    add_library(tools::test_support ALIAS tools_test_support)
endif()
