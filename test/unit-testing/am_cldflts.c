// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_CLDFLTS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_CLDFLTS *_obj = dwg_object_to_AM_CLDFLTS (obj);
  Dwg_AcDmClDfltsImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_38, B);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_3c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_40, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_48, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_50, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_54, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_58, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_60, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_68, B);
  CHK_SUBCLASS_TYPE ((*aec), AcDmClDfltsImpl, unknown_69, B);
#endif
}
