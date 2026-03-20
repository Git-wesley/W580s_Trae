#include "sensor.h"
#include "main.h"

uint16_t Sensor_ReadAll(void)
{
  uint16_t status = 0;
  
  // PE10-PE15
  status |= ((GPIOE->IDR >> 10) & 0x01) << 0;
  status |= ((GPIOE->IDR >> 11) & 0x01) << 1;
  status |= ((GPIOE->IDR >> 12) & 0x01) << 2;
  status |= ((GPIOE->IDR >> 13) & 0x01) << 3;
  status |= ((GPIOE->IDR >> 14) & 0x01) << 4;
  status |= ((GPIOE->IDR >> 15) & 0x01) << 5;
  
  // PB10-PB15
  status |= ((GPIOB->IDR >> 10) & 0x01) << 6;
  status |= ((GPIOB->IDR >> 11) & 0x01) << 7;
  status |= ((GPIOB->IDR >> 12) & 0x01) << 8;
  status |= ((GPIOB->IDR >> 13) & 0x01) << 9;
  status |= ((GPIOB->IDR >> 14) & 0x01) << 10;
  status |= ((GPIOB->IDR >> 15) & 0x01) << 11;
  
  return status;
}

uint8_t Sensor_ReadSingle(uint8_t sensor_num)
{
  switch (sensor_num)
  {
    case 1:
      return (GPIOE->IDR >> 10) & 0x01;
    case 2:
      return (GPIOE->IDR >> 11) & 0x01;
    case 3:
      return (GPIOE->IDR >> 12) & 0x01;
    case 4:
      return (GPIOE->IDR >> 13) & 0x01;
    case 5:
      return (GPIOE->IDR >> 14) & 0x01;
    case 6:
      return (GPIOE->IDR >> 15) & 0x01;
    case 7:
      return (GPIOB->IDR >> 10) & 0x01;
    case 8:
      return (GPIOB->IDR >> 11) & 0x01;
    case 9:
      return (GPIOB->IDR >> 12) & 0x01;
    case 10:
      return (GPIOB->IDR >> 13) & 0x01;
    case 11:
      return (GPIOB->IDR >> 14) & 0x01;
    case 12:
      return (GPIOB->IDR >> 15) & 0x01;
    default:
      return 0;
  }
}
