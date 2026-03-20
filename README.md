# W580S-2rd 嵌入式程序

基于STM32F407ZG微控制器的W580S-2rd开发板嵌入式程序。

## 硬件规格

- **MCU**: STM32F407ZG (Cortex-M4, 168MHz)
- **时钟**: 内部HSI 16MHz / 外部晶振 25MHz
- **LED**: PC0-PC2
- **继电器**: 16路 (PB3-PB8, PD6-PD13, PC14-PC15)
- **传感器**: 12路 (PE10-PE15, PB10-PB15)
- **串口**: USART1 (PA9-TX, PA10-RX)

## 功能特性

- LED状态指示
- 16路继电器独立控制
- 12路传感器状态读取
- 串口通信协议（256000波特率）

## 通信协议

### 数据帧格式
- 帧头: 0xE0
- 设备ID: 0xF0
- 命令码: 1字节
- 数据: 12字节
- 帧尾: 0xE1
- 总长度: 16字节

### 支持的命令

| 命令码 | 功能 | 说明 |
|--------|------|------|
| 0x01 | 设置16路继电器 | 同时控制所有继电器 |
| 0x02 | 设置单个继电器 | 独立控制单个继电器 |
| 0x04 | 读取传感器状态 | 读取12路传感器状态 |
| 0x10 | 读取版本信息 | 读取硬件/软件版本 |

## 编译

### 前提条件
- arm-none-eabi-gcc 工具链
- make 构建工具

### 编译命令
```bash
cd W580S-2rd
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard \
  -Wall -Wextra -Wpedantic -O0 -g -DSTM32F407xx -DSTM32F407ZG \
  -Iinclude -Isrc src/main.c src/startup_stm32f407xx.S \
  -T config/STM32F407VGTx_FLASH.ld -o W580S-2rd.elf

arm-none-eabi-objcopy -O ihex W580S-2rd.elf W580S-2rd.hex
arm-none-eabi-objcopy -O binary W580S-2rd.elf W580S-2rd.bin
```

## 烧录

使用J-Link或其他支持STM32F407的烧录工具。

## 版本信息

- 硬件版本: V1.0
- 软件版本: V1.0
- 客户版本: 0

## 许可证

MIT License
