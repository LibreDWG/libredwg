// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_LSSTROKEPATTERNCOMPONENT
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
  dwg_obj_lsstrokepatterncomponent *_obj
      = dwg_object_to_LSSTROKEPATTERNCOMPONENT (obj);

  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, component_version, BS);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, component_type, BS);
  CHK_ENTITY_UTF8TEXT (_obj, LSSTROKEPATTERNCOMPONENT, description);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, component_uid, TF);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, pattern_version, BS);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, has_iteration_limit, B);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, is_single_segment, B);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, phase_mode, BS);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, iteration_limit, BLd);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, phase, BD);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, auto_phase, BD);
  CHK_ENTITY_TYPE (_obj, LSSTROKEPATTERNCOMPONENT, num_strokes, BL);
  if (!dwg_dynapi_entity_value (_obj, "LSSTROKEPATTERNCOMPONENT", "strokes",
                                &strokes, NULL))
    fail ("LSSTROKEPATTERNCOMPONENT.strokes");
  else
    for (i = 0; i < num_strokes; i++)
      {
        ok ("LSSTROKEPATTERNCOMPONENT.strokes[%d]", i);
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
#endif
}
