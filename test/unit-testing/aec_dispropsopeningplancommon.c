// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPROPSOPENINGPLANCOMMON
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPROPSOPENINGPLANCOMMON *_obj
      = dwg_object_to_AEC_DISPROPSOPENINGPLANCOMMON (obj);
  Dwg_AECDbDispPropsOpeningPlanCommon *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbObject, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDictRecord, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsOpeningBase, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispPropsOpeningBase, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsOpeningBase,
                     is_container_cut_plane_used, RC);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsOpening, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsOpening, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningPlanCommon, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsOpeningPlanCommon, version, BS, 80);
#endif
}
