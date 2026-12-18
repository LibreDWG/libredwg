#define DWG_TYPE DWG_TYPE_SECTIONLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL i;
  VIEWSYMBOL_fields;
  BITCODE_BS class_version;
  BITCODE_BL flags, unknown_54, num_section_points;
  Dwg_SECTIONLINE_vertex *section_points;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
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
  if (!dwg_dynapi_entity_value (_obj, "SECTIONLINE", "section_points",
                                &section_points, NULL))
    fail ("SECTIONLINE.section_points");
  for (i = 0; i < num_section_points; i++)
    {
      if (section_points[i].parent != _obj)
        fail ("section_points[%u].parent", i);
      if (section_points[i].flags > 1)
        fail ("section_points[%u].flags %u", i, section_points[i].flags);
      ok ("section_points[%u]: (%f, %f, %f) bulge %f, label_offset (%f, "
          "%f, %f)",
          i, section_points[i].position.x, section_points[i].position.y,
          section_points[i].position.z, section_points[i].bulge,
          section_points[i].label_offset.x, section_points[i].label_offset.y,
          section_points[i].label_offset.z);
    }
}
