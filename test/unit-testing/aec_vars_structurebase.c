// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_VARS_STRUCTUREBASE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_VARS_STRUCTUREBASE *_obj
      = dwg_object_to_AEC_VARS_STRUCTUREBASE (obj);
  Dwg_AECSDbVarsStructureBase *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbVars, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbVars, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbVarsStructureBase, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECSDbVarsStructureBase, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECSDbVarsStructureBase, connection_marker_size,
                     BD);
#endif
}
