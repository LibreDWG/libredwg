// unstable
#define DWG_TYPE DWG_TYPE_ACRFATTGENMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  Dwg_Object_ACRFATTGENMGR *_obj = dwg_object_to_ACRFATTGENMGR (obj);
  Dwg_AcRfAttGeneralMgrImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcMeObjectImpl, flags, RC);
}
