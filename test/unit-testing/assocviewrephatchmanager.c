// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWREPHATCHMANAGER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONPARAM_fields;
  ASSOCCOMPOUNDACTIONPARAM_fields;
  BITCODE_BS class_version;
  BITCODE_BL i, num_view_rep_hatches;
  BITCODE_H *hatches;
  Dwg_ASSOCVIEWREPHATCHMANAGER_hatch *view_rep_hatches;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocviewrephatchmanager *_obj
      = dwg_object_to_ASSOCVIEWREPHATCHMANAGER (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHMANAGER, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHMANAGER, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCVIEWREPHATCHMANAGER, name);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHMANAGER, acap_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHMANAGER, bs1, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHMANAGER, num_params, BL);
  CHK_ENTITY_HV (_obj, ASSOCVIEWREPHATCHMANAGER, params, num_params);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHMANAGER, class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPHATCHMANAGER, num_view_rep_hatches, BL);
  if (!dwg_dynapi_entity_value (_obj, "ASSOCVIEWREPHATCHMANAGER",
                                "view_rep_hatches", &view_rep_hatches, NULL))
    fail ("ASSOCVIEWREPHATCHMANAGER.view_rep_hatches");
  else
    for (i = 0; i < num_view_rep_hatches; i++)
      {
        CHK_SUBCLASS_TYPE (view_rep_hatches[i], ASSOCVIEWREPHATCHMANAGER_hatch,
                           key, BLL);
        CHK_SUBCLASS_TYPE (view_rep_hatches[i], ASSOCVIEWREPHATCHMANAGER_hatch,
                           id, BLL);
        CHK_SUBCLASS_TYPE (view_rep_hatches[i], ASSOCVIEWREPHATCHMANAGER_hatch,
                           num_hatches, BL);
        CHK_SUBCLASS_HV (view_rep_hatches[i], ASSOCVIEWREPHATCHMANAGER_hatch,
                         hatches, view_rep_hatches[i].num_hatches);
      }

#endif
}
