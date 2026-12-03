// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100 *_obj
      = dwg_object_to_AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100 (obj);
  Dwg_AECDbDispRepWindowAssemblyPlan100 *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base.base, AECDbObject, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base.base, AECDbObject, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base.base, AECDbDictRecord, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base.base, AECDbDictRecord, version,
                    BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbDispRep, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, b70, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbDispRep, is_background, B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDispRepGridAssembly, version,
                     BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDispRepGridAssembly, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispRepWindowAssembly, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispRepWindowAssembly, version, BS,
                    80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispRepWindowAssemblyPlan, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispRepWindowAssemblyPlan, version, BS,
                    80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispRepWindowAssemblyPlan100, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispRepWindowAssemblyPlan100, version, BS,
                    80);
#endif
}
