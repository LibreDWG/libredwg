// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGHOLECHARTPOINT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACAMGHOLECHARTPOINT *_obj
      = dwg_object_to_ACAMGHOLECHARTPOINT (obj);
  Dwg_AcAmgHoleChartPointImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, num_leaders, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, attach_index, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, is_attached, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcmSymbolImpl, force_lineweight, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartPointImpl, holechart_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartPointImpl, has_geom, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartPointImpl,
                     is_using_default_text_position, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartPointImpl, unknown_160, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartPointImpl, unknown_164, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartPointImpl, num_datums, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartPointImpl, unknown_168, B);
#endif
}
