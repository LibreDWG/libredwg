// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_WINDOW
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_WINDOW *_obj
      = dwg_object_to_AEC_DISP_PROPS_WINDOW (obj);
  Dwg_AECDbDispPropsWindow *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsOpeningBase, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispPropsOpeningBase, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispPropsOpeningBase,
                     is_container_cut_plane_used, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindow, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsWindow, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsWindow, flags, RC);
#endif
}
