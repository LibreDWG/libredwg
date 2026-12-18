#define DWG_TYPE DWG_TYPE_MOTIONPATH
#include "tests_common.c"

// the paths are hard pointers to a CURVEPATH or POINTPATH
static void
check_path (Dwg_Data *dwg, const char *name, BITCODE_H path)
{
  Dwg_Object *o;
  if (!path || !path->absolute_ref)
    return;
  if (path->handleref.code != 5)
    fail ("MOTIONPATH.%s code %u != 5", name, path->handleref.code);
  o = dwg_ref_object (dwg, path);
  if (!o)
    fail ("MOTIONPATH.%s not found", name);
  else if (o->fixedtype != DWG_TYPE_CURVEPATH
           && o->fixedtype != DWG_TYPE_POINTPATH)
    fail ("MOTIONPATH.%s is a %s", name, o->name);
  else
    ok ("MOTIONPATH.%s is a %s", name, o->name);
}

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
  dwg_obj_motionpath *_obj = dwg_object_to_MOTIONPATH (obj);

  CHK_ENTITY_TYPE (_obj, MOTIONPATH, class_version, BL);
  if (class_version != 1)
    fail ("MOTIONPATH.class_version %u != 1", class_version);
  CHK_ENTITY_H (_obj, MOTIONPATH, camera_path);
  CHK_ENTITY_H (_obj, MOTIONPATH, target_path);
  CHK_ENTITY_H (_obj, MOTIONPATH, view_table_record);
  CHK_ENTITY_TYPE (_obj, MOTIONPATH, frames, BL);
  CHK_ENTITY_TYPE (_obj, MOTIONPATH, frame_rate, BL);
  CHK_ENTITY_TYPE (_obj, MOTIONPATH, corner_decel, B);
  check_path (obj->parent, "camera_path", camera_path);
  check_path (obj->parent, "target_path", target_path);
}
