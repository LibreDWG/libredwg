#define DWG_TYPE DWG_TYPE_CURVEPATH
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_BL class_version;
  BITCODE_H entity;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_curvepath *_obj = dwg_object_to_CURVEPATH (obj);

  CHK_ENTITY_TYPE (_obj, CURVEPATH, class_version, BL);
  if (class_version != 1)
    fail ("CURVEPATH.class_version %u != 1", class_version);
  CHK_ENTITY_H (_obj, CURVEPATH, entity);
  // a hard pointer to the curve
  if (entity && entity->absolute_ref)
    {
      Dwg_Object *o = dwg_ref_object (obj->parent, entity);
      if (entity->handleref.code != 5)
        fail ("CURVEPATH.entity code %u != 5", entity->handleref.code);
      if (!o || o->supertype != DWG_SUPERTYPE_ENTITY)
        fail ("CURVEPATH.entity is no entity");
      else
        ok ("CURVEPATH.entity is a %s", o->name);
    }
}
