// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPSOURCEMGR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_B has_model_space_source;
  BITCODE_H model_space_source_id;
  BITCODE_BL num_inventor_source_ids;
  BITCODE_H *inventor_source_ids;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepsourcemgr *_obj = dwg_object_to_VIEWREPSOURCEMGR (obj);

  CHK_ENTITY_TYPE (_obj, VIEWREPSOURCEMGR, has_model_space_source, B);
  CHK_ENTITY_H (_obj, VIEWREPSOURCEMGR, model_space_source_id);
  CHK_ENTITY_TYPE (_obj, VIEWREPSOURCEMGR, num_inventor_source_ids, BL);
  CHK_ENTITY_HV (_obj, VIEWREPSOURCEMGR, inventor_source_ids,
                 num_inventor_source_ids);
#endif
}
