/** @file
  Compatibility shim: UniXNU is written against the newer MdePkg BaseFdtLib
  API (FdtGetProp, FdtSetProp, ...). The edk2 revision pinned by edk2-msm
  (e7aac7fc) predates that library and ships the older libfdt API
  (EmbeddedPkg/Library/FdtLib, EmbeddedPkg/Include/libfdt.h) under different
  names. Map the Fdt* names onto the functions the FdtLib class already
  exports so the UniXNU sources compile unchanged on this tree.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/
#ifndef _UNIXNU_FDTLIB_COMPAT_H_
#define _UNIXNU_FDTLIB_COMPAT_H_

#include <Base.h>
#include <libfdt.h>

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
#define FdtTotalSize(fdt)                     fdt_totalsize (fdt)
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
