// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPSECTIONDEFINITION
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL unknown_18, participation, constrain_to;
  BITCODE_BD depth;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepsectiondefinition *_obj
      = dwg_object_to_VIEWREPSECTIONDEFINITION (obj);

  CHK_ENTITY_TYPE (_obj, VIEWREPSECTIONDEFINITION, unknown_18, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPSECTIONDEFINITION, depth, BD);
  CHK_ENTITY_TYPE (_obj, VIEWREPSECTIONDEFINITION, participation, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPSECTIONDEFINITION, constrain_to, BL);
#endif
}
