// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACMFCFRAME
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACMFCFRAME *_obj = dwg_object_to_ACMFCFRAME (obj);
  Dwg_AcmFCF *aec = &_obj->am;

#endif
}
