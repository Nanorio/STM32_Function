#ifndef __PWM_H
#define __PWM_H

void PWM_Init(void);
void PWM_Generate(uint16_t pulse,uint8_t duty_cycle);
extern volatile uint16_t pulse_count;

#endif
