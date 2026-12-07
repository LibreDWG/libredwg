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
  BITCODE_B b1;
  BITCODE_B b2;
  BITCODE_B b3;
  BITCODE_B b4;
  BITCODE_B b5;
  BITCODE_B b6;
  BITCODE_BS bs1;
  BITCODE_BS bs2;
  BITCODE_BS vertex_mask;
  BITCODE_BD bd1;
  BITCODE_BD bd2;
  BITCODE_BD bd3;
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
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, b1, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, b2, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, b3, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, b4, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, b5, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, b6, B);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, bs1, BS);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, bs2, BS);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, vertex_mask,
                           BS);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, bd1, BD);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, bd2, BD);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, bd3, BD);
        CHK_SUBCLASS_TYPE (symbols[i], LSPOINTCOMPONENT_symbol, stroke_number,
                           BLd);
        CHK_SUBCLASS_H (symbols[i], LSPOINTCOMPONENT_symbol, symbol_component);
      }
#endif
}
