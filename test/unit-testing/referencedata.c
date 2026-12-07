// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_REFERENCEDATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BLL i, j;
  BITCODE_T name;
  BITCODE_BLL value;
  BITCODE_BLL num_tables;
  Dwg_REFERENCEDATA_table *tables;
  Dwg_REFERENCEDATA_row *rows;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_referencedata *_obj = dwg_object_to_REFERENCEDATA (obj);

  CHK_ENTITY_UTF8TEXT (_obj, REFERENCEDATA, name);
  CHK_ENTITY_TYPE (_obj, REFERENCEDATA, value, BLL);
  CHK_ENTITY_TYPE (_obj, REFERENCEDATA, num_tables, BLL);
  if (!dwg_dynapi_entity_value (_obj, "REFERENCEDATA", "tables", &tables,
                                NULL))
    fail ("REFERENCEDATA.tables");
  else
    for (i = 0; i < num_tables; i++)
      {
        CHK_SUBCLASS_UTF8TEXT (tables[i], REFERENCEDATA_table, key);
        CHK_SUBCLASS_TYPE (tables[i], REFERENCEDATA_table, num_rows, BLL);
        if (!dwg_dynapi_subclass_value (&tables[i], "REFERENCEDATA_table",
                                        "rows", &rows, NULL))
          {
            fail ("REFERENCEDATA.tables[%u].rows", (unsigned)i);
            continue;
          }
        for (j = 0; j < tables[i].num_rows; j++)
          {
            CHK_SUBCLASS_UTF8TEXT (rows[j], REFERENCEDATA_row, text1);
            CHK_SUBCLASS_UTF8TEXT (rows[j], REFERENCEDATA_row, text2);
            CHK_SUBCLASS_UTF8TEXT (rows[j], REFERENCEDATA_row, text3);
          }
      }

#endif
}
