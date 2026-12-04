// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMGSETTINGSOBJ
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMGSETTINGSOBJ *_obj = dwg_object_to_AMGSETTINGSOBJ (obj);
  Dwg_AmgSettingsObjImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AmgSettingsObjImpl, settings_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmgSettingsObjImpl, unknown_138, B);
#endif
}
