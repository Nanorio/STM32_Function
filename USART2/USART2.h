#ifndef __USART2_H
#define __USART2_H

#include <stdio.h>

void Usart2_Init(uint32_t Baud,uint8_t Preempt,uint8_t Response);
void Usart2_SendByte(uint8_t Byte);
void Usart2_SendArray(uint8_t *Array, uint16_t Length);
void Usart2_SendString(char *String);
void Usart2_SendNumber(uint32_t Number, uint8_t Length);
void Usart2_Printf(char *format, ...);

uint8_t Usart2_GetRxFlag(void);
uint8_t Usart2_GetRxData(void);

#endif
