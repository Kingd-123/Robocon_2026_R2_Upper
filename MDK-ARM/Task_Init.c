#include "Task_Init.h"
#include "freertos.h"
#include "FreeRTOS.h"
#include "task.h"
#include "usart.h"
#include "motor_control.h"
void Task_Init(void)
{
	Motor_Init(&Motor_X1.motor,&huart4,0);
	Motor_Init(&Motor_X2.motor,&huart5,0);
	Motor_Init(&Motor_Y.motor,&huart2,1);
    // 使能摄像头数据串口空闲中断
    __HAL_UART_ENABLE_IT(&huart3, UART_IT_IDLE);
    HAL_UART_Receive_DMA(&huart3, usart3_dma_buff, sizeof(usart3_dma_buff));
//	__HAL_UART_ENABLE_IT(&huart4, UART_IT_IDLE);
//    HAL_UART_Receive_DMA(&huart4, zdt_uart_recv_buf_X1, sizeof(zdt_uart_recv_buf_X1));
    xTaskCreate(motor_control,
                "motor_control",
                256,
                NULL,
                2,
                &motor_control_handle);
}
void Motor_Init(Emm_Motor_t* motor,UART_HandleTypeDef* huart,uint8_t dir)
{
	motor->dir=dir;
	motor->huart=huart;
	motor->pos=0;
	motor->vel=2000;

}
void UART_IT(UART_HandleTypeDef *huart)//串口数据处理
{
    if (__HAL_UART_GET_IT_SOURCE(huart, UART_IT_IDLE) && __HAL_UART_GET_FLAG(huart, UART_FLAG_IDLE))
    {
        __HAL_UART_CLEAR_IDLEFLAG(huart);
        if (huart->Instance == USART3)
        {
            HAL_UART_DMAStop(huart);
            memcpy(&pose, usart3_dma_buff, sizeof(pose));
            if (pose.pack == 0xAB && pose.back == 0xBA)//数据包正确,已经定义包头0xAB,包尾0xBA
            {
                //TODO:有需要数据处理再写，现在只是简单接收
            }
            HAL_UART_Receive_DMA(&huart3, usart3_dma_buff, sizeof(usart3_dma_buff));
        }
    }
}
