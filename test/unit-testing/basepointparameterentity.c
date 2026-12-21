// UNSTABLE
#define DWG_TYPE DWG_TYPE_BASEPOINTPARAMETERENTITY
#include "tests_common.c"

// OdDbBlockElementEntity: only the parameter element.
void
api_process (dwg_object *obj)
{
  BITCODE_H element;

  dwg_ent_basepointparameterentity *_obj
      = dwg_object_to_BASEPOINTPARAMETERENTITY (obj);

  CHK_ENTITY_H (_obj, BASEPOINTPARAMETERENTITY, element);
}
