// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWREPACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONBODY_fields;
  ASSOCPARAMBASEDACTIONBODY_fields;
  BITCODE_H *deps;
  BITCODE_BS class_version;
  BITCODE_H view_rep_id;
  BITCODE_BL alignment_type;
  BITCODE_BL flags;
  BITCODE_BD alignment_angle;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocviewrepactionbody *_obj
      = dwg_object_to_ASSOCVIEWREPACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPACTIONBODY, aab_version, BL);
  CHK_ASSOCPARAMBASEDACTIONBODY (ASSOCVIEWREPACTIONBODY);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPACTIONBODY, class_version, BS);
  CHK_ENTITY_MAX (_obj, ASSOCVIEWREPACTIONBODY, class_version, BS, 1);
  CHK_ENTITY_H (_obj, ASSOCVIEWREPACTIONBODY, view_rep_id);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPACTIONBODY, alignment_type, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPACTIONBODY, flags, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPACTIONBODY, alignment_angle, BD);

#endif
}
