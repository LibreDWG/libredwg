// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_SECTIONLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  VIEWSYMBOL_fields;
  BITCODE_BS class_version;
  BITCODE_BL flags, unknown_54, num_section_points;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_ent_sectionline *_obj = dwg_object_to_SECTIONLINE (obj);

  CHK_ENTITY_TYPE (_obj, SECTIONLINE, vs_class_version, BS);
  CHK_ENTITY_H (_obj, SECTIONLINE, symbol_style_id);
  CHK_ENTITY_TYPE (_obj, SECTIONLINE, scale, BD);
  CHK_ENTITY_H (_obj, SECTIONLINE, owning_view_rep);
  CHK_ENTITY_TYPE (_obj, SECTIONLINE, sketch_tag, BS);
  CHK_ENTITY_TYPE (_obj, SECTIONLINE, class_version, BS);
  CHK_ENTITY_TYPE (_obj, SECTIONLINE, flags, BL);
  CHK_ENTITY_TYPE (_obj, SECTIONLINE, unknown_54, BL);
  CHK_ENTITY_TYPE (_obj, SECTIONLINE, num_section_points, BL);
#endif
}
