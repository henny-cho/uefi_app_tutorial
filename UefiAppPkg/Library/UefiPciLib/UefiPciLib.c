#include "../../Include/Library/UefiPciLib.h"
#include <Library/UefiLib.h>

//
// PCI class code string array
//
STATIC CONST CHAR16* mPciClassStrings[] = {
  L"Unclassified",           // 0x00
  L"Mass Storage",           // 0x01
  L"Network",                // 0x02
  L"Display",                // 0x03
  L"Multimedia",             // 0x04
  L"Memory",                 // 0x05
  L"Bridge",                 // 0x06
  L"Communication",          // 0x07
  L"System",                 // 0x08
  L"Input Device",           // 0x09
  L"Docking Station",        // 0x0A
  L"Processor",              // 0x0B
  L"Serial Bus",             // 0x0C
  L"Wireless",               // 0x0D
  L"Intelligent I/O",        // 0x0E
  L"Satellite",              // 0x0F
  L"Encryption",             // 0x10
  L"Signal Processing",      // 0x11
  L"Processing Accelerator", // 0x12
};

/**
  Read 8-bit value from PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)

  @return Read 8-bit value
**/
UINT8
EFIAPI
PciRead8 (
  IN UINTN  Address
  )
{
  volatile UINT8 *Ptr = (volatile UINT8 *)Address;
  return *Ptr;
}

/**
  Read 16-bit value from PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)

  @return Read 16-bit value
**/
UINT16
EFIAPI
PciRead16 (
  IN UINTN  Address
  )
{
  volatile UINT16 *Ptr = (volatile UINT16 *)Address;
  return *Ptr;
}

/**
  Read 32-bit value from PCI configuration space.

  @param  Address   PCI address (Bus:Device:Function:Offset)

  @return Read 32-bit value
**/
UINT32
EFIAPI
PciRead32 (
  IN UINTN  Address
  )
{
  volatile UINT32 *Ptr = (volatile UINT32 *)Address;
  return *Ptr;
}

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
  )
{
  volatile UINT8 *Ptr = (volatile UINT8 *)Address;
  *Ptr = Value;
}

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
  )
{
  volatile UINT16 *Ptr = (volatile UINT16 *)Address;
  *Ptr = Value;
}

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
  )
{
  volatile UINT32 *Ptr = (volatile UINT32 *)Address;
  *Ptr = Value;
}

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
  )
{
  // PCI Configuration Space address calculation
  // 0x80000000 | (Bus << 16) | (Device << 11) | (Function << 8) | Offset
  return 0x80000000 | (Bus << 16) | (Device << 11) | (Function << 8) | Offset;
}

/**
  Check if PCI device exists.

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
  )
{
  UINT16  VendorId;

  VendorId = PciRead16 (PciGetAddress (Bus, Device, Function, PCI_VENDOR_ID_OFFSET));

  // If Vendor ID is 0xFFFF, device does not exist
  return (VendorId != 0xFFFF);
}

/**
  Get PCI device information.

  @param  Bus       Bus number
  @param  Device    Device number
  @param  Function  Function number
  @param  DeviceInfo Device information structure pointer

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
  )
{
  UINTN  BaseAddress;
  UINTN  Index;

  if (DeviceInfo == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  if (!PciDevicePresent (Bus, Device, Function)) {
    return EFI_NOT_FOUND;
  }

  BaseAddress = PciGetAddress (Bus, Device, Function, 0);

  // Collect basic information
  DeviceInfo->Bus = Bus;
  DeviceInfo->Device = Device;
  DeviceInfo->Function = Function;
  DeviceInfo->VendorId = PciRead16 (BaseAddress + PCI_VENDOR_ID_OFFSET);
  DeviceInfo->DeviceId = PciRead16 (BaseAddress + PCI_DEVICE_ID_OFFSET);
  DeviceInfo->RevisionId = PciRead8 (BaseAddress + PCI_REVISION_ID_OFFSET);
  DeviceInfo->ProgIf = PciRead8 (BaseAddress + PCI_PROG_IF_OFFSET);
  DeviceInfo->SubClassCode = PciRead8 (BaseAddress + PCI_SUBCLASS_OFFSET);
  DeviceInfo->ClassCode = PciRead8 (BaseAddress + PCI_CLASS_CODE_OFFSET);
  DeviceInfo->HeaderType = PciRead8 (BaseAddress + PCI_HEADER_TYPE_OFFSET);
  DeviceInfo->InterruptLine = PciRead8 (BaseAddress + PCI_INTERRUPT_LINE_OFFSET);
  DeviceInfo->InterruptPin = PciRead8 (BaseAddress + PCI_INTERRUPT_PIN_OFFSET);

  // Collect BAR information (6 BARs)
  for (Index = 0; Index < 6; Index++) {
    DeviceInfo->Bar[Index] = PciRead32 (BaseAddress + PCI_BAR0_OFFSET + (Index * 4));
  }

  return EFI_SUCCESS;
}

/**
  Scan PCI bus.

  @param  DeviceList   Device information array pointer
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
  )
{
  UINT8   Bus;
  UINT8   Device;
  UINT8   Function;
  UINTN   Count;
  EFI_STATUS  Status;

  if ((DeviceList == NULL) || (DeviceCount == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  Count = 0;

  // Scan buses 0-7 (typically 0-7 in practice)
  for (Bus = 0; Bus < 8; Bus++) {
    for (Device = 0; Device < 32; Device++) {
      for (Function = 0; Function < 8; Function++) {
        // Check if it's a real PCI device
        UINT16 VendorId = PciRead16 (PciGetAddress (Bus, Device, Function, PCI_VENDOR_ID_OFFSET));
        UINT16 DeviceId = PciRead16 (PciGetAddress (Bus, Device, Function, PCI_DEVICE_ID_OFFSET));

        // Check if Vendor ID is valid (0x0000 and 0xFFFF are invalid)
        if (VendorId != 0x0000 && VendorId != 0xFFFF) {
          if (Count >= MaxDevices) {
            *DeviceCount = Count;
            return EFI_BUFFER_TOO_SMALL;
          }

          Status = GetPciDeviceInfo (Bus, Device, Function, &DeviceList[Count]);
          if (!EFI_ERROR(Status)) {
            Count++;
          }
        }

        // If not a multifunction device, only check function 0
        if (Function == 0) {
          UINT8 HeaderType = PciRead8 (PciGetAddress (Bus, Device, 0, PCI_HEADER_TYPE_OFFSET));
          if ((HeaderType & 0x80) == 0) {
            // Single function device
            break;
          }
        }
      }
    }
  }

  *DeviceCount = Count;
  return EFI_SUCCESS;
}

/**
  Print PCI device information to console.

  @param  DeviceInfo   Device information structure pointer

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
PrintPciDeviceInfo (
  IN PCI_DEVICE_INFO  *DeviceInfo
  )
{
  CONST CHAR16  *ClassString;
  UINTN         Index;

  if (DeviceInfo == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  Print(L"\n=== PCI Device Information ===\n");
  Print(L"Location: %02x:%02x:%02x\n", DeviceInfo->Bus, DeviceInfo->Device, DeviceInfo->Function);
  Print(L"Vendor ID: 0x%04x\n", DeviceInfo->VendorId);
  Print(L"Device ID: 0x%04x\n", DeviceInfo->DeviceId);
  Print(L"Class: 0x%02x (%s)\n", DeviceInfo->ClassCode, GetPciClassString (DeviceInfo->ClassCode));
  Print(L"Subclass: 0x%02x\n", DeviceInfo->SubClassCode);
  Print(L"Prog IF: 0x%02x\n", DeviceInfo->ProgIf);
  Print(L"Revision ID: 0x%02x\n", DeviceInfo->RevisionId);
  Print(L"Header Type: 0x%02x\n", DeviceInfo->HeaderType);
  Print(L"Interrupt Line: %d\n", DeviceInfo->InterruptLine);
  Print(L"Interrupt Pin: %d\n", DeviceInfo->InterruptPin);

  // Print BAR information
  Print(L"\nBAR Registers:\n");
  for (Index = 0; Index < 6; Index++) {
    if (DeviceInfo->Bar[Index] != 0) {
      Print(L"  BAR%d: 0x%08x\n", Index, DeviceInfo->Bar[Index]);
    }
  }

  Print(L"\n");

  return EFI_SUCCESS;
}

/**
  Convert PCI class code to string.

  @param  ClassCode   Class code

  @return Class code string
**/
CONST CHAR16*
EFIAPI
GetPciClassString (
  IN UINT8  ClassCode
  )
{
  if (ClassCode >= sizeof(mPciClassStrings) / sizeof(mPciClassStrings[0])) {
    return L"Unknown";
  }

  return mPciClassStrings[ClassCode];
}
