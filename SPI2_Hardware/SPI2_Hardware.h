#ifndef __SPI2_HARDWARE_H
#define __SPI2_HARDWARE_H

void SPI2_Hardware_Init(void);
void SPI2_Hardware_Start(void);
void SPI2_Hardware_Stop(void);
uint8_t SPI2_Hardware_SwapByte(uint8_t ByteSend);

#endif
