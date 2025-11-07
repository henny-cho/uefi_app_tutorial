#ifndef _MEMORY_MAP_LIB_H_
#define _MEMORY_MAP_LIB_H_

#include <Uefi.h>

// EFI_MEMORY_TYPE is already defined in UefiSpec.h

//
// Memory Map Analysis Structure
//
typedef struct {
  UINTN                 MemoryMapSize;
  EFI_MEMORY_DESCRIPTOR *MemoryMap;
  UINTN                 MapKey;
  UINTN                 DescriptorSize;
  UINT32                DescriptorVersion;
} MEMORY_MAP_INFO;

//
// Memory Statistics Structure
//
typedef struct {
  UINT64  TotalPages;
  UINT64  FreePages;
  UINT64  UsedPages;
  UINT64  ReservedPages;
  UINT64  ACPIPages;
  UINT64  ACPINVSPages;
  UINT64  MMPages;        // Memory Mapped I/O
  UINTN   EntryCount;
} MEMORY_STATISTICS;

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
  );

/**
  Free memory map.

  @param  MemoryMapInfo   Pointer to memory map information structure
**/
VOID
EFIAPI
FreeMemoryMap (
  IN MEMORY_MAP_INFO  *MemoryMapInfo
  );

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
  );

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
  );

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
  );

/**
  Convert memory type to string.

  @param  Type   Memory type

  @return Memory type string
**/
CONST CHAR16*
EFIAPI
GetMemoryTypeString (
  IN EFI_MEMORY_TYPE  Type
  );

#endif // _MEMORY_MAP_LIB_H_
