// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_ACSH_SUBENT_COLOR_CLASS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  // Dwg_EvalExpr evalexpr;
  // Dwg_ACSH_HistoryNode history_node;
  BITCODE_BD *trans;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_acsh_subent_color_class *_obj
      = dwg_object_to_ACSH_SUBENT_COLOR_CLASS (obj);

  CHK_EVALEXPR (ACSH_SUBENT_COLOR_CLASS);
  CHK_ACSH_HISTORYNODE ();

  CHK_SUBCLASS_TYPE (_obj->color, ACSH_SubentColor, major, BL);
  CHK_SUBCLASS_TYPE (_obj->color, ACSH_SubentColor, minor, BL);
  CHK_SUBCLASS_TYPE (_obj->color, ACSH_SubentColor, operand, BL);
  CHK_SUBCLASS_TYPE (_obj->color, ACSH_SubentColor, subent, BL);
  CHK_SUBCLASS_TYPE (_obj->color, ACSH_SubentColor, is_face_variable, B);
  CHK_SUBCLASS_CMC (_obj->color, ACSH_SubentColor, color_value);
#endif
}
