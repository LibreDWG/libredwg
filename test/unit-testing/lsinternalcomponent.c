// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_LSINTERNALCOMPONENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS component_version;
  BITCODE_BS component_type;
  BITCODE_T description;
  BITCODE_TF component_uid;
  BITCODE_BS pattern_version;
  BITCODE_B has_iteration_limit;
  BITCODE_B is_single_segment;
  BITCODE_BS phase_mode;
  BITCODE_BLd iteration_limit;
  BITCODE_BD phase;
  BITCODE_BD auto_phase;
  BITCODE_BL num_strokes;
  BITCODE_BS class_version;
  BITCODE_BL hardware_style;
  BITCODE_B is_hardware_style;
  BITCODE_BL line_code;
  BITCODE_BL i;
  Dwg_LSSTROKEPATTERNCOMPONENT_stroke *strokes;
  BITCODE_B b1;
  BITCODE_B b2;
  BITCODE_B b3;
  BITCODE_B b4;
  BITCODE_B b5;
  BITCODE_BD bd1;
  BITCODE_BD bd2;
  BITCODE_BD bd3;
  BITCODE_BS cap_mode;
  BITCODE_BS width_mode;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_lsinternalcomponent *_obj = dwg_object_to_LSINTERNALCOMPONENT (obj);

  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, component_version, BS);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, component_type, BS);
  CHK_ENTITY_UTF8TEXT (_obj, LSINTERNALCOMPONENT, description);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, component_uid, TF);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, pattern_version, BS);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, has_iteration_limit, B);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, is_single_segment, B);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, phase_mode, BS);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, iteration_limit, BLd);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, phase, BD);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, auto_phase, BD);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, num_strokes, BL);
  if (!dwg_dynapi_entity_value (_obj, "LSINTERNALCOMPONENT", "strokes",
                                &strokes, NULL))
    fail ("LSINTERNALCOMPONENT.strokes");
  else
    for (i = 0; i < num_strokes; i++)
      {
        ok ("LSINTERNALCOMPONENT.strokes[%d]", i);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, b1, B);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, b2, B);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, b3, B);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, b4, B);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, b5, B);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, bd1,
                           BD);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, bd2,
                           BD);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke, bd3,
                           BD);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke,
                           cap_mode, BS);
        CHK_SUBCLASS_TYPE (strokes[i], LSSTROKEPATTERNCOMPONENT_stroke,
                           width_mode, BS);
      }
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, class_version, BS);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, hardware_style, BL);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, is_hardware_style, B);
  CHK_ENTITY_TYPE (_obj, LSINTERNALCOMPONENT, line_code, BL);
#endif
}
