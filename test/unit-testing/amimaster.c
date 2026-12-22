// unstable
#define DWG_TYPE DWG_TYPE_AMIMASTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  Dwg_Object_AMIMASTER *_obj = dwg_object_to_AMIMASTER (obj);
  Dwg_AmiMasterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, major, RC);
  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, minor, RC);
  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, release, RC);
  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, build, BS);
}
