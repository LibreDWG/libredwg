// UNSTABLE
#define DWG_TYPE DWG_TYPE_XYPARAMETERENTITY
#include "tests_common.c"

// An empty block editor shell: no subclass fields, only a few trailing bits.
void
api_process (dwg_object *obj)
{
  dwg_ent_xyparameterentity *_obj = dwg_object_to_XYPARAMETERENTITY (obj);

  if (!_obj)
    fail ("dwg_object_to_XYPARAMETERENTITY");
  else if (obj->num_unknown_bits > 32)
    fail ("XYPARAMETERENTITY num_unknown_bits: %u",
          (unsigned)obj->num_unknown_bits);
  else
    pass ();
}
