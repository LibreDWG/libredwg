// TODO DEBUGGING
#define DWG_TYPE DWG_TYPE_LSPOINTCOMPONENT
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BS component_version;
  BITCODE_BS component_type;
  BITCODE_T description;
  BITCODE_TF component_uid;
  BITCODE_BS class_version;
  BITCODE_H stroke_component;
  BITCODE_BL num_symbols;
  BITCODE_BL i;
  Dwg_LSPOINTCOMPONENT_symbol *symbols;
  BITCODE_B partial_strokes;
  BITCODE_B clip_partial;
  BITCODE_B allow_stretch;
  BITCODE_B partial_projected;
  BITCODE_B use_symbol_color;
  BITCODE_B use_symbol_weight;
  BITCODE_BS justification;
  BITCODE_BS rotation_type;
  BITCODE_BS vertex_mask;
  BITCODE_BD x_offset;
  BITCODE_BD y_offset;
  BITCODE_BD angle;
  BITCODE_BLd stroke_number;
  BITCODE_H symbol_component;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_obj_lspointcomponent *_obj = dwg_object_to_LSPOINTCOMPONENT (obj);

  CHK_ENTITY_TYPE (_obj, LSPOINTCOMPONENT, component_version, BS);
  CHK_ENTITY_TYPE (_obj, LSPOINTCOMPONENT, component_type, BS);
  CHK_ENTITY_UTF8TEXT (_obj, LSPOINTCOMPONENT, description);
  CHK_ENTITY_TYPE (_obj, LSPOINTCOMPONENT, component_uid, TF);
  CHK_ENTITY_TYPE (_obj, LSPOINTCOMPONENT, class_version, BS);
  CHK_ENTITY_H (_obj, LSPOINTCOMPONENT, stroke_component);
  CHK_ENTITY_TYPE (_obj, LSPOINTCOMPONENT, num_symbols, BL);
  if (!dwg_dynapi_entity_value (_obj, "LSPOINTCOMPONENT", "symbols", &symbols,
                                NULL))
    fail ("LSPOINTCOMPONENT.symbols");
  else
    for (i = 0; i < num_symbols; i++)
      {
        ok ("LSPOINTCOMPONENT.symbols[%d]", i);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol,
                           partial_strokes, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, clip_partial,
                           B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, allow_stretch,
                           B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol,
                           partial_projected, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol,
                           use_symbol_color, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol,
                           use_symbol_weight, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, justification,
                           BS);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, rotation_type,
                           BS);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, vertex_mask,
                           BS);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, x_offset, BD);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, y_offset, BD);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, angle, BD);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, stroke_number,
                           BLd);
        CHK_SUBCLASS_H (symbols[i], LSPOINTCOMPONENT_symbol, symbol_component);
      }
#endif
}
