/** @file
  UniXNU initrd handoff: Mu-Silicium's SEC stores the incoming x0 (the FDT
  address) in a GUID HOB so UniXNURamDiskDxe can find it later. edk2-msm's
  PrePi stores x0 at PcdDeviceTreeStore instead; add the same HOB here so the
  UniXNU driver works unchanged on this firmware.
**/
#ifndef _UNIXNU_ENTRY_HOB_H_
#define _UNIXNU_ENTRY_HOB_H_

#include <PiPei.h>
#include <Library/HobLib.h>
#include <Library/PcdLib.h>

// Same GUID as Mu-Silicium SEC and UniXNURamDiskDxe (DAEE82E6-8090-4E72-BFB9-78C13CD4E359).
#define UNIXNU_ENTRY_ARG_HOB_GUID \
  { 0xDAEE82E6, 0x8090, 0x4E72, { 0xBF, 0xB9, 0x78, 0xC1, 0x3C, 0xD4, 0xE3, 0x59 } }

STATIC
VOID
BuildUniXnUEntryArgHob (
  VOID
  )
{
  EFI_GUID  EntryArgHobGuid = UNIXNU_ENTRY_ARG_HOB_GUID;
  UINT64    Dtb;

  // ModuleEntryPoint.S saved the bootloader's x0 at PcdDeviceTreeStore.
  Dtb = *(UINT64 *)(UINTN)FixedPcdGet64 (PcdDeviceTreeStore);
  if ((Dtb != 0) && ((Dtb & 3) == 0)) {
    BuildGuidDataHob (&EntryArgHobGuid, &Dtb, sizeof (Dtb));
  }
}

#endif
