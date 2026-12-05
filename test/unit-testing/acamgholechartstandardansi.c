// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGHOLECHARTSTANDARDANSI
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMGHOLECHARTSTANDARDANSI *_obj
      = dwg_object_to_ACAMGHOLECHARTSTANDARDANSI (obj);
  Dwg_AcAmgHoleChartStdANSIImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, class_version, BS);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, text_height, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arw_scale, BD);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arrow_type, BL);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, text_height_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, text_color_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arrow_type_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl, arw_scale_by_standard,
                     B);
  CHK_SUBCLASS_TYPE (aec->base.base, AcmSymbolStdImpl,
                     leader_color_by_standard, B);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, holechart_version, BS);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, coord_system_type, RC);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, num_strings, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, num_column_data, BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, num_column_layouts_370,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, num_column_layouts_378,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, num_query_items_380,
                     BL);
  CHK_SUBCLASS_TYPE (aec->base, AcAmgHoleChartStdImpl, num_query_items_388,
                     BL);
#endif
}
