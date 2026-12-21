// UNSTABLE
#define DWG_TYPE DWG_TYPE_ROTATIONGRIPENTITY
#include "tests_common.c"

// An empty block editor shell: no subclass fields, only a few trailing bits.
void
api_process (dwg_object *obj)
{
  dwg_ent_rotationgripentity *_obj = dwg_object_to_ROTATIONGRIPENTITY (obj);

  if (!_obj)
    fail ("dwg_object_to_ROTATIONGRIPENTITY");
  else if (obj->num_unknown_bits > 32)
    fail ("ROTATIONGRIPENTITY num_unknown_bits: %u",
          (unsigned)obj->num_unknown_bits);
  else
    pass ();
}
