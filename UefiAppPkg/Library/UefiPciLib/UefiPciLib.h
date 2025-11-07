#ifndef _PCI_LIB_H_
#define _PCI_LIB_H_

#include <Uefi.h>

//
// PCI Configuration Space Register Offsets
//
#define PCI_VENDOR_ID_OFFSET           0x00
#define PCI_DEVICE_ID_OFFSET           0x02
#define PCI_COMMAND_OFFSET             0x04
#define PCI_STATUS_OFFSET              0x06
#define PCI_REVISION_ID_OFFSET         0x08
#define PCI_PROG_IF_OFFSET             0x09
#define PCI_SUBCLASS_OFFSET            0x0A
#define PCI_CLASS_CODE_OFFSET          0x0B
#define PCI_CACHE_LINE_SIZE_OFFSET     0x0C
#define PCI_LATENCY_TIMER_OFFSET       0x0D
#define PCI_HEADER_TYPE_OFFSET         0x0E
#define PCI_BIST_OFFSET                0x0F
#define PCI_BAR0_OFFSET                0x10
#define PCI_BAR1_OFFSET                0x14
#define PCI_BAR2_OFFSET                0x18
#define PCI_BAR3_OFFSET                0x1C
#define PCI_BAR4_OFFSET                0x20
#define PCI_BAR5_OFFSET                0x24
#define PCI_CARDBUS_CIS_OFFSET         0x28
#define PCI_SUBSYSTEM_VENDOR_ID_OFFSET 0x2C
#define PCI_SUBSYSTEM_ID_OFFSET        0x2E
#define PCI_EXPANSION_ROM_OFFSET       0x30
#define PCI_CAPABILITY_PTR_OFFSET      0x34
#define PCI_INTERRUPT_LINE_OFFSET      0x3C
#define PCI_INTERRUPT_PIN_OFFSET       0x3D
#define PCI_MIN_GNT_OFFSET             0x3E
#define PCI_MAX_LAT_OFFSET             0x3F

//
// PCI Device Structure
//
typedef struct {
  UINT8   Bus;
  UINT8   Device;
  UINT8   Function;
  UINT16  VendorId;
  UINT16  DeviceId;
  UINT8   ClassCode;
  UINT8   SubClassCode;
  UINT8   ProgIf;
  UINT8   RevisionId;
  UINT8   HeaderType;
  UINT8   InterruptLine;
  UINT8   InterruptPin;
  UINT32  Bar[6];      // Base Address Registers
} PCI_DEVICE_INFO;

//
// PCI Class Code Definitions (Partial)
//
#define PCI_CLASS_MASS_STORAGE     0x01
#define PCI_CLASS_NETWORK          0x02
#define PCI_CLASS_DISPLAY          0x03
#define PCI_CLASS_MULTIMEDIA       0x04
#define PCI_CLASS_MEMORY           0x05
#define PCI_CLASS_BRIDGE           0x06
#define PCI_CLASS_COMMUNICATION    0x07
#define PCI_CLASS_SYSTEM           0x08
#define PCI_CLASS_INPUT_DEVICE     0x09
#define PCI_CLASS_DOCKING_STATION  0x0A
#define PCI_CLASS_PROCESSOR        0x0B
#define PCI_CLASS_SERIAL_BUS       0x0C
#define PCI_CLASS_WIRELESS         0x0D
#define PCI_CLASS_INTELLIGENT_IO   0x0E
#define PCI_CLASS_SATELLITE        0x0F
#define PCI_CLASS_ENCRYPTION       0x10
#define PCI_CLASS_SIGNAL_PROCESSING 0x11
#define PCI_CLASS_PROCESSING_ACCELERATOR 0x12

/**
  Read 8-bit value from PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)

  @return Read 8-bit value
**/
UINT8
EFIAPI
PciRead8 (
  IN UINTN  Address
  );

/**
  Read 16-bit value from PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)

  @return Read 16-bit value
**/
UINT16
EFIAPI
PciRead16 (
  IN UINTN  Address
  );

/**
  Read 32-bit value from PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)

  @return Read 32-bit value
**/
UINT32
EFIAPI
PciRead32 (
  IN UINTN  Address
  );

/**
  Write 8-bit value to PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)
  @param  Value     8-bit value to write
**/
VOID
EFIAPI
PciWrite8 (
  IN UINTN  Address,
  IN UINT8  Value
  );

/**
  Write 16-bit value to PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)
  @param  Value     16-bit value to write
**/
VOID
EFIAPI
PciWrite16 (
  IN UINTN  Address,
  IN UINT16  Value
  );

/**
  Write 32-bit value to PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)
  @param  Value     32-bit value to write
**/
VOID
EFIAPI
PciWrite32 (
  IN UINTN  Address,
  IN UINT32  Value
  );

/**
  Calculate PCI address.

  @param  Bus       Bus number
  @param  Device    Device number
  @param  Function  Function number
  @param  Offset    Offset

  @return PCI address
**/
UINTN
EFIAPI
PciGetAddress (
  IN UINT8  Bus,
  IN UINT8  Device,
  IN UINT8  Function,
  IN UINT8  Offset
  );

/**
  Check if PCI device is present.

  @param  Bus       Bus number
  @param  Device    Device number
  @param  Function  Function number

  @retval TRUE      Device exists
  @retval FALSE     Device does not exist
**/
BOOLEAN
EFIAPI
PciDevicePresent (
  IN UINT8  Bus,
  IN UINT8  Device,
  IN UINT8  Function
  );

/**
  Get PCI device information.

  @param  Bus       Bus number
  @param  Device    Device number
  @param  Function  Function number
  @param  DeviceInfo Pointer to device information structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
  @retval EFI_NOT_FOUND         Device not found
**/
EFI_STATUS
EFIAPI
GetPciDeviceInfo (
  IN  UINT8            Bus,
  IN  UINT8            Device,
  IN  UINT8            Function,
  OUT PCI_DEVICE_INFO  *DeviceInfo
  );

/**
  Scan PCI bus.

  @param  DeviceList   Pointer to device information array
  @param  MaxDevices   Maximum number of devices
  @param  DeviceCount  Number of devices found (output)

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
  @retval EFI_BUFFER_TOO_SMALL  Buffer too small
**/
EFI_STATUS
EFIAPI
ScanPciBus (
  OUT PCI_DEVICE_INFO  *DeviceList,
  IN  UINTN            MaxDevices,
  OUT UINTN            *DeviceCount
  );

/**
  Print PCI device information to console.

  @param  DeviceInfo   Pointer to device information structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
PrintPciDeviceInfo (
  IN PCI_DEVICE_INFO  *DeviceInfo
  );

/**
  Convert PCI class code to string.

  @param  ClassCode   Class code

  @return Class code string
**/
CONST CHAR16*
EFIAPI
GetPciClassString (
  IN UINT8  ClassCode
  );

#endif // _PCI_LIB_H_
