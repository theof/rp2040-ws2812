# rp2040-ws2812

RP2040 firmware that drives WS2812 LED strips from DMX.

## Build and flash

- `git submodule update --init` first (`lib/Pico-DMX`). Needs `PICO_SDK_PATH`.
- `make` builds both firmwares into `build/`. `make openocd` and then `make run_dmx2pixel` or `make run_array` flash and run them through a CMSIS-DAP probe with gdb. `make console` opens the USB serial console.

## Layout

Two firmwares in one CMake project. Both use the same hardware: WS2812 on GPIO4, driven by pio0 + DMA channel 0 (DMA_IRQ_1), with 400 µs between LED frames. DMX comes in on GPIO8 through Pico-DMX on pio1 (DMA_IRQ_0, PIO1_IRQ_0).

- `main_dmx2pixel.cpp`: 150 pixels, 3 bytes per pixel from DMX channel 50.
- `main_array.cpp` + `draw.cpp`: patterns for an 8x30 matrix, controlled by DMX channels 1–6 (channel 6 picks the pattern).

## Gotchas

- Pico-DMX is DmxCore/Pico-DMX, the same version as grandshlag-hw. `begin(pin, num_channels, pio)`: the buffer holds the start code at [0] and channel n at [n]. Receive only up to the last channel you use: the frame then ends when the DMA completes, whatever the sender's length. Senders: pataboite sends 510 channels, the grandshlag node 512.
