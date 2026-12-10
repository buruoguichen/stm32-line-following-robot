#include "stm32f10x.h"
#include "Delay.h"
#include "robot.h"
#include "Irtracking.h"
#include "LED.h"

/* 循迹速度（0~100）*/
#define CRUISE_SPEED   80      /* 直行速度 */
#define TURN_SPEED     100     /* 转向时外侧轮速度 */
#define INNER_SPEED    70      /* 转向时内侧轮速度 */

int cnt = 0;

int main(void)
{
    uint8_t left, right;

    robot_Init();        /* 两轮 PWM + 方向脚 */
    Irtracking_Init();   /* 左 PB13、右 PB12 红外输入 */
    LED_Init();          /* LED1=PA1、LED2=PA2，低电平点亮 */

    while (1)
    {
        left  = Left_Irtracking_Get();   /* 黑线 = 1 */
        right = Right_Irtracking_Get();  /* 黑线 = 1 */

        if (left == 0 && right == 0)
        {
            /* 双白：居中直行，两灯灭 */
            robot_speed(CRUISE_SPEED, CRUISE_SPEED);
        }
        else if (left == 1 && right == 0)
        {
            /* 左黑右白：黑线偏左，左转，LED1 亮 */
            robot_speed(INNER_SPEED, TURN_SPEED);
        }
        else if (left == 0 && right == 1)
        {
            /* 左白右黑：黑线偏右，右转，LED2 亮 */
            robot_speed(TURN_SPEED, INNER_SPEED);
        }
        else
        {
            /* 双黑：两灯全亮 */
            robot_speed(CRUISE_SPEED, CRUISE_SPEED);
        }
        cnt++;
        if(cnt >= 100){
            cnt = 0;
            LED1_Turn();
        }
        Delay_ms(10);   /* 10 ms 采样一次 */
    }
}
