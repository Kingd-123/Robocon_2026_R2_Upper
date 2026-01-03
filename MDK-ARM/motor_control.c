#include "motor_control.h"
#include "uartsend.h"
#include "Emm_V5.h"
#include "ramp.h"
uint8_t usart3_dma_buff[128];//接收摄像头数据缓冲区
Pose_t pose;        	     //位置结构体
uint32_t Motor_Angle_X,Motor_Angle_Y; //数据转换成电机脉冲值
Emm_Motor_All_t Motor_X1,Motor_X2,Motor_Y;//电机参数结构体
int textflag;						 //测试标志位(用完删除

uint32_t ramp_angle_x = 0; 
uint32_t ramp_angle_y = 0;
int32_t angle_step = 50;
TaskHandle_t motor_control_handle;

void motor_control(void *pvParameters)
{
	portTickType xLastWakeTime = xTaskGetTickCount();
	
	Emm_V5_En_Control(&Motor_X1.motor,1,1,0);//串口4
	Emm_V5_En_Control(&Motor_X2.motor,1,1,0);//串口5
	Emm_V5_En_Control(&Motor_Y.motor,1,1,0); //串口2 
	 for (;;)
    {
		Motor_Angle_X=(uint32_t)Convert_distance_to_angle(pose.x);
	    Motor_Angle_Y=(uint32_t)Convert_distance_to_angle(pose.y);
		ramp_angle_x = RAMP_self(Motor_Angle_X, ramp_angle_x, angle_step);
		ramp_angle_y = RAMP_self(Motor_Angle_Y, ramp_angle_y, angle_step);
		Emm_V5_Pos_Control(&Motor_X1.motor,1,Motor_X1.motor.dir,Motor_X1.motor.vel,0,ramp_angle_x,1,0);
		Emm_V5_Pos_Control(&Motor_X2.motor,1,Motor_X2.motor.dir,Motor_X2.motor.vel,0,ramp_angle_x,1,0);
		Emm_V5_Pos_Control(&Motor_Y.motor,1,Motor_Y.motor.dir,Motor_Y.motor.vel,0,ramp_angle_y,1,0);
		
        vTaskDelayUntil(&xLastWakeTime, 5);
    }
}
float Convert_distance_to_angle(float distance)
{
	float f = distance/2.0f;
	float angle = f * 200.0f*16.0f;
	return angle;
}
	
