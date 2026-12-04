// DEBUGGING
#define DWG_TYPE DWG_TYPE_AC_AM_2D_XREF_MGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AC_AM_2D_XREF_MGR *_obj = dwg_object_to_AC_AM_2D_XREF_MGR (obj);
  Dwg_AcAmXrefMgr2dImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmXrefMgr2dImpl, num_links, BL);
#endif
}
