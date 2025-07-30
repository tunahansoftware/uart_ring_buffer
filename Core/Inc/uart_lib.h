/*
 * uart_lib.h
 *
 *  Created on: Jul 27, 2025
 *      Author: Victus
 */

#ifndef INC_UART_LIB_H_
#define INC_UART_LIB_H_

#include "stm32f4xx_hal.h"

#define RING_BUFFER_SIZE 8
#define DMA_RX_BUFFER_SIZE 10


typedef struct {
    uint8_t buffer[RING_BUFFER_SIZE];
    uint16_t head;
    uint16_t tail;
} RingBuffer_t;

extern RingBuffer_t rx_ring;
extern uint8_t dma_rx_buffer[DMA_RX_BUFFER_SIZE];


void RingBuffer_Init(RingBuffer_t *rb);

uint8_t RingBuffer_IsEmpty(RingBuffer_t *rb);

uint8_t RingBuffer_Read(RingBuffer_t *rb, uint8_t *data);

void RingBuffer_Write(RingBuffer_t *rb, uint8_t data);


void UART4_Rx(void);

uint8_t ReadLine(char *dest, uint16_t maxLen);

void Process(void);


extern RingBuffer_t rx_ring;
extern uint8_t dma_rx_buffer[DMA_RX_BUFFER_SIZE];



#endif /* INC_UART_LIB_H_ */

