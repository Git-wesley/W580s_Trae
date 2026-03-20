cmake_minimum_required(VERSION 3.10)
project(W580S-2rd C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 定义STM32相关变量
set(STM32F4xx TRUE)
set(STM32F407xx TRUE)
set(STM32F407ZG TRUE)

# 包含STM32F407的设备文件和启动文件
set(STM32CUBEMX_PATH "${CMAKE_SOURCE_DIR}/../STM32CubeF4")

# 源文件
set(SOURCES
    src/main.c
    src/usart.c
    src/gpio.c
    src/protocol.c
    src/relay.c
    src/sensor.c
    src/startup_stm32f407zgx.s
)

# 头文件路径
include_directories(
    include
    ${STM32CUBEMX_PATH}/Drivers/STM32F4xx_HAL_Driver/Inc
    ${STM32CUBEMX_PATH}/Drivers/CMSIS/Device/ST/STM32F4xx/Include
    ${STM32CUBEMX_PATH}/Drivers/CMSIS/Include
)

# 编译选项
add_compile_definitions(
    STM32F407xx
    USE_HAL_DRIVER
)

add_compile_options(
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -Wall
    -Wextra
    -Wpedantic
    -O0
    -g
)

# 链接选项
add_link_options(
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -T${CMAKE_SOURCE_DIR}/config/STM32F407VGTx_FLASH.ld
    -Wl,-Map=${PROJECT_NAME}.map
    --specs=nano.specs
    --specs=nosys.specs
)

# 生成可执行文件
add_executable(${PROJECT_NAME}.elf ${SOURCES})

# 生成hex文件
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary ${PROJECT_NAME}.elf ${PROJECT_NAME}.bin
    COMMENT "Generating hex and bin files"
)
