// UNSTABLE
#define DWG_TYPE DWG_TYPE_LINEARGRIPENTITY
#include "tests_common.c"

// OdDbBlockGripEntity: the grip element and the default position flag.
void
api_process (dwg_object *obj)
{
  BITCODE_B default_position;
  BITCODE_H element;

  dwg_ent_lineargripentity *_obj = dwg_object_to_LINEARGRIPENTITY (obj);

  CHK_ENTITY_TYPE (_obj, LINEARGRIPENTITY, default_position, B);
  CHK_ENTITY_H (_obj, LINEARGRIPENTITY, element);
}
