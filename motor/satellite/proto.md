# Communication Protocol

## brief
Each satellite has 2 states; RX and TX.
On powerup, it starts in RX mode, sensors disabled waiting to be commanded.
Device can be soft reset, calibrated, configured or mode changed.
Satellite pulls up line until mode change.

Once in TX mode, host pulls line, the device monitors for being low for multiple cycles.
If held low, changes back to RX mode pulling up the line.
Otherwise, streams packets every x ms, where x is a configured interval.
In case of fault, might send error frame, retry and wait for getting disabled.

## RX mode
- Initial Byte
  - b[0:3] : packet type
  - b[4:4] : parity[^1]
  - b[5:7] : data size[^2]
- RX packet types (type-size):
  - 0b0000-0 : do nothing, reset state
  - 0b0001-0 : TX mode, start streaming sequence
  - 0b0010-0 : start calibration, other commands discard the process
  - 0b0011-0 : stop calibration, saves measured values
  // TODO flash firmware
  - 0b0100-y : reserved
  - 0b0101-y : reserved
  - 0b0110-y : reserved
  - 0b0111-0 : soft reset, re-initialize all systems
  - 0b1xxx-y : register config
    - 0bxxx-0 : reset register
    - 0bxxx-y : set register

## TX mode
- Initial Byte
  - b[0:3] : packet type
  - b[4:4] : parity[^1]
  - b[5:7] : data size[^2]
- TX pacekt types
  - 0b0000 : invalid
  - 0b0001 : reserved
  - 0b1xxx : error
  // TODO

[^1]: makes count of 0s and 1s even
[^2]: size in bytes
