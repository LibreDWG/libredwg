// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_SYMODELSPACEVIEWSELSET
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_BL num_selected_obj_ids;
  BITCODE_H *selected_obj_ids;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_symodelspaceviewselset *_obj
      = dwg_object_to_SYMODELSPACEVIEWSELSET (obj);

  CHK_ENTITY_TYPE (_obj, SYMODELSPACEVIEWSELSET, class_version, BS);
  CHK_ENTITY_TYPE (_obj, SYMODELSPACEVIEWSELSET, num_selected_obj_ids, BL);
  CHK_ENTITY_HV (_obj, SYMODELSPACEVIEWSELSET, selected_obj_ids,
                 num_selected_obj_ids);
#endif
}
