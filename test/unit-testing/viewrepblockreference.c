// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_VIEWREPBLOCKREFERENCE
#include "tests_common.c"

/* AcDbViewRepBlockReference. An INSERT with its own class name, and the
   viewport of its view rep, the owner_viewport_id. */
void
api_process (dwg_object *obj)
{
  int error;
  dwg_point_3d ins_pt, extrusion, scale;
  double rotation;
  BITCODE_BB scale_flag;
  BITCODE_B has_attribs;
  BITCODE_BL num_owned;
  BITCODE_H block_header, first_attrib, last_attrib, seqend, *attribs;
  BITCODE_H viewport;

  Dwg_Version_Type version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  Dwg_Entity_VIEWREPBLOCKREFERENCE *_obj
      = dwg_object_to_VIEWREPBLOCKREFERENCE (obj);

  CHK_ENTITY_3RD (_obj, VIEWREPBLOCKREFERENCE, ins_pt);
  CHK_ENTITY_3RD (_obj, VIEWREPBLOCKREFERENCE, scale);
  CHK_ENTITY_TYPE (_obj, VIEWREPBLOCKREFERENCE, rotation, BD);
  CHK_ENTITY_MAX (_obj, VIEWREPBLOCKREFERENCE, rotation, BD, MAX_ANGLE);
  CHK_ENTITY_3RD (_obj, VIEWREPBLOCKREFERENCE, extrusion);
  CHK_ENTITY_TYPE (_obj, VIEWREPBLOCKREFERENCE, scale_flag, BB);
  CHK_ENTITY_TYPE (_obj, VIEWREPBLOCKREFERENCE, has_attribs, B);
  if (version >= R_2004)
    {
      CHK_ENTITY_TYPE (_obj, VIEWREPBLOCKREFERENCE, num_owned, BL);
    }

  CHK_ENTITY_H (_obj, VIEWREPBLOCKREFERENCE, block_header);
  if (_obj->has_attribs)
    {
      if (version <= R_2000)
        {
          CHK_ENTITY_H (_obj, VIEWREPBLOCKREFERENCE, first_attrib);
          CHK_ENTITY_H (_obj, VIEWREPBLOCKREFERENCE, last_attrib);
        }
      if (version >= R_2004)
        {
          CHK_ENTITY_HV (_obj, VIEWREPBLOCKREFERENCE, attribs, num_owned);
        }
      CHK_ENTITY_H (_obj, VIEWREPBLOCKREFERENCE, seqend);
    }
  CHK_ENTITY_H (_obj, VIEWREPBLOCKREFERENCE, viewport);
#endif
}
