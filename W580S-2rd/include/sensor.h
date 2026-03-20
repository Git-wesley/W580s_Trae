/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SENSOR_H
#define __SENSOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported functions prototypes ---------------------------------------------*/
uint16_t Sensor_ReadAll(void);
uint8_t Sensor_ReadSingle(uint8_t sensor_num);

#ifdef __cplusplus
}
#endif

#endif /* __SENSOR_H */
