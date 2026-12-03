// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_BLOCK_REF_PATH
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_BLOCK_REF_PATH *_obj = dwg_object_to_AEC_BLOCK_REF_PATH (obj);
  Dwg_AECDbBlockRefPath *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbBlockRefPath, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbBlockRefPath, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbBlockRefPath, num_path, BL);
#endif
}
