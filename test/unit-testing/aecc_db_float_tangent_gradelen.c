// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_DB_FLOAT_TANGENT_GRADELEN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_DB_FLOAT_TANGENT_GRADELEN *_obj
      = dwg_object_to_AECC_DB_FLOAT_TANGENT_GRADELEN (obj);
  Dwg_AECCDbVAlignFloatTangentGradeLenInfos *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbVAlignFloatTangentGradeLenInfos,
                     c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbVAlignFloatTangentGradeLenInfos, c3d_version,
                    BS, 0x4be);
#endif
}
