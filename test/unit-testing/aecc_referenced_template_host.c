// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_REFERENCED_TEMPLATE_HOST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_REFERENCED_TEMPLATE_HOST *_obj
      = dwg_object_to_AECC_REFERENCED_TEMPLATE_HOST (obj);
  Dwg_AECCDbReferencedTemplateHost *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedTemplateHost, c3d_version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbReferencedTemplateHost, c3d_version, BS,
                    0x4be);
#endif
}
