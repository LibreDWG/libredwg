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
  BITCODE_BL num_logical_lines, num_logical_circles, num_logical_arcs;
  BITCODE_BL num_graphical_lines, num_graphical_circles, num_graphical_arcs;
  Dwg_Version_Type dwg_version = obj->parent->header.version;
  Dwg_Entity_ACIDCOMPLEXENTITY *_obj = dwg_object_to_ACIDCOMPLEXENTITY (obj);

  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_logical_lines, BL);
  check_lines (obj, _obj->logical_lines, num_logical_lines);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_logical_circles, BL);
  check_circles (obj, _obj->logical_circles, num_logical_circles);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_logical_arcs, BL);
  check_arcs (obj, _obj->logical_arcs, num_logical_arcs);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_graphical_lines, BL);
  check_lines (obj, _obj->graphical_lines, num_graphical_lines);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_graphical_circles, BL);
  check_circles (obj, _obj->graphical_circles, num_graphical_circles);
  CHK_ENTITY_TYPE (_obj, ACIDCOMPLEXENTITY, num_graphical_arcs, BL);
  check_arcs (obj, _obj->graphical_arcs, num_graphical_arcs);
#endif
}
