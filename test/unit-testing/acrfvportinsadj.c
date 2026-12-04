// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACRFVPORTINSADJ
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACRFVPORTINSADJ *_obj = dwg_object_to_ACRFVPORTINSADJ (obj);
  Dwg_AcRfVportInsAdjusterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
#endif
}
