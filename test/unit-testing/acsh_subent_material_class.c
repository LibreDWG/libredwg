#define DWG_TYPE DWG_TYPE_ACSH_SUBENT_MATERIAL_CLASS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  // Dwg_EvalExpr evalexpr;
  // Dwg_ACSH_HistoryNode history_node;
  BITCODE_BD *trans;
  // AcDbShSubentMaterial
  BITCODE_BL major;   /*!< DXF 90 */
  BITCODE_BL minor;   /*!< DXF 91 */
  BITCODE_BL operand; /*!< DXF 92 */
  BITCODE_BL subent;  /*!< DXF 93 */
  BITCODE_H material; /*!< DXF 331 */

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_acsh_subent_material_class *_obj
      = dwg_object_to_ACSH_SUBENT_MATERIAL_CLASS (obj);

  CHK_EVALEXPR (ACSH_SUBENT_MATERIAL_CLASS);
  CHK_ACSH_HISTORYNODE ();

  CHK_ENTITY_TYPE (_obj, ACSH_SUBENT_MATERIAL_CLASS, major, BL);
  CHK_ENTITY_TYPE (_obj, ACSH_SUBENT_MATERIAL_CLASS, minor, BL);
  CHK_ENTITY_TYPE (_obj, ACSH_SUBENT_MATERIAL_CLASS, operand, BL);
  CHK_ENTITY_TYPE (_obj, ACSH_SUBENT_MATERIAL_CLASS, subent, BL);
  CHK_ENTITY_H (_obj, ACSH_SUBENT_MATERIAL_CLASS, material);
}
