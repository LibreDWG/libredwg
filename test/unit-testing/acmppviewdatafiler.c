// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMPPVIEWDATAFILER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACMPPVIEWDATAFILER *_obj = dwg_object_to_ACMPPVIEWDATAFILER (obj);
  Dwg_AcmPPViewDataFilerImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcmPPViewDataFilerImpl, filer_version, BS);
#endif
}
