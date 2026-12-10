#include "stm32f10x.h"
#include "PWM.h"
#include "robot.h"
#include "Delay.h"

/* 两轮 PWM 输出（ENA/ENB 接 PWM）
   左轮: ENA = PB6 (TIM4_CH1)，方向 IN1 = PB7, IN2 = PB5
   右轮: ENB = PB8 (TIM4_CH3)，方向 IN3 = PB9, IN4 = PB1 */
#define LEFT_IN1_PIN   GPIO_Pin_7
#define LEFT_IN2_PIN   GPIO_Pin_5
#define RIGHT_IN3_PIN  GPIO_Pin_9
#define RIGHT_IN4_PIN  GPIO_Pin_1
#define DIR_PINS       (LEFT_IN1_PIN | LEFT_IN2_PIN | RIGHT_IN3_PIN | RIGHT_IN4_PIN)

#define PWM_DUTY_MAX   100      /* TIM4 ARR = 100，占空比 0~100 */
#define SPEED_LIMIT    60       /* 保留原工程的速度上限 */

/* 速度值转占空比：取绝对值并限幅 */
static uint8_t robot_duty(int8_t speed)
{
    int16_t s = speed;
    if (s > PWM_DUTY_MAX)  s = PWM_DUTY_MAX;
    if (s < -PWM_DUTY_MAX) s = -PWM_DUTY_MAX;
    return (uint8_t)(s >= 0 ? s : -s);
}

static int8_t robot_limit(int8_t speed)
{
    if (speed > SPEED_LIMIT)  speed = SPEED_LIMIT;
    if (speed < -SPEED_LIMIT) speed = -SPEED_LIMIT;
    return speed;
}

/* 机器人初始化：先初始化 PWM，再把 PB7/PB9 从 PWM 改回 GPIO 作方向脚 */
void robot_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    PWM_Init();  /* PB6=CH1(左ENA), PB8=CH3(右ENB)；PB7/PB9 初始为 PWM，下面覆盖为 GPIO */

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = DIR_PINS;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_ResetBits(GPIOB, DIR_PINS);   /* 默认两轮都停止 */
}

/* 两轮 PWM 输出：left/right 为正转占空比，负值为反转占空比，0 为停止 */
void robot_speed(int8_t left, int8_t right)
{
    /* 左轮方向 IN1/IN2 */
    if (left > 0)
    {
        GPIO_SetBits(GPIOB, LEFT_IN1_PIN);
        GPIO_ResetBits(GPIOB, LEFT_IN2_PIN);
    }
    else if (left < 0)
    {
        GPIO_ResetBits(GPIOB, LEFT_IN1_PIN);
        GPIO_SetBits(GPIOB, LEFT_IN2_PIN);
    }
    else
    {
        GPIO_ResetBits(GPIOB, LEFT_IN1_PIN | LEFT_IN2_PIN);
    }

    /* 右轮方向 IN3/IN4 */
    if (right > 0)
    {
        GPIO_SetBits(GPIOB, RIGHT_IN3_PIN);
        GPIO_ResetBits(GPIOB, RIGHT_IN4_PIN);
    }
    else if (right < 0)
    {
        GPIO_ResetBits(GPIOB, RIGHT_IN3_PIN);
        GPIO_SetBits(GPIOB, RIGHT_IN4_PIN);
    }
    else
    {
        GPIO_ResetBits(GPIOB, RIGHT_IN3_PIN | RIGHT_IN4_PIN);
    }

    /* 两轮 PWM：左轮 TIM4_CH1(PB6)，右轮 TIM4_CH3(PB8) */
    TIM_SetCompare1(TIM4, robot_duty(left));
    TIM_SetCompare3(TIM4, robot_duty(right));
}

/* 前进：左右轮同速正转 */
void makerobo_run(int8_t speed, uint16_t time)
{
    speed = robot_limit(speed);
    robot_speed(speed, speed);
    Delay_ms(time);
}

/* 刹车：两轮 PWM 归零 */
void makerobo_brake(uint16_t time)
{
    robot_speed(0, 0);
    Delay_ms(time);
}

/* 小角度左转：左轮停、右轮正转 */
void makerobo_Left(int8_t speed, uint16_t time)
{
    speed = robot_limit(speed);
    robot_speed(0, speed);
    Delay_ms(time);
}

/* 原地左转：左轮反转、右轮正转 */
void makerobo_Spin_Left(int8_t speed, uint16_t time)
{
    speed = robot_limit(speed);
    robot_speed((int8_t)-speed, speed);
    Delay_ms(time);
}

/* 小角度右转：右轮停、左轮正转 */
void makerobo_Right(int8_t speed, uint16_t time)
{
    speed = robot_limit(speed);
    robot_speed(speed, 0);
    Delay_ms(time);
}

/* 原地右转：左轮正转、右轮反转 */
void makerobo_Spin_Right(int8_t speed, uint16_t time)
{
    speed = robot_limit(speed);
    robot_speed(speed, (int8_t)-speed);
    Delay_ms(time);
}

/* 后退：左右轮同速反转 */
void makerobo_back(int8_t speed, uint16_t time)
{
    speed = robot_limit(speed);
    robot_speed((int8_t)-speed, (int8_t)-speed);
    Delay_ms(time);
}
