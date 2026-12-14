// unstable
#define DWG_TYPE DWG_TYPE_PARTIAL_VIEWING_INDEX
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL num_entries, i;
  BITCODE_B has_entries;
  Dwg_PARTIAL_VIEWING_INDEX_Entry *entries;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_partial_viewing_index *_obj
      = dwg_object_to_PARTIAL_VIEWING_INDEX (obj);

  CHK_ENTITY_TYPE (_obj, PARTIAL_VIEWING_INDEX, num_entries, BL);
  CHK_ENTITY_TYPE (_obj, PARTIAL_VIEWING_INDEX, has_entries, B);

  if (!dwg_dynapi_entity_value (_obj, "PARTIAL_VIEWING_INDEX", "entries",
                                &entries, NULL))
    fail ("dynapi PARTIAL_VIEWING_INDEX.entries");
  if (num_entries)
    {
      if (!entries)
        fail ("empty PARTIAL_VIEWING_INDEX.entries");
      else
        for (i = 0; i < num_entries; i++)
          {
            CHK_SUBCLASS_3RD (entries[i], PARTIAL_VIEWING_INDEX_Entry,
                              extents_min);
            CHK_SUBCLASS_3RD (entries[i], PARTIAL_VIEWING_INDEX_Entry,
                              extents_max);
            CHK_SUBCLASS_H (entries[i], PARTIAL_VIEWING_INDEX_Entry, object);
            if (entries[i].extents_min.x > entries[i].extents_max.x
                || entries[i].extents_min.y > entries[i].extents_max.y)
              fail ("PARTIAL_VIEWING_INDEX.entries[%u] extents", i);
          }
    }
}
