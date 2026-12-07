// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPINVENTORSOURCE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_T text_18, presentation_view, positional_name, lod,
      weldment_instance, member_name;
  BITCODE_BL inventor_source_flags;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepinventorsource *_obj
      = dwg_object_to_VIEWREPINVENTORSOURCE (obj);

  CHK_ENTITY_UTF8TEXT (_obj, VIEWREPINVENTORSOURCE, text_18);
  CHK_ENTITY_UTF8TEXT (_obj, VIEWREPINVENTORSOURCE, presentation_view);
  CHK_ENTITY_UTF8TEXT (_obj, VIEWREPINVENTORSOURCE, positional_name);
  CHK_ENTITY_UTF8TEXT (_obj, VIEWREPINVENTORSOURCE, lod);
  CHK_ENTITY_UTF8TEXT (_obj, VIEWREPINVENTORSOURCE, weldment_instance);
  CHK_ENTITY_UTF8TEXT (_obj, VIEWREPINVENTORSOURCE, member_name);
  CHK_ENTITY_TYPE (_obj, VIEWREPINVENTORSOURCE, inventor_source_flags, BL);
#endif
}
