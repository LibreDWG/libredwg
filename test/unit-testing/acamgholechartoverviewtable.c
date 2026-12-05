// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGHOLECHARTOVERVIEWTABLE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Entity_ACAMGHOLECHARTOVERVIEWTABLE *_obj
      = dwg_object_to_ACAMGHOLECHARTOVERVIEWTABLE (obj);
  Dwg_AcAmgHoleChartOverviewTableImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, num_leaders, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, attach_index, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, is_attached, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolImpl, force_lineweight, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, holechart_version,
                     BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, show_caption, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, show_title, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_fa, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_fc, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, line_spacing, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, unknown_104, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, heading_text_gap, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, heading_text_height,
                     BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, row_text_gap, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, row_text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartTableImpl, num_column_layouts,
                     BL);
#endif
}
