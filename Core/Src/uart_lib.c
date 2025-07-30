/*
 * uart_lib.c
 *
 *  Created on: Jul 27, 2025
 *      Author: Victus
 */
#include "uart_lib.h"
#include <string.h>
#include <stdio.h>
#include "main.h"


extern DMA_HandleTypeDef hdma_uart4_rx;

/*@brief initalizes ring buffer

 */
void RingBuffer_Init(RingBuffer_t *rb)
{
	rb->head = rb->tail = 0;
}



/*
 * @brief writes a byte of data in ring buffer
 *
 * @param rb pointer to target ring buffer
 * @param 8 bit data write in data
 * @note next is check ring buffer full or not
 */

void RingBuffer_Write(RingBuffer_t *rb, uint8_t data)
{
	uint16_t next = (rb->head + 1) % RING_BUFFER_SIZE;
	if(next != rb->tail)
	{
		rb->buffer[rb->head] = data;
		rb->head = next;
	}
}

/*
 * @brief checks whether ring buffer is empty
 */

uint8_t RingBuffer_IsEmpty(RingBuffer_t *rb)
{
	return (rb->head == rb->tail);
}


/*
 * @brief reads a byte of data from ring buffer
 * @param data pointer to store read data
 */

uint8_t RingBuffer_Read(RingBuffer_t *rb, uint8_t *data)
{
	if (RingBuffer_IsEmpty(rb)) return 0;
	*data = rb->buffer[rb->tail];
	rb->tail = (rb->tail + 1) % RING_BUFFER_SIZE;
	return 1;
}

/*
 * @brief Transfers data from the UART4 RX DMA buffer to the ring buffer.
 * @note compares curr_pos and old_pos
 */

volatile uint16_t old_pos = 0;

void UART4_Rx(void) {
    uint16_t curr_pos = DMA_RX_BUFFER_SIZE - __HAL_DMA_GET_COUNTER(&hdma_uart4_rx);
    if (curr_pos != old_pos) {
        uint16_t i;

        if (curr_pos > old_pos) {
            for (i = old_pos; i < curr_pos; i++)
                RingBuffer_Write(&rx_ring, dma_rx_buffer[i]);
        } else {
            for (i = old_pos; i < DMA_RX_BUFFER_SIZE; i++)
                RingBuffer_Write(&rx_ring, dma_rx_buffer[i]);
            for (i = 0; i < curr_pos; i++)
                RingBuffer_Write(&rx_ring, dma_rx_buffer[i]);
        }

        old_pos = curr_pos;
    }
}

/*
 * @brief reads a line of data from ring buffer until new line n character
 */

uint8_t ReadLine(char *dest, uint16_t maxLen) {
    uint8_t ch;
    uint16_t i = 0;

    while (i < maxLen - 1) {
        if (!RingBuffer_Read(&rx_ring, &ch)) break;
        if (ch == '\n') break;
        if (ch == '\r') continue;
        dest[i++] = ch;
    }

    dest[i] = '\0';
    return i > 0;
}

/*
 * @brief Processes received commands.
 * @note If the command on is received, it sets GPIO pins if off, it resets them.
 */

void Process(void) {
    char indx[10];
    if (ReadLine(indx, sizeof(indx))) {
        if (strcmp(indx, "on") == 0) {
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_8, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_9, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_SET);
        } else if (strcmp(indx, "off") == 0) {
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_8, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_9, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_RESET);
        }
    }
}


