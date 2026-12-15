// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  BITCODE_BL aab_version;
  BITCODE_BS c3d_version;
  BITCODE_H unknown_18, unknown_20, unknown_78, unknown_80;
  BITCODE_B unknown_28, unknown_29;
  BITCODE_BL unknown_88, unknown_8c, unknown_90;
  BITCODE_B unknown_94;
  BITCODE_BL unknown_98, unknown_9c, unknown_a0;
  BITCODE_B unknown_a4;
  BITCODE_BL unknown_a8, unknown_ac, unknown_b0;
  BITCODE_B unknown_b4;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_aecc_assoc_pvilocking_alignaligninter_action_body *_obj
      = dwg_object_to_AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY (obj);

#  define CHK(field, type)                                                    \
    CHK_ENTITY_TYPE (_obj, AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY, \
                     field, type)
#  define CHK_H(field)                                                        \
    CHK_ENTITY_H (_obj, AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY,    \
                  field)
  CHK (aab_version, BL);
  CHK_ENTITY_MAX (_obj, AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY,
                  aab_version, BL, 2);
  // the version of the vertical: at least 127
  CHK (c3d_version, BS);
  if (c3d_version < 127)
    fail ("AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY.c3d_version %u",
          (unsigned)c3d_version);
  CHK_H (unknown_18);
  CHK_H (unknown_20);
  CHK (unknown_28, B);
  CHK (unknown_29, B);
  CHK_H (unknown_78);
  CHK_H (unknown_80);
  CHK (unknown_88, BL);
  CHK (unknown_8c, BL);
  CHK (unknown_90, BL);
  CHK (unknown_94, B);
  CHK (unknown_98, BL);
  CHK (unknown_9c, BL);
  CHK (unknown_a0, BL);
  CHK (unknown_a4, B);
  CHK (unknown_a8, BL);
  CHK (unknown_ac, BL);
  CHK (unknown_b0, BL);
  CHK (unknown_b4, B);
#  undef CHK
#  undef CHK_H
#endif
}
