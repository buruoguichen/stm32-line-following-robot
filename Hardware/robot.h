#ifndef __ROBOT_H
#define __ROBOT_H

#include "stm32f10x.h"

/**
 * @brief  Initialize robot motor control (PWM)
 */
void robot_Init(void);

/* 两轮 PWM 输出：left/right 为正转占空比，负值为反转占空比，0 为停止
   左轮 ENA = PB6(TIM4_CH1)，右轮 ENB = PB8(TIM4_CH3) */
void robot_speed(int8_t left, int8_t right);

/* Basic motion functions */
void makerobo_run(int8_t speed, uint16_t time);        /* Move forward       */
void makerobo_brake(uint16_t time);                    /* Brake / stop       */
void makerobo_Left(int8_t speed, uint16_t time);       /* Pivot left         */
void makerobo_Spin_Left(int8_t speed, uint16_t time);  /* Spin left in-place */
void makerobo_Right(int8_t speed, uint16_t time);      /* Pivot right        */
void makerobo_Spin_Right(int8_t speed, uint16_t time); /* Spin right in-place*/
void makerobo_back(int8_t speed, uint16_t time);       /* Move backward      */

#endif /* __ROBOT_H */

