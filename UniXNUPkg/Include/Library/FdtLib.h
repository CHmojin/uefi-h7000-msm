/** @file
  Compatibility shim: UniXNU is written against the newer MdePkg BaseFdtLib
  API (FdtGetProp, FdtSetProp, Fdt32ToCpu, FDT_HEADER, ...). The edk2 revision
  pinned by edk2-msm (e7aac7fc) predates that library and ships the older
  libfdt API (EmbeddedPkg/Library/FdtLib, EmbeddedPkg/Include/libfdt.h) under
  different names. Map the Fdt* names onto the libfdt functions the FdtLib
  class already exports so the UniXNU sources compile unchanged on this tree.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#ifndef _UNIXNU_FDTLIB_COMPAT_H_
#define _UNIXNU_FDTLIB_COMPAT_H_

#include <Base.h>
#include <libfdt.h>

//
// FDT header and node/property layouts (MdePkg BaseFdtLib FdtLib.h) are
// ABI-identical to libfdt's on-disk structures.
//
typedef struct {
  UINT32    Magic;
  UINT32    TotalSize;
  UINT32    OffsetDtStruct;
  UINT32    OffsetDtStrings;
  UINT32    OffsetMemRsvmap;
  UINT32    Version;
  UINT32    LastCompVersion;
  UINT32    BootCpuidPhys;
  UINT32    SizeDtStrings;
  UINT32    SizeDtStruct;
} FDT_HEADER;

static inline UINT32
Fdt32ToCpu (
  IN UINT32  Value
  )
{
  return fdt32_to_cpu (Value);
}

static inline UINT32
CpuToFdt32 (
  IN UINT32  Value
  )
{
  return cpu_to_fdt32 (Value);
}

static inline UINT64
Fdt64ToCpu (
  IN UINT64  Value
  )
{
  return (UINT64)fdt64_to_cpu (Value);
}

static inline UINT64
CpuToFdt64 (
  IN UINT64  Value
  )
{
  return (UINT64)cpu_to_fdt64 (Value);
}

#define FdtGetHeader(Fdt, Field)  (Fdt32ToCpu (((const FDT_HEADER *)(Fdt))->Field))
#define FdtMagic(Fdt)             (FdtGetHeader ((Fdt), Magic))
#define FdtTotalSize(Fdt)         (FdtGetHeader ((Fdt), TotalSize))
#define FdtOffsetDtStruct(Fdt)    (FdtGetHeader ((Fdt), OffsetDtStruct))
#define FdtOffsetDtStrings(Fdt)   (FdtGetHeader ((Fdt), OffsetDtStrings))
#define FdtOffsetMemRsvmap(Fdt)   (FdtGetHeader ((Fdt), OffsetMemRsvmap))
#define FdtVersion(Fdt)           (FdtGetHeader ((Fdt), Version))

#define FdtCheckHeader(p)                     fdt_check_header (p)
#define FdtPathOffset(fdt, path)              fdt_path_offset (fdt, path)
#define FdtSubnodeOffsetNameLen(fdt, p, n, l) fdt_subnode_offset_namelen (fdt, p, n, l)
#define FdtGetProp(fdt, node, name, len)      fdt_getprop (fdt, node, name, len)
#define FdtSetProp(fdt, node, name, v, l)     fdt_setprop (fdt, node, name, v, l)
#define FdtAddSubnode(fdt, parent, name)      fdt_add_subnode (fdt, parent, name)
#define FdtDelProp(fdt, node, name)           fdt_delprop (fdt, node, name)
#define FdtDelNode(fdt, node)                 fdt_del_node (fdt, node)
#define FdtOverlayApply(fdt, ov)              fdt_overlay_apply (fdt, ov)
#define FdtOpenInto(fdt, buf, size)           fdt_open_into (fdt, buf, size)
#define FdtPack(fdt)                          fdt_pack (fdt)
#define FdtStrerror(err)                      fdt_strerror (err)

//
// FdtString (path, property -> string) and FdtValue have no direct libfdt
// equivalent; the helpers below keep the few call sites (the test app)
// buildable and behave the same for NUL-terminated string properties.
//
static inline CONST CHAR8 *
FdtString (
  IN CONST VOID  *Fdt,
  IN CONST CHAR8 *Node,
  IN CONST CHAR8 *Prop
  )
{
  INT32  Offset;

  Offset = fdt_path_offset (Fdt, Node);
  if (Offset < 0) {
    return NULL;
  }

  return fdt_getprop (Fdt, Offset, Prop, NULL);
}

static inline CONST VOID *
FdtValue (
  IN CONST VOID  *Fdt,
  IN CONST CHAR8 *Node,
  IN CONST CHAR8 *Prop,
  OUT INT32      *Length
  )
{
  INT32  Offset;

  Offset = fdt_path_offset (Fdt, Node);
  if (Offset < 0) {
    return NULL;
  }

  return fdt_getprop (Fdt, Offset, Prop, Length);
}

#endif
