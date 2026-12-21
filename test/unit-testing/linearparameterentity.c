// UNSTABLE
#define DWG_TYPE DWG_TYPE_LINEARPARAMETERENTITY
#include "tests_common.c"

// OdDbBlockElementEntity: only the parameter element.
void
api_process (dwg_object *obj)
{
  BITCODE_H element;

  dwg_ent_linearparameterentity *_obj
      = dwg_object_to_LINEARPARAMETERENTITY (obj);

  CHK_ENTITY_H (_obj, LINEARPARAMETERENTITY, element);
}
