// DEBUGGING
#define DWG_TYPE DWG_TYPE_NAVISWORKSMODEL
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, i;
  BITCODE_BS class_version;
  BITCODE_H definition;
  BITCODE_BD *transformation;
  BITCODE_BD insertion_unit_scale_factor;

  dwg_ent_navisworksmodel *_obj = dwg_object_to_NAVISWORKSMODEL (obj);

#ifdef DEBUG_CLASSES
  CHK_ENTITY_TYPE (_obj, NAVISWORKSMODEL, class_version, BS);
  CHK_ENTITY_H (_obj, NAVISWORKSMODEL, definition);
  if (!dwg_dynapi_entity_value (_obj, "NAVISWORKSMODEL", "transformation",
                                &transformation, NULL))
    fail ("NAVISWORKSMODEL.transformation");
  for (i = 0; i < 16; i++)
    {
      ok ("NAVISWORKSMODEL.transformation[%u]: %f", i, transformation[i]);
    }
  CHK_ENTITY_TYPE (_obj, NAVISWORKSMODEL, insertion_unit_scale_factor, BD);
#endif
}
