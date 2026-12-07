// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPMODELSPACESOURCE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_B has_body_occ_snapshot;
  BITCODE_BS version_num;
  BITCODE_BL i, j, num_occurrences, num_body_records, num_items, num_sel_sets;
  Dwg_VIEWREPMODELSPACESOURCE_occurrence *occurrences;
  Dwg_VIEWREPMODELSPACESOURCE_pathnode *path;
  Dwg_VIEWREPMODELSPACESOURCE_bodyrecord *body_records;
  Dwg_VIEWREPMODELSPACESOURCE_item *items;
  BITCODE_H *sel_sets;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_viewrepmodelspacesource *_obj
      = dwg_object_to_VIEWREPMODELSPACESOURCE (obj);

  CHK_ENTITY_TYPE (_obj, VIEWREPMODELSPACESOURCE, has_body_occ_snapshot, B);
  CHK_ENTITY_TYPE (_obj, VIEWREPMODELSPACESOURCE, version_num, BS);
  CHK_ENTITY_TYPE (_obj, VIEWREPMODELSPACESOURCE, num_occurrences, BL);
  if (!dwg_dynapi_entity_value (_obj, "VIEWREPMODELSPACESOURCE", "occurrences",
                                &occurrences, NULL))
    fail ("VIEWREPMODELSPACESOURCE.occurrences");
  else
    for (i = 0; i < num_occurrences; i++)
      {
        CHK_SUBCLASS_TYPE (occurrences[i], VIEWREPMODELSPACESOURCE_occurrence,
                           class_version, BS);
        CHK_SUBCLASS_TYPE (occurrences[i], VIEWREPMODELSPACESOURCE_occurrence,
                           path_version, BS);
        CHK_SUBCLASS_TYPE (occurrences[i], VIEWREPMODELSPACESOURCE_occurrence,
                           num_path, BL);
        if (!dwg_dynapi_subclass_value (&occurrences[i],
                                        "VIEWREPMODELSPACESOURCE_occurrence",
                                        "path", &path, NULL))
          fail ("VIEWREPMODELSPACESOURCE.occurrences[%u].path", i);
        else
          for (j = 0; j < occurrences[i].num_path; j++)
            {
              CHK_SUBCLASS_TYPE (path[j], VIEWREPMODELSPACESOURCE_pathnode,
                                 class_version, BS);
              CHK_SUBCLASS_H (path[j], VIEWREPMODELSPACESOURCE_pathnode,
                              handle);
              CHK_SUBCLASS_H (path[j], VIEWREPMODELSPACESOURCE_pathnode,
                              null_id);
              CHK_SUBCLASS_TYPE (path[j], VIEWREPMODELSPACESOURCE_pathnode,
                                 has_block_id, B);
              CHK_SUBCLASS_H (path[j], VIEWREPMODELSPACESOURCE_pathnode,
                              block_id);
              CHK_SUBCLASS_TYPE (path[j], VIEWREPMODELSPACESOURCE_pathnode,
                                 flag, B);
              CHK_SUBCLASS_H (path[j], VIEWREPMODELSPACESOURCE_pathnode,
                              obj_id);
            }
        CHK_SUBCLASS_TYPE (occurrences[i], VIEWREPMODELSPACESOURCE_occurrence,
                           body_record_index, BL);
        CHK_SUBCLASS_VECTOR_TYPE (occurrences[i],
                                  VIEWREPMODELSPACESOURCE_occurrence,
                                  transform, 16, BD);
      }
  CHK_ENTITY_TYPE (_obj, VIEWREPMODELSPACESOURCE, num_body_records, BL);
  if (!dwg_dynapi_entity_value (_obj, "VIEWREPMODELSPACESOURCE",
                                "body_records", &body_records, NULL))
    fail ("VIEWREPMODELSPACESOURCE.body_records");
  else
    for (i = 0; i < num_body_records; i++)
      {
        CHK_SUBCLASS_TYPE (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                           class_version, BS);
        CHK_SUBCLASS_H (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                        body_handle);
        CHK_SUBCLASS_TYPE (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                           body_ver_guid_data1, BL);
        CHK_SUBCLASS_TYPE (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                           body_ver_guid_data2, BS);
        CHK_SUBCLASS_TYPE (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                           body_ver_guid_data3, BS);
        CHK_SUBCLASS_H (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                        block_def_obj_id);
        CHK_SUBCLASS_TYPE (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                           has_block_def, B);
        CHK_SUBCLASS_H (body_records[i], VIEWREPMODELSPACESOURCE_bodyrecord,
                        obj_id);
      }
  CHK_ENTITY_TYPE (_obj, VIEWREPMODELSPACESOURCE, num_items, BL);
  if (!dwg_dynapi_entity_value (_obj, "VIEWREPMODELSPACESOURCE", "items",
                                &items, NULL))
    fail ("VIEWREPMODELSPACESOURCE.items");
  else
    for (i = 0; i < num_items; i++)
      {
        CHK_SUBCLASS_TYPE (items[i], VIEWREPMODELSPACESOURCE_item,
                           class_version, BS);
        CHK_SUBCLASS_H (items[i], VIEWREPMODELSPACESOURCE_item, ref);
        CHK_SUBCLASS_UTF8TEXT (items[i], VIEWREPMODELSPACESOURCE_item, text);
        CHK_SUBCLASS_TYPE (items[i], VIEWREPMODELSPACESOURCE_item, guid_data1,
                           BL);
        CHK_SUBCLASS_TYPE (items[i], VIEWREPMODELSPACESOURCE_item, guid_data2,
                           BS);
        CHK_SUBCLASS_TYPE (items[i], VIEWREPMODELSPACESOURCE_item, guid_data3,
                           BS);
      }
  CHK_ENTITY_TYPE (_obj, VIEWREPMODELSPACESOURCE, num_sel_sets, BL);
  CHK_ENTITY_HV (_obj, VIEWREPMODELSPACESOURCE, sel_sets, num_sel_sets);
#endif
}
