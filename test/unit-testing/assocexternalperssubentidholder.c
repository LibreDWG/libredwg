// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCEXTERNALPERSSUBENTIDHOLDER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_BL i;
  BITCODE_H manager;
  BITCODE_BL revision_guid_data1;
  BITCODE_BS revision_guid_data2, revision_guid_data3;
  BITCODE_B has_transform;
  BITCODE_BD *transform;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_ent_assocexternalperssubentidholder *_obj
      = dwg_object_to_ASSOCEXTERNALPERSSUBENTIDHOLDER (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCEXTERNALPERSSUBENTIDHOLDER, class_version, BS);
  CHK_ENTITY_H (_obj, ASSOCEXTERNALPERSSUBENTIDHOLDER, manager);
  CHK_ENTITY_TYPE (_obj, ASSOCEXTERNALPERSSUBENTIDHOLDER, revision_guid_data1,
                   BL);
  CHK_ENTITY_TYPE (_obj, ASSOCEXTERNALPERSSUBENTIDHOLDER, revision_guid_data2,
                   BS);
  CHK_ENTITY_TYPE (_obj, ASSOCEXTERNALPERSSUBENTIDHOLDER, revision_guid_data3,
                   BS);
  CHK_ENTITY_TYPE (_obj, ASSOCEXTERNALPERSSUBENTIDHOLDER, has_transform, B);
  if (has_transform)
    {
      CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCEXTERNALPERSSUBENTIDHOLDER, transform,
                              16, BD);
    }
#endif
}
