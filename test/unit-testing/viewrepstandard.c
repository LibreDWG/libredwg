// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPSTANDARD
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL dpi_resolution_type, projection_type,
      section_thread_end_display_type, circular_thread_edge_display_type,
      preview_display_type, synergy_version;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepstandard *_obj = dwg_object_to_VIEWREPSTANDARD (obj);

  CHK_ENTITY_TYPE (_obj, VIEWREPSTANDARD, dpi_resolution_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPSTANDARD, projection_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPSTANDARD, section_thread_end_display_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPSTANDARD, circular_thread_edge_display_type,
                   BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPSTANDARD, preview_display_type, BL);
  CHK_ENTITY_TYPE (_obj, VIEWREPSTANDARD, synergy_version, BL);
#endif
}
