// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_VIEW_SELECT_FILTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_VIEW_SELECT_FILTER *_obj
      = dwg_object_to_AM_VIEW_SELECT_FILTER (obj);
  Dwg_AcDmSelectViewEntFilterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcDmSelectViewEntFilterImpl, unknown_38, B);
  CHK_SUBCLASS_TYPE ((*aec), AcDmSelectViewEntFilterImpl, unknown_58, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmSelectViewEntFilterImpl, num_ids, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmSelectViewEntFilterImpl, unknown_5c, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcDmSelectViewEntFilterImpl, unknown_60, BL);
#endif
}
