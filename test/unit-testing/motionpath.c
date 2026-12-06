// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_MOTIONPATH
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_BL class_version;
  BITCODE_H camera_path;
  BITCODE_H target_path;
  BITCODE_H view_table_record;
  BITCODE_BL frames;
  BITCODE_BL frame_rate;
  BITCODE_B corner_decel;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_motionpath *_obj = dwg_object_to_MOTIONPATH (obj);

  CHK_ENTITY_TYPE (_obj, MOTIONPATH, class_version, BL);
  CHK_ENTITY_MAX (_obj, MOTIONPATH, class_version, BL, 3);
  CHK_ENTITY_H (_obj, MOTIONPATH, camera_path);
  CHK_ENTITY_H (_obj, MOTIONPATH, target_path);
  CHK_ENTITY_H (_obj, MOTIONPATH, view_table_record);
  CHK_ENTITY_TYPE (_obj, MOTIONPATH, frames, BL);
  CHK_ENTITY_TYPE (_obj, MOTIONPATH, frame_rate, BL);
  CHK_ENTITY_TYPE (_obj, MOTIONPATH, corner_decel, B);
#endif
}
