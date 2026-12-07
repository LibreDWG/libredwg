// unstable, no coverage
#define DWG_TYPE DWG_TYPE_ASSOCINVENTORPERSSUBENTIDMANAGER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_H view_rep_id;
  BITCODE_BLL body_id;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_associnventorperssubentidmanager *_obj
      = dwg_object_to_ASSOCINVENTORPERSSUBENTIDMANAGER (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCINVENTORPERSSUBENTIDMANAGER, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCINVENTORPERSSUBENTIDMANAGER, view_rep_id);
  CHK_ENTITY_TYPE (_obj, ASSOCINVENTORPERSSUBENTIDMANAGER, body_id, BLL);
}
