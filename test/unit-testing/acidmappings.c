// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIDMAPPINGS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  BITCODE_BL i, j, k;
  BITCODE_BL num_maps;
  Dwg_ACIDMAPPINGS_map *maps;
  BITCODE_BL num_sheets;
  Dwg_ACIDMAPPINGS_sheet *sheets;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
  Dwg_Object_ACIDMAPPINGS *_obj = dwg_object_to_ACIDMAPPINGS (obj);

  CHK_ENTITY_TYPE (_obj, ACIDMAPPINGS, num_maps, BL);
  CHK_ENTITY_MAX (_obj, ACIDMAPPINGS, num_maps, BL, 9);
  if (!dwg_dynapi_entity_value (_obj, "ACIDMAPPINGS", "maps", &maps, NULL))
    fail ("ACIDMAPPINGS.maps");
  else if (num_maps && !maps)
    fail ("ACIDMAPPINGS.maps");
  else
    for (i = 0; i < num_maps; i++)
      {
        CHK_SUBCLASS_TYPE (maps[i], ACIDMAPPINGS_map, num_entries, BL);
        for (j = 0; j < maps[i].num_entries; j++)
          {
            CHK_SUBCLASS_UTF8TEXT (maps[i].entries[j], ACIDMAPPINGS_entry,
                                   key);
            CHK_SUBCLASS_H (maps[i].entries[j], ACIDMAPPINGS_entry, ref);
          }
      }
  CHK_ENTITY_TYPE (_obj, ACIDMAPPINGS, num_sheets, BL);
  if (!dwg_dynapi_entity_value (_obj, "ACIDMAPPINGS", "sheets", &sheets, NULL))
    fail ("ACIDMAPPINGS.sheets");
  else if (num_sheets && !sheets)
    fail ("ACIDMAPPINGS.sheets");
  else
    for (i = 0; i < num_sheets; i++)
      {
        CHK_SUBCLASS_TYPE (sheets[i], ACIDMAPPINGS_sheet, flags, BL);
        CHK_SUBCLASS_UTF8TEXT (sheets[i], ACIDMAPPINGS_sheet, name);
        CHK_SUBCLASS_UTF8TEXT (sheets[i], ACIDMAPPINGS_sheet, name2);
        CHK_SUBCLASS_TYPE (sheets[i], ACIDMAPPINGS_sheet, num_maps, BL);
        CHK_SUBCLASS_MAX (sheets[i], ACIDMAPPINGS_sheet, num_maps, BL, 9);
        for (j = 0; sheets[i].maps && j < sheets[i].num_maps; j++)
          {
            CHK_SUBCLASS_TYPE (sheets[i].maps[j], ACIDMAPPINGS_map,
                               num_entries, BL);
            for (k = 0; k < sheets[i].maps[j].num_entries; k++)
              {
                CHK_SUBCLASS_UTF8TEXT (sheets[i].maps[j].entries[k],
                                       ACIDMAPPINGS_entry, key);
                CHK_SUBCLASS_H (sheets[i].maps[j].entries[k],
                                ACIDMAPPINGS_entry, ref);
              }
          }
        CHK_SUBCLASS_TYPE (sheets[i], ACIDMAPPINGS_sheet, num_views, BL);
        for (j = 0; sheets[i].views && j < sheets[i].num_views; j++)
          {
            CHK_SUBCLASS_UTF8TEXT (sheets[i].views[j], ACIDMAPPINGS_view, key);
            CHK_SUBCLASS_H (sheets[i].views[j], ACIDMAPPINGS_view, insert);
            CHK_SUBCLASS_H (sheets[i].views[j], ACIDMAPPINGS_view, blockref);
            CHK_SUBCLASS_TYPE (sheets[i].views[j], ACIDMAPPINGS_view, flag1,
                               B);
            CHK_SUBCLASS_TYPE (sheets[i].views[j], ACIDMAPPINGS_view,
                               has_blockref, B);
            CHK_SUBCLASS_TYPE (sheets[i].views[j], ACIDMAPPINGS_view, flag3,
                               B);
          }
        CHK_SUBCLASS_TYPE (sheets[i], ACIDMAPPINGS_sheet, num_subviews, BL);
        for (j = 0; sheets[i].subviews && j < sheets[i].num_subviews; j++)
          {
            CHK_SUBCLASS_UTF8TEXT (sheets[i].subviews[j], ACIDMAPPINGS_subview,
                                   key);
            CHK_SUBCLASS_H (sheets[i].subviews[j], ACIDMAPPINGS_subview,
                            blockref);
            CHK_SUBCLASS_TYPE (sheets[i].subviews[j], ACIDMAPPINGS_subview,
                               flag, B);
          }
        CHK_SUBCLASS_TYPE (sheets[i], ACIDMAPPINGS_sheet, num_unknown, BL);
        CHK_SUBCLASS_UTF8TEXT (sheets[i], ACIDMAPPINGS_sheet, layer_key);
        CHK_SUBCLASS_H (sheets[i], ACIDMAPPINGS_sheet, layer);
      }
#endif
}
