// unstable
#define DWG_TYPE DWG_TYPE_DATALINK
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS class_version;            /*<! DXF 70 1/10 */
  BITCODE_T data_adapter;              /*<! DXF 1  */
  BITCODE_T description;               /*<! DXF 300  */
  BITCODE_T tooltip;                   /*<! DXF 301  */
  BITCODE_T connection_string;         /*<! DXF 302  */
  BITCODE_BL option;                   /*<! DXF 90  2 */
  BITCODE_BL update_option;            /*<! DXF 91  1179649 */
  BITCODE_BL flags;                    /*<! DXF 92  1 */
  BITCODE_BS year;                     /*<! DXF 170  */
  BITCODE_BS month;                    /*<! DXF 171  */
  BITCODE_BS day;                      /*<! DXF 172  */
  BITCODE_BS hour;                     /*<! DXF 173  */
  BITCODE_BS minute;                   /*<! DXF 174  */
  BITCODE_BS seconds;                  /*<! DXF 175  */
  BITCODE_BS msec;                     /*<! DXF 176  */
  BITCODE_BS path_option;              /*<! DXF 177  1 */
  BITCODE_BL status_flags;             /*<! DXF 93   0 */
  BITCODE_T update_status;             /*<! DXF 304  */
  BITCODE_BL i, bl94, num_customdata;  // 94, 90
  Dwg_DATALINK_customdata *customdata;
  BITCODE_H hardowner;                 /*<! DXF 360  */

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_datalink *_obj = dwg_object_to_DATALINK (obj);

  CHK_ENTITY_TYPE (_obj, DATALINK, class_version, BS);
  CHK_ENTITY_UTF8TEXT (_obj, DATALINK, data_adapter);
  CHK_ENTITY_UTF8TEXT (_obj, DATALINK, description);
  CHK_ENTITY_UTF8TEXT (_obj, DATALINK, tooltip);
  CHK_ENTITY_UTF8TEXT (_obj, DATALINK, connection_string);

  CHK_ENTITY_TYPE (_obj, DATALINK, option, BL);
  CHK_ENTITY_TYPE (_obj, DATALINK, update_option, BL);
  CHK_ENTITY_TYPE (_obj, DATALINK, flags, BL);
  CHK_ENTITY_TYPE (_obj, DATALINK, year, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, month, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, day, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, hour, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, minute, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, seconds, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, msec, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, path_option, BS);
  CHK_ENTITY_TYPE (_obj, DATALINK, status_flags, BL);
  CHK_ENTITY_UTF8TEXT (_obj, DATALINK, update_status);
  CHK_ENTITY_TYPE (_obj, DATALINK, bl94, BL);
  CHK_ENTITY_TYPE (_obj, DATALINK, num_customdata, BL);
  if (!dwg_dynapi_entity_value (_obj, "DATALINK", "customdata", &customdata,
                                NULL))
    fail ("DATALINK.customdata");
  if (num_customdata)
    {
      if (!customdata)
        fail ("DATALINK.customdata");
      else
        for (i = 0; i < num_customdata; i++)
          {
            CHK_SUBCLASS_UTF8TEXT (customdata[i], DATALINK_customdata, key);
            CHK_SUBCLASS_TYPE (customdata[i], DATALINK_customdata, type, BL);
            if (customdata[i].type == 1)
              {
                CHK_SUBCLASS_TYPE (customdata[i], DATALINK_customdata,
                                   value_bl, BL);
              }
            else if (customdata[i].type == 4)
              {
                CHK_SUBCLASS_UTF8TEXT (customdata[i], DATALINK_customdata,
                                       text);
              }
            else if (customdata[i].type == 8)
              {
                CHK_SUBCLASS_TYPE (customdata[i], DATALINK_customdata,
                                   data_size, BL);
              }
          }
    }
  CHK_ENTITY_H (_obj, DATALINK, hardowner);
}
