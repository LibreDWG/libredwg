// DEBUGGING
#define DWG_TYPE DWG_TYPE_AM_ADLINCTRLINE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AM_ADLINCTRLINE *_obj = dwg_object_to_AM_ADLINCTRLINE (obj);
  Dwg_AcAdLineClImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base.base.base, AcMeObjectImpl, flags, RC);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcDmViewAnnotationImpl, unknown_58,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base.base, AcDmViewAnnotationImpl, unknown_59,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_70, RC);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_78, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_80, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcDmCtrlineImpl, unknown_88, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_a8, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_a9, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, num_ids, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, ids_phys_length, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, ids_grow_length, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_c0, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_c8, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_d0, BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_d8, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_dc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_f8, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_fc, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_100, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_104, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_108, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_109, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAdLineClImpl, unknown_128, B);
#endif
}
