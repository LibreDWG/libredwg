#define DWG_TYPE DWG_TYPE_ASSOCEDGEACTIONPARAM
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ASSOCACTIONPARAM_fields;
  /* AcDbAssocSingleDependencyActionParam */
  BITCODE_BL asdap_class_version;
  BITCODE_H dep;
  /* AcDbAssocEdgeActionParam */
  BITCODE_BL class_version;
  BITCODE_H param;
  BITCODE_B has_action;
  BITCODE_BL action_type;
  BITCODE_BL num_curves;
  Dwg_ASSOCEDGEACTIONPARAM_Curve *curves;

  dwg_obj_assocedgeactionparam *_obj
      = dwg_object_to_ASSOCEDGEACTIONPARAM (obj);

  CHK_ENTITY_TYPE (_obj, ASSOCEDGEACTIONPARAM, is_r2013, BS);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGEACTIONPARAM, aap_version, BL);
  CHK_ENTITY_UTF8TEXT (_obj, ASSOCEDGEACTIONPARAM, name);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGEACTIONPARAM, asdap_class_version, BL);
  CHK_ENTITY_H (_obj, ASSOCEDGEACTIONPARAM, dep);

  CHK_ENTITY_TYPE (_obj, ASSOCEDGEACTIONPARAM, class_version, BL);
  CHK_ENTITY_H (_obj, ASSOCEDGEACTIONPARAM, param);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGEACTIONPARAM, has_action, B);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGEACTIONPARAM, action_type, BL);
  CHK_ENTITY_TYPE (_obj, ASSOCEDGEACTIONPARAM, num_curves, BL);
  num_curves = _obj->num_curves;
  if (!dwg_dynapi_entity_value (_obj, "ASSOCEDGEACTIONPARAM", "curves",
                                &curves, NULL))
    fail ("ASSOCEDGEACTIONPARAM.curves");
  else
    for (BITCODE_BL i = 0; i < num_curves; i++)
      {
        CHK_SUBCLASS_TYPE (curves[i], ASSOCEDGEACTIONPARAM_Curve, type, BL);
        // 11 arc, 17 ellipse, 23 3d line segment
        CHK_SUBCLASS_3RD (curves[i], ASSOCEDGEACTIONPARAM_Curve, pt);
        CHK_SUBCLASS_3RD (curves[i], ASSOCEDGEACTIONPARAM_Curve, vec1);
        if (curves[i].type == 11 || curves[i].type == 17)
          {
            CHK_SUBCLASS_3RD (curves[i], ASSOCEDGEACTIONPARAM_Curve, vec2);
            CHK_SUBCLASS_TYPE (curves[i], ASSOCEDGEACTIONPARAM_Curve, radius,
                               BD);
            if (curves[i].type == 17)
              CHK_SUBCLASS_TYPE (curves[i], ASSOCEDGEACTIONPARAM_Curve,
                                 minor_radius, BD);
            CHK_SUBCLASS_TYPE (curves[i], ASSOCEDGEACTIONPARAM_Curve,
                               start_angle, BD);
            CHK_SUBCLASS_TYPE (curves[i], ASSOCEDGEACTIONPARAM_Curve,
                               end_angle, BD);
            CHK_SUBCLASS_TYPE (curves[i], ASSOCEDGEACTIONPARAM_Curve,
                               unknown_bd, BD);
          }
      }
}
