cmake_minimum_required(VERSION 3.13)

if(NOT DEFINED ENV{PICO_SDK_PATH})
    message(FATAL_ERROR "Environment variable PICO_SDK_PATH is not defined. Please set it and try again.")
endif()

if(NOT DEFINED ENV{POLOLU_LIB_PATH})
    message(FATAL_ERROR "Environment variable POLOLU_LIB_PATH is not defined. Please set it and try again.")
endif()

include("$ENV{PICO_SDK_PATH}/pico_sdk_init.cmake")

project(project C CXX ASM)
add_compile_options(-Wall -Wextra)

pico_sdk_init()

add_subdirectory("$ENV{POLOLU_LIB_PATH}" pololu_3pi_2040_robot)


# Test PID executable - line following with PID control
#add_executable(test_pid test_pid.c)
#pico_enable_stdio_usb(test_pid 1)
# pico_enable_stdio_uart(test_pid 0)
# pico_add_extra_outputs(test_pid)
# target_link_libraries(test_pid
#     pico_stdlib
#     hardware_pio
#     pololu_3pi_2040_robot
# )

# main
add_executable(main main.c encoder.c)
pico_enable_stdio_usb(main 1)
pico_enable_stdio_uart(main 0)
pico_add_extra_outputs(main)
target_link_libraries(main
    pico_stdlib
    hardware_pio
    pololu_3pi_2040_robot
)