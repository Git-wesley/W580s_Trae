#include "protocol.h"
#include "main.h"
#include "relay.h"
#include "sensor.h"
#include <stddef.h>

#define FRAME_SIZE 16
#define FRAME_HEADER 0xE0
#define FRAME_TAIL 0xE1
#define DEVICE_ID 0xF0

#define CMD_CONTROL_ALL_RELAY 0x01
#define CMD_CONTROL_SINGLE_RELAY 0x02
#define CMD_READ_SENSOR 0x04
#define CMD_READ_VERSION 0x10

#define RESULT_SUCCESS 0x00
#define RESULT_DEVICE_ID_ERROR 0x01
#define RESULT_UNSUPPORTED_COMMAND 0x02
#define RESULT_EXTENSION_ERROR 0x03
#define RESULT_PARAMETER_ERROR 0x04
#define RESULT_OTHER_ERROR 0x05

uint8_t rx_buffer[FRAME_SIZE];
uint8_t tx_buffer[FRAME_SIZE];

void Protocol_Process(void)
{
  static uint8_t rx_index = 0;
  static uint8_t rx_state = 0;
  uint8_t rx_data;
  
  // 检查是否有数据可读
  if (USART1->SR & USART_SR_RXNE)
  {
    rx_data = USART1->DR; // 直接读取数据，避免阻塞
    
    switch (rx_state)
    {
      case 0:
        if (rx_data == FRAME_HEADER)
        {
          rx_buffer[rx_index++] = rx_data;
          rx_state = 1;
        }
        break;
      case 1:
        rx_buffer[rx_index++] = rx_data;
        rx_state = 2;
        break;
      case 2:
        rx_buffer[rx_index++] = rx_data;
        rx_state = 3;
        break;
      case 3:
        rx_buffer[rx_index++] = rx_data;
        if (rx_index >= FRAME_SIZE - 1) // 接收完15个字节（索引0-14）
        {
          rx_state = 4;
        }
        break;
      case 4:
        if (rx_data == FRAME_TAIL)
        {
          rx_buffer[rx_index] = rx_data; // 存储帧尾（索引15）
          ProcessCommand(rx_buffer);
        }
        // 重置状态
        rx_index = 0;
        rx_state = 0;
        break;
      default:
        rx_index = 0;
        rx_state = 0;
        break;
    }
  }
}

void ProcessCommand(uint8_t* buffer)
{
  uint8_t device_id = buffer[1];
  uint8_t command = buffer[2];
  
  if (device_id != DEVICE_ID)
  {
    SendResponse(command, RESULT_DEVICE_ID_ERROR, NULL);
    return;
  }
  
  switch (command)
  {
    case CMD_CONTROL_ALL_RELAY:
      ControlAllRelay(buffer);
      break;
    case CMD_CONTROL_SINGLE_RELAY:
      ControlSingleRelay(buffer);
      break;
    case CMD_READ_SENSOR:
      ReadSensor();
      break;
    case CMD_READ_VERSION:
      ReadVersion();
      break;
    default:
      SendResponse(command, RESULT_UNSUPPORTED_COMMAND, NULL);
      break;
  }
}

void ControlAllRelay(uint8_t* buffer)
{
  uint16_t relay_status = (buffer[3] << 8) | buffer[4];
  Relay_SetAll(relay_status);
  SendResponse(CMD_CONTROL_ALL_RELAY, RESULT_SUCCESS, NULL);
}

void ControlSingleRelay(uint8_t* buffer)
{
  uint8_t relay_num = buffer[3];
  uint8_t relay_status = buffer[4];
  
  if (relay_num < 1 || relay_num > 16)
  {
    SendResponse(CMD_CONTROL_SINGLE_RELAY, RESULT_PARAMETER_ERROR, NULL);
    return;
  }
  
  Relay_SetSingle(relay_num, relay_status);
  SendResponse(CMD_CONTROL_SINGLE_RELAY, RESULT_SUCCESS, NULL);
}

void ReadSensor(void)
{
  uint16_t sensor_status = Sensor_ReadAll();
  uint8_t response_data[11] = {0};
  response_data[0] = (sensor_status >> 8) & 0xFF;
  response_data[1] = sensor_status & 0xFF;
  SendResponse(CMD_READ_SENSOR, RESULT_SUCCESS, response_data);
}

void ReadVersion(void)
{
  uint8_t response_data[11] = {0};
  response_data[0] = '1'; // 硬件版本号高位
  response_data[1] = '0'; // 硬件版本号低位
  response_data[2] = '1'; // 软件版本号高位
  response_data[3] = '0'; // 软件版本号低位
  response_data[4] = '0'; // 客户版本号
  SendResponse(CMD_READ_VERSION, RESULT_SUCCESS, response_data);
}

void SendResponse(uint8_t command, uint8_t result, uint8_t* data)
{
  tx_buffer[0] = FRAME_HEADER;
  tx_buffer[1] = DEVICE_ID;
  tx_buffer[2] = command;
  tx_buffer[3] = result;
  
  if (data != NULL)
  {
    for (int i = 0; i < 11; i++)
    {
      tx_buffer[4 + i] = data[i];
    }
  }
  else
  {
    for (int i = 0; i < 11; i++)
    {
      tx_buffer[4 + i] = 0;
    }
  }
  
  tx_buffer[15] = FRAME_TAIL;
  for (int i = 0; i < FRAME_SIZE; i++)
  {
    USART1_SendByte(tx_buffer[i]);
  }
}
