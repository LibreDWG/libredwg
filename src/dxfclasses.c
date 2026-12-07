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

#define TOTAL_KEYWORDS 268
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 39
#define MIN_HASH_VALUE 4
#define MAX_HASH_VALUE 1058
/* maximum key range = 1055, duplicates = 0 */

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
      1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059,
      1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059,
      1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059,
      1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059,
      1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059,
         5,    5, 1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059,
      1059, 1059, 1059, 1059, 1059,    0,  325,    5,  290,   10,
        90,  165,   75,   10,    0,    0,   15,  260,   60,    5,
       185, 1059,   95,   50,   90,  325,  195,   50,  210,  435,
         0, 1059, 1059, 1059, 1059,   85, 1059,    0, 1059,    0,
      1059,   10, 1059, 1059, 1059,    0, 1059, 1059, 1059, 1059,
      1059,    0,   10, 1059, 1059, 1059,    0, 1059, 1059, 1059,
      1059, 1059, 1059, 1059, 1059, 1059, 1059, 1059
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
    char stringpool_str14[sizeof("MESH")];
    char stringpool_str15[sizeof("LIGHT")];
    char stringpool_str16[sizeof("mcsDbObject")];
    char stringpool_str18[sizeof("MATERIAL")];
    char stringpool_str19[sizeof("McDbContainer2")];
    char stringpool_str27[sizeof("TABLECONTENT")];
    char stringpool_str32[sizeof("NOTEPOSITION")];
    char stringpool_str34[sizeof("LIGHTLIST")];
    char stringpool_str36[sizeof("spdsRelationMark")];
    char stringpool_str40[sizeof("ACDBNOTETEMPLATEDATA")];
    char stringpool_str41[sizeof("ACDBVIEWREPIMAGE")];
    char stringpool_str44[sizeof("ACDBVIEWREPSTANDARD")];
    char stringpool_str50[sizeof("ACDBSECTIONVIEWSTYLE")];
    char stringpool_str51[sizeof("VISUALSTYLE")];
    char stringpool_str52[sizeof("ACDBREDIRECTIONSSTREAM")];
    char stringpool_str54[sizeof("FLIPPARAMETERENTITY")];
    char stringpool_str55[sizeof("BLOCKLINEARGRIP")];
    char stringpool_str58[sizeof("ROTATIONPARAMETERENTITY")];
    char stringpool_str62[sizeof("ACDBVIEWREPORIENTATION")];
    char stringpool_str65[sizeof("ACDBVIEWREPORIENTATIONDEF")];
    char stringpool_str68[sizeof("DIMASSOC")];
    char stringpool_str70[sizeof("TABLESTYLE")];
    char stringpool_str75[sizeof("ACDBASSOCACTION")];
    char stringpool_str77[sizeof("PLANESURFACE")];
    char stringpool_str78[sizeof("SORTENTSTABLE")];
    char stringpool_str80[sizeof("ACDBASSOCACTIONPARAM")];
    char stringpool_str81[sizeof("ACSH_WEDGE_CLASS")];
    char stringpool_str82[sizeof("LSDEFINITION")];
    char stringpool_str89[sizeof("ACDBASSOCEDGEACTIONPARAM")];
    char stringpool_str92[sizeof("ACDBASSOCASMBODYACTIONPARAM")];
    char stringpool_str95[sizeof("RTEXT")];
    char stringpool_str96[sizeof("LAYOUT")];
    char stringpool_str97[sizeof("PLOTSETTINGS")];
    char stringpool_str99[sizeof("ACDBDETAILVIEWSTYLE")];
    char stringpool_str100[sizeof("ACDBASSOCEDGECHAMFERACTIONBODY")];
    char stringpool_str101[sizeof("BLOCKSCALEACTION")];
    char stringpool_str102[sizeof("PARTIAL_VIEWING_FILTER")];
    char stringpool_str103[sizeof("ACDBASSOCCOMPOUNDACTIONPARAM")];
    char stringpool_str106[sizeof("LAYER_INDEX")];
    char stringpool_str107[sizeof("ACDBASSOCOFFSETSURFACEACTIONBODY")];
    char stringpool_str108[sizeof("ACSH_HISTORY_CLASS")];
    char stringpool_str112[sizeof("SWEPTSURFACE")];
    char stringpool_str114[sizeof("ACDBVIEWREPPROJECTIONDEF")];
    char stringpool_str115[sizeof("ACAD_TABLE")];
    char stringpool_str117[sizeof("ACDBASSOCLOFTEDSURFACEACTIONBODY")];
    char stringpool_str119[sizeof("OLE2FRAME")];
    char stringpool_str120[sizeof("ACDBPLACEHOLDER")];
    char stringpool_str123[sizeof("ACSH_CHAMFER_CLASS")];
    char stringpool_str124[sizeof("POSITIONMARKER")];
    char stringpool_str125[sizeof("BLOCKFLIPACTION")];
    char stringpool_str126[sizeof("BLOCKANGULARCONSTRAINTPARAMETER")];
    char stringpool_str130[sizeof("RASTERVARIABLES")];
    char stringpool_str136[sizeof("ACDBASSOCNETWORK")];
    char stringpool_str137[sizeof("ACSH_FILLET_CLASS")];
    char stringpool_str138[sizeof("ACSH_REVOLVE_CLASS")];
    char stringpool_str139[sizeof("ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str143[sizeof("ACSH_SUBENT_COLOR_CLASS")];
    char stringpool_str144[sizeof("ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str145[sizeof("BLOCKLINEARPARAMETER")];
    char stringpool_str148[sizeof("ACDBVIEWREPSECTIONDEFINITION")];
    char stringpool_str149[sizeof("ACDBASSOCALIGNEDDIMACTIONBODY")];
    char stringpool_str150[sizeof("ACDBASSOCORDINATEDIMACTIONBODY")];
    char stringpool_str151[sizeof("ACDBASSOCOBJECTACTIONPARAM")];
    char stringpool_str152[sizeof("ACDBVIEWREPDETAILDEFINITION")];
    char stringpool_str153[sizeof("ACDBASSOCNETWORKSURFACEACTIONBODY")];
    char stringpool_str154[sizeof("ACDB_LEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str155[sizeof("ACDBASSOC3POINTANGULARDIMACTIONBODY")];
    char stringpool_str159[sizeof("ACDBMOTIONPATH")];
    char stringpool_str160[sizeof("ACSH_CONE_CLASS")];
    char stringpool_str161[sizeof("ACSH_TORUS_CLASS")];
    char stringpool_str162[sizeof("ACDBASSOCEXTENDSURFACEACTIONBODY")];
    char stringpool_str168[sizeof("ARC_DIMENSION")];
    char stringpool_str169[sizeof("ACDBASSOCFACEACTIONPARAM")];
    char stringpool_str170[sizeof("ACSH_LOFT_CLASS")];
    char stringpool_str171[sizeof("BLOCKALIGNEDCONSTRAINTPARAMETER")];
    char stringpool_str174[sizeof("ACSH_CYLINDER_CLASS")];
    char stringpool_str176[sizeof("DRAWINGVIEW")];
    char stringpool_str178[sizeof("BLOCKSTRETCHACTION")];
    char stringpool_str182[sizeof("ACSH_SPHERE_CLASS")];
    char stringpool_str183[sizeof("BLOCKALIGNMENTGRIP")];
    char stringpool_str187[sizeof("ACDBASSOCREFTABLEACTIONBODY")];
    char stringpool_str188[sizeof("TABLEGEOMETRY")];
    char stringpool_str189[sizeof("ACDBASSOCEDGEFILLETACTIONBODY")];
    char stringpool_str192[sizeof("ACDBASSOCFILLETSURFACEACTIONBODY")];
    char stringpool_str193[sizeof("ACDBVIEWREPFUSIONSOURCE")];
    char stringpool_str197[sizeof("XRECORD")];
    char stringpool_str201[sizeof("ACDBCENTERMARKPATTERNACTIONBODY")];
    char stringpool_str208[sizeof("ACDBPOINTPATH")];
    char stringpool_str210[sizeof("BLOCKLINEARCONSTRAINTPARAMETER")];
    char stringpool_str211[sizeof("RENDERENTRY")];
    char stringpool_str213[sizeof("MENTALRAYRENDERSETTINGS")];
    char stringpool_str219[sizeof("BLOCKHORIZONTALCONSTRAINTPARAMETER")];
    char stringpool_str225[sizeof("ACDBASSOCTRIMSURFACEACTIONBODY")];
    char stringpool_str226[sizeof("ACSH_SUBENT_MATERIAL_CLASS")];
    char stringpool_str227[sizeof("LAYOUTPRINTCONFIG")];
    char stringpool_str228[sizeof("ACIDBLOCKREFERENCE")];
    char stringpool_str229[sizeof("ACDBVIEWREPCUTDEFINITION")];
    char stringpool_str233[sizeof("ACDBASSOCALIGNEDIMACTIONBODY")];
    char stringpool_str234[sizeof("LSSTROKEPATTERNCOMPONENT")];
    char stringpool_str236[sizeof("ACDBASSOCSWEPTSURFACEACTIONBODY")];
    char stringpool_str238[sizeof("ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str240[sizeof("BLOCKPROPERTIESTABLE")];
    char stringpool_str241[sizeof("AEC_REFEDIT_STATUS_TRACKER")];
    char stringpool_str243[sizeof("DWFDEFINITION")];
    char stringpool_str246[sizeof("BLOCKXYGRIP")];
    char stringpool_str250[sizeof("ACDBVIEWREPINVENTORSOURCE")];
    char stringpool_str256[sizeof("ACSH_SWEEP_CLASS")];
    char stringpool_str258[sizeof("SPATIAL_INDEX")];
    char stringpool_str264[sizeof("ACDBASSOCPATHACTIONPARAM")];
    char stringpool_str265[sizeof("IMAGE")];
    char stringpool_str267[sizeof("BLOCKVERTICALCONSTRAINTPARAMETER")];
    char stringpool_str273[sizeof("ACDBASSOCFDMLEADERACTIONBODY")];
    char stringpool_str274[sizeof("ACDBASSOCROTATEDDIMACTIONBODY")];
    char stringpool_str276[sizeof("RAPIDRTRENDERSETTINGS")];
    char stringpool_str278[sizeof("BLOCKALIGNMENTPARAMETER")];
    char stringpool_str279[sizeof("LSINTERNALCOMPONENT")];
    char stringpool_str282[sizeof("ACDBASSOCRESTOREENTITYSTATEACTIONBODY")];
    char stringpool_str283[sizeof("BLOCKFLIPGRIP")];
    char stringpool_str285[sizeof("POLARGRIPENTITY")];
    char stringpool_str288[sizeof("ACDBASSOCOSNAPPOINTREFACTIONPARAM")];
    char stringpool_str289[sizeof("ACDBASSOCREVOLVEDSURFACEACTIONBODY")];
    char stringpool_str290[sizeof("BLOCKRADIALCONSTRAINTPARAMETER")];
    char stringpool_str291[sizeof("ACDBASSOCPLANESURFACEACTIONBODY")];
    char stringpool_str293[sizeof("spdsLevelMark")];
    char stringpool_str295[sizeof("BLOCKMOVEACTION")];
    char stringpool_str301[sizeof("PARTIAL_VIEWING_INDEX")];
    char stringpool_str303[sizeof("NPOCOLLECTION")];
    char stringpool_str304[sizeof("SPATIAL_FILTER")];
    char stringpool_str307[sizeof("BLOCKROTATEACTION")];
    char stringpool_str309[sizeof("BLOCKPOINTPARAMETER")];
    char stringpool_str314[sizeof("BLOCKPOLARPARAMETER")];
    char stringpool_str316[sizeof("ACDBASSOCPERSSUBENTMANAGER")];
    char stringpool_str318[sizeof("ACDB_ALDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str319[sizeof("ACDBPOINTCLOUD")];
    char stringpool_str321[sizeof("ACDBPOINTCLOUDEX")];
    char stringpool_str322[sizeof("ACDBPOINTCLOUDDEF")];
    char stringpool_str324[sizeof("ACDBPOINTCLOUDDEFEX")];
    char stringpool_str327[sizeof("ACDBPOINTCLOUDCOLORMAP")];
    char stringpool_str328[sizeof("SUN")];
    char stringpool_str329[sizeof("EXACXREFPANELOBJECT")];
    char stringpool_str330[sizeof("ACDBPOINTCLOUDDEF_REACTOR")];
    char stringpool_str332[sizeof("ACDBREFERENCEDATA")];
    char stringpool_str333[sizeof("ACDBPOINTCLOUDDEF_REACTOR_EX")];
    char stringpool_str335[sizeof("ACDBASSOCVIEWSYMBOLACTIONPARAM")];
    char stringpool_str337[sizeof("SURFACE")];
    char stringpool_str338[sizeof("BLOCKPOLARSTRETCHACTION")];
    char stringpool_str342[sizeof("WIPEOUT")];
    char stringpool_str346[sizeof("ACDBASSOCVERTEXACTIONPARAM")];
    char stringpool_str347[sizeof("ACDB_TEXTOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str349[sizeof("ACDBVIEWREPMODELPLANEDEF")];
    char stringpool_str351[sizeof("DWFUNDERLAY")];
    char stringpool_str352[sizeof("ACDBVIEWREPMODELSPACESOURCE")];
    char stringpool_str353[sizeof("BLOCKDIAMETRICCONSTRAINTPARAMETER")];
    char stringpool_str356[sizeof("ACDBASSOCPATCHSURFACEACTIONBODY")];
    char stringpool_str358[sizeof("DGNDEFINITION")];
    char stringpool_str361[sizeof("MULTILEADER")];
    char stringpool_str363[sizeof("ACSH_BOOLEAN_CLASS")];
    char stringpool_str365[sizeof("ACDBSMARTCENTERACTIONBODY")];
    char stringpool_str367[sizeof("ACDBVIEWREPSOURCE")];
    char stringpool_str368[sizeof("ACDBASSOCPOINTREFACTIONPARAM")];
    char stringpool_str369[sizeof("ACDBSMARTCENTERACTIONBODYBASE")];
    char stringpool_str370[sizeof("ACDBVIEWREPSOURCEMGR")];
    char stringpool_str372[sizeof("CELLSTYLEMAP")];
    char stringpool_str376[sizeof("ACDBASSOCVIEWREPACTIONBODY")];
    char stringpool_str377[sizeof("ACDBASSOCVIEWREPACTIONPARAM")];
    char stringpool_str380[sizeof("BLOCKLOOKUPGRIP")];
    char stringpool_str382[sizeof("BLOCKROTATIONGRIP")];
    char stringpool_str383[sizeof("CONTEXTDATAMANAGER")];
    char stringpool_str384[sizeof("ACDBASSOCVIEWLABELACTIONPARAM")];
    char stringpool_str386[sizeof("ACDBASSOCDIMDEPENDENCYBODY")];
    char stringpool_str388[sizeof("IDBUFFER")];
    char stringpool_str392[sizeof("RENDERENVIRONMENT")];
    char stringpool_str396[sizeof("LSPOINTCOMPONENT")];
    char stringpool_str398[sizeof("LOFTEDSURFACE")];
    char stringpool_str399[sizeof("ACSH_BOX_CLASS")];
    char stringpool_str408[sizeof("ACDBASSOCPARTSLISTACTIONBODY")];
    char stringpool_str409[sizeof("BLOCKPROPERTIESTABLEGRIP")];
    char stringpool_str413[sizeof("ACDB_RADIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str416[sizeof("ACDBASSOCBALLOONACTIONBODY")];
    char stringpool_str417[sizeof("BLOCKROTATIONPARAMETER")];
    char stringpool_str419[sizeof("ACDBASSOCVIEWSTYLEACTIONPARAM")];
    char stringpool_str420[sizeof("ACSH_EXTRUSION_CLASS")];
    char stringpool_str423[sizeof("ACDBFUSIONBULLETIN")];
    char stringpool_str424[sizeof("ACDBASSOCDEPENDENCY")];
    char stringpool_str426[sizeof("BLOCKXYPARAMETER")];
    char stringpool_str431[sizeof("SOLID_BACKGROUND")];
    char stringpool_str436[sizeof("VBA_PROJECT")];
    char stringpool_str441[sizeof("ACAD_EVALUATION_GRAPH")];
    char stringpool_str442[sizeof("RENDERGLOBAL")];
    char stringpool_str448[sizeof("ACDBASSOCVIEWREPHATCHMANAGER")];
    char stringpool_str449[sizeof("RAPIDRTRENDERENVIRONMENT")];
    char stringpool_str452[sizeof("ACDBASSOCVIEWREPHATCHACTIONPARAM")];
    char stringpool_str457[sizeof("LSSYMBOLCOMPONENT")];
    char stringpool_str459[sizeof("ACDBCENTERMARKACTIONBODY")];
    char stringpool_str461[sizeof("WIPEOUTVARIABLES")];
    char stringpool_str462[sizeof("BLOCKLOOKUPACTION")];
    char stringpool_str463[sizeof("DICTIONARYVAR")];
    char stringpool_str464[sizeof("ACDB_BLKREFOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str466[sizeof("DGNUNDERLAY")];
    char stringpool_str469[sizeof("ACDBCENTERLINEACTIONBODY")];
    char stringpool_str470[sizeof("BLOCKLOOKUPPARAMETER")];
    char stringpool_str472[sizeof("MLEADERSTYLE")];
    char stringpool_str473[sizeof("ACSH_PYRAMID_CLASS")];
    char stringpool_str474[sizeof("ACDBDICTIONARYWDFLT")];
    char stringpool_str475[sizeof("ACDBASSOCBENDIDACTIONBODY")];
    char stringpool_str476[sizeof("BLOCKARRAYACTION")];
    char stringpool_str477[sizeof("ACDBASSOCBENDNODEACTIONBODY")];
    char stringpool_str480[sizeof("ACSH_BREP_CLASS")];
    char stringpool_str483[sizeof("PDFDEFINITION")];
    char stringpool_str494[sizeof("BLOCKPOLARGRIP")];
    char stringpool_str496[sizeof("BLOCKGRIPLOCATIONCOMPONENT")];
    char stringpool_str499[sizeof("ARCALIGNEDTEXT")];
    char stringpool_str503[sizeof("ACDBBLOCKPARAMDEPENDENCYBODY")];
    char stringpool_str505[sizeof("LWPOLYLINE")];
    char stringpool_str514[sizeof("ACDBASSOCEXTRUDEDSURFACEACTIONBODY")];
    char stringpool_str519[sizeof("ACDBASSOCARRAYPOLARPARAMETERS")];
    char stringpool_str520[sizeof("ACDBASSOCARRAYMODIFYACTIONBODY")];
    char stringpool_str526[sizeof("ACDBSYMODELSPACEVIEWSELSET")];
    char stringpool_str528[sizeof("ACDBCURVEPATH")];
    char stringpool_str544[sizeof("ACDB_BLOCKREPRESENTATION_DATA")];
    char stringpool_str546[sizeof("ACDBPERSSUBENTMANAGER")];
    char stringpool_str550[sizeof("REVOLVEDSURFACE")];
    char stringpool_str552[sizeof("XYPARAMETERENTITY")];
    char stringpool_str558[sizeof("IMAGEDEF")];
    char stringpool_str564[sizeof("BASEPOINTPARAMETERENTITY")];
    char stringpool_str565[sizeof("POINTPARAMETERENTITY")];
    char stringpool_str568[sizeof("BLOCKFLIPPARAMETER")];
    char stringpool_str571[sizeof("LINEARPARAMETERENTITY")];
    char stringpool_str588[sizeof("ACDBASSOCBENDTABLEACTIONBODY")];
    char stringpool_str591[sizeof("PDFUNDERLAY")];
    char stringpool_str592[sizeof("ACDBEDGEEXTENSIONACTIONBODY")];
    char stringpool_str593[sizeof("ACDBASSOCGEOMDEPENDENCY")];
    char stringpool_str608[sizeof("ACDB_DMDIMOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str610[sizeof("ACDBASSOCVIEWBORDERACTIONPARAM")];
    char stringpool_str613[sizeof("ACDBASSOCARRAYPATHPARAMETERS")];
    char stringpool_str614[sizeof("GRADIENT_BACKGROUND")];
    char stringpool_str631[sizeof("ACDB_FCFOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str636[sizeof("ACDBASSOCMLEADERACTIONBODY")];
    char stringpool_str639[sizeof("ACDBSYNERGYBULLETIN")];
    char stringpool_str644[sizeof("BLOCKVISIBILITYGRIP")];
    char stringpool_str650[sizeof("ACAD_PROXY_OBJECT_WRAPPER")];
    char stringpool_str658[sizeof("SUNSTUDY")];
    char stringpool_str659[sizeof("BLOCKVISIBILITYPARAMETER")];
    char stringpool_str666[sizeof("NURBSURFACE")];
    char stringpool_str674[sizeof("SKYLIGHT_BACKGROUND")];
    char stringpool_str686[sizeof("IMAGE_BACKGROUND")];
    char stringpool_str690[sizeof("ACDBASSOCARRAYRECTANGULARPARAMETERS")];
    char stringpool_str705[sizeof("ACDBASSOCARRAYMODIFYPARAMETERS")];
    char stringpool_str711[sizeof("ACDBASSOCBLENDSURFACEACTIONBODY")];
    char stringpool_str728[sizeof("BLOCKBASEPOINTPARAMETER")];
    char stringpool_str729[sizeof("LSCOMPOUNDCOMPONENT")];
    char stringpool_str740[sizeof("ACAD_PROXY_ENTITY_WRAPPER")];
    char stringpool_str751[sizeof("IMAGEDEF_REACTOR")];
    char stringpool_str774[sizeof("ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION")];
    char stringpool_str780[sizeof("ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS")];
    char stringpool_str803[sizeof("BLOCKUSERPARAMETER")];
    char stringpool_str806[sizeof("ACDB_DYNAMICBLOCKPROXYNODE")];
    char stringpool_str809[sizeof("ACDBSYNERGYMAPPINGS")];
    char stringpool_str834[sizeof("ALIGNMENTPARAMETERENTITY")];
    char stringpool_str839[sizeof("ACDBASSOCARRAYACTIONBODY")];
    char stringpool_str845[sizeof("EXTRUDEDSURFACE")];
    char stringpool_str975[sizeof("ACDB_MLEADEROBJECTCONTEXTDATA_CLASS")];
    char stringpool_str1058[sizeof("GROUND_PLANE_BACKGROUND")];
  };
static const struct stringpool_t stringpool_contents =
  {
    "Wall",
    "HATCH",
    "Format",
    "DATATABLE",
    "SCALE",
    "MESH",
    "LIGHT",
    "mcsDbObject",
    "MATERIAL",
    "McDbContainer2",
    "TABLECONTENT",
    "NOTEPOSITION",
    "LIGHTLIST",
    "spdsRelationMark",
    "ACDBNOTETEMPLATEDATA",
    "ACDBVIEWREPIMAGE",
    "ACDBVIEWREPSTANDARD",
    "ACDBSECTIONVIEWSTYLE",
    "VISUALSTYLE",
    "ACDBREDIRECTIONSSTREAM",
    "FLIPPARAMETERENTITY",
    "BLOCKLINEARGRIP",
    "ROTATIONPARAMETERENTITY",
    "ACDBVIEWREPORIENTATION",
    "ACDBVIEWREPORIENTATIONDEF",
    "DIMASSOC",
    "TABLESTYLE",
    "ACDBASSOCACTION",
    "PLANESURFACE",
    "SORTENTSTABLE",
    "ACDBASSOCACTIONPARAM",
    "ACSH_WEDGE_CLASS",
    "LSDEFINITION",
    "ACDBASSOCEDGEACTIONPARAM",
    "ACDBASSOCASMBODYACTIONPARAM",
    "RTEXT",
    "LAYOUT",
    "PLOTSETTINGS",
    "ACDBDETAILVIEWSTYLE",
    "ACDBASSOCEDGECHAMFERACTIONBODY",
    "BLOCKSCALEACTION",
    "PARTIAL_VIEWING_FILTER",
    "ACDBASSOCCOMPOUNDACTIONPARAM",
    "LAYER_INDEX",
    "ACDBASSOCOFFSETSURFACEACTIONBODY",
    "ACSH_HISTORY_CLASS",
    "SWEPTSURFACE",
    "ACDBVIEWREPPROJECTIONDEF",
    "ACAD_TABLE",
    "ACDBASSOCLOFTEDSURFACEACTIONBODY",
    "OLE2FRAME",
    "ACDBPLACEHOLDER",
    "ACSH_CHAMFER_CLASS",
    "POSITIONMARKER",
    "BLOCKFLIPACTION",
    "BLOCKANGULARCONSTRAINTPARAMETER",
    "RASTERVARIABLES",
    "ACDBASSOCNETWORK",
    "ACSH_FILLET_CLASS",
    "ACSH_REVOLVE_CLASS",
    "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",
    "ACSH_SUBENT_COLOR_CLASS",
    "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",
    "BLOCKLINEARPARAMETER",
    "ACDBVIEWREPSECTIONDEFINITION",
    "ACDBASSOCALIGNEDDIMACTIONBODY",
    "ACDBASSOCORDINATEDIMACTIONBODY",
    "ACDBASSOCOBJECTACTIONPARAM",
    "ACDBVIEWREPDETAILDEFINITION",
    "ACDBASSOCNETWORKSURFACEACTIONBODY",
    "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",
    "ACDBASSOC3POINTANGULARDIMACTIONBODY",
    "ACDBMOTIONPATH",
    "ACSH_CONE_CLASS",
    "ACSH_TORUS_CLASS",
    "ACDBASSOCEXTENDSURFACEACTIONBODY",
    "ARC_DIMENSION",
    "ACDBASSOCFACEACTIONPARAM",
    "ACSH_LOFT_CLASS",
    "BLOCKALIGNEDCONSTRAINTPARAMETER",
    "ACSH_CYLINDER_CLASS",
    "DRAWINGVIEW",
    "BLOCKSTRETCHACTION",
    "ACSH_SPHERE_CLASS",
    "BLOCKALIGNMENTGRIP",
    "ACDBASSOCREFTABLEACTIONBODY",
    "TABLEGEOMETRY",
    "ACDBASSOCEDGEFILLETACTIONBODY",
    "ACDBASSOCFILLETSURFACEACTIONBODY",
    "ACDBVIEWREPFUSIONSOURCE",
    "XRECORD",
    "ACDBCENTERMARKPATTERNACTIONBODY",
    "ACDBPOINTPATH",
    "BLOCKLINEARCONSTRAINTPARAMETER",
    "RENDERENTRY",
    "MENTALRAYRENDERSETTINGS",
    "BLOCKHORIZONTALCONSTRAINTPARAMETER",
    "ACDBASSOCTRIMSURFACEACTIONBODY",
    "ACSH_SUBENT_MATERIAL_CLASS",
    "LAYOUTPRINTCONFIG",
    "ACIDBLOCKREFERENCE",
    "ACDBVIEWREPCUTDEFINITION",
    "ACDBASSOCALIGNEDIMACTIONBODY",
    "LSSTROKEPATTERNCOMPONENT",
    "ACDBASSOCSWEPTSURFACEACTIONBODY",
    "ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS",
    "BLOCKPROPERTIESTABLE",
    "AEC_REFEDIT_STATUS_TRACKER",
    "DWFDEFINITION",
    "BLOCKXYGRIP",
    "ACDBVIEWREPINVENTORSOURCE",
    "ACSH_SWEEP_CLASS",
    "SPATIAL_INDEX",
    "ACDBASSOCPATHACTIONPARAM",
    "IMAGE",
    "BLOCKVERTICALCONSTRAINTPARAMETER",
    "ACDBASSOCFDMLEADERACTIONBODY",
    "ACDBASSOCROTATEDDIMACTIONBODY",
    "RAPIDRTRENDERSETTINGS",
    "BLOCKALIGNMENTPARAMETER",
    "LSINTERNALCOMPONENT",
    "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",
    "BLOCKFLIPGRIP",
    "POLARGRIPENTITY",
    "ACDBASSOCOSNAPPOINTREFACTIONPARAM",
    "ACDBASSOCREVOLVEDSURFACEACTIONBODY",
    "BLOCKRADIALCONSTRAINTPARAMETER",
    "ACDBASSOCPLANESURFACEACTIONBODY",
    "spdsLevelMark",
    "BLOCKMOVEACTION",
    "PARTIAL_VIEWING_INDEX",
    "NPOCOLLECTION",
    "SPATIAL_FILTER",
    "BLOCKROTATEACTION",
    "BLOCKPOINTPARAMETER",
    "BLOCKPOLARPARAMETER",
    "ACDBASSOCPERSSUBENTMANAGER",
    "ACDB_ALDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBPOINTCLOUD",
    "ACDBPOINTCLOUDEX",
    "ACDBPOINTCLOUDDEF",
    "ACDBPOINTCLOUDDEFEX",
    "ACDBPOINTCLOUDCOLORMAP",
    "SUN",
    "EXACXREFPANELOBJECT",
    "ACDBPOINTCLOUDDEF_REACTOR",
    "ACDBREFERENCEDATA",
    "ACDBPOINTCLOUDDEF_REACTOR_EX",
    "ACDBASSOCVIEWSYMBOLACTIONPARAM",
    "SURFACE",
    "BLOCKPOLARSTRETCHACTION",
    "WIPEOUT",
    "ACDBASSOCVERTEXACTIONPARAM",
    "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",
    "ACDBVIEWREPMODELPLANEDEF",
    "DWFUNDERLAY",
    "ACDBVIEWREPMODELSPACESOURCE",
    "BLOCKDIAMETRICCONSTRAINTPARAMETER",
    "ACDBASSOCPATCHSURFACEACTIONBODY",
    "DGNDEFINITION",
    "MULTILEADER",
    "ACSH_BOOLEAN_CLASS",
    "ACDBSMARTCENTERACTIONBODY",
    "ACDBVIEWREPSOURCE",
    "ACDBASSOCPOINTREFACTIONPARAM",
    "ACDBSMARTCENTERACTIONBODYBASE",
    "ACDBVIEWREPSOURCEMGR",
    "CELLSTYLEMAP",
    "ACDBASSOCVIEWREPACTIONBODY",
    "ACDBASSOCVIEWREPACTIONPARAM",
    "BLOCKLOOKUPGRIP",
    "BLOCKROTATIONGRIP",
    "CONTEXTDATAMANAGER",
    "ACDBASSOCVIEWLABELACTIONPARAM",
    "ACDBASSOCDIMDEPENDENCYBODY",
    "IDBUFFER",
    "RENDERENVIRONMENT",
    "LSPOINTCOMPONENT",
    "LOFTEDSURFACE",
    "ACSH_BOX_CLASS",
    "ACDBASSOCPARTSLISTACTIONBODY",
    "BLOCKPROPERTIESTABLEGRIP",
    "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCBALLOONACTIONBODY",
    "BLOCKROTATIONPARAMETER",
    "ACDBASSOCVIEWSTYLEACTIONPARAM",
    "ACSH_EXTRUSION_CLASS",
    "ACDBFUSIONBULLETIN",
    "ACDBASSOCDEPENDENCY",
    "BLOCKXYPARAMETER",
    "SOLID_BACKGROUND",
    "VBA_PROJECT",
    "ACAD_EVALUATION_GRAPH",
    "RENDERGLOBAL",
    "ACDBASSOCVIEWREPHATCHMANAGER",
    "RAPIDRTRENDERENVIRONMENT",
    "ACDBASSOCVIEWREPHATCHACTIONPARAM",
    "LSSYMBOLCOMPONENT",
    "ACDBCENTERMARKACTIONBODY",
    "WIPEOUTVARIABLES",
    "BLOCKLOOKUPACTION",
    "DICTIONARYVAR",
    "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",
    "DGNUNDERLAY",
    "ACDBCENTERLINEACTIONBODY",
    "BLOCKLOOKUPPARAMETER",
    "MLEADERSTYLE",
    "ACSH_PYRAMID_CLASS",
    "ACDBDICTIONARYWDFLT",
    "ACDBASSOCBENDIDACTIONBODY",
    "BLOCKARRAYACTION",
    "ACDBASSOCBENDNODEACTIONBODY",
    "ACSH_BREP_CLASS",
    "PDFDEFINITION",
    "BLOCKPOLARGRIP",
    "BLOCKGRIPLOCATIONCOMPONENT",
    "ARCALIGNEDTEXT",
    "ACDBBLOCKPARAMDEPENDENCYBODY",
    "LWPOLYLINE",
    "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",
    "ACDBASSOCARRAYPOLARPARAMETERS",
    "ACDBASSOCARRAYMODIFYACTIONBODY",
    "ACDBSYMODELSPACEVIEWSELSET",
    "ACDBCURVEPATH",
    "ACDB_BLOCKREPRESENTATION_DATA",
    "ACDBPERSSUBENTMANAGER",
    "REVOLVEDSURFACE",
    "XYPARAMETERENTITY",
    "IMAGEDEF",
    "BASEPOINTPARAMETERENTITY",
    "POINTPARAMETERENTITY",
    "BLOCKFLIPPARAMETER",
    "LINEARPARAMETERENTITY",
    "ACDBASSOCBENDTABLEACTIONBODY",
    "PDFUNDERLAY",
    "ACDBEDGEEXTENSIONACTIONBODY",
    "ACDBASSOCGEOMDEPENDENCY",
    "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCVIEWBORDERACTIONPARAM",
    "ACDBASSOCARRAYPATHPARAMETERS",
    "GRADIENT_BACKGROUND",
    "ACDB_FCFOBJECTCONTEXTDATA_CLASS",
    "ACDBASSOCMLEADERACTIONBODY",
    "ACDBSYNERGYBULLETIN",
    "BLOCKVISIBILITYGRIP",
    "ACAD_PROXY_OBJECT_WRAPPER",
    "SUNSTUDY",
    "BLOCKVISIBILITYPARAMETER",
    "NURBSURFACE",
    "SKYLIGHT_BACKGROUND",
    "IMAGE_BACKGROUND",
    "ACDBASSOCARRAYRECTANGULARPARAMETERS",
    "ACDBASSOCARRAYMODIFYPARAMETERS",
    "ACDBASSOCBLENDSURFACEACTIONBODY",
    "BLOCKBASEPOINTPARAMETER",
    "LSCOMPOUNDCOMPONENT",
    "ACAD_PROXY_ENTITY_WRAPPER",
    "IMAGEDEF_REACTOR",
    "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",
    "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",
    "BLOCKUSERPARAMETER",
    "ACDB_DYNAMICBLOCKPROXYNODE",
    "ACDBSYNERGYMAPPINGS",
    "ALIGNMENTPARAMETERENTITY",
    "ACDBASSOCARRAYACTIONBODY",
    "EXTRUDEDSURFACE",
    "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",
    "GROUND_PLANE_BACKGROUND"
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
#line 361 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str4,                                   "PtDbWall",                     NanoSPDS, 1},
#line 79 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str5,		"AcDbHatch",		ODBX,	1},
#line 362 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str6,                                 "mcsDbObjectFormat",            NanoSPDS, 1},
      {-1}, {-1},
#line 109 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str9,	"AcDbDataTable",	ODBX,	0},
#line 110 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str10,		"AcDbScale",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 139 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str14,		        "AcDbSubDMesh",		SCENEOE,	1},
#line 120 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str15,		"AcDbLight",		SCENEOE, 1},
#line 364 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str16,                            "mcsDbObject",                  NanoSPDS, 1},
      {-1},
#line 132 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str18,		"AcDbMaterial",		ODBX,	0},
#line 365 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str19,                         "McDbContainer2",               NanoSPDS, 0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 106 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str27,	"AcDbTableContent",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 363 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str32,                           "mcsDbObjectNotePosition",      NanoSPDS, 1},
      {-1},
#line 121 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str34,	"AcDbLightList",	SCENEOE, 0},
      {-1},
#line 367 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str36,                       "mcsDbObjectRelationMark",      NanoSPDS, 1},
      {-1}, {-1}, {-1},
#line 207 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str40,		"AcDbNoteTemplateData",			ODBX,	0},
#line 305 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str41,			"AcDbViewRepImage",			ODBX,	1},
      {-1}, {-1},
#line 315 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str44,			"AcDbViewRepStandard",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 134 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str50,	"AcDbSectionViewStyle",	ODBX,	0},
#line 104 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str51,	"AcDbVisualStyle",	ODBX,	0},
#line 208 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str52,		"AcDbRedirectionsStream",		ODBX,	0},
      {-1},
#line 249 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str54,			"AcDbBlockFlipParameterEntity",		ODBX,	1},
#line 287 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str55,			"AcDbBlockLinearGrip",			ODBX,	0},
      {-1}, {-1},
#line 252 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str58,		"AcDbBlockRotationParameterEntity",     ODBX,	1},
      {-1}, {-1}, {-1},
#line 309 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str62,			"AcDbViewRepOrientation",		ODBX,	0},
      {-1}, {-1},
#line 310 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str65,		"AcDbViewRepOrientationDef",		ODBX,	0},
      {-1}, {-1},
#line 125 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str68, 	"AcDbDimAssoc",		SPECIAL, 0},
      {-1},
#line 105 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str70,	"AcDbTableStyle",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 170 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str75,		"AcDbAssocAction",		ODBX,	0},
      {-1},
#line 144 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str77,		"AcDbPlaneSurface",	ODBX,	1},
#line 97 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str78,	"AcDbSortentsTable",	A2000CLASS,	0},
      {-1},
#line 233 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str80,			"AcDbAssocActionParam",		ODBX,	0},
#line 165 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str81,	"AcDbShWedge",		ODBX,	0},
#line 354 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str82,				"AcDbLSDefinition",		DGNLS, 0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 236 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str89,		"AcDbAssocEdgeActionParam",	ODBX,	0},
      {-1}, {-1},
#line 234 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str92,		"AcDbAssocAsmbodyActionParam",	ODBX,	0},
      {-1}, {-1},
#line 128 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str95, 		"AcDbRText", 		EXPRESS, 1},
#line 96 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str96,		"AcDbLayout",		A2000CLASS,	0},
#line 133 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str97,		"AcDbPlotSettings",	ODBX,	0},
      {-1},
#line 135 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str99,	"AcDbDetailViewStyle",	ODBX,	0},
#line 186 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str100,	"AcDbAssocEdgeChamferActionBody",	ODBX,	0},
#line 269 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str101,			"AcDbBlockScaleAction",			ODBX,	0},
#line 351 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str102,			"OdDbPartialViewingFilter",	SPECIAL, 0},
#line 235 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str103,		"AcDbAssocCompoundActionParam",	ODBX,	0},
      {-1}, {-1},
#line 101 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str106,	"AcDbLayerIndex",	ODBX,	0},
#line 219 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str107,	"AcDbAssocOffsetSurfaceActionBody",	ODBX,	0},
#line 156 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str108,	"AcDbShHistory",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 146 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str112,		"AcDbSweptSurface",	ODBX,	1},
      {-1},
#line 311 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str114,		"AcDbViewRepProjectionDef",		ODBX,	0},
#line 83 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str115,	"AcDbTable",		ODBX,	1},
      {-1},
#line 217 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str117,	"AcDbAssocLoftedSurfaceActionBody",	ODBX,	0},
      {-1},
#line 80 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str119,	"AcDbOle2Frame",	ODBX,	1},
#line 90 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str120,		"AcDbPlaceHolder",		ODBX_OR_A2000CLASS,	0},
      {-1}, {-1},
#line 151 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str123,	"AcDbShChamfer",	ODBX,	0},
#line 136 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str124,		"AcDbGeoPositionMarker",ODBX,	0},
#line 266 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str125,			"AcDbBlockFlipAction",			ODBX,	0},
#line 258 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str126,	"AcDbBlockAngularConstraintParameter",  ODBX,	0},
      {-1}, {-1}, {-1},
#line 118 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str130,"AcDbRasterVariables",	ISM,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 169 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str136,		"AcDbAssocNetwork",		ODBX,	0},
#line 155 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str137,	"AcDbShFillet",		ODBX,	0},
#line 159 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str138,	"AcDbShRevolve",	ODBX,	0},
#line 329 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str139,	"AcDbAngularDimensionObjectContextData",ODBX,	0},
      {-1}, {-1}, {-1},
#line 161 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str143, "AcDbShSubentColor", ODBX,	0},
#line 336 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str144,	"AcDbOrdinateDimensionObjectContextData",	ODBX,	0},
#line 283 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str145,			"AcDbBlockLinearParameter",		ODBX,	0},
      {-1}, {-1},
#line 312 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str148,		"AcDbViewRepSectionDefinition",		ODBX,	0},
#line 171 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str149,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 181 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str150,	"AcDbAssocOrdinatedDimActionBody",	ODBX,	0},
#line 239 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str151,		"AcDbAssocObjectActionParam",	ODBX,	0},
#line 303 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str152,		"AcDbViewRepDetailDefinition",		ODBX,	0},
#line 218 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str153,	"AcDbAssocNetworkSurfaceActionBody",	ODBX,	0},
#line 334 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str154,	"AcDbLeaderObjectContextData",		ODBX,	0},
#line 179 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str155,"AcDbAssoc3PointAngularDimActionBody",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 298 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str159,   			"AcDbMotionPath",			SCENEOE,	0},
#line 152 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str160,	"AcDbShCone",		ODBX,	0},
#line 164 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str161,	"AcDbShTorus",		ODBX,	0},
#line 214 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str162,	"AcDbAssocExtendSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 81 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str168,	"AcDbArcDimension",	ODBX,	1},
#line 237 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str169,		"AcDbAssocFaceActionParam",	ODBX,	0},
#line 157 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str170,	"AcDbShLoft",		ODBX,	0},
#line 261 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str171,	"AcDbBlockAlignedConstraintParameter",  ODBX,	0},
      {-1}, {-1},
#line 153 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str174,	"AcDbShCylinder",	ODBX,	0},
      {-1},
#line 300 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str176,   				"AcDbViewBorder",			ODBX,	1},
      {-1},
#line 271 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str178,			"AcDbBlockStretchAction",	       	ODBX,	0},
      {-1}, {-1}, {-1},
#line 160 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str182,	"AcDbShSphere",		ODBX,	0},
#line 281 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str183,			"AcDbBlockAlignmentGrip",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 203 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str187,	"AcDbAssocRefTableActionBody",		ODBX,	0},
#line 107 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str188,	"AcDbTableGeometry",	ODBX,	0},
#line 187 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str189,	"AcDbAssocEdgeFilletActionBody",	ODBX,	0},
      {-1}, {-1},
#line 216 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str192,	"AcDbAssocFilletSurfaceActionBody",	ODBX,	0},
#line 304 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str193,		"AcDbViewRepFusionSource",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 100 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str197,	"AcDbXrecord",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 230 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str201,	"AcDbCenterMarkPatternActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 299 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str208,   			"AcDbPointPath",			SCENEOE,	0},
      {-1},
#line 262 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str210,		"AcDbBlockLinearConstraintParameter",	ODBX,	0},
#line 320 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str211, 	  			"AcDbRenderEntry",			SCENEOE,	0},
      {-1},
#line 316 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str213,   		"AcDbMentalRayRenderSettings",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 263 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str219,	"AcDbBlockHorizontalConstraintParameter",ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 225 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str225,		"AcDbAssocTrimSurfaceActionBody",	ODBX,	0},
#line 162 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str226, "AcDbShSubentMaterial", ODBX,	0},
#line 353 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str227,			"CAcLayoutPrintConfig",		SPECIAL, 1},
#line 87 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str228,	"AcIdBlockReference",	ODBX,	1},
#line 302 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str229,		"AcDbViewRepCutDefinition",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 180 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str233,	"AcDbAssocAlignedDimActionBody",	ODBX,	0},
#line 355 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str234,	       	"AcDbLSStrokePatternComponent",	DGNLS, 0},
      {-1},
#line 224 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str236,	"AcDbAssocSweptSurfaceActionBody",	ODBX,	0},
      {-1},
#line 330 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str238,	"AcDbAnnotScaleObjectContextData",	ODBX,	0},
      {-1},
#line 292 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str240,			"AcDbBlockPropertiesTable",		ODBX,	0},
#line 360 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str241,		"AecDbRefEditStatusTracker",    AEC60, 0},
      {-1},
#line 112 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str243, 	"AcDbDwfDefinition",   	ODBX,	0},
      {-1}, {-1},
#line 279 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str246,				"AcDbBlockXYGrip",			ODBX,	0},
      {-1}, {-1}, {-1},
#line 306 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str250,		"AcDbViewRepInventorSource",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 163 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str256,	"AcDbShSweep",		ODBX,	0},
      {-1},
#line 93 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str258,	"AcDbSpatialIndex",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 238 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str264,		"AcDbAssocPathActionParam",	ODBX,	0},
#line 115 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str265,		"AcDbRasterImage",	ISM,	1},
      {-1},
#line 264 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str267,	"AcDbBlockVerticalConstraintParameter",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 200 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str273,	"AcDbAssocFdMLeaderActionBody",		ODBX,	0},
#line 182 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str274,	"AcDbAssocRotatedDimActionBody",	ODBX,	0},
      {-1},
#line 317 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str276,   		"AcDbRapidRTRenderSettings",		ODBX,		0},
      {-1},
#line 282 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str278,		"AcDbBlockAlignmentParameter",		ODBX,	0},
#line 356 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str279,			"AcDbLSInternalComponent",	DGNLS, 0},
      {-1}, {-1},
#line 222 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str282,	"AcDbAssocRestoreEntityStateActionBody",ODBX,	0},
#line 286 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str283,				"AcDbBlockFlipGrip",			ODBX,	0},
      {-1},
#line 253 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str285,			"AcDbBlockPolarGripEntity",		ODBX,	1},
      {-1}, {-1},
#line 172 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str288,"AcDbAssocOsnapPointRefActionParam",	ODBX,	0},
#line 223 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str289,	"AcDbAssocRevolvedSurfaceActionBody",	ODBX,	0},
#line 260 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str290,		"AcDbBlockRadialConstraintParameter",	ODBX,	0},
#line 220 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str291,	"AcDbAssocPlaneSurfaceActionBody",	ODBX,	0},
      {-1},
#line 366 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str293,                          "mcsDbObjectLevelMark",         NanoSPDS, 1},
      {-1},
#line 265 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str295,			"AcDbBlockMoveAction",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 352 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str301,			"OdDbPartialViewingIndex",	SPECIAL, 0},
      {-1},
#line 350 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str303,				"AcDbImpNonPersistentObjectsCollection", ODBX, 0},
#line 102 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str304,	"AcDbSpatialFilter",	ODBX,	0},
      {-1}, {-1},
#line 268 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str307,			"AcDbBlockRotateAction",		ODBX,	0},
      {-1},
#line 273 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str309,			"AcDbBlockPointParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 275 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str314,			"AcDbBlockPolarParameter",		ODBX,	0},
      {-1},
#line 167 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str316,	"AcDbAssocPersSubentManager",	ODBX,	0},
      {-1},
#line 328 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str318,	"AcDbAlignedDimensionObjectContextData",ODBX,	0},
#line 341 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str319,				"AcDbPointCloud",			POINTCLOUD, 1},
      {-1},
#line 342 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str321,			"AcDbPointCloudEx",			POINTCLOUD, 1},
#line 343 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str322,			"AcDbPointCloudDef",			POINTCLOUD, 0},
      {-1},
#line 344 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str324,			"AcDbPointCloudDefEx",			POINTCLOUD, 0},
      {-1}, {-1},
#line 347 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str327,			"AcDbPointCloudColorMap",		POINTCLOUD, 0},
#line 122 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str328, 		"AcDbSun",		SCENEOE, 0},
#line 349 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str329,			"ExAcXREFPanelObject",		SPECIAL, 0},
#line 345 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str330,		"AcDbPointCloudDefReactor",		POINTCLOUD, 0},
      {-1},
#line 209 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str332,		"AcDbReferenceData",			ODBX,	0},
#line 346 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str333,		"AcDbPointCloudDefReactorEx",		POINTCLOUD, 0},
      {-1},
#line 194 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str335,	"AcDbAssocViewSymbolActionParam",	ODBX,	0},
      {-1},
#line 140 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str337,		"AcDbSurface",		ODBX,	1},
#line 270 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str338,		"AcDbBlockPolarStretchAction",	       	ODBX,	0},
      {-1}, {-1}, {-1},
#line 126 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str342,	"AcDbWipeout", 		SPECIAL, 1},
      {-1}, {-1}, {-1},
#line 173 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str346,	"AcDbAssocVertexActionParam",	ODBX,	0},
#line 339 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str347,	"AcDbTextObjectContextData",		ODBX,	0},
      {-1},
#line 307 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str349,		"AcDbViewRepModelPlaneDef",		ODBX,	0},
      {-1},
#line 86 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str351, 	"AcDbDwfReference",   	ODBX,	1},
#line 308 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str352,		"AcDbViewRepModelSpaceSource",		ODBX,	0},
#line 259 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str353,	"AcDbBlockDiametricConstraintParameter",ODBX,	0},
      {-1}, {-1},
#line 221 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str356,	"AcDbAssocPatchSurfaceActionBody",	ODBX,	0},
      {-1},
#line 111 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str358, 	"AcDbDgnDefinition",   	ODBX,	0},
      {-1}, {-1},
#line 82 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str361,	"AcDbMLeader",		ODBX,	1},
      {-1},
#line 148 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str363,	"AcDbShBoolean",	ODBX,	0},
      {-1},
#line 227 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str365,		"AcDbSmartCenterActionBody",		ODBX,	0},
      {-1},
#line 313 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str367,			"AcDbViewRepSource",			ODBX,	0},
#line 240 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str368,		"AcDbAssocPointRefActionParam",	ODBX,	0},
#line 226 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str369,		"AcDbSmartCenterActionBodyBase",	ODBX,	0},
#line 314 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str370,			"AcDbViewRepSourceMgr",			ODBX,	0},
      {-1},
#line 108 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str372,	"AcDbCellStyleMap",	ODBX,	0},
      {-1}, {-1}, {-1},
#line 191 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str376,	"AcDbAssocViewRepActionBody",		ODBX,	0},
#line 192 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str377,	"AcDbAssocViewRepActionParam",		ODBX,	0},
      {-1}, {-1},
#line 288 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str380,			"AcDbBlockLookupGrip",			ODBX,	0},
      {-1},
#line 277 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str382,			"AcDbBlockRotationGrip",		ODBX,	0},
#line 189 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str383,		"AcDbContextDataManager",		ODBX,	0},
#line 196 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str384,	"AcDbAssocViewLabelActionParam",	ODBX,	0},
      {-1},
#line 176 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str386,	"AcDbAssocDimDependencyBody",	ODBX,	0},
      {-1},
#line 103 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str388,	"AcDbIdBuffer",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 318 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str392,   			"AcDbRenderEnvironment",		SCENEOE,	0},
      {-1}, {-1}, {-1},
#line 358 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str396,			"AcDbLSPointComponent",		DGNLS, 0},
      {-1},
#line 142 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str398,		"AcDbLoftedSurface",	ODBX,	1},
#line 149 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str399,		"AcDbShBox",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 205 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str408,	"AcDbAssocPartsListActionBody",		ODBX,	0},
#line 293 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str409,   		"AcDbBlockPropertiesTableGrip",		ODBX,	0},
      {-1}, {-1}, {-1},
#line 338 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str413,	"AcDbRadialDimensionObjectContextData",	ODBX,	0},
      {-1}, {-1},
#line 199 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str416,	"AcDbAssocBalloonActionBody",		ODBX,	0},
#line 274 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str417,			"AcDbBlockRotationParameter",		ODBX,	0},
      {-1},
#line 195 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str419,	"AcDbAssocViewStyleActionParam",	ODBX,	0},
#line 154 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str420,	"AcDbShExtrusion",	ODBX,	0},
      {-1}, {-1},
#line 210 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str423,		"AcDbFusionBulletin",			ODBX,	0},
#line 175 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str424,		"AcDbAssocDependency",		ODBX,	0},
      {-1},
#line 290 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str426,			"AcDbBlockXYParameter",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 324 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str431,	   		"AcDbSolidBackground",			SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1},
#line 99 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str436,	"AcDbVbaProject",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 137 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str441,	"AcDbEvalGraph",	ODBX,	0},
#line 319 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str442,   			"AcDbRenderGlobal",			SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 198 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str448,	"AcDbAssocViewRepHatchManager",		ODBX,	0},
#line 321 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str449,   		"AcDbIBLBackground",			SCENEOE,	0},
      {-1}, {-1},
#line 197 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str452,	"AcDbAssocViewRepHatchActionParam",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 359 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str457,			"AcDbLSSymbolComponent",	DGNLS, 0},
      {-1},
#line 228 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str459,		"AcDbCenterMarkActionBody",		ODBX,	0},
      {-1},
#line 127 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str461,"AcDbWipeoutVariables",	ODBX,	0},
#line 267 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str462,			"AcDbBlockLookupAction",		ODBX,	0},
#line 95 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str463,	"AcDbDictionaryVar",	A2000CLASS,	0},
#line 331 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str464,	"AcDbBlkrefObjectContextData",		ODBX,	0},
      {-1},
#line 85 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str466, 	"AcDbDgnReference",   	ODBX,	1},
      {-1}, {-1},
#line 229 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str469,		"AcDbCenterLineActionBody",		ODBX,	0},
#line 272 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str470,			"AcDbBlockLookupParameter",		ODBX,	0},
      {-1},
#line 130 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str472,	"AcDbMLeaderStyle",	SPECIAL, 0},
#line 158 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str473,	"AcDbShPyramid",	ODBX,	0},
#line 89 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str474,		"AcDbDictionaryWithDefault",	ODBX_OR_A2000CLASS,	0},
#line 201 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str475,	"AcDbAssocBendIdActionBody",		ODBX,	0},
#line 257 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str476,			"AcDbBlockArrayAction",     		ODBX,	0},
#line 202 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str477,	"AcDbAssocBendNodeActionBody",		ODBX,	0},
      {-1}, {-1},
#line 150 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str480,	"AcDbShBrep",		ODBX,	0},
      {-1}, {-1},
#line 113 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str483, 	"AcDbPdfDefinition",   	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 276 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str494,				"AcDbBlockPolarGrip",			ODBX,	0},
      {-1},
#line 280 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str496,		"AcDbBlockGripExpr",			ODBX,	0},
      {-1}, {-1},
#line 129 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str499, "AcDbArcAlignedText",	EXPRESS, 1},
      {-1}, {-1}, {-1},
#line 177 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str503,	"AcDbBlockParameterDependencyBody",	ODBX,	0},
      {-1},
#line 78 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str505,	"AcDbPolyline",		ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 215 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str514,	"AcDbAssocExtrudedSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 244 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str519,		"AcDbAssocArrayPolarParameters",	ODBX,	0},
#line 184 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str520,	"AcDbAssocArrayModifyActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 301 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str526,		"AcDbViewRepModelSpaceViewSelSet",	ODBX,	0},
      {-1},
#line 297 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str528,   			"AcDbCurvePath",			SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 256 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str544,		"AcDbBlockRepresentationData",     	ODBX,	0},
      {-1},
#line 168 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str546, 		"AcDbPersSubentManager",	ODBX, 0},
      {-1}, {-1}, {-1},
#line 145 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str550,	"AcDbRevolvedSurface",	ODBX,	1},
      {-1},
#line 254 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str552,			"AcDbBlockXYParameterEntity",		ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 116 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str558,	"AcDbRasterImageDef",	ISM,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 248 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str564,		"AcDbBlockBasepointParameterEntity",	ODBX,	1},
#line 251 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str565,			"AcDbBlockPointParameterEntity",      	ODBX,	1},
      {-1}, {-1},
#line 285 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str568,			"AcDbBlockFlipParameter",		ODBX,	0},
      {-1}, {-1},
#line 250 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str571,			"AcDbBlockLinearParameterEntity",      	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 204 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str588,	"AcDbAssocBendTableActionBody",		ODBX,	0},
      {-1}, {-1},
#line 84 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str591, 	"AcDbPdfReference",   	ODBX,	1},
#line 231 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str592,		"AcDbEdgeExtensionActionBody",		ODBX,	0},
#line 174 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str593,	"AcDbAssocGeomDependency",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 332 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str608,	"AcDbDiametricDimensionObjectContextData",ODBX,	0},
      {-1},
#line 193 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str610,	"AcDbAssocViewBorderActionParam",	ODBX,	0},
      {-1}, {-1},
#line 243 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str613,		"AcDbAssocArrayPathParameters",		ODBX,	0},
#line 326 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str614,	   		"AcDbGradientBackground",		SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 333 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str631,	"AcDbFcfObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 188 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str636,	"AcDbAssocMLeaderActionBody",		ODBX,	0},
      {-1}, {-1},
#line 211 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str639,		"AcDbSynergyBulletin",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1},
#line 278 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str644,			"AcDbBlockVisibilityGrip",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 92 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str650,	"AcDbProxyObjectWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 123 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str658,	"AcDbSunStudy",		SCENEOE, 0},
#line 291 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str659,		"AcDbBlockVisibilityParameter",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 143 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str666,		"AcDbNurbSurface",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 322 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str674,	   		"AcDbSkyBackground",			SCENEOE,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1},
#line 323 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str686,	   		"AcDbImageBackground",			SCENEOE,	0},
      {-1}, {-1}, {-1},
#line 245 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str690,	"AcDbAssocArrayRectangularParameters",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 242 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str705,		"AcDbAssocArrayModifyParameters",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 213 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str711,	"AcDbAssocBlendSurfaceActionBody",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 284 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str728,		"AcDbBlockBasepointParameter",		ODBX,	0},
#line 357 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str729,			"AcDbLSCompoundComponent",	DGNLS, 0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 91 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str740,	"AcDbProxyEntityWrapper",	ODBX_OR_A2000CLASS,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 117 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str751,"AcDbRasterImageDefReactor",	ISM,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 295 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str774,"AcDbDynamicBlockPurgePreventer",      	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 337 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str780,	"AcDbRadialDimensionLargeObjectContextData",	ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1},
#line 289 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str803,   			"AcDbBlockUserParameter",		ODBX,	0},
      {-1}, {-1},
#line 294 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str806,		"AcDbDynamicBlockProxyNode",	       	ODBX,	0},
      {-1}, {-1},
#line 206 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str809,		"AcDbSynergyMappings",			ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
#line 247 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str834,		"AcDbBlockAlignmentParameterEntity",	ODBX,	1},
      {-1}, {-1}, {-1}, {-1},
#line 185 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str839,	"AcDbAssocArrayActionBody",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1},
#line 141 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str845,	"AcDbExtrudedSurface",	ODBX,	1},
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
      {-1}, {-1}, {-1},
#line 335 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str975,	"AcDbMLeaderObjectContextData",		ODBX,	0},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1}, {-1},
      {-1},
#line 325 "src/dxfclasses.in"
      {(int)(size_t)&((struct stringpool_t *)0)->stringpool_str1058,	   	"AcDbGroundPlaneBackground",		SCENEOE,	0}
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
#line 368 "src/dxfclasses.in"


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
