#include "uartsend.h"
QueueHandle_t zdt_uart_send_semaphore_X1;
QueueHandle_t zdt_uart_receive_semaphore_X1;
QueueHandle_t zdt_uart_send_semaphore_X2;
QueueHandle_t zdt_uart_receive_semaphore_X2;
QueueHandle_t zdt_uart_send_semaphore_Y;
QueueHandle_t zdt_uart_receive_semaphore_Y;
uint8_t zdt_uart_recv_buf_X1[128];
uint8_t zdt_uart_recv_buf_X2[128];
uint8_t zdt_uart_recv_buf_Y[128];
uint8_t zdt_last_recv_cnt_X1=0;
uint8_t zdt_last_recv_cnt_X2=0;
uint8_t zdt_last_recv_cnt_Y=0;
void usart_SendCmd(Emm_Motor_t* motor, uint8_t *cmd, uint32_t size)
{
    if(motor->huart==&huart4)
    {
    xSemaphoreTake(zdt_uart_send_semaphore_X1,0);
    HAL_UART_Transmit_IT(motor->huart,cmd,size);
    xSemaphoreTake(zdt_uart_send_semaphore_X1,portMAX_DELAY);
    }
    if(motor->huart==&huart5)
    {
    xSemaphoreTake(zdt_uart_send_semaphore_X2,0);
    HAL_UART_Transmit_IT(motor->huart,cmd,size);
    xSemaphoreTake(zdt_uart_send_semaphore_X2,portMAX_DELAY);
    }
    if(motor->huart==&huart2)
    {
    xSemaphoreTake(zdt_uart_send_semaphore_Y,0);
    HAL_UART_Transmit_IT(motor->huart,cmd,size);    
    xSemaphoreTake(zdt_uart_send_semaphore_Y,portMAX_DELAY);
    }
}
