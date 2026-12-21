// UNSTABLE
#define DWG_TYPE DWG_TYPE_VISIBILITYPARAMETERENTITY
#include "tests_common.c"

// OdDbBlockElementEntity: only the parameter element.
void
api_process (dwg_object *obj)
{
  BITCODE_H element;

  dwg_ent_visibilityparameterentity *_obj
      = dwg_object_to_VISIBILITYPARAMETERENTITY (obj);

  CHK_ENTITY_H (_obj, VISIBILITYPARAMETERENTITY, element);
}
