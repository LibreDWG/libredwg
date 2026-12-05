// DEBUGGING
#define DWG_TYPE DWG_TYPE_ACIDCOMPLEXENTITY
#include "tests_common.c"

#ifdef DEBUG_CLASSES
static void
check_lines (dwg_object *obj, Dwg_ACIDCOMPLEXENTITY_line *lines,
             BITCODE_BL num)
{
  for (BITCODE_BL i = 0; lines && i < num; i++)
    {
      CHK_SUBCLASS_3RD (lines[i], ACIDCOMPLEXENTITY_line, start);
      CHK_SUBCLASS_3RD (lines[i], ACIDCOMPLEXENTITY_line, end);
      CHK_SUBCLASS_H (lines[i], ACIDCOMPLEXENTITY_line, ref);
    }
}

static void
check_circles (dwg_object *obj, Dwg_ACIDCOMPLEXENTITY_circle *circles,
               BITCODE_BL num)
{
  for (BITCODE_BL i = 0; circles && i < num; i++)
    {
      CHK_SUBCLASS_3RD (circles[i], ACIDCOMPLEXENTITY_circle, center);
      CHK_SUBCLASS_3RD (circles[i], ACIDCOMPLEXENTITY_circle, normal);
      CHK_SUBCLASS_TYPE (circles[i], ACIDCOMPLEXENTITY_circle, radius, BD);
    }
}

static void
check_arcs (dwg_object *obj, Dwg_ACIDCOMPLEXENTITY_arc *arcs, BITCODE_BL num)
{
  for (BITCODE_BL i = 0; arcs && i < num; i++)
    {
      CHK_SUBCLASS_3RD (arcs[i], ACIDCOMPLEXENTITY_arc, center);
      CHK_SUBCLASS_3RD (arcs[i], ACIDCOMPLEXENTITY_arc, normal);
      CHK_SUBCLASS_TYPE (arcs[i], ACIDCOMPLEXENTITY_arc, radius, BD);
      CHK_SUBCLASS_3RD (arcs[i], ACIDCOMPLEXENTITY_arc, ref_vector);
      CHK_SUBCLASS_TYPE (arcs[i], ACIDCOMPLEXENTITY_arc, angle, BD);
    }
}
#endif

void
api_process (dwg_object *obj)
{
#ifdef DEBUG_CLASSES
  int error;
  BITCODE_BL num_lines, num_circles, num_arcs;
  BITCODE_BL num_seg_lines, num_seg_circles, num_seg_arcs;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
  Dwg_Entity_ACIDCOMPLEXENTITY *_obj = dwg_object_to_ACIDCOMPLEXENTITY (obj);

  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_lines, BL);
  check_lines (obj, _obj->lines, num_lines);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_circles, BL);
  check_circles (obj, _obj->circles, num_circles);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_arcs, BL);
  check_arcs (obj, _obj->arcs, num_arcs);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_seg_lines, BL);
  check_lines (obj, _obj->seg_lines, num_seg_lines);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_seg_circles, BL);
  check_circles (obj, _obj->seg_circles, num_seg_circles);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_seg_arcs, BL);
  check_arcs (obj, _obj->seg_arcs, num_seg_arcs);
#endif
}
