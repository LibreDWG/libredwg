#define DWG_TYPE DWG_TYPE_ASSOCMLEADERACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCANNOTATIONACTIONBODY_fields;
  Dwg_ASSOCPARAMBASEDACTIONBODY pab;
  BITCODE_H *deps;
  BITCODE_BL class_version;
  BITCODE_BL num_actions;
  Dwg_ASSOCACTIONBODY_action *actions;
  // test-data/2018/assocmleaderactionbody.dwg
  const BITCODE_BL depids[] = { 7, 9 };
  const unsigned long deps_ref[] = { 0x393, 0x396 };

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assocmleaderactionbody *_obj
      = dwg_object_to_ASSOCMLEADERACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCMLEADERACTIONBODY, aab_version, BS);
  CHK_ENTITY_MAX (_obj, ASSOCMLEADERACTIONBODY, aab_version, BS, 2);
  if (dwg_version <= R_2010)
    {
      CHK_ASSOCPARAMBASEDACTIONBODY (ASSOCMLEADERACTIONBODY);
    }
  else
    {
      CHK_ENTITY_TYPE (_obj, ASSOCMLEADERACTIONBODY, aaab_version, BS);
      CHK_ENTITY_H (_obj, ASSOCMLEADERACTIONBODY, assoc_dep);
    }
  CHK_ENTITY_TYPE (_obj, ASSOCMLEADERACTIONBODY, class_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCMLEADERACTIONBODY, num_actions, BL);
  if (num_actions != 2)
    fail ("ASSOCMLEADERACTIONBODY.num_actions %u != 2", (unsigned)num_actions);
  if (!dwg_dynapi_entity_value (_obj, "ASSOCMLEADERACTIONBODY", "actions",
                                &actions, NULL))
    fail ("ASSOCMLEADERACTIONBODY.actions");
  for (unsigned i = 0; i < num_actions; i++)
    {
      CHK_SUBCLASS_TYPE (actions[i], ASSOCACTIONBODY_action, depid, BL);
      CHK_SUBCLASS_H (actions[i], ASSOCACTIONBODY_action, dep);
      if (i < 2
          && (actions[i].depid != depids[i] || !actions[i].dep
              || actions[i].dep->absolute_ref != deps_ref[i]))
        fail ("ASSOCMLEADERACTIONBODY.actions[%u]", i);
    }
}
