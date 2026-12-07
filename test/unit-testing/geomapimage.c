// debugging
#define DWG_TYPE DWG_TYPE_GEOMAPIMAGE
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error, isnew;
  BITCODE_BL i;
  BITCODE_BL class_version;
  BITCODE_3BD origin;
  BITCODE_3BD uvec;
  BITCODE_3BD vvec;
  BITCODE_2RD image_size;
  BITCODE_BS display_props;
  BITCODE_B clipping;
  BITCODE_RC brightness;
  BITCODE_RC contrast;
  BITCODE_RC fade;
  BITCODE_B clip_mode;
  BITCODE_BS clip_boundary_type;
  BITCODE_BL num_clip_verts;
  BITCODE_2RD *clip_verts;
  BITCODE_H imagedef;
  BITCODE_H imagedefreactor;
  BITCODE_BS geomap_class_version;
  BITCODE_H viewport;
  BITCODE_3BD image_bottom_left_pt;
  BITCODE_3BD attribution_pt;
  BITCODE_BD image_width;
  BITCODE_BD image_height;
  BITCODE_RC lod;
  BITCODE_RC resolution;
  BITCODE_RC map_type;
  BITCODE_3BD u_pixel;
  BITCODE_3BD v_pixel;
  BITCODE_RC geoimage_brightness;
  BITCODE_RC geoimage_contrast;
  BITCODE_RC geoimage_fade;
  BITCODE_B is_out_of_date;
  BITCODE_BL image_pixel_width;
  BITCODE_BL image_pixel_height;
  BITCODE_BL num_vertices;
  BITCODE_BL num_attribution_strings;
  BITCODE_CMC attribution_color;
  BITCODE_BD attribution_text_size;
  BITCODE_BS geomap_clip_boundary_type;
  BITCODE_BL num_geomap_clip_verts;
  BITCODE_2RD *geomap_clip_verts;
  BITCODE_H geomap_imagedef;

  Dwg_Version_Type dwg_version = obj->parent->header.version;
#ifdef DEBUG_CLASSES
  dwg_ent_geomapimage *_obj = dwg_object_to_GEOMAPIMAGE (obj);

  // AcDbRasterImage
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, class_version, BL);
  CHK_ENTITY_3RD (_obj, GEOMAPIMAGE, origin);
  CHK_ENTITY_3RD (_obj, GEOMAPIMAGE, uvec);
  CHK_ENTITY_3RD (_obj, GEOMAPIMAGE, vvec);
  CHK_ENTITY_2RD (_obj, GEOMAPIMAGE, image_size);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, display_props, BS);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, clipping, B);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, brightness, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, contrast, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, fade, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, clip_mode, B);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, clip_boundary_type, BS);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, num_clip_verts, BL);
  CHK_ENTITY_2DPOINTS (_obj, GEOMAPIMAGE, clip_verts, num_clip_verts);
  CHK_ENTITY_H (_obj, GEOMAPIMAGE, imagedef);
  CHK_ENTITY_H (_obj, GEOMAPIMAGE, imagedefreactor);
  // AcDbGeoMap
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, geomap_class_version, BS);
  CHK_ENTITY_H (_obj, GEOMAPIMAGE, viewport);
  CHK_ENTITY_3RD (_obj, GEOMAPIMAGE, image_bottom_left_pt);
  CHK_ENTITY_3RD (_obj, GEOMAPIMAGE, attribution_pt);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, image_width, BD);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, image_height, BD);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, lod, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, resolution, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, map_type, RC);
  CHK_ENTITY_3RD (_obj, GEOMAPIMAGE, u_pixel);
  CHK_ENTITY_3RD (_obj, GEOMAPIMAGE, v_pixel);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, geoimage_brightness, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, geoimage_contrast, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, geoimage_fade, RC);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, is_out_of_date, B);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, image_pixel_width, BL);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, image_pixel_height, BL);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, num_vertices, BL);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, num_attribution_strings, BL);
  CHK_ENTITY_CMC (_obj, GEOMAPIMAGE, attribution_color);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, attribution_text_size, BD);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, geomap_clip_boundary_type, BS);
  CHK_ENTITY_TYPE (_obj, GEOMAPIMAGE, num_geomap_clip_verts, BL);
  CHK_ENTITY_2DPOINTS (_obj, GEOMAPIMAGE, geomap_clip_verts,
                       num_geomap_clip_verts);
  CHK_ENTITY_H (_obj, GEOMAPIMAGE, geomap_imagedef);
#endif
}
