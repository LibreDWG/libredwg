#define DWG_TYPE DWG_TYPE_XRECORD
#include "tests_common.c"

void
api_process (dwg_object *obj)
{
  int error;
  BITCODE_BL xdata_size;
  BITCODE_BS cloning;
  BITCODE_BL num_xdata;
  Dwg_Resbuf *xdata;
  BITCODE_H parent;
  BITCODE_BL num_objid_handles;
  BITCODE_H *objid_handles;

  dwg_obj_xrecord *xrecord = dwg_object_to_XRECORD (obj);

  CHK_ENTITY_TYPE (xrecord, XRECORD, xdata_size,
                   BL); // called num_databytes in old API
  CHK_ENTITY_TYPE (xrecord, XRECORD, cloning, BS);
  CHK_ENTITY_TYPE_W_OBJ (xrecord, XRECORD, num_xdata, BL);
  // CHK_ENTITY_TYPE_W_OBJ (xrecord, XRECORD, xdata, TV);
  if (!dwg_dynapi_entity_value (xrecord, "XRECORD", "xdata", &xdata, NULL))
    fail ("dwg_dynapi_entity_value");
  if (xdata == xrecord->xdata)
    pass ();
  else
    fail ("xrecord->xdata[0]");
  // one array, and linked by nextrb
  if (xdata)
    {
      BITCODE_BL i = 0;
      for (const Dwg_Resbuf *rb = xdata; rb; rb = rb->nextrb, i++)
        {
          if (i >= num_xdata || rb != &xdata[i])
            {
              fail ("xrecord->xdata[%u]", (unsigned)i);
              break;
            }
        }
      if (i == num_xdata)
        pass ();
      else
        fail ("xrecord->xdata: %u of num_xdata %u", (unsigned)i,
              (unsigned)num_xdata);
    }
  CHK_ENTITY_TYPE_W_OBJ (xrecord, XRECORD, num_objid_handles, BL);
  CHK_ENTITY_HV (xrecord, XRECORD, objid_handles, num_objid_handles);
}
