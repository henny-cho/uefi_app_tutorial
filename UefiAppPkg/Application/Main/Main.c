#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiApplicationEntryPoint.h>

// Library header files
#include "../../Include/Library/UefiCpuInfoLib.h"
#include "../../Include/Library/UefiMemoryMapLib.h"
#include "../../Include/Library/UefiPciLib.h"
#include "../../Include/Library/UefiIoLib.h"

/**
 * UEFI Application Entry Point
 *
 * @param ImageHandle    The image handle of this application
 * @param SystemTable     EFI system table pointer
 *
 * @retval EFI_SUCCESS   Success
 */
EFI_STATUS
EFIAPI
UefiMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS  Status;

  // Basic output: Hello World
  Print(L"Hello UEFI Application!\n");
  Print(L"ImageHandle: %p\n", ImageHandle);
  Print(L"SystemTable: %p\n", SystemTable);

  // System information output
  Print(L"UEFI Version: %d.%d\n",
        SystemTable->Hdr.Revision >> 16,
        SystemTable->Hdr.Revision & 0xFFFF);

  // ===== CPU Information Explorer Demo =====
  Print(L"\n");
  Print(L"==========================================\n");
  Print(L"         CPU Information Explorer Demo\n");
  Print(L"==========================================\n");

  CPU_INFO  CpuInfo;
  Status = GetCpuInfo (&CpuInfo);
  if (!EFI_ERROR(Status)) {
    PrintCpuInfo (&CpuInfo);
  } else {
    Print(L"Failed to get CPU information: %r\n", Status);
  }

  // ===== Memory Map Analyzer Demo =====
  Print(L"==========================================\n");
  Print(L"       Memory Map Analyzer Demo\n");
  Print(L"==========================================\n");

  MEMORY_MAP_INFO      MemoryMapInfo;
  MEMORY_STATISTICS    Statistics;

  Status = GetMemoryMap (&MemoryMapInfo);
  if (!EFI_ERROR(Status)) {
    PrintMemoryMap (&MemoryMapInfo);
    CalculateMemoryStatistics (&MemoryMapInfo, &Statistics);
    PrintMemoryStatistics (&Statistics);
    FreeMemoryMap (&MemoryMapInfo);
  } else {
    Print(L"Failed to get memory map: %r\n", Status);
  }

  // ===== PCI Bus Scanner Demo =====
  Print(L"==========================================\n");
  Print(L"        PCI Bus Scanner Demo\n");
  Print(L"==========================================\n");

  PCI_DEVICE_INFO  PciDevices[256];
  UINTN            DeviceCount;

  Status = ScanPciBus (PciDevices, 256, &DeviceCount);
  if (!EFI_ERROR(Status)) {
    Print(L"Found PCI devices: %d\n\n", DeviceCount);

    for (UINTN i = 0; i < DeviceCount && i < 3; i++) {  // Display only first 3 devices
      PrintPciDeviceInfo (&PciDevices[i]);
    }

    if (DeviceCount > 3) {
      Print(L"... and %d more devices\n", DeviceCount - 3);
    }
  } else {
    Print(L"PCI bus scan failed: %r\n", Status);
  }

  // ===== I/O Port Control Demo =====
  Print(L"==========================================\n");
  Print(L"        I/O Port Control Demo\n");
  Print(L"==========================================\n");

  // Keyboard LED control demo
  Print(L"Setting keyboard LED...\n");
  Status = KeyboardSetLed (KEYBOARD_LED_NUM_LOCK | KEYBOARD_LED_CAPS_LOCK);
  if (!EFI_ERROR(Status)) {
    Print(L"Keyboard LED set successfully\n");
  } else {
    Print(L"Failed to set keyboard LED: %r\n", Status);
  }

  // PIT timer setup demo (channel 2, mode 3, ~1000Hz)
  Print(L"Setting PIT timer...\n");
  PitSetCounter (2, 1193, 3, FALSE);  // approximately 1000Hz
  Print(L"PIT timer set (approximately 1000Hz)\n");

  // Serial port initialization demo
  Print(L"Initializing serial port...\n");
  Status = SerialInitialize (9600, 8, 1, 0);  // 9600bps, 8N1
  if (!EFI_ERROR(Status)) {
    Print(L"Serial port initialized successfully (9600bps, 8N1)\n");
  } else {
    Print(L"Failed to initialize serial port: %r\n", Status);
  }

  // Wait for user input
  Print(L"\nPress any key to exit...");
  EFI_INPUT_KEY Key;
  do {
    Status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &Key);
  } while (Status == EFI_NOT_READY);

  return EFI_SUCCESS;
}

