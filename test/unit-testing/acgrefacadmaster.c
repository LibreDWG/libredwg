// unstable
#define DWG_TYPE DWG_TYPE_ACGREFACADMASTER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  Dwg_Object_ACGREFACADMASTER *_obj = dwg_object_to_ACGREFACADMASTER (obj);
  Dwg_AcGrefacadMasterImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, major, RC);
  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, minor, RC);
  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, release, RC);
  CHK_SUBCLASS_TYPE (aec->version, AcMeVersionImpl, build, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, class_version, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_20, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_21, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_22, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_23, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_24, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_25, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_26, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_27, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcGrefacadMasterImpl, unknown_28, RC);
}
