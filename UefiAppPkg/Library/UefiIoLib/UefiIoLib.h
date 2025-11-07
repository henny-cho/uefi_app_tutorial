#ifndef _IO_LIB_H_
#define _IO_LIB_H_

#include <Uefi.h>

//
// I/O Port Address Definitions
//
#define PORT_PIT_DATA0          0x40    // PIT Channel 0 Data Port
#define PORT_PIT_DATA1          0x41    // PIT Channel 1 Data Port
#define PORT_PIT_DATA2          0x42    // PIT Channel 2 Data Port
#define PORT_PIT_COMMAND        0x43    // PIT Command Port

#define PORT_KEYBOARD_DATA      0x60    // Keyboard Data Port
#define PORT_KEYBOARD_STATUS    0x64    // Keyboard Status Port
#define PORT_KEYBOARD_COMMAND   0x64    // Keyboard Command Port

#define PORT_SERIAL_DATA        0x3F8   // Serial Port Data (COM1)
#define PORT_SERIAL_INTERRUPT   0x3F9   // Serial Port Interrupt
#define PORT_SERIAL_CONTROL1    0x3FA   // Serial Port Control1
#define PORT_SERIAL_CONTROL2    0x3FB   // Serial Port Control2
#define PORT_SERIAL_CONTROL3    0x3FC   // Serial Port Control3
#define PORT_SERIAL_STATUS      0x3FD   // Serial Port Status
#define PORT_SERIAL_SCRATCH     0x3FE   // Serial Port Scratch
#define PORT_SERIAL_MODEM       0x3FF   // Serial Port Modem

//
// Keyboard LED Definitions
//
#define KEYBOARD_LED_SCROLL_LOCK  BIT0
#define KEYBOARD_LED_NUM_LOCK     BIT1
#define KEYBOARD_LED_CAPS_LOCK    BIT2

//
// Keyboard Scan Codes
//
#define SCAN_CODE_ESC             0x01
#define SCAN_CODE_BACKSPACE       0x0E
#define SCAN_CODE_TAB             0x0F
#define SCAN_CODE_ENTER           0x1C
#define SCAN_CODE_LEFT_CONTROL    0x1D
#define SCAN_CODE_LEFT_SHIFT      0x2A
#define SCAN_CODE_RIGHT_SHIFT     0x36
#define SCAN_CODE_LEFT_ALT        0x38
#define SCAN_CODE_SPACE           0x39
#define SCAN_CODE_CAPS_LOCK       0x3A
#define SCAN_CODE_F1              0x3B
#define SCAN_CODE_F2              0x3C
#define SCAN_CODE_F3              0x3D
#define SCAN_CODE_F4              0x3E
#define SCAN_CODE_F5              0x3F
#define SCAN_CODE_F6              0x40
#define SCAN_CODE_F7              0x41
#define SCAN_CODE_F8              0x42
#define SCAN_CODE_F9              0x43
#define SCAN_CODE_F10             0x44

/**
  Read 8-bit value from I/O port.

  @param  Port   Port address

  @return Read 8-bit value
**/
UINT8
EFIAPI
IoReadPort8 (
  IN UINT16  Port
  );

/**
  Read 16-bit value from I/O port.

  @param  Port   Port address

  @return Read 16-bit value
**/
UINT16
EFIAPI
IoReadPort16 (
  IN UINT16  Port
  );

/**
  Read 32-bit value from I/O port.

  @param  Port   Port address

  @return Read 32-bit value
**/
UINT32
EFIAPI
IoReadPort32 (
  IN UINT16  Port
  );

/**
  Write 8-bit value to I/O port.

  @param  Port   Port address
  @param  Value  8-bit value to write
**/
VOID
EFIAPI
IoWritePort8 (
  IN UINT16  Port,
  IN UINT8   Value
  );

/**
  Write 16-bit value to I/O port.

  @param  Port   Port address
  @param  Value  16-bit value to write
**/
VOID
EFIAPI
IoWritePort16 (
  IN UINT16  Port,
  IN UINT16  Value
  );

/**
  Write 32-bit value to I/O port.

  @param  Port   Port address
  @param  Value  32-bit value to write
**/
VOID
EFIAPI
IoWritePort32 (
  IN UINT16  Port,
  IN UINT32  Value
  );

//
// Keyboard Related Functions
//

/**
  Read scan code from keyboard.

  @return Scan code (0xFF if no data available)
**/
UINT8
EFIAPI
KeyboardReadScanCode (
  VOID
  );

/**
  Set keyboard LED status.

  @param  LedStatus   LED status (KEYBOARD_LED_* bit combination)

  @retval EFI_SUCCESS           Success
  @retval EFI_TIMEOUT           Timeout
**/
EFI_STATUS
EFIAPI
KeyboardSetLed (
  IN UINT8  LedStatus
  );

//
// PIT (Programmable Interval Timer) Related Functions
//

/**
  Set PIT counter.

  @param  Channel   PIT channel (0, 1, 2)
  @param  Count     Counter value (16-bit)
  @param  Mode      Mode (0-5)
  @param  Bcd       BCD mode (TRUE/FALSE)
**/
VOID
EFIAPI
PitSetCounter (
  IN UINT8   Channel,
  IN UINT16  Count,
  IN UINT8   Mode,
  IN BOOLEAN Bcd
  );

//
// Serial Port Related Functions
//

/**
  Initialize serial port.

  @param  BaudRate   Baud rate
  @param  DataBits   Data bits (5, 6, 7, 8)
  @param  StopBits   Stop bits (1, 2)
  @param  Parity     Parity (0=None, 1=Odd, 2=Even)

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
SerialInitialize (
  IN UINT32  BaudRate,
  IN UINT8   DataBits,
  IN UINT8   StopBits,
  IN UINT8   Parity
  );

#endif // _IO_LIB_H_
