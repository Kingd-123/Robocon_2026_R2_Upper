#ifndef __MOTOR_CONTROL_H__
#define __MOTOR_CONTROL_H__

#include "CANDrive.h"
#include "motor.h"
#include "PID.h"
#include "freertos.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "Task_Init.h"
#include "Emm_V5.h"
typedef struct
{
 int pack;
 double x;
 double y;
 double z;
 double roll;
 double pitch;
 double yaw;
 int back;
}Pose_t;

extern uint8_t usart4_dma_buff[128];//接收摄像头数据缓冲区
extern uint8_t received_len;             // 接收到的长度变量
extern Emm_Motor_All_t Motor_X1,Motor_X2,Motor_Y; 
extern TaskHandle_t motor_control_handle;
extern uint8_t usart3_dma_buff[128];//接收摄像头数据缓冲区
extern Pose_t pose;        //位置结构体	

extern float temp_pos;
float Convert_distance_to_angle(float distance);//前进距离转换成电机角度
void motor_control(void *pvParameters);//电机控制任务	
#endif


