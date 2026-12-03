// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_2D_SECTION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_2D_SECTION *_obj
      = dwg_object_to_AEC_DISP_PROPS_2D_SECTION (obj);
  Dwg_AECDbDispProps2dSection *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispProps2dSection, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispProps2dSection, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispProps2dSection,
                     is_use3d_body_component_for_by_material_linework, BS);
#endif
}
