// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACRFMCADAPIATTHOLDER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACRFMCADAPIATTHOLDER *_obj
      = dwg_object_to_ACRFMCADAPIATTHOLDER (obj);
  Dwg_AcRfMCADAPIAttHolderImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcRfMCADAPIAttHolderImpl, num_atts, BL);
#endif
}
