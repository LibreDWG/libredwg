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
  // the values of test-data/2018/navisworksmodel.dxf
  static const BITCODE_BD m0[16] = { 1.0, 0.0, 0.0, 10.5, 0.0, 1.0, 0.0, 20.25,
                                     0.0, 0.0, 1.0, -3.0, 0.0, 0.0, 0.0, 1.0 };

  dwg_ent_navisworksmodel *_obj = dwg_object_to_NAVISWORKSMODEL (obj);

  CHK_ENTITY_TYPE (_obj, NAVISWORKSMODEL, class_version, BS);
  CHK_ENTITY_MAX (_obj, NAVISWORKSMODEL, class_version, BS, 0);
  CHK_ENTITY_H (_obj, NAVISWORKSMODEL, definition);
  CHK_ENTITY_TYPE (_obj, NAVISWORKSMODEL, insertion_unit_scale_factor, BD);
  if (!dwg_dynapi_entity_value (_obj, "NAVISWORKSMODEL", "transformation",
                                &transformation, NULL)
      || !transformation)
    {
      fail ("NAVISWORKSMODEL.transformation");
      return;
    }
  for (i = 0; i < 16; i++)
    {
      ok ("NAVISWORKSMODEL.transformation[%d]: %f", i, transformation[i]);
    }
  if (obj->handle.value == 0xA0)
    {
      for (i = 0; i < 16; i++)
        if (transformation[i] != m0[i])
          fail ("NAVISWORKSMODEL.transformation[%d]: %f != %f", i,
                transformation[i], m0[i]);
      if (insertion_unit_scale_factor != 0.0254)
        fail ("NAVISWORKSMODEL.insertion_unit_scale_factor %f",
              insertion_unit_scale_factor);
      if (!definition || definition->absolute_ref != 0x30)
        fail ("NAVISWORKSMODEL.definition");
    }
}
