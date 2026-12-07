// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_LSCOMPOUNDCOMPONENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS component_version;
  BITCODE_BS component_type;
  BITCODE_T description;
  BITCODE_TF component_uid;
  BITCODE_BS class_version;
  BITCODE_BL num_components;
  BITCODE_BL i;
  Dwg_LSCOMPOUNDCOMPONENT_component *components;
  BITCODE_BD offset_to_component;
  BITCODE_H component;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_lscompoundcomponent *_obj = dwg_object_to_LSCOMPOUNDCOMPONENT (obj);

  CHK_ENTITY_TYPE (_obj, LSCOMPOUNDCOMPONENT, component_version, BS);
  CHK_ENTITY_TYPE (_obj, LSCOMPOUNDCOMPONENT, component_type, BS);
  CHK_ENTITY_UTF8TEXT (_obj, LSCOMPOUNDCOMPONENT, description);
  CHK_ENTITY_TYPE (_obj, LSCOMPOUNDCOMPONENT, component_uid, TF);
  CHK_ENTITY_TYPE (_obj, LSCOMPOUNDCOMPONENT, class_version, BS);
  CHK_ENTITY_TYPE (_obj, LSCOMPOUNDCOMPONENT, num_components, BL);
  if (!dwg_dynapi_entity_value (_obj, "LSCOMPOUNDCOMPONENT", "components",
                                &components, NULL))
    fail ("LSCOMPOUNDCOMPONENT.components");
  else
    for (i = 0; i < num_components; i++)
      {
        ok ("LSCOMPOUNDCOMPONENT.components[%d]", i);
        CHK_SUBCLASS_TYPE (components[i], LSCOMPOUNDCOMPONENT_component,
                           offset_to_component, BD);
        CHK_SUBCLASS_H (components[i], LSCOMPOUNDCOMPONENT_component,
                        component);
      }
#endif
}
