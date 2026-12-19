#define DWG_TYPE DWG_TYPE_ASSOCROTATEDDIMACTIONBODY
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
  dwg_obj_assocrotateddimactionbody *_obj
      = dwg_object_to_ASSOCROTATEDDIMACTIONBODY (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCROTATEDDIMACTIONBODY, aab_version, BS);
  CHK_ENTITY_MAX (_obj, ASSOCROTATEDDIMACTIONBODY, aab_version, BS, 2);
  if (dwg_version <= R_2010)
    {
      CHK_ASSOCPARAMBASEDACTIONBODY (ASSOCROTATEDDIMACTIONBODY);
    }
  else
    {
      CHK_ENTITY_TYPE (_obj, ASSOCROTATEDDIMACTIONBODY, aaab_version, BS);
      if (aaab_version != 0)
        fail ("ASSOCROTATEDDIMACTIONBODY.aaab_version %u != 0",
              (unsigned)aaab_version);
      CHK_ENTITY_H (_obj, ASSOCROTATEDDIMACTIONBODY, assoc_dep);
    }
  CHK_ENTITY_TYPE (_obj, ASSOCROTATEDDIMACTIONBODY, class_version, BL);
  if (class_version != 0)
    fail ("ASSOCROTATEDDIMACTIONBODY.class_version %u != 0",
          (unsigned)class_version);
  CHK_ENTITY_H (_obj, ASSOCROTATEDDIMACTIONBODY, read_node);
  CHK_ENTITY_H (_obj, ASSOCROTATEDDIMACTIONBODY, dimension_node);
  // test-data/2018/assocrotateddimactionbody.dwg
  if (!read_node || read_node->absolute_ref != 0x396)
    fail ("ASSOCROTATEDDIMACTIONBODY.read_node != 396");
  if (!dimension_node || dimension_node->absolute_ref != 0x393)
    fail ("ASSOCROTATEDDIMACTIONBODY.dimension_node != 393");
}
