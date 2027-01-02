#define DWG_TYPE DWG_TYPE__3DFACE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_B has_no_flags;
  BITCODE_B z_is_zero;
  BITCODE_BS invis_flags;
  dwg_point_3d corner1, corner2, corner3, corner4;
  dwg_point_3d _pt3d;

  dwg_ent_3dface *_3dface = dwg_object_to__3DFACE (obj);

  CHK_ENTITY_TYPE (_3dface, 3DFACE, has_no_flags, B);
  CHK_ENTITY_TYPE (_3dface, 3DFACE, z_is_zero, B);
  CHK_ENTITY_TYPE (_3dface, 3DFACE, invis_flags, BS);
  if (has_no_flags && invis_flags)
    fail ("has_no_flags && invis_flags");
  CHK_ENTITY_MAX (_3dface, 3DFACE, invis_flags, BS, 15);

  CHK_ENTITY_3RD (_3dface, 3DFACE, corner1);

  CHK_ENTITY_3RD (_3dface, 3DFACE, corner2);

  CHK_ENTITY_3RD (_3dface, 3DFACE, corner3);

  CHK_ENTITY_3RD (_3dface, 3DFACE, corner4);
}
