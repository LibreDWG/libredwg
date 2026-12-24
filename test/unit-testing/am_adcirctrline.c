// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_ADCIRCTRLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_ADCIRCTRLINE *_obj = dwg_object_to_AM_ADCIRCTRLINE (obj);
  Dwg_AcAdBullsEyeClImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcDmViewAnnotationImpl, unknown_58,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcDmViewAnnotationImpl, unknown_59,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_70, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_78, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_80, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_88, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_a8, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_a9, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, num_ids, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, ids_phys_length, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, ids_grow_length, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_c0, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_c8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_d0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_d8, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_dc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_f8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_fc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_100, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_104, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_108, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_109, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_128, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_168, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_170, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdBullsEyeClImpl, unknown_178, BD);
#endif
}
