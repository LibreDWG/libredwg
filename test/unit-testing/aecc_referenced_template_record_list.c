// DEBUGGING
#define DWG_TYPE DWG_TYPE_AECC_REFERENCED_TEMPLATE_RECORD_LIST
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AECC_REFERENCED_TEMPLATE_RECORD_LIST *_obj
      = dwg_object_to_AECC_REFERENCED_TEMPLATE_RECORD_LIST (obj);
  Dwg_AECCDbReferencedTemplateRecordList *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE ((*aec), AECCDbReferencedTemplateRecordList, c3d_version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECCDbReferencedTemplateRecordList, c3d_version,
                    BS, 0x4be);
#endif
}
