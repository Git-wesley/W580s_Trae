/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __RELAY_H
#define __RELAY_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported functions prototypes ---------------------------------------------*/
void Relay_SetAll(uint16_t status);
void Relay_SetSingle(uint8_t relay_num, uint8_t status);

#ifdef __cplusplus
}
#endif

#endif /* __RELAY_H */
