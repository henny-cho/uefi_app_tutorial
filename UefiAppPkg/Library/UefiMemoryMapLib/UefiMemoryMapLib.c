#include "../../Include/Library/UefiMemoryMapLib.h"
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>

//
// Memory type string array
//
STATIC CONST CHAR16* mMemoryTypeStrings[] = {
  L"EfiReservedMemoryType",
  L"EfiLoaderCode",
  L"EfiLoaderData",
  L"EfiBootServicesCode",
  L"EfiBootServicesData",
  L"EfiRuntimeServicesCode",
  L"EfiRuntimeServicesData",
  L"EfiConventionalMemory",
  L"EfiUnusableMemory",
  L"EfiACPIReclaimMemory",
  L"EfiACPIMemoryNVS",
  L"EfiMemoryMappedIO",
  L"EfiMemoryMappedIOPortSpace",
  L"EfiPalCode",
  L"EfiPersistentMemory"
};

/**
  Get memory map.

  @param  MemoryMapInfo   Pointer to memory map information structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
  @retval EFI_OUT_OF_RESOURCES  Out of resources
**/
EFI_STATUS
EFIAPI
GetMemoryMap (
  OUT MEMORY_MAP_INFO  *MemoryMapInfo
  )
{
  EFI_STATUS  Status;
  UINTN       MapSize;
  UINTN       MapKey;
  UINTN       DescriptorSize;
  UINT32      DescriptorVersion;

  if (MemoryMapInfo == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  // Initialize
  ZeroMem (MemoryMapInfo, sizeof(MEMORY_MAP_INFO));

  // Get memory map size
  MapSize = 0;
  Status = gBS->GetMemoryMap (
                  &MapSize,
                  NULL,
                  &MapKey,
                  &DescriptorSize,
                  &DescriptorVersion
                  );

  if (Status != EFI_BUFFER_TOO_SMALL) {
    return Status;
  }

  // Allocate buffer for memory map
  MapSize += 2 * DescriptorSize; // Extra space
  Status = gBS->AllocatePool (
                  EfiBootServicesData,
                  MapSize,
                  (VOID**)&MemoryMapInfo->MemoryMap
                  );

  if (EFI_ERROR(Status)) {
    return Status;
  }

  // Get actual memory map
  Status = gBS->GetMemoryMap (
                  &MapSize,
                  MemoryMapInfo->MemoryMap,
                  &MapKey,
                  &DescriptorSize,
                  &DescriptorVersion
                  );

  if (EFI_ERROR(Status)) {
    gBS->FreePool (MemoryMapInfo->MemoryMap);
    return Status;
  }

  // Store information
  MemoryMapInfo->MemoryMapSize = MapSize;
  MemoryMapInfo->MapKey = MapKey;
  MemoryMapInfo->DescriptorSize = DescriptorSize;
  MemoryMapInfo->DescriptorVersion = DescriptorVersion;

  return EFI_SUCCESS;
}

/**
  Free memory map.

  @param  MemoryMapInfo   Pointer to memory map information structure
**/
VOID
EFIAPI
FreeMemoryMap (
  IN MEMORY_MAP_INFO  *MemoryMapInfo
  )
{
  if ((MemoryMapInfo != NULL) && (MemoryMapInfo->MemoryMap != NULL)) {
    gBS->FreePool (MemoryMapInfo->MemoryMap);
    ZeroMem (MemoryMapInfo, sizeof(MEMORY_MAP_INFO));
  }
}

/**
  Calculate memory statistics.

  @param  MemoryMapInfo   Pointer to memory map information structure
  @param  Statistics      Pointer to memory statistics structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
CalculateMemoryStatistics (
  IN  MEMORY_MAP_INFO    *MemoryMapInfo,
  OUT MEMORY_STATISTICS  *Statistics
  )
{
  EFI_MEMORY_DESCRIPTOR *Descriptor;
  UINTN                 Index;
  UINTN                 EntryCount;

  if ((MemoryMapInfo == NULL) || (Statistics == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  ZeroMem (Statistics, sizeof(MEMORY_STATISTICS));

  EntryCount = MemoryMapInfo->MemoryMapSize / MemoryMapInfo->DescriptorSize;
  Descriptor = MemoryMapInfo->MemoryMap;

  for (Index = 0; Index < EntryCount; Index++) {
    Statistics->TotalPages += Descriptor->NumberOfPages;

    switch (Descriptor->Type) {
    case EfiConventionalMemory:
      Statistics->FreePages += Descriptor->NumberOfPages;
      break;

    case EfiReservedMemoryType:
    case EfiUnusableMemory:
      Statistics->ReservedPages += Descriptor->NumberOfPages;
      break;

    case EfiACPIReclaimMemory:
      Statistics->ACPIPages += Descriptor->NumberOfPages;
      break;

    case EfiACPIMemoryNVS:
      Statistics->ACPINVSPages += Descriptor->NumberOfPages;
      break;

    case EfiMemoryMappedIO:
    case EfiMemoryMappedIOPortSpace:
      Statistics->MMPages += Descriptor->NumberOfPages;
      break;

    default:
      Statistics->UsedPages += Descriptor->NumberOfPages;
      break;
    }

    Descriptor = (EFI_MEMORY_DESCRIPTOR*)((UINT8*)Descriptor + MemoryMapInfo->DescriptorSize);
  }

  Statistics->EntryCount = EntryCount;

  return EFI_SUCCESS;
}

/**
  Print memory map to console.

  @param  MemoryMapInfo   Pointer to memory map information structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
PrintMemoryMap (
  IN MEMORY_MAP_INFO  *MemoryMapInfo
  )
{
  EFI_MEMORY_DESCRIPTOR *Descriptor;
  UINTN                 Index;
  UINTN                 EntryCount;
  CONST CHAR16          *TypeString;

  if (MemoryMapInfo == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  EntryCount = MemoryMapInfo->MemoryMapSize / MemoryMapInfo->DescriptorSize;
  Descriptor = MemoryMapInfo->MemoryMap;

  Print(L"\n=== Memory Map (Total %d entries) ===\n", EntryCount);
  Print(L"%-4s %-20s %-16s %-16s %-8s %-s\n",
        L"Idx", L"Type", L"PhysicalAddr", L"VirtualAddr", L"Pages", L"Attr");

  for (Index = 0; Index < EntryCount; Index++) {
    TypeString = GetMemoryTypeString (Descriptor->Type);

    Print(L"%-4d %-20s %016lx %016lx %-8ld %016lx\n",
          Index,
          TypeString,
          Descriptor->PhysicalStart,
          Descriptor->VirtualStart,
          Descriptor->NumberOfPages,
          Descriptor->Attribute);

    Descriptor = (EFI_MEMORY_DESCRIPTOR*)((UINT8*)Descriptor + MemoryMapInfo->DescriptorSize);
  }

  Print(L"\n");

  return EFI_SUCCESS;
}

/**
  Print memory statistics to console.

  @param  Statistics   Pointer to memory statistics structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
PrintMemoryStatistics (
  IN MEMORY_STATISTICS  *Statistics
  )
{
  UINT64  TotalMB;
  UINT64  FreeMB;
  UINT64  UsedMB;

  if (Statistics == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  // Convert to MB (1 page = 4KB)
  TotalMB = (Statistics->TotalPages * 4) / 1024;
  FreeMB = (Statistics->FreePages * 4) / 1024;
  UsedMB = ((Statistics->TotalPages - Statistics->FreePages) * 4) / 1024;

  Print(L"\n=== Memory Statistics ===\n");
  Print(L"Total Memory: %ld MB (%ld pages)\n", TotalMB, Statistics->TotalPages);
  Print(L"Available: %ld MB (%ld pages)\n", FreeMB, Statistics->FreePages);
  Print(L"In Use: %ld MB (%ld pages)\n", UsedMB, Statistics->UsedPages);
  Print(L"Reserved: %ld MB (%ld pages)\n", (Statistics->ReservedPages * 4) / 1024, Statistics->ReservedPages);
  Print(L"ACPI: %ld MB (%ld pages)\n", (Statistics->ACPIPages * 4) / 1024, Statistics->ACPIPages);
  Print(L"ACPI NVS: %ld MB (%ld pages)\n", (Statistics->ACPINVSPages * 4) / 1024, Statistics->ACPINVSPages);
  Print(L"MMIO: %ld MB (%ld pages)\n", (Statistics->MMPages * 4) / 1024, Statistics->MMPages);
  Print(L"Total Entries: %d\n", Statistics->EntryCount);

  if (Statistics->TotalPages > 0) {
    Print(L"Usage Rate: %d%%\n", (UINT32)((UsedMB * 100) / TotalMB));
  }

  Print(L"\n");

  return EFI_SUCCESS;
}

/**
  Convert memory type to string.

  @param  Type   Memory type

  @return Memory type string
**/
CONST CHAR16*
EFIAPI
GetMemoryTypeString (
  IN EFI_MEMORY_TYPE  Type
  )
{
  if (Type >= EfiMaxMemoryType) {
    return L"Unknown";
  }

  return mMemoryTypeStrings[Type];
}
