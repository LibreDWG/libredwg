// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_REDIRECTIONSSTREAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_T text;
  BITCODE_B flag;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_redirectionsstream *_obj = dwg_object_to_REDIRECTIONSSTREAM (obj);

  CHK_ENTITY_TYPE (_obj, REDIRECTIONSSTREAM, class_version, BS);
  CHK_ENTITY_UTF8TEXT (_obj, REDIRECTIONSSTREAM, text);
  CHK_ENTITY_TYPE (_obj, REDIRECTIONSSTREAM, flag, B);

#endif
}
