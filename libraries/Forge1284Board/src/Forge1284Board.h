#ifndef FORGE1284BOARD_H
#define FORGE1284BOARD_H

#include <Arduino.h>

namespace Forge1284 {

// Arduino pin numbers for MightyCore's Standard ATmega1284P variant.
namespace Pin {
enum : uint8_t {
  D0 = 0, D1, D2, D3, D4, D5, D6, D7,
  D8, D9, D10, D11, D12, D13, D14, D15,
  D16, D17, D18, D19, D20, D21, D22, D23,
  D24, D25, D26, D27, D28, D29, D30, D31,

  A0 = 24, A1, A2, A3, A4, A5, A6, A7,

  IspMosi = D5,
  IspMiso = D6,
  IspSck = D7,
  UsbUartRx = D8,
  UsbUartTx = D9,
  Uart1Rx = D10,
  Uart1Tx = D11,
  I2cScl = D16,
  I2cSda = D17
};
}  // namespace Pin

}  // namespace Forge1284

#endif  // FORGE1284BOARD_H
