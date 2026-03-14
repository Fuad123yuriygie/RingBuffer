#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

#define RING_BUFFER_SIZE 128

typedef struct {
  uint8_t buffer[RING_BUFFER_SIZE];
  _Atomic uint32_t head;
  _Atomic uint32_t tail;
  uint32_t size;
} ring_buffer_t;

void ring_buffer_init(ring_buffer_t *rb);
bool ring_buffer_enqueue(ring_buffer_t *rb, uint8_t data);
bool ring_buffer_dequeue(ring_buffer_t *rb, uint8_t *data);
bool ring_buffer_is_empty(ring_buffer_t *rb);
bool ring_buffer_is_full(ring_buffer_t *rb);

#endif // RING_BUFFER_H
