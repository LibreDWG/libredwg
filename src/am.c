/*****************************************************************************/
/*  LibreDWG - free implementation of the DWG file format                    */
/*                                                                           */
/*  Copyright (C) 2026 Free Software Foundation, Inc.                        */
/*                                                                           */
/*  This library is free software, licensed under the terms of the GNU       */
/*  General Public License as published by the Free Software Foundation,     */
/*  either version 3 of the License, or (at your option) any later version.  */
/*  You should have received a copy of the GNU General Public License        */
/*  along with this program.  If not, see <http://www.gnu.org/licenses/>.    */
/*****************************************************************************/

/*
 * am.c: the AM classes, Mechanical.
 * The structs are in dwg-am.h, the specification in am.spec.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 *
 * This has the macros for am.spec, for all actions, and is included as
 * dwg2.spec by decode2.c, encode2.c, free.c, print.c, out_json.c,
 * out_dxf.c and out_dxfb.c, after aec.c. With a shared libredwg these
 * sources are also compiled with AM_PLUGIN, to the am plugin: the
 * shared library libredwg-am, which libredwg loads with the first AM
 * object, see plugin.c. The static libredwg has the AM classes built in,
 * via dwg2.spec.
 */

// clang-format off

/* The AM classes use the generic class macros of aec.c, but none of the AEC
   classes. */
#ifdef AM_PLUGIN
#  define AEC_MACROS_ONLY
#  include "aec.c"
#endif

/* Start of the AM classes */
/*==========================================================================*/
/* The class macros of aec.c are used too. */

/* the object itself: its implementation class, with the chain of its base
   classes */
#define AM_TOP(type)                                                          \
  AM_RESET_GLOBALS;                                                           \
  AEC_RESET_DEPTH;                                                            \
  error |= DWG_PRIVATE_N (ACTION, type) (&_obj->am, dat, hdl_dat, str_dat,    \
                                         (Dwg_Object *)obj)
/* End of the AM classes */

/* The schema versions of the drawing, from its ACAMPROJECT and AM_DWGMGR_NAME objects, which
   are before the objects depending on it. Without one it is the current one. */
static BITCODE_BL am_dm_schema = 122;
static BITCODE_BL am_schema = 79;
static const Dwg_Data *am_dwg = NULL;
/* The versions and properties of the object, which later class levels depend on */
static BITCODE_BL am_2dnode_is_mvd = 0;
static BITCODE_BL am_ge_flags = 0;
static BITCODE_BL am_holechart_version = 0;
static BITCODE_BL am_rfgeom_version = 0;
static BITCODE_BL am_sym_leader = 0;
static BITCODE_BL am_sym_version = 0;
static BITCODE_BL am_symstd_version = 0;
#define AM_RESET_GLOBALS \
  if (am_dwg != dwg) \
    { \
      am_dwg = dwg; \
      am_dm_schema = 122; \
      am_schema = 79; \
    } \
  am_2dnode_is_mvd = 0; \
  am_ge_flags = 0; \
  am_holechart_version = 0; \
  am_rfgeom_version = 0; \
  am_sym_leader = 0; \
  am_sym_version = 0; \
  am_symstd_version = 0; \
  (void)0

DWG_AEC_DECL (DbRef);
DWG_AEC_DECL (AcMeObjectImpl);
DWG_AEC_DECL (AcDmViewAnnotationImpl);
DWG_AEC_DECL (DbRefAcMeValArray);
DWG_AEC_DECL (AcDmCtrlineImpl);
DWG_AEC_DECL (AcAdCtrlineImpl);
DWG_AEC_DECL (AcAdBullsEyeClImpl_ObjectIdAndInt8);
DWG_AEC_DECL (AcRfGeomImpl);
DWG_AEC_DECL (AcRfInfPointImpl);
DWG_AEC_DECL (AcRfPointArcImpl_Nested2);
DWG_AEC_DECL (AcRfPointEllipseImpl_Nested2);
DWG_AEC_DECL (AcRfPointLineImpl_Nested2);
DWG_AEC_DECL (AcRfPointLnLnImpl_Nested2);
DWG_AEC_DECL (AcRfPointPolylineImpl);
DWG_AEC_DECL (AmdtRfGeomPartImpl);
DWG_AEC_DECL (AcRfGeom_Nested2);
DWG_AEC_DECL (AcRfPointArcImpl_Nested);
DWG_AEC_DECL (AcRfPointEllipseImpl_Nested);
DWG_AEC_DECL (AcRfPointLineImpl_Nested);
DWG_AEC_DECL (AcRfPointLnLnImpl_Nested);
DWG_AEC_DECL (AcRfGeom_Nested);
DWG_AEC_DECL (AcRfPointArcImpl);
DWG_AEC_DECL (AcRfPointEllipseImpl);
DWG_AEC_DECL (AcRfPointLineImpl);
DWG_AEC_DECL (AcRfPointLnLnImpl);
DWG_AEC_DECL (AcRfGeom);
DWG_AEC_DECL (AcAdBullsEyeClImpl);
DWG_AEC_DECL (AcAdLineClImpl_ObjectIdAndInt8);
DWG_AEC_DECL (AcAdLineClImpl);
DWG_AEC_DECL (AcMeDGrNodeImpl);
DWG_AEC_DECL (AcAm2dStructureNodeImpl);
DWG_AEC_DECL (DbRefAcMeValList);
DWG_AEC_DECL (AcAmGeomPath);
DWG_AEC_DECL (AcAmGeomMapper);
DWG_AEC_DECL (AcAmIdMapping);
DWG_AEC_DECL (AcAmBasicViewDefImpl);
DWG_AEC_DECL (AcAmBasicViewImpl_AcAmLabelData);
DWG_AEC_DECL (AcMeDBString);
DWG_AEC_DECL (AcAmBasicViewImpl);
DWG_AEC_DECL (DbRefAcMeValSet);
DWG_AEC_DECL (AcAmCompDefImpl);
DWG_AEC_DECL (AcAmCompDefMgrImpl);
DWG_AEC_DECL (AcAmCompEntImpl);
DWG_AEC_DECL (AcAmCompEntCloneImpl);
DWG_AEC_DECL (AcAmCompImpl);
DWG_AEC_DECL (AcAmCompViewDefImpl);
DWG_AEC_DECL (AcAmCompViewImpl);
DWG_AEC_DECL (AcAmHideSituationImpl_ResBufChain);
DWG_AEC_DECL (AcAmComplexHideSituationImpl);
DWG_AEC_DECL (AcAmContextImpl_AcAmContextData);
DWG_AEC_DECL (AcAmContextImpl);
DWG_AEC_DECL (AcAmContextMgrImpl);
DWG_AEC_DECL (AcAmContextModelerImpl);
DWG_AEC_DECL (AcAmDetailViewDefImpl);
DWG_AEC_DECL (AcAmDetailViewImpl);
DWG_AEC_DECL (AcAmFileLink2d);
DWG_AEC_DECL (AcAmGrCompDefImpl);
DWG_AEC_DECL (AcAmHideSituationImpl);
DWG_AEC_DECL (AcMeDGraphImpl);
DWG_AEC_DECL (AcAmMVDdepMgrImpl);
DWG_AEC_DECL (AcAmMapperCacheImpl);
DWG_AEC_DECL (AcAmMasterViewDefImpl_MVDInternalStruct);
DWG_AEC_DECL (AcAmMasterViewDefImpl);
DWG_AEC_DECL (AcAmOverrideFilterImpl_FilterInternalStruct);
DWG_AEC_DECL (AcAmOverrideFilterImpl);
DWG_AEC_DECL (AcAmProjectImpl);
DWG_AEC_DECL (AcAmPropertiesOverrideImpl_ObjectIdAndInt8);
DWG_AEC_DECL (AcAmPropertiesOverrideImpl);
DWG_AEC_DECL (AcAmShaftCompDefImpl);
DWG_AEC_DECL (AcAmShaftHideSituationImpl_HideSituationInternal3);
DWG_AEC_DECL (AcAmShaftHideSituationImpl);
DWG_AEC_DECL (AcAmStdpCompDefImpl_InternalStruct3);
DWG_AEC_DECL (AcAmStdpCompDefImpl);
DWG_AEC_DECL (AcAmStdpViewDefImpl);
DWG_AEC_DECL (AcAmXrefMgr2dImpl);
DWG_AEC_DECL (AcmSymbolStdImpl);
DWG_AEC_DECL (AcAmgDimStdImpl);
DWG_AEC_DECL (AcAmgFilterDatImpl);
DWG_AEC_DECL (ResBufList_Item);
DWG_AEC_DECL (ResBufList);
DWG_AEC_DECL (AcMgHc_ColumnData);
DWG_AEC_DECL (AcMgHc_QueryItem);
DWG_AEC_DECL (AcMgHc_SortOrder);
DWG_AEC_DECL (AcAmgFilteredHoleChartImpl_FilterStruct);
DWG_AEC_DECL (AcAmgFilteredHoleChartImpl);
DWG_AEC_DECL (AttachData_SurfaceExtension);
DWG_AEC_DECL (AttachData);
DWG_AEC_DECL (AcmCLeaderNode);
DWG_AEC_DECL (AcmCLeaderGeneral);
DWG_AEC_DECL (AcmCLeaderFCF);
DWG_AEC_DECL (AcmCLeaderDatumId);
DWG_AEC_DECL (AcmSymbolImpl);
DWG_AEC_DECL (AcMgHc_ColumnLayout);
DWG_AEC_DECL (AcAmgHoleChartTableImpl);
DWG_AEC_DECL (AcAmgHoleChartCompleteTableImpl);
DWG_AEC_DECL (AcAmgHoleChartPointImpl_HCPointDatum);
DWG_AEC_DECL (AcAmgHoleChartPointImpl);
DWG_AEC_DECL (AcMgHoleChartLayout);
DWG_AEC_DECL (AcMgHCLayoutOrigin);
DWG_AEC_DECL (AcAmgHoleChartOriginImpl_extData);
DWG_AEC_DECL (AcAmgHoleChartOriginImpl_HardOwnedObjects);
DWG_AEC_DECL (AcAmgHoleChartOriginImpl);
DWG_AEC_DECL (AcAmgHoleChartOverviewTableImpl);
DWG_AEC_DECL (AcMgHCLayoutStandard);
DWG_AEC_DECL (AcAmgHoleChartStdImpl_TableDisplayOptions);
DWG_AEC_DECL (AcAmgHoleChartStdImpl);
DWG_AEC_DECL (AcAmgHoleChartStdANSIImpl);
DWG_AEC_DECL (AcAmgHoleChartStdBSIImpl);
DWG_AEC_DECL (AcAmgHoleChartStdCSNImpl);
DWG_AEC_DECL (AcAmgHoleChartStdDINImpl);
DWG_AEC_DECL (AcAmgHoleChartStdGBImpl);
DWG_AEC_DECL (AcAmgHoleChartStdGOSTImpl);
DWG_AEC_DECL (AcAmgHoleChartStdISOImpl);
DWG_AEC_DECL (AcAmgHoleChartStdJISImpl);
DWG_AEC_DECL (GenLayerCfg);
DWG_AEC_DECL (LayCfgPool);
DWG_AEC_DECL (GenLayEskCfg);
DWG_AEC_DECL (EskCfgPool);
DWG_AEC_DECL (AcAmgLayStdImpl);
DWG_AEC_DECL (AcAmgTitleStdImpl_MapStrToStr);
DWG_AEC_DECL (AcAmgTitleStdImpl_Title);
DWG_AEC_DECL (AcAmgTitleStdImpl);
DWG_AEC_DECL (AcCmContextImpl);
DWG_AEC_DECL (AcDbResObjectImpl);
DWG_AEC_DECL (AcRfStateObjImpl);
DWG_AEC_DECL (AcRfLineStateImpl);
DWG_AEC_DECL (AcRfCircArcStateImpl);
DWG_AEC_DECL (AcRfEllipseStateImpl);
DWG_AEC_DECL (AcRfPolylineStateImpl);
DWG_AEC_DECL (AcRfNurbCurveStateImpl);
DWG_AEC_DECL (AcRfCompositeCurveStateImpl_Curve);
DWG_AEC_DECL (AcRfCompositeCurveStateImpl);
DWG_AEC_DECL (AcRfSurfStateImpl);
DWG_AEC_DECL (AcRfStateObj);
DWG_AEC_DECL (AcDbGeomResImpl);
DWG_AEC_DECL (AcDbCurveResImpl);
DWG_AEC_DECL (AcDbWireCurveResImpl);
DWG_AEC_DECL (AcDbCircArcResImpl);
DWG_AEC_DECL (AcDbSurfaceResImpl);
DWG_AEC_DECL (AcDbSolSurfResImpl);
DWG_AEC_DECL (AcDbCylinderResImpl);
DWG_AEC_DECL (AcDbDatTgtResImpl);
DWG_AEC_DECL (AcDbDimensionResImpl);
DWG_AEC_DECL (AcDbEllipseResImpl);
DWG_AEC_DECL (AcDbFCFResImpl);
DWG_AEC_DECL (AcDbLineResImpl);
DWG_AEC_DECL (AcDbNurbCurveResImpl);
DWG_AEC_DECL (AcDbOpPolylineResImpl);
DWG_AEC_DECL (AcDbPointResImpl);
DWG_AEC_DECL (AcDbPolylineResImpl);
DWG_AEC_DECL (AcDbSolCurveResImpl);
DWG_AEC_DECL (AcDbSolCircArcResImpl);
DWG_AEC_DECL (AcDbSolEllipEdgeResImpl);
DWG_AEC_DECL (AcDbSolLinEdgResImpl);
DWG_AEC_DECL (AcDbSolPlaneResImpl);
DWG_AEC_DECL (AcDbSolSplineEdgeResImpl);
DWG_AEC_DECL (AcDbStdPartRes_ArcImpl);
DWG_AEC_DECL (AcDbStdPartRes_LineImpl);
DWG_AEC_DECL (AcDmAxisDefImpl);
DWG_AEC_DECL (AcMeVersionImpl);
DWG_AEC_DECL (AcDmDwgViewImpl);
DWG_AEC_DECL (AcDmBaseViewImpl);
DWG_AEC_DECL (AcDmViewOrientationImpl);
DWG_AEC_DECL (AcDmBaseViewOrImpl);
DWG_AEC_DECL (AcDmBodyInstanceDataImpl);
DWG_AEC_DECL (AcDmClDfltsImpl);
DWG_AEC_DECL (AcDmDisplayAttribsImpl);
DWG_AEC_DECL (AcDmDwgDocumentImpl);
DWG_AEC_DECL (AcDmDwgMgrImpl);
DWG_AEC_DECL (AcDmDwgMgrNameImpl);
DWG_AEC_DECL (AcDmDwgViewDisplayImpl_DisplaySubStructure);
DWG_AEC_DECL (AcDmDwgViewDisplayImpl);
DWG_AEC_DECL (AcDmDwgViewDisplay);
DWG_AEC_DECL (AcDmGrefAxisDefImpl);
DWG_AEC_DECL (AcDmPlaneDefImpl);
DWG_AEC_DECL (AcDmGrefPlnDefImpl);
DWG_AEC_DECL (AcDmOrthoViewImpl);
DWG_AEC_DECL (AcDmOrthoViewOrImpl);
DWG_AEC_DECL (AcDmPartViewDataImpl);
DWG_AEC_DECL (AcDmPartViewData);
DWG_AEC_DECL (AcDmViewEntityFilterImpl);
DWG_AEC_DECL (AcDmSelectViewEntFilterImpl_ObjectIdAndInt8);
DWG_AEC_DECL (AcDmSelectViewEntFilterImpl);
DWG_AEC_DECL (AcDmSheetImpl);
DWG_AEC_DECL (AcDmViewAnnotAdapterImpl);
DWG_AEC_DECL (AcDmViewDimImpl_ObjectIdAndInt8);
DWG_AEC_DECL (AcDmViewDimImpl);
DWG_AEC_DECL (AcDmViewDimDiameterImpl);
DWG_AEC_DECL (AcDmViewDimLinearImpl);
DWG_AEC_DECL (AcDmViewDimLinear);
DWG_AEC_DECL (AcDmViewDimParMapImpl);
DWG_AEC_DECL (AcDmViewEntityImpl);
DWG_AEC_DECL (AcDmViewEdgeArcImpl);
DWG_AEC_DECL (AcDmViewEdgeCircleImpl);
DWG_AEC_DECL (OdDbEntity_Embedded);
DWG_AEC_DECL (OdDbEllipse_Embedded);
DWG_AEC_DECL (AcDmViewEdgeEllipseImpl);
DWG_AEC_DECL (OdDbLine_Embedded);
DWG_AEC_DECL (AcDmViewEdgeLineImpl);
DWG_AEC_DECL (OdDbSpline_Embedded);
DWG_AEC_DECL (AcDmViewEdgeSplineImpl);
DWG_AEC_DECL (AcDmViewGeometryImpl);
DWG_AEC_DECL (AcDmViewportImpl);
DWG_AEC_DECL (AcGrefMasterImpl);
DWG_AEC_DECL (AcGrefacadMasterImpl);
DWG_AEC_DECL (AcImStaticVarImpl);
DWG_AEC_DECL (AcImDblStaticVarImpl);
DWG_AEC_DECL (AcImIntStaticVarImpl);
DWG_AEC_DECL (AcImSysVarImpl);
DWG_AEC_DECL (AcImIntSysVarImpl);
DWG_AEC_DECL (AcImRealSysVarImpl);
DWG_AEC_DECL (AcImStaticVarManagerImpl);
DWG_AEC_DECL (AcImStrStaticVarImpl);
DWG_AEC_DECL (AcImStrSysVarImpl);
DWG_AEC_DECL (AcImSysVarManagerImpl);
DWG_AEC_DECL (CamSymUnit);
DWG_AEC_DECL (CamSymCustomUnit);
DWG_AEC_DECL (AcMgCamSymProfDataImpl);
DWG_AEC_DECL (AcMgCamSymNCDataImpl);
DWG_AEC_DECL (AcMgCamSymMatDataEImpl);
DWG_AEC_DECL (AcMgCamSymMatDataImpl);
DWG_AEC_DECL (AcMgCamSymVectorImpl);
DWG_AEC_DECL (AcMgCamSymCamDataImpl);
DWG_AEC_DECL (AcMgCamSymCircCamDataImpl);
DWG_AEC_DECL (AcMgCamSymCylinCamDataImpl);
DWG_AEC_DECL (AcMgCamSymConeCamDataImpl);
DWG_AEC_DECL (AcMgCamSymCurveSegmentImpl);
DWG_AEC_DECL (AcMgCamSymCurveImpl);
DWG_AEC_DECL (AcMgCamSymCylinCamExpShapeDataImpl);
DWG_AEC_DECL (AcMgCamSymDiagDataImpl);
DWG_AEC_DECL (AcMgCamSymFolDataImpl);
DWG_AEC_DECL (AcMgCamSymLineCamDataImpl);
DWG_AEC_DECL (CamSymUnitWithLabel);
DWG_AEC_DECL (AcMgCamSymResultsDataImpl);
DWG_AEC_DECL (AcMgCamSymSwingFolDataImpl);
DWG_AEC_DECL (AcMgCamSymTransFolDataImpl);
DWG_AEC_DECL (AcRfAssociativity);
DWG_AEC_DECL (AcRfAttGeneralMgrImpl);
DWG_AEC_DECL (AttrAttach);
DWG_AEC_DECL (AttrAttachAcMeValArray);
DWG_AEC_DECL (AcRfAttGrpManagerImpl);
DWG_AEC_DECL (AmdtReactor);
DWG_AEC_DECL (AcRfReactor);
DWG_AEC_DECL (AcRfFilterReactor);
DWG_AEC_DECL (AcRfInsAdjusterImpl);
DWG_AEC_DECL (AcRfInsAdjusterMgr);
DWG_AEC_DECL (AcRfInsReactor);
DWG_AEC_DECL (AcRfMCADAPIAttHolderImpl);
DWG_AEC_DECL (AcRfObjAttGroupMgrImpl);
DWG_AEC_DECL (AcRfVportInsAdjusterImpl);
DWG_AEC_DECL (AcmCString);
DWG_AEC_DECL (AcmCColumnDefImpl);
DWG_AEC_DECL (AcmCBalloonServiceNoBalloon);
DWG_AEC_DECL (AcmCBalloonServiceCircular2text);
DWG_AEC_DECL (AcmCBalloonServiceBlock);
DWG_AEC_DECL (AcmCBalloonStdImpl);
DWG_AEC_DECL (AcmCPartListStdImpl);
DWG_AEC_DECL (AcmBOMStdImpl);
DWG_AEC_DECL (AcmBOMStdANSIImpl);
DWG_AEC_DECL (AcmBOMStdBSIImpl);
DWG_AEC_DECL (AcmBOMStdISOImpl);
DWG_AEC_DECL (AcmBOMStdCSNImpl);
DWG_AEC_DECL (AcmBOMStdDINImpl);
DWG_AEC_DECL (AcmBOMStdGBImpl);
DWG_AEC_DECL (AcmCPartListStdGOSTImpl);
DWG_AEC_DECL (AcmBOMStdGOSTImpl);
DWG_AEC_DECL (AcmBOMStdJISImpl);
DWG_AEC_DECL (AcmCBalloonImp);
DWG_AEC_DECL (AcmBalloonImpl);
DWG_AEC_DECL (OdDbDictionary);
DWG_AEC_DECL (AcmBomImpl);
DWG_AEC_DECL (AcmBom);
DWG_AEC_DECL (AcmBomRowImpl_AcmCBalloonAssocItem);
DWG_AEC_DECL (AcmBomRowImpl_AcmCPartAssocItem);
DWG_AEC_DECL (AcmBomRowImpl);
DWG_AEC_DECL (AcmBomRowStructImpl);
DWG_AEC_DECL (AcmCBtrPathArray);
DWG_AEC_DECL (AcmCBtrPathArray_Old);
DWG_AEC_DECL (AcmCFCFImp);
DWG_AEC_DECL (AcmCIdImp);
DWG_AEC_DECL (AcmCPartListImp_PartListImpStruct);
DWG_AEC_DECL (AcmPartListGroupObjectImpl);
DWG_AEC_DECL (AcmCPartListImp);
DWG_AEC_DECL (AcmCSubJointImp);
DWG_AEC_DECL (AcmCWeldImpl);
DWG_AEC_DECL (AcmCSubWeldingImp);
DWG_AEC_DECL (AcmCSurfTextImp);
DWG_AEC_DECL (AcmCSurfaceExtensionLine);
DWG_AEC_DECL (AcmCTaperImp);
DWG_AEC_DECL (AcmCTargetImp);
DWG_AEC_DECL (AcmCTargetBalloonImp);
DWG_AEC_DECL (AcmCTargetCircularAreaImp);
DWG_AEC_DECL (AcmCTargetLineImp);
DWG_AEC_DECL (AcmCTargetPointImp);
DWG_AEC_DECL (AcmCTargetRectangularAreaImp);
DWG_AEC_DECL (AcmDataDictionaryImpl);
DWG_AEC_DECL (AcmDataDictionary);
DWG_AEC_DECL (AcmDataEntryImpl_AcmCAttribute);
DWG_AEC_DECL (AcmDataEntryImpl);
DWG_AEC_DECL (AcmDataEntryBlockImpl);
DWG_AEC_DECL (AcmDataEntryPartImpl);
DWG_AEC_DECL (AcmSymbolImpl_ExtensionLines);
DWG_AEC_DECL (AcmIdImpl);
DWG_AEC_DECL (AcmDatumIdImpl);
DWG_AEC_DECL (AcmDatumId);
DWG_AEC_DECL (AcmDatumStdImpl);
DWG_AEC_DECL (AcmDatumStdANSIImpl);
DWG_AEC_DECL (AcmDatumStdBSIImpl);
DWG_AEC_DECL (AcmDatumStdBSI2013Impl);
DWG_AEC_DECL (AcmDatumStdISOImpl);
DWG_AEC_DECL (AcmDatumStdCSNImpl);
DWG_AEC_DECL (AcmDatumStdCSN2013Impl);
DWG_AEC_DECL (AcmDatumStdDINImpl);
DWG_AEC_DECL (AcmDatumStdDIN2008Impl);
DWG_AEC_DECL (AcmDatumStdGBImpl);
DWG_AEC_DECL (AcmDatumStdGOSTImpl);
DWG_AEC_DECL (AcmDatumStdISO2012Impl);
DWG_AEC_DECL (AcmDatumStdJISImpl);
DWG_AEC_DECL (AcmDatumTargetImpl);
DWG_AEC_DECL (AcmDimBreakPersReactorImpl_ThreePointStruct);
DWG_AEC_DECL (AcmDimBreakPersReactorImpl);
DWG_AEC_DECL (AcmFCFImpl);
DWG_AEC_DECL (AcmFCF);
DWG_AEC_DECL (AcmFCFStdImpl);
DWG_AEC_DECL (AcmFCFStdANSIImpl);
DWG_AEC_DECL (AcmFCFStdANSI82Impl);
DWG_AEC_DECL (AcmFCFStdBSIImpl);
DWG_AEC_DECL (AcmFCFStdBSI2013Impl);
DWG_AEC_DECL (AcmFCFStdISOImpl);
DWG_AEC_DECL (AcmFCFStdCSNImpl);
DWG_AEC_DECL (AcmFCFStdCSN2013Impl);
DWG_AEC_DECL (AcmFCFStdDINImpl);
DWG_AEC_DECL (AcmFCFStdDIN2008Impl);
DWG_AEC_DECL (AcmFCFStdISO2004Impl);
DWG_AEC_DECL (AcmFCFStdGB2008Impl);
DWG_AEC_DECL (AcmFCFStdGBImpl);
DWG_AEC_DECL (AcmFCFStdGOSTImpl);
DWG_AEC_DECL (AcmFCFStdISO2012Impl);
DWG_AEC_DECL (AcmFCFStdJISImpl);
DWG_AEC_DECL (AcmFCFStdJIS98Impl);
DWG_AEC_DECL (AcmFeatIdImpl);
DWG_AEC_DECL (AcmIdStdImpl);
DWG_AEC_DECL (AcmIdStdANSIImpl);
DWG_AEC_DECL (AcmIdStdANSI82Impl);
DWG_AEC_DECL (AcmIdStdBSIImpl);
DWG_AEC_DECL (AcmIdStdBSI2013Impl);
DWG_AEC_DECL (AcmIdStdISOImpl);
DWG_AEC_DECL (AcmIdStdCSNImpl);
DWG_AEC_DECL (AcmIdStdCSN2013Impl);
DWG_AEC_DECL (AcmIdStdDINImpl);
DWG_AEC_DECL (AcmIdStdDIN2008Impl);
DWG_AEC_DECL (AcmIdStdDIN2012Impl);
DWG_AEC_DECL (AcmIdStdISO2004Impl);
DWG_AEC_DECL (AcmIdStdGB2008Impl);
DWG_AEC_DECL (AcmIdStdGBImpl);
DWG_AEC_DECL (AcmIdStdGOSTImpl);
DWG_AEC_DECL (AcmIdStdISO2012Impl);
DWG_AEC_DECL (AcmIdStdJISImpl);
DWG_AEC_DECL (AcmIdStdJIS1998Impl);
DWG_AEC_DECL (AcmJointImpl);
DWG_AEC_DECL (AcmJointStdImpl);
DWG_AEC_DECL (AcmJointStdGOSTImpl);
DWG_AEC_DECL (AcmMarkStampStdImpl_Requirement);
DWG_AEC_DECL (AcmMarkStampStdImpl);
DWG_AEC_DECL (AcmMarkStampStdGOSTImpl);
DWG_AEC_DECL (AcmPPTemplateMgrImpl);
DWG_AEC_DECL (AcmPPViewDataFilerImpl);
DWG_AEC_DECL (AcmParamPropMgrImpl);
DWG_AEC_DECL (AcmPartListImpl);
DWG_AEC_DECL (AcmPartRefImpl);
DWG_AEC_DECL (AcmStandardImpl_AcmStandardElement);
DWG_AEC_DECL (AcmStandardImpl);
DWG_AEC_DECL (AcmStandardANSIImpl);
DWG_AEC_DECL (AcmStandardBSIImpl);
DWG_AEC_DECL (AcmStandardISOImpl);
DWG_AEC_DECL (AcmStandardCSNImpl);
DWG_AEC_DECL (AcmStandardDINImpl);
DWG_AEC_DECL (AcmStandardGBImpl);
DWG_AEC_DECL (AcmStandardGOSTImpl);
DWG_AEC_DECL (AcmStandardJISImpl);
DWG_AEC_DECL (AcmSurfTextStdImpl);
DWG_AEC_DECL (AcmSurfTextStdANSIImpl);
DWG_AEC_DECL (AcmSurfTextStdBSIImpl);
DWG_AEC_DECL (AcmSurfTextStdBSI2002Impl);
DWG_AEC_DECL (AcmSurfTextStdISOImpl);
DWG_AEC_DECL (AcmSurfTextStdCSNImpl);
DWG_AEC_DECL (AcmSurfTextStdDINImpl);
DWG_AEC_DECL (AcmSurfTextStdDIN2002Impl);
DWG_AEC_DECL (AcmSurfTextStdISO2002Impl);
DWG_AEC_DECL (AcmSurfTextStdGB2006Impl);
DWG_AEC_DECL (AcmSurfTextStdGBImpl);
DWG_AEC_DECL (AcmSurfTextStdGOSTImpl);
DWG_AEC_DECL (AcmSurfTextStdGOST2002Impl);
DWG_AEC_DECL (AcmSurfTextStdJISImpl);
DWG_AEC_DECL (AcmSurfTextStdJIS2003Impl);
DWG_AEC_DECL (AcmSurfaceTextureImpl);
DWG_AEC_DECL (AcmTaperImpl);
DWG_AEC_DECL (AcmTaperStdImpl);
DWG_AEC_DECL (AcmTaperStdANSIImpl);
DWG_AEC_DECL (AcmTaperStdISOImpl);
DWG_AEC_DECL (AcmTaperStdBSIImpl);
DWG_AEC_DECL (AcmTaperStdCSNImpl);
DWG_AEC_DECL (AcmTaperStdDINImpl);
DWG_AEC_DECL (AcmTaperStdGBImpl);
DWG_AEC_DECL (AcmTaperStdGOSTImpl);
DWG_AEC_DECL (AcmTaperStdJISImpl);
DWG_AEC_DECL (AcmWeldingImpl);
DWG_AEC_DECL (AcmWeldingStdImpl);
DWG_AEC_DECL (AcmWeldingStdANSIImpl);
DWG_AEC_DECL (AcmWeldingStdISOImpl);
DWG_AEC_DECL (AcmWeldingStdBSIImpl);
DWG_AEC_DECL (AcmWeldingStdCSNImpl);
DWG_AEC_DECL (AcmWeldingStdISO2013Impl);
DWG_AEC_DECL (AcmWeldingStdDIN2014Impl);
DWG_AEC_DECL (AcmWeldingStdDINImpl);
DWG_AEC_DECL (AcmWeldingStdGBImpl);
DWG_AEC_DECL (AcmWeldingStdGOSTImpl);
DWG_AEC_DECL (AcmWeldingStdISO2019Impl);
DWG_AEC_DECL (AcmWeldingStdJISImpl);
DWG_AEC_DECL (AcmWeldingStdJIS2016Impl);
DWG_AEC_DECL (AmdtAcmWblockBomEntityImpl);
DWG_AEC_DECL (AmdtAnViewStdImpl);
DWG_AEC_DECL (AmdtAnViewStdANSIImpl);
DWG_AEC_DECL (AmdtAnViewStdBSIImpl);
DWG_AEC_DECL (AmdtAnViewStdCSNImpl);
DWG_AEC_DECL (AmdtAnViewStdDINImpl);
DWG_AEC_DECL (AmdtAnViewStdGBImpl);
DWG_AEC_DECL (AmdtAnViewStdISOImpl);
DWG_AEC_DECL (AmdtAnViewStdJISImpl);
DWG_AEC_DECL (AmdtCAnnotationLabelImp);
DWG_AEC_DECL (AmdtAnnotationLabelImpl);
DWG_AEC_DECL (AmdtCEdgeImp);
DWG_AEC_DECL (OdDbMText_Embedded);
DWG_AEC_DECL (AmdtCNoteImp);
DWG_AEC_DECL (AmdtCenterLineStdImpl);
DWG_AEC_DECL (AmdtCenterLineStdANSIImpl);
DWG_AEC_DECL (AmdtCenterLineStdBSIImpl);
DWG_AEC_DECL (AmdtCenterLineStdCSNImpl);
DWG_AEC_DECL (AmdtCenterLineStdDINImpl);
DWG_AEC_DECL (AmdtCenterLineStdGBImpl);
DWG_AEC_DECL (AmdtCenterLineStdISOImpl);
DWG_AEC_DECL (AmdtCenterLineStdJISImpl);
DWG_AEC_DECL (OdDbCircle_Embedded);
DWG_AEC_DECL (AmdtDetailSymCImp);
DWG_AEC_DECL (AmdtDetailSymImpl);
DWG_AEC_DECL (AmdtDetailSymLabelImpl);
DWG_AEC_DECL (AmdtDetailSymStdLegacyImp);
DWG_AEC_DECL (AmdtDetailSymStdImpl);
DWG_AEC_DECL (AmdtDetailSymStdANSIImpl);
DWG_AEC_DECL (AmdtDetailSymStdBSIImpl);
DWG_AEC_DECL (AmdtDetailSymStdCSNImpl);
DWG_AEC_DECL (AmdtDetailSymStdCustomImpl);
DWG_AEC_DECL (AmdtDetailSymStdDINImpl);
DWG_AEC_DECL (AmdtDetailSymStdGBImpl);
DWG_AEC_DECL (AmdtDetailSymStdGOSTImpl);
DWG_AEC_DECL (AmdtDetailSymStdISOImpl);
DWG_AEC_DECL (AmdtDetailSymStdJISImpl);
DWG_AEC_DECL (AmdtEdgeImpl);
DWG_AEC_DECL (AmdtSymbolLibObjectImpl);
DWG_AEC_DECL (AmdtEdgeLibObjectImpl);
DWG_AEC_DECL (AmdtSymbolLibraryImpl);
DWG_AEC_DECL (AmdtSymbolLibrary);
DWG_AEC_DECL (AmdtEdgeLibrary);
DWG_AEC_DECL (AmdtEdgeStdImpl);
DWG_AEC_DECL (AmdtEdgeStdISOImpl);
DWG_AEC_DECL (AmdtEdgeStdISO13715Impl);
DWG_AEC_DECL (AmdtEdgeStdDIN13715Impl);
DWG_AEC_DECL (AmdtEdgeStdDINImpl);
DWG_AEC_DECL (AmdtEdgeStdGBImpl);
DWG_AEC_DECL (AmdtEdgeStdGOST13715Impl);
DWG_AEC_DECL (AmdtEdgeStdGOSTImpl);
DWG_AEC_DECL (AmdtEdgeStdJISImpl);
DWG_AEC_DECL (AmdtFCFLibObjectImpl);
DWG_AEC_DECL (AmdtFCFLibrary);
DWG_AEC_DECL (AmdtFormulaUpdateDispatcherImpl_Group);
DWG_AEC_DECL (AmdtFormulaUpdateDispatcherImpl);
DWG_AEC_DECL (AmdtInternalReactor);
DWG_AEC_DECL (AmdtItemFilterImpl);
DWG_AEC_DECL (AmdtItemFilterBalloonedOnlyImpl);
DWG_AEC_DECL (AmdtItemFilterCustomImpl);
DWG_AEC_DECL (AmdtItemFilterPartsImpl);
DWG_AEC_DECL (AmdtItemFilterRangeImpl);
DWG_AEC_DECL (AmdtItemFilterSheetImpl);
DWG_AEC_DECL (AmdtItemFilterStdPartsImpl);
DWG_AEC_DECL (AmdtItemFilterViewImpl);
DWG_AEC_DECL (AmdtJointLibObjectImpl);
DWG_AEC_DECL (AmdtJointLibrary);
DWG_AEC_DECL (AmiAttributeImpl);
DWG_AEC_DECL (AmdtNamedAttributeImpl);
DWG_AEC_DECL (AmdtNoteImpl);
DWG_AEC_DECL (AmdtNoteTemplateType);
DWG_AEC_DECL (AmdtNoteStdImpl_NoteGroup);
DWG_AEC_DECL (AmdtNoteStdImpl_NoteCategory);
DWG_AEC_DECL (AmdtNoteStdImpl);
DWG_AEC_DECL (AmdtNoteStdANSIImpl);
DWG_AEC_DECL (AmdtNoteStdBSIImpl);
DWG_AEC_DECL (AmdtNoteStdCSNImpl);
DWG_AEC_DECL (AmdtNoteStdDINImpl);
DWG_AEC_DECL (AmdtNoteStdGBImpl);
DWG_AEC_DECL (AmdtNoteStdGOSTImpl);
DWG_AEC_DECL (AmdtNoteStdISOImpl);
DWG_AEC_DECL (AmdtNoteStdJISImpl);
DWG_AEC_DECL (AmdtNoteTemplateDBImpl);
DWG_AEC_DECL (AmdtPartListGroupItemImpl);
DWG_AEC_DECL (AmdtSectionSymCImp);
DWG_AEC_DECL (AmdtSectionSymImpl);
DWG_AEC_DECL (AmdtSectionSymLabelImpl);
DWG_AEC_DECL (AmdtSectionSymStdLegacyImp);
DWG_AEC_DECL (AmdtSectionSymStdImpl);
DWG_AEC_DECL (AmdtSectionSymStdANSIImpl);
DWG_AEC_DECL (AmdtSectionSymStdISOImpl);
DWG_AEC_DECL (AmdtSectionSymStdISO2001Impl);
DWG_AEC_DECL (AmdtSectionSymStdBSI2001Impl);
DWG_AEC_DECL (AmdtSectionSymStdBSIImpl);
DWG_AEC_DECL (AmdtSectionSymStdCSN2002Impl);
DWG_AEC_DECL (AmdtSectionSymStdCSNImpl);
DWG_AEC_DECL (AmdtSectionSymStdCustomImpl);
DWG_AEC_DECL (AmdtSectionSymStdDINImpl);
DWG_AEC_DECL (AmdtSectionSymStdGBImpl);
DWG_AEC_DECL (AmdtSectionSymStdGB1998Impl);
DWG_AEC_DECL (AmdtSectionSymStdGOSTImpl);
DWG_AEC_DECL (AmdtSectionSymStdJISImpl);
DWG_AEC_DECL (AmdtSurfProcessImpl_StringAndInt16);
DWG_AEC_DECL (AmdtSurfProcessImpl);
DWG_AEC_DECL (AmdtSurfTextLibObjectImpl);
DWG_AEC_DECL (AmdtSurfTextLibrary);
DWG_AEC_DECL (AmdtSystemAttributeImpl);
DWG_AEC_DECL (AmdtThreadLineStdImpl);
DWG_AEC_DECL (AmdtThreadLineStdANSIImpl);
DWG_AEC_DECL (AmdtThreadLineStdBSIImpl);
DWG_AEC_DECL (AmdtThreadLineStdCSNImpl);
DWG_AEC_DECL (AmdtThreadLineStdDINImpl);
DWG_AEC_DECL (AmdtThreadLineStdGBImpl);
DWG_AEC_DECL (AmdtThreadLineStdISOImpl);
DWG_AEC_DECL (AmdtThreadLineStdJISImpl);
DWG_AEC_DECL (AmdtWeldingLibObjectImpl);
DWG_AEC_DECL (AmdtWeldingLibrary);
DWG_AEC_DECL (AmgBhBgSubEntSeg);
DWG_AEC_DECL (AmgBhBgSubEnt);
DWG_AEC_DECL (AmgBhBgEntityImpl);
DWG_AEC_DECL (AmgBhBgEntity);
DWG_AEC_DECL (AmgBhHardwareImpl);
DWG_AEC_DECL (AmgBhHardware);
DWG_AEC_DECL (AmgCalcSymbolImpl);
DWG_AEC_DECL (AmgCamSymBaseImpl);
DWG_AEC_DECL (GeDwgTranslateString);
DWG_AEC_DECL (AmgCamSymDiagramImpl);
DWG_AEC_DECL (AmgCamSymFlatCamImpl);
DWG_AEC_DECL (AmgCamSymFollowerImpl);
DWG_AEC_DECL (AmgCamSymTableImpl);
DWG_AEC_DECL (GeVariant);
DWG_AEC_DECL (AmgNewParListFiler);
DWG_AEC_DECL (GenLayCfg);
DWG_AEC_DECL (AmgObjPropCfgImpl);
DWG_AEC_DECL (AmgSettingsObjImpl);
DWG_AEC_DECL (GeObject);
DWG_AEC_DECL (GeHnd);
DWG_AEC_DECL (GeDict);
DWG_AEC_DECL (GeDbEntity);
DWG_AEC_DECL (GeDbPoint);
DWG_AEC_DECL (GeDbCurve);
DWG_AEC_DECL (GeDbLine);
DWG_AEC_DECL (GeDbXLine);
DWG_AEC_DECL (GeDbCircle);
DWG_AEC_DECL (GeDbArc);
DWG_AEC_DECL (GeDbEllipse);
DWG_AEC_DECL (GeDbEllArc);
DWG_AEC_DECL (GeDbPolyline);
DWG_AEC_DECL (GePlane);
DWG_AEC_DECL (GeDbSpline);
DWG_AEC_DECL (GeDbLoop_Curve);
DWG_AEC_DECL (GeDbLoop);
DWG_AEC_DECL (GeDbRegion_LoopData);
DWG_AEC_DECL (GeDbRegion);
DWG_AEC_DECL (GeDbCenterline);
DWG_AEC_DECL (GeDbDimension);
DWG_AEC_DECL (GeDbRotatedDim);
DWG_AEC_DECL (GeDbAlignedDim);
DWG_AEC_DECL (GeDbEntity_Any);
DWG_AEC_DECL (GeCoSystem);
DWG_AEC_DECL (AmgStdPartImpl);
DWG_AEC_DECL (AmgStdPart);
DWG_AEC_DECL (AmiMasterImpl);
DWG_AEC_DECL (MApiAmModuleImpl);
DWG_AEC_DECL (StructBtnStateImpl);

/* The AM module has no DXF filer: ODA writes only the common object or
   entity data, without any subclass marker. */
#ifdef IS_DXF
#  define AM_SUBCLASS(text)
#else
#  define AM_SUBCLASS(text) SUBCLASS (text)
#endif

#include "am.spec"

#ifdef AM_PLUGIN

/* The entries of the am plugin, one per action: dwg_decode_AM,
   dwg_encode_AM, ... They dispatch by the type of the object. */
#  undef DWG_ENTITY
#  undef DWG_OBJECT
#  define DWG_ENTITY(token)                                                   \
    case DWG_TYPE_##token:                                                    \
      return DWG_FUNC_N (ACTION, token) (dat, obj);
#  define DWG_OBJECT(token) DWG_ENTITY (token)

EXPORT int DWG_FUNC_N (ACTION, AM) (Bit_Chain *restrict dat,
                                    Dwg_Object *restrict obj);
EXPORT int
DWG_FUNC_N (ACTION, AM) (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
#  ifdef IS_FREE
  /* the versions of the dwg, for the common data */
  pdat = *dat;
#  endif
  switch (obj->fixedtype)
    {
#  include "am.inc"
    default:
      break;
    }
  return DWG_ERR_UNHANDLEDCLASS;
}

#  ifdef IS_FREE
#    undef DWG_ENTITY
#    define DWG_ENTITY(token)                                                 \
      case DWG_TYPE_##token:                                                  \
        return DWG_PRIVATE_N (ACTION, token) (dat, dat, dat, obj);

/* Frees only the fields, not the object */
EXPORT int DWG_PRIVATE_N (ACTION, AM) (Bit_Chain *restrict dat,
                                       Dwg_Object *restrict obj);
EXPORT int
DWG_PRIVATE_N (ACTION, AM) (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
  pdat = *dat;
  switch (obj->fixedtype)
    {
#    include "am.inc"
    default:
      break;
    }
  return DWG_ERR_UNHANDLEDCLASS;
}
#  endif

#  ifdef IS_DECODER
/* The plugin must be of the same libredwg */
EXPORT unsigned long dwg_abi_AM (void);
EXPORT unsigned long
dwg_abi_AM (void)
{
  return DWG_PLUGIN_ABI;
}
#  endif

#endif /* AM_PLUGIN */
// clang-format on
