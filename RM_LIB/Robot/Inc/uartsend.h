#ifndef __UARTSEND_H__
#define __UARTSEND_H__
#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "usart.h"
#include <stdint.h>
#include <string.h> 
#include "freertos.h"
typedef struct
{
	UART_HandleTypeDef *huart;// UART
	uint8_t dir;              // 电机方向0 代表顺时针(CW)，1 代表逆时针(CCW)
	uint16_t vel;             // RPM	
	uint8_t acc;              // 加速度
	uint32_t pos;             // 单位脉冲数
}Emm_Motor_t;
typedef struct
{
  uint16_t vel;
  uint32_t pos;
}Emm_Motor_data_t;

typedef struct
{
 Emm_Motor_t motor;
 Emm_Motor_data_t Motor;
}Emm_Motor_All_t;

void usart_SendCmd(Emm_Motor_t* motor, uint8_t *cmd, uint32_t size);

extern QueueHandle_t zdt_uart_send_semaphore_X1;
extern QueueHandle_t zdt_uart_receive_semaphore_X1;
extern QueueHandle_t zdt_uart_send_semaphore_X2;
extern QueueHandle_t zdt_uart_receive_semaphore_X2;
extern QueueHandle_t zdt_uart_send_semaphore_Y;
extern QueueHandle_t zdt_uart_receive_semaphore_Y;


extern uint8_t zdt_uart_recv_buf_X1[128];
extern uint8_t zdt_uart_recv_buf_X2[128];
extern uint8_t zdt_uart_recv_buf_Y[128];
extern uint8_t zdt_last_recv_cnt_X1;
extern uint8_t zdt_last_recv_cnt_X2;
extern uint8_t zdt_last_recv_cnt_Y;
#endif
