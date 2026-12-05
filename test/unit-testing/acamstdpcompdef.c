// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMSTDPCOMPDEF
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMSTDPCOMPDEF *_obj = dwg_object_to_ACAMSTDPCOMPDEF (obj);
  Dwg_AcAmStdpCompDefImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmCompDefImpl, properties, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmCompDefImpl, is_solution_up_to_date, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmStdpCompDefImpl, unknown_ec, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmStdpCompDefImpl, unknown_f0, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmStdpCompDefImpl, unknown_f2, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmStdpCompDefImpl, unknown_f4, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmStdpCompDefImpl, num_values, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmStdpCompDefImpl, has_unknown_110, RC);
#endif
}
