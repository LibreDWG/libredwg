// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_H ref;
  BITCODE_BLL id;
  BITCODE_BL revision_guid_data1;
  BITCODE_BS revision_guid_data2, revision_guid_data3;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_ent_assocviewrepprovisionalperssubentidmanager *_obj
      = dwg_object_to_ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER,
                   class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER, ref);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER, id, BLL);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER,
                   revision_guid_data1, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER,
                   revision_guid_data2, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER,
                   revision_guid_data3, BS);
#endif
}
