# nucleo_wb

Small RTOS I'm writing from scratch for the STM32WB55RG on a Nucleo dev board. Work in progress.

## What's here

A tiny cooperative kernel in `src/kernel/`. Threads get 256-word stacks and are picked round-robin. The context switch lives in PendSV, written in ARM assembly so the manual register saves line up with what the Cortex-M4 pushes on exception entry. Calling `yield()` sets the PendSV pending bit and the handler does the rest.

Drivers in `src/drivers/` cover USART1 with polling TX and RX, plus a SysTick millisecond counter with a busy-wait `delay()`. There's also a small RCC helper for clock setup. Startup code and linker script are hand-written, no HAL, no CMSIS.

## Why

Mostly to learn. Wanted to see how far I could get without vendor libraries. The plan is to grow it into something that can drive a real UART protocol with a listener thread feeding commands to a dispatcher thread.

## Build

`make` from the repo root. Any `.c` or `.S` under `src/**` is picked up automatically.

## Status

Done:
- [x] Startup code and linker script
- [x] Minimal blinky
- [x] RCC setup and clock speed control
- [x] USART1 polling TX and RX
- [x] SysTick and busy-wait delay
- [x] Round-robin scheduler with PendSV context switch
- [x] Thread creation with hand-rolled stack frame

Todo:
- [ ] Modular scheduler policy interface
- [ ] Thread states (ready, blocked, sleeping)
- [ ] `thread_sleep(ms)` wired to SysTick
- [ ] Raise thread cap past 2
- [ ] Heap region in the linker script
- [ ] K&R first-fit malloc with coalescing
- [ ] Counting semaphore
- [ ] Mutex
- [ ] Byte pipe
- [ ] Message queue
- [ ] USART1 RX interrupt with ring buffer
- [ ] Line-based protocol parser under `src/app/protocol/`
- [ ] Listener thread
- [ ] Dispatcher thread
- [ ] Priority round-robin as a second scheduler policy
- [ ] Split kernel and app into static libs
