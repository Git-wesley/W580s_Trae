#include "relay.h"
#include "main.h"

void Relay_SetAll(uint16_t status)
{
  // PB8
  if (status & 0x0001)
    GPIOB->ODR |= (1 << 8);
  else
    GPIOB->ODR &= ~(1 << 8);
  
  // PB7
  if (status & 0x0002)
    GPIOB->ODR |= (1 << 7);
  else
    GPIOB->ODR &= ~(1 << 7);
  
  // PB6
  if (status & 0x0004)
    GPIOB->ODR |= (1 << 6);
  else
    GPIOB->ODR &= ~(1 << 6);
  
  // PB5
  if (status & 0x0008)
    GPIOB->ODR |= (1 << 5);
  else
    GPIOB->ODR &= ~(1 << 5);
  
  // PB4
  if (status & 0x0010)
    GPIOB->ODR |= (1 << 4);
  else
    GPIOB->ODR &= ~(1 << 4);
  
  // PB3
  if (status & 0x0020)
    GPIOB->ODR |= (1 << 3);
  else
    GPIOB->ODR &= ~(1 << 3);
  
  // PD7
  if (status & 0x0040)
    GPIOD->ODR |= (1 << 7);
  else
    GPIOD->ODR &= ~(1 << 7);
  
  // PD6
  if (status & 0x0080)
    GPIOD->ODR |= (1 << 6);
  else
    GPIOD->ODR &= ~(1 << 6);
  
  // PD13
  if (status & 0x0100)
    GPIOD->ODR |= (1 << 13);
  else
    GPIOD->ODR &= ~(1 << 13);
  
  // PD12
  if (status & 0x0200)
    GPIOD->ODR |= (1 << 12);
  else
    GPIOD->ODR &= ~(1 << 12);
  
  // PD11
  if (status & 0x0400)
    GPIOD->ODR |= (1 << 11);
  else
    GPIOD->ODR &= ~(1 << 11);
  
  // PD10
  if (status & 0x0800)
    GPIOD->ODR |= (1 << 10);
  else
    GPIOD->ODR &= ~(1 << 10);
  
  // PD9
  if (status & 0x1000)
    GPIOD->ODR |= (1 << 9);
  else
    GPIOD->ODR &= ~(1 << 9);
  
  // PD8
  if (status & 0x2000)
    GPIOD->ODR |= (1 << 8);
  else
    GPIOD->ODR &= ~(1 << 8);
  
  // PC14
  if (status & 0x4000)
    GPIOC->ODR |= (1 << 14);
  else
    GPIOC->ODR &= ~(1 << 14);
  
  // PC15
  if (status & 0x8000)
    GPIOC->ODR |= (1 << 15);
  else
    GPIOC->ODR &= ~(1 << 15);
}

void Relay_SetSingle(uint8_t relay_num, uint8_t status)
{
  switch (relay_num)
  {
    case 1:
      if (status)
        GPIOB->ODR |= (1 << 8);
      else
        GPIOB->ODR &= ~(1 << 8);
      break;
    case 2:
      if (status)
        GPIOB->ODR |= (1 << 7);
      else
        GPIOB->ODR &= ~(1 << 7);
      break;
    case 3:
      if (status)
        GPIOB->ODR |= (1 << 6);
      else
        GPIOB->ODR &= ~(1 << 6);
      break;
    case 4:
      if (status)
        GPIOB->ODR |= (1 << 5);
      else
        GPIOB->ODR &= ~(1 << 5);
      break;
    case 5:
      if (status)
        GPIOB->ODR |= (1 << 4);
      else
        GPIOB->ODR &= ~(1 << 4);
      break;
    case 6:
      if (status)
        GPIOB->ODR |= (1 << 3);
      else
        GPIOB->ODR &= ~(1 << 3);
      break;
    case 7:
      if (status)
        GPIOD->ODR |= (1 << 7);
      else
        GPIOD->ODR &= ~(1 << 7);
      break;
    case 8:
      if (status)
        GPIOD->ODR |= (1 << 6);
      else
        GPIOD->ODR &= ~(1 << 6);
      break;
    case 9:
      if (status)
        GPIOD->ODR |= (1 << 13);
      else
        GPIOD->ODR &= ~(1 << 13);
      break;
    case 10:
      if (status)
        GPIOD->ODR |= (1 << 12);
      else
        GPIOD->ODR &= ~(1 << 12);
      break;
    case 11:
      if (status)
        GPIOD->ODR |= (1 << 11);
      else
        GPIOD->ODR &= ~(1 << 11);
      break;
    case 12:
      if (status)
        GPIOD->ODR |= (1 << 10);
      else
        GPIOD->ODR &= ~(1 << 10);
      break;
    case 13:
      if (status)
        GPIOD->ODR |= (1 << 9);
      else
        GPIOD->ODR &= ~(1 << 9);
      break;
    case 14:
      if (status)
        GPIOD->ODR |= (1 << 8);
      else
        GPIOD->ODR &= ~(1 << 8);
      break;
    case 15:
      if (status)
        GPIOC->ODR |= (1 << 14);
      else
        GPIOC->ODR &= ~(1 << 14);
      break;
    case 16:
      if (status)
        GPIOC->ODR |= (1 << 15);
      else
        GPIOC->ODR &= ~(1 << 15);
      break;
    default:
      break;
  }
}
