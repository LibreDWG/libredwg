// UNSTABLE
#define DWG_TYPE DWG_TYPE_XYPARAMETERENTITY
#include "tests_common.c"

// OdDbBlockElementEntity: only the parameter element.
void
api_process (dwg_object *obj)
{
  BITCODE_H element;

  dwg_ent_xyparameterentity *_obj = dwg_object_to_XYPARAMETERENTITY (obj);

  CHK_ENTITY_H (_obj, XYPARAMETERENTITY, element);
}
