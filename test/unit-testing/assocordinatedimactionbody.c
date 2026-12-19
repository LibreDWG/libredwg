#define DWG_TYPE DWG_TYPE_ASSOCORDINATEDIMACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCANNOTATIONACTIONBODY_fields;
  Dwg_ASSOCPARAMBASEDACTIONBODY pab;
  BITCODE_H *deps;
  BITCODE_BL class_version;
  BITCODE_H dimension_node;
  BITCODE_H read_node;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assocordinatedimactionbody *_obj
      = dwg_object_to_ASSOCORDINATEDIMACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCORDINATEDIMACTIONBODY, aab_version, BS);
  CHK_ENTITY_MAX (_obj, ASSOCORDINATEDIMACTIONBODY, aab_version, BS, 2);
  if (dwg_version <= R_2010)
    {
      CHK_ASSOCPARAMBASEDACTIONBODY (ASSOCORDINATEDIMACTIONBODY);
    }
  else
    {
      CHK_ENTITY_TYPE (_obj, ASSOCORDINATEDIMACTIONBODY, aaab_version, BS);
      if (aaab_version != 0)
        fail ("ASSOCORDINATEDIMACTIONBODY.aaab_version %u != 0",
              (unsigned)aaab_version);
      CHK_ENTITY_H (_obj, ASSOCORDINATEDIMACTIONBODY, assoc_dep);
    }
  CHK_ENTITY_TYPE (_obj, ASSOCORDINATEDIMACTIONBODY, class_version, BL);
  if (class_version != 0)
    fail ("ASSOCORDINATEDIMACTIONBODY.class_version %u != 0",
          (unsigned)class_version);
  CHK_ENTITY_H (_obj, ASSOCORDINATEDIMACTIONBODY, read_node);
  CHK_ENTITY_H (_obj, ASSOCORDINATEDIMACTIONBODY, dimension_node);
  // test-data/2018/assocordinatedimactionbody.dwg
  if (!read_node || read_node->absolute_ref != 0x396)
    fail ("ASSOCORDINATEDIMACTIONBODY.read_node != 396");
  if (!dimension_node || dimension_node->absolute_ref != 0x393)
    fail ("ASSOCORDINATEDIMACTIONBODY.dimension_node != 393");
}
