/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2026 Free Software Foundation, Inc.                        */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * acid.c: the ACID classes, Inventor drawings.
 * The structs are in dwg-acid.h, the specification in acid.spec.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 *
 * This is included as dwg2.spec by decode2.c, encode2.c, free.c, print.c,
 * out_json.c, out_dxf.c and out_dxfb.c, after am.c. With a shared libredwg
 * these sources are also compiled with ACID_PLUGIN, to the acid plugin: the
 * shared library libredwg-acid, which libredwg loads with the first ACID
 * object, see plugin.c. The static libredwg has the ACID classes built in,
 * via dwg2.spec.
 * The ACID classes are unstable, so this is also in a release, other than
 * the plugins with debugging classes.
 * The ACID classes need no macros of their own, only the ones of the specs.
 */

// clang-format off

#include "spec.h"

#include "acid.spec"

#ifdef ACID_PLUGIN

/* The entries of the acid plugin, one per action: dwg_decode_ACID,
   dwg_encode_ACID, ... They dispatch by the type of the object. */
#  undef DWG_ENTITY
#  undef DWG_OBJECT
#  define DWG_ENTITY(token)                                                   \
    case DWG_TYPE_##token:                                                    \
      return DWG_FUNC_N (ACTION, token) (dat, obj);
#  define DWG_OBJECT(token) DWG_ENTITY (token)

EXPORT int DWG_FUNC_N (ACTION, ACID) (Bit_Chain *restrict dat,
                                      Dwg_Object *restrict obj);
EXPORT int
DWG_FUNC_N (ACTION, ACID) (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
#  ifdef IS_FREE
  /* the versions of the dwg, for the common data */
  pdat = *dat;
#  endif
  switch (obj->fixedtype)
    {
#  include "acid.inc"
    default:
      break;
    }
  return DWG_ERR_UNHANDLEDCLASS;
}

#  ifdef IS_FREE
#    undef DWG_ENTITY
#    define DWG_ENTITY(token)                                                 \
      case DWG_TYPE_##token:                                                  \
        return DWG_PRIVATE_N (ACTION, token) (dat, dat, dat, obj);

/* Frees only the fields, not the object */
EXPORT int DWG_PRIVATE_N (ACTION, ACID) (Bit_Chain *restrict dat,
                                         Dwg_Object *restrict obj);
EXPORT int
DWG_PRIVATE_N (ACTION, ACID) (Bit_Chain *restrict dat,
                              Dwg_Object *restrict obj)
{
  pdat = *dat;
  switch (obj->fixedtype)
    {
#    include "acid.inc"
    default:
      break;
    }
  return DWG_ERR_UNHANDLEDCLASS;
}
#  endif

#  ifdef IS_DECODER
/* The plugin must be of the same libredwg */
EXPORT unsigned long dwg_abi_ACID (void);
EXPORT unsigned long
dwg_abi_ACID (void)
{
  return DWG_PLUGIN_ABI;
}
#  endif

#endif /* ACID_PLUGIN */
// clang-format on
