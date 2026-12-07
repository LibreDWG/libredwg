// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPDETAILDEFINITION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL edge_type, boundary_type;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepdetaildefinition *_obj
      = dwg_object_to_VIEWREPDETAILDEFINITION (obj);

  CHK_ENTITY_TYPE (_obj, VIEWREPDETAILDEFINITION, edge_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPDETAILDEFINITION, boundary_type, BL);
#endif
}
