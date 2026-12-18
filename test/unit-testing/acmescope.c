// unstable
#define DWG_TYPE DWG_TYPE_ACMESCOPE
#include "tests_common.c"

#define CHK_REFS(arr)                                                         \
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, num_##arr, BL);                           \
  if (_obj->arr##_alloc < _obj->num_##arr)                                    \
    fail ("ACMESCOPE." #arr "_alloc %u < %u", (unsigned)_obj->arr##_alloc,    \
          (unsigned)_obj->num_##arr);                                         \
  if (_obj->num_##arr && !_obj->arr)                                          \
    fail ("ACMESCOPE." #arr);                                                 \
  for (unsigned i = 0; i < _obj->num_##arr; i++)                              \
    {                                                                         \
      CHK_SUBCLASS_TYPE (_obj->arr[i], ACMESCOPE_Ref, is_external, RC);       \
      CHK_SUBCLASS_H (_obj->arr[i], ACMESCOPE_Ref, ref);                      \
    }

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_RC major_version;
  BITCODE_RC minor_version;
  BITCODE_RC corrective_version;
  BITCODE_BS schema_version;
  BITCODE_RC unknown_18, unknown_19, unknown_1a, unknown_1b, unknown_1c;
  BITCODE_RC unknown_1d, unknown_1e, unknown_1f, unknown_20, unknown_21;
  BITCODE_BL num_nodes;
  BITCODE_BL num_owned2;
  BITCODE_BL num_refs3;
  BITCODE_BL refset_flag;
  BITCODE_BL num_refset;
  BITCODE_BL num_owned5;

  dwg_obj_acmescope *_obj = dwg_object_to_ACMESCOPE (obj);

  CHK_ENTITY_TYPE (_obj, ACMESCOPE, major_version, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, minor_version, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, corrective_version, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, schema_version, BS);
  if (major_version < 5)
    fail ("ACMESCOPE.major_version %u", (unsigned)major_version);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_18, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_19, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_1a, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_1b, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_1c, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_1d, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_1e, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_1f, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_20, RC);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, unknown_21, RC);
  CHK_REFS (nodes);
  // the scope holds its objects
  if (!num_nodes)
    fail ("ACMESCOPE.num_nodes 0");
  CHK_REFS (owned2);
  CHK_REFS (refs3);
  CHK_ENTITY_TYPE (_obj, ACMESCOPE, refset_flag, BL);
  CHK_REFS (refset);
  CHK_REFS (owned5);
}
