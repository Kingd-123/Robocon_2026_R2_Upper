#ifndef _TASK_INIT_H__
#define _TASK_INIT_H__

#include "freertos.h"
#include "CANDrive.h"
#include "usart.h"
#include "motor_control.h"
#include "Emm_V5.h"
void Task_Init(void);	
void UART_IT(UART_HandleTypeDef *huart);//串口中断处理函数
void Motor_Init(Emm_Motor_t* motor,UART_HandleTypeDef* huart,uint8_t dir);//电机结构体初始化
#endif
