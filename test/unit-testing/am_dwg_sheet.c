// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_DWG_SHEET
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_DWG_SHEET *_obj = dwg_object_to_AM_DWG_SHEET (obj);
  Dwg_AcDmSheetImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
#endif
}
