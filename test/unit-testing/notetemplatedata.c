// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_NOTETEMPLATEDATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL i, j, k;
  BITCODE_BL unknown_28;
  BITCODE_BL num_templates;
  Dwg_NOTETEMPLATEDATA_template *templates;
  Dwg_NOTETEMPLATEDATA_group *groups;
  Dwg_NOTETEMPLATEDATA_text *texts;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_notetemplatedata *_obj = dwg_object_to_NOTETEMPLATEDATA (obj);

  CHK_ENTITY_TYPE (_obj, NOTETEMPLATEDATA, unknown_28, BL);
  CHK_ENTITY_TYPE (_obj, NOTETEMPLATEDATA, num_templates, BL);
  if (!dwg_dynapi_entity_value (_obj, "NOTETEMPLATEDATA", "templates",
                                &templates, NULL))
    fail ("NOTETEMPLATEDATA.templates");
  else
    for (i = 0; i < num_templates; i++)
      {
        CHK_SUBCLASS_H (templates[i], NOTETEMPLATEDATA_template, key);
        CHK_SUBCLASS_TYPE (templates[i], NOTETEMPLATEDATA_template, num_groups,
                           BL);
        if (!dwg_dynapi_subclass_value (&templates[i],
                                        "NOTETEMPLATEDATA_template", "groups",
                                        &groups, NULL))
          {
            fail ("NOTETEMPLATEDATA.templates[%u].groups", i);
            continue;
          }
        for (j = 0; j < templates[i].num_groups; j++)
          {
            CHK_SUBCLASS_TYPE (groups[j], NOTETEMPLATEDATA_group, key, BL);
            CHK_SUBCLASS_TYPE (groups[j], NOTETEMPLATEDATA_group, num_texts,
                               BL);
            if (!dwg_dynapi_subclass_value (&groups[j],
                                            "NOTETEMPLATEDATA_group", "texts",
                                            &texts, NULL))
              {
                fail ("NOTETEMPLATEDATA.templates[%u].groups[%u].texts", i, j);
                continue;
              }
            for (k = 0; k < groups[j].num_texts; k++)
              {
                CHK_SUBCLASS_TYPE (texts[k], NOTETEMPLATEDATA_text,
                                   template_type, BL);
                CHK_SUBCLASS_UTF8TEXT (texts[k], NOTETEMPLATEDATA_text, text);
              }
          }
      }

#endif
}
