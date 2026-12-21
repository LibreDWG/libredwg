// UNSTABLE
#define DWG_TYPE DWG_TYPE_FLIPGRIPENTITY
#include "tests_common.c"

// OdDbBlockGripEntity: the grip element and the default position flag.
void
api_process (dwg_object *obj)
{
  BITCODE_B default_position;
  BITCODE_H element;

  dwg_ent_flipgripentity *_obj = dwg_object_to_FLIPGRIPENTITY (obj);

  CHK_ENTITY_TYPE (_obj, FLIPGRIPENTITY, default_position, B);
  CHK_ENTITY_H (_obj, FLIPGRIPENTITY, element);
}
