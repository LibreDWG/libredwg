// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;
  BITCODE_BL i;
  BITCODE_BL num_sources, current_source_id;
  BITCODE_H projection_provider;
  BITCODE_BL revision_guid_data1;
  BITCODE_BS revision_guid_data2, revision_guid_data3;
  BITCODE_B has_transform3d, has_transform;
  BITCODE_BD *transform3d, *transform;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_ent_assocprojectedentityperssubentidholder *_obj
      = dwg_object_to_ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER, class_version,
                   BS);
  CHK_ENTITY_MAX (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER, class_version,
                  BS, 1);
  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER, num_sources,
                   BL);
  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                   current_source_id, BL);
  CHK_ENTITY_H (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                projection_provider);
  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                   revision_guid_data1, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                   revision_guid_data2, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                   revision_guid_data3, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                   has_transform3d, B);
  if (has_transform3d)
    {
      CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                              transform3d, 16, BD);
    }
  CHK_ENTITY_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER, has_transform,
                   B);
  if (has_transform)
    {
      CHK_ENTITY_VECTOR_TYPE (_obj, ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER,
                              transform, 16, BD);
    }
#endif
}
