// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_DRAWINGVIEW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  dwg_point_2d min_point, max_point, scaled_direction, insertion_point;
  BITCODE_H viewport_id, scale_id;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_ent_drawingview *_obj = dwg_object_to_DRAWINGVIEW (obj);

  CHK_ENTITY_TYPE (_obj, DRAWINGVIEW, class_version, BS);
  CHK_ENTITY_MAX (_obj, DRAWINGVIEW, class_version, BS, 1);
  CHK_ENTITY_2RD (_obj, DRAWINGVIEW, min_point);
  CHK_ENTITY_2RD (_obj, DRAWINGVIEW, max_point);
  CHK_ENTITY_H (_obj, DRAWINGVIEW, viewport_id);
  CHK_ENTITY_2RD (_obj, DRAWINGVIEW, scaled_direction);
  CHK_ENTITY_2RD (_obj, DRAWINGVIEW, insertion_point);
  CHK_ENTITY_H (_obj, DRAWINGVIEW, scale_id);
#endif
}
