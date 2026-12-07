// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_SYNERGYMAPPINGS
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL i, j;
  BITCODE_BL num_sheet_mappings;
  Dwg_SYNERGYMAPPINGS_sheet *sheet_mappings;
  Dwg_SYNERGYMAPPINGS_view *view_mappings;
  BITCODE_BL num_layer_mappings;
  Dwg_SYNERGYMAPPINGS_layer *layer_mappings;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_synergymappings *_obj = dwg_object_to_SYNERGYMAPPINGS (obj);

  CHK_ENTITY_TYPE (_obj, SYNERGYMAPPINGS, num_sheet_mappings, BL);
  if (!dwg_dynapi_entity_value (_obj, "SYNERGYMAPPINGS", "sheet_mappings",
                                &sheet_mappings, NULL))
    fail ("SYNERGYMAPPINGS.sheet_mappings");
  else
    for (i = 0; i < num_sheet_mappings; i++)
      {
        CHK_SUBCLASS_TYPE (sheet_mappings[i], SYNERGYMAPPINGS_sheet,
                           idw_sheet_id, BL);
        CHK_SUBCLASS_H (sheet_mappings[i], SYNERGYMAPPINGS_sheet, layout_id);
        CHK_SUBCLASS_TYPE (sheet_mappings[i], SYNERGYMAPPINGS_sheet,
                           num_view_mappings, BL);
        if (!dwg_dynapi_subclass_value (&sheet_mappings[i],
                                        "SYNERGYMAPPINGS_sheet",
                                        "view_mappings", &view_mappings, NULL))
          fail ("SYNERGYMAPPINGS.sheet_mappings[%u].view_mappings", i);
        else
          for (j = 0; j < sheet_mappings[i].num_view_mappings; j++)
            {
              CHK_SUBCLASS_TYPE (view_mappings[j], SYNERGYMAPPINGS_view,
                                 idw_view_id, BLL);
              CHK_SUBCLASS_H (view_mappings[j], SYNERGYMAPPINGS_view,
                              viewport_id);
              CHK_SUBCLASS_H (view_mappings[j], SYNERGYMAPPINGS_view,
                              view_rep_id);
            }
      }
  CHK_ENTITY_TYPE (_obj, SYNERGYMAPPINGS, num_layer_mappings, BL);
  if (!dwg_dynapi_entity_value (_obj, "SYNERGYMAPPINGS", "layer_mappings",
                                &layer_mappings, NULL))
    fail ("SYNERGYMAPPINGS.layer_mappings");
  else
    for (i = 0; i < num_layer_mappings; i++)
      {
        CHK_SUBCLASS_TYPE (layer_mappings[i], SYNERGYMAPPINGS_layer, key, BS);
        CHK_SUBCLASS_H (layer_mappings[i], SYNERGYMAPPINGS_layer, layer_id);
      }

#endif
}
