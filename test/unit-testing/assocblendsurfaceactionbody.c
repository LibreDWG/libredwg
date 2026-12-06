// unstable. no coverage
#define DWG_TYPE DWG_TYPE_ASSOCBLENDSURFACEACTIONBODY
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCPATHBASEDSURFACEACTIONBODY_fields;
  BITCODE_H *deps;
  // AcDbAssocBlendSurfaceActionBody
  BITCODE_BL class_version;
  BITCODE_B simplify;
  BITCODE_B b2;
  BITCODE_B solid;
  BITCODE_B has_coplanar_point;
  BITCODE_B has_coplanar_direction;
  BITCODE_BS quality;
  BITCODE_BS drive_mode;
  BITCODE_3BD coplanar_point;
  BITCODE_3BD coplanar_direction;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_assocblendsurfaceactionbody *_obj
      = dwg_object_to_ASSOCBLENDSURFACEACTIONBODY (obj);

  // ASSOCACTIONBODY:
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, aab_version, BL);
  CHK_ASSOCPARAMBASEDACTIONBODY (ASSOCBLENDSURFACEACTIONBODY);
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
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, pbsab_status, BL);

  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, class_version, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, simplify, B);
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, b2, B);
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, solid, B);
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, quality, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, has_coplanar_point, B);
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, has_coplanar_direction,
                   B);
  CHK_ENTITY_TYPE (_obj, ASSOCBLENDSURFACEACTIONBODY, drive_mode, BS);
  CHK_ENTITY_3RD (_obj, ASSOCBLENDSURFACEACTIONBODY, coplanar_point);
  CHK_ENTITY_3RD (_obj, ASSOCBLENDSURFACEACTIONBODY, coplanar_direction);
}
