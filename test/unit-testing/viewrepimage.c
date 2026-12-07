// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPIMAGE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_H ref;
  dwg_point_3d center_point;
  BITCODE_BD width, height;
  BITCODE_BL image_size1, image_size2;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_ent_viewrepimage *_obj = dwg_object_to_VIEWREPIMAGE (obj);

  CHK_ENTITY_TYPE (_obj, VIEWREPIMAGE, class_version, BS);
  CHK_ENTITY_H (_obj, VIEWREPIMAGE, ref);
  CHK_ENTITY_3RD (_obj, VIEWREPIMAGE, center_point);
  CHK_ENTITY_TYPE (_obj, VIEWREPIMAGE, width, BD);
  CHK_ENTITY_TYPE (_obj, VIEWREPIMAGE, height, BD);
  CHK_ENTITY_TYPE (_obj, VIEWREPIMAGE, image_size1, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPIMAGE, image_size2, BL);
#endif
}
