#ifndef __PWM_H
#define __PWM_H

/**
 * @brief  Initialize TIM4 CH1-CH4 PWM outputs for motor control
 *         PB6(CH1), PB7(CH2), PB8(CH3), PB9(CH4)
 *         PWM frequency ≈ 72MHz / 36 / 100 = 20 kHz
 */
void PWM_Init(void);

#endif /* __PWM_H */
