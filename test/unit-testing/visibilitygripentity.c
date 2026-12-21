// UNSTABLE
#define DWG_TYPE DWG_TYPE_VISIBILITYGRIPENTITY
#include "tests_common.c"

// An empty block editor shell: no subclass fields, only a few trailing bits.
void
api_process (dwg_object *obj)
{
  dwg_ent_visibilitygripentity *_obj
      = dwg_object_to_VISIBILITYGRIPENTITY (obj);

  if (!_obj)
    fail ("dwg_object_to_VISIBILITYGRIPENTITY");
  else if (obj->num_unknown_bits > 32)
    fail ("VISIBILITYGRIPENTITY num_unknown_bits: %u",
          (unsigned)obj->num_unknown_bits);
  else
    pass ();
}
