#define DWG_TYPE DWG_TYPE_ASSOCARRAYMODIFYACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCARRAYACTIONBODY_fields;
  BITCODE_H *deps;
  BITCODE_BL class_version;
  BITCODE_BL num_items;
  Dwg_ARRAYITEMLOCATOR *items;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocarraymodifyactionbody *_obj
      = dwg_object_to_ASSOCARRAYMODIFYACTIONBODY (obj);
  bool good = 1;

  // ASSOCACTIONBODY:
  CHK_ENTITY_TYPE (_obj, ASSOCARRAYMODIFYACTIONBODY, aab_version, BL);
  CHK_ASSOCPARAMBASEDACTIONBODY (ASSOCARRAYMODIFYACTIONBODY);

  CHK_ENTITY_TYPE (_obj, ASSOCARRAYMODIFYACTIONBODY, aaab_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCARRAYMODIFYACTIONBODY, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCARRAYMODIFYACTIONBODY, paramblock);
  if (!dwg_dynapi_entity_value (_obj, "ASSOCARRAYMODIFYACTIONBODY",
                                "transmatrix", &transmatrix, NULL))
    fail ("ASSOCARRAYMODIFYACTIONBODY.transmatrix");
  // a DXF without the array body has none
  for (unsigned i = 0; transmatrix && i < 16; i += 4)
    {
      for (unsigned j = i; j < i + 4; j++)
        { /* catches nan */
          if (transmatrix[j] != _obj->transmatrix[j])
            good = 0;
        }
      if (good)
        ok ("ASSOCARRAYMODIFYACTIONBODY.transmatrix[%d]: (%f, %f, %f, %f)", i,
            transmatrix[i], transmatrix[i + 1], transmatrix[i + 2],
            transmatrix[i + 3]);
      else
        fail ("ASSOCARRAYMODIFYACTIONBODY.transmatrix[%d]: (%f, %f, %f, %f)",
              i, transmatrix[i], transmatrix[i + 1], transmatrix[i + 2],
              transmatrix[i + 3]);
    }

  CHK_ENTITY_TYPE (_obj, ASSOCARRAYMODIFYACTIONBODY, class_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCARRAYMODIFYACTIONBODY, num_items, BL);
  if (!dwg_dynapi_entity_value (_obj, "ASSOCARRAYMODIFYACTIONBODY", "items",
                                &items, NULL))
    fail ("ASSOCARRAYMODIFYACTIONBODY.items");
  for (unsigned i = 0; i < num_items; i++)
    {
      ok ("ASSOCARRAYMODIFYACTIONBODY.items[%u].itemloc: (" FORMAT_BL
          ", " FORMAT_BL ", " FORMAT_BL ")",
          i, items[i].itemloc[0], items[i].itemloc[1], items[i].itemloc[2]);
    }
#endif
}
