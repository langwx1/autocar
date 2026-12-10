#include "common.h"
#include "config.h"
#include "pwm.h"
#include "motor.h"
#include "timer.h"
#include "uart.h"
#include "bt.h"
#include "car.h"
#include "key.h"
#include "demo.h"
#include "sensor.h"

void main(void)
{
    pwm_init();
    motor_init();

    timer0_init();
    uart_init();
    car_init();
    key_init();
    sensor_init();
    bt_init();

    EA = 1;

    uart_puts("\r\n[car] ready\r\n");

#if DEMO_MODE
    demo_run();
#else
    while (1)
    {
        key_poll();       /* 只有 K6：按一下进入自动演示 */
        bt_poll();        /* 蓝牙/串口命令 */
        sensor_check();   /* 桌边/障碍物触发时立即停车 */
        car_update();
    }
#endif
}
