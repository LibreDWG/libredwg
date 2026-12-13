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
// other imports
int dwg_add_class (Dwg_Data *restrict dwg, const char *const restrict dxfname,
                   const char *const restrict cppname, const char *const restrict appname,
                   const bool is_entity);
// export
EXPORT int dwg_require_class (Dwg_Data *restrict dwg,
                              const char *const restrict dxfname, const size_t len);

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

#line 72 "src/dxfclasses.in"
struct Dwg_DXFClass {int name; const char *const cppname; unsigned apptype:4; unsigned isent:1;};

GCC46_DIAG_IGNORE(-Wmissing-field-initializers);

#define TOTAL_KEYWORDS 291
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 46
#define MIN_HASH_VALUE 4
#define MAX_HASH_VALUE 1076
/* maximum key range = 1073, duplicates = 0 */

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
      1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077,
      1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077,
      1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077,
      1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077,
      1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077,
         0,    0, 1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077,
      1077, 1077, 1077, 1077, 1077,    0,  330,    5,  295,   15,
       380,  195,   35,   15,   85,   10,  130,  210,   65,   15,
       150, 1077,  105,   40,  165,  305,  345,   45,   30,  355,
         5, 1077, 1077, 1077, 1077,   70, 1077,    0, 1077,    0,
      1077,   10, 1077, 1077, 1077,    0, 1077, 1077, 1077, 1077,
      1077,    0,    5, 1077, 1077, 1077,    0, 1077, 1077, 1077,
      1077, 1077, 1077, 1077, 1077, 1077, 1077, 1077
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
    char stringpool_str14[sizeof("McDbContainer2")];
    char stringpool_str19[sizeof("MESH")];
    char stringpool_str20[sizeof("LIGHT")];
    char stringpool_str23[sizeof("MATERIAL")];
    char stringpool_str26[sizeof("mcsDbObject")];
    char stringpool_str28[sizeof("AcDbGeoMapDef")];
    char stringpool_str31[sizeof("spdsRelationMark")];
    char stringpool_str32[sizeof("TABLECONTENT")];
    char stringpool_str46[sizeof("ACDBVIEWREP")];
    char stringpool_str51[sizeof("ACDBVIEWREPIMAGE")];
    char stringpool_str54[sizeof("ACDBVIEWREPSTANDARD")];
    char stringpool_str55[sizeof("ACDBNOTETEMPLATEDATA")];
    char stringpool_str57[sizeof("NOTEPOSITION")];
    char stringpool_str60[sizeof("SECTION_MANAGER")];
    char stringpool_str63[sizeof("DIMASSOC")];
    char stringpool_str65[sizeof("TABLESTYLE")];
    char stringpool_str70[sizeof("ACDBSECTIONVIEWSTYLE")];
    char stringpool_str72[sizeof("ACDBREDIRECTIONSSTREAM")];
    char stringpool_str75[sizeof("ACDBASSOCACTION")];
    char stringpool_str78[sizeof("ACSH_HISTORY_CLASS")];
    char stringpool_str80[sizeof("ACDBASSOCACTIONPARAM")];
    char stringpool_str81[sizeof("ACSH_WEDGE_CLASS")];
    char stringpool_str82[sizeof("LSDEFINITION")];
    char stringpool_str83[sizeof("ROTATIONPARAMETERENTITY")];
    char stringpool_str84[sizeof("ACDBASSOCEDGEACTIONPARAM")];
    char stringpool_str87[sizeof("ACDBVIEWREPORIENTATION")];
    char stringpool_str90[sizeof("ACDBVIEWREPORIENTATIONDEF")];
    char stringpool_str93[sizeof("SORTENTSTABLE")];
    char stringpool_str95[sizeof("ACDBASSOCEDGECHAMFERACTIONBODY")];
    char stringpool_str96[sizeof("LAYER_INDEX")];
    char stringpool_str97[sizeof("SWEPTSURFACE")];
    char stringpool_str102[sizeof("ACDBASSOCASMBODYACTIONPARAM")];
    char stringpool_str106[sizeof("SECTIONLINE")];
    char stringpool_str108[sizeof("ACDBASSOCCOMPOUNDACTIONPARAM")];
    char stringpool_str112[sizeof("ACDBASSOCOFFSETSURFACEACTIONBODY")];
    char stringpool_str114[sizeof("ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY")];
    char stringpool_str117[sizeof("PARTIAL_VIEWING_FILTER")];
    char stringpool_str121[sizeof("ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY")];
    char stringpool_str126[sizeof("SECTION_SETTINGS")];
    char stringpool_str128[sizeof("SECTIONOBJECT")];
    char stringpool_str131[sizeof("PARTIAL_VIEWING_INDEX")];
    char stringpool_str134[sizeof("ACDBMOTIONPATH")];
    char stringpool_str135[sizeof("ACSH_CONE_CLASS")];
    char stringpool_str139[sizeof("ACDBVIEWREPPROJECTIONDEF")];
    char stringpool_str141[sizeof("ACDBASSOCNETWORK")];
    char stringpool_str144[sizeof("ACDBASSOCALIGNEDDIMACTIONBODY")];
    char stringpool_str145[sizeof("ACDBASSOC3POINTANGULARDIMACTIONBODY")];
    char stringpool_str148[sizeof("ACSH_SUBENT_COLOR_CLASS")];
    char stringpool_str149[sizeof("POSITIONMARKER")];
    char stringpool_str150[sizeof("RASTERVARIABLES")];
    char stringpool_str154[sizeof("LIGHTLIST")];
    char stringpool_str155[sizeof("ACDBASSOCORDINATEDIMACTIONBODY")];
    char stringpool_str156[sizeof("ACDBASSOCOBJECTACTIONPARAM")];
    char stringpool_str158[sizeof("ACDBASSOCNETWORKSURFACEACTIONBODY")];
    char stringpool_str162[sizeof("ACDBASSOCEXTENDSURFACEACTIONBODY")];
    char stringpool_str164[sizeof("ACSH_CYLINDER_CLASS")];
    char stringpool_str169[sizeof("EXACXREFPANELOBJECT")];
    char stringpool_str170[sizeof("RTEXT")];
    char stringpool_str171[sizeof("LAYOUT")];
    char stringpool_str173[sizeof("ARC_DIMENSION")];
    char stringpool_str179[sizeof("FLIPPARAMETERENTITY")];
    char stringpool_str180[sizeof("ACDBVIEWREPBLOCKREFERENCE")];
    char stringpool_str182[sizeof("PLANESURFACE")];
    char stringpool_str183[sizeof("ACDBPOINTPATH")];
    char stringpool_str186[sizeof("BLOCKXYGRIP")];
    char stringpool_str192[sizeof("ACDBASSOCREFTABLEACTIONBODY")];
    char stringpool_str195[sizeof("ACAD_TABLE")];
    char stringpool_str196[sizeof("DRAWINGVIEW")];
    char stringpool_str200[sizeof("ACDBPLACEHOLDER")];
    char stringpool_str201[sizeof("ACDBASSOCINVENTORPERSSUBENTIDMANAGER")];
    char stringpool_str203[sizeof("ACDBVIEWREPFUSIONSOURCE")];
    char stringpool_str206[sizeof("ACSH_SUBENT_MATERIAL_CLASS")];
    char stringpool_str211[sizeof("ACSH_SWEEP_CLASS")];
    char stringpool_str214[sizeof("ACDBDETAILVIEWSTYLE")];
    char stringpool_str215[sizeof("IMAGE")];
    char stringpool_str216[sizeof("BLOCKSCALEACTION")];
    char stringpool_str217[sizeof("XRECORD")];
    char stringpool_str219[sizeof("ACDBASSOCPATHACTIONPARAM")];
    char stringpool_str222[sizeof("PLOTSETTINGS")];
    char stringpool_str223[sizeof("TABLEGEOMETRY")];
    char stringpool_str226[sizeof("ACSH_TORUS_CLASS")];
    char stringpool_str227[sizeof("ACDBASSOCLOFTEDSURFACEACTIONBODY")];
    char stringpool_str228[sizeof("SPATIAL_INDEX")];
    char stringpool_str231[sizeof("ACDBCENTERMARKPATTERNACTIONBODY")];
    char stringpool_str236[sizeof("RENDERENTRY")];
    char stringpool_str238[sizeof("spdsLevelMark")];
    char stringpool_str240[sizeof("ACDBASSOCEXTERNALPERSSUBENTIDHOLDER")];
    char stringpool_str242[sizeof("ACDBVIEWREPDETAILDEFINITION")];
    char stringpool_str244[sizeof("OLE2FRAME")];
    char stringpool_str249[sizeof("LSSTROKEPATTERNCOMPONENT")];
    char stringpool_str252[sizeof("ACDB_TEXTOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str256[sizeof("ACDBASSOCPLANESURFACEACTIONBODY")];
    char stringpool_str258[sizeof("ACDBASSOCOSNAPPOINTREFACTIONPARAM")];
    char stringpool_str260[sizeof("ACSH_LOFT_CLASS")];
    char stringpool_str261[sizeof("ACDBASSOCPERSSUBENTMANAGER")];
    char stringpool_str263[sizeof("ACSH_REVOLVE_CLASS")];
    char stringpool_str271[sizeof("RAPIDRTRENDERSETTINGS")];
    char stringpool_str276[sizeof("ACDBASSOCPATCHSURFACEACTIONBODY")];
    char stringpool_str278[sizeof("ACDB_ALDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str280[sizeof("ACDBASSOCTRIMSURFACEACTIONBODY")];
    char stringpool_str284[sizeof("SPATIAL_FILTER")];
    char stringpool_str286[sizeof("VISUALSTYLE")];
    char stringpool_str290[sizeof("BLOCKLINEARGRIP")];
    char stringpool_str293[sizeof("CONTEXTDATAMANAGER")];
    char stringpool_str296[sizeof("ACDBASSOCSWEPTSURFACEACTIONBODY")];
    char stringpool_str297[sizeof("ACSH_SPHERE_CLASS")];
    char stringpool_str303[sizeof("ACDBASSOCALIGNEDIMACTIONBODY")];
    char stringpool_str304[sizeof("ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str306[sizeof("BLOCKALIGNEDCONSTRAINTPARAMETER")];
    char stringpool_str308[sizeof("SUN")];
    char stringpool_str309[sizeof("BLOCKHORIZONTALCONSTRAINTPARAMETER")];
    char stringpool_str312[sizeof("LAYOUTPRINTCONFIG")];
    char stringpool_str317[sizeof("SURFACE")];
    char stringpool_str319[sizeof("ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str325[sizeof("ACDBSMARTCENTERACTIONBODY")];
    char stringpool_str327[sizeof("WIPEOUT")];
    char stringpool_str329[sizeof("ACDBSMARTCENTERACTIONBODYBASE")];
    char stringpool_str330[sizeof("BLOCKPROPERTIESTABLE")];
    char stringpool_str334[sizeof("ACDBPOINTCLOUD")];
    char stringpool_str336[sizeof("ACDBPOINTCLOUDEX")];
    char stringpool_str337[sizeof("ACDBPOINTCLOUDDEF")];
    char stringpool_str339[sizeof("ACDBPOINTCLOUDDEFEX")];
    char stringpool_str340[sizeof("ACDBPOINTCLOUDDEF_EX")];
    char stringpool_str341[sizeof("AEC_REFEDIT_STATUS_TRACKER")];
    char stringpool_str342[sizeof("ACDBPOINTCLOUDCOLORMAP")];
    char stringpool_str345[sizeof("ACDBPOINTCLOUDDEF_REACTOR")];
    char stringpool_str346[sizeof("LSPOINTCOMPONENT")];
    char stringpool_str347[sizeof("ACDBREFERENCEDATA")];
    char stringpool_str348[sizeof("ACDBPOINTCLOUDDEF_REACTOR_EX")];
    char stringpool_str349[sizeof("ACDBASSOCROTATEDDIMACTIONBODY")];
    char stringpool_str351[sizeof("DWFUNDERLAY")];
    char stringpool_str352[sizeof("DBCOLOR")];
    char stringpool_str353[sizeof("MENTALRAYRENDERSETTINGS")];
    char stringpool_str354[sizeof("LSINTERNALCOMPONENT")];
    char stringpool_str357[sizeof("ACDBVIEWREPSOURCE")];
    char stringpool_str358[sizeof("BLOCKSTRETCHACTION")];
    char stringpool_str360[sizeof("ACDBVIEWREPSOURCEMGR")];
    char stringpool_str362[sizeof("RENDERENVIRONMENT")];
    char stringpool_str363[sizeof("ACIDBLOCKREFERENCE")];
    char stringpool_str367[sizeof("ACDBASSOCRESTOREENTITYSTATEACTIONBODY")];
    char stringpool_str369[sizeof("ACDBVIEWREPMODELPLANEDEF")];
    char stringpool_str370[sizeof("BLOCKMOVEACTION")];
    char stringpool_str371[sizeof("BLOCKANGULARCONSTRAINTPARAMETER")];
    char stringpool_str372[sizeof("ACDBVIEWREPMODELSPACESOURCE")];
    char stringpool_str373[sizeof("ACSH_BOOLEAN_CLASS")];
    char stringpool_str376[sizeof("ACDBASSOCCOORDSYSTEMACTIONPARAM")];
    char stringpool_str378[sizeof("BLOCKALIGNMENTGRIP")];
    char stringpool_str383[sizeof("ACDB_RADIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str385[sizeof("BLOCKLINEARPARAMETER")];
    char stringpool_str386[sizeof("ACDBASSOCDIMDEPENDENCYBODY")];
    char stringpool_str388[sizeof("ACSH_PYRAMID_CLASS")];
    char stringpool_str389[sizeof("ACDBVIEWREPCUTDEFINITION")];
    char stringpool_str394[sizeof("ACSH_BOX_CLASS")];
    char stringpool_str396[sizeof("ACAD_EVALUATION_GRAPH")];
    char stringpool_str398[sizeof("DICTIONARYVAR")];
    char stringpool_str402[sizeof("CELLSTYLEMAP")];
    char stringpool_str403[sizeof("ACDBASSOCPOINTREFACTIONPARAM")];
    char stringpool_str404[sizeof("BLOCKPOLARPARAMETER")];
    char stringpool_str405[sizeof("POLARGRIPENTITY")];
    char stringpool_str408[sizeof("ACDBASSOCPOSITIONENTITYACTIONBODY")];
    char stringpool_str409[sizeof("ACDBDICTIONARYWDFLT")];
    char stringpool_str410[sizeof("ACSH_EXTRUSION_CLASS")];
    char stringpool_str412[sizeof("ACDBEDGEEXTENSIONACTIONBODY")];
    char stringpool_str413[sizeof("ACSH_CHAMFER_CLASS")];
    char stringpool_str416[sizeof("SOLID_BACKGROUND")];
    char stringpool_str417[sizeof("ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER")];
    char stringpool_str418[sizeof("ACDBIDWSTREAM")];
    char stringpool_str419[sizeof("RAPIDRTRENDERENVIRONMENT")];
    char stringpool_str420[sizeof("ACDBVIEWREPINVENTORSOURCE")];
    char stringpool_str424[sizeof("ACDBASSOCDEPENDENCY")];
    char stringpool_str425[sizeof("LWPOLYLINE")];
    char stringpool_str428[sizeof("ACDBASSOCPARTSLISTACTIONBODY")];
    char stringpool_str429[sizeof("ACDBASSOCARRAYPOLARPARAMETERS")];
    char stringpool_str430[sizeof("ACDBASSOCARRAYMODIFYACTIONBODY")];
    char stringpool_str431[sizeof("ACDBASSOCBALLOONACTIONBODY")];
    char stringpool_str432[sizeof("ACDBASSOCBOOLOPERACTIONBODY")];
    char stringpool_str434[sizeof("ACDB_LEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str438[sizeof("BLOCKPOLARSTRETCHACTION")];
    char stringpool_str441[sizeof("ACDBSYMODELSPACEVIEWSELSET")];
    char stringpool_str446[sizeof("BLOCKXYPARAMETER")];
    char stringpool_str448[sizeof("ACDBVIEWREPSECTIONDEFINITION")];
    char stringpool_str449[sizeof("ACDBASSOCFACEACTIONPARAM")];
    char stringpool_str451[sizeof("VBA_PROJECT")];
    char stringpool_str458[sizeof("NPOCOLLECTION")];
    char stringpool_str460[sizeof("ACSH_BREP_CLASS")];
    char stringpool_str461[sizeof("MULTILEADER")];
    char stringpool_str462[sizeof("RENDERGLOBAL")];
    char stringpool_str464[sizeof("BLOCKPOINTPARAMETER")];
    char stringpool_str465[sizeof("ACDBASSOCVIEWSYMBOLACTIONPARAM")];
    char stringpool_str467[sizeof("LSSYMBOLCOMPONENT")];
    char stringpool_str473[sizeof("ACDBCURVEPATH")];
    char stringpool_str474[sizeof("ACDBASSOCEDGEFILLETACTIONBODY")];
    char stringpool_str477[sizeof("ACDBASSOCFILLETSURFACEACTIONBODY")];
    char stringpool_str478[sizeof("BLOCKDIAMETRICCONSTRAINTPARAMETER")];
    char stringpool_str480[sizeof("ACDBASSOCBENDIDACTIONBODY")];
    char stringpool_str482[sizeof("ACDBASSOCBENDNODEACTIONBODY")];
    char stringpool_str484[sizeof("ACDBIDWVERSION")];
    char stringpool_str487[sizeof("ACDBASSOCTRIMMINGPATHACTIONPARAM")];
    char stringpool_str489[sizeof("ACDBCENTERMARKACTIONBODY")];
    char stringpool_str494[sizeof("ACDBCENTERLINEACTIONBODY")];
    char stringpool_str495[sizeof("BLOCKRADIALCONSTRAINTPARAMETER")];
    char stringpool_str496[sizeof("ACDBASSOCVERTEXACTIONPARAM")];
    char stringpool_str500[sizeof("POINTPARAMETERENTITY")];
    char stringpool_str501[sizeof("DGNUNDERLAY")];
    char stringpool_str503[sizeof("ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str511[sizeof("LINEARPARAMETERENTITY")];
    char stringpool_str512[sizeof("MLEADERSTYLE")];
    char stringpool_str513[sizeof("IMAGEDEF")];
    char stringpool_str516[sizeof("BLOCKARRAYACTION")];
    char stringpool_str520[sizeof("BLOCKLINEARCONSTRAINTPARAMETER")];
    char stringpool_str523[sizeof("ACDBFUSIONBULLETIN")];
    char stringpool_str529[sizeof("BLOCKPROPERTIESTABLEGRIP")];
    char stringpool_str533[sizeof("ACDBASSOCARRAYPATHPARAMETERS")];
    char stringpool_str536[sizeof("ACDBASSOCVIEWREPACTIONBODY")];
    char stringpool_str537[sizeof("ACDBASSOCVIEWREPACTIONPARAM")];
    char stringpool_str538[sizeof("ACDBBLOCKPARAMDEPENDENCYBODY")];
    char stringpool_str540[sizeof("BLOCKFLIPACTION")];
    char stringpool_str542[sizeof("BLOCKVERTICALCONSTRAINTPARAMETER")];
    char stringpool_str547[sizeof("ACSH_FILLET_CLASS")];
    char stringpool_str548[sizeof("BLOCKALIGNMENTPARAMETER")];
    char stringpool_str549[sizeof("BLOCKPOLARGRIP")];
    char stringpool_str552[sizeof("XYPARAMETERENTITY")];
    char stringpool_str556[sizeof("ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER")];
    char stringpool_str558[sizeof("ACDBASSOCVIEWREPHATCHMANAGER")];
    char stringpool_str562[sizeof("ACDBASSOCVIEWREPHATCHACTIONPARAM")];
    char stringpool_str564[sizeof("BASEPOINTPARAMETERENTITY")];
    char stringpool_str571[sizeof("WIPEOUTVARIABLES")];
    char stringpool_str573[sizeof("ACDB_DMDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str579[sizeof("DETAILBOUNDARY")];
    char stringpool_str580[sizeof("ACDBASSOCARRAYMODIFYPARAMETERS")];
    char stringpool_str582[sizeof("BLOCKROTATEACTION")];
    char stringpool_str587[sizeof("BLOCKROTATIONPARAMETER")];
    char stringpool_str591[sizeof("ACDBASSOCMLEADERACTIONBODY")];
    char stringpool_str594[sizeof("ARCALIGNEDTEXT")];
    char stringpool_str595[sizeof("BLOCKLOOKUPGRIP")];
    char stringpool_str601[sizeof("PDFUNDERLAY")];
    char stringpool_str603[sizeof("DWFDEFINITION")];
    char stringpool_str611[sizeof("IMAGE_BACKGROUND")];
    char stringpool_str612[sizeof("BLOCKROTATIONGRIP")];
    char stringpool_str616[sizeof("ACDBPERSSUBENTMANAGER")];
    char stringpool_str618[sizeof("SUNSTUDY")];
    char stringpool_str620[sizeof("ACAD_PROXY_OBJECT_WRAPPER")];
    char stringpool_str623[sizeof("ACDBASSOCGEOMDEPENDENCY")];
    char stringpool_str624[sizeof("ACDBASSOCVIEWSTYLEACTIONPARAM")];
    char stringpool_str626[sizeof("NURBSURFACE")];
    char stringpool_str630[sizeof("ACDBASSOCARRAYRECTANGULARPARAMETERS")];
    char stringpool_str633[sizeof("ACDBASSOCFDMLEADERACTIONBODY")];
    char stringpool_str634[sizeof("ACDB_BLKREFOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str644[sizeof("ACDB_BLOCKREPRESENTATION_DATA")];
    char stringpool_str650[sizeof("EXTRUDEDSURFACE")];
    char stringpool_str654[sizeof("LSCOMPOUNDCOMPONENT")];
    char stringpool_str664[sizeof("GRADIENT_BACKGROUND")];
    char stringpool_str683[sizeof("IDBUFFER")];
    char stringpool_str685[sizeof("REVOLVEDSURFACE")];
    char stringpool_str690[sizeof("BLOCKLOOKUPPARAMETER")];
    char stringpool_str694[sizeof("ACDBASSOCREVOLVEDSURFACEACTIONBODY")];
    char stringpool_str696[sizeof("ACDB_DYNAMICBLOCKPROXYNODE")];
    char stringpool_str700[sizeof("ACAD_PROXY_ENTITY_WRAPPER")];
    char stringpool_str703[sizeof("LOFTEDSURFACE")];
    char stringpool_str704[sizeof("ACDBSYNERGYBULLETIN")];
    char stringpool_str714[sizeof("ACDBASSOCVIEWLABELACTIONPARAM")];
    char stringpool_str716[sizeof("ACDBASSOCBLENDSURFACEACTIONBODY")];
    char stringpool_str718[sizeof("BLOCKFLIPGRIP")];
    char stringpool_str724[sizeof("ACDBSYNERGYMAPPINGS")];
    char stringpool_str733[sizeof("ACDBASSOCBENDTABLEACTIONBODY")];
    char stringpool_str747[sizeof("BLOCKLOOKUPACTION")];
    char stringpool_str749[sizeof("SKYLIGHT_BACKGROUND")];
    char stringpool_str750[sizeof("ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str753[sizeof("DGNDEFINITION")];
    char stringpool_str754[sizeof("ACDBASSOCARRAYACTIONBODY")];
    char stringpool_str755[sizeof("ACDBASSOCVIEWBORDERACTIONPARAM")];
    char stringpool_str779[sizeof("ACDBASSOCEXTRUDEDSURFACEACTIONBODY")];
    char stringpool_str791[sizeof("IMAGEDEF_REACTOR")];
    char stringpool_str796[sizeof("BLOCKGRIPLOCATIONCOMPONENT")];
    char stringpool_str807[sizeof("ACDBASSOCTRIMMINGBODYACTIONPARAM")];
    char stringpool_str813[sizeof("BLOCKUSERPARAMETER")];
    char stringpool_str853[sizeof("PDFDEFINITION")];
    char stringpool_str874[sizeof("ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION")];
    char stringpool_str888[sizeof("BLOCKFLIPPARAMETER")];
    char stringpool_str889[sizeof("ALIGNMENTPARAMETERENTITY")];
    char stringpool_str940[sizeof("ACDB_MLEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str963[sizeof("BLOCKBASEPOINTPARAMETER")];
    char stringpool_str989[sizeof("BLOCKVISIBILITYGRIP")];
    char stringpool_str1009[sizeof("BLOCKVISIBILITYPARAMETER")];
    char stringpool_str1058[sizeof("GROUND_PLANE_BACKGROUND")];
    char stringpool_str1076[sizeof("ACDB_FCFOBJECTCONTEXTDATA_CLASS")];
  };
static const struct stringpool_t stringpool_contents =
  {
    "Wall",
    "HATCH",
    "Format",
    "DATATABLE",
    "SCALE",
    "McDbContainer2",
    "MESH",
    "LIGHT",
    "MATERIAL",
    "mcsDbObject",
    "AcDbGeoMapDef",
    "spdsRelationMark",
    "TABLECONTENT",
    "ACDBVIEWREP",
    "ACDBVIEWREPIMAGE",
    "ACDBVIEWREPSTANDARD",
    "ACDBNOTETEMPLATEDATA",
    "NOTEPOSITION",
    "SECTION_MANAGER",
    "DIMASSOC",
    "TABLESTYLE",
    "ACDBSECTIONVIEWSTYLE",
    "ACDBREDIRECTIONSSTREAM",
    "ACDBASSOCACTION",
    "ACSH_HISTORY_CLASS",
    "ACDBASSOCACTIONPARAM",
    "ACSH_WEDGE_CLASS",
    "LSDEFINITION",
    "ROTATIONPARAMETERENTITY",
    "ACDBASSOCEDGEACTIONPARAM",
    "ACDBVIEWREPORIENTATION",
    "ACDBVIEWREPORIENTATIONDEF",
    "SORTENTSTABLE",
    "ACDBASSOCEDGECHAMFERACTIONBODY",
    "LAYER_INDEX",
    "SWEPTSURFACE",
    "ACDBASSOCASMBODYACTIONPARAM",
    "SECTIONLINE",
    "ACDBASSOCCOMPOUNDACTIONPARAM",
    "ACDBASSOCOFFSETSURFACEACTIONBODY",
    "ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY",
    "PARTIAL_VIEWING_FILTER",
    "ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY",
    "SECTION_SETTINGS",
    "SECTIONOBJECT",
    "PARTIAL_VIEWING_INDEX",
    "ACDBMOTIONPATH",
    "ACSH_CONE_CLASS",
    "ACDBVIEWREPPROJECTIONDEF",
    "ACDBASSOCNETWORK",
    "ACDBASSOCALIGNEDDIMACTIONBODY",
    "ACDBASSOC3POINTANGULARDIMACTIONBODY",
    "ACSH_SUBENT_COLOR_CLASS",
    "POSITIONMARKER",
    "RASTERVARIABLES",
    "LIGHTLIST",
    "ACDBASSOCORDINATEDIMACTIONBODY",
    "ACDBASSOCOBJECTACTIONPARAM",
    "ACDBASSOCNETWORKSURFACEACTIONBODY",
    "ACDBASSOCEXTENDSURFACEACTIONBODY",
    "ACSH_CYLINDER_CLASS",
    "EXACXREFPANELOBJECT",
    "RTEXT",
    "LAYOUT",
    "ARC_DIMENSION",
    "FLIPPARAMETERENTITY",
    "ACDBVIEWREPBLOCKREFERENCE",
    "PLANESURFACE",
    "ACDBPOINTPATH",
    "BLOCKXYGRIP",
    "ACDBASSOCREFTABLEACTIONBODY",
    "ACAD_TABLE",
    "DRAWINGVIEW",
    "ACDBPLACEHOLDER",
    "ACDBASSOCINVENTORPERSSUBENTIDMANAGER",
    "ACDBVIEWREPFUSIONSOURCE",
    "ACSH_SUBENT_MATERIAL_CLASS",
    "ACSH_SWEEP_CLASS",
    "ACDBDETAILVIEWSTYLE",
    "IMAGE",
    "BLOCKSCALEACTION",
    "XRECORD",
    "ACDBASSOCPATHACTIONPARAM",
    "PLOTSETTINGS",
    "TABLEGEOMETRY",
    "ACSH_TORUS_CLASS",
    "ACDBASSOCLOFTEDSURFACEACTIONBODY",
    "SPATIAL_INDEX",
    "ACDBCENTERMARKPATTERNACTIONBODY",
    "RENDERENTRY",
    "spdsLevelMark",
    "ACDBASSOCEXTERNALPERSSUBENTIDHOLDER",
    "ACDBVIEWREPDETAILDEFINITION",
    "OLE2FRAME",
    "LSSTROKEPATTERNCOMPONENT",
    "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCPLANESURFACEACTIONBODY",
    "ACDBASSOCOSNAPPOINTREFACTIONPARAM",
    "ACSH_LOFT_CLASS",
    "ACDBASSOCPERSSUBENTMANAGER",
    "ACSH_REVOLVE_CLASS",
    "RAPIDRTRENDERSETTINGS",
    "ACDBASSOCPATCHSURFACEACTIONBODY",
    "ACDB_ALDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCTRIMSURFACEACTIONBODY",
    "SPATIAL_FILTER",
    "VISUALSTYLE",
    "BLOCKLINEARGRIP",
    "CONTEXTDATAMANAGER",
    "ACDBASSOCSWEPTSURFACEACTIONBODY",
    "ACSH_SPHERE_CLASS",
    "ACDBASSOCALIGNEDIMACTIONBODY",
    "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",
    "BLOCKALIGNEDCONSTRAINTPARAMETER",
    "SUN",
    "BLOCKHORIZONTALCONSTRAINTPARAMETER",
    "LAYOUTPRINTCONFIG",
    "SURFACE",
    "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBSMARTCENTERACTIONBODY",
    "WIPEOUT",
    "ACDBSMARTCENTERACTIONBODYBASE",
    "BLOCKPROPERTIESTABLE",
    "ACDBPOINTCLOUD",
    "ACDBPOINTCLOUDEX",
    "ACDBPOINTCLOUDDEF",
    "ACDBPOINTCLOUDDEFEX",
    "ACDBPOINTCLOUDDEF_EX",
    "AEC_REFEDIT_STATUS_TRACKER",
    "ACDBPOINTCLOUDCOLORMAP",
    "ACDBPOINTCLOUDDEF_REACTOR",
    "LSPOINTCOMPONENT",
    "ACDBREFERENCEDATA",
    "ACDBPOINTCLOUDDEF_REACTOR_EX",
    "ACDBASSOCROTATEDDIMACTIONBODY",
    "DWFUNDERLAY",
    "DBCOLOR",
    "MENTALRAYRENDERSETTINGS",
    "LSINTERNALCOMPONENT",
    "ACDBVIEWREPSOURCE",
    "BLOCKSTRETCHACTION",
    "ACDBVIEWREPSOURCEMGR",
    "RENDERENVIRONMENT",
    "ACIDBLOCKREFERENCE",
    "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",
    "ACDBVIEWREPMODELPLANEDEF",
    "BLOCKMOVEACTION",
    "BLOCKANGULARCONSTRAINTPARAMETER",
    "ACDBVIEWREPMODELSPACESOURCE",
    "ACSH_BOOLEAN_CLASS",
    "ACDBASSOCCOORDSYSTEMACTIONPARAM",
    "BLOCKALIGNMENTGRIP",
    "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",
    "BLOCKLINEARPARAMETER",
    "ACDBASSOCDIMDEPENDENCYBODY",
    "ACSH_PYRAMID_CLASS",
    "ACDBVIEWREPCUTDEFINITION",
    "ACSH_BOX_CLASS",
    "ACAD_EVALUATION_GRAPH",
    "DICTIONARYVAR",
    "CELLSTYLEMAP",
    "ACDBASSOCPOINTREFACTIONPARAM",
    "BLOCKPOLARPARAMETER",
    "POLARGRIPENTITY",
    "ACDBASSOCPOSITIONENTITYACTIONBODY",
    "ACDBDICTIONARYWDFLT",
    "ACSH_EXTRUSION_CLASS",
    "ACDBEDGEEXTENSIONACTIONBODY",
    "ACSH_CHAMFER_CLASS",
    "SOLID_BACKGROUND",
    "ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER",
    "ACDBIDWSTREAM",
    "RAPIDRTRENDERENVIRONMENT",
    "ACDBVIEWREPINVENTORSOURCE",
    "ACDBASSOCDEPENDENCY",
    "LWPOLYLINE",
    "ACDBASSOCPARTSLISTACTIONBODY",
    "ACDBASSOCARRAYPOLARPARAMETERS",
    "ACDBASSOCARRAYMODIFYACTIONBODY",
    "ACDBASSOCBALLOONACTIONBODY",
    "ACDBASSOCBOOLOPERACTIONBODY",
    "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",
    "BLOCKPOLARSTRETCHACTION",
    "ACDBSYMODELSPACEVIEWSELSET",
    "BLOCKXYPARAMETER",
    "ACDBVIEWREPSECTIONDEFINITION",
    "ACDBASSOCFACEACTIONPARAM",
    "VBA_PROJECT",
    "NPOCOLLECTION",
    "ACSH_BREP_CLASS",
    "MULTILEADER",
    "RENDERGLOBAL",
    "BLOCKPOINTPARAMETER",
    "ACDBASSOCVIEWSYMBOLACTIONPARAM",
    "LSSYMBOLCOMPONENT",
    "ACDBCURVEPATH",
    "ACDBASSOCEDGEFILLETACTIONBODY",
    "ACDBASSOCFILLETSURFACEACTIONBODY",
    "BLOCKDIAMETRICCONSTRAINTPARAMETER",
    "ACDBASSOCBENDIDACTIONBODY",
    "ACDBASSOCBENDNODEACTIONBODY",
    "ACDBIDWVERSION",
    "ACDBASSOCTRIMMINGPATHACTIONPARAM",
    "ACDBCENTERMARKACTIONBODY",
    "ACDBCENTERLINEACTIONBODY",
    "BLOCKRADIALCONSTRAINTPARAMETER",
    "ACDBASSOCVERTEXACTIONPARAM",
    "POINTPARAMETERENTITY",
    "DGNUNDERLAY",
    "ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS",
    "LINEARPARAMETERENTITY",
    "MLEADERSTYLE",
    "IMAGEDEF",
    "BLOCKARRAYACTION",
    "BLOCKLINEARCONSTRAINTPARAMETER",
    "ACDBFUSIONBULLETIN",
    "BLOCKPROPERTIESTABLEGRIP",
    "ACDBASSOCARRAYPATHPARAMETERS",
    "ACDBASSOCVIEWREPACTIONBODY",
    "ACDBASSOCVIEWREPACTIONPARAM",
    "ACDBBLOCKPARAMDEPENDENCYBODY",
    "BLOCKFLIPACTION",
    "BLOCKVERTICALCONSTRAINTPARAMETER",
    "ACSH_FILLET_CLASS",
    "BLOCKALIGNMENTPARAMETER",
    "BLOCKPOLARGRIP",
    "XYPARAMETERENTITY",
    "ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER",
    "ACDBASSOCVIEWREPHATCHMANAGER",
    "ACDBASSOCVIEWREPHATCHACTIONPARAM",
    "BASEPOINTPARAMETERENTITY",
    "WIPEOUTVARIABLES",
    "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",
    "DETAILBOUNDARY",
    "ACDBASSOCARRAYMODIFYPARAMETERS",
    "BLOCKROTATEACTION",
    "BLOCKROTATIONPARAMETER",
    "ACDBASSOCMLEADERACTIONBODY",
    "ARCALIGNEDTEXT",
    "BLOCKLOOKUPGRIP",
    "PDFUNDERLAY",
    "DWFDEFINITION",
    "IMAGE_BACKGROUND",
    "BLOCKROTATIONGRIP",
    "ACDBPERSSUBENTMANAGER",
    "SUNSTUDY",
    "ACAD_PROXY_OBJECT_WRAPPER",
    "ACDBASSOCGEOMDEPENDENCY",
    "ACDBASSOCVIEWSTYLEACTIONPARAM",
    "NURBSURFACE",
    "ACDBASSOCARRAYRECTANGULARPARAMETERS",
    "ACDBASSOCFDMLEADERACTIONBODY",
    "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",
    "ACDB_BLOCKREPRESENTATION_DATA",
    "EXTRUDEDSURFACE",
    "LSCOMPOUNDCOMPONENT",
    "GRADIENT_BACKGROUND",
    "IDBUFFER",
    "REVOLVEDSURFACE",
    "BLOCKLOOKUPPARAMETER",
    "ACDBASSOCREVOLVEDSURFACEACTIONBODY",
    "ACDB_DYNAMICBLOCKPROXYNODE",
    "ACAD_PROXY_ENTITY_WRAPPER",
    "LOFTEDSURFACE",
    "ACDBSYNERGYBULLETIN",
    "ACDBASSOCVIEWLABELACTIONPARAM",
    "ACDBASSOCBLENDSURFACEACTIONBODY",
    "BLOCKFLIPGRIP",
    "ACDBSYNERGYMAPPINGS",
    "ACDBASSOCBENDTABLEACTIONBODY",
    "BLOCKLOOKUPACTION",
    "SKYLIGHT_BACKGROUND",
    "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",
    "DGNDEFINITION",
    "ACDBASSOCARRAYACTIONBODY",
    "ACDBASSOCVIEWBORDERACTIONPARAM",
    "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",
    "IMAGEDEF_REACTOR",
    "BLOCKGRIPLOCATIONCOMPONENT",
    "ACDBASSOCTRIMMINGBODYACTIONPARAM",
    "BLOCKUSERPARAMETER",
    "PDFDEFINITION",
    "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",
    "BLOCKFLIPPARAMETER",
    "ALIGNMENTPARAMETERENTITY",
    "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",
    "BLOCKBASEPOINTPARAMETER",
    "BLOCKVISIBILITYGRIP",
    "BLOCKVISIBILITYPARAMETER",
    "GROUND_PLANE_BACKGROUND",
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
#line 384 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str4,                                   "PtDbWall",                     NanoSPDS, 1},
#line 79 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str5,		"AcDbHatch",		ODBX,	1},
#line 385 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str6,                                 "mcsDbObjectFormat",            NanoSPDS, 1},
      {-1}, {-1},
#line 109 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str9,	"AcDbDataTable",	ODBX,	0},
#line 111 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str10,		"AcDbScale",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 388 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str14,                         "McDbContainer2",               NanoSPDS, 0},
      {-1}, {-1}, {-1}, {-1},
#line 143 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str19,		        "AcDbSubDMesh",		SCENEOE,	1},
#line 121 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str20,		"AcDbLight",		SCENEOE, 1},
      {-1}, {-1},
#line 133 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str23,		"AcDbMaterial",		ODBX,	0},
      {-1}, {-1},
#line 387 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str26,                            "mcsDbObject",                  NanoSPDS, 1},
      {-1},
#line 222 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str28,				"AcDbGeoMapDef",			ODBX,	0},
      {-1}, {-1},
#line 390 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str31,                       "mcsDbObjectRelationMark",      NanoSPDS, 1},
#line 106 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str32,	"AcDbTableContent",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 334 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str46,				"AcDbViewRep",				ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 323 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str51,			"AcDbViewRepImage",			ODBX,	1},
      {-1}, {-1},
#line 333 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str54,			"AcDbViewRepStandard",			ODBX,	0},
#line 211 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str55,		"AcDbNoteTemplateData",			ODBX,	0},
      {-1},
#line 386 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str57,                           "mcsDbObjectNotePosition",      NanoSPDS, 1},
      {-1}, {-1},
#line 136 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str60,	"AcDbSectionManager",	ODBX,	0},
      {-1}, {-1},
#line 126 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str63, 	"AcDbDimAssoc",		SPECIAL, 0},
      {-1},
#line 105 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str65,	"AcDbTableStyle",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 138 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str70,	"AcDbSectionViewStyle",	ODBX,	0},
      {-1},
#line 212 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str72,		"AcDbRedirectionsStream",		ODBX,	0},
      {-1}, {-1},
#line 174 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str75,		"AcDbAssocAction",		ODBX,	0},
      {-1}, {-1},
#line 160 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str78,	"AcDbShHistory",	ODBX,	0},
      {-1},
#line 248 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str80,			"AcDbAssocActionParam",		ODBX,	0},
#line 169 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str81,	"AcDbShWedge",		ODBX,	0},
#line 377 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str82,				"AcDbLSDefinition",		DGNLS, 0},
#line 270 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str83,		"AcDbBlockRotationParameterEntity",     ODBX,	1},
#line 251 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str84,		"AcDbAssocEdgeActionParam",	ODBX,	0},
      {-1}, {-1},
#line 327 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str87,			"AcDbViewRepOrientation",		ODBX,	0},
      {-1}, {-1},
#line 328 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str90,		"AcDbViewRepOrientationDef",		ODBX,	0},
      {-1}, {-1},
#line 97 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str93,	"AcDbSortentsTable",	A2000CLASS,	0},
      {-1},
#line 190 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str95,	"AcDbAssocEdgeChamferActionBody",	ODBX,	0},
#line 101 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str96,	"AcDbLayerIndex",	ODBX,	0},
#line 150 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str97,		"AcDbSweptSurface",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1},
#line 249 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str102,		"AcDbAssocAsmbodyActionParam",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 336 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str106,				"AcDbSectionSymbol",			ODBX,	1},
      {-1},
#line 250 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str108,		"AcDbAssocCompoundActionParam",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 230 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str112,	"AcDbAssocOffsetSurfaceActionBody",	ODBX,	0},
      {-1},
#line 240 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str114,	"AcDbAssocImpliedSurfaceOrSolidActionBody",	ODBX,	0},
      {-1}, {-1},
#line 374 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str117,			"OdDbPartialViewingFilter",	SPECIAL, 0},
      {-1}, {-1}, {-1},
#line 239 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str121,	"AcDbAssocCloneAndPositionEntityActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 137 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str126,	"AcDbSectionSettings",	ODBX,	0},
      {-1},
#line 135 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str128,		"AcDbSection",		ODBX,	1},
      {-1}, {-1},
#line 375 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str131,			"OdDbPartialViewingIndex",	SPECIAL, 0},
      {-1}, {-1},
#line 316 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str134,   			"AcDbMotionPath",			SCENEOE,	0},
#line 156 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str135,	"AcDbShCone",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 329 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str139,		"AcDbViewRepProjectionDef",		ODBX,	0},
      {-1},
#line 173 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str141,		"AcDbAssocNetwork",		ODBX,	0},
      {-1}, {-1},
#line 175 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str144,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 183 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str145,"AcDbAssoc3PointAngularDimActionBody",	ODBX,	0},
      {-1}, {-1},
#line 165 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str148, "AcDbShSubentColor", ODBX,	0},
#line 140 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str149,		"AcDbGeoPositionMarker",ODBX,	0},
#line 119 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str150,"AcDbRasterVariables",	ISM,	0},
      {-1}, {-1}, {-1},
#line 122 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str154,	"AcDbLightList",	SCENEOE, 0},
#line 185 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str155,	"AcDbAssocOrdinatedDimActionBody",	ODBX,	0},
#line 257 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str156,		"AcDbAssocObjectActionParam",	ODBX,	0},
      {-1},
#line 229 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str158,	"AcDbAssocNetworkSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 225 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str162,	"AcDbAssocExtendSurfaceActionBody",	ODBX,	0},
      {-1},
#line 157 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str164,	"AcDbShCylinder",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 372 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str169,			"ExAcXREFPanelObject",		SPECIAL, 0},
#line 129 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str170, 		"AcDbRText", 		EXPRESS, 1},
#line 96 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str171,		"AcDbLayout",		A2000CLASS,	0},
      {-1},
#line 81 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str173,	"AcDbArcDimension",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 267 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str179,			"AcDbBlockFlipParameterEntity",		ODBX,	1},
#line 335 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str180,		"AcDbViewRepBlockReference",		ODBX,	1},
      {-1},
#line 148 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str182,		"AcDbPlaneSurface",	ODBX,	1},
#line 317 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str183,   			"AcDbPointPath",			SCENEOE,	0},
      {-1}, {-1},
#line 297 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str186,				"AcDbBlockXYGrip",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 207 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str192,	"AcDbAssocRefTableActionBody",		ODBX,	0},
      {-1}, {-1},
#line 83 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str195,	"AcDbTable",		ODBX,	1},
#line 318 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str196,   				"AcDbViewBorder",			ODBX,	1},
      {-1}, {-1}, {-1},
#line 90 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str200,		"AcDbPlaceHolder",		ODBX_OR_A2000CLASS,	0},
#line 218 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str201,	"AcDbAssocInventorPersSubentIdManager",	ODBX,	0},
      {-1},
#line 322 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str203,		"AcDbViewRepFusionSource",		ODBX,	0},
      {-1}, {-1},
#line 166 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str206, "AcDbShSubentMaterial", ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 167 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str211,	"AcDbShSweep",		ODBX,	0},
      {-1}, {-1},
#line 139 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str214,	"AcDbDetailViewStyle",	ODBX,	0},
#line 116 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str215,		"AcDbRasterImage",	ISM,	1},
#line 287 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str216,			"AcDbBlockScaleAction",			ODBX,	0},
#line 100 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str217,	"AcDbXrecord",		ODBX,	0},
      {-1},
#line 256 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str219,		"AcDbAssocPathActionParam",	ODBX,	0},
      {-1}, {-1},
#line 134 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str222,		"AcDbPlotSettings",	ODBX,	0},
#line 107 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str223,	"AcDbTableGeometry",	ODBX,	0},
      {-1}, {-1},
#line 168 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str226,	"AcDbShTorus",		ODBX,	0},
#line 228 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str227,	"AcDbAssocLoftedSurfaceActionBody",	ODBX,	0},
#line 93 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str228,	"AcDbSpatialIndex",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1},
#line 245 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str231,	"AcDbCenterMarkPatternActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 342 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str236, 	  			"AcDbRenderEntry",			SCENEOE,	0},
      {-1},
#line 389 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str238,                          "mcsDbObjectLevelMark",         NanoSPDS, 1},
      {-1},
#line 221 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str240,	"AcDbAssocExternalPersSubentIdHolder",	ODBX,	1},
      {-1},
#line 321 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str242,		"AcDbViewRepDetailDefinition",		ODBX,	0},
      {-1},
#line 80 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str244,	"AcDbOle2Frame",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1},
#line 378 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str249,	       	"AcDbLSStrokePatternComponent",	DGNLS, 0},
      {-1}, {-1},
#line 361 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str252,	"AcDbTextObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 231 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str256,	"AcDbAssocPlaneSurfaceActionBody",	ODBX,	0},
      {-1},
#line 176 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str258,"AcDbAssocOsnapPointRefActionParam",	ODBX,	0},
      {-1},
#line 161 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str260,	"AcDbShLoft",		ODBX,	0},
#line 171 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str261,	"AcDbAssocPersSubentManager",	ODBX,	0},
      {-1},
#line 163 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str263,	"AcDbShRevolve",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 339 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str271,   		"AcDbRapidRTRenderSettings",		ODBX,		0},
      {-1}, {-1}, {-1}, {-1},
#line 232 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str276,	"AcDbAssocPatchSurfaceActionBody",	ODBX,	0},
      {-1},
#line 350 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str278,	"AcDbAlignedDimensionObjectContextData",ODBX,	0},
      {-1},
#line 236 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str280,		"AcDbAssocTrimSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 102 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str284,	"AcDbSpatialFilter",	ODBX,	0},
      {-1},
#line 104 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str286,	"AcDbVisualStyle",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 305 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str290,			"AcDbBlockLinearGrip",			ODBX,	0},
      {-1}, {-1},
#line 193 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str293,		"AcDbContextDataManager",		ODBX,	0},
      {-1}, {-1},
#line 235 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str296,	"AcDbAssocSweptSurfaceActionBody",	ODBX,	0},
#line 164 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str297,	"AcDbShSphere",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 184 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str303,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 351 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str304,	"AcDbAngularDimensionObjectContextData",ODBX,	0},
      {-1},
#line 279 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str306,	"AcDbBlockAlignedConstraintParameter",  ODBX,	0},
      {-1},
#line 123 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str308, 		"AcDbSun",		SCENEOE, 0},
#line 281 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str309,	"AcDbBlockHorizontalConstraintParameter",ODBX,	0},
      {-1}, {-1},
#line 376 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str312,			"CAcLayoutPrintConfig",		SPECIAL, 1},
      {-1}, {-1}, {-1}, {-1},
#line 144 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str317,		"AcDbSurface",		ODBX,	1},
      {-1},
#line 358 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str319,	"AcDbOrdinateDimensionObjectContextData",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 242 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str325,		"AcDbSmartCenterActionBody",		ODBX,	0},
      {-1},
#line 127 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str327,	"AcDbWipeout", 		SPECIAL, 1},
      {-1},
#line 241 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str329,		"AcDbSmartCenterActionBodyBase",	ODBX,	0},
#line 310 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str330,			"AcDbBlockPropertiesTable",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 363 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str334,				"AcDbPointCloud",			POINTCLOUD, 1},
      {-1},
#line 364 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str336,			"AcDbPointCloudEx",			POINTCLOUD, 1},
#line 365 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str337,			"AcDbPointCloudDef",			POINTCLOUD, 0},
      {-1},
#line 366 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str339,			"AcDbPointCloudDefEx",			POINTCLOUD, 0},
#line 367 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str340,			"AcDbPointCloudDefEx",			POINTCLOUD, 0},
#line 383 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str341,		"AecDbRefEditStatusTracker",    AEC60, 0},
#line 370 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str342,			"AcDbPointCloudColorMap",		POINTCLOUD, 0},
      {-1}, {-1},
#line 368 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str345,		"AcDbPointCloudDefReactor",		POINTCLOUD, 0},
#line 381 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str346,			"AcDbLSPointComponent",		DGNLS, 0},
#line 213 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str347,		"AcDbReferenceData",			ODBX,	0},
#line 369 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str348,		"AcDbPointCloudDefReactorEx",		POINTCLOUD, 0},
#line 186 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str349,	"AcDbAssocRotatedDimActionBody",	ODBX,	0},
      {-1},
#line 86 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str351, 	"AcDbDwfReference",   	ODBX,	1},
#line 110 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str352,	"AcDbColor",		ODBX,	0},
#line 338 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str353,   		"AcDbMentalRayRenderSettings",		SCENEOE,	0},
#line 379 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str354,			"AcDbLSInternalComponent",	DGNLS, 0},
      {-1}, {-1},
#line 331 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str357,			"AcDbViewRepSource",			ODBX,	0},
#line 289 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str358,			"AcDbBlockStretchAction",	       	ODBX,	0},
      {-1},
#line 332 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str360,			"AcDbViewRepSourceMgr",			ODBX,	0},
      {-1},
#line 340 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str362,   			"AcDbRenderEnvironment",		SCENEOE,	0},
#line 87 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str363,	"AcIdBlockReference",	ODBX,	1},
      {-1}, {-1}, {-1},
#line 233 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str367,	"AcDbAssocRestoreEntityStateActionBody",ODBX,	0},
      {-1},
#line 325 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str369,		"AcDbViewRepModelPlaneDef",		ODBX,	0},
#line 283 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str370,			"AcDbBlockMoveAction",			ODBX,	0},
#line 276 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str371,	"AcDbBlockAngularConstraintParameter",  ODBX,	0},
#line 326 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str372,		"AcDbViewRepModelSpaceSource",		ODBX,	0},
#line 152 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str373,	"AcDbShBoolean",	ODBX,	0},
      {-1}, {-1},
#line 255 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str376,	"AcDbAssocCoordSystemActionParam",	ODBX,	0},
      {-1},
#line 299 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str378,			"AcDbBlockAlignmentGrip",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 360 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str383,	"AcDbRadialDimensionObjectContextData",	ODBX,	0},
      {-1},
#line 301 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str385,			"AcDbBlockLinearParameter",		ODBX,	0},
#line 180 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str386,	"AcDbAssocDimDependencyBody",	ODBX,	0},
      {-1},
#line 162 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str388,	"AcDbShPyramid",	ODBX,	0},
#line 320 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str389,		"AcDbViewRepCutDefinition",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 153 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str394,		"AcDbShBox",		ODBX,	0},
      {-1},
#line 141 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str396,	"AcDbEvalGraph",	ODBX,	0},
      {-1},
#line 95 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str398,	"AcDbDictionaryVar",	A2000CLASS,	0},
      {-1}, {-1}, {-1},
#line 108 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str402,	"AcDbCellStyleMap",	ODBX,	0},
#line 258 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str403,		"AcDbAssocPointRefActionParam",	ODBX,	0},
#line 293 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str404,			"AcDbBlockPolarParameter",		ODBX,	0},
#line 271 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str405,			"AcDbBlockPolarGripEntity",		ODBX,	1},
      {-1}, {-1},
#line 238 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str408,	"AcDbAssocPositionEntityActionBody",	ODBX,	0},
#line 89 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str409,		"AcDbDictionaryWithDefault",	ODBX_OR_A2000CLASS,	0},
#line 158 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str410,	"AcDbShExtrusion",	ODBX,	0},
      {-1},
#line 246 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str412,		"AcDbEdgeExtensionActionBody",		ODBX,	0},
#line 155 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str413,	"AcDbShChamfer",	ODBX,	0},
      {-1}, {-1},
#line 346 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str416,	   		"AcDbSolidBackground",			SCENEOE,	0},
#line 220 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str417,	"AcDbAssocProjectedEntityPersSubentIdHolder",	ODBX,	1},
#line 216 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str418,			"AcDbIdwStream",			ODBX,	0},
#line 343 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str419,   		"AcDbIBLBackground",			SCENEOE,	0},
#line 324 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str420,		"AcDbViewRepInventorSource",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 179 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str424,		"AcDbAssocDependency",		ODBX,	0},
#line 78 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str425,	"AcDbPolyline",		ODBX,	1},
      {-1}, {-1},
#line 209 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str428,	"AcDbAssocPartsListActionBody",		ODBX,	0},
#line 262 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str429,		"AcDbAssocArrayPolarParameters",	ODBX,	0},
#line 188 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str430,	"AcDbAssocArrayModifyActionBody",	ODBX,	0},
#line 203 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str431,	"AcDbAssocBalloonActionBody",		ODBX,	0},
#line 237 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str432,		"AcDbAssocBoolOperActionBody",		ODBX,	0},
      {-1},
#line 356 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str434,	"AcDbLeaderObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 288 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str438,		"AcDbBlockPolarStretchAction",	       	ODBX,	0},
      {-1}, {-1},
#line 319 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str441,		"AcDbViewRepModelSpaceViewSelSet",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 308 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str446,			"AcDbBlockXYParameter",			ODBX,	0},
      {-1},
#line 330 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str448,		"AcDbViewRepSectionDefinition",		ODBX,	0},
#line 252 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str449,		"AcDbAssocFaceActionParam",	ODBX,	0},
      {-1},
#line 99 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str451,	"AcDbVbaProject",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 373 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str458,				"AcDbImpNonPersistentObjectsCollection", ODBX, 0},
      {-1},
#line 154 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str460,	"AcDbShBrep",		ODBX,	0},
#line 82 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str461,	"AcDbMLeader",		ODBX,	1},
#line 341 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str462,   			"AcDbRenderGlobal",			SCENEOE,	0},
      {-1},
#line 291 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str464,			"AcDbBlockPointParameter",		ODBX,	0},
#line 198 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str465,	"AcDbAssocViewSymbolActionParam",	ODBX,	0},
      {-1},
#line 382 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str467,			"AcDbLSSymbolComponent",	DGNLS, 0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 315 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str473,   			"AcDbCurvePath",			SCENEOE,	0},
#line 191 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str474,	"AcDbAssocEdgeFilletActionBody",	ODBX,	0},
      {-1}, {-1},
#line 227 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str477,	"AcDbAssocFilletSurfaceActionBody",	ODBX,	0},
#line 277 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str478,	"AcDbBlockDiametricConstraintParameter",ODBX,	0},
      {-1},
#line 205 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str480,	"AcDbAssocBendIdActionBody",		ODBX,	0},
      {-1},
#line 206 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str482,	"AcDbAssocBendNodeActionBody",		ODBX,	0},
      {-1},
#line 217 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str484,			"AcDbIdwVersion",			ODBX,	0},
      {-1}, {-1},
#line 254 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str487,	"AcDbAssocTrimmingPathActionParam",	ODBX,	0},
      {-1},
#line 243 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str489,		"AcDbCenterMarkActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 244 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str494,		"AcDbCenterLineActionBody",		ODBX,	0},
#line 278 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str495,		"AcDbBlockRadialConstraintParameter",	ODBX,	0},
#line 177 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str496,	"AcDbAssocVertexActionParam",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 269 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str500,			"AcDbBlockPointParameterEntity",      	ODBX,	1},
#line 85 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str501, 	"AcDbDgnReference",   	ODBX,	1},
      {-1},
#line 352 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str503,	"AcDbAnnotScaleObjectContextData",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 268 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str511,			"AcDbBlockLinearParameterEntity",      	ODBX,	1},
#line 131 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str512,	"AcDbMLeaderStyle",	SPECIAL, 0},
#line 117 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str513,	"AcDbRasterImageDef",	ISM,	0},
      {-1}, {-1},
#line 275 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str516,			"AcDbBlockArrayAction",     		ODBX,	0},
      {-1}, {-1}, {-1},
#line 280 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str520,		"AcDbBlockLinearConstraintParameter",	ODBX,	0},
      {-1}, {-1},
#line 214 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str523,		"AcDbFusionBulletin",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 311 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str529,   		"AcDbBlockPropertiesTableGrip",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 261 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str533,		"AcDbAssocArrayPathParameters",		ODBX,	0},
      {-1}, {-1},
#line 195 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str536,	"AcDbAssocViewRepActionBody",		ODBX,	0},
#line 196 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str537,	"AcDbAssocViewRepActionParam",		ODBX,	0},
#line 181 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str538,	"AcDbBlockParameterDependencyBody",	ODBX,	0},
      {-1},
#line 284 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str540,			"AcDbBlockFlipAction",			ODBX,	0},
      {-1},
#line 282 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str542,	"AcDbBlockVerticalConstraintParameter",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 159 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str547,	"AcDbShFillet",		ODBX,	0},
#line 300 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str548,		"AcDbBlockAlignmentParameter",		ODBX,	0},
#line 294 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str549,				"AcDbBlockPolarGrip",			ODBX,	0},
      {-1}, {-1},
#line 272 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str552,			"AcDbBlockXYParameterEntity",		ODBX,	1},
      {-1}, {-1}, {-1},
#line 219 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str556,	"AcDbAssocViewRepProvisionalPersSubentIdManager",	ODBX,	1},
      {-1},
#line 202 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str558,	"AcDbAssocViewRepHatchManager",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 201 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str562,	"AcDbAssocViewRepHatchActionParam",	ODBX,	0},
      {-1},
#line 266 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str564,		"AcDbBlockBasepointParameterEntity",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 128 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str571,"AcDbWipeoutVariables",	ODBX,	0},
      {-1},
#line 354 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str573,	"AcDbDiametricDimensionObjectContextData",ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 337 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str579,				"AcDbDetailSymbol",			ODBX,	1},
#line 260 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str580,		"AcDbAssocArrayModifyParameters",	ODBX,	0},
      {-1},
#line 286 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str582,			"AcDbBlockRotateAction",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 292 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str587,			"AcDbBlockRotationParameter",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 192 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str591,	"AcDbAssocMLeaderActionBody",		ODBX,	0},
      {-1}, {-1},
#line 130 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str594, "AcDbArcAlignedText",	EXPRESS, 1},
#line 306 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str595,			"AcDbBlockLookupGrip",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 84 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str601, 	"AcDbPdfReference",   	ODBX,	1},
      {-1},
#line 113 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str603, 	"AcDbDwfDefinition",   	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 345 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str611,	   		"AcDbImageBackground",			SCENEOE,	0},
#line 295 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str612,			"AcDbBlockRotationGrip",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 172 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str616, 		"AcDbPersSubentManager",	ODBX, 0},
      {-1},
#line 124 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str618,	"AcDbSunStudy",		SCENEOE, 0},
      {-1},
#line 92 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str620,	"AcDbProxyObjectWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1},
#line 178 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str623,	"AcDbAssocGeomDependency",	ODBX,	0},
#line 199 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str624,	"AcDbAssocViewStyleActionParam",	ODBX,	0},
      {-1},
#line 147 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str626,		"AcDbNurbSurface",	ODBX,	1},
      {-1}, {-1}, {-1},
#line 263 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str630,	"AcDbAssocArrayRectangularParameters",	ODBX,	0},
      {-1}, {-1},
#line 204 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str633,	"AcDbAssocFdMLeaderActionBody",		ODBX,	0},
#line 353 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str634,	"AcDbBlkrefObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 274 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str644,		"AcDbBlockRepresentationData",     	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 145 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str650,	"AcDbExtrudedSurface",	ODBX,	1},
      {-1}, {-1}, {-1},
#line 380 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str654,			"AcDbLSCompoundComponent",	DGNLS, 0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 348 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str664,	   		"AcDbGradientBackground",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 103 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str683,	"AcDbIdBuffer",		ODBX,	0},
      {-1},
#line 149 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str685,	"AcDbRevolvedSurface",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1},
#line 290 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str690,			"AcDbBlockLookupParameter",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 234 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str694,	"AcDbAssocRevolvedSurfaceActionBody",	ODBX,	0},
      {-1},
#line 312 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str696,		"AcDbDynamicBlockProxyNode",	       	ODBX,	0},
      {-1}, {-1}, {-1},
#line 91 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str700,	"AcDbProxyEntityWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1},
#line 146 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str703,		"AcDbLoftedSurface",	ODBX,	1},
#line 215 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str704,		"AcDbSynergyBulletin",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 200 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str714,	"AcDbAssocViewLabelActionParam",	ODBX,	0},
      {-1},
#line 224 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str716,	"AcDbAssocBlendSurfaceActionBody",	ODBX,	0},
      {-1},
#line 304 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str718,				"AcDbBlockFlipGrip",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 210 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str724,		"AcDbSynergyMappings",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 208 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str733,	"AcDbAssocBendTableActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 285 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str747,			"AcDbBlockLookupAction",		ODBX,	0},
      {-1},
#line 344 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str749,	   		"AcDbSkyBackground",			SCENEOE,	0},
#line 359 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str750,	"AcDbRadialDimensionLargeObjectContextData",	ODBX,	0},
      {-1}, {-1},
#line 112 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str753, 	"AcDbDgnDefinition",   	ODBX,	0},
#line 189 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str754,	"AcDbAssocArrayActionBody",		ODBX,	0},
#line 197 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str755,	"AcDbAssocViewBorderActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 226 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str779,	"AcDbAssocExtrudedSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 118 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str791,"AcDbRasterImageDefReactor",	ISM,	0},
      {-1}, {-1}, {-1}, {-1},
#line 298 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str796,		"AcDbBlockGripExpr",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 253 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str807,	"AcDbAssocTrimmingBodyActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 307 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str813,   			"AcDbBlockUserParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1},
#line 114 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str853, 	"AcDbPdfDefinition",   	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 313 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str874,"AcDbDynamicBlockPurgePreventer",      	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 303 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str888,			"AcDbBlockFlipParameter",		ODBX,	0},
#line 265 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str889,		"AcDbBlockAlignmentParameterEntity",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 357 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str940,	"AcDbMLeaderObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 302 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str963,		"AcDbBlockBasepointParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 296 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str989,			"AcDbBlockVisibilityGrip",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 309 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str1009,		"AcDbBlockVisibilityParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1},
#line 347 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str1058,	   	"AcDbGroundPlaneBackground",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 355 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str1076,	"AcDbFcfObjectContextData",		ODBX,	0}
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
#line 391 "src/dxfclasses.in"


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
