# ESP32 Ring Buffer Project

This project implements a simple, thread-safe (lock-free) Ring Buffer for the ESP32 using ESP-IDF and C11 atomics.

## Features

- **Lock-free Ring Buffer**: Uses `_Atomic` types and memory fences for thread-safe `enqueue` and `dequeue` operations.
- **ESP-IDF Integration**: Designed for the Espressif IoT Development Framework.

## Project Structure

- `main/main.c`: The core logic containing the ring buffer implementation and the `app_main` entry point.
- `main/CMakeLists.txt`: Main component registration.
- `CMakeLists.txt`: Top-level project configuration.

## How to Build

1. **Set up ESP-IDF environment**:
   Ensure you have the ESP-IDF environment variables exported in your terminal.

2. **Build the project**:
   ```bash
   idf.py build
   ```

3. **Flash and Monitor**:
   ```bash
   idf.py -p <PORT> flash monitor
   ```

## Configuration

The buffer size is defined in `main.c`:
```c
#define BUFFER_SIZE 1024
```
The GPIO used for blinking is also defined there:
```c
#define BLINK_GPIO 2
```

## Technical Details

The ring buffer uses atomic head and tail pointers to ensure that a single producer and single consumer can interact without mutexes, making it efficient for high-speed data handling in an RTOS environment.
