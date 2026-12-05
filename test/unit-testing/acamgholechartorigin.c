// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGHOLECHARTORIGIN
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACAMGHOLECHARTORIGIN *_obj
      = dwg_object_to_ACAMGHOLECHARTORIGIN (obj);
  Dwg_AcAmgHoleChartOriginImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, num_leaders, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, attach_index, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, is_attached, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, force_lineweight, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartPointImpl, holechart_version,
                     BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartPointImpl, has_geom, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartPointImpl,
                     is_using_default_text_position, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartPointImpl, unknown_160, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartPointImpl, unknown_164, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartPointImpl, num_datums, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartPointImpl, unknown_168, B);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartOriginImpl, horizontal_rotation,
                     BD);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartOriginImpl, flags_178, RC);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartOriginImpl, num_ext_2b8, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartOriginImpl, num_ext_310, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartOriginImpl, last_owned, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartOriginImpl, unknown_330, BL);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgHoleChartOriginImpl, unknown_334, BL);
#endif
}
