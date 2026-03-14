#include "ring_buffer.h"

void ring_buffer_init(ring_buffer_t *rb) {
  atomic_init(&rb->head, 0);
  atomic_init(&rb->tail, 0);
  rb->size = RING_BUFFER_SIZE;
}

bool ring_buffer_enqueue(ring_buffer_t *rb, uint8_t data) {
  uint32_t current_head = atomic_load_explicit(&rb->head, memory_order_relaxed);
  uint32_t next_head = (current_head + 1) % rb->size;

  if (next_head == atomic_load_explicit(&rb->tail, memory_order_acquire)) {
    return false;
  }

  rb->buffer[current_head] = data;
  atomic_store_explicit(&rb->head, next_head, memory_order_release);

  return true;
}

bool ring_buffer_dequeue(ring_buffer_t *rb, uint8_t *data) {
  uint32_t current_tail = atomic_load_explicit(&rb->tail, memory_order_relaxed);
  if (current_tail == atomic_load_explicit(&rb->head, memory_order_acquire)) {
    return false;
  }

  *data = rb->buffer[current_tail];
  atomic_store_explicit(&rb->tail, (current_tail + 1) % rb->size,
                        memory_order_release);

  return true;
}

bool ring_buffer_is_empty(ring_buffer_t *rb) {
  return atomic_load_explicit(&rb->tail, memory_order_acquire) ==
         atomic_load_explicit(&rb->head, memory_order_acquire);
}

bool ring_buffer_is_full(ring_buffer_t *rb) {
  uint32_t next_head =
      (atomic_load_explicit(&rb->head, memory_order_relaxed) + 1) % rb->size;
  return next_head == atomic_load_explicit(&rb->tail, memory_order_acquire);
}
