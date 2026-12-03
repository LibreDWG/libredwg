// DEBUGGING
#define DWG_TYPE DWG_TYPE_AEC_DISP_PROPS_POLYGON_TRUECOLOUR
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  Dwg_Object_AEC_DISP_PROPS_POLYGON_TRUECOLOUR *_obj
      = dwg_object_to_AEC_DISP_PROPS_POLYGON_TRUECOLOUR (obj);
  Dwg_AECDbDispPropsPolygonTrueColour *aec = &_obj->aec;

  CHK_SUBCLASS_TYPE (aec->base.base.base, AECDbObject, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base.base, AECDbObject, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base.base, AECDbDictRecord, version, BS);
  CHK_SUBCLASS_MAX (aec->base.base, AECDbDictRecord, version, BS, 80);
  CHK_SUBCLASS_TYPE (aec->base, AECDbDispProps, version, BS);
  CHK_SUBCLASS_MAX (aec->base, AECDbDispProps, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour, version, BS);
  CHK_SUBCLASS_MAX ((*aec), AECDbDispPropsPolygonTrueColour, version, BS, 80);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     exterior_fill_color_red, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     exterior_fill_color_green, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     exterior_fill_color_blue, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     interior_fill_color_red, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     interior_fill_color_green, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     interior_fill_color_blue, RC);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     exterior_fill_type, BS);
  CHK_SUBCLASS_TYPE ((*aec), AECDbDispPropsPolygonTrueColour,
                     interior_fill_type, BS);
#endif
}
