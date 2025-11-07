[Defines]
  PLATFORM_NAME                  = UefiApp
  PLATFORM_GUID                  = 12345678-1234-1234-1234-123456789ABC
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/UefiApp
  SUPPORTED_ARCHITECTURES        = IA32|X64
  BUILD_TARGETS                  = DEBUG|RELEASE
  SKUID_IDENTIFIER               = DEFAULT

!include MdeModulePkg/MdeModulePkg.dsc

[LibraryClasses]
  CpuInfoLib|Libs/CpuInfoLib/CpuInfoLib.inf
  MemoryMapLib|Libs/MemoryMapLib/MemoryMapLib.inf
  PciLib|Libs/PciLib/PciLib.inf
  IoLib|Libs/IoLib/IoLib.inf

[Components]
  Main.inf

[BuildOptions]
  *_*_*_CC_FLAGS = -Wno-error

