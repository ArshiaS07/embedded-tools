# The support code linked into every test program for the STM32F407, as tools::test_support:
# startup and exit (targets/stm32f407/startup.c), the linker script, and newlib with Arm
# semihosting (librdimon) for output. Included after each project() call through
# CMAKE_PROJECT_INCLUDE, so it defines the target once.

if(NOT TARGET tools_test_support)
    cmake_path(SET tools_stm32f407_dir NORMALIZE ${CMAKE_CURRENT_LIST_DIR}/../../targets/stm32f407)

    add_library(tools_test_support OBJECT ${tools_stm32f407_dir}/startup.c)
    target_link_options(tools_test_support INTERFACE
        -T${tools_stm32f407_dir}/stm32f407.ld
        -nostartfiles
        --specs=rdimon.specs
        -Wl,--gc-sections
        -Wl,--wrap=_exit)
    set_property(TARGET tools_test_support APPEND PROPERTY
                 INTERFACE_LINK_DEPENDS ${tools_stm32f407_dir}/stm32f407.ld)
    add_library(tools::test_support ALIAS tools_test_support)
endif()
