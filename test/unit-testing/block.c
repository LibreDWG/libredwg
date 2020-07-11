#define DWG_TYPE DWG_TYPE_BLOCK
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_T name;
  dwg_ent_block *block = dwg_object_to_BLOCK (obj);
  int isnew;

  CHK_ENTITY_UTF8TEXT_W_OLD (block, BLOCK, name);
}
