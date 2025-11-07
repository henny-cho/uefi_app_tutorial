#ifndef _UEFI_CPU_INFO_LIB_H_
#define _UEFI_CPU_INFO_LIB_H_

#include <Uefi.h>

//
// CPU Information Structure
//
typedef struct {
  UINT32  MaxCpuidInput;        // Maximum CPUID input value
  UINT32  VendorId[4];          // Vendor ID (string)
  UINT32  Signature;            // Processor signature
  UINT32  FeaturesEcx;          // ECX feature flags
  UINT32  FeaturesEdx;          // EDX feature flags
  UINT32  ExtendedFeaturesEcx;  // Extended ECX feature flags
  UINT32  ExtendedFeaturesEdx;  // Extended EDX feature flags
  UINT8   BrandString[48];      // Brand string
  UINT32  ProcessorCount;       // Processor count
} CPU_INFO;

//
// CPUID Leaf Value Definitions
//
#define CPUID_SIGNATURE          0x00000001
#define CPUID_EXTENDED_SIGNATURE 0x80000001
#define CPUID_BRAND_STRING1      0x80000002
#define CPUID_BRAND_STRING2      0x80000003
#define CPUID_BRAND_STRING3      0x80000004

//
// Feature Flag Definitions (EDX)
//
#define CPU_FEATURE_FPU          BIT0    // Floating Point Unit
#define CPU_FEATURE_VME          BIT1    // Virtual Mode Extension
#define CPU_FEATURE_DE           BIT2    // Debugging Extension
#define CPU_FEATURE_PSE          BIT3    // Page Size Extension
#define CPU_FEATURE_TSC          BIT4    // Time Stamp Counter
#define CPU_FEATURE_MSR          BIT5    // Model Specific Registers
#define CPU_FEATURE_PAE          BIT6    // Physical Address Extension
#define CPU_FEATURE_MCE          BIT7    // Machine Check Exception
#define CPU_FEATURE_CX8          BIT8    // CMPXCHG8B instruction
#define CPU_FEATURE_APIC         BIT9    // APIC on chip
#define CPU_FEATURE_SEP          BIT11   // Fast System Call
#define CPU_FEATURE_MTRR         BIT12   // Memory Type Range Registers
#define CPU_FEATURE_PGE          BIT13   // Page Global Enable
#define CPU_FEATURE_MCA          BIT14   // Machine Check Architecture
#define CPU_FEATURE_CMOV         BIT15   // Conditional Move Instruction
#define CPU_FEATURE_PAT          BIT16   // Page Attribute Table
#define CPU_FEATURE_PSE36        BIT17   // 36-bit Page Size Extension
#define CPU_FEATURE_PSN          BIT18   // Processor Serial Number
#define CPU_FEATURE_CLFSH        BIT19   // CLFLUSH Instruction
#define CPU_FEATURE_DS           BIT21   // Debug Store
#define CPU_FEATURE_ACPI         BIT22   // Thermal Monitor and Clock Control
#define CPU_FEATURE_MMX          BIT23   // MMX Technology
#define CPU_FEATURE_FXSR         BIT24   // FXSAVE and FXSTOR Instructions
#define CPU_FEATURE_SSE          BIT25   // Streaming SIMD Extensions
#define CPU_FEATURE_SSE2         BIT26   // Streaming SIMD Extensions 2
#define CPU_FEATURE_SS           BIT27   // Self Snoop
#define CPU_FEATURE_HTT          BIT28   // Hyper Threading Technology
#define CPU_FEATURE_TM           BIT29   // Thermal Monitor
#define CPU_FEATURE_PBE          BIT31   // Pending Break Enable

//
// Feature Flag Definitions (ECX)
//
#define CPU_FEATURE_SSE3         BIT0    // Streaming SIMD Extensions 3
#define CPU_FEATURE_PCLMULQDQ    BIT1    // PCLMULQDQ Instruction
#define CPU_FEATURE_DTES64       BIT2    // 64-bit DS Area
#define CPU_FEATURE_MONITOR      BIT3    // MONITOR/MWAIT
#define CPU_FEATURE_DS_CPL       BIT4    // CPL Qualified Debug Store
#define CPU_FEATURE_VMX          BIT5    // Virtual Machine Extensions
#define CPU_FEATURE_SMX          BIT6    // Safer Mode Extensions
#define CPU_FEATURE_EST          BIT7    // Enhanced SpeedStep
#define CPU_FEATURE_TM2          BIT8    // Thermal Monitor 2
#define CPU_FEATURE_SSSE3        BIT9    // Supplemental Streaming SIMD Extensions 3
#define CPU_FEATURE_CNXT_ID      BIT10   // L1 Context ID
#define CPU_FEATURE_SDBG         BIT11   // Silicon Debug
#define CPU_FEATURE_FMA          BIT12   // Fused Multiply Add
#define CPU_FEATURE_CMPXCHG16B   BIT13   // CMPXCHG16B Instruction
#define CPU_FEATURE_XTPR         BIT14   // xTPR Update Control
#define CPU_FEATURE_PDCM         BIT15   // Perfmon and Debug Capability
#define CPU_FEATURE_PCID         BIT17   // Process Context Identifiers
#define CPU_FEATURE_DCA          BIT18   // Direct Cache Access
#define CPU_FEATURE_SSE4_1       BIT19   // Streaming SIMD Extensions 4.1
#define CPU_FEATURE_SSE4_2       BIT20   // Streaming SIMD Extensions 4.2
#define CPU_FEATURE_X2APIC       BIT21   // x2APIC
#define CPU_FEATURE_MOVBE        BIT22   // MOVBE Instruction
#define CPU_FEATURE_POPCNT       BIT23   // POPCNT Instruction
#define CPU_FEATURE_TSC_DEADLINE BIT24   // TSC Deadline
#define CPU_FEATURE_AES          BIT25   // AES Instruction
#define CPU_FEATURE_XSAVE        BIT26   // XSAVE/XSTOR States
#define CPU_FEATURE_OSXSAVE      BIT27   // OSXSAVE
#define CPU_FEATURE_AVX          BIT28   // AVX Instructions
#define CPU_FEATURE_F16C         BIT29   // 16-bit Floating Point
#define CPU_FEATURE_RDRAND       BIT30   // RDRAND Instruction

/**
  Execute CPUID instruction.

  @param  Index    CPUID leaf value
  @param  Eax      EAX register value (output)
  @param  Ebx      EBX register value (output)
  @param  Ecx      ECX register value (output)
  @param  Edx      EDX register value (output)
**/
VOID
EFIAPI
CpuId (
  IN  UINT32  Index,
  OUT UINT32  *Eax,
  OUT UINT32  *Ebx,
  OUT UINT32  *Ecx,
  OUT UINT32  *Edx
  );

/**
  Collect CPU information.

  @param  CpuInfo   Pointer to CPU information structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
GetCpuInfo (
  OUT CPU_INFO  *CpuInfo
  );

/**
  Print CPU information to console.

  @param  CpuInfo   Pointer to CPU information structure

  @retval EFI_SUCCESS           Success
  @retval EFI_INVALID_PARAMETER Invalid parameter
**/
EFI_STATUS
EFIAPI
PrintCpuInfo (
  IN CPU_INFO  *CpuInfo
  );

/**
  Convert CPU vendor ID to string.

  @param  VendorId  Vendor ID array
  @param  Buffer    Output buffer
  @param  BufferSize Buffer size

  @retval EFI_SUCCESS           Success
  @retval EFI_BUFFER_TOO_SMALL  Buffer too small
**/
EFI_STATUS
EFIAPI
GetVendorString (
  IN  UINT32  *VendorId,
  OUT CHAR8   *Buffer,
  IN  UINTN   BufferSize
  );

#endif // _CPU_INFO_LIB_H_
