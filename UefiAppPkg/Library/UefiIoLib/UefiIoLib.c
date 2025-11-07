#include "../../Include/Library/UefiIoLib.h"
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>

/**
  Read 8-bit value from I/O port.

  @param  Port   Port address

  @return Read 8-bit value
**/
UINT8
EFIAPI
IoReadPort8 (
  IN UINT16  Port
  )
{
  UINT8  Value;

  __asm__ __volatile__ (
    "inb %1, %0"
    : "=a" (Value)
    : "Nd" (Port)
  );

  return Value;
}

/**
  Read 16-bit value from I/O port.

  @param  Port   Port address

  @return Read 16-bit value
**/
UINT16
EFIAPI
IoReadPort16 (
  IN UINT16  Port
  )
{
  UINT16  Value;

  __asm__ __volatile__ (
    "inw %1, %0"
    : "=a" (Value)
    : "Nd" (Port)
  );

  return Value;
}

/**
  Read 32-bit value from I/O port.

  @param  Port   Port address

  @return Read 32-bit value
**/
UINT32
EFIAPI
IoReadPort32 (
  IN UINT16  Port
  )
{
  UINT32  Value;

  __asm__ __volatile__ (
    "inl %1, %0"
    : "=a" (Value)
    : "Nd" (Port)
  );

  return Value;
}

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
  )
{
  __asm__ __volatile__ (
    "outb %0, %1"
    : : "a" (Value), "Nd" (Port)
  );
}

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
  )
{
  __asm__ __volatile__ (
    "outw %0, %1"
    : : "a" (Value), "Nd" (Port)
  );
}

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
  )
{
  __asm__ __volatile__ (
    "outl %0, %1"
    : : "a" (Value), "Nd" (Port)
  );
}

//
// Keyboard related functions
//

/**
  Read scan code from keyboard.

  @return Scan code (0xFF if no data available)
**/
UINT8
EFIAPI
KeyboardReadScanCode (
  VOID
  )
{
  UINT8  Status;
  UINT8  Data;

  // Check status register
  Status = IoReadPort8 (PORT_KEYBOARD_STATUS);

  // Check if data is available in output buffer (bit 0)
  if ((Status & BIT0) == 0) {
    return 0xFF;  // No data available
  }

  // Read data
  Data = IoReadPort8 (PORT_KEYBOARD_DATA);

  return Data;
}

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
  )
{
  UINT8       Command;
  EFI_STATUS  Status;
  UINTN       Timeout;

  // Send LED set command to keyboard controller
  Command = 0xED;  // LED set command
  IoWritePort8 (PORT_KEYBOARD_DATA, Command);

  // Wait for ACK
  Timeout = 100000;  // 100ms timeout
  while (Timeout > 0) {
    if (KeyboardReadScanCode () == 0xFA) {  // ACK
      break;
    }
    Timeout--;
    gBS->Stall (1);  // 1us delay
  }

  if (Timeout == 0) {
    return EFI_TIMEOUT;
  }

  // Send LED status
  IoWritePort8 (PORT_KEYBOARD_DATA, LedStatus);

  // Wait for ACK
  Timeout = 100000;
  while (Timeout > 0) {
    if (KeyboardReadScanCode () == 0xFA) {  // ACK
      break;
    }
    Timeout--;
    gBS->Stall (1);
  }

  return (Timeout > 0) ? EFI_SUCCESS : EFI_TIMEOUT;
}

//
// PIT (Programmable Interval Timer) related functions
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
  )
{
  UINT8  Command;

  // Construct command byte
  // Bits 7-6: Channel select (00=channel0, 01=channel1, 10=channel2)
  // Bits 5-4: Access mode (11=high byte/low byte)
  // Bits 3-1: Mode (0-5)
  // Bit 0: BCD mode (0=binary, 1=BCD)
  Command = (Channel << 6) | (3 << 4) | (Mode << 1) | (Bcd ? 1 : 0);

  // Send command
  IoWritePort8 (PORT_PIT_COMMAND, Command);

  // Send counter value (low byte first)
  IoWritePort8 (PORT_PIT_DATA0 + Channel, (UINT8)(Count & 0xFF));
  IoWritePort8 (PORT_PIT_DATA0 + Channel, (UINT8)(Count >> 8));
}

//
// Serial port related functions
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
  )
{
  UINT16  Divisor;
  UINT8   LineControl;
  UINT8   FifoControl;

  // Parameter validation
  if ((DataBits < 5) || (DataBits > 8) ||
      (StopBits < 1) || (StopBits > 2) ||
      (Parity > 2)) {
    return EFI_INVALID_PARAMETER;
  }

  // Calculate baud rate divisor (115200 / BaudRate)
  Divisor = (UINT16)(115200 / BaudRate);

  // Disable interrupts
  IoWritePort8 (PORT_SERIAL_INTERRUPT, 0x00);

  // Set line control register (DLAB=1)
  IoWritePort8 (PORT_SERIAL_CONTROL2, 0x80);

  // Set divisor (high byte, low byte)
  IoWritePort8 (PORT_SERIAL_DATA, (UINT8)(Divisor & 0xFF));      // Low byte
  IoWritePort8 (PORT_SERIAL_INTERRUPT, (UINT8)(Divisor >> 8));   // High byte

  // Set line control register
  LineControl = (DataBits - 5) & 0x03;  // Data bits

  switch (StopBits) {
  case 1:
    // Default (1 stop bit)
    break;
  case 2:
    LineControl |= BIT2;  // 2 stop bits
    break;
  }

  switch (Parity) {
  case 0:
    // No parity
    break;
  case 1:
    LineControl |= BIT3;  // Odd parity
    break;
  case 2:
    LineControl |= BIT3 | BIT4;  // Even parity
    break;
  }

  IoWritePort8 (PORT_SERIAL_CONTROL2, LineControl);

  // FIFO control
  FifoControl = BIT0 | BIT1 | BIT2;  // Enable FIFO, clear, 14-byte trigger
  IoWritePort8 (PORT_SERIAL_CONTROL3, FifoControl);

  // Modem control (enable RTS, DTR)
  IoWritePort8 (PORT_SERIAL_MODEM, 0x03);

  return EFI_SUCCESS;
}
