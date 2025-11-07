#include "../../Include/Library/UefiCpuInfoLib.h"
#include <Library/UefiLib.h>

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
  )
{
  UINT32  RegEax;
  UINT32  RegEbx;
  UINT32  RegEcx;
  UINT32  RegEdx;

  if ((Eax == NULL) || (Ebx == NULL) || (Ecx == NULL) || (Edx == NULL)) {
    return;
  }

  __asm__ __volatile__ (
    "cpuid"
    : "=a" (RegEax), "=b" (RegEbx), "=c" (RegEcx), "=d" (RegEdx)
    : "a" (Index)
  );

  *Eax = RegEax;
  *Ebx = RegEbx;
  *Ecx = RegEcx;
  *Edx = RegEdx;
}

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
  )
{
  UINT32  MaxCpuidInput;
  UINT32  Eax, Ebx, Ecx, Edx;
  UINTN   Index;

  if (CpuInfo == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  // Initialize basic information
  ZeroMem (CpuInfo, sizeof(CPU_INFO));

  // Check maximum CPUID input value
  CpuId (0, &MaxCpuidInput, &CpuInfo->VendorId[0], &CpuInfo->VendorId[2], &CpuInfo->VendorId[1]);
  CpuInfo->MaxCpuidInput = MaxCpuidInput;

  // Rearrange vendor ID (EBX, EDX, ECX -> ECX, EDX, EBX)
  CpuInfo->VendorId[3] = 0; // NULL terminate

  // CPU signature and feature flags
  if (MaxCpuidInput >= 1) {
    CpuId (CPUID_SIGNATURE, &CpuInfo->Signature, &Ebx, &CpuInfo->FeaturesEcx, &CpuInfo->FeaturesEdx);
  }

  // Extended feature flags
  if (MaxCpuidInput >= 0x80000001) {
    CpuId (CPUID_EXTENDED_SIGNATURE, &Eax, &Ebx, &CpuInfo->ExtendedFeaturesEcx, &CpuInfo->ExtendedFeaturesEdx);
  }

  // Collect brand string
  if (MaxCpuidInput >= 0x80000004) {
    for (Index = 0; Index < 3; Index++) {
      CpuId (CPUID_BRAND_STRING1 + Index,
             (UINT32*)&CpuInfo->BrandString[Index * 16],
             (UINT32*)&CpuInfo->BrandString[Index * 16 + 4],
             (UINT32*)&CpuInfo->BrandString[Index * 16 + 8],
             (UINT32*)&CpuInfo->BrandString[Index * 16 + 12]);
    }
    CpuInfo->BrandString[48] = '\0'; // NULL terminate
  }

  // Processor count (simple implementation)
  CpuInfo->ProcessorCount = 1;

  return EFI_SUCCESS;
}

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
  )
{
  CHAR8   VendorString[13];
  EFI_STATUS  Status;

  if (CpuInfo == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  Print(L"\n=== CPU Information ===\n");

  // Vendor information
  Status = GetVendorString (CpuInfo->VendorId, VendorString, sizeof(VendorString));
  if (!EFI_ERROR(Status)) {
    Print(L"Vendor: %a\n", VendorString);
  }

  // Brand string
  if (CpuInfo->BrandString[0] != 0) {
    Print(L"Model: %a\n", CpuInfo->BrandString);
  }

  // Processor signature
  Print(L"Signature: 0x%08x\n", CpuInfo->Signature);
  Print(L"Family: %d\n", (CpuInfo->Signature >> 8) & 0xF);
  Print(L"Model: %d\n", (CpuInfo->Signature >> 4) & 0xF);
  Print(L"Stepping: %d\n", CpuInfo->Signature & 0xF);

  // Basic feature flags
  Print(L"\n=== Basic Features ===\n");
  Print(L"FPU: %a\n", (CpuInfo->FeaturesEdx & CPU_FEATURE_FPU) ? "Yes" : "No");
  Print(L"MMX: %a\n", (CpuInfo->FeaturesEdx & CPU_FEATURE_MMX) ? "Yes" : "No");
  Print(L"SSE: %a\n", (CpuInfo->FeaturesEdx & CPU_FEATURE_SSE) ? "Yes" : "No");
  Print(L"SSE2: %a\n", (CpuInfo->FeaturesEdx & CPU_FEATURE_SSE2) ? "Yes" : "No");
  Print(L"SSE3: %a\n", (CpuInfo->FeaturesEcx & CPU_FEATURE_SSE3) ? "Yes" : "No");
  Print(L"SSSE3: %a\n", (CpuInfo->FeaturesEcx & CPU_FEATURE_SSSE3) ? "Yes" : "No");
  Print(L"SSE4.1: %a\n", (CpuInfo->FeaturesEcx & CPU_FEATURE_SSE4_1) ? "Yes" : "No");
  Print(L"SSE4.2: %a\n", (CpuInfo->FeaturesEcx & CPU_FEATURE_SSE4_2) ? "Yes" : "No");
  Print(L"AVX: %a\n", (CpuInfo->FeaturesEcx & CPU_FEATURE_AVX) ? "Yes" : "No");

  // Other features
  Print(L"\n=== Other Features ===\n");
  Print(L"Hyper-Threading: %a\n", (CpuInfo->FeaturesEdx & CPU_FEATURE_HTT) ? "Yes" : "No");
  Print(L"APIC: %a\n", (CpuInfo->FeaturesEdx & CPU_FEATURE_APIC) ? "Yes" : "No");
  Print(L"VMX: %a\n", (CpuInfo->FeaturesEcx & CPU_FEATURE_VMX) ? "Yes" : "No");

  Print(L"\n");

  return EFI_SUCCESS;
}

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
  )
{
  if ((VendorId == NULL) || (Buffer == NULL) || (BufferSize < 13)) {
    return EFI_INVALID_PARAMETER;
  }

  // Copy in EBX, EDX, ECX order
  CopyMem (Buffer, &VendorId[1], 4);  // EBX
  CopyMem (Buffer + 4, &VendorId[3], 4); // EDX
  CopyMem (Buffer + 8, &VendorId[2], 4); // ECX
  Buffer[12] = '\0';

  return EFI_SUCCESS;
}
