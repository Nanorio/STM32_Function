#ifndef __SPI1_HARDWARE_H
#define __SPI1_HARDWARE_H

void SPI1_Hardware_Init(void);
void SPI1_Hardware_Start(void);
void SPI1_Hardware_Stop(void);
uint8_t SPI1_Hardware_SwapByte(uint8_t ByteSend);

#endif
