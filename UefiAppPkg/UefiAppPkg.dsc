[Defines]
  PLATFORM_NAME                  = UefiAppPkg
  PLATFORM_GUID                  = 12345678-1234-1234-1234-123456789ABC
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/UefiAppPkg
  SUPPORTED_ARCHITECTURES        = IA32|X64
  BUILD_TARGETS                  = DEBUG|RELEASE
  SKUID_IDENTIFIER               = DEFAULT

!include MdeModulePkg/MdeModulePkg.dsc

[LibraryClasses]
  UefiCpuInfoLib|Library/UefiCpuInfoLib/UefiCpuInfoLib.inf
  UefiMemoryMapLib|Library/UefiMemoryMapLib/UefiMemoryMapLib.inf
  UefiPciLib|Library/UefiPciLib/UefiPciLib.inf
  UefiIoLib|Library/UefiIoLib/UefiIoLib.inf

[Components]
  Application/Main/Main.inf

[BuildOptions]
  *_*_*_CC_FLAGS = -Wno-error

