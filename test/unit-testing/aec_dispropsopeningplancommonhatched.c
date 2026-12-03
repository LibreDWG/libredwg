// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISPROPSOPENINGPLANCOMMONHATCHED
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISPROPSOPENINGPLANCOMMONHATCHED *_obj
      = dwg_object_to_AEC_DISPROPSOPENINGPLANCOMMONHATCHED (obj);
  Dwg_AECDbDispPropsOpeningPlanCommonHatched *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispPropsOpeningBase, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispPropsOpeningBase, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispPropsOpeningBase,
                     is_container_cut_plane_used, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispPropsOpening, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispPropsOpening, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsOpeningPlanCommon, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsOpeningPlanCommon, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningPlanCommonHatched, version,
                     BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsOpeningPlanCommonHatched, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsOpeningPlanCommonHatched, rc71, RC);
#endif
}
