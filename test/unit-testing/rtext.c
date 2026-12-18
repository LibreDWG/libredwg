#define DWG_TYPE DWG_TYPE_RTEXT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error = 0, isnew;
  BITCODE_3BD pt;
  BITCODE_BE extrusion;
  BITCODE_BD rotation;
  BITCODE_BD height;
  BITCODE_BS flags;
  BITCODE_T text_value;
  BITCODE_H style;

  Dwg_Version_Type version = obj->parent->header.version;
  dwg_ent_rtext *rtext = dwg_object_to_RTEXT (obj);

  CHK_ENTITY_UTF8TEXT (rtext, RTEXT, text_value);
  CHK_ENTITY_3RD (rtext, RTEXT, pt);
  CHK_ENTITY_3RD (rtext, RTEXT, extrusion);
  CHK_ENTITY_TYPE (rtext, RTEXT, rotation, BD);
  CHK_ENTITY_MAX (rtext, RTEXT, rotation, BD, MAX_ANGLE);
  CHK_ENTITY_TYPE (rtext, RTEXT, height, BD);
  CHK_ENTITY_TYPE (rtext, RTEXT, flags, BS);
  CHK_ENTITY_MAX (rtext, RTEXT, flags, BS, 3);
  CHK_ENTITY_H (rtext, RTEXT, style);

  // the values of test-data/2018/rtext.dxf
  if (obj->handle.value == 0xA0)
    {
      if (pt.x != 1.5 || pt.y != 2.25 || pt.z != 0.0)
        fail ("RTEXT.pt (%f, %f, %f)", pt.x, pt.y, pt.z);
      if (fabs (rotation - deg2rad (30.0)) > 1e-9)
        fail ("RTEXT.rotation %f", rotation);
      if (height != 2.5)
        fail ("RTEXT.height %f", height);
      if (flags != 0)
        fail ("RTEXT.flags " FORMAT_BS, flags);
    }
  else if (obj->handle.value == 0xA1)
    {
      if (pt.x != -3.0 || pt.y != 4.0 || pt.z != 1.0)
        fail ("RTEXT.pt (%f, %f, %f)", pt.x, pt.y, pt.z);
      if (extrusion.x != 0.0 || fabs (extrusion.y - 0.6) > 1e-9
          || fabs (extrusion.z - 0.8) > 1e-9)
        fail ("RTEXT.extrusion (%f, %f, %f)", extrusion.x, extrusion.y,
              extrusion.z);
      if (fabs (rotation - deg2rad (45.0)) > 1e-9)
        fail ("RTEXT.rotation %f", rotation);
      if (height != 1.0)
        fail ("RTEXT.height %f", height);
      if (flags != 1)
        fail ("RTEXT.flags " FORMAT_BS, flags);
    }
}
