// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIMREALSYSVAR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACIMREALSYSVAR *_obj = dwg_object_to_ACIMREALSYSVAR (obj);
  Dwg_AcImRealSysVarImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcImRealSysVarImpl, value, BD);
#endif
}
