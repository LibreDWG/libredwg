// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGHOLECHARTCOMPLETETABLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACAMGHOLECHARTCOMPLETETABLE *_obj
      = dwg_object_to_ACAMGHOLECHARTCOMPLETETABLE (obj);
  Dwg_AcAmgHoleChartCompleteTableImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, num_leaders, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, attach_index, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, is_attached, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, force_lineweight, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, holechart_version,
                     BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_f8, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_f9, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_fa, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_fc, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_100, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_104, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_118, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_120, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_148, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_150, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, num_column_layouts,
                     BL);
#endif
}
