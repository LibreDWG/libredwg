/* ANSI-C code produced by gperf version 3.2 */
/* Command-line: gperf --output-file src/dxfclasses.tmp.c src/dxfclasses.in  */
/* Computed positions: -k'2,6,10,14,21' */

#if !((' ' == 32) && ('!' == 33) && ('"' == 34) && ('#' == 35) \
      && ('%' == 37) && ('&' == 38) && ('\'' == 39) && ('(' == 40) \
      && (')' == 41) && ('*' == 42) && ('+' == 43) && (',' == 44) \
      && ('-' == 45) && ('.' == 46) && ('/' == 47) && ('0' == 48) \
      && ('1' == 49) && ('2' == 50) && ('3' == 51) && ('4' == 52) \
      && ('5' == 53) && ('6' == 54) && ('7' == 55) && ('8' == 56) \
      && ('9' == 57) && (':' == 58) && (';' == 59) && ('<' == 60) \
      && ('=' == 61) && ('>' == 62) && ('?' == 63) && ('A' == 65) \
      && ('B' == 66) && ('C' == 67) && ('D' == 68) && ('E' == 69) \
      && ('F' == 70) && ('G' == 71) && ('H' == 72) && ('I' == 73) \
      && ('J' == 74) && ('K' == 75) && ('L' == 76) && ('M' == 77) \
      && ('N' == 78) && ('O' == 79) && ('P' == 80) && ('Q' == 81) \
      && ('R' == 82) && ('S' == 83) && ('T' == 84) && ('U' == 85) \
      && ('V' == 86) && ('W' == 87) && ('X' == 88) && ('Y' == 89) \
      && ('Z' == 90) && ('[' == 91) && ('\\' == 92) && (']' == 93) \
      && ('^' == 94) && ('_' == 95) && ('a' == 97) && ('b' == 98) \
      && ('c' == 99) && ('d' == 100) && ('e' == 101) && ('f' == 102) \
      && ('g' == 103) && ('h' == 104) && ('i' == 105) && ('j' == 106) \
      && ('k' == 107) && ('l' == 108) && ('m' == 109) && ('n' == 110) \
      && ('o' == 111) && ('p' == 112) && ('q' == 113) && ('r' == 114) \
      && ('s' == 115) && ('t' == 116) && ('u' == 117) && ('v' == 118) \
      && ('w' == 119) && ('x' == 120) && ('y' == 121) && ('z' == 122) \
      && ('{' == 123) && ('|' == 124) && ('}' == 125) && ('~' == 126))
/* The character set is not based on ISO-646.  */
#error "gperf generated tables don't work with this execution character set. Please report a bug to <bug-gperf@gnu.org>."
#endif

#line 1 "src/dxfclasses.in"
// -*- mode: c -*-
/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2020 Free Software Foundation, Inc.                        */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * dxfclasses.c: create classes, lookup the initial class values from its DXF name.
 *               generated via gperf from dxfclasses.in
 *
 * written Reini Urban
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>
#include "config.h"
#include "dwg.h"
#include "common.h"

#ifdef __cplusplus
extern "C"
{
#endif

// other imports
int dwg_add_class (Dwg_Data *restrict dwg, const char *const restrict dxfname,
                   const char *const restrict cppname,
                   const char *const restrict appname, const bool is_entity);
// export
EXPORT int dwg_require_class (Dwg_Data *restrict dwg,
                              const char *const restrict dxfname,
                              const size_t len);

#ifdef __cplusplus
}
#endif

// v3.1 changed len type from unsigned int to size_t (gperf d519d1a821511eaa22eae6d9019a548aea21e6)
static const struct Dwg_DXFClass *in_word_set (const char *str, size_t len);

enum apptypes
{
  ODBXCLASS,
  ODBX_OR_A2000CLASS,
  A2000CLASS,
  SCENEOECLASS,
  ISMCLASS,
  EXPRESSCLASS,
  POINTCLOUDCLASS,
  DGNLSCLASS,
  AEC60CLASS,
  SPECIALCLASS,
  NanoSPDSCLASS,
};
#define ODBX ODBXCLASS
#define ISM ISMCLASS
#define SCENEOE SCENEOECLASS
#define EXPRESS EXPRESSCLASS
#define POINTCLOUD POINTCLOUDCLASS
#define DGNLS DGNLSCLASS
#define AEC60 AEC60CLASS
#define SPECIAL SPECIALCLASS
#define NanoSPDS NanoSPDSCLASS
//%null-strings

#line 83 "src/dxfclasses.in"
struct Dwg_DXFClass {int name; const char *const cppname; unsigned apptype:4; unsigned isent:1;};

GCC46_DIAG_IGNORE(-Wmissing-field-initializers);

#define TOTAL_KEYWORDS 288
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 46
#define MIN_HASH_VALUE 4
#define MAX_HASH_VALUE 969
/* maximum key range = 966, duplicates = 0 */

#ifdef __GNUC__
__inline
#else
#ifdef __cplusplus
inline
#endif
#endif
static unsigned int
hash (const char *str, size_t len)
{
  static const unsigned short asso_values[] =
    {
      970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
      970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
      970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
      970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
      970, 970, 970, 970, 970, 970, 970, 970, 970, 970,
        5,   0, 970, 970, 970, 970, 970, 970, 970, 970,
      970, 970, 970, 970, 970,   0, 225,   5, 195,  10,
      275, 330, 100,  15,  40,  50, 115, 285,  65,  50,
       65, 970, 105,   5, 170, 300, 220,  55, 180, 375,
        5, 970, 970, 970, 970,   0, 970,   0, 970,   0,
      970,   0, 970, 970, 970,   0, 970, 970, 970, 970,
      970,   0,   0, 970, 970, 970,   0, 970, 970, 970,
      970, 970, 970, 970, 970, 970, 970, 970
    };
  unsigned int hval = len & UINT_MAX;

  switch (hval)
    {
      default:
        hval += asso_values[(unsigned char)str[20]];
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (__STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
      [[fallthrough]];
#elif (defined __GNUC__ && __GNUC__ >= 7) || (defined __clang__ && __clang_major__ >= 10)
      __attribute__ ((__fallthrough__));
#endif
      /*FALLTHROUGH*/
      case 20:
      case 19:
      case 18:
      case 17:
      case 16:
      case 15:
      case 14:
        hval += asso_values[(unsigned char)str[13]];
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (__STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
      [[fallthrough]];
#elif (defined __GNUC__ && __GNUC__ >= 7) || (defined __clang__ && __clang_major__ >= 10)
      __attribute__ ((__fallthrough__));
#endif
      /*FALLTHROUGH*/
      case 13:
      case 12:
      case 11:
      case 10:
        hval += asso_values[(unsigned char)str[9]];
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (__STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
      [[fallthrough]];
#elif (defined __GNUC__ && __GNUC__ >= 7) || (defined __clang__ && __clang_major__ >= 10)
      __attribute__ ((__fallthrough__));
#endif
      /*FALLTHROUGH*/
      case 9:
      case 8:
      case 7:
      case 6:
        hval += asso_values[(unsigned char)str[5]];
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (__STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
      [[fallthrough]];
#elif (defined __GNUC__ && __GNUC__ >= 7) || (defined __clang__ && __clang_major__ >= 10)
      __attribute__ ((__fallthrough__));
#endif
      /*FALLTHROUGH*/
      case 5:
      case 4:
      case 3:
      case 2:
        hval += asso_values[(unsigned char)str[1]];
        break;
    }
  return hval;
}

struct stringpool_t
  {
    char stringpool_str4[sizeof("Wall")];
    char stringpool_str5[sizeof("HATCH")];
    char stringpool_str6[sizeof("Format")];
    char stringpool_str9[sizeof("DATATABLE")];
    char stringpool_str10[sizeof("SCALE")];
    char stringpool_str13[sizeof("AcDbGeoMapDef")];
    char stringpool_str14[sizeof("MESH")];
    char stringpool_str16[sizeof("spdsRelationMark")];
    char stringpool_str19[sizeof("McDbContainer2")];
    char stringpool_str20[sizeof("LIGHT")];
    char stringpool_str21[sizeof("LAYER_INDEX")];
    char stringpool_str23[sizeof("MATERIAL")];
    char stringpool_str25[sizeof("TABLESTYLE")];
    char stringpool_str27[sizeof("TABLECONTENT")];
    char stringpool_str28[sizeof("DIMASSOC")];
    char stringpool_str30[sizeof("ACSH_CONE_CLASS")];
    char stringpool_str41[sizeof("ACDBVIEWREP")];
    char stringpool_str44[sizeof("ACDBASSOCEDGEACTIONPARAM")];
    char stringpool_str46[sizeof("ACDBVIEWREPIMAGE")];
    char stringpool_str47[sizeof("LSDEFINITION")];
    char stringpool_str49[sizeof("ACDBVIEWREPSTANDARD")];
    char stringpool_str55[sizeof("ACDBASSOCEDGECHAMFERACTIONBODY")];
    char stringpool_str61[sizeof("mcsDbObject")];
    char stringpool_str72[sizeof("SWEPTSURFACE")];
    char stringpool_str75[sizeof("ACDBASSOCACTION")];
    char stringpool_str79[sizeof("ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY")];
    char stringpool_str80[sizeof("ACDBASSOCACTIONPARAM")];
    char stringpool_str81[sizeof("ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY")];
    char stringpool_str85[sizeof("ACDBNOTETEMPLATEDATA")];
    char stringpool_str86[sizeof("ACSH_WEDGE_CLASS")];
    char stringpool_str91[sizeof("ACSH_SWEEP_CLASS")];
    char stringpool_str94[sizeof("ACSH_CYLINDER_CLASS")];
    char stringpool_str95[sizeof("ACDBSECTIONVIEWSTYLE")];
    char stringpool_str97[sizeof("ACDBREDIRECTIONSSTREAM")];
    char stringpool_str99[sizeof("ACDBASSOCPATHACTIONPARAM")];
    char stringpool_str101[sizeof("ACSH_SUBENT_MATERIAL_CLASS")];
    char stringpool_str106[sizeof("ACDBASSOCPERSSUBENTMANAGER")];
    char stringpool_str107[sizeof("ACDBASSOCOFFSETSURFACEACTIONBODY")];
    char stringpool_str108[sizeof("ACDBASSOCCOMPOUNDACTIONPARAM")];
    char stringpool_str109[sizeof("ACDBASSOCALIGNEDDIMACTIONBODY")];
    char stringpool_str110[sizeof("ACDBASSOC3POINTANGULARDIMACTIONBODY")];
    char stringpool_str112[sizeof("PARTIAL_VIEWING_FILTER")];
    char stringpool_str113[sizeof("ROTATIONPARAMETERENTITY")];
    char stringpool_str117[sizeof("ACDBVIEWREPORIENTATION")];
    char stringpool_str120[sizeof("ACDBVIEWREPORIENTATIONDEF")];
    char stringpool_str122[sizeof("ACDBASSOCEXTENDSURFACEACTIONBODY")];
    char stringpool_str126[sizeof("ACDBASSOCPLANESURFACEACTIONBODY")];
    char stringpool_str127[sizeof("NOTEPOSITION")];
    char stringpool_str128[sizeof("SORTENTSTABLE")];
    char stringpool_str131[sizeof("ACDBASSOCINVENTORPERSSUBENTIDMANAGER")];
    char stringpool_str132[sizeof("PLANESURFACE")];
    char stringpool_str133[sizeof("ACDBPOINTPATH")];
    char stringpool_str136[sizeof("SECTIONLINE")];
    char stringpool_str137[sizeof("ACDBASSOCASMBODYACTIONPARAM")];
    char stringpool_str138[sizeof("ARC_DIMENSION")];
    char stringpool_str139[sizeof("LIGHTLIST")];
    char stringpool_str140[sizeof("ACSH_LOFT_CLASS")];
    char stringpool_str141[sizeof("ACDBASSOCNETWORK")];
    char stringpool_str143[sizeof("SPATIAL_INDEX")];
    char stringpool_str145[sizeof("RASTERVARIABLES")];
    char stringpool_str148[sizeof("ACSH_SUBENT_COLOR_CLASS")];
    char stringpool_str154[sizeof("FLIPPARAMETERENTITY")];
    char stringpool_str155[sizeof("ACDBASSOCORDINATEDIMACTIONBODY")];
    char stringpool_str156[sizeof("ACDBASSOCOBJECTACTIONPARAM")];
    char stringpool_str157[sizeof("ACDBASSOCREFTABLEACTIONBODY")];
    char stringpool_str158[sizeof("ACDBASSOCNETWORKSURFACEACTIONBODY")];
    char stringpool_str161[sizeof("BLOCKSCALEACTION")];
    char stringpool_str163[sizeof("ACDBVIEWREPFUSIONSOURCE")];
    char stringpool_str165[sizeof("ACDBASSOCEXTERNALPERSSUBENTIDHOLDER")];
    char stringpool_str168[sizeof("ACDBASSOCOSNAPPOINTREFACTIONPARAM")];
    char stringpool_str169[sizeof("ACDBVIEWREPPROJECTIONDEF")];
    char stringpool_str172[sizeof("ACDBASSOCLOFTEDSURFACEACTIONBODY")];
    char stringpool_str175[sizeof("RTEXT")];
    char stringpool_str176[sizeof("LAYOUT")];
    char stringpool_str178[sizeof("ACSH_HISTORY_CLASS")];
    char stringpool_str184[sizeof("POSITIONMARKER")];
    char stringpool_str191[sizeof("DRAWINGVIEW")];
    char stringpool_str195[sizeof("ACAD_TABLE")];
    char stringpool_str196[sizeof("ACSH_TORUS_CLASS")];
    char stringpool_str199[sizeof("SPATIAL_FILTER")];
    char stringpool_str201[sizeof("RAPIDRTRENDERSETTINGS")];
    char stringpool_str202[sizeof("PLOTSETTINGS")];
    char stringpool_str204[sizeof("ACDBDETAILVIEWSTYLE")];
    char stringpool_str210[sizeof("ACDBVIEWREPBLOCKREFERENCE")];
    char stringpool_str214[sizeof("LSINTERNALCOMPONENT")];
    char stringpool_str215[sizeof("ACDBASSOCTRIMSURFACEACTIONBODY")];
    char stringpool_str216[sizeof("ACDBASSOCPATCHSURFACEACTIONBODY")];
    char stringpool_str217[sizeof("XRECORD")];
    char stringpool_str220[sizeof("BLOCKPROPERTIESTABLE")];
    char stringpool_str226[sizeof("ACDBASSOCSWEPTSURFACEACTIONBODY")];
    char stringpool_str229[sizeof("OLE2FRAME")];
    char stringpool_str231[sizeof("RENDERENTRY")];
    char stringpool_str234[sizeof("ACDBMOTIONPATH")];
    char stringpool_str237[sizeof("ACDBREFERENCEDATA")];
    char stringpool_str241[sizeof("ACDBASSOCCOORDSYSTEMACTIONPARAM")];
    char stringpool_str242[sizeof("ACDBVIEWREPDETAILDEFINITION")];
    char stringpool_str245[sizeof("ACDBPLACEHOLDER")];
    char stringpool_str246[sizeof("ACDBASSOCDIMDEPENDENCYBODY")];
    char stringpool_str247[sizeof("ACSH_SPHERE_CLASS")];
    char stringpool_str248[sizeof("ACSH_REVOLVE_CLASS")];
    char stringpool_str249[sizeof("LSSTROKEPATTERNCOMPONENT")];
    char stringpool_str250[sizeof("ACSH_BREP_CLASS")];
    char stringpool_str254[sizeof("ACSH_BOX_CLASS")];
    char stringpool_str256[sizeof("VISUALSTYLE")];
    char stringpool_str259[sizeof("ACDBVIEWREPMODELPLANEDEF")];
    char stringpool_str260[sizeof("BLOCKLINEARGRIP")];
    char stringpool_str261[sizeof("DWFUNDERLAY")];
    char stringpool_str262[sizeof("ACDBVIEWREPMODELSPACESOURCE")];
    char stringpool_str263[sizeof("ACSH_BOOLEAN_CLASS")];
    char stringpool_str264[sizeof("ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str266[sizeof("ACDBCENTERMARKPATTERNACTIONBODY")];
    char stringpool_str269[sizeof("ACDBPOINTCLOUD")];
    char stringpool_str270[sizeof("ACDBASSOCVIEWSYMBOLACTIONPARAM")];
    char stringpool_str271[sizeof("ACDBPOINTCLOUDEX")];
    char stringpool_str272[sizeof("ACDBPOINTCLOUDDEF")];
    char stringpool_str273[sizeof("ACDBASSOCALIGNEDIMACTIONBODY")];
    char stringpool_str274[sizeof("ACDBPOINTCLOUDDEFEX")];
    char stringpool_str275[sizeof("ACDBPOINTCLOUDDEF_EX")];
    char stringpool_str277[sizeof("ACDBPOINTCLOUDCOLORMAP")];
    char stringpool_str278[sizeof("ACDBASSOCPARTSLISTACTIONBODY")];
    char stringpool_str280[sizeof("ACDBPOINTCLOUDDEF_REACTOR")];
    char stringpool_str281[sizeof("PARTIAL_VIEWING_INDEX")];
    char stringpool_str282[sizeof("DBCOLOR")];
    char stringpool_str283[sizeof("ACDBPOINTCLOUDDEF_REACTOR_EX")];
    char stringpool_str288[sizeof("ACDBASSOCPOINTREFACTIONPARAM")];
    char stringpool_str289[sizeof("ACDBASSOCDEPENDENCY")];
    char stringpool_str290[sizeof("IMAGE")];
    char stringpool_str293[sizeof("ACDBASSOCPOSITIONENTITYACTIONBODY")];
    char stringpool_str297[sizeof("ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER")];
    char stringpool_str298[sizeof("spdsLevelMark")];
    char stringpool_str303[sizeof("SUN")];
    char stringpool_str304[sizeof("BLOCKPOLARPARAMETER")];
    char stringpool_str308[sizeof("ACSH_CHAMFER_CLASS")];
    char stringpool_str309[sizeof("ACDBASSOCFACEACTIONPARAM")];
    char stringpool_str312[sizeof("SURFACE")];
    char stringpool_str313[sizeof("BLOCKSTRETCHACTION")];
    char stringpool_str314[sizeof("ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str317[sizeof("LAYOUTPRINTCONFIG")];
    char stringpool_str318[sizeof("ACDBIDWSTREAM")];
    char stringpool_str319[sizeof("ACDBASSOCROTATEDDIMACTIONBODY")];
    char stringpool_str321[sizeof("BLOCKXYGRIP")];
    char stringpool_str322[sizeof("WIPEOUT")];
    char stringpool_str325[sizeof("ACDBVIEWREPINVENTORSOURCE")];
    char stringpool_str326[sizeof("BLOCKALIGNEDCONSTRAINTPARAMETER")];
    char stringpool_str327[sizeof("ACDBASSOCBOOLOPERACTIONBODY")];
    char stringpool_str328[sizeof("MENTALRAYRENDERSETTINGS")];
    char stringpool_str329[sizeof("ACDBASSOCEDGEFILLETACTIONBODY")];
    char stringpool_str331[sizeof("ACDBASSOCVERTEXACTIONPARAM")];
    char stringpool_str332[sizeof("ACDBASSOCFILLETSURFACEACTIONBODY")];
    char stringpool_str333[sizeof("BLOCKPOLARSTRETCHACTION")];
    char stringpool_str336[sizeof("AEC_REFEDIT_STATUS_TRACKER")];
    char stringpool_str338[sizeof("ACDBVIEWREPSECTIONDEFINITION")];
    char stringpool_str340[sizeof("ACDBASSOCBENDIDACTIONBODY")];
    char stringpool_str342[sizeof("ACDBASSOCBENDNODEACTIONBODY")];
    char stringpool_str343[sizeof("ACDB_ALDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str346[sizeof("VBA_PROJECT")];
    char stringpool_str347[sizeof("ACDBVIEWREPSOURCE")];
    char stringpool_str348[sizeof("ACIDBLOCKREFERENCE")];
    char stringpool_str349[sizeof("LSCOMPOUNDCOMPONENT")];
    char stringpool_str350[sizeof("ACDBVIEWREPSOURCEMGR")];
    char stringpool_str352[sizeof("RENDERGLOBAL")];
    char stringpool_str353[sizeof("TABLEGEOMETRY")];
    char stringpool_str354[sizeof("EXACXREFPANELOBJECT")];
    char stringpool_str355[sizeof("BLOCKLINEARPARAMETER")];
    char stringpool_str358[sizeof("BLOCKDIAMETRICCONSTRAINTPARAMETER")];
    char stringpool_str359[sizeof("BLOCKHORIZONTALCONSTRAINTPARAMETER")];
    char stringpool_str361[sizeof("ACDBASSOCBALLOONACTIONBODY")];
    char stringpool_str362[sizeof("LSSYMBOLCOMPONENT")];
    char stringpool_str363[sizeof("NPOCOLLECTION")];
    char stringpool_str364[sizeof("BLOCKPOLARGRIP")];
    char stringpool_str368[sizeof("BLOCKALIGNMENTGRIP")];
    char stringpool_str369[sizeof("BLOCKPOINTPARAMETER")];
    char stringpool_str372[sizeof("ACDBASSOCRESTOREENTITYSTATEACTIONBODY")];
    char stringpool_str374[sizeof("ACDB_LEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str376[sizeof("BLOCKANGULARCONSTRAINTPARAMETER")];
    char stringpool_str378[sizeof("ACSH_PYRAMID_CLASS")];
    char stringpool_str379[sizeof("ACDBCENTERLINEACTIONBODY")];
    char stringpool_str381[sizeof("LSPOINTCOMPONENT")];
    char stringpool_str383[sizeof("ACDBCURVEPATH")];
    char stringpool_str384[sizeof("ACDBIDWVERSION")];
    char stringpool_str394[sizeof("ACDBVIEWREPCUTDEFINITION")];
    char stringpool_str395[sizeof("ACDBSMARTCENTERACTIONBODY")];
    char stringpool_str396[sizeof("ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER")];
    char stringpool_str399[sizeof("ACDBSMARTCENTERACTIONBODYBASE")];
    char stringpool_str400[sizeof("ACSH_EXTRUSION_CLASS")];
    char stringpool_str401[sizeof("PDFUNDERLAY")];
    char stringpool_str402[sizeof("BLOCKVERTICALCONSTRAINTPARAMETER")];
    char stringpool_str411[sizeof("ACDBASSOCVIEWREPACTIONBODY")];
    char stringpool_str412[sizeof("ACDBASSOCVIEWREPACTIONPARAM")];
    char stringpool_str414[sizeof("ACDBASSOCARRAYPOLARPARAMETERS")];
    char stringpool_str415[sizeof("ACDBASSOCARRAYMODIFYACTIONBODY")];
    char stringpool_str416[sizeof("SOLID_BACKGROUND")];
    char stringpool_str419[sizeof("ACDBCENTERMARKACTIONBODY")];
    char stringpool_str421[sizeof("ACDBSYMODELSPACEVIEWSELSET")];
    char stringpool_str422[sizeof("ACSH_FILLET_CLASS")];
    char stringpool_str427[sizeof("ACDBEDGEEXTENSIONACTIONBODY")];
    char stringpool_str432[sizeof("RENDERENVIRONMENT")];
    char stringpool_str434[sizeof("ACDBASSOCVIEWSTYLEACTIONPARAM")];
    char stringpool_str436[sizeof("MULTILEADER")];
    char stringpool_str442[sizeof("ACDB_TEXTOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str448[sizeof("ACDB_RADIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str450[sizeof("LWPOLYLINE")];
    char stringpool_str453[sizeof("DICTIONARYVAR")];
    char stringpool_str455[sizeof("BLOCKFLIPACTION")];
    char stringpool_str463[sizeof("ACDBASSOCVIEWREPHATCHMANAGER")];
    char stringpool_str464[sizeof("ACDBDICTIONARYWDFLT")];
    char stringpool_str465[sizeof("BLOCKMOVEACTION")];
    char stringpool_str467[sizeof("ACDBASSOCVIEWREPHATCHACTIONPARAM")];
    char stringpool_str471[sizeof("ACDBASSOCBLENDSURFACEACTIONBODY")];
    char stringpool_str477[sizeof("CELLSTYLEMAP")];
    char stringpool_str478[sizeof("IDBUFFER")];
    char stringpool_str480[sizeof("ACDBASSOCARRAYMODIFYPARAMETERS")];
    char stringpool_str483[sizeof("CONTEXTDATAMANAGER")];
    char stringpool_str484[sizeof("ACDB_BLKREFOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str485[sizeof("BLOCKRADIALCONSTRAINTPARAMETER")];
    char stringpool_str486[sizeof("ACAD_EVALUATION_GRAPH")];
    char stringpool_str487[sizeof("BLOCKROTATIONPARAMETER")];
    char stringpool_str488[sizeof("IMAGEDEF")];
    char stringpool_str489[sizeof("RAPIDRTRENDERENVIRONMENT")];
    char stringpool_str490[sizeof("ACDBASSOCVIEWBORDERACTIONPARAM")];
    char stringpool_str493[sizeof("ACDBASSOCFDMLEADERACTIONBODY")];
    char stringpool_str495[sizeof("BLOCKLINEARCONSTRAINTPARAMETER")];
    char stringpool_str498[sizeof("ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str499[sizeof("ARCALIGNEDTEXT")];
    char stringpool_str503[sizeof("ACDBFUSIONBULLETIN")];
    char stringpool_str508[sizeof("ACDBBLOCKPARAMDEPENDENCYBODY")];
    char stringpool_str510[sizeof("ACAD_PROXY_OBJECT_WRAPPER")];
    char stringpool_str512[sizeof("MLEADERSTYLE")];
    char stringpool_str513[sizeof("DWFDEFINITION")];
    char stringpool_str518[sizeof("ACDBASSOCARRAYPATHPARAMETERS")];
    char stringpool_str521[sizeof("BLOCKARRAYACTION")];
    char stringpool_str525[sizeof("POINTPARAMETERENTITY")];
    char stringpool_str526[sizeof("LINEARPARAMETERENTITY")];
    char stringpool_str533[sizeof("LOFTEDSURFACE")];
    char stringpool_str536[sizeof("DGNUNDERLAY")];
    char stringpool_str538[sizeof("ACDB_DMDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str539[sizeof("ACDBASSOCREVOLVEDSURFACEACTIONBODY")];
    char stringpool_str543[sizeof("BLOCKALIGNMENTPARAMETER")];
    char stringpool_str544[sizeof("ACDBASSOCVIEWLABELACTIONPARAM")];
    char stringpool_str550[sizeof("REVOLVEDSURFACE")];
    char stringpool_str551[sizeof("WIPEOUTVARIABLES")];
    char stringpool_str554[sizeof("BLOCKPROPERTIESTABLEGRIP")];
    char stringpool_str560[sizeof("BLOCKLOOKUPGRIP")];
    char stringpool_str566[sizeof("ACDBASSOCMLEADERACTIONBODY")];
    char stringpool_str572[sizeof("XYPARAMETERENTITY")];
    char stringpool_str575[sizeof("POLARGRIPENTITY")];
    char stringpool_str577[sizeof("BLOCKROTATEACTION")];
    char stringpool_str579[sizeof("DETAILBOUNDARY")];
    char stringpool_str584[sizeof("ACDB_BLOCKREPRESENTATION_DATA")];
    char stringpool_str586[sizeof("BLOCKXYPARAMETER")];
    char stringpool_str594[sizeof("BASEPOINTPARAMETERENTITY")];
    char stringpool_str597[sizeof("ACDBASSOCTRIMMINGPATHACTIONPARAM")];
    char stringpool_str603[sizeof("ACDBASSOCBENDTABLEACTIONBODY")];
    char stringpool_str608[sizeof("SUNSTUDY")];
    char stringpool_str611[sizeof("ACDBPERSSUBENTMANAGER")];
    char stringpool_str616[sizeof("NURBSURFACE")];
    char stringpool_str623[sizeof("ACDBASSOCGEOMDEPENDENCY")];
    char stringpool_str629[sizeof("ACDBASSOCEXTRUDEDSURFACEACTIONBODY")];
    char stringpool_str634[sizeof("ACDBASSOCARRAYACTIONBODY")];
    char stringpool_str640[sizeof("ACAD_PROXY_ENTITY_WRAPPER")];
    char stringpool_str651[sizeof("IMAGE_BACKGROUND")];
    char stringpool_str653[sizeof("PDFDEFINITION")];
    char stringpool_str655[sizeof("BLOCKLOOKUPPARAMETER")];
    char stringpool_str689[sizeof("GRADIENT_BACKGROUND")];
    char stringpool_str695[sizeof("EXTRUDEDSURFACE")];
    char stringpool_str717[sizeof("BLOCKLOOKUPACTION")];
    char stringpool_str720[sizeof("ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str733[sizeof("BLOCKFLIPGRIP")];
    char stringpool_str737[sizeof("BLOCKROTATIONGRIP")];
    char stringpool_str749[sizeof("BLOCKVISIBILITYGRIP")];
    char stringpool_str750[sizeof("ACDBASSOCARRAYRECTANGULARPARAMETERS")];
    char stringpool_str758[sizeof("BLOCKFLIPPARAMETER")];
    char stringpool_str764[sizeof("BLOCKVISIBILITYPARAMETER")];
    char stringpool_str768[sizeof("BLOCKBASEPOINTPARAMETER")];
    char stringpool_str771[sizeof("IMAGEDEF_REACTOR")];
    char stringpool_str783[sizeof("BLOCKUSERPARAMETER")];
    char stringpool_str788[sizeof("DGNDEFINITION")];
    char stringpool_str794[sizeof("ACDBSYNERGYMAPPINGS")];
    char stringpool_str806[sizeof("ACDB_DYNAMICBLOCKPROXYNODE")];
    char stringpool_str810[sizeof("ACDB_MLEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str821[sizeof("BLOCKGRIPLOCATIONCOMPONENT")];
    char stringpool_str844[sizeof("ACDBSYNERGYBULLETIN")];
    char stringpool_str848[sizeof("GROUND_PLANE_BACKGROUND")];
    char stringpool_str872[sizeof("ACDBASSOCTRIMMINGBODYACTIONPARAM")];
    char stringpool_str876[sizeof("ACDB_FCFOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str944[sizeof("ALIGNMENTPARAMETERENTITY")];
    char stringpool_str954[sizeof("SKYLIGHT_BACKGROUND")];
    char stringpool_str969[sizeof("ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION")];
  };
static const struct stringpool_t stringpool_contents =
  {
    "Wall",
    "HATCH",
    "Format",
    "DATATABLE",
    "SCALE",
    "AcDbGeoMapDef",
    "MESH",
    "spdsRelationMark",
    "McDbContainer2",
    "LIGHT",
    "LAYER_INDEX",
    "MATERIAL",
    "TABLESTYLE",
    "TABLECONTENT",
    "DIMASSOC",
    "ACSH_CONE_CLASS",
    "ACDBVIEWREP",
    "ACDBASSOCEDGEACTIONPARAM",
    "ACDBVIEWREPIMAGE",
    "LSDEFINITION",
    "ACDBVIEWREPSTANDARD",
    "ACDBASSOCEDGECHAMFERACTIONBODY",
    "mcsDbObject",
    "SWEPTSURFACE",
    "ACDBASSOCACTION",
    "ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY",
    "ACDBASSOCACTIONPARAM",
    "ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY",
    "ACDBNOTETEMPLATEDATA",
    "ACSH_WEDGE_CLASS",
    "ACSH_SWEEP_CLASS",
    "ACSH_CYLINDER_CLASS",
    "ACDBSECTIONVIEWSTYLE",
    "ACDBREDIRECTIONSSTREAM",
    "ACDBASSOCPATHACTIONPARAM",
    "ACSH_SUBENT_MATERIAL_CLASS",
    "ACDBASSOCPERSSUBENTMANAGER",
    "ACDBASSOCOFFSETSURFACEACTIONBODY",
    "ACDBASSOCCOMPOUNDACTIONPARAM",
    "ACDBASSOCALIGNEDDIMACTIONBODY",
    "ACDBASSOC3POINTANGULARDIMACTIONBODY",
    "PARTIAL_VIEWING_FILTER",
    "ROTATIONPARAMETERENTITY",
    "ACDBVIEWREPORIENTATION",
    "ACDBVIEWREPORIENTATIONDEF",
    "ACDBASSOCEXTENDSURFACEACTIONBODY",
    "ACDBASSOCPLANESURFACEACTIONBODY",
    "NOTEPOSITION",
    "SORTENTSTABLE",
    "ACDBASSOCINVENTORPERSSUBENTIDMANAGER",
    "PLANESURFACE",
    "ACDBPOINTPATH",
    "SECTIONLINE",
    "ACDBASSOCASMBODYACTIONPARAM",
    "ARC_DIMENSION",
    "LIGHTLIST",
    "ACSH_LOFT_CLASS",
    "ACDBASSOCNETWORK",
    "SPATIAL_INDEX",
    "RASTERVARIABLES",
    "ACSH_SUBENT_COLOR_CLASS",
    "FLIPPARAMETERENTITY",
    "ACDBASSOCORDINATEDIMACTIONBODY",
    "ACDBASSOCOBJECTACTIONPARAM",
    "ACDBASSOCREFTABLEACTIONBODY",
    "ACDBASSOCNETWORKSURFACEACTIONBODY",
    "BLOCKSCALEACTION",
    "ACDBVIEWREPFUSIONSOURCE",
    "ACDBASSOCEXTERNALPERSSUBENTIDHOLDER",
    "ACDBASSOCOSNAPPOINTREFACTIONPARAM",
    "ACDBVIEWREPPROJECTIONDEF",
    "ACDBASSOCLOFTEDSURFACEACTIONBODY",
    "RTEXT",
    "LAYOUT",
    "ACSH_HISTORY_CLASS",
    "POSITIONMARKER",
    "DRAWINGVIEW",
    "ACAD_TABLE",
    "ACSH_TORUS_CLASS",
    "SPATIAL_FILTER",
    "RAPIDRTRENDERSETTINGS",
    "PLOTSETTINGS",
    "ACDBDETAILVIEWSTYLE",
    "ACDBVIEWREPBLOCKREFERENCE",
    "LSINTERNALCOMPONENT",
    "ACDBASSOCTRIMSURFACEACTIONBODY",
    "ACDBASSOCPATCHSURFACEACTIONBODY",
    "XRECORD",
    "BLOCKPROPERTIESTABLE",
    "ACDBASSOCSWEPTSURFACEACTIONBODY",
    "OLE2FRAME",
    "RENDERENTRY",
    "ACDBMOTIONPATH",
    "ACDBREFERENCEDATA",
    "ACDBASSOCCOORDSYSTEMACTIONPARAM",
    "ACDBVIEWREPDETAILDEFINITION",
    "ACDBPLACEHOLDER",
    "ACDBASSOCDIMDEPENDENCYBODY",
    "ACSH_SPHERE_CLASS",
    "ACSH_REVOLVE_CLASS",
    "LSSTROKEPATTERNCOMPONENT",
    "ACSH_BREP_CLASS",
    "ACSH_BOX_CLASS",
    "VISUALSTYLE",
    "ACDBVIEWREPMODELPLANEDEF",
    "BLOCKLINEARGRIP",
    "DWFUNDERLAY",
    "ACDBVIEWREPMODELSPACESOURCE",
    "ACSH_BOOLEAN_CLASS",
    "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBCENTERMARKPATTERNACTIONBODY",
    "ACDBPOINTCLOUD",
    "ACDBASSOCVIEWSYMBOLACTIONPARAM",
    "ACDBPOINTCLOUDEX",
    "ACDBPOINTCLOUDDEF",
    "ACDBASSOCALIGNEDIMACTIONBODY",
    "ACDBPOINTCLOUDDEFEX",
    "ACDBPOINTCLOUDDEF_EX",
    "ACDBPOINTCLOUDCOLORMAP",
    "ACDBASSOCPARTSLISTACTIONBODY",
    "ACDBPOINTCLOUDDEF_REACTOR",
    "PARTIAL_VIEWING_INDEX",
    "DBCOLOR",
    "ACDBPOINTCLOUDDEF_REACTOR_EX",
    "ACDBASSOCPOINTREFACTIONPARAM",
    "ACDBASSOCDEPENDENCY",
    "IMAGE",
    "ACDBASSOCPOSITIONENTITYACTIONBODY",
    "ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER",
    "spdsLevelMark",
    "SUN",
    "BLOCKPOLARPARAMETER",
    "ACSH_CHAMFER_CLASS",
    "ACDBASSOCFACEACTIONPARAM",
    "SURFACE",
    "BLOCKSTRETCHACTION",
    "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",
    "LAYOUTPRINTCONFIG",
    "ACDBIDWSTREAM",
    "ACDBASSOCROTATEDDIMACTIONBODY",
    "BLOCKXYGRIP",
    "WIPEOUT",
    "ACDBVIEWREPINVENTORSOURCE",
    "BLOCKALIGNEDCONSTRAINTPARAMETER",
    "ACDBASSOCBOOLOPERACTIONBODY",
    "MENTALRAYRENDERSETTINGS",
    "ACDBASSOCEDGEFILLETACTIONBODY",
    "ACDBASSOCVERTEXACTIONPARAM",
    "ACDBASSOCFILLETSURFACEACTIONBODY",
    "BLOCKPOLARSTRETCHACTION",
    "AEC_REFEDIT_STATUS_TRACKER",
    "ACDBVIEWREPSECTIONDEFINITION",
    "ACDBASSOCBENDIDACTIONBODY",
    "ACDBASSOCBENDNODEACTIONBODY",
    "ACDB_ALDIMOBJECTCONTEXTDATA_CLASS",
    "VBA_PROJECT",
    "ACDBVIEWREPSOURCE",
    "ACIDBLOCKREFERENCE",
    "LSCOMPOUNDCOMPONENT",
    "ACDBVIEWREPSOURCEMGR",
    "RENDERGLOBAL",
    "TABLEGEOMETRY",
    "EXACXREFPANELOBJECT",
    "BLOCKLINEARPARAMETER",
    "BLOCKDIAMETRICCONSTRAINTPARAMETER",
    "BLOCKHORIZONTALCONSTRAINTPARAMETER",
    "ACDBASSOCBALLOONACTIONBODY",
    "LSSYMBOLCOMPONENT",
    "NPOCOLLECTION",
    "BLOCKPOLARGRIP",
    "BLOCKALIGNMENTGRIP",
    "BLOCKPOINTPARAMETER",
    "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",
    "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",
    "BLOCKANGULARCONSTRAINTPARAMETER",
    "ACSH_PYRAMID_CLASS",
    "ACDBCENTERLINEACTIONBODY",
    "LSPOINTCOMPONENT",
    "ACDBCURVEPATH",
    "ACDBIDWVERSION",
    "ACDBVIEWREPCUTDEFINITION",
    "ACDBSMARTCENTERACTIONBODY",
    "ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER",
    "ACDBSMARTCENTERACTIONBODYBASE",
    "ACSH_EXTRUSION_CLASS",
    "PDFUNDERLAY",
    "BLOCKVERTICALCONSTRAINTPARAMETER",
    "ACDBASSOCVIEWREPACTIONBODY",
    "ACDBASSOCVIEWREPACTIONPARAM",
    "ACDBASSOCARRAYPOLARPARAMETERS",
    "ACDBASSOCARRAYMODIFYACTIONBODY",
    "SOLID_BACKGROUND",
    "ACDBCENTERMARKACTIONBODY",
    "ACDBSYMODELSPACEVIEWSELSET",
    "ACSH_FILLET_CLASS",
    "ACDBEDGEEXTENSIONACTIONBODY",
    "RENDERENVIRONMENT",
    "ACDBASSOCVIEWSTYLEACTIONPARAM",
    "MULTILEADER",
    "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",
    "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",
    "LWPOLYLINE",
    "DICTIONARYVAR",
    "BLOCKFLIPACTION",
    "ACDBASSOCVIEWREPHATCHMANAGER",
    "ACDBDICTIONARYWDFLT",
    "BLOCKMOVEACTION",
    "ACDBASSOCVIEWREPHATCHACTIONPARAM",
    "ACDBASSOCBLENDSURFACEACTIONBODY",
    "CELLSTYLEMAP",
    "IDBUFFER",
    "ACDBASSOCARRAYMODIFYPARAMETERS",
    "CONTEXTDATAMANAGER",
    "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",
    "BLOCKRADIALCONSTRAINTPARAMETER",
    "ACAD_EVALUATION_GRAPH",
    "BLOCKROTATIONPARAMETER",
    "IMAGEDEF",
    "RAPIDRTRENDERENVIRONMENT",
    "ACDBASSOCVIEWBORDERACTIONPARAM",
    "ACDBASSOCFDMLEADERACTIONBODY",
    "BLOCKLINEARCONSTRAINTPARAMETER",
    "ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS",
    "ARCALIGNEDTEXT",
    "ACDBFUSIONBULLETIN",
    "ACDBBLOCKPARAMDEPENDENCYBODY",
    "ACAD_PROXY_OBJECT_WRAPPER",
    "MLEADERSTYLE",
    "DWFDEFINITION",
    "ACDBASSOCARRAYPATHPARAMETERS",
    "BLOCKARRAYACTION",
    "POINTPARAMETERENTITY",
    "LINEARPARAMETERENTITY",
    "LOFTEDSURFACE",
    "DGNUNDERLAY",
    "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCREVOLVEDSURFACEACTIONBODY",
    "BLOCKALIGNMENTPARAMETER",
    "ACDBASSOCVIEWLABELACTIONPARAM",
    "REVOLVEDSURFACE",
    "WIPEOUTVARIABLES",
    "BLOCKPROPERTIESTABLEGRIP",
    "BLOCKLOOKUPGRIP",
    "ACDBASSOCMLEADERACTIONBODY",
    "XYPARAMETERENTITY",
    "POLARGRIPENTITY",
    "BLOCKROTATEACTION",
    "DETAILBOUNDARY",
    "ACDB_BLOCKREPRESENTATION_DATA",
    "BLOCKXYPARAMETER",
    "BASEPOINTPARAMETERENTITY",
    "ACDBASSOCTRIMMINGPATHACTIONPARAM",
    "ACDBASSOCBENDTABLEACTIONBODY",
    "SUNSTUDY",
    "ACDBPERSSUBENTMANAGER",
    "NURBSURFACE",
    "ACDBASSOCGEOMDEPENDENCY",
    "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",
    "ACDBASSOCARRAYACTIONBODY",
    "ACAD_PROXY_ENTITY_WRAPPER",
    "IMAGE_BACKGROUND",
    "PDFDEFINITION",
    "BLOCKLOOKUPPARAMETER",
    "GRADIENT_BACKGROUND",
    "EXTRUDEDSURFACE",
    "BLOCKLOOKUPACTION",
    "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",
    "BLOCKFLIPGRIP",
    "BLOCKROTATIONGRIP",
    "BLOCKVISIBILITYGRIP",
    "ACDBASSOCARRAYRECTANGULARPARAMETERS",
    "BLOCKFLIPPARAMETER",
    "BLOCKVISIBILITYPARAMETER",
    "BLOCKBASEPOINTPARAMETER",
    "IMAGEDEF_REACTOR",
    "BLOCKUSERPARAMETER",
    "DGNDEFINITION",
    "ACDBSYNERGYMAPPINGS",
    "ACDB_DYNAMICBLOCKPROXYNODE",
    "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",
    "BLOCKGRIPLOCATIONCOMPONENT",
    "ACDBSYNERGYBULLETIN",
    "GROUND_PLANE_BACKGROUND",
    "ACDBASSOCTRIMMINGBODYACTIONPARAM",
    "ACDB_FCFOBJECTCONTEXTDATA_CLASS",
    "ALIGNMENTPARAMETERENTITY",
    "SKYLIGHT_BACKGROUND",
    "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION"
  };
#define stringpool ((const char *) &stringpool_contents)
const struct Dwg_DXFClass *
in_word_set (const char *str, size_t len)
{
#if (defined __GNUC__ && __GNUC__ + (__GNUC_MINOR__ >= 6) > 4) || (defined __clang__ && __clang_major__ >= 3)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
  static const struct Dwg_DXFClass wordlist[] =
    {
      {-1}, {-1}, {-1}, {-1},
#line 392 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str4,                                   "PtDbWall",                     NanoSPDS, 1},
#line 90 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str5,		"AcDbHatch",		ODBX,	1},
#line 393 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str6,                                 "mcsDbObjectFormat",            NanoSPDS, 1},
      {-1}, {-1},
#line 120 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str9,	"AcDbDataTable",	ODBX,	0},
#line 122 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str10,		"AcDbScale",		ODBX,	0},
      {-1}, {-1},
#line 230 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str13,				"AcDbGeoMapDef",			ODBX,	0},
#line 151 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str14,		        "AcDbSubDMesh",		SCENEOE,	1},
      {-1},
#line 398 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str16,                       "mcsDbObjectRelationMark",      NanoSPDS, 1},
      {-1}, {-1},
#line 396 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str19,                         "McDbContainer2",               NanoSPDS, 0},
#line 132 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str20,		"AcDbLight",		SCENEOE, 1},
#line 112 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str21,	"AcDbLayerIndex",	ODBX,	0},
      {-1},
#line 144 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str23,		"AcDbMaterial",		ODBX,	0},
      {-1},
#line 116 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str25,	"AcDbTableStyle",	ODBX,	0},
      {-1},
#line 117 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str27,	"AcDbTableContent",	ODBX,	0},
#line 137 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str28, 	"AcDbDimAssoc",		SPECIAL, 0},
      {-1},
#line 164 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str30,	"AcDbShCone",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 342 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str41,				"AcDbViewRep",				ODBX,	0},
      {-1}, {-1},
#line 259 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str44,		"AcDbAssocEdgeActionParam",	ODBX,	0},
      {-1},
#line 331 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str46,			"AcDbViewRepImage",			ODBX,	1},
#line 385 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str47,				"AcDbLSDefinition",		DGNLS, 0},
      {-1},
#line 341 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str49,			"AcDbViewRepStandard",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 198 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str55,	"AcDbAssocEdgeChamferActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 395 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str61,                            "mcsDbObject",                  NanoSPDS, 1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 158 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str72,		"AcDbSweptSurface",	ODBX,	1},
      {-1}, {-1},
#line 182 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str75,		"AcDbAssocAction",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 248 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str79,	"AcDbAssocImpliedSurfaceOrSolidActionBody",	ODBX,	0},
#line 256 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str80,			"AcDbAssocActionParam",		ODBX,	0},
#line 247 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str81,	"AcDbAssocCloneAndPositionEntityActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 219 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str85,		"AcDbNoteTemplateData",			ODBX,	0},
#line 177 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str86,	"AcDbShWedge",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 175 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str91,	"AcDbShSweep",		ODBX,	0},
      {-1}, {-1},
#line 165 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str94,	"AcDbShCylinder",	ODBX,	0},
#line 146 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str95,	"AcDbSectionViewStyle",	ODBX,	0},
      {-1},
#line 220 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str97,		"AcDbRedirectionsStream",		ODBX,	0},
      {-1},
#line 264 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str99,		"AcDbAssocPathActionParam",	ODBX,	0},
      {-1},
#line 174 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str101, "AcDbShSubentMaterial", ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 179 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str106,	"AcDbAssocPersSubentManager",	ODBX,	0},
#line 238 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str107,	"AcDbAssocOffsetSurfaceActionBody",	ODBX,	0},
#line 258 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str108,		"AcDbAssocCompoundActionParam",	ODBX,	0},
#line 183 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str109,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 191 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str110,"AcDbAssoc3PointAngularDimActionBody",	ODBX,	0},
      {-1},
#line 382 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str112,			"OdDbPartialViewingFilter",	SPECIAL, 0},
#line 278 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str113,		"AcDbBlockRotationParameterEntity",     ODBX,	1},
      {-1}, {-1}, {-1},
#line 335 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str117,			"AcDbViewRepOrientation",		ODBX,	0},
      {-1}, {-1},
#line 336 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str120,		"AcDbViewRepOrientationDef",		ODBX,	0},
      {-1},
#line 233 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str122,	"AcDbAssocExtendSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 239 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str126,	"AcDbAssocPlaneSurfaceActionBody",	ODBX,	0},
#line 394 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str127,                           "mcsDbObjectNotePosition",      NanoSPDS, 1},
#line 108 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str128,	"AcDbSortentsTable",	A2000CLASS,	0},
      {-1}, {-1},
#line 226 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str131,	"AcDbAssocInventorPersSubentIdManager",	ODBX,	0},
#line 156 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str132,		"AcDbPlaneSurface",	ODBX,	1},
#line 325 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str133,   			"AcDbPointPath",			SCENEOE,	0},
      {-1}, {-1},
#line 344 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str136,				"AcDbSectionSymbol",			ODBX,	1},
#line 257 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str137,		"AcDbAssocAsmbodyActionParam",	ODBX,	0},
#line 92 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str138,	"AcDbArcDimension",	ODBX,	1},
#line 133 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str139,	"AcDbLightList",	SCENEOE, 0},
#line 169 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str140,	"AcDbShLoft",		ODBX,	0},
#line 181 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str141,		"AcDbAssocNetwork",		ODBX,	0},
      {-1},
#line 104 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str143,	"AcDbSpatialIndex",	ODBX_OR_A2000CLASS,	0},
      {-1},
#line 130 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str145,"AcDbRasterVariables",	ISM,	0},
      {-1}, {-1},
#line 173 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str148, "AcDbShSubentColor", ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 275 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str154,			"AcDbBlockFlipParameterEntity",		ODBX,	1},
#line 193 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str155,	"AcDbAssocOrdinatedDimActionBody",	ODBX,	0},
#line 265 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str156,		"AcDbAssocObjectActionParam",	ODBX,	0},
#line 215 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str157,	"AcDbAssocRefTableActionBody",		ODBX,	0},
#line 237 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str158,	"AcDbAssocNetworkSurfaceActionBody",	ODBX,	0},
      {-1}, {-1},
#line 295 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str161,			"AcDbBlockScaleAction",			ODBX,	0},
      {-1},
#line 330 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str163,		"AcDbViewRepFusionSource",		ODBX,	0},
      {-1},
#line 229 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str165,	"AcDbAssocExternalPersSubentIdHolder",	ODBX,	1},
      {-1}, {-1},
#line 184 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str168,"AcDbAssocOsnapPointRefActionParam",	ODBX,	0},
#line 337 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str169,		"AcDbViewRepProjectionDef",		ODBX,	0},
      {-1}, {-1},
#line 236 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str172,	"AcDbAssocLoftedSurfaceActionBody",	ODBX,	0},
      {-1}, {-1},
#line 140 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str175, 		"AcDbRText", 		EXPRESS, 1},
#line 107 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str176,		"AcDbLayout",		A2000CLASS,	0},
      {-1},
#line 168 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str178,	"AcDbShHistory",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 148 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str184,		"AcDbGeoPositionMarker",ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 326 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str191,   				"AcDbViewBorder",			ODBX,	1},
      {-1}, {-1}, {-1},
#line 94 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str195,	"AcDbTable",		ODBX,	1},
#line 176 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str196,	"AcDbShTorus",		ODBX,	0},
      {-1}, {-1},
#line 113 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str199,	"AcDbSpatialFilter",	ODBX,	0},
      {-1},
#line 347 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str201,   		"AcDbRapidRTRenderSettings",		ODBX,		0},
#line 145 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str202,		"AcDbPlotSettings",	ODBX,	0},
      {-1},
#line 147 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str204,	"AcDbDetailViewStyle",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 343 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str210,		"AcDbViewRepBlockReference",		ODBX,	1},
      {-1}, {-1}, {-1},
#line 387 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str214,			"AcDbLSInternalComponent",	DGNLS, 0},
#line 244 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str215,		"AcDbAssocTrimSurfaceActionBody",	ODBX,	0},
#line 240 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str216,	"AcDbAssocPatchSurfaceActionBody",	ODBX,	0},
#line 111 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str217,	"AcDbXrecord",		ODBX,	0},
      {-1}, {-1},
#line 318 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str220,			"AcDbBlockPropertiesTable",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 243 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str226,	"AcDbAssocSweptSurfaceActionBody",	ODBX,	0},
      {-1}, {-1},
#line 91 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str229,	"AcDbOle2Frame",	ODBX,	1},
      {-1},
#line 350 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str231, 	  			"AcDbRenderEntry",			SCENEOE,	0},
      {-1}, {-1},
#line 324 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str234,   			"AcDbMotionPath",			SCENEOE,	0},
      {-1}, {-1},
#line 221 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str237,		"AcDbReferenceData",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 263 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str241,	"AcDbAssocCoordSystemActionParam",	ODBX,	0},
#line 329 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str242,		"AcDbViewRepDetailDefinition",		ODBX,	0},
      {-1}, {-1},
#line 101 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str245,		"AcDbPlaceHolder",		ODBX_OR_A2000CLASS,	0},
#line 188 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str246,	"AcDbAssocDimDependencyBody",	ODBX,	0},
#line 172 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str247,	"AcDbShSphere",		ODBX,	0},
#line 171 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str248,	"AcDbShRevolve",	ODBX,	0},
#line 386 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str249,	       	"AcDbLSStrokePatternComponent",	DGNLS, 0},
#line 162 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str250,	"AcDbShBrep",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 161 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str254,		"AcDbShBox",		ODBX,	0},
      {-1},
#line 115 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str256,	"AcDbVisualStyle",	ODBX,	0},
      {-1}, {-1},
#line 333 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str259,		"AcDbViewRepModelPlaneDef",		ODBX,	0},
#line 313 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str260,			"AcDbBlockLinearGrip",			ODBX,	0},
#line 97 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str261, 	"AcDbDwfReference",   	ODBX,	1},
#line 334 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str262,		"AcDbViewRepModelSpaceSource",		ODBX,	0},
#line 160 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str263,	"AcDbShBoolean",	ODBX,	0},
#line 359 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str264,	"AcDbAngularDimensionObjectContextData",ODBX,	0},
      {-1},
#line 253 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str266,	"AcDbCenterMarkPatternActionBody",	ODBX,	0},
      {-1}, {-1},
#line 371 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str269,				"AcDbPointCloud",			POINTCLOUD, 1},
#line 206 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str270,	"AcDbAssocViewSymbolActionParam",	ODBX,	0},
#line 372 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str271,			"AcDbPointCloudEx",			POINTCLOUD, 1},
#line 373 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str272,			"AcDbPointCloudDef",			POINTCLOUD, 0},
#line 192 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str273,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 374 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str274,			"AcDbPointCloudDefEx",			POINTCLOUD, 0},
#line 375 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str275,			"AcDbPointCloudDefEx",			POINTCLOUD, 0},
      {-1},
#line 378 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str277,			"AcDbPointCloudColorMap",		POINTCLOUD, 0},
#line 217 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str278,	"AcDbAssocPartsListActionBody",		ODBX,	0},
      {-1},
#line 376 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str280,		"AcDbPointCloudDefReactor",		POINTCLOUD, 0},
#line 383 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str281,			"OdDbPartialViewingIndex",	SPECIAL, 0},
#line 121 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str282,	"AcDbColor",		ODBX,	0},
#line 377 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str283,		"AcDbPointCloudDefReactorEx",		POINTCLOUD, 0},
      {-1}, {-1}, {-1}, {-1},
#line 266 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str288,		"AcDbAssocPointRefActionParam",	ODBX,	0},
#line 187 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str289,		"AcDbAssocDependency",		ODBX,	0},
#line 127 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str290,		"AcDbRasterImage",	ISM,	1},
      {-1}, {-1},
#line 246 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str293,	"AcDbAssocPositionEntityActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 228 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str297,	"AcDbAssocProjectedEntityPersSubentIdHolder",	ODBX,	1},
#line 397 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str298,                          "mcsDbObjectLevelMark",         NanoSPDS, 1},
      {-1}, {-1}, {-1}, {-1},
#line 134 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str303, 		"AcDbSun",		SCENEOE, 0},
#line 301 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str304,			"AcDbBlockPolarParameter",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 163 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str308,	"AcDbShChamfer",	ODBX,	0},
#line 260 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str309,		"AcDbAssocFaceActionParam",	ODBX,	0},
      {-1}, {-1},
#line 152 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str312,		"AcDbSurface",		ODBX,	1},
#line 297 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str313,			"AcDbBlockStretchAction",	       	ODBX,	0},
#line 366 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str314,	"AcDbOrdinateDimensionObjectContextData",	ODBX,	0},
      {-1}, {-1},
#line 384 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str317,			"CAcLayoutPrintConfig",		SPECIAL, 1},
#line 224 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str318,			"AcDbIdwStream",			ODBX,	0},
#line 194 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str319,	"AcDbAssocRotatedDimActionBody",	ODBX,	0},
      {-1},
#line 305 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str321,				"AcDbBlockXYGrip",			ODBX,	0},
#line 138 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str322,	"AcDbWipeout", 		SPECIAL, 1},
      {-1}, {-1},
#line 332 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str325,		"AcDbViewRepInventorSource",		ODBX,	0},
#line 287 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str326,	"AcDbBlockAlignedConstraintParameter",  ODBX,	0},
#line 245 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str327,		"AcDbAssocBoolOperActionBody",		ODBX,	0},
#line 346 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str328,   		"AcDbMentalRayRenderSettings",		SCENEOE,	0},
#line 199 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str329,	"AcDbAssocEdgeFilletActionBody",	ODBX,	0},
      {-1},
#line 185 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str331,	"AcDbAssocVertexActionParam",	ODBX,	0},
#line 235 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str332,	"AcDbAssocFilletSurfaceActionBody",	ODBX,	0},
#line 296 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str333,		"AcDbBlockPolarStretchAction",	       	ODBX,	0},
      {-1}, {-1},
#line 391 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str336,		"AecDbRefEditStatusTracker",    AEC60, 0},
      {-1},
#line 338 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str338,		"AcDbViewRepSectionDefinition",		ODBX,	0},
      {-1},
#line 213 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str340,	"AcDbAssocBendIdActionBody",		ODBX,	0},
      {-1},
#line 214 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str342,	"AcDbAssocBendNodeActionBody",		ODBX,	0},
#line 358 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str343,	"AcDbAlignedDimensionObjectContextData",ODBX,	0},
      {-1}, {-1},
#line 110 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str346,	"AcDbVbaProject",	ODBX,	0},
#line 339 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str347,			"AcDbViewRepSource",			ODBX,	0},
#line 98 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str348,	"AcIdBlockReference",	ODBX,	1},
#line 388 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str349,			"AcDbLSCompoundComponent",	DGNLS, 0},
#line 340 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str350,			"AcDbViewRepSourceMgr",			ODBX,	0},
      {-1},
#line 349 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str352,   			"AcDbRenderGlobal",			SCENEOE,	0},
#line 118 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str353,	"AcDbTableGeometry",	ODBX,	0},
#line 380 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str354,			"ExAcXREFPanelObject",		SPECIAL, 0},
#line 309 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str355,			"AcDbBlockLinearParameter",		ODBX,	0},
      {-1}, {-1},
#line 285 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str358,	"AcDbBlockDiametricConstraintParameter",ODBX,	0},
#line 289 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str359,	"AcDbBlockHorizontalConstraintParameter",ODBX,	0},
      {-1},
#line 211 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str361,	"AcDbAssocBalloonActionBody",		ODBX,	0},
#line 390 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str362,			"AcDbLSSymbolComponent",	DGNLS, 0},
#line 381 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str363,				"AcDbImpNonPersistentObjectsCollection", ODBX, 0},
#line 302 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str364,				"AcDbBlockPolarGrip",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 307 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str368,			"AcDbBlockAlignmentGrip",		ODBX,	0},
#line 299 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str369,			"AcDbBlockPointParameter",		ODBX,	0},
      {-1}, {-1},
#line 241 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str372,	"AcDbAssocRestoreEntityStateActionBody",ODBX,	0},
      {-1},
#line 364 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str374,	"AcDbLeaderObjectContextData",		ODBX,	0},
      {-1},
#line 284 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str376,	"AcDbBlockAngularConstraintParameter",  ODBX,	0},
      {-1},
#line 170 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str378,	"AcDbShPyramid",	ODBX,	0},
#line 252 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str379,		"AcDbCenterLineActionBody",		ODBX,	0},
      {-1},
#line 389 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str381,			"AcDbLSPointComponent",		DGNLS, 0},
      {-1},
#line 323 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str383,   			"AcDbCurvePath",			SCENEOE,	0},
#line 225 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str384,			"AcDbIdwVersion",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 328 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str394,		"AcDbViewRepCutDefinition",		ODBX,	0},
#line 250 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str395,		"AcDbSmartCenterActionBody",		ODBX,	0},
#line 227 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str396,	"AcDbAssocViewRepProvisionalPersSubentIdManager",	ODBX,	1},
      {-1}, {-1},
#line 249 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str399,		"AcDbSmartCenterActionBodyBase",	ODBX,	0},
#line 166 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str400,	"AcDbShExtrusion",	ODBX,	0},
#line 95 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str401, 	"AcDbPdfReference",   	ODBX,	1},
#line 290 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str402,	"AcDbBlockVerticalConstraintParameter",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 203 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str411,	"AcDbAssocViewRepActionBody",		ODBX,	0},
#line 204 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str412,	"AcDbAssocViewRepActionParam",		ODBX,	0},
      {-1},
#line 270 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str414,		"AcDbAssocArrayPolarParameters",	ODBX,	0},
#line 196 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str415,	"AcDbAssocArrayModifyActionBody",	ODBX,	0},
#line 354 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str416,	   		"AcDbSolidBackground",			SCENEOE,	0},
      {-1}, {-1},
#line 251 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str419,		"AcDbCenterMarkActionBody",		ODBX,	0},
      {-1},
#line 327 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str421,		"AcDbViewRepModelSpaceViewSelSet",	ODBX,	0},
#line 167 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str422,	"AcDbShFillet",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 254 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str427,		"AcDbEdgeExtensionActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 348 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str432,   			"AcDbRenderEnvironment",		SCENEOE,	0},
      {-1},
#line 207 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str434,	"AcDbAssocViewStyleActionParam",	ODBX,	0},
      {-1},
#line 93 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str436,	"AcDbMLeader",		ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 369 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str442,	"AcDbTextObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 368 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str448,	"AcDbRadialDimensionObjectContextData",	ODBX,	0},
      {-1},
#line 89 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str450,	"AcDbPolyline",		ODBX,	1},
      {-1}, {-1},
#line 106 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str453,	"AcDbDictionaryVar",	A2000CLASS,	0},
      {-1},
#line 292 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str455,			"AcDbBlockFlipAction",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 210 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str463,	"AcDbAssocViewRepHatchManager",		ODBX,	0},
#line 100 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str464,		"AcDbDictionaryWithDefault",	ODBX_OR_A2000CLASS,	0},
#line 291 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str465,			"AcDbBlockMoveAction",			ODBX,	0},
      {-1},
#line 209 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str467,	"AcDbAssocViewRepHatchActionParam",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 232 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str471,	"AcDbAssocBlendSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 119 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str477,	"AcDbCellStyleMap",	ODBX,	0},
#line 114 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str478,	"AcDbIdBuffer",		ODBX,	0},
      {-1},
#line 268 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str480,		"AcDbAssocArrayModifyParameters",	ODBX,	0},
      {-1}, {-1},
#line 201 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str483,		"AcDbContextDataManager",		ODBX,	0},
#line 361 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str484,	"AcDbBlkrefObjectContextData",		ODBX,	0},
#line 286 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str485,		"AcDbBlockRadialConstraintParameter",	ODBX,	0},
#line 149 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str486,	"AcDbEvalGraph",	ODBX,	0},
#line 300 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str487,			"AcDbBlockRotationParameter",		ODBX,	0},
#line 128 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str488,	"AcDbRasterImageDef",	ISM,	0},
#line 351 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str489,   		"AcDbIBLBackground",			SCENEOE,	0},
#line 205 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str490,	"AcDbAssocViewBorderActionParam",	ODBX,	0},
      {-1}, {-1},
#line 212 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str493,	"AcDbAssocFdMLeaderActionBody",		ODBX,	0},
      {-1},
#line 288 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str495,		"AcDbBlockLinearConstraintParameter",	ODBX,	0},
      {-1}, {-1},
#line 360 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str498,	"AcDbAnnotScaleObjectContextData",	ODBX,	0},
#line 141 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str499, "AcDbArcAlignedText",	EXPRESS, 1},
      {-1}, {-1}, {-1},
#line 222 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str503,		"AcDbFusionBulletin",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 189 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str508,	"AcDbBlockParameterDependencyBody",	ODBX,	0},
      {-1},
#line 103 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str510,	"AcDbProxyObjectWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1},
#line 142 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str512,	"AcDbMLeaderStyle",	SPECIAL, 0},
#line 124 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str513, 	"AcDbDwfDefinition",   	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 269 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str518,		"AcDbAssocArrayPathParameters",		ODBX,	0},
      {-1}, {-1},
#line 283 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str521,			"AcDbBlockArrayAction",     		ODBX,	0},
      {-1}, {-1}, {-1},
#line 277 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str525,			"AcDbBlockPointParameterEntity",      	ODBX,	1},
#line 276 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str526,			"AcDbBlockLinearParameterEntity",      	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 154 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str533,		"AcDbLoftedSurface",	ODBX,	1},
      {-1}, {-1},
#line 96 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str536, 	"AcDbDgnReference",   	ODBX,	1},
      {-1},
#line 362 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str538,	"AcDbDiametricDimensionObjectContextData",ODBX,	0},
#line 242 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str539,	"AcDbAssocRevolvedSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 308 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str543,		"AcDbBlockAlignmentParameter",		ODBX,	0},
#line 208 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str544,	"AcDbAssocViewLabelActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 157 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str550,	"AcDbRevolvedSurface",	ODBX,	1},
#line 139 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str551,"AcDbWipeoutVariables",	ODBX,	0},
      {-1}, {-1},
#line 319 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str554,   		"AcDbBlockPropertiesTableGrip",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 314 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str560,			"AcDbBlockLookupGrip",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 200 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str566,	"AcDbAssocMLeaderActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 280 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str572,			"AcDbBlockXYParameterEntity",		ODBX,	1},
      {-1}, {-1},
#line 279 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str575,			"AcDbBlockPolarGripEntity",		ODBX,	1},
      {-1},
#line 294 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str577,			"AcDbBlockRotateAction",		ODBX,	0},
      {-1},
#line 345 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str579,				"AcDbDetailSymbol",			ODBX,	1},
      {-1}, {-1}, {-1}, {-1},
#line 282 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str584,		"AcDbBlockRepresentationData",     	ODBX,	0},
      {-1},
#line 316 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str586,			"AcDbBlockXYParameter",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 274 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str594,		"AcDbBlockBasepointParameterEntity",	ODBX,	1},
      {-1}, {-1},
#line 262 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str597,	"AcDbAssocTrimmingPathActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 216 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str603,	"AcDbAssocBendTableActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 135 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str608,	"AcDbSunStudy",		SCENEOE, 0},
      {-1}, {-1},
#line 180 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str611, 		"AcDbPersSubentManager",	ODBX, 0},
      {-1}, {-1}, {-1}, {-1},
#line 155 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str616,		"AcDbNurbSurface",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 186 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str623,	"AcDbAssocGeomDependency",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 234 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str629,	"AcDbAssocExtrudedSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 197 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str634,	"AcDbAssocArrayActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 102 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str640,	"AcDbProxyEntityWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 353 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str651,	   		"AcDbImageBackground",			SCENEOE,	0},
      {-1},
#line 125 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str653, 	"AcDbPdfDefinition",   	ODBX,	0},
      {-1},
#line 298 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str655,			"AcDbBlockLookupParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 356 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str689,	   		"AcDbGradientBackground",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 153 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str695,	"AcDbExtrudedSurface",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1},
#line 293 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str717,			"AcDbBlockLookupAction",		ODBX,	0},
      {-1}, {-1},
#line 367 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str720,	"AcDbRadialDimensionLargeObjectContextData",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1},
#line 312 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str733,				"AcDbBlockFlipGrip",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 303 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str737,			"AcDbBlockRotationGrip",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 304 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str749,			"AcDbBlockVisibilityGrip",		ODBX,	0},
#line 271 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str750,	"AcDbAssocArrayRectangularParameters",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 311 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str758,			"AcDbBlockFlipParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 317 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str764,		"AcDbBlockVisibilityParameter",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 310 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str768,		"AcDbBlockBasepointParameter",		ODBX,	0},
      {-1}, {-1},
#line 129 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str771,"AcDbRasterImageDefReactor",	ISM,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 315 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str783,   			"AcDbBlockUserParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 123 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str788, 	"AcDbDgnDefinition",   	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 218 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str794,		"AcDbSynergyMappings",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 320 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str806,		"AcDbDynamicBlockProxyNode",	       	ODBX,	0},
      {-1}, {-1}, {-1},
#line 365 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str810,	"AcDbMLeaderObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 306 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str821,		"AcDbBlockGripExpr",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 223 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str844,		"AcDbSynergyBulletin",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 355 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str848,	   	"AcDbGroundPlaneBackground",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 261 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str872,	"AcDbAssocTrimmingBodyActionParam",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 363 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str876,	"AcDbFcfObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 273 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str944,		"AcDbBlockAlignmentParameterEntity",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 352 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str954,	   		"AcDbSkyBackground",			SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 321 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str969,"AcDbDynamicBlockPurgePreventer",      	ODBX,	0}
    };
#if (defined __GNUC__ && __GNUC__ + (__GNUC_MINOR__ >= 6) > 4) || (defined __clang__ && __clang_major__ >= 3)
#pragma GCC diagnostic pop
#endif

  if (len <= MAX_WORD_LENGTH && len >= MIN_WORD_LENGTH)
    {
      unsigned int key = hash (str, len);

      if (key <= MAX_HASH_VALUE)
        {
          int o = wordlist[key].name;
          if (o >= 0)
            {
              const char *s = o + stringpool;

              if (*str == *s && !strcmp (str + 1, s + 1))
                return &wordlist[key];
            }
        }
    }
  return (struct Dwg_DXFClass *) 0;
}
#line 399 "src/dxfclasses.in"


/* Create classes on demand.
   Returns found or new klass->number id (always >=500), <0 on error.
   -1 out of memory (from dwg_add_class())
   -2 unknown class for dxfname.
   -3 invalid apptype for class. (should not happen)
*/
EXPORT int
dwg_require_class (Dwg_Data *restrict dwg, const char *const restrict dxfname, const size_t len)
{
  const struct Dwg_DXFClass* result;
  for (BITCODE_BL i = 0; i < dwg->num_classes; i++)
    {
      Dwg_Class *klass = &dwg->dwg_class[i];
      if (klass->dxfname && strEQ (klass->dxfname, dxfname))
        return klass->number;
    }

  result = in_word_set (dxfname, len);
  if (result)
    {
      switch ((enum apptypes)result->apptype)
        {
        case ODBXCLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "ObjectDBX Classes", result->isent);
        case ODBX_OR_A2000CLASS:
          return dwg_add_class (dwg, dxfname, result->cppname,
                         dwg->header.from_version <= R_2000 ? "AutoCAD 2000" : "ObjectDBX Classes",
                         result->isent);
        case A2000CLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "AutoCAD 2000", result->isent);
        case SCENEOECLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "SCENEOE", result->isent);
        case ISMCLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "ISM", result->isent);
        case POINTCLOUDCLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "AcDbPointCloudObj", result->isent); //appname?
        case DGNLSCLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "AcDgnLS", result->isent);
        case NanoSPDSCLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "NanoSPDS", result->isent);
        case AEC60CLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "AecArchBase60|Product Desc: "
                                "Autodesk Architectural Desktop 2007", result->isent);
        case EXPRESSCLASS:
          {
            char appname[128];
            strcpy (appname, dxfname);
            strcat (appname, "|AutoCAD Express Tool");
            return dwg_add_class (dwg, dxfname, result->cppname, appname, result->isent);
          }
        case SPECIALCLASS:
          {
            char appname[128];
            if (strEQc (dxfname, "MLEADERSTYLE"))
              strcpy (appname, "ACDB_MLEADERSTYLE_CLASS");
            else if (strEQc (dxfname, "WIPEOUT"))
              strcpy (appname, "Wipeout|Product Desc:     WipeOut Dbx Application");
            else if (strEQc (dxfname, "DIMASSOC"))
              strcpy (appname, "AcDbDimAssoc|Product Desc:     AcDim ARX App For Dimension");
            else if (memBEGINc (dxfname, "PARTIAL_VIEWING_"))
              strcpy (appname, "OdDbPartialViewing|https://www.opendesign.com Teigha(R) Core Db");
            else if (strEQc (dxfname, "LAYOUTPRINTCONFIG"))
              strcpy (appname, "CSD_APP");
            else
              {
                strcpy (appname, result->cppname);
                strcat (appname, "|Unknown ARX App");
              }
            return dwg_add_class (dwg, dxfname, result->cppname, appname, result->isent);
          }
          break;
        default:
          fprintf (stderr, "dxfclass_require: Invalid apptype %d", (int)result->apptype);
          return -3;
        }
    }
  return -2;
}

GCC46_DIAG_RESTORE

/*
 * Local variables:
 *   c-file-style: "gnu"
 * End:
 * vim: expandtab shiftwidth=4 cinoptions='\:2=2' :
 */
