#define DWG_TYPE DWG_TYPE_BLOCKPROPERTIESTABLE
#include "tests_common.c"

// the only value types of the table cells and the column values
static int
bpt_value_ok (const Dwg_EvalVariant *v)
{
  switch (v->code)
    {
    case 0:
    case 1:
    case 40:
    case 70:
    case 90:
    case (BITCODE_BS)-9999:
      return 1;
    default:
      return 0;
    }
}

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL i, j;
  BLOCK1PTPARAMETER_fields;
  BITCODE_BL class_version;
  BITCODE_T table_name;
  BITCODE_T table_desc;
  BITCODE_BL num_cols;
  Dwg_BLOCKPROPERTIESTABLE_column *cols;
  BITCODE_BL num_rows;
  Dwg_BLOCKPROPERTIESTABLE_row *rows;
  BITCODE_BL next_row_id;
  BITCODE_B must_match;
  BITCODE_B runtime_params_only;
  BITCODE_B disabled_in_editor;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_blockpropertiestable *_obj
      = dwg_object_to_BLOCKPROPERTIESTABLE (obj);

  CHK_EVALEXPR (BLOCKPROPERTIESTABLE);
  // AcDbBlockElement
  CHK_ENTITY_UTF8TEXT (_obj, BLOCKPROPERTIESTABLE, name);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, be_major, BL);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, be_minor, BL);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, eed1071, BL);
  // AcDbBlockParameter
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, show_properties, B);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, chain_actions, B);
  // AcDbBlock1PtParameter
  CHK_ENTITY_3RD (_obj, BLOCKPROPERTIESTABLE, def_pt);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, next_nodeid, BL);
  BLOCKPARAMETER_PropInfo (prop1);
  BLOCKPARAMETER_PropInfo (prop2);
  // AcDbBlockPropertiesTable
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, class_version, BL);
  if (class_version > 10)
    fail ("BLOCKPROPERTIESTABLE.class_version " FORMAT_BL, class_version);
  CHK_ENTITY_UTF8TEXT (_obj, BLOCKPROPERTIESTABLE, table_name);
  CHK_ENTITY_UTF8TEXT (_obj, BLOCKPROPERTIESTABLE, table_desc);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, num_cols, BL);
  if (!dwg_dynapi_entity_value (_obj, "BLOCKPROPERTIESTABLE", "cols", &cols,
                                NULL))
    fail ("BLOCKPROPERTIESTABLE.cols");
  else if (num_cols && !cols)
    fail ("BLOCKPROPERTIESTABLE.cols: NULL");
  else
    for (i = 0; i < num_cols; i++)
      {
        CHK_SUBCLASS_H (cols[i], BLOCKPROPERTIESTABLE_column, param);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, param_id, BS);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, key_value,
                           BSd);
        CHK_SUBCLASS_UTF8TEXT (cols[i], BLOCKPROPERTIESTABLE_column,
                               connection);
        CHK_SUBCLASS_UTF8TEXT (cols[i], BLOCKPROPERTIESTABLE_column,
                               prop_name);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, nodeid, BL);
        if (!bpt_value_ok (&cols[i].default_value)
            || !bpt_value_ok (&cols[i].unmatched_value))
          fail ("BLOCKPROPERTIESTABLE.cols[%u] value types %d, %d",
                (unsigned)i, (int)(BITCODE_BSd)cols[i].default_value.code,
                (int)(BITCODE_BSd)cols[i].unmatched_value.code);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, constant, B);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, editable, B);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, removable, B);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, is_angular,
                           B);
        CHK_SUBCLASS_TYPE (cols[i], BLOCKPROPERTIESTABLE_column, is_attribute,
                           B);
        CHK_SUBCLASS_UTF8TEXT (cols[i], BLOCKPROPERTIESTABLE_column, format);
        CHK_SUBCLASS_H (cols[i], BLOCKPROPERTIESTABLE_column,
                        custom_properties);
      }
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, num_rows, BL);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, next_row_id, BL);
  if (!dwg_dynapi_entity_value (_obj, "BLOCKPROPERTIESTABLE", "rows", &rows,
                                NULL))
    fail ("BLOCKPROPERTIESTABLE.rows");
  else if (num_rows && !rows)
    fail ("BLOCKPROPERTIESTABLE.rows: NULL");
  else
    for (i = 0; i < num_rows; i++)
      {
        CHK_SUBCLASS_TYPE (rows[i], BLOCKPROPERTIESTABLE_row, id, BL);
        // new rows get next_row_id
        if (rows[i].id >= next_row_id)
          fail ("BLOCKPROPERTIESTABLE.rows[%u].id " FORMAT_BL
                " >= next_row_id " FORMAT_BL,
                (unsigned)i, rows[i].id, next_row_id);
        // one value per column
        if (num_cols && !rows[i].values)
          {
            fail ("BLOCKPROPERTIESTABLE.rows[%u].values: NULL", (unsigned)i);
            continue;
          }
        for (j = 0; j < num_cols; j++)
          if (!bpt_value_ok (&rows[i].values[j]))
            fail ("BLOCKPROPERTIESTABLE.rows[%u].values[%u].code %d",
                  (unsigned)i, (unsigned)j,
                  (int)(BITCODE_BSd)rows[i].values[j].code);
      }
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, must_match, B);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, runtime_params_only, B);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLE, disabled_in_editor, B);
}
