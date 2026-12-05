// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMSHAFTCOMPDEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMSHAFTCOMPDEF *_obj = dwg_object_to_ACAMSHAFTCOMPDEF (obj);
  Dwg_AcAmShaftCompDefImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmCompDefImpl, properties, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmCompDefImpl, is_solution_up_to_date, B);
#endif
}
