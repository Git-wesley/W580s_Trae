#include "main.h"

// 串口接收缓冲区
uint8_t rx1buf[16];
// 接收标志位
uint8_t rx1_flag = 0;
// 接收计数
uint8_t rx1_count = 0;

// 命令定义
#define CMD_RELAY16_SET    0x01
#define CMD_RELAYSINGLE_SET 0x02
#define CMD_SENSOR_READ    0x04
#define CMD_INFO_READ      0x10

// 响应缓冲区
uint8_t tx_buf[16];

// 继电器状态保存
uint16_t relay_state = 0x0000;

// 最简单的延时函数
void delay(void)
{
  for (int i = 0; i < 1000000; i++)
  {
    // 空循环
  }
}

// 串口发送函数
void Uart1_SendByte(uint8_t byte)
{
  while (!(USART1->SR & USART_SR_TXE));
  USART1->DR = byte;
}

// 串口发送字符串
void Uart1_SendString(const char *str)
{
  while (*str)
  {
    Uart1_SendByte(*str++);
  }
}

// 串口发送缓冲区
void Uart1_Send_Buf(uint8_t *buf, uint8_t len)
{
  for (uint8_t i = 0; i < len; i++)
  {
    Uart1_SendByte(buf[i]);
  }
  // 每次发送后切换LED2状态
  GPIOC->ODR ^= (1 << 1);
}

// 串口初始化函数
void UART1_Init(void)
{
  // 启用GPIOA和USART1时钟
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
  RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
  
  // 配置PA9 (TX)、PA10 (RX) 为复用功能
  GPIOA->MODER &= ~(0x0F << 18); // 清除PA9-PA10模式位
  GPIOA->MODER |= (0x0A << 18);  // PA9-PA10复用功能
  
  // 配置为推挽输出，上拉，50MHz速度
  GPIOA->OTYPER &= ~(0x06);      // 推挽输出
  GPIOA->OSPEEDR |= (0x0F << 18); // 50MHz速度
  GPIOA->PUPDR |= (0x05 << 18);   // 上拉
  
  // 配置复用功能为USART1
  GPIOA->AFR[1] |= (7 << 4) | (7 << 8); // PA9-PA10复用为USART1

  // 配置波特率: 256000 (16MHz时钟下)
  USART1->BRR = 0x3F;

  // 配置USART1: 8位数据，1个停止位，无校验，无硬件流控制
  USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

// GPIO初始化函数
void GPIO_Init(void)
{
  // 启用所有GPIO时钟
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN | RCC_AHB1ENR_GPIOBEN | 
                  RCC_AHB1ENR_GPIODEN | RCC_AHB1ENR_GPIOEEN;
  
  // 配置LED引脚 (PC0-PC2)为输出
  GPIOC->MODER &= ~(0x3F); // 清除PC0-PC2的模式位
  GPIOC->MODER |= 0x15;    // 设置PC0-PC2为输出模式
  
  // 配置继电器引脚为输出
  // PB3-PB8
  GPIOB->MODER &= ~(0x3F << 6);  // 清除PB3-PB5模式位
  GPIOB->MODER |= (0x15 << 6);   // 设置PB3-PB5为输出
  GPIOB->MODER &= ~(0x3F << 12); // 清除PB6-PB7模式位
  GPIOB->MODER |= (0x15 << 12);  // 设置PB6-PB7为输出
  GPIOB->MODER &= ~(0x03 << 16); // 清除PB8模式位
  GPIOB->MODER |= (0x01 << 16);  // 设置PB8为输出
  
  // PD6-PD13
  GPIOD->MODER &= ~(0x3F << 12); // 清除PD6-PD7模式位
  GPIOD->MODER |= (0x15 << 12);  // 设置PD6-PD7为输出
  GPIOD->MODER &= ~(0xFF << 16); // 清除PD8-PD9模式位
  GPIOD->MODER |= (0x55 << 16);  // 设置PD8-PD9为输出
  GPIOD->MODER &= ~(0xFF << 20); // 清除PD10-PD11模式位
  GPIOD->MODER |= (0x55 << 20);  // 设置PD10-PD11为输出
  GPIOD->MODER &= ~(0xFF << 24); // 清除PD12-PD13模式位
  GPIOD->MODER |= (0x55 << 24);  // 设置PD12-PD13为输出
  
  // PC14-PC15 (使用32位类型转换避免移位溢出)
  GPIOC->MODER &= ~(0x3FUL << 28); // 清除PC14-PC15模式位
  GPIOC->MODER |= (0x15UL << 28);  // 设置PC14-PC15为输出
  
  // 配置传感器引脚为输入
  // PE10-PE15
  GPIOE->MODER &= ~(0xFF << 20); // 清除PE10-PE11模式位
  GPIOE->MODER &= ~(0xFF << 24); // 清除PE12-PE13模式位
  GPIOE->MODER &= ~(0xFFUL << 28); // 清除PE14-PE15模式位
  
  // PB10-PB15
  GPIOB->MODER &= ~(0xFF << 20); // 清除PB10-PB11模式位
  GPIOB->MODER &= ~(0xFF << 24); // 清除PB12-PB13模式位
  GPIOB->MODER &= ~(0xFFUL << 28); // 清除PB14-PB15模式位
  
  // 启用传感器引脚的上拉电阻
  GPIOE->PUPDR |= (0x55 << 20);  // PE10-PE11上拉
  GPIOE->PUPDR |= (0x55 << 24);  // PE12-PE13上拉
  GPIOE->PUPDR |= (0x55UL << 28);  // PE14-PE15上拉
  GPIOB->PUPDR |= (0x55 << 20);  // PB10-PB11上拉
  GPIOB->PUPDR |= (0x55 << 24);  // PB12-PB13上拉
  GPIOB->PUPDR |= (0x55UL << 28);  // PB14-PB15上拉
}

// 更新继电器硬件输出
void UpdateRelayHardware(void)
{
  // bit0-5: PB8, PB7, PB6, PB5, PB4, PB3
  if (relay_state & (1 << 0)) GPIOB->ODR |= (1 << 8);  else GPIOB->ODR &= ~(1 << 8);
  if (relay_state & (1 << 1)) GPIOB->ODR |= (1 << 7);  else GPIOB->ODR &= ~(1 << 7);
  if (relay_state & (1 << 2)) GPIOB->ODR |= (1 << 6);  else GPIOB->ODR &= ~(1 << 6);
  if (relay_state & (1 << 3)) GPIOB->ODR |= (1 << 5);  else GPIOB->ODR &= ~(1 << 5);
  if (relay_state & (1 << 4)) GPIOB->ODR |= (1 << 4);  else GPIOB->ODR &= ~(1 << 4);
  if (relay_state & (1 << 5)) GPIOB->ODR |= (1 << 3);  else GPIOB->ODR &= ~(1 << 3);
  
  // bit6-7: PD7, PD6
  if (relay_state & (1 << 6)) GPIOD->ODR |= (1 << 7);  else GPIOD->ODR &= ~(1 << 7);
  if (relay_state & (1 << 7)) GPIOD->ODR |= (1 << 6);  else GPIOD->ODR &= ~(1 << 6);
  
  // bit8-13: PD13, PD12, PD11, PD10, PD9, PD8
  if (relay_state & (1 << 8))  GPIOD->ODR |= (1 << 13); else GPIOD->ODR &= ~(1 << 13);
  if (relay_state & (1 << 9))  GPIOD->ODR |= (1 << 12); else GPIOD->ODR &= ~(1 << 12);
  if (relay_state & (1 << 10)) GPIOD->ODR |= (1 << 11); else GPIOD->ODR &= ~(1 << 11);
  if (relay_state & (1 << 11)) GPIOD->ODR |= (1 << 10); else GPIOD->ODR &= ~(1 << 10);
  if (relay_state & (1 << 12)) GPIOD->ODR |= (1 << 9);  else GPIOD->ODR &= ~(1 << 9);
  if (relay_state & (1 << 13)) GPIOD->ODR |= (1 << 8);  else GPIOD->ODR &= ~(1 << 8);
  
  // bit14-15: PC15, PC14
  if (relay_state & (1 << 14)) GPIOC->ODR |= (1 << 15); else GPIOC->ODR &= ~(1 << 15);
  if (relay_state & (1 << 15)) GPIOC->ODR |= (1 << 14); else GPIOC->ODR &= ~(1 << 14);
}

// 设置16路继电器（全部设置）
void SetRelay16(uint16_t value)
{
  relay_state = value;
  UpdateRelayHardware();
}

// 设置单个继电器（独立控制，不影响其他继电器）
void SetRelaySingle(uint8_t relay_num, uint8_t relay_status)
{
  if (relay_num < 1 || relay_num > 16) return;
  
  uint16_t bit_pos = relay_num - 1;
  
  if (relay_status)
  {
    relay_state |= (1 << bit_pos);  // 设置指定继电器
  }
  else
  {
    relay_state &= ~(1 << bit_pos); // 清除指定继电器
  }
  
  UpdateRelayHardware();
}

// 读取传感器状态
uint16_t ReadSensor(void)
{
  uint16_t sensor_value = 0;
  
  // bit0-5: PE10-PE15
  if (GPIOE->IDR & (1 << 10)) sensor_value |= (1 << 0);
  if (GPIOE->IDR & (1 << 11)) sensor_value |= (1 << 1);
  if (GPIOE->IDR & (1 << 12)) sensor_value |= (1 << 2);
  if (GPIOE->IDR & (1 << 13)) sensor_value |= (1 << 3);
  if (GPIOE->IDR & (1 << 14)) sensor_value |= (1 << 4);
  if (GPIOE->IDR & (1 << 15)) sensor_value |= (1 << 5);
  
  // bit6-11: PB10-PB15
  if (GPIOB->IDR & (1 << 10)) sensor_value |= (1 << 6);
  if (GPIOB->IDR & (1 << 11)) sensor_value |= (1 << 7);
  if (GPIOB->IDR & (1 << 12)) sensor_value |= (1 << 8);
  if (GPIOB->IDR & (1 << 13)) sensor_value |= (1 << 9);
  if (GPIOB->IDR & (1 << 14)) sensor_value |= (1 << 10);
  if (GPIOB->IDR & (1 << 15)) sensor_value |= (1 << 11);
  
  return sensor_value;
}

// 处理接收到的命令
void ProcessCommand(void)
{
  // 检查命令ID
  if (rx1buf[1] != 0xF0) // 主控命令ID：0xf0
  {
    return;
  }
  
  uint8_t command = rx1buf[2];
  
  // 初始化响应缓冲区
  tx_buf[0] = 0xE0; // 起始字节
  tx_buf[1] = 0xF0; // 设备ID
  tx_buf[2] = command; // 命令类型
  tx_buf[3] = 0x00; // 状态：成功
  
  // 填充其余字节为0
  for (uint8_t i = 4; i < 15; i++)
  {
    tx_buf[i] = 0x00;
  }
  tx_buf[15] = 0xE1; // 结束字节
  
  switch (command)
  {
    case CMD_RELAY16_SET:
      // 设置16路继电器
      {
        uint16_t relay_value = ((uint16_t)rx1buf[3] << 8) | rx1buf[4];
        SetRelay16(relay_value);
      }
      break;
    case CMD_RELAYSINGLE_SET:
      // 设置单个继电器（独立控制）
      {
        uint8_t relay_num = rx1buf[3];
        uint8_t relay_status = rx1buf[4];
        SetRelaySingle(relay_num, relay_status);
      }
      break;
    case CMD_SENSOR_READ:
      // 读取传感器状态
      {
        uint16_t sensor_value = ReadSensor();
        tx_buf[4] = (sensor_value >> 8) & 0xFF;
        tx_buf[5] = sensor_value & 0xFF;
      }
      break;
    case CMD_INFO_READ:
      // 读取版本信息
      tx_buf[4] = '1'; // 硬件版本号
      tx_buf[5] = '0';
      tx_buf[6] = '1'; // 软件版本号
      tx_buf[7] = '0';
      tx_buf[8] = '0'; // 客户版本号
      break;
    default:
      tx_buf[3] = 0x02; // 不支持的命令
      break;
  }
  
  // 发送响应
  Uart1_Send_Buf(tx_buf, 16);
  
  // 清除接收标志
  rx1_flag = 0;
}

int main(void)
{
  // 初始化GPIO
  GPIO_Init();
  
  // 初始化串口
  UART1_Init();
  
  // 上电后发送测试数据
  Uart1_SendString("W580S-2rd Ready!\r\n");
  
  uint32_t counter = 0;
  
  while (1)
  {
    // 每隔一段时间发送数据
    counter++;
    if (counter >= 2000000) // 约2秒
    {
      counter = 0;
      GPIOC->ODR ^= (1 << 0); // 切换LED1状态
    }
    
    // 轮询方式接收串口数据
    if (USART1->SR & USART_SR_RXNE)
    {
      uint8_t data = USART1->DR;
      
      if (data == 0xE0) // 起始字节
      {
        rx1_count = 0;
        rx1buf[rx1_count++] = data;
      }
      else if (rx1_count > 0 && rx1_count < 15)
      {
        rx1buf[rx1_count++] = data;
      }
      else if (rx1_count == 15 && data == 0xE1) // 结束字节
      {
        rx1buf[rx1_count] = data;
        rx1_flag = 1;
      }
      else
      {
        // 接收错误，重置
        rx1_count = 0;
      }
    }
    
    // 检查是否接收到命令
    if (rx1_flag)
    {
      ProcessCommand();
    }
  }
}

// 提供_exit函数的实现，以解决链接错误
void _exit(int status)
{
  while(1);
}
