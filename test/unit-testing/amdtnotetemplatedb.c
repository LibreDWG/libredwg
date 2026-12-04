// DEBUGGING
#define DWG_TYPE DWG_TYPE_AMDTNOTETEMPLATEDB
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AMDTNOTETEMPLATEDB *_obj = dwg_object_to_AMDTNOTETEMPLATEDB (obj);
  Dwg_AmdtNoteTemplateDBImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AmdtNoteTemplateDBImpl, class_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AmdtNoteTemplateDBImpl, is_default, B);
#endif
}
