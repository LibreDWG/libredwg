// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIDOBJECTTONOTIFY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  BITCODE_BL i;
  BITCODE_BL num_objects;
  Dwg_ACIDOBJECTTONOTIFY_object *objects;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
  Dwg_Object_ACIDOBJECTTONOTIFY *_obj = dwg_object_to_ACIDOBJECTTONOTIFY (obj);

  CHK_ENTITY_TYPE (_obj, ACIDOBJECTTONOTIFY, num_objects, BL);
  if (!dwg_dynapi_entity_value (_obj, "ACIDOBJECTTONOTIFY", "objects",
                                &objects, NULL))
    fail ("ACIDOBJECTTONOTIFY.objects");
  else if (num_objects && !objects)
    fail ("ACIDOBJECTTONOTIFY.objects");
  else
    for (i = 0; i < num_objects; i++)
      {
        CHK_SUBCLASS_H (objects[i], ACIDOBJECTTONOTIFY_object, object);
        CHK_SUBCLASS_TYPE (objects[i], ACIDOBJECTTONOTIFY_object, status, BL);
      }
#endif
}
