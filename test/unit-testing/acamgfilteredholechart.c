// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACAMGFILTEREDHOLECHART
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_ACAMGFILTEREDHOLECHART *_obj
      = dwg_object_to_ACAMGFILTEREDHOLECHART (obj);
  Dwg_AcAmgFilteredHoleChartImpl *aec = &_obj->am;

  CHK_SUBCLASS_TYPE ((*aec), AcAmgFilteredHoleChartImpl, chart_version, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgFilteredHoleChartImpl, unassigned, BS);
  CHK_SUBCLASS_TYPE ((*aec), AcAmgFilteredHoleChartImpl, num_column_data, BL);
#endif
}
