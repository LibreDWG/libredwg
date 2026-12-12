// unstable
#define DWG_TYPE DWG_TYPE_MTEXTATTRIBUTEOBJECTCONTEXTDATA
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  ANNOTSCALEOBJECTCONTEXTDATA_fields;
  BITCODE_BS horizontal_mode;
  BITCODE_BD rotation;
  BITCODE_2RD ins_pt;
  BITCODE_2RD alignment_pt;
  // MTEXTATTR
  BITCODE_B enable_context;
  Dwg_Object_MTEXTOBJECTCONTEXTDATA mtext;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
  dwg_obj_mtextattributeobjectcontextdata *_obj
      = dwg_object_to_MTEXTATTRIBUTEOBJECTCONTEXTDATA (obj);

  CHK_ENTITY_TYPE (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, class_version, BS);
  CHK_ENTITY_TYPE (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, is_default, B);
  CHK_ENTITY_H (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, scale);

  CHK_ENTITY_TYPE (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, horizontal_mode, BS);
  CHK_ENTITY_TYPE (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, rotation, BD);
  CHK_ENTITY_2RD (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, ins_pt);
  CHK_ENTITY_2RD (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, alignment_pt);

  CHK_ENTITY_TYPE (_obj, MTEXTATTRIBUTEOBJECTCONTEXTDATA, enable_context, B);
  if (_obj->enable_context)
    {
      CHK_SUBCLASS_TYPE (_obj->mtext, MTEXTOBJECTCONTEXTDATA, class_version,
                         BS);
      CHK_SUBCLASS_H (_obj->mtext, MTEXTOBJECTCONTEXTDATA, scale);
      CHK_SUBCLASS_TYPE (_obj->mtext, MTEXTOBJECTCONTEXTDATA, attachment, BL);
      CHK_SUBCLASS_3RD (_obj->mtext, MTEXTOBJECTCONTEXTDATA, x_axis_dir);
      CHK_SUBCLASS_3RD (_obj->mtext, MTEXTOBJECTCONTEXTDATA, ins_pt);
      CHK_SUBCLASS_TYPE (_obj->mtext, MTEXTOBJECTCONTEXTDATA, extents_height,
                         BD);
      CHK_SUBCLASS_TYPE (_obj->mtext, MTEXTOBJECTCONTEXTDATA, column_type, BL);
    }
}
