// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_DIM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_DIM *_obj = dwg_object_to_AEC_DISP_PROPS_DIM (obj);
  Dwg_AECDbDispPropsDimGroup *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDimGroup, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsDimGroup, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDimGroup,
                     is_fixed_distance_between_chains, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDimGroup, extension_line_length,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDimGroup,
                     is_show_height_of_openings, B);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDimGroup, num_chain_settings, BL);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsDimGroup,
                     is_use_fixed_length_extension_lines, B);
#endif
}
