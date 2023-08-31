/* ANSI-C code produced by gperf version 3.4-dev */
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
  SMARTCENTERCLASS,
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
#define SMARTCENTER SMARTCENTERCLASS
//%null-strings

#line 85 "src/dxfclasses.in"
struct Dwg_DXFClass {int name; const char *const cppname; unsigned apptype:4; unsigned isent:1;};

GCC46_DIAG_IGNORE(-Wmissing-field-initializers);

#define TOTAL_KEYWORDS 294
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 46
#define MIN_HASH_VALUE 4
#define MAX_HASH_VALUE 1131
/* maximum key range = 1128, duplicates = 0 */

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
      1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132,
      1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132,
      1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132,
      1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132,
      1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132,
         0,    5, 1132, 1132, 1132, 1132, 1132, 1132, 1132, 1132,
      1132, 1132, 1132, 1132, 1132,    0,  335,   15,  230,   10,
       380,  225,  180,   20,  105,    5,  140,   55,   25,   60,
       175, 1132,  120,   30,  185,  330,  180,    0,  230,  210,
         0, 1132, 1132, 1132, 1132,   15, 1132,    0, 1132,    0,
         0,    0, 1132, 1132, 1132,    0, 1132,   15, 1132,    0,
         0,    5,    0, 1132,    5,    0,    0, 1132, 1132, 1132,
         0, 1132, 1132, 1132, 1132, 1132, 1132, 1132
    };
  unsigned int hval = len & UINT_MAX;

  switch (hval)
    {
      default:
        hval += asso_values[(unsigned char)str[20]];
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (defined __STDC_VERSION__ && __STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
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
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (defined __STDC_VERSION__ && __STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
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
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (defined __STDC_VERSION__ && __STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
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
#if (defined __cplusplus && (__cplusplus >= 201703L || (__cplusplus >= 201103L && defined __clang__ && __clang_major__ + (__clang_minor__ >= 9) > 3))) || (defined __STDC_VERSION__ && __STDC_VERSION__ >= 202000L && ((defined __GNUC__ && __GNUC__ >= 10) || (defined __clang__ && __clang_major__ >= 9)))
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
    char stringpool_str6[sizeof("CAMERA")];
    char stringpool_str9[sizeof("DATATABLE")];
    char stringpool_str11[sizeof("Format")];
    char stringpool_str13[sizeof("AcDbGeoMapDef")];
    char stringpool_str14[sizeof("MESH")];
    char stringpool_str15[sizeof("HELIX")];
    char stringpool_str16[sizeof("spdsRelationMark")];
    char stringpool_str19[sizeof("McDbContainer2")];
    char stringpool_str20[sizeof("SCALE")];
    char stringpool_str25[sizeof("LIGHT")];
    char stringpool_str27[sizeof("AcDbEdgeExtensionActionBody")];
    char stringpool_str28[sizeof("MATERIAL")];
    char stringpool_str36[sizeof("LAYER_INDEX")];
    char stringpool_str37[sizeof("TABLECONTENT")];
    char stringpool_str40[sizeof("AcDbSmartCenterActionBody")];
    char stringpool_str41[sizeof("ACSH_WEDGE_CLASS")];
    char stringpool_str42[sizeof("SWEPTSURFACE")];
    char stringpool_str44[sizeof("AcDbSmartCenterActionBodyBase")];
    char stringpool_str50[sizeof("TABLESTYLE")];
    char stringpool_str51[sizeof("AcDbCenterMarkPatternActionBody")];
    char stringpool_str56[sizeof("ACDBVIEWREP")];
    char stringpool_str58[sizeof("DIMASSOC")];
    char stringpool_str60[sizeof("IMAGE")];
    char stringpool_str61[sizeof("ACDBVIEWREPIMAGE")];
    char stringpool_str64[sizeof("ACDBVIEWREPSTANDARD")];
    char stringpool_str68[sizeof("spdsLevelMark")];
    char stringpool_str71[sizeof("mcsDbObject")];
    char stringpool_str77[sizeof("PARTIAL_VIEWING_FILTER")];
    char stringpool_str79[sizeof("ACDBASSOCEDGEACTIONPARAM")];
    char stringpool_str82[sizeof("LSDEFINITION")];
    char stringpool_str89[sizeof("ACSH_CYLINDER_CLASS")];
    char stringpool_str90[sizeof("ACSH_CONE_CLASS")];
    char stringpool_str95[sizeof("SECTION_MANAGER")];
    char stringpool_str98[sizeof("SORTENTSTABLE")];
    char stringpool_str100[sizeof("ACDBASSOCEDGECHAMFERACTIONBODY")];
    char stringpool_str105[sizeof("ACDBNOTETEMPLATEDATA")];
    char stringpool_str106[sizeof("SECTIONLINE")];
    char stringpool_str110[sizeof("ACDBASSOC3POINTANGULARDIMACTIONBODY")];
    char stringpool_str111[sizeof("ACSH_SUBENT_MATERIAL_CLASS")];
    char stringpool_str114[sizeof("ACDBASSOCALIGNEDDIMACTIONBODY")];
    char stringpool_str115[sizeof("ACDBSECTIONVIEWSTYLE")];
    char stringpool_str117[sizeof("ACDBREDIRECTIONSSTREAM")];
    char stringpool_str120[sizeof("ACDBASSOCACTION")];
    char stringpool_str121[sizeof("SECTION_SETTINGS")];
    char stringpool_str123[sizeof("ACDB_ALDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str124[sizeof("ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY")];
    char stringpool_str125[sizeof("ACDBASSOCACTIONPARAM")];
    char stringpool_str127[sizeof("ACDBASSOCEXTENDSURFACEACTIONBODY")];
    char stringpool_str131[sizeof("ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY")];
    char stringpool_str133[sizeof("ROTATIONPARAMETERENTITY")];
    char stringpool_str136[sizeof("LSPOINTCOMPONENT")];
    char stringpool_str146[sizeof("ACDBASSOCNETWORK")];
    char stringpool_str147[sizeof("ACDBVIEWREPORIENTATION")];
    char stringpool_str150[sizeof("ACDBVIEWREPORIENTATIONDEF")];
    char stringpool_str152[sizeof("NOTEPOSITION")];
    char stringpool_str153[sizeof("ACSH_SUBENT_COLOR_CLASS")];
    char stringpool_str154[sizeof("ACDBVIEWREPPROJECTIONDEF")];
    char stringpool_str156[sizeof("ACDBASSOCINVENTORPERSSUBENTIDMANAGER")];
    char stringpool_str160[sizeof("ACDBASSOCORDINATEDIMACTIONBODY")];
    char stringpool_str162[sizeof("ACDBASSOCOFFSETSURFACEACTIONBODY")];
    char stringpool_str163[sizeof("ACDBASSOCNETWORKSURFACEACTIONBODY")];
    char stringpool_str165[sizeof("RASTERVARIABLES")];
    char stringpool_str166[sizeof("DRAWINGVIEW")];
    char stringpool_str168[sizeof("ACDBASSOCCOMPOUNDACTIONPARAM")];
    char stringpool_str169[sizeof("LIGHTLIST")];
    char stringpool_str171[sizeof("ACDBASSOCOBJECTACTIONPARAM")];
    char stringpool_str179[sizeof("FLIPPARAMETERENTITY")];
    char stringpool_str182[sizeof("PLANESURFACE")];
    char stringpool_str183[sizeof("ARC_DIMENSION")];
    char stringpool_str184[sizeof("ACDBDETAILVIEWSTYLE")];
    char stringpool_str187[sizeof("PLOTSETTINGS")];
    char stringpool_str188[sizeof("SECTIONOBJECT")];
    char stringpool_str190[sizeof("RTEXT")];
    char stringpool_str191[sizeof("LAYOUT")];
    char stringpool_str192[sizeof("ACDBASSOCASMBODYACTIONPARAM")];
    char stringpool_str202[sizeof("GEODATA")];
    char stringpool_str212[sizeof("ACDBASSOCREFTABLEACTIONBODY")];
    char stringpool_str213[sizeof("SPATIAL_INDEX")];
    char stringpool_str214[sizeof("POSITIONMARKER")];
    char stringpool_str215[sizeof("ACSH_LOFT_CLASS")];
    char stringpool_str216[sizeof("BLOCKSCALEACTION")];
    char stringpool_str218[sizeof("ACDBVIEWREPFUSIONSOURCE")];
    char stringpool_str220[sizeof("ACAD_TABLE")];
    char stringpool_str222[sizeof("RENDERENVIRONMENT")];
    char stringpool_str226[sizeof("RAPIDRTRENDERSETTINGS")];
    char stringpool_str230[sizeof("LWPOLYLINE")];
    char stringpool_str234[sizeof("RAPIDRTRENDERENVIRONMENT")];
    char stringpool_str236[sizeof("ACSH_SWEEP_CLASS")];
    char stringpool_str240[sizeof("ACDBASSOCEXTERNALPERSSUBENTIDHOLDER")];
    char stringpool_str241[sizeof("DWFUNDERLAY")];
    char stringpool_str242[sizeof("ACDBASSOCLOFTEDSURFACEACTIONBODY")];
    char stringpool_str243[sizeof("ACDB_RADIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str244[sizeof("ACDBASSOCPATHACTIONPARAM")];
    char stringpool_str246[sizeof("ACSH_TORUS_CLASS")];
    char stringpool_str247[sizeof("XRECORD")];
    char stringpool_str248[sizeof("TABLEGEOMETRY")];
    char stringpool_str250[sizeof("ACDBVIEWREPBLOCKREFERENCE")];
    char stringpool_str252[sizeof("LAYOUTPRINTCONFIG")];
    char stringpool_str259[sizeof("LSSTROKEPATTERNCOMPONENT")];
    char stringpool_str261[sizeof("RENDERENTRY")];
    char stringpool_str262[sizeof("CELLSTYLEMAP")];
    char stringpool_str263[sizeof("ACDBPOINTPATH")];
    char stringpool_str269[sizeof("OLE2FRAME")];
    char stringpool_str270[sizeof("BLOCKMOVEACTION")];
    char stringpool_str271[sizeof("ACDBASSOCPLANESURFACEACTIONBODY")];
    char stringpool_str276[sizeof("ACDBASSOCPERSSUBENTMANAGER")];
    char stringpool_str277[sizeof("ACDBVIEWREPDETAILDEFINITION")];
    char stringpool_str278[sizeof("ACSH_PYRAMID_CLASS")];
    char stringpool_str281[sizeof("BLOCKALIGNEDCONSTRAINTPARAMETER")];
    char stringpool_str282[sizeof("ACDBREFERENCEDATA")];
    char stringpool_str283[sizeof("ACDBASSOCALIGNEDIMACTIONBODY")];
    char stringpool_str284[sizeof("ACDBASSOCARRAYPOLARPARAMETERS")];
    char stringpool_str285[sizeof("ACDBASSOCARRAYMODIFYACTIONBODY")];
    char stringpool_str286[sizeof("ACDBASSOCVERTEXACTIONPARAM")];
    char stringpool_str288[sizeof("ACSH_HISTORY_CLASS")];
    char stringpool_str290[sizeof("ACDBASSOCTRIMSURFACEACTIONBODY")];
    char stringpool_str291[sizeof("ACDBSYMODELSPACEVIEWSELSET")];
    char stringpool_str293[sizeof("IMAGEDEF")];
    char stringpool_str294[sizeof("ACDBMOTIONPATH")];
    char stringpool_str296[sizeof("PARTIAL_VIEWING_INDEX")];
    char stringpool_str300[sizeof("ACDBASSOCVIEWSYMBOLACTIONPARAM")];
    char stringpool_str301[sizeof("ACDBASSOCSWEPTSURFACEACTIONBODY")];
    char stringpool_str303[sizeof("DICTIONARYVAR")];
    char stringpool_str308[sizeof("ACSH_REVOLVE_CLASS")];
    char stringpool_str309[sizeof("ACDBVIEWREPMODELPLANEDEF")];
    char stringpool_str310[sizeof("ACDBVIEWREPINVENTORSOURCE")];
    char stringpool_str311[sizeof("VISUALSTYLE")];
    char stringpool_str312[sizeof("ACDBVIEWREPMODELSPACESOURCE")];
    char stringpool_str315[sizeof("BLOCKLINEARGRIP")];
    char stringpool_str319[sizeof("ACDBASSOCDEPENDENCY")];
    char stringpool_str321[sizeof("ACDBASSOCCOORDSYSTEMACTIONPARAM")];
    char stringpool_str322[sizeof("ACSH_SPHERE_CLASS")];
    char stringpool_str323[sizeof("ACDBASSOCOSNAPPOINTREFACTIONPARAM")];
    char stringpool_str324[sizeof("ACDBDICTIONARYWDFLT")];
    char stringpool_str326[sizeof("ACDBASSOCDIMDEPENDENCYBODY")];
    char stringpool_str328[sizeof("MENTALRAYRENDERSETTINGS")];
    char stringpool_str329[sizeof("SPATIAL_FILTER")];
    char stringpool_str333[sizeof("SUN")];
    char stringpool_str334[sizeof("ACDBPOINTCLOUD")];
    char stringpool_str336[sizeof("ACDBPOINTCLOUDEX")];
    char stringpool_str337[sizeof("ACDBPOINTCLOUDDEF")];
    char stringpool_str339[sizeof("ACDBPOINTCLOUDDEFEX")];
    char stringpool_str340[sizeof("ACDBPOINTCLOUDDEF_EX")];
    char stringpool_str342[sizeof("ACDBPOINTCLOUDCOLORMAP")];
    char stringpool_str345[sizeof("ACDBPOINTCLOUDDEF_REACTOR")];
    char stringpool_str348[sizeof("ACDBPOINTCLOUDDEF_REACTOR_EX")];
    char stringpool_str352[sizeof("SURFACE")];
    char stringpool_str353[sizeof("ACDB_DMDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str355[sizeof("BLOCKPROPERTIESTABLE")];
    char stringpool_str357[sizeof("WIPEOUT")];
    char stringpool_str359[sizeof("ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str360[sizeof("ACDBPLACEHOLDER")];
    char stringpool_str364[sizeof("AcDbCenterLineActionBody")];
    char stringpool_str368[sizeof("BLOCKALIGNMENTGRIP")];
    char stringpool_str371[sizeof("AEC_REFEDIT_STATUS_TRACKER")];
    char stringpool_str372[sizeof("MLEADERSTYLE")];
    char stringpool_str374[sizeof("LSINTERNALCOMPONENT")];
    char stringpool_str378[sizeof("ACDBIDWSTREAM")];
    char stringpool_str379[sizeof("AcDbCenterMarkActionBody")];
    char stringpool_str381[sizeof("LINEARPARAMETERENTITY")];
    char stringpool_str386[sizeof("BLOCKARRAYACTION")];
    char stringpool_str388[sizeof("BLOCKSTRETCHACTION")];
    char stringpool_str392[sizeof("ACDBVIEWREPSOURCE")];
    char stringpool_str393[sizeof("ACSH_BOOLEAN_CLASS")];
    char stringpool_str394[sizeof("ACDBASSOCROTATEDDIMACTIONBODY")];
    char stringpool_str395[sizeof("ACDBVIEWREPSOURCEMGR")];
    char stringpool_str396[sizeof("BLOCKANGULARCONSTRAINTPARAMETER")];
    char stringpool_str399[sizeof("DETAILBOUNDARY")];
    char stringpool_str400[sizeof("ACSH_EXTRUSION_CLASS")];
    char stringpool_str401[sizeof("BLOCKXYGRIP")];
    char stringpool_str402[sizeof("DBCOLOR")];
    char stringpool_str403[sizeof("ACDBASSOCARRAYPATHPARAMETERS")];
    char stringpool_str404[sizeof("ACDBIDWVERSION")];
    char stringpool_str407[sizeof("BLOCKVERTICALCONSTRAINTPARAMETER")];
    char stringpool_str409[sizeof("ACSH_BOX_CLASS")];
    char stringpool_str410[sizeof("ACSH_BREP_CLASS")];
    char stringpool_str411[sizeof("ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER")];
    char stringpool_str413[sizeof("ACIDBLOCKREFERENCE")];
    char stringpool_str416[sizeof("ACDBASSOCMLEADERACTIONBODY")];
    char stringpool_str419[sizeof("ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str420[sizeof("BLOCKLINEARPARAMETER")];
    char stringpool_str421[sizeof("IMAGE_BACKGROUND")];
    char stringpool_str422[sizeof("XYPARAMETERENTITY")];
    char stringpool_str423[sizeof("ACDBBLOCKPARAMDEPENDENCYBODY")];
    char stringpool_str426[sizeof("SOLID_BACKGROUND")];
    char stringpool_str428[sizeof("BLOCKDIAMETRICCONSTRAINTPARAMETER")];
    char stringpool_str429[sizeof("EXACXREFPANELOBJECT")];
    char stringpool_str430[sizeof("POINTPARAMETERENTITY")];
    char stringpool_str431[sizeof("ACDBASSOCVIEWREPACTIONBODY")];
    char stringpool_str432[sizeof("ACDBASSOCVIEWREPACTIONPARAM")];
    char stringpool_str439[sizeof("ACDBVIEWREPCUTDEFINITION")];
    char stringpool_str441[sizeof("ACDBASSOCPATCHSURFACEACTIONBODY")];
    char stringpool_str443[sizeof("ACSH_CHAMFER_CLASS")];
    char stringpool_str447[sizeof("ACDBASSOCRESTOREENTITYSTATEACTIONBODY")];
    char stringpool_str449[sizeof("ACDBASSOCFACEACTIONPARAM")];
    char stringpool_str450[sizeof("ACDBASSOCBENDIDACTIONBODY")];
    char stringpool_str452[sizeof("ACDBASSOCBENDNODEACTIONBODY")];
    char stringpool_str453[sizeof("ACDBASSOCPOINTREFACTIONPARAM")];
    char stringpool_str454[sizeof("BLOCKPOLARPARAMETER")];
    char stringpool_str457[sizeof("ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER")];
    char stringpool_str458[sizeof("ACDBASSOCPOSITIONENTITYACTIONBODY")];
    char stringpool_str460[sizeof("ACDBASSOCARRAYMODIFYPARAMETERS")];
    char stringpool_str463[sizeof("ACDBASSOCPARTSLISTACTIONBODY")];
    char stringpool_str466[sizeof("DGNUNDERLAY")];
    char stringpool_str467[sizeof("LSSYMBOLCOMPONENT")];
    char stringpool_str468[sizeof("ACDBVIEWREPSECTIONDEFINITION")];
    char stringpool_str469[sizeof("ACDBASSOCVIEWSTYLEACTIONPARAM")];
    char stringpool_str471[sizeof("PDFUNDERLAY")];
    char stringpool_str474[sizeof("BLOCKHORIZONTALCONSTRAINTPARAMETER")];
    char stringpool_str477[sizeof("RENDERGLOBAL")];
    char stringpool_str479[sizeof("ACDBASSOCEDGEFILLETACTIONBODY")];
    char stringpool_str481[sizeof("VBA_PROJECT")];
    char stringpool_str482[sizeof("ACDBASSOCFILLETSURFACEACTIONBODY")];
    char stringpool_str487[sizeof("ACDBASSOCBOOLOPERACTIONBODY")];
    char stringpool_str488[sizeof("BLOCKPOLARSTRETCHACTION")];
    char stringpool_str489[sizeof("ACDB_LEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str491[sizeof("MULTILEADER")];
    char stringpool_str495[sizeof("POLARGRIPENTITY")];
    char stringpool_str497[sizeof("ACDBASSOCTRIMMINGPATHACTIONPARAM")];
    char stringpool_str499[sizeof("BASEPOINTPARAMETERENTITY")];
    char stringpool_str500[sizeof("BLOCKRADIALCONSTRAINTPARAMETER")];
    char stringpool_str513[sizeof("NPOCOLLECTION")];
    char stringpool_str515[sizeof("ACDBASSOCARRAYRECTANGULARPARAMETERS")];
    char stringpool_str518[sizeof("CONTEXTDATAMANAGER")];
    char stringpool_str519[sizeof("BLOCKPOINTPARAMETER")];
    char stringpool_str520[sizeof("BLOCKLINEARCONSTRAINTPARAMETER")];
    char stringpool_str526[sizeof("ACDBASSOCBALLOONACTIONBODY")];
    char stringpool_str527[sizeof("ACDBASSOCTRIMMINGBODYACTIONPARAM")];
    char stringpool_str528[sizeof("ACDBFUSIONBULLETIN")];
    char stringpool_str530[sizeof("ACAD_PROXY_OBJECT_WRAPPER")];
    char stringpool_str533[sizeof("ACDBCURVEPATH")];
    char stringpool_str537[sizeof("ACDB_TEXTOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str548[sizeof("ACDBASSOCGEOMDEPENDENCY")];
    char stringpool_str550[sizeof("REVOLVEDSURFACE")];
    char stringpool_str553[sizeof("ACDBASSOCVIEWREPHATCHMANAGER")];
    char stringpool_str557[sizeof("ACDBASSOCVIEWREPHATCHACTIONPARAM")];
    char stringpool_str558[sizeof("BLOCKALIGNMENTPARAMETER")];
    char stringpool_str562[sizeof("ACSH_FILLET_CLASS")];
    char stringpool_str563[sizeof("ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str569[sizeof("ARCALIGNEDTEXT")];
    char stringpool_str578[sizeof("DWFDEFINITION")];
    char stringpool_str579[sizeof("ACDBASSOCVIEWLABELACTIONPARAM")];
    char stringpool_str584[sizeof("BLOCKPROPERTIESTABLEGRIP")];
    char stringpool_str585[sizeof("ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str595[sizeof("BLOCKFLIPACTION")];
    char stringpool_str605[sizeof("ACDBASSOCVIEWBORDERACTIONPARAM")];
    char stringpool_str606[sizeof("IMAGEDEF_REACTOR")];
    char stringpool_str609[sizeof("ACDBSYNERGYBULLETIN")];
    char stringpool_str610[sizeof("ACAD_PROXY_ENTITY_WRAPPER")];
    char stringpool_str614[sizeof("ACDBASSOCARRAYACTIONBODY")];
    char stringpool_str616[sizeof("ACAD_EVALUATION_GRAPH")];
    char stringpool_str618[sizeof("IDBUFFER")];
    char stringpool_str624[sizeof("BLOCKPOLARGRIP")];
    char stringpool_str626[sizeof("WIPEOUTVARIABLES")];
    char stringpool_str629[sizeof("LSCOMPOUNDCOMPONENT")];
    char stringpool_str634[sizeof("ALIGNMENTPARAMETERENTITY")];
    char stringpool_str644[sizeof("ACDBSYNERGYMAPPINGS")];
    char stringpool_str645[sizeof("BLOCKLOOKUPGRIP")];
    char stringpool_str647[sizeof("BLOCKROTATEACTION")];
    char stringpool_str648[sizeof("ACDBASSOCFDMLEADERACTIONBODY")];
    char stringpool_str651[sizeof("ACDBASSOCBLENDSURFACEACTIONBODY")];
    char stringpool_str652[sizeof("BLOCKROTATIONPARAMETER")];
    char stringpool_str668[sizeof("SUNSTUDY")];
    char stringpool_str681[sizeof("ACDBPERSSUBENTMANAGER")];
    char stringpool_str683[sizeof("LOFTEDSURFACE")];
    char stringpool_str684[sizeof("ACDB_BLKREFOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str686[sizeof("NURBSURFACE")];
    char stringpool_str687[sizeof("BLOCKROTATIONGRIP")];
    char stringpool_str689[sizeof("ACDB_BLOCKREPRESENTATION_DATA")];
    char stringpool_str691[sizeof("BLOCKXYPARAMETER")];
    char stringpool_str695[sizeof("ACDB_MLEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str696[sizeof("ACDB_DYNAMICBLOCKPROXYNODE")];
    char stringpool_str704[sizeof("ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION")];
    char stringpool_str709[sizeof("GRADIENT_BACKGROUND")];
    char stringpool_str718[sizeof("BLOCKUSERPARAMETER")];
    char stringpool_str719[sizeof("ACDBASSOCREVOLVEDSURFACEACTIONBODY")];
    char stringpool_str750[sizeof("BLOCKLOOKUPPARAMETER")];
    char stringpool_str758[sizeof("BLOCKFLIPGRIP")];
    char stringpool_str768[sizeof("BLOCKFLIPPARAMETER")];
    char stringpool_str778[sizeof("ACDBASSOCBENDTABLEACTIONBODY")];
    char stringpool_str799[sizeof("ACDBASSOCEXTRUDEDSURFACEACTIONBODY")];
    char stringpool_str803[sizeof("DGNDEFINITION")];
    char stringpool_str808[sizeof("PDFDEFINITION")];
    char stringpool_str809[sizeof("SKYLIGHT_BACKGROUND")];
    char stringpool_str812[sizeof("BLOCKLOOKUPACTION")];
    char stringpool_str820[sizeof("EXTRUDEDSURFACE")];
    char stringpool_str859[sizeof("BLOCKVISIBILITYGRIP")];
    char stringpool_str874[sizeof("BLOCKVISIBILITYPARAMETER")];
    char stringpool_str891[sizeof("BLOCKGRIPLOCATIONCOMPONENT")];
    char stringpool_str1038[sizeof("GROUND_PLANE_BACKGROUND")];
    char stringpool_str1043[sizeof("BLOCKBASEPOINTPARAMETER")];
    char stringpool_str1131[sizeof("ACDB_FCFOBJECTCONTEXTDATA_CLASS")];
  };
static const struct stringpool_t stringpool_contents =
  {
    "Wall",
    "HATCH",
    "CAMERA",
    "DATATABLE",
    "Format",
    "AcDbGeoMapDef",
    "MESH",
    "HELIX",
    "spdsRelationMark",
    "McDbContainer2",
    "SCALE",
    "LIGHT",
    "AcDbEdgeExtensionActionBody",
    "MATERIAL",
    "LAYER_INDEX",
    "TABLECONTENT",
    "AcDbSmartCenterActionBody",
    "ACSH_WEDGE_CLASS",
    "SWEPTSURFACE",
    "AcDbSmartCenterActionBodyBase",
    "TABLESTYLE",
    "AcDbCenterMarkPatternActionBody",
    "ACDBVIEWREP",
    "DIMASSOC",
    "IMAGE",
    "ACDBVIEWREPIMAGE",
    "ACDBVIEWREPSTANDARD",
    "spdsLevelMark",
    "mcsDbObject",
    "PARTIAL_VIEWING_FILTER",
    "ACDBASSOCEDGEACTIONPARAM",
    "LSDEFINITION",
    "ACSH_CYLINDER_CLASS",
    "ACSH_CONE_CLASS",
    "SECTION_MANAGER",
    "SORTENTSTABLE",
    "ACDBASSOCEDGECHAMFERACTIONBODY",
    "ACDBNOTETEMPLATEDATA",
    "SECTIONLINE",
    "ACDBASSOC3POINTANGULARDIMACTIONBODY",
    "ACSH_SUBENT_MATERIAL_CLASS",
    "ACDBASSOCALIGNEDDIMACTIONBODY",
    "ACDBSECTIONVIEWSTYLE",
    "ACDBREDIRECTIONSSTREAM",
    "ACDBASSOCACTION",
    "SECTION_SETTINGS",
    "ACDB_ALDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY",
    "ACDBASSOCACTIONPARAM",
    "ACDBASSOCEXTENDSURFACEACTIONBODY",
    "ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY",
    "ROTATIONPARAMETERENTITY",
    "LSPOINTCOMPONENT",
    "ACDBASSOCNETWORK",
    "ACDBVIEWREPORIENTATION",
    "ACDBVIEWREPORIENTATIONDEF",
    "NOTEPOSITION",
    "ACSH_SUBENT_COLOR_CLASS",
    "ACDBVIEWREPPROJECTIONDEF",
    "ACDBASSOCINVENTORPERSSUBENTIDMANAGER",
    "ACDBASSOCORDINATEDIMACTIONBODY",
    "ACDBASSOCOFFSETSURFACEACTIONBODY",
    "ACDBASSOCNETWORKSURFACEACTIONBODY",
    "RASTERVARIABLES",
    "DRAWINGVIEW",
    "ACDBASSOCCOMPOUNDACTIONPARAM",
    "LIGHTLIST",
    "ACDBASSOCOBJECTACTIONPARAM",
    "FLIPPARAMETERENTITY",
    "PLANESURFACE",
    "ARC_DIMENSION",
    "ACDBDETAILVIEWSTYLE",
    "PLOTSETTINGS",
    "SECTIONOBJECT",
    "RTEXT",
    "LAYOUT",
    "ACDBASSOCASMBODYACTIONPARAM",
    "GEODATA",
    "ACDBASSOCREFTABLEACTIONBODY",
    "SPATIAL_INDEX",
    "POSITIONMARKER",
    "ACSH_LOFT_CLASS",
    "BLOCKSCALEACTION",
    "ACDBVIEWREPFUSIONSOURCE",
    "ACAD_TABLE",
    "RENDERENVIRONMENT",
    "RAPIDRTRENDERSETTINGS",
    "LWPOLYLINE",
    "RAPIDRTRENDERENVIRONMENT",
    "ACSH_SWEEP_CLASS",
    "ACDBASSOCEXTERNALPERSSUBENTIDHOLDER",
    "DWFUNDERLAY",
    "ACDBASSOCLOFTEDSURFACEACTIONBODY",
    "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCPATHACTIONPARAM",
    "ACSH_TORUS_CLASS",
    "XRECORD",
    "TABLEGEOMETRY",
    "ACDBVIEWREPBLOCKREFERENCE",
    "LAYOUTPRINTCONFIG",
    "LSSTROKEPATTERNCOMPONENT",
    "RENDERENTRY",
    "CELLSTYLEMAP",
    "ACDBPOINTPATH",
    "OLE2FRAME",
    "BLOCKMOVEACTION",
    "ACDBASSOCPLANESURFACEACTIONBODY",
    "ACDBASSOCPERSSUBENTMANAGER",
    "ACDBVIEWREPDETAILDEFINITION",
    "ACSH_PYRAMID_CLASS",
    "BLOCKALIGNEDCONSTRAINTPARAMETER",
    "ACDBREFERENCEDATA",
    "ACDBASSOCALIGNEDIMACTIONBODY",
    "ACDBASSOCARRAYPOLARPARAMETERS",
    "ACDBASSOCARRAYMODIFYACTIONBODY",
    "ACDBASSOCVERTEXACTIONPARAM",
    "ACSH_HISTORY_CLASS",
    "ACDBASSOCTRIMSURFACEACTIONBODY",
    "ACDBSYMODELSPACEVIEWSELSET",
    "IMAGEDEF",
    "ACDBMOTIONPATH",
    "PARTIAL_VIEWING_INDEX",
    "ACDBASSOCVIEWSYMBOLACTIONPARAM",
    "ACDBASSOCSWEPTSURFACEACTIONBODY",
    "DICTIONARYVAR",
    "ACSH_REVOLVE_CLASS",
    "ACDBVIEWREPMODELPLANEDEF",
    "ACDBVIEWREPINVENTORSOURCE",
    "VISUALSTYLE",
    "ACDBVIEWREPMODELSPACESOURCE",
    "BLOCKLINEARGRIP",
    "ACDBASSOCDEPENDENCY",
    "ACDBASSOCCOORDSYSTEMACTIONPARAM",
    "ACSH_SPHERE_CLASS",
    "ACDBASSOCOSNAPPOINTREFACTIONPARAM",
    "ACDBDICTIONARYWDFLT",
    "ACDBASSOCDIMDEPENDENCYBODY",
    "MENTALRAYRENDERSETTINGS",
    "SPATIAL_FILTER",
    "SUN",
    "ACDBPOINTCLOUD",
    "ACDBPOINTCLOUDEX",
    "ACDBPOINTCLOUDDEF",
    "ACDBPOINTCLOUDDEFEX",
    "ACDBPOINTCLOUDDEF_EX",
    "ACDBPOINTCLOUDCOLORMAP",
    "ACDBPOINTCLOUDDEF_REACTOR",
    "ACDBPOINTCLOUDDEF_REACTOR_EX",
    "SURFACE",
    "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",
    "BLOCKPROPERTIESTABLE",
    "WIPEOUT",
    "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBPLACEHOLDER",
    "AcDbCenterLineActionBody",
    "BLOCKALIGNMENTGRIP",
    "AEC_REFEDIT_STATUS_TRACKER",
    "MLEADERSTYLE",
    "LSINTERNALCOMPONENT",
    "ACDBIDWSTREAM",
    "AcDbCenterMarkActionBody",
    "LINEARPARAMETERENTITY",
    "BLOCKARRAYACTION",
    "BLOCKSTRETCHACTION",
    "ACDBVIEWREPSOURCE",
    "ACSH_BOOLEAN_CLASS",
    "ACDBASSOCROTATEDDIMACTIONBODY",
    "ACDBVIEWREPSOURCEMGR",
    "BLOCKANGULARCONSTRAINTPARAMETER",
    "DETAILBOUNDARY",
    "ACSH_EXTRUSION_CLASS",
    "BLOCKXYGRIP",
    "DBCOLOR",
    "ACDBASSOCARRAYPATHPARAMETERS",
    "ACDBIDWVERSION",
    "BLOCKVERTICALCONSTRAINTPARAMETER",
    "ACSH_BOX_CLASS",
    "ACSH_BREP_CLASS",
    "ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER",
    "ACIDBLOCKREFERENCE",
    "ACDBASSOCMLEADERACTIONBODY",
    "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",
    "BLOCKLINEARPARAMETER",
    "IMAGE_BACKGROUND",
    "XYPARAMETERENTITY",
    "ACDBBLOCKPARAMDEPENDENCYBODY",
    "SOLID_BACKGROUND",
    "BLOCKDIAMETRICCONSTRAINTPARAMETER",
    "EXACXREFPANELOBJECT",
    "POINTPARAMETERENTITY",
    "ACDBASSOCVIEWREPACTIONBODY",
    "ACDBASSOCVIEWREPACTIONPARAM",
    "ACDBVIEWREPCUTDEFINITION",
    "ACDBASSOCPATCHSURFACEACTIONBODY",
    "ACSH_CHAMFER_CLASS",
    "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",
    "ACDBASSOCFACEACTIONPARAM",
    "ACDBASSOCBENDIDACTIONBODY",
    "ACDBASSOCBENDNODEACTIONBODY",
    "ACDBASSOCPOINTREFACTIONPARAM",
    "BLOCKPOLARPARAMETER",
    "ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER",
    "ACDBASSOCPOSITIONENTITYACTIONBODY",
    "ACDBASSOCARRAYMODIFYPARAMETERS",
    "ACDBASSOCPARTSLISTACTIONBODY",
    "DGNUNDERLAY",
    "LSSYMBOLCOMPONENT",
    "ACDBVIEWREPSECTIONDEFINITION",
    "ACDBASSOCVIEWSTYLEACTIONPARAM",
    "PDFUNDERLAY",
    "BLOCKHORIZONTALCONSTRAINTPARAMETER",
    "RENDERGLOBAL",
    "ACDBASSOCEDGEFILLETACTIONBODY",
    "VBA_PROJECT",
    "ACDBASSOCFILLETSURFACEACTIONBODY",
    "ACDBASSOCBOOLOPERACTIONBODY",
    "BLOCKPOLARSTRETCHACTION",
    "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",
    "MULTILEADER",
    "POLARGRIPENTITY",
    "ACDBASSOCTRIMMINGPATHACTIONPARAM",
    "BASEPOINTPARAMETERENTITY",
    "BLOCKRADIALCONSTRAINTPARAMETER",
    "NPOCOLLECTION",
    "ACDBASSOCARRAYRECTANGULARPARAMETERS",
    "CONTEXTDATAMANAGER",
    "BLOCKPOINTPARAMETER",
    "BLOCKLINEARCONSTRAINTPARAMETER",
    "ACDBASSOCBALLOONACTIONBODY",
    "ACDBASSOCTRIMMINGBODYACTIONPARAM",
    "ACDBFUSIONBULLETIN",
    "ACAD_PROXY_OBJECT_WRAPPER",
    "ACDBCURVEPATH",
    "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCGEOMDEPENDENCY",
    "REVOLVEDSURFACE",
    "ACDBASSOCVIEWREPHATCHMANAGER",
    "ACDBASSOCVIEWREPHATCHACTIONPARAM",
    "BLOCKALIGNMENTPARAMETER",
    "ACSH_FILLET_CLASS",
    "ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS",
    "ARCALIGNEDTEXT",
    "DWFDEFINITION",
    "ACDBASSOCVIEWLABELACTIONPARAM",
    "BLOCKPROPERTIESTABLEGRIP",
    "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",
    "BLOCKFLIPACTION",
    "ACDBASSOCVIEWBORDERACTIONPARAM",
    "IMAGEDEF_REACTOR",
    "ACDBSYNERGYBULLETIN",
    "ACAD_PROXY_ENTITY_WRAPPER",
    "ACDBASSOCARRAYACTIONBODY",
    "ACAD_EVALUATION_GRAPH",
    "IDBUFFER",
    "BLOCKPOLARGRIP",
    "WIPEOUTVARIABLES",
    "LSCOMPOUNDCOMPONENT",
    "ALIGNMENTPARAMETERENTITY",
    "ACDBSYNERGYMAPPINGS",
    "BLOCKLOOKUPGRIP",
    "BLOCKROTATEACTION",
    "ACDBASSOCFDMLEADERACTIONBODY",
    "ACDBASSOCBLENDSURFACEACTIONBODY",
    "BLOCKROTATIONPARAMETER",
    "SUNSTUDY",
    "ACDBPERSSUBENTMANAGER",
    "LOFTEDSURFACE",
    "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",
    "NURBSURFACE",
    "BLOCKROTATIONGRIP",
    "ACDB_BLOCKREPRESENTATION_DATA",
    "BLOCKXYPARAMETER",
    "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",
    "ACDB_DYNAMICBLOCKPROXYNODE",
    "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",
    "GRADIENT_BACKGROUND",
    "BLOCKUSERPARAMETER",
    "ACDBASSOCREVOLVEDSURFACEACTIONBODY",
    "BLOCKLOOKUPPARAMETER",
    "BLOCKFLIPGRIP",
    "BLOCKFLIPPARAMETER",
    "ACDBASSOCBENDTABLEACTIONBODY",
    "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",
    "DGNDEFINITION",
    "PDFDEFINITION",
    "SKYLIGHT_BACKGROUND",
    "BLOCKLOOKUPACTION",
    "EXTRUDEDSURFACE",
    "BLOCKVISIBILITYGRIP",
    "BLOCKVISIBILITYPARAMETER",
    "BLOCKGRIPLOCATIONCOMPONENT",
    "GROUND_PLANE_BACKGROUND",
    "BLOCKBASEPOINTPARAMETER",
    "ACDB_FCFOBJECTCONTEXTDATA_CLASS"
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
#line 400 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str4,                                   "PtDbWall",                     NanoSPDS, 1},
#line 92 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str5,		"AcDbHatch",		ODBX,	1},
#line 138 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str6,		"AcDbCamera",		SPECIAL, 1},
      {-1}, {-1},
#line 122 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str9,	"AcDbDataTable",	ODBX,	0},
      {-1},
#line 401 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str11,                                 "mcsDbObjectFormat",            NanoSPDS, 1},
      {-1},
#line 238 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str13,				"AcDbGeoMapDef",			ODBX,	0},
#line 158 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str14,		        "AcDbSubDMesh",		ODBX,	1},
#line 159 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str15,		        "AcDbHelix",		ODBX,	1},
#line 406 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str16,                       "mcsDbObjectRelationMark",      NanoSPDS, 1},
      {-1}, {-1},
#line 404 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str19,                         "McDbContainer2",               NanoSPDS, 0},
#line 124 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str20,		"AcDbScale",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 134 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str25,		"AcDbLight",		SCENEOE, 1},
      {-1},
#line 262 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str27,		"AcDbEdgeExtensionActionBody",		SMARTCENTER,	0},
#line 147 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str28,		"AcDbMaterial",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 114 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str36,	"AcDbLayerIndex",	ODBX,	0},
#line 119 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str37,	"AcDbTableContent",	ODBX,	0},
      {-1}, {-1},
#line 258 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str40,		"AcDbSmartCenterActionBody",		SMARTCENTER,	0},
#line 185 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str41,	"AcDbShWedge",		ODBX,	0},
#line 166 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str42,		"AcDbSweptSurface",	ODBX,	1},
      {-1},
#line 257 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str44,		"AcDbSmartCenterActionBodyBase",	SMARTCENTER,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 118 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str50,	"AcDbTableStyle",	ODBX,	0},
#line 261 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str51,	"AcDbCenterMarkPatternActionBody",	SMARTCENTER,	0},
      {-1}, {-1}, {-1}, {-1},
#line 350 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str56,				"AcDbViewRep",				ODBX,	0},
      {-1},
#line 140 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str58, 	"AcDbDimAssoc",		SPECIAL, 0},
      {-1},
#line 129 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str60,		"AcDbRasterImage",	ISM,	1},
#line 339 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str61,			"AcDbViewRepImage",			ODBX,	1},
      {-1}, {-1},
#line 349 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str64,			"AcDbViewRepStandard",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 405 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str68,                          "mcsDbObjectLevelMark",         NanoSPDS, 1},
      {-1}, {-1},
#line 403 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str71,                            "mcsDbObject",                  NanoSPDS, 1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 390 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str77,			"OdDbPartialViewingFilter",	SPECIAL, 0},
      {-1},
#line 267 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str79,		"AcDbAssocEdgeActionParam",	ODBX,	0},
      {-1}, {-1},
#line 393 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str82,				"AcDbLSDefinition",		DGNLS, 0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 173 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str89,	"AcDbShCylinder",	ODBX,	0},
#line 172 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str90,	"AcDbShCone",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 150 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str95,	"AcDbSectionManager",	ODBX,	0},
      {-1}, {-1},
#line 110 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str98,	"AcDbSortentsTable",	A2000CLASS,	0},
      {-1},
#line 206 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str100,	"AcDbAssocEdgeChamferActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 227 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str105,		"AcDbNoteTemplateData",			ODBX,	0},
#line 352 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str106,				"AcDbSectionSymbol",			ODBX,	1},
      {-1}, {-1}, {-1},
#line 199 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str110,"AcDbAssoc3PointAngularDimActionBody",	ODBX,	0},
#line 182 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str111, "AcDbShSubentMaterial", ODBX,	0},
      {-1}, {-1},
#line 191 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str114,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 152 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str115,	"AcDbSectionViewStyle",	ODBX,	0},
      {-1},
#line 228 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str117,		"AcDbRedirectionsStream",		ODBX,	0},
      {-1}, {-1},
#line 190 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str120,		"AcDbAssocAction",		ODBX,	0},
#line 151 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str121,	"AcDbSectionSettings",	ODBX,	0},
      {-1},
#line 366 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str123,	"AcDbAlignedDimensionObjectContextData",ODBX,	0},
#line 256 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str124,	"AcDbAssocImpliedSurfaceOrSolidActionBody",	ODBX,	0},
#line 264 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str125,			"AcDbAssocActionParam",		ODBX,	0},
      {-1},
#line 241 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str127,	"AcDbAssocExtendSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 255 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str131,	"AcDbAssocCloneAndPositionEntityActionBody",	ODBX,	0},
      {-1},
#line 286 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str133,		"AcDbBlockRotationParameterEntity",     ODBX,	1},
      {-1}, {-1},
#line 397 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str136,			"AcDbLSPointComponent",		DGNLS, 0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 189 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str146,		"AcDbAssocNetwork",		ODBX,	0},
#line 343 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str147,			"AcDbViewRepOrientation",		ODBX,	0},
      {-1}, {-1},
#line 344 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str150,		"AcDbViewRepOrientationDef",		ODBX,	0},
      {-1},
#line 402 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str152,                           "mcsDbObjectNotePosition",      NanoSPDS, 1},
#line 181 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str153, "AcDbShSubentColor", ODBX,	0},
#line 345 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str154,		"AcDbViewRepProjectionDef",		ODBX,	0},
      {-1},
#line 234 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str156,	"AcDbAssocInventorPersSubentIdManager",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 201 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str160,	"AcDbAssocOrdinatedDimActionBody",	ODBX,	0},
      {-1},
#line 246 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str162,	"AcDbAssocOffsetSurfaceActionBody",	ODBX,	0},
#line 245 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str163,	"AcDbAssocNetworkSurfaceActionBody",	ODBX,	0},
      {-1},
#line 132 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str165,"AcDbRasterVariables",	ISM,	0},
#line 334 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str166,   				"AcDbViewBorder",			ODBX,	1},
      {-1},
#line 266 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str168,		"AcDbAssocCompoundActionParam",	ODBX,	0},
#line 135 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str169,	"AcDbLightList",	SCENEOE, 0},
      {-1},
#line 273 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str171,		"AcDbAssocObjectActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 283 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str179,			"AcDbBlockFlipParameterEntity",		ODBX,	1},
      {-1}, {-1},
#line 164 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str182,		"AcDbPlaneSurface",	ODBX,	1},
#line 94 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str183,	"AcDbArcDimension",	ODBX,	1},
#line 153 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str184,	"AcDbDetailViewStyle",	ODBX,	0},
      {-1}, {-1},
#line 148 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str187,		"AcDbPlotSettings",	ODBX,	0},
#line 149 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str188,		"AcDbSection",		ODBX,	1},
      {-1},
#line 143 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str190, 		"AcDbRText", 		EXPRESS, 1},
#line 109 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str191,		"AcDbLayout",		A2000CLASS,	0},
#line 265 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str192,		"AcDbAssocAsmbodyActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 155 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str202,		"AcDbGeoData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 223 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str212,	"AcDbAssocRefTableActionBody",		ODBX,	0},
#line 106 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str213,	"AcDbSpatialIndex",	ODBX_OR_A2000CLASS,	0},
#line 154 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str214,		"AcDbGeoPositionMarker",ODBX,	0},
#line 177 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str215,	"AcDbShLoft",		ODBX,	0},
#line 303 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str216,			"AcDbBlockScaleAction",			ODBX,	0},
      {-1},
#line 338 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str218,		"AcDbViewRepFusionSource",		ODBX,	0},
      {-1},
#line 96 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str220,	"AcDbTable",		ODBX,	1},
      {-1},
#line 356 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str222,   			"AcDbRenderEnvironment",		SCENEOE,	0},
      {-1}, {-1}, {-1},
#line 355 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str226,   		"AcDbRapidRTRenderSettings",		ODBX,		0},
      {-1}, {-1}, {-1},
#line 91 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str230,	"AcDbPolyline",		ODBX,	1},
      {-1}, {-1}, {-1},
#line 359 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str234,   		"AcDbIBLBackground",			SCENEOE,	0},
      {-1},
#line 183 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str236,	"AcDbShSweep",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 237 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str240,	"AcDbAssocExternalPersSubentIdHolder",	ODBX,	1},
#line 99 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str241, 	"AcDbDwfReference",   	ODBX,	1},
#line 244 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str242,	"AcDbAssocLoftedSurfaceActionBody",	ODBX,	0},
#line 376 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str243,	"AcDbRadialDimensionObjectContextData",	ODBX,	0},
#line 272 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str244,		"AcDbAssocPathActionParam",	ODBX,	0},
      {-1},
#line 184 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str246,	"AcDbShTorus",		ODBX,	0},
#line 113 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str247,	"AcDbXrecord",		ODBX,	0},
#line 120 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str248,	"AcDbTableGeometry",	ODBX,	0},
      {-1},
#line 351 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str250,		"AcDbViewRepBlockReference",		ODBX,	1},
      {-1},
#line 392 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str252,			"CAcLayoutPrintConfig",		SPECIAL, 1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 394 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str259,	       	"AcDbLSStrokePatternComponent",	DGNLS, 0},
      {-1},
#line 358 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str261, 	  			"AcDbRenderEntry",			SCENEOE,	0},
#line 121 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str262,	"AcDbCellStyleMap",	ODBX,	0},
#line 333 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str263,   			"AcDbPointPath",			SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 93 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str269,	"AcDbOle2Frame",	ODBX,	1},
#line 299 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str270,			"AcDbBlockMoveAction",			ODBX,	0},
#line 247 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str271,	"AcDbAssocPlaneSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 187 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str276,	"AcDbAssocPersSubentManager",	ODBX,	0},
#line 337 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str277,		"AcDbViewRepDetailDefinition",		ODBX,	0},
#line 178 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str278,	"AcDbShPyramid",	ODBX,	0},
      {-1}, {-1},
#line 295 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str281,	"AcDbBlockAlignedConstraintParameter",  ODBX,	0},
#line 229 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str282,		"AcDbReferenceData",			ODBX,	0},
#line 200 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str283,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 278 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str284,		"AcDbAssocArrayPolarParameters",	ODBX,	0},
#line 204 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str285,	"AcDbAssocArrayModifyActionBody",	ODBX,	0},
#line 193 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str286,	"AcDbAssocVertexActionParam",	ODBX,	0},
      {-1},
#line 176 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str288,	"AcDbShHistory",	ODBX,	0},
      {-1},
#line 252 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str290,		"AcDbAssocTrimSurfaceActionBody",	ODBX,	0},
#line 335 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str291,		"AcDbViewRepModelSpaceViewSelSet",	ODBX,	0},
      {-1},
#line 130 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str293,	"AcDbRasterImageDef",	ISM,	0},
#line 332 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str294,   			"AcDbMotionPath",			SCENEOE,	0},
      {-1},
#line 391 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str296,			"OdDbPartialViewingIndex",	SPECIAL, 0},
      {-1}, {-1}, {-1},
#line 214 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str300,	"AcDbAssocViewSymbolActionParam",	ODBX,	0},
#line 251 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str301,	"AcDbAssocSweptSurfaceActionBody",	ODBX,	0},
      {-1},
#line 108 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str303,	"AcDbDictionaryVar",	A2000CLASS,	0},
      {-1}, {-1}, {-1}, {-1},
#line 179 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str308,	"AcDbShRevolve",	ODBX,	0},
#line 341 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str309,		"AcDbViewRepModelPlaneDef",		ODBX,	0},
#line 340 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str310,		"AcDbViewRepInventorSource",		ODBX,	0},
#line 117 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str311,	"AcDbVisualStyle",	ODBX,	0},
#line 342 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str312,		"AcDbViewRepModelSpaceSource",		ODBX,	0},
      {-1}, {-1},
#line 321 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str315,			"AcDbBlockLinearGrip",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 195 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str319,		"AcDbAssocDependency",		ODBX,	0},
      {-1},
#line 271 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str321,	"AcDbAssocCoordSystemActionParam",	ODBX,	0},
#line 180 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str322,	"AcDbShSphere",		ODBX,	0},
#line 192 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str323,"AcDbAssocOsnapPointRefActionParam",	ODBX,	0},
#line 102 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str324,		"AcDbDictionaryWithDefault",	ODBX_OR_A2000CLASS,	0},
      {-1},
#line 196 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str326,	"AcDbAssocDimDependencyBody",	ODBX,	0},
      {-1},
#line 354 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str328,   		"AcDbMentalRayRenderSettings",		SCENEOE,	0},
#line 115 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str329,	"AcDbSpatialFilter",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 136 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str333, 		"AcDbSun",		SCENEOE, 0},
#line 379 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str334,				"AcDbPointCloud",			POINTCLOUD, 1},
      {-1},
#line 380 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str336,			"AcDbPointCloudEx",			POINTCLOUD, 1},
#line 381 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str337,			"AcDbPointCloudDef",			POINTCLOUD, 0},
      {-1},
#line 382 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str339,			"AcDbPointCloudDefEx",			POINTCLOUD, 0},
#line 383 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str340,			"AcDbPointCloudDefEx",			POINTCLOUD, 0},
      {-1},
#line 386 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str342,			"AcDbPointCloudColorMap",		POINTCLOUD, 0},
      {-1}, {-1},
#line 384 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str345,		"AcDbPointCloudDefReactor",		POINTCLOUD, 0},
      {-1}, {-1},
#line 385 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str348,		"AcDbPointCloudDefReactorEx",		POINTCLOUD, 0},
      {-1}, {-1}, {-1},
#line 160 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str352,		"AcDbSurface",		ODBX,	1},
#line 370 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str353,	"AcDbDiametricDimensionObjectContextData",ODBX,	0},
      {-1},
#line 326 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str355,			"AcDbBlockPropertiesTable",		ODBX,	0},
      {-1},
#line 141 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str357,	"AcDbWipeout", 		SPECIAL, 1},
      {-1},
#line 367 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str359,	"AcDbAngularDimensionObjectContextData",ODBX,	0},
#line 103 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str360,		"AcDbPlaceHolder",		ODBX_OR_A2000CLASS,	0},
      {-1}, {-1}, {-1},
#line 260 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str364,		"AcDbCenterLineActionBody",		SMARTCENTER,	0},
      {-1}, {-1}, {-1},
#line 315 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str368,			"AcDbBlockAlignmentGrip",		ODBX,	0},
      {-1}, {-1},
#line 399 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str371,		"AecDbRefEditStatusTracker",    AEC60, 0},
#line 145 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str372,	"AcDbMLeaderStyle",	SPECIAL, 0},
      {-1},
#line 395 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str374,			"AcDbLSInternalComponent",	DGNLS, 0},
      {-1}, {-1}, {-1},
#line 232 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str378,			"AcDbIdwStream",			ODBX,	0},
#line 259 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str379,		"AcDbCenterMarkActionBody",		SMARTCENTER,	0},
      {-1},
#line 284 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str381,			"AcDbBlockLinearParameterEntity",      	ODBX,	1},
      {-1}, {-1}, {-1}, {-1},
#line 291 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str386,			"AcDbBlockArrayAction",     		ODBX,	0},
      {-1},
#line 305 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str388,			"AcDbBlockStretchAction",	       	ODBX,	0},
      {-1}, {-1}, {-1},
#line 347 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str392,			"AcDbViewRepSource",			ODBX,	0},
#line 168 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str393,	"AcDbShBoolean",	ODBX,	0},
#line 202 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str394,	"AcDbAssocRotatedDimActionBody",	ODBX,	0},
#line 348 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str395,			"AcDbViewRepSourceMgr",			ODBX,	0},
#line 292 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str396,	"AcDbBlockAngularConstraintParameter",  ODBX,	0},
      {-1}, {-1},
#line 353 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str399,				"AcDbDetailSymbol",			ODBX,	1},
#line 174 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str400,	"AcDbShExtrusion",	ODBX,	0},
#line 313 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str401,				"AcDbBlockXYGrip",			ODBX,	0},
#line 123 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str402,	"AcDbColor",		ODBX,	0},
#line 277 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str403,		"AcDbAssocArrayPathParameters",		ODBX,	0},
#line 233 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str404,			"AcDbIdwVersion",			ODBX,	0},
      {-1}, {-1},
#line 298 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str407,	"AcDbBlockVerticalConstraintParameter",	ODBX,	0},
      {-1},
#line 169 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str409,		"AcDbShBox",		ODBX,	0},
#line 170 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str410,	"AcDbShBrep",		ODBX,	0},
#line 235 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str411,	"AcDbAssocViewRepProvisionalPersSubentIdManager",	ODBX,	1},
      {-1},
#line 100 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str413,	"AcIdBlockReference",	ODBX,	1},
      {-1}, {-1},
#line 208 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str416,	"AcDbAssocMLeaderActionBody",		ODBX,	0},
      {-1}, {-1},
#line 374 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str419,	"AcDbOrdinateDimensionObjectContextData",	ODBX,	0},
#line 317 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str420,			"AcDbBlockLinearParameter",		ODBX,	0},
#line 361 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str421,	   		"AcDbImageBackground",			SCENEOE,	0},
#line 288 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str422,			"AcDbBlockXYParameterEntity",		ODBX,	1},
#line 197 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str423,	"AcDbBlockParameterDependencyBody",	ODBX,	0},
      {-1}, {-1},
#line 362 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str426,	   		"AcDbSolidBackground",			SCENEOE,	0},
      {-1},
#line 293 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str428,	"AcDbBlockDiametricConstraintParameter",ODBX,	0},
#line 388 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str429,			"ExAcXREFPanelObject",		SPECIAL, 0},
#line 285 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str430,			"AcDbBlockPointParameterEntity",      	ODBX,	1},
#line 211 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str431,	"AcDbAssocViewRepActionBody",		ODBX,	0},
#line 212 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str432,	"AcDbAssocViewRepActionParam",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 336 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str439,		"AcDbViewRepCutDefinition",		ODBX,	0},
      {-1},
#line 248 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str441,	"AcDbAssocPatchSurfaceActionBody",	ODBX,	0},
      {-1},
#line 171 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str443,	"AcDbShChamfer",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 249 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str447,	"AcDbAssocRestoreEntityStateActionBody",ODBX,	0},
      {-1},
#line 268 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str449,		"AcDbAssocFaceActionParam",	ODBX,	0},
#line 221 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str450,	"AcDbAssocBendIdActionBody",		ODBX,	0},
      {-1},
#line 222 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str452,	"AcDbAssocBendNodeActionBody",		ODBX,	0},
#line 274 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str453,		"AcDbAssocPointRefActionParam",	ODBX,	0},
#line 309 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str454,			"AcDbBlockPolarParameter",		ODBX,	0},
      {-1}, {-1},
#line 236 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str457,	"AcDbAssocProjectedEntityPersSubentIdHolder",	ODBX,	1},
#line 254 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str458,	"AcDbAssocPositionEntityActionBody",	ODBX,	0},
      {-1},
#line 276 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str460,		"AcDbAssocArrayModifyParameters",	ODBX,	0},
      {-1}, {-1},
#line 225 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str463,	"AcDbAssocPartsListActionBody",		ODBX,	0},
      {-1}, {-1},
#line 98 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str466, 	"AcDbDgnReference",   	ODBX,	1},
#line 398 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str467,			"AcDbLSSymbolComponent",	DGNLS, 0},
#line 346 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str468,		"AcDbViewRepSectionDefinition",		ODBX,	0},
#line 215 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str469,	"AcDbAssocViewStyleActionParam",	ODBX,	0},
      {-1},
#line 97 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str471, 	"AcDbPdfReference",   	ODBX,	1},
      {-1}, {-1},
#line 297 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str474,	"AcDbBlockHorizontalConstraintParameter",ODBX,	0},
      {-1}, {-1},
#line 357 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str477,   			"AcDbRenderGlobal",			SCENEOE,	0},
      {-1},
#line 207 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str479,	"AcDbAssocEdgeFilletActionBody",	ODBX,	0},
      {-1},
#line 112 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str481,	"AcDbVbaProject",	ODBX,	0},
#line 243 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str482,	"AcDbAssocFilletSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 253 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str487,		"AcDbAssocBoolOperActionBody",		ODBX,	0},
#line 304 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str488,		"AcDbBlockPolarStretchAction",	       	ODBX,	0},
#line 372 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str489,	"AcDbLeaderObjectContextData",		ODBX,	0},
      {-1},
#line 95 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str491,	"AcDbMLeader",		ODBX,	1},
      {-1}, {-1}, {-1},
#line 287 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str495,			"AcDbBlockPolarGripEntity",		ODBX,	1},
      {-1},
#line 270 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str497,	"AcDbAssocTrimmingPathActionParam",	ODBX,	0},
      {-1},
#line 282 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str499,		"AcDbBlockBasepointParameterEntity",	ODBX,	1},
#line 294 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str500,		"AcDbBlockRadialConstraintParameter",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1},
#line 389 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str513,				"AcDbImpNonPersistentObjectsCollection", ODBX, 0},
      {-1},
#line 279 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str515,	"AcDbAssocArrayRectangularParameters",	ODBX,	0},
      {-1}, {-1},
#line 209 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str518,		"AcDbContextDataManager",		ODBX,	0},
#line 307 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str519,			"AcDbBlockPointParameter",		ODBX,	0},
#line 296 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str520,		"AcDbBlockLinearConstraintParameter",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 219 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str526,	"AcDbAssocBalloonActionBody",		ODBX,	0},
#line 269 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str527,	"AcDbAssocTrimmingBodyActionParam",	ODBX,	0},
#line 230 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str528,		"AcDbFusionBulletin",			ODBX,	0},
      {-1},
#line 105 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str530,	"AcDbProxyObjectWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1},
#line 331 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str533,   			"AcDbCurvePath",			SCENEOE,	0},
      {-1}, {-1}, {-1},
#line 377 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str537,	"AcDbTextObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 194 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str548,	"AcDbAssocGeomDependency",	ODBX,	0},
      {-1},
#line 165 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str550,	"AcDbRevolvedSurface",	ODBX,	1},
      {-1}, {-1},
#line 218 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str553,	"AcDbAssocViewRepHatchManager",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 217 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str557,	"AcDbAssocViewRepHatchActionParam",	ODBX,	0},
#line 316 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str558,		"AcDbBlockAlignmentParameter",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 175 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str562,	"AcDbShFillet",		ODBX,	0},
#line 368 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str563,	"AcDbAnnotScaleObjectContextData",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 144 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str569, "AcDbArcAlignedText",	EXPRESS, 1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 126 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str578, 	"AcDbDwfDefinition",   	ODBX,	0},
#line 216 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str579,	"AcDbAssocViewLabelActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 327 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str584,   		"AcDbBlockPropertiesTableGrip",		ODBX,	0},
#line 375 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str585,	"AcDbRadialDimensionLargeObjectContextData",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 300 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str595,			"AcDbBlockFlipAction",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 213 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str605,	"AcDbAssocViewBorderActionParam",	ODBX,	0},
#line 131 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str606,"AcDbRasterImageDefReactor",	ISM,	0},
      {-1}, {-1},
#line 231 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str609,		"AcDbSynergyBulletin",			ODBX,	0},
#line 104 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str610,	"AcDbProxyEntityWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1}, {-1},
#line 205 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str614,	"AcDbAssocArrayActionBody",		ODBX,	0},
      {-1},
#line 156 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str616,	"AcDbEvalGraph",	ODBX,	0},
      {-1},
#line 116 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str618,	"AcDbIdBuffer",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 310 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str624,				"AcDbBlockPolarGrip",			ODBX,	0},
      {-1},
#line 142 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str626,"AcDbWipeoutVariables",	SPECIAL, 0},
      {-1}, {-1},
#line 396 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str629,			"AcDbLSCompoundComponent",	DGNLS, 0},
      {-1}, {-1}, {-1}, {-1},
#line 281 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str634,		"AcDbBlockAlignmentParameterEntity",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 226 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str644,		"AcDbSynergyMappings",			ODBX,	0},
#line 322 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str645,			"AcDbBlockLookupGrip",			ODBX,	0},
      {-1},
#line 302 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str647,			"AcDbBlockRotateAction",		ODBX,	0},
#line 220 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str648,	"AcDbAssocFdMLeaderActionBody",		ODBX,	0},
      {-1}, {-1},
#line 240 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str651,	"AcDbAssocBlendSurfaceActionBody",	ODBX,	0},
#line 308 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str652,			"AcDbBlockRotationParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 137 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str668,	"AcDbSunStudy",		SCENEOE, 0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1},
#line 188 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str681, 		"AcDbPersSubentManager",	ODBX, 0},
      {-1},
#line 162 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str683,		"AcDbLoftedSurface",	ODBX,	1},
#line 369 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str684,	"AcDbBlkrefObjectContextData",		ODBX,	0},
      {-1},
#line 163 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str686,		"AcDbNurbSurface",	ODBX,	1},
#line 311 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str687,			"AcDbBlockRotationGrip",		ODBX,	0},
      {-1},
#line 290 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str689,		"AcDbBlockRepresentationData",     	ODBX,	0},
      {-1},
#line 324 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str691,			"AcDbBlockXYParameter",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 373 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str695,	"AcDbMLeaderObjectContextData",		ODBX,	0},
#line 328 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str696,		"AcDbDynamicBlockProxyNode",	       	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 329 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str704,"AcDbDynamicBlockPurgePreventer",      	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 364 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str709,	   		"AcDbGradientBackground",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 323 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str718,   			"AcDbBlockUserParameter",		ODBX,	0},
#line 250 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str719,	"AcDbAssocRevolvedSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1},
#line 306 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str750,			"AcDbBlockLookupParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 320 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str758,				"AcDbBlockFlipGrip",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 319 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str768,			"AcDbBlockFlipParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 224 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str778,	"AcDbAssocBendTableActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 242 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str799,	"AcDbAssocExtrudedSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 125 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str803, 	"AcDbDgnDefinition",   	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 127 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str808, 	"AcDbPdfDefinition",   	ODBX,	0},
#line 360 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str809,	   		"AcDbSkyBackground",			SCENEOE,	0},
      {-1}, {-1},
#line 301 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str812,			"AcDbBlockLookupAction",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 161 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str820,	"AcDbExtrudedSurface",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 312 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str859,			"AcDbBlockVisibilityGrip",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 325 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str874,		"AcDbBlockVisibilityParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 314 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str891,		"AcDbBlockGripExpr",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 363 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str1038,	   	"AcDbGroundPlaneBackground",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1},
#line 318 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str1043,		"AcDbBlockBasepointParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 371 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str1131,	"AcDbFcfObjectContextData",		ODBX,	0}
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
#line 407 "src/dxfclasses.in"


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
        case SMARTCENTERCLASS:
          return dwg_add_class (dwg, dxfname, result->cppname, "AcDbSmartCenter", result->isent);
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
            char appname[160];
            if (strEQc (dxfname, "MLEADERSTYLE"))
              strcpy (appname, "ACDB_MLEADERSTYLE_CLASS");
            else if (strEQc (dxfname, "WIPEOUT"))
              strcpy (appname, "WipeOut|Product Desc: Object Enabler for WipeOut "
                      "entity | Company: Autodesk, Inc. | WEB Address: "
                      "www.autodesk.com");
            else if (strEQc (dxfname, "WIPEOUTVARIABLES"))
              strcpy (appname, "\"WipeOut|Product Desc:     WipeOut Dbx "
                      "Application|Company:          Autodesk, Inc.|WEB "
                      "Address:      www.autodesk.com\"");
            else if (strEQc (dxfname, "DIMASSOC"))
              strcpy (appname, "AcDbDimAssoc|Product Desc:     AcDim ARX App For Dimension");
            else if (memBEGINc (dxfname, "PARTIAL_VIEWING_"))
              strcpy (appname, "OdDbPartialViewing|https://www.opendesign.com Teigha(R) Core Db");
            else if (strEQc (dxfname, "LAYOUTPRINTCONFIG"))
              strcpy (appname, "CSD_APP");
            else if (strEQc (dxfname, "CAMERA"))
              strcpy (appname, "ACCAMERA");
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
