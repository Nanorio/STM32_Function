#ifndef __USART1_H
#define __USART1_H

#include <stdio.h>

void Usart1_Init(uint32_t Baud,uint8_t Preempt,uint8_t Response);
void Usart1_SendByte(uint8_t Byte);
void Usart1_SendArray(uint8_t *Array, uint16_t Length);
void Usart1_SendString(char *String);
void Usart1_SendNumber(uint32_t Number, uint8_t Length);
void Usart1_Printf(char *format, ...);

uint8_t Usart1_GetRxFlag(void);
uint8_t Usart1_GetRxData(void);

#endif
