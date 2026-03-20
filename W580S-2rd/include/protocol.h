/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PROTOCOL_H
#define __PROTOCOL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported functions prototypes ---------------------------------------------*/
void Protocol_Process(void);
void ProcessCommand(uint8_t* buffer);
void ControlAllRelay(uint8_t* buffer);
void ControlSingleRelay(uint8_t* buffer);
void ReadSensor(void);
void ReadVersion(void);
void SendResponse(uint8_t command, uint8_t result, uint8_t* data);

#ifdef __cplusplus
}
#endif

#endif /* __PROTOCOL_H */
