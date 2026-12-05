// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMCOMPDEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMCOMPDEF *_obj = dwg_object_to_ACAMCOMPDEF (obj);
  Dwg_AcAmCompDefImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmCompDefImpl, properties, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmCompDefImpl, is_solution_up_to_date, B);
#endif
}
