#define DWG_TYPE DWG_TYPE_BLOCKPROPERTIESTABLEGRIP
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BLOCKGRIP_fields;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_blockpropertiestablegrip *_obj
      = dwg_object_to_BLOCKPROPERTIESTABLEGRIP (obj);

  CHK_EVALEXPR (BLOCKPROPERTIESTABLEGRIP);
  // AcDbBlockElement
  CHK_ENTITY_UTF8TEXT (_obj, BLOCKPROPERTIESTABLEGRIP, name);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLEGRIP, be_major, BL);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLEGRIP, be_minor, BL);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLEGRIP, eed1071, BL);
  // AcDbBlockGrip
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLEGRIP, bg_bl91, BL);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLEGRIP, bg_bl92, BL);
  CHK_ENTITY_3RD (_obj, BLOCKPROPERTIESTABLEGRIP, bg_location);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLEGRIP, bg_insert_cycling, B);
  CHK_ENTITY_TYPE (_obj, BLOCKPROPERTIESTABLEGRIP, bg_insert_cycling_weight,
                   BLd);

  // the values of test-data/2018/blockpropertiestablegrip.dxf
  if (obj->handle.value == 0x4554)
    {
      if (bg_bl91 != 11 || bg_bl92 != 12)
        fail ("BLOCKPROPERTIESTABLEGRIP.bg_bl91, bg_bl92: " FORMAT_BL
              ", " FORMAT_BL,
              bg_bl91, bg_bl92);
      if (fabs (bg_location.x + 1.957157159258202) > 1e-9
          || fabs (bg_location.y) > 1e-9 || bg_location.z != 0.0)
        fail ("BLOCKPROPERTIESTABLEGRIP.bg_location (%f, %f, %f)",
              bg_location.x, bg_location.y, bg_location.z);
      if (bg_insert_cycling != 0 || bg_insert_cycling_weight != -1)
        fail ("BLOCKPROPERTIESTABLEGRIP.bg_insert_cycling");
    }
}
