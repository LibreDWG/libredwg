// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_GRADING
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_AECC_GRADING *_obj = dwg_object_to_AECC_GRADING (obj);
  Dwg_AECCDbGrading *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbEntity, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbEntity, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECCDbEntity, c3d_version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECCDbEntity, c3d_version, BS, 0x4be);
#endif
}
