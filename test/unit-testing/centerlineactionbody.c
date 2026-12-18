#define DWG_TYPE DWG_TYPE_CENTERLINEACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL aab_version;
  BITCODE_BS class_version;
  Dwg_Object *action;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_centerlineactionbody *_obj
      = dwg_object_to_CENTERLINEACTIONBODY (obj);

  // ASSOCACTIONBODY: 1 before r2013, 2 since
  CHK_ENTITY_TYPE (_obj, CENTERLINEACTIONBODY, aab_version, BL);
  if (aab_version != (dwg_version >= R_2013b ? 2U : 1U))
    fail ("CENTERLINEACTIONBODY.aab_version %u", aab_version);
  // the params of the body before r2013, of the action since
  if (dwg_version < R_2013b)
    {
      Dwg_ASSOCPARAMBASEDACTIONBODY *pab = &_obj->pab;
      ok ("CENTERLINEACTIONBODY.pab.num_values: %u", pab->num_values);
      for (unsigned i = 0; i < pab->num_values; i++)
        if (!pab->values[i].name)
          fail ("CENTERLINEACTIONBODY.pab.values[%u].name", i);
    }
  CHK_ENTITY_TYPE (_obj, CENTERLINEACTIONBODY, class_version, BS);
  if (class_version != 0)
    fail ("CENTERLINEACTIONBODY.class_version %u != 0", class_version);
  // owned by its action
  action = dwg_ref_object (obj->parent, obj->tio.object->ownerhandle);
  if (!action || action->fixedtype != DWG_TYPE_ASSOCACTION)
    fail ("CENTERLINEACTIONBODY owner is no ASSOCACTION");
  else if (!action->tio.object->tio.ASSOCACTION->actionbody
           || action->tio.object->tio.ASSOCACTION->actionbody->absolute_ref
                  != obj->handle.value)
    fail ("CENTERLINEACTIONBODY is not the actionbody of its owner");
  else
    ok ("CENTERLINEACTIONBODY owned by its ASSOCACTION");
}
