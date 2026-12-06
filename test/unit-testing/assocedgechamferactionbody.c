// TODO
#define DWG_TYPE DWG_TYPE_ASSOCEDGECHAMFERACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCEDGEFILLETCHAMFERACTIONBODY_fields;
  BITCODE_H *deps;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_assocedgechamferactionbody *_obj
      = dwg_object_to_ASSOCEDGECHAMFERACTIONBODY (obj);

  // ASSOCACTIONBODY
  CHK_ENTITY_TYPE (_obj, ASSOCEDGECHAMFERACTIONBODY, aab_version, BL);
  CHK_ENTITY_MAX (_obj, ASSOCEDGECHAMFERACTIONBODY, aab_version, BL, 2);
  CHK_ASSOCPARAMBASEDACTIONBODY (ASSOCEDGECHAMFERACTIONBODY);
  // AcDbAssocSurfaceActionBody
  CHK_SUBCLASS_TYPE (_obj->sab, ASSOCSURFACEACTIONBODY, version, BL);
  CHK_SUBCLASS_TYPE (_obj->sab, ASSOCSURFACEACTIONBODY, is_semi_assoc, B);
  CHK_SUBCLASS_TYPE (_obj->sab, ASSOCSURFACEACTIONBODY, action_step_id, BL);
  CHK_SUBCLASS_TYPE (_obj->sab, ASSOCSURFACEACTIONBODY,
                     has_transform_after_initial_creation, B);
  CHK_SUBCLASS_TYPE (_obj->sab, ASSOCSURFACEACTIONBODY,
                     previous_evaluation_status, BS);
  CHK_SUBCLASS_H (_obj->sab, ASSOCSURFACEACTIONBODY, assocdep);
  // AcDbAssocPathBasedSurfaceActionBody
  CHK_ENTITY_TYPE (_obj, ASSOCEDGECHAMFERACTIONBODY, pbsab_status, BL);
  // AcDbAssocEdgeFilletChamferActionBody
  CHK_ENTITY_TYPE (_obj, ASSOCEDGECHAMFERACTIONBODY, class_version, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGECHAMFERACTIONBODY, has_base_face, B);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGECHAMFERACTIONBODY, num_handle_points, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGECHAMFERACTIONBODY, num_handle_vectors1, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGECHAMFERACTIONBODY, num_handle_vectors2, BL);
#endif
}
