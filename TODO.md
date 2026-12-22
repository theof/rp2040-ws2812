# TODO

_Updated 2026-12-11 on dell7450_

## Goal
Receive DMX from both pataboite (510 channels) and the grandshlag node (512 channels). The old Pico-DMX only accepted one fixed frame length.

## State
- Both firmwares are ported to DmxCore Pico-DMX (`git log`, and README.md for how they receive). Both build. Not yet tested on hardware.

## Next
- [ ] Flash `firmware_dmx2pixel` and test reception with pataboite (510 channels, retrocompatibility).
- [ ] Same with the grandshlag node (512 channels): `artnet_tool.py send NODE_IP UNIVERSE` in grandshlag-hw/mcu/tools.

## Open questions
- Noticed, not fixed: is any of this worth doing?
  - `firmware_dmx2pixel` calls `printf` in the DMA interrupt and the alarm callback on every frame.
  - `firmware_array`: `draw()` is commented out (the strip shows all white). On its first frame `smooth_dmx_buffer` copies the byte buffer into a float array with `memcpy`, so those first values are garbage.
  - `firmware_array`: `NUM_PIXELS` is 50, but the XY table in `draw.cpp` is for 8x30 = 240 pixels.
