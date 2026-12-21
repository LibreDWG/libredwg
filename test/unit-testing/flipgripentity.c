// UNSTABLE
#define DWG_TYPE DWG_TYPE_FLIPGRIPENTITY
#include "tests_common.c"

// An empty block editor shell: no subclass fields, only a few trailing bits.
void
api_process (dwg_object *obj)
{
  dwg_ent_flipgripentity *_obj = dwg_object_to_FLIPGRIPENTITY (obj);

  if (!_obj)
    fail ("dwg_object_to_FLIPGRIPENTITY");
  else if (obj->num_unknown_bits > 32)
    fail ("FLIPGRIPENTITY num_unknown_bits: %u",
          (unsigned)obj->num_unknown_bits);
  else
    pass ();
}
