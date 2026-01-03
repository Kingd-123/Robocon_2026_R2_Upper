#include "irq.h"
#include "JY61.h"
#include "usart.h"
#include "freertos.h"
uint8_t JY61_buf[64];

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	BaseType_t temp=pdFALSE;
    if(huart->Instance==UART4)
    {
        zdt_last_recv_cnt_X1=Size;
        xSemaphoreGiveFromISR(zdt_uart_receive_semaphore_X1,&temp);
        HAL_UARTEx_ReceiveToIdle_DMA(huart,zdt_uart_recv_buf_X1, sizeof(zdt_uart_recv_buf_X1));
    } 
    if(huart->Instance==UART5)
    {
        zdt_last_recv_cnt_X2=Size;
        xSemaphoreGiveFromISR(zdt_uart_receive_semaphore_X2,&temp);
        HAL_UARTEx_ReceiveToIdle_DMA(huart,zdt_uart_recv_buf_X2, sizeof(zdt_uart_recv_buf_X2));
    } 
    if(huart->Instance==USART2)
    {
        zdt_last_recv_cnt_Y=Size;
        xSemaphoreGiveFromISR(zdt_uart_receive_semaphore_Y,&temp);
        HAL_UARTEx_ReceiveToIdle_DMA(huart,zdt_uart_recv_buf_Y, sizeof(zdt_uart_recv_buf_Y));
    } 
	
	portYIELD_FROM_ISR(temp);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance==UART4)
    {
        BaseType_t temp=pdFALSE;
        xSemaphoreGiveFromISR(zdt_uart_send_semaphore_X1,&temp);
        portYIELD_FROM_ISR(temp);
    }
    if(huart->Instance==UART5)
    {
        BaseType_t temp=pdFALSE;
        xSemaphoreGiveFromISR(zdt_uart_send_semaphore_X2,&temp);
        portYIELD_FROM_ISR(temp);
    }
    if(huart->Instance==USART2)
    {
        BaseType_t temp=pdFALSE;
        xSemaphoreGiveFromISR(zdt_uart_send_semaphore_Y,&temp);
        portYIELD_FROM_ISR(temp);
    }

}