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
 * aecc.c: the AECC classes, Civil 3D.
 * The structs are in dwg-aecc.h, the specification in aecc.spec.
 *
 * reverse engineered by Reini Urban, with the help of ghidra and Fable 5
 *
 * This has the macros for aecc.spec, for all actions, and is included as
 * dwg2.spec by decode2.c, encode2.c, free.c, print.c, out_json.c,
 * out_dxf.c and out_dxfb.c, after aec.c. With a shared libredwg these
 * sources are also compiled with AECC_PLUGIN, to the aecc plugin: the
 * shared library libredwg-aecc, which libredwg loads with the first AECC
 * object, see plugin.c. The static libredwg has the AECC classes built in,
 * via dwg2.spec.
 */

// clang-format off

/* The AECC classes extend the AEC classes. So the aecc plugin has the AEC
   classes too, but not the AEC objects. */
#ifdef AECC_PLUGIN
#  define AEC_WITH_AECC
#  define AEC_NO_OBJECTS
#  include "aec.c"
#endif

/* Start of the AECC classes */
/*==========================================================================*/
/* The macros of aec.c are used too. */

/* the last read Civil 3D version, as AECDbDwgFiler::version(). The class
   versions of embedded AEC classes do not change it, only aec_version. */
static BITCODE_BS aecc_version = 0;
#define AECC_MAX_VERSION 0x4be

/* The Civil 3D version of a class level */
#ifdef IS_DECODER
#  define AECC_VERSION(cls, minver)                                           \
    FIELD_BS (c3d_version, 170);                                              \
    aec_version = aecc_version = _obj->c3d_version;                           \
    if (_obj->c3d_version < minver || _obj->c3d_version > AECC_MAX_VERSION)   \
      {                                                                       \
        LOG_WARN ("Unsupported AECC class " #cls " version %u",               \
                  (unsigned)_obj->c3d_version);                               \
        return error | DWG_ERR_UNHANDLEDCLASS;                                \
      }
#else
#  define AECC_VERSION(cls, minver)                                           \
    FIELD_BS (c3d_version, 170);                                              \
    aec_version = aecc_version = _obj->c3d_version
#endif

/* the class chain of the object itself */
#define AECC_TOP(type)                                                        \
  AECC_RESET_GLOBALS;                                                         \
  AEC_TOP (type)
/* End of the AECC classes */

/* The properties of the object, which later class levels depend on */
static BITCODE_B aecc_corridor_guids = 0;
static BITCODE_B aecc_reference = 0;
static BITCODE_B aecc_shortcut = 0;
static BITCODE_B aecc_static = 0;
static BITCODE_B aecc_superimposed = 0;
#define AECC_RESET_GLOBALS \
  aecc_corridor_guids = 0; \
  aecc_reference = 0; \
  aecc_shortcut = 0; \
  aecc_static = 0; \
  aecc_superimposed = 0; \
  aecc_version = 0

DWG_AEC_DECL (AECCAlignmentCurveGeometry);
DWG_AEC_DECL (AECCAlignmentCurveStationData);
DWG_AEC_DECL (AECCAlignmentSEParameter);
DWG_AEC_DECL (AECCAlignmentCantCriticalStation);
DWG_AEC_DECL (AECCAlignmentCrossSlope);
DWG_AEC_DECL (AECCAlignmentCurve);
DWG_AEC_DECL (AECCExpressionData);
DWG_AEC_DECL (AECCAlignmentSECriteriaProps);
DWG_AEC_DECL (AECCAlignmentCurveDetails_UnknownSECriteriaData);
DWG_AEC_DECL (AECCAlignmentCurveDetails_SuperelevationCriteriaInfo);
DWG_AEC_DECL (AECCAlignmentCurveDetails);
DWG_AEC_DECL (AECCAlignmentSEData);
DWG_AEC_DECL (AECCAlignmentSECriticalStation);
DWG_AEC_DECL (AECCAlignmentCurveData);
DWG_AEC_DECL (AECCAlignmentCurveData_Cant);
DWG_AEC_DECL (AECCSmartString);
DWG_AEC_DECL (AECCBinaryDataString);
DWG_AEC_DECL (AECCSmartReference);
DWG_AEC_DECL (AECCVariantExpression);
DWG_AEC_DECL (AECCVariant2);
DWG_AEC_DECL (AECCVariant1);
DWG_AEC_DECL (AECCVariant);
DWG_AEC_DECL (AECCVariantArray);
DWG_AEC_DECL (AECCBaseLabelTraits);
DWG_AEC_DECL (AECCAlignmentLabelOffset);
DWG_AEC_DECL (AECCAlignmentLabelOffsetInt);
DWG_AEC_DECL (AECCAlignmentLabelItem);
DWG_AEC_DECL (AECCAlignmentLabelData);
DWG_AEC_DECL (AECCAlignmentSegmentLabelData);
DWG_AEC_DECL (AECCAlignmentSegmentLabel);
DWG_AEC_DECL (AECCAlignmentCurveLabel);
DWG_AEC_DECL (AECCAlignmentDesignSpeed);
DWG_AEC_DECL (AECCAlignmentMajorStationLabel);
DWG_AEC_DECL (AECCAlignmentDesignSpeedLabel);
DWG_AEC_DECL (AECCAlignmentEntity);
DWG_AEC_DECL (AECCAlignmentEntityIndex);
DWG_AEC_DECL (AECCAlignmentGeometryPointLabel);
DWG_AEC_DECL (AECCAlignmentLineLabel);
DWG_AEC_DECL (AECCAlignmentMaskingRegion_UnkData02);
DWG_AEC_DECL (AECCAlignmentMaskingRegion);
DWG_AEC_DECL (AECCAlignmentMinorStationLabel);
DWG_AEC_DECL (AECCAlignmentSELane);
DWG_AEC_DECL (AECCAlignmentSELimits);
DWG_AEC_DECL (AECCAlignmentSpiralLabel);
DWG_AEC_DECL (AECCAlignmentStationEquationLabel);
DWG_AEC_DECL (AECCAlignmentStationEquations);
DWG_AEC_DECL (AECCAlignmentSuperElevation);
DWG_AEC_DECL (AECCAlignmentTangentIntersectionLabel);
DWG_AEC_DECL (AECCAlignmentUnkSubObj);
DWG_AEC_DECL (AECCAlignmentUnkSubObj2);
DWG_AEC_DECL (AECCAlignmentUnkSubObj3);
DWG_AEC_DECL (AECCAlignmentUnkSubObj4);
DWG_AEC_DECL (AECCAlignmentUnkSubObj5);
DWG_AEC_DECL (AECCDbObjectIdNotificationData);
DWG_AEC_DECL (AECCAssemblyGroupEntry);
DWG_AEC_DECL (AECCAssemblyGroup);
DWG_AEC_DECL (AECCAssemblyOffsetNode);
DWG_AEC_DECL (AECCVAEntityImp);
DWG_AEC_DECL (AECCVACurveImp);
DWG_AEC_DECL (AECCBFParabolaImp);
DWG_AEC_DECL (AECCBFParabola);
DWG_AEC_DECL (AECCBFVAlignFixedParabolaImp);
DWG_AEC_DECL (AECCBFVAlignFixedParabola);
DWG_AEC_DECL (AECCBFVAlignFloatParabolaImp);
DWG_AEC_DECL (AECCBFVAlignFloatParabola);
DWG_AEC_DECL (AECCBinaryData);
DWG_AEC_DECL (AECCProjectionInfo);
DWG_AEC_DECL (AECCBridgeProjectionInfo);
DWG_AEC_DECL (AECCCornerRadiusAlignmentData);
DWG_AEC_DECL (AECCSubassemblyEnt);
DWG_AEC_DECL (AECCSubassemblyPoint);
DWG_AEC_DECL (AECCSubassemblyLink);
DWG_AEC_DECL (AECCSubassemblyShape);
DWG_AEC_DECL (AECCScriptProperty);
DWG_AEC_DECL (AECCScriptPropertyGroup);
DWG_AEC_DECL (AECCSubassemblyData);
DWG_AEC_DECL (AECCCorridorItem_AngularCorrection);
DWG_AEC_DECL (AECCCorridorItem);
DWG_AEC_DECL (AECCCorridorStation);
DWG_AEC_DECL (AECCCorridorOffsetData);
DWG_AEC_DECL (AECCCorridorRegion);
DWG_AEC_DECL (AECCCorridorFeatureItem);
DWG_AEC_DECL (AECCCorridorFeatureCollection);
DWG_AEC_DECL (AECCCorridorBaseline);
DWG_AEC_DECL (AECCCorridorFeatureStyle);
DWG_AEC_DECL (AECCCorridorPart);
DWG_AEC_DECL (AECCCorridorSlopePattern_FeatureLineInfo);
DWG_AEC_DECL (AECCCorridorSlopePattern);
DWG_AEC_DECL (AECCDbTreeNode);
DWG_AEC_DECL (AECCDbXTreeNode);
DWG_AEC_DECL (AECCDbStyle);
DWG_AEC_DECL (AECCDbAlignStnLabelsDlgTemplate);
DWG_AEC_DECL (AECCDbEntity);
DWG_AEC_DECL (AECCDbFeature);
DWG_AEC_DECL (AECCDbAlignment);
DWG_AEC_DECL (AECCDbLabeling);
DWG_AEC_DECL (AECCDbAutoFeatureLabeling);
DWG_AEC_DECL (AECCDbAlignmentLabeling);
DWG_AEC_DECL (AECCDbAlignmentCantLabeling);
DWG_AEC_DECL (AECCDbLabel);
DWG_AEC_DECL (AECCDbFeatureLabel);
DWG_AEC_DECL (AECCDbAlignmentCurveLabel);
DWG_AEC_DECL (AECCDbAlignmentDesignCheckSet);
DWG_AEC_DECL (AECCDbAlignmentDesignSpeedLabeling);
DWG_AEC_DECL (AECCDbAlignmentGeomPointLabeling);
DWG_AEC_DECL (AECCDbAlignmentIndexedPILabel);
DWG_AEC_DECL (AECCDbAlignmentStationLabeling);
DWG_AEC_DECL (AECCDbAlignmentMinorStationLabeling);
DWG_AEC_DECL (AECCDbAlignmentPILabel);
DWG_AEC_DECL (AECCDbAlignmentPILabeling);
DWG_AEC_DECL (AECCDbAlignmentParcelNode);
DWG_AEC_DECL (AECCDbAlignmentSpiralLabel);
DWG_AEC_DECL (AECCDbAlignmentStaEquLabeling);
DWG_AEC_DECL (AECCDbAlignmentStyle);
DWG_AEC_DECL (AECCDbAlignmentSuperelevationLabeling);
DWG_AEC_DECL (AECCDbScheduleTable);
DWG_AEC_DECL (AECCDbAlignmentTable);
DWG_AEC_DECL (AECCDbAlignmentTangentLabel);
DWG_AEC_DECL (AECCDbAlignmentVAGeomPointLabeling);
DWG_AEC_DECL (AECCDbAnnotation);
DWG_AEC_DECL (AECCDbGeo_aec);
DWG_AEC_DECL (AECCDbGeo);
DWG_AEC_DECL (AECCDbPressurePart);
DWG_AEC_DECL (AECCDbAppurtenance);
DWG_AEC_DECL (AECCDbPressurePartLabel);
DWG_AEC_DECL (AECCDbAppurtenanceLabel);
DWG_AEC_DECL (AECCDbPressurePartProfileLabel);
DWG_AEC_DECL (AECCDbAppurtenanceProfileLabel);
DWG_AEC_DECL (AECCDbAppurtenanceStyle);
DWG_AEC_DECL (AECCDbAssembly);
DWG_AEC_DECL (AECCDbAssemblyStyle);
DWG_AEC_DECL (AECCDbFeatureLine);
DWG_AEC_DECL (AECCDbAutoCorridorFeatureLine);
DWG_AEC_DECL (AECCDbAutoFeatureLine);
DWG_AEC_DECL (AECCDbBandStyleSetData);
DWG_AEC_DECL (AECCDbBuildingElementCol);
DWG_AEC_DECL (AECCDbBuildingSite);
DWG_AEC_DECL (AECCDbBuildingSiteStyle);
DWG_AEC_DECL (AECCDbCFDBBoundedVolume);
DWG_AEC_DECL (AECCDbCFDBData);
DWG_AEC_DECL (AECCDbCFDBVolumeSet);
DWG_AEC_DECL (AECCDbCFDBVolumeSurface);
DWG_AEC_DECL (AECCDbCSVGrid);
DWG_AEC_DECL (AECCDbViewportConfig);
DWG_AEC_DECL (AECCDbCSVViewportConfig);
DWG_AEC_DECL (AECCDbProfileBandLabeling);
DWG_AEC_DECL (AECCDbCantBandLabeling);
DWG_AEC_DECL (AECCDbCantDiagram);
DWG_AEC_DECL (AECCDbCatchmentArea);
DWG_AEC_DECL (AECCDbCatchmentAreaGroup);
DWG_AEC_DECL (AECCDbCatchmentAreaGroups);
DWG_AEC_DECL (AECCDbCatchmentAreaLabel);
DWG_AEC_DECL (AECCDbCatchmentAreaStyle);
DWG_AEC_DECL (AECCDbCivilViewportConfig);
DWG_AEC_DECL (AECCDbClassFolderNode);
DWG_AEC_DECL (AECCDbClassNode);
DWG_AEC_DECL (AECCDbCogoBandLabeling);
DWG_AEC_DECL (AECCDbCogoPoint);
DWG_AEC_DECL (AECCDbCorridor);
DWG_AEC_DECL (AECCDbCorridorStyle);
DWG_AEC_DECL (AECCDbPartProfileLabel);
DWG_AEC_DECL (AECCDbPipeProfileLabelBase);
DWG_AEC_DECL (AECCDbCrossingPipeProfileLabel);
DWG_AEC_DECL (AECCDbPressurePipeProfileLabelBase);
DWG_AEC_DECL (AECCDbCrossingPressurePipeProfileLabel);
DWG_AEC_DECL (AECCDbCurveScheduleTable);
DWG_AEC_DECL (AECCDbDictRecord);
DWG_AEC_DECL (AECCDbDispRep);
DWG_AEC_DECL (AECCDbDispRepAppurtenance);
DWG_AEC_DECL (AECCDbDispRepAppurtenanceCSV);
DWG_AEC_DECL (AECCDbDispRepAutoCorridorFeatureLine);
DWG_AEC_DECL (AECCDbDispRepAutoCorridorFeatureLineProfile);
DWG_AEC_DECL (AECCDbDispRepAutoCorridorFeatureLineSection);
DWG_AEC_DECL (AECCDbDispRepAutoFeatureLine);
DWG_AEC_DECL (AECCDbDispRepAutoFeatureLineCSV);
DWG_AEC_DECL (AECCDbDispRepAutoFeatureLineProfile);
DWG_AEC_DECL (AECCDbDispRepAutoFeatureLineSection);
DWG_AEC_DECL (AECCDbDispRepBSUtilConnector);
DWG_AEC_DECL (AECCDbDispRepBuildingSite);
DWG_AEC_DECL (AECCDbDispRepCSVStationSlider);
DWG_AEC_DECL (AECCDbDispRepSuperelevationDiagram);
DWG_AEC_DECL (AECCDbDispRepCantDiagram);
DWG_AEC_DECL (AECCDbDispRepCatchmentArea);
DWG_AEC_DECL (AECCDbDispRepFeatureLine);
DWG_AEC_DECL (AECCDbDispRepFeatureLineCSV);
DWG_AEC_DECL (AECCDbDispRepFeatureLineProfile);
DWG_AEC_DECL (AECCDbDispRepFeatureLineSection);
DWG_AEC_DECL (AECCDbDispRepFitting);
DWG_AEC_DECL (AECCDbDispRepFittingCSV);
DWG_AEC_DECL (AECCDbDispRepGrading);
DWG_AEC_DECL (AECCDbDispRepGraph);
DWG_AEC_DECL (AECCDbDispRepGraphCrossSection);
DWG_AEC_DECL (AECCDbDispRepGraphMassHaulView);
DWG_AEC_DECL (AECCDbDispRepGraphProfile);
DWG_AEC_DECL (AECCDbDispRepGraphProfileNetworkPart);
DWG_AEC_DECL (AECCDbDispRepGraphProfilePressurePart);
DWG_AEC_DECL (AECCDbDispRepHydroRegion);
DWG_AEC_DECL (AECCDbDispRepInterference);
DWG_AEC_DECL (AECCDbDispRepInterferenceCSV);
DWG_AEC_DECL (AECCDbDispRepInterferenceCheck);
DWG_AEC_DECL (AECCDbDispRepIntersection);
DWG_AEC_DECL (AECCDbDispRepMassHaulLine);
DWG_AEC_DECL (AECCDbDispRepMatchLine);
DWG_AEC_DECL (AECCDbDispRepMaterialSection);
DWG_AEC_DECL (AECCDbDispRepNetwork);
DWG_AEC_DECL (AECCDbDispRepPipe);
DWG_AEC_DECL (AECCDbDispRepPipeCSV);
DWG_AEC_DECL (AECCDbDispRepPressurePartCSV);
DWG_AEC_DECL (AECCDbDispRepPressurePipe);
DWG_AEC_DECL (AECCDbDispRepPressurePipeCSV);
DWG_AEC_DECL (AECCDbDispRepPressurePipeNetwork);
DWG_AEC_DECL (AECCDbDispRepProfileCrossing);
DWG_AEC_DECL (AECCDbDispRepProfileProjection);
DWG_AEC_DECL (AECCDbDispRepQuantityTakeoffAggregateTable);
DWG_AEC_DECL (AECCDbDispRepRehabWarningMarker);
DWG_AEC_DECL (AECCDbDispRepSampleLine);
DWG_AEC_DECL (AECCDbDispRepSampleLineGroup);
DWG_AEC_DECL (AECCDbDispRepSection);
DWG_AEC_DECL (AECCDbDispRepSectionCorridor);
DWG_AEC_DECL (AECCDbDispRepSectionPipeNetwork);
DWG_AEC_DECL (AECCDbDispRepSectionPressurePipeNetwork);
DWG_AEC_DECL (AECCDbDispRepSectionProjection);
DWG_AEC_DECL (AECCDbDispRepSectionViewQuantityTakeoffTable);
DWG_AEC_DECL (AECCDbDispRepSheet);
DWG_AEC_DECL (AECCDbDispRepStructure);
DWG_AEC_DECL (AECCDbDispRepStructureCSV);
DWG_AEC_DECL (AECCDbDispRepSurface);
DWG_AEC_DECL (AECCDbDispRepSurfaceGrid);
DWG_AEC_DECL (AECCDbDispRepSurfaceGridCSV);
DWG_AEC_DECL (AECCDbDispRepSurfaceTin);
DWG_AEC_DECL (AECCDbDispRepSurfaceTinCSV);
DWG_AEC_DECL (AECCDbDispRepVAlignment);
DWG_AEC_DECL (AECCDbDispRepVAlignmentCSV);
DWG_AEC_DECL (AECCDbDispRepViewFrame);
DWG_AEC_DECL (AECCDbDistanceBandLabeling);
DWG_AEC_DECL (AECCDbExternalDataReference);
DWG_AEC_DECL (AECCDbExternalDataReferencesNode);
DWG_AEC_DECL (AECCDbFace);
DWG_AEC_DECL (AECCDbFaceScheduleTable);
DWG_AEC_DECL (AECCDbFeatureLineStyle);
DWG_AEC_DECL (AECCFeatureLabelTraits);
DWG_AEC_DECL (AECCSiteItem);
DWG_AEC_DECL (AECCSiteItemElevation);
DWG_AEC_DECL (AECCSiteItemGradingCriteria);
DWG_AEC_DECL (AECCSiteFeature_Item);
DWG_AEC_DECL (AECCSiteGradingBase);
DWG_AEC_DECL (AECCSiteGradingPart);
DWG_AEC_DECL (AECCSiteGrading);
DWG_AEC_DECL (AECCSiteFeature_Grading);
DWG_AEC_DECL (AECCSiteEdge);
DWG_AEC_DECL (AECCSiteFeature_Sub);
DWG_AEC_DECL (AECCSiteFeature);
DWG_AEC_DECL (AECCSiteFace);
DWG_AEC_DECL (AECCSiteNode);
DWG_AEC_DECL (AECCDbFeatureStyle);
DWG_AEC_DECL (AECCDbFitting);
DWG_AEC_DECL (AECCDbFittingLabel);
DWG_AEC_DECL (AECCDbFittingProfileLabel);
DWG_AEC_DECL (AECCDbFittingStyle);
DWG_AEC_DECL (AECCDbFlowSegmentLabel);
DWG_AEC_DECL (AECCDbFormatManagerObject);
DWG_AEC_DECL (AECCDbGeneralLabel);
DWG_AEC_DECL (AECCDbGrading);
DWG_AEC_DECL (AECCDbGradingCriteria);
DWG_AEC_DECL (AECCDbGradingCriteriaSet);
DWG_AEC_DECL (AECCDbGradingGroup);
DWG_AEC_DECL (AECCDbGradingStyle);
DWG_AEC_DECL (AECCDbGraph);
DWG_AEC_DECL (AECCDbGraphBandStyleSet);
DWG_AEC_DECL (AECCDbGraphCrossSection);
DWG_AEC_DECL (AECCDbGraphMassHaulView);
DWG_AEC_DECL (AECCDbGraphProfile);
DWG_AEC_DECL (AECCDbProfileBandStyleSetData);
DWG_AEC_DECL (AECCDbGraphProfileBandStyleSet);
DWG_AEC_DECL (AECCDbGraphProfileNetworkPart);
DWG_AEC_DECL (AECCDbGraphProfilePressurePart);
DWG_AEC_DECL (AECCDbGraphStyleBands);
DWG_AEC_DECL (AECCDbGraphStyleProfileBands);
DWG_AEC_DECL (AECCDbGraphProfileStylePipeNetworkBand);
DWG_AEC_DECL (AECCDbGraphProfileStylePressureNetworkBand);
DWG_AEC_DECL (AECCDbSectionBandStyleSetData);
DWG_AEC_DECL (AECCDbGraphSectionBandStyleSet);
DWG_AEC_DECL (AECCDbGraphStyle);
DWG_AEC_DECL (AECCDbGraphStyleSuperelevation);
DWG_AEC_DECL (AECCDbGraphStyleCant);
DWG_AEC_DECL (AECCDbGraphStyleCantBands);
DWG_AEC_DECL (AECCDbGraphStyleCogoBands);
DWG_AEC_DECL (AECCDbGraphStyleCrossSection);
DWG_AEC_DECL (AECCDbGraphStyleHorGeometryBands);
DWG_AEC_DECL (AECCDbGraphStyleMassHaulView);
DWG_AEC_DECL (AECCDbGraphStyleProfile);
DWG_AEC_DECL (AECCDbGraphStyleProfileDataBands);
DWG_AEC_DECL (AECCDbGraphStyleRoadDesignBands);
DWG_AEC_DECL (AECCDbGraphStyleSectionBands);
DWG_AEC_DECL (AECCDbGraphStyleSectionDataBands);
DWG_AEC_DECL (AECCDbGraphStyleSectionRoadSurfaceBands);
DWG_AEC_DECL (AECCDbGraphStyleSectionalDataBands);
DWG_AEC_DECL (AECCDbGraphStyleSpeedBands);
DWG_AEC_DECL (AECCDbGraphStyleSuperElevationBands);
DWG_AEC_DECL (AECCDbGraphStyleTwoAlignsDistanceBands);
DWG_AEC_DECL (AECCDbGraphStyleVertGeometryBands);
DWG_AEC_DECL (AECCDbHorizontalGeometryBandLabeling);
DWG_AEC_DECL (AECCDbImportStormSewerDefaults);
DWG_AEC_DECL (AECCDbInterference);
DWG_AEC_DECL (AECCDbInterferenceCheck);
DWG_AEC_DECL (AECCDbInterferenceStyle);
DWG_AEC_DECL (AECCDbObject);
DWG_AEC_DECL (AECCDbInternalPointsAPI);
DWG_AEC_DECL (AECCDbIntersectionBase);
DWG_AEC_DECL (AECCDbIntersection);
DWG_AEC_DECL (AECCDbIntersectionBaseStyle);
DWG_AEC_DECL (AECCDbIntersectionLocationLabel);
DWG_AEC_DECL (AECCDbIntersectionStyle);
DWG_AEC_DECL (AECCDbLabelStyle);
DWG_AEC_DECL (AECCDbLabelStyleCollector_Component);
DWG_AEC_DECL (AECCDbLabelStyleCollector);
DWG_AEC_DECL (AECCDbLabelNode);
DWG_AEC_DECL (AECCDbLabelStyleBlock);
DWG_AEC_DECL (AECCDbLabelStyleRadialLine);
DWG_AEC_DECL (AECCDbLabelStyleText);
DWG_AEC_DECL (AECCDbLabelStyleTextIterator);
DWG_AEC_DECL (AECCDbLabelStyleTextIteratorCurveOrSpiral);
DWG_AEC_DECL (AECCDbLabelStyleTextPropFieldObject);
DWG_AEC_DECL (AECCDbLabelStyleTick);
DWG_AEC_DECL (AECCDbLabelStyleVectorArrow);
DWG_AEC_DECL (AECCDbLegendScheduleTable);
DWG_AEC_DECL (AECCUnicodeContainer);
DWG_AEC_DECL (AECCDbLegendScheduleTableStyle);
DWG_AEC_DECL (AECCDbLocalCoordSys);
DWG_AEC_DECL (AECCDbLotLine);
DWG_AEC_DECL (AECCDbLotLineScheduleTable);
DWG_AEC_DECL (AECCMapCheckSide_SideInfo);
DWG_AEC_DECL (AECCMapCheckSide);
DWG_AEC_DECL (AECCDbMapcheck);
DWG_AEC_DECL (AECCDbMarkerStyle);
DWG_AEC_DECL (AECCDbMarkerStyleBlockMap);
DWG_AEC_DECL (AECCDbMassHaulLine);
DWG_AEC_DECL (AECCDbMassHaulLineStyle);
DWG_AEC_DECL (AECCDbMatchLine);
DWG_AEC_DECL (AECCDbMatchLineLabeling);
DWG_AEC_DECL (AECCDbMatchLineStyle);
DWG_AEC_DECL (AECCDbSection);
DWG_AEC_DECL (AECCDbMaterialSection);
DWG_AEC_DECL (AECCDbMaterialStyle);
DWG_AEC_DECL (AECCDbNameTemplatesNode);
DWG_AEC_DECL (AECCDbNameTemplatesRoot);
DWG_AEC_DECL (AECCDbNetworkBase);
DWG_AEC_DECL (AECCDbNetwork);
DWG_AEC_DECL (AECCDbNetworkCatalogDef);
DWG_AEC_DECL (AECCDbNetworkPart);
DWG_AEC_DECL (AECCDbNetworkPartConnector);
DWG_AEC_DECL (AECCDbNetworkPartDef);
DWG_AEC_DECL (AECCDbNetworkPartRules);
DWG_AEC_DECL (AECCDbNetworkPipeRunsDataObject_VariantBucket);
DWG_AEC_DECL (AECCDbNetworkPipeRunsDataObject);
DWG_AEC_DECL (AECCScriptPropertyCollection);
DWG_AEC_DECL (AECCDbNetworkRule);
DWG_AEC_DECL (AECCDbRuntimeState);
DWG_AEC_DECL (AECCDbNetworkState);
DWG_AEC_DECL (AECCDbNoteLabel);
DWG_AEC_DECL (AECCDbOffsetAlignmentInfo);
DWG_AEC_DECL (AECCDbOffsetElevLabel);
DWG_AEC_DECL (AECCImpPG);
DWG_AEC_DECL (AECCImpAllPointsPG);
DWG_AEC_DECL (AECCDbPG);
DWG_AEC_DECL (AECCDbParcelFaceLabel);
DWG_AEC_DECL (AECCDbParcelNode);
DWG_AEC_DECL (AECCDbParcelSegmentLabel);
DWG_AEC_DECL (AECCDbParcelSegmentTable);
DWG_AEC_DECL (AECCDbParcelStyle);
DWG_AEC_DECL (AECCDbPartFamilyItem);
DWG_AEC_DECL (AECCDbPartList);
DWG_AEC_DECL (AECCDbPartPropertyMappings);
DWG_AEC_DECL (AECCDbPartSectionLabel);
DWG_AEC_DECL (AECCDbPartSizeFilter);
DWG_AEC_DECL (AECCDbPipe);
DWG_AEC_DECL (AECCDbPipeAndStructureTable);
DWG_AEC_DECL (AECCDbPipeLabel);
DWG_AEC_DECL (AECCDbPipeNetworkBandLabeling);
DWG_AEC_DECL (AECCDbPipeProfileLabel);
DWG_AEC_DECL (AECCDbPipeRules);
DWG_AEC_DECL (AECCDbPipeSectionLabel);
DWG_AEC_DECL (AECCDbPipeStyleBase);
DWG_AEC_DECL (AECCDbPipeStyle);
DWG_AEC_DECL (AECCDbPipeStyleExtension);
DWG_AEC_DECL (AECCDbPointCloudDataImpl);
DWG_AEC_DECL (AECCDbPointCloudData);
DWG_AEC_DECL (AECCDbPointCloudStyle);
DWG_AEC_DECL (AECCDbPointDescKey2);
DWG_AEC_DECL (AECCDbPointDescKeySet);
DWG_AEC_DECL (AECCDbPointDescKeySetsNode);
DWG_AEC_DECL (AECCDbPointGroup);
DWG_AEC_DECL (AECCDbPointGroupsNode);
DWG_AEC_DECL (AECCDbPointScheduleTable);
DWG_AEC_DECL (AECCDbPointStyle);
DWG_AEC_DECL (AECCDbPointsNode);
DWG_AEC_DECL (AECCDbPressureNetworkBandLabeling);
DWG_AEC_DECL (AECCPartSize);
DWG_AEC_DECL (AECCPartGroup);
DWG_AEC_DECL (AECCNetworkPartDataFieldData);
DWG_AEC_DECL (AECCUnknownGroupData);
DWG_AEC_DECL (AECCDbPressurePartList);
DWG_AEC_DECL (AECCDbPressurePartSectionLabel);
DWG_AEC_DECL (AECCDbPressurePartTable);
DWG_AEC_DECL (AECCDbPressurePipe);
DWG_AEC_DECL (AECCDbPressurePipeLabel);
DWG_AEC_DECL (AECCDbPressurePipeNetwork);
DWG_AEC_DECL (AECCDbPressurePipeProfileLabel);
DWG_AEC_DECL (AECCDbPressurePipeSectionLabel);
DWG_AEC_DECL (AECCDbPressurePipeStyle);
DWG_AEC_DECL (AECCDbProfileProjection);
DWG_AEC_DECL (AECCDbProfileCrossing);
DWG_AEC_DECL (AECCDbProfileCrossingLabel);
DWG_AEC_DECL (AECCDbProfileDataBandLabeling);
DWG_AEC_DECL (AECCDbProfileProjectionLabel);
DWG_AEC_DECL (AECCDbProfileSectionEntityStyle);
DWG_AEC_DECL (AECCDbProfileViewDepthLabel);
DWG_AEC_DECL (AECCDbQuantityTakeoffAggregateTable);
DWG_AEC_DECL (AECCDbQuantityTakeoffCriteria_MaterialDefs);
DWG_AEC_DECL (AECCDbQuantityTakeoffCriteria);
DWG_AEC_DECL (AECCQueryLine);
DWG_AEC_DECL (AECCDbQueryStatement);
DWG_AEC_DECL (AECCDbReferencedItemHost);
DWG_AEC_DECL (AECCDbReferencedStyleCache);
DWG_AEC_DECL (AECCDbReferencedStyleInfoHost);
DWG_AEC_DECL (AECCDbReferencedStyleInfoIndex);
DWG_AEC_DECL (AECCDbReferencedTemplateHost);
DWG_AEC_DECL (AECCDbReferencedTemplateRecordList);
DWG_AEC_DECL (AECCDbRegionPersistentReactor);
DWG_AEC_DECL (AECCDbRoadwayLinkStyle);
DWG_AEC_DECL (AECCDbRoadwayMarkerStyle);
DWG_AEC_DECL (AECCDbRoadwayShapeStyle);
DWG_AEC_DECL (AECCDbRoadwayState);
DWG_AEC_DECL (AECCDbRoadwayStyleSet_Traits);
DWG_AEC_DECL (AECCDbRoadwayStyleSet_CustomStyles);
DWG_AEC_DECL (AECCDbRoadwayStyleSet);
DWG_AEC_DECL (AECCDbSettingsNode);
DWG_AEC_DECL (AECCDbRootSettingsNode);
DWG_AEC_DECL (AECCDbSampleLine);
DWG_AEC_DECL (AECCDbSampleLineGroup);
DWG_AEC_DECL (AECCDbSampleLineGroupStyle);
DWG_AEC_DECL (AECCDbSampleLineLabeling);
DWG_AEC_DECL (AECCDbSampleLineStyle);
DWG_AEC_DECL (AECCDbScheduleTableStyle);
DWG_AEC_DECL (AECCDbSectionBandLabeling);
DWG_AEC_DECL (AECCDbSectionCorridor);
DWG_AEC_DECL (AECCDbSectionLabeling);
DWG_AEC_DECL (AECCDbSectionCorridorPointLabeling);
DWG_AEC_DECL (AECCDbSectionCrossingLabel);
DWG_AEC_DECL (AECCDbSectionDataBandLabeling);
DWG_AEC_DECL (AECCDbSectionGradeBreakLabeling);
DWG_AEC_DECL (AECCDbSectionLabelsDlgTemplate);
DWG_AEC_DECL (AECCDbSectionOffsetLabeling);
DWG_AEC_DECL (AECCDbSectionMinorOffsetLabeling);
DWG_AEC_DECL (AECCDbSectionPipeNetwork);
DWG_AEC_DECL (AECCDbSectionPressurePipeNetwork);
DWG_AEC_DECL (AECCDbSectionProjection);
DWG_AEC_DECL (AECCDbSectionProjectionLabel);
DWG_AEC_DECL (AECCDbSectionSegmentBandLabeling);
DWG_AEC_DECL (AECCDbSectionSegmentLabeling);
DWG_AEC_DECL (AECCDbSectionStyle);
DWG_AEC_DECL (AECCDbSectionViewDepthLabel);
DWG_AEC_DECL (AECCDbSectionViewQuantityTakeoffTable);
DWG_AEC_DECL (AECCDbSectionalDataBandLabeling);
DWG_AEC_DECL (AECCDbSheet);
DWG_AEC_DECL (AECCDbSheetStyle);
DWG_AEC_DECL (AECCSlopePatternComponent);
DWG_AEC_DECL (AECCDbSlopePatternStyle);
DWG_AEC_DECL (AECCDbSpanningPipeLabel);
DWG_AEC_DECL (AECCDbSpanningPipeProfileLabel);
DWG_AEC_DECL (AECCDbSpeedBandLabeling);
DWG_AEC_DECL (AECCDbStaElevLabel);
DWG_AEC_DECL (AECCDbStaOffsetLabel);
DWG_AEC_DECL (AECCDbStationFormatStyle);
DWG_AEC_DECL (AECCDbStructure);
DWG_AEC_DECL (AECCDbStructureLabel);
DWG_AEC_DECL (AECCDbStructureProfileLabel);
DWG_AEC_DECL (AECCDbStructureRules);
DWG_AEC_DECL (AECCDbStructureSectionLabel);
DWG_AEC_DECL (AECCDbStructureStyle);
DWG_AEC_DECL (AECCDbSubAssemblyStyle);
DWG_AEC_DECL (AECCDbSubassembly);
DWG_AEC_DECL (AECCDbSuperElevationBandLabeling);
DWG_AEC_DECL (AECCDbSuperelevationDiagram);
DWG_AEC_DECL (AECCDbSurface);
DWG_AEC_DECL (AECCDbSurfaceContourLabeling);
DWG_AEC_DECL (AECCDbSurfaceElevLabel);
DWG_AEC_DECL (AECCDbSurfaceGrid);
DWG_AEC_DECL (AECCDbSurfaceSlopeLabel);
DWG_AEC_DECL (AECCDbSurfaceStyle);
DWG_AEC_DECL (AECCDbSurfaceTin);
DWG_AEC_DECL (AECCDbSvFigure);
DWG_AEC_DECL (AECCDbSvFigureLabel);
DWG_AEC_DECL (AECCDbSvFigureSegmentLabel);
DWG_AEC_DECL (AECCDbSvFigureStyle);
DWG_AEC_DECL (AECCDbSvNetwork);
DWG_AEC_DECL (AECCDbSvNetworkStyle);
DWG_AEC_DECL (AECCDbTagManager);
DWG_AEC_DECL (AECCDbTreeNodeCloneHelper);
DWG_AEC_DECL (AECCDbTrueSectionPipeNetwork);
DWG_AEC_DECL (AECCDbUsedPropertySetPathHost);
DWG_AEC_DECL (AECCDbUserDefinedAttribute);
DWG_AEC_DECL (AECCDbUserDefinedAttributeClassification);
DWG_AEC_DECL (AECCVAHighLowPointArcImp);
DWG_AEC_DECL (AECCVAHighLowPointArc);
DWG_AEC_DECL (AECCDbVAlignFixedArcHLPtInfos);
DWG_AEC_DECL (AECCVAHighLowPointParabolaImp);
DWG_AEC_DECL (AECCVAHighLowPointParabola);
DWG_AEC_DECL (AECCDbVAlignFixedParabolaHLPtInfos);
DWG_AEC_DECL (AECCDbVAlignFixedParabolaHLPtPatsPeakInfos);
DWG_AEC_DECL (AECCDbVAlignFloatTangentGradeLenInfos);
DWG_AEC_DECL (AECCDbVAlignFreeCircleInfos);
DWG_AEC_DECL (AECCDbVAlignFreeCurveConstraintLockInfos);
DWG_AEC_DECL (AECCDbVAlignFreeParabolaPassPtInfos);
DWG_AEC_DECL (AECCDbVAlignNotificationInfos);
DWG_AEC_DECL (AECCDbVAlignStnLabelsDlgTemplate);
DWG_AEC_DECL (AECCDbVAlignment);
DWG_AEC_DECL (AECCDbVAlignmentLabeling);
DWG_AEC_DECL (AECCDbVAlignmentCrestCurveLabeling);
DWG_AEC_DECL (AECCDbVAlignmentDesignCheckSet);
DWG_AEC_DECL (AECCDbVAlignmentHAGeomPointLabeling);
DWG_AEC_DECL (AECCDbVAlignmentLineLabeling);
DWG_AEC_DECL (AECCDbVAlignmentStationLabeling);
DWG_AEC_DECL (AECCDbVAlignmentMinorStationLabeling);
DWG_AEC_DECL (AECCDbVAlignmentPVILabeling);
DWG_AEC_DECL (AECCDbVAlignmentSagCurveLabeling);
DWG_AEC_DECL (AECCDbVAlignmentStyle);
DWG_AEC_DECL (AECCDbVAlignmentStyleExtension);
DWG_AEC_DECL (AECCDbVerticalGeometryBandLabeling);
DWG_AEC_DECL (AECCDbViewAlignment);
DWG_AEC_DECL (AECCDbViewAlignmentCSV);
DWG_AEC_DECL (AECCDbViewLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentCantLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentCurveLabel);
DWG_AEC_DECL (AECCDbViewAlignmentDesignSpeedLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentGeomPointLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentIndexedPILabel);
DWG_AEC_DECL (AECCDbViewAlignmentMinorStationLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentPILabel);
DWG_AEC_DECL (AECCDbViewAlignmentPILabeling);
DWG_AEC_DECL (AECCDbViewAlignmentSpiralLabel);
DWG_AEC_DECL (AECCDbViewAlignmentStaEquLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentStationLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentSuperelevationLabeling);
DWG_AEC_DECL (AECCDbViewAlignmentTable);
DWG_AEC_DECL (AECCDbViewAlignmentTangentLabel);
DWG_AEC_DECL (AECCDbViewAlignmentVAGeomPointLabeling);
DWG_AEC_DECL (AECCDbViewAppurtenanceLabel);
DWG_AEC_DECL (AECCDbViewAppurtenanceProfileLabel);
DWG_AEC_DECL (AECCDbViewAssembly);
DWG_AEC_DECL (AECCDbViewCatchmentAreaLabel);
DWG_AEC_DECL (AECCDbViewCorridor);
DWG_AEC_DECL (AECCDbViewCrossingPipeProfileLabel);
DWG_AEC_DECL (AECCDbViewCrossingPressurePipeProfileLabel);
DWG_AEC_DECL (AECCDbViewCurveScheduleTable);
DWG_AEC_DECL (AECCDbViewFace);
DWG_AEC_DECL (AECCDbViewFaceScheduleTable);
DWG_AEC_DECL (AECCDbViewFeature);
DWG_AEC_DECL (AECCDbViewFeatureLabel);
DWG_AEC_DECL (AECCDbViewFittingLabel);
DWG_AEC_DECL (AECCDbViewFittingProfileLabel);
DWG_AEC_DECL (AECCDbViewFlowSegmentLabel);
DWG_AEC_DECL (AECCDbViewFrame);
DWG_AEC_DECL (AECCDbViewFrameGroup);
DWG_AEC_DECL (AECCDbViewFrameLabeling);
DWG_AEC_DECL (AECCDbViewFrameStyle);
DWG_AEC_DECL (AECCDbViewGeneralLabel);
DWG_AEC_DECL (AECCDbViewHorizontalGeometryBandLabeling);
DWG_AEC_DECL (AECCDbViewIntersectionLocationLabel);
DWG_AEC_DECL (AECCDbViewLegendScheduleTable);
DWG_AEC_DECL (AECCDbViewLineBetweenPointsLabel);
DWG_AEC_DECL (AECCDbViewLotLine);
DWG_AEC_DECL (AECCDbViewLotLineCSV);
DWG_AEC_DECL (AECCDbViewLotLineScheduleTable);
DWG_AEC_DECL (AECCDbViewMatchLineLabeling);
DWG_AEC_DECL (AECCDbViewNoteLabel);
DWG_AEC_DECL (AECCDbViewOffsetElevLabel);
DWG_AEC_DECL (AECCDbViewParcelBoundary);
DWG_AEC_DECL (AECCDbViewParcelFaceLabel);
DWG_AEC_DECL (AECCDbViewParcelSegmentLabel);
DWG_AEC_DECL (AECCDbViewParcelSegmentTable);
DWG_AEC_DECL (AECCDbViewPipeAndStructureTable);
DWG_AEC_DECL (AECCDbViewPipeLabel);
DWG_AEC_DECL (AECCDbViewPipeNetworkBandLabeling);
DWG_AEC_DECL (AECCDbViewPipeProfileLabel);
DWG_AEC_DECL (AECCDbViewPipeSectionLabel);
DWG_AEC_DECL (AECCDbViewPointEnt);
DWG_AEC_DECL (AECCDbViewPointGroup);
DWG_AEC_DECL (AECCDbViewPointScheduleTable);
DWG_AEC_DECL (AECCDbViewPortNode);
DWG_AEC_DECL (AECCDbViewPressurePartTable);
DWG_AEC_DECL (AECCDbViewPressurePipeLabel);
DWG_AEC_DECL (AECCDbViewPressurePipeProfileLabel);
DWG_AEC_DECL (AECCDbViewPressurePipeSectionLabel);
DWG_AEC_DECL (AECCDbViewProfileCrossingLabeling);
DWG_AEC_DECL (AECCDbViewProfileDataBandLabeling);
DWG_AEC_DECL (AECCDbViewProfileProjectionLabeling);
DWG_AEC_DECL (AECCDbViewProfileViewDepthLabel);
DWG_AEC_DECL (AECCDbViewRehabNoteLabel);
DWG_AEC_DECL (AECCDbViewRightofWay);
DWG_AEC_DECL (AECCDbViewSampleLineLabeling);
DWG_AEC_DECL (AECCDbViewSectionCorridorPointLabeling);
DWG_AEC_DECL (AECCDbViewSectionCrossingLabeling);
DWG_AEC_DECL (AECCDbViewSectionDataBandLabeling);
DWG_AEC_DECL (AECCDbViewSectionGradeBreakLabeling);
DWG_AEC_DECL (AECCDbViewSectionMinorOffsetLabeling);
DWG_AEC_DECL (AECCDbViewSectionOffsetLabeling);
DWG_AEC_DECL (AECCDbViewSectionProjectionLabeling);
DWG_AEC_DECL (AECCDbViewSectionSegmentBandLabeling);
DWG_AEC_DECL (AECCDbViewSectionSegmentLabeling);
DWG_AEC_DECL (AECCDbViewSectionViewDepthLabel);
DWG_AEC_DECL (AECCDbViewSectionalDataBandLabeling);
DWG_AEC_DECL (AECCDbViewSpanningPipeLabel);
DWG_AEC_DECL (AECCDbViewSpanningPipeProfileLabel);
DWG_AEC_DECL (AECCDbViewStaElevLabel);
DWG_AEC_DECL (AECCDbViewStaOffsetLabel);
DWG_AEC_DECL (AECCDbViewStructureLabel);
DWG_AEC_DECL (AECCDbViewStructureProfileLabel);
DWG_AEC_DECL (AECCDbViewStructureSectionLabel);
DWG_AEC_DECL (AECCDbViewSubassembly);
DWG_AEC_DECL (AECCDbViewSuperElevationBandLabeling);
DWG_AEC_DECL (AECCDbViewSurfaceContourLabeling);
DWG_AEC_DECL (AECCDbViewSurfaceElevLabel);
DWG_AEC_DECL (AECCDbViewSurfaceSlopeLabel);
DWG_AEC_DECL (AECCDbViewSvFigure);
DWG_AEC_DECL (AECCDbViewSvFigureCSV);
DWG_AEC_DECL (AECCDbViewSvFigureLabel);
DWG_AEC_DECL (AECCDbViewSvFigureProfile);
DWG_AEC_DECL (AECCDbViewSvFigureSection);
DWG_AEC_DECL (AECCDbViewSvFigureSegmentLabel);
DWG_AEC_DECL (AECCDbViewSvNetwork);
DWG_AEC_DECL (AECCDbViewTangentIntersectionTable);
DWG_AEC_DECL (AECCDbViewVAlignmentCrestCurveLabeling);
DWG_AEC_DECL (AECCDbViewVAlignmentHAGeomPointLabeling);
DWG_AEC_DECL (AECCDbViewVAlignmentLineLabeling);
DWG_AEC_DECL (AECCDbViewVAlignmentMinorStationLabeling);
DWG_AEC_DECL (AECCDbViewVAlignmentPVILabeling);
DWG_AEC_DECL (AECCDbViewVAlignmentSagCurveLabeling);
DWG_AEC_DECL (AECCDbViewVAlignmentStationLabeling);
DWG_AEC_DECL (AECCDbViewVerticalGeometryBandLabeling);
DWG_AEC_DECL (AECCDbViewViewFrameLabeling);
DWG_AEC_DECL (AECCFormatManagerItem);
DWG_AEC_DECL (AECCGraph_AECCAxisCache);
DWG_AEC_DECL (AECCGraphAxis);
DWG_AEC_DECL (AECCGraphComp);
DWG_AEC_DECL (AECCGraphCurvesLabel);
DWG_AEC_DECL (AECCGraph_AECCPartCache);
DWG_AEC_DECL (AECCGraphGridComp);
DWG_AEC_DECL (AECCGraphGridComp_rd2007);
DWG_AEC_DECL (AECCGraphLine);
DWG_AEC_DECL (AECCGraphSegmentLabel);
DWG_AEC_DECL (AECCGraphSplitPart);
DWG_AEC_DECL (AECCImpEnt);
DWG_AEC_DECL (AECCImpFeature);
DWG_AEC_DECL (AECCSuperElevationRegion);
DWG_AEC_DECL (AECCImpAlignment);
DWG_AEC_DECL (AECCSmartReferencePropSet);
DWG_AEC_DECL (AECCXRefHeader);
DWG_AEC_DECL (AECCLabelingComp);
DWG_AEC_DECL (AECCLabeling_Leaf);
DWG_AEC_DECL (AECCLabeling_Group2);
DWG_AEC_DECL (AECCLabeling_Group);
DWG_AEC_DECL (AECCLabeling);
DWG_AEC_DECL (AECCImpLabeling);
DWG_AEC_DECL (AECCImpAutoFeatureLabeling);
DWG_AEC_DECL (AECCImpAlignmentLabeling);
DWG_AEC_DECL (AECCImpAlignmentCantLabeling);
DWG_AEC_DECL (AECCImpLabel);
DWG_AEC_DECL (AECCImpFeatureLabel);
DWG_AEC_DECL (AECCImpAlignmentCurveLabel);
DWG_AEC_DECL (AECCImpAlignmentDesignSpeedLabeling);
DWG_AEC_DECL (AECCImpAlignmentGeomPointLabeling);
DWG_AEC_DECL (AECCImpAlignmentIndexedPILabel);
DWG_AEC_DECL (AECCImpAlignmentStationLabeling);
DWG_AEC_DECL (AECCImpAlignmentMinorStationLabeling);
DWG_AEC_DECL (AECCImpAlignmentPILabel);
DWG_AEC_DECL (AECCImpAlignmentPILabeling);
DWG_AEC_DECL (AECCImpAlignmentSpiralLabel);
DWG_AEC_DECL (AECCImpAlignmentStaEquLabeling);
DWG_AEC_DECL (AECCImpAlignmentSuperelevationLabeling);
DWG_AEC_DECL (AECCSmartReferenceTables);
DWG_AEC_DECL (AECCImpScheduleTable_AlignmentSegmentLabelData);
DWG_AEC_DECL (AECCMatrix3dBinary);
DWG_AEC_DECL (AECCImpScheduleTable_Alignment);
DWG_AEC_DECL (AECCImpAlignmentTable);
DWG_AEC_DECL (AECCImpAlignmentTangentLabel);
DWG_AEC_DECL (AECCImpAlignmentVAGeomPointLabeling);
DWG_AEC_DECL (AECCImpPointGroup);
DWG_AEC_DECL (AECCImpAllPointsGroup);
DWG_AEC_DECL (AECCImpGeo_aec);
DWG_AEC_DECL (AECCImpGeo);
DWG_AEC_DECL (AECCPressurePartConnection);
DWG_AEC_DECL (AECCImpPressurePart);
DWG_AEC_DECL (AECCImpAppurtenance);
DWG_AEC_DECL (AECCImpPressurePartLabel);
DWG_AEC_DECL (AECCImpAppurtenanceLabel);
DWG_AEC_DECL (AECCImpPressurePartProfileLabel);
DWG_AEC_DECL (AECCImpAppurtenanceProfileLabel);
DWG_AEC_DECL (AECCImpAssembly);
DWG_AEC_DECL (AECCImpFeatureLine);
DWG_AEC_DECL (AECCImpAutoCorridorFeatureLine);
DWG_AEC_DECL (AECCImpAutoFeatureLine);
DWG_AEC_DECL (AECCImpBuildingSite);
DWG_AEC_DECL (AECCImpProfileBandLabeling);
DWG_AEC_DECL (AECCImpCantBandLabeling);
DWG_AEC_DECL (AECCImpCantDiagram);
DWG_AEC_DECL (AECCImpCatchmentArea_Tc);
DWG_AEC_DECL (AECCImpCatchmentArea);
DWG_AEC_DECL (AECCImpCatchmentAreaLabel);
DWG_AEC_DECL (AECCImpCogoBandLabeling);
DWG_AEC_DECL (AECCImpCorridor_SurfaceData);
DWG_AEC_DECL (AECCImpCorridor_DatumDef);
DWG_AEC_DECL (AECCImpCorridor_Datum2);
DWG_AEC_DECL (AECCImpCorridor_Datum);
DWG_AEC_DECL (AECCImpCorridor);
DWG_AEC_DECL (AECCImpPartProfileLabel);
DWG_AEC_DECL (AECCImpPipeProfileLabelBase);
DWG_AEC_DECL (AECCImpCrossingPipeProfileLabel);
DWG_AEC_DECL (AECCImpPressurePipeProfileLabelBase);
DWG_AEC_DECL (AECCImpCrossingPressurePipeProfileLabel);
DWG_AEC_DECL (AECCImpScheduleTable);
DWG_AEC_DECL (AECCImpCurveScheduleTable);
DWG_AEC_DECL (AECCImpDictRecord);
DWG_AEC_DECL (AECCImpDistanceBandLabeling);
DWG_AEC_DECL (AECCImpFace);
DWG_AEC_DECL (AECCImpFaceScheduleTable);
DWG_AEC_DECL (AECCImpFitting);
DWG_AEC_DECL (AECCImpFittingLabel);
DWG_AEC_DECL (AECCImpFittingProfileLabel);
DWG_AEC_DECL (AECCImpFlowSegmentLabel);
DWG_AEC_DECL (AECCImpGeneralLabel);
DWG_AEC_DECL (AECCImpGrading);
DWG_AEC_DECL (AECCImpGraphLine);
DWG_AEC_DECL (AECCImpGraph);
DWG_AEC_DECL (AECCImpGraphCrossSection);
DWG_AEC_DECL (AECCImpGraphMassHaulView);
DWG_AEC_DECL (AECCImpGraphProfile);
DWG_AEC_DECL (AECCImpGraphProfileNetworkPart_StructureLabels);
DWG_AEC_DECL (AECCImpGraphProfileNetworkPart_PipeLabels);
DWG_AEC_DECL (AECCImpGraphProfileNetworkPart);
DWG_AEC_DECL (AECCImpGraphProfilePressurePart);
DWG_AEC_DECL (AECCImpHorizontalGeometryBandLabeling);
DWG_AEC_DECL (AECCImpInterference);
DWG_AEC_DECL (AECCImpInterferenceCheck);
DWG_AEC_DECL (AECCImpInternalPointGroup);
DWG_AEC_DECL (AECCImpObj);
DWG_AEC_DECL (AECCImpInternalPointsAPI);
DWG_AEC_DECL (AECCImpIntersectionBase);
DWG_AEC_DECL (AECCIntersectingAlignmentInfo);
DWG_AEC_DECL (AECCImpIntersection);
DWG_AEC_DECL (AECCImpIntersectionLocationLabel);
DWG_AEC_DECL (AECCImpLegendScheduleTable);
DWG_AEC_DECL (AECCImpLotLine);
DWG_AEC_DECL (AECCImpLotLineScheduleTable);
DWG_AEC_DECL (AECCImpMarkerStyleBlockMap);
DWG_AEC_DECL (AECCImpMassHaulLine_LineDesc);
DWG_AEC_DECL (AECCImpMassHaulLine_AreaDesc);
DWG_AEC_DECL (AECCImpMassHaulLine);
DWG_AEC_DECL (AECCImpMatchLine);
DWG_AEC_DECL (AECCImpMatchLineLabeling);
DWG_AEC_DECL (AECCImpSection);
DWG_AEC_DECL (AECCImpMaterialSection);
DWG_AEC_DECL (AECCImpNetworkBase);
DWG_AEC_DECL (AECCImpNetwork);
DWG_AEC_DECL (AECCImpNetworkPart);
DWG_AEC_DECL (AECCImpNetworkPartConnector);
DWG_AEC_DECL (AECCImpNetworkPartDef);
DWG_AEC_DECL (AECCImpNetworkState);
DWG_AEC_DECL (AECCImpNoteLabel);
DWG_AEC_DECL (AECCImpOffsetElevLabel);
DWG_AEC_DECL (AECCImpParcelFaceLabel);
DWG_AEC_DECL (AECCImpParcelSegmentLabel);
DWG_AEC_DECL (AECCImpParcelSegmentTable);
DWG_AEC_DECL (AECCImpPartSectionLabel);
DWG_AEC_DECL (AECCImpPipe);
DWG_AEC_DECL (AECCImpPipeAndStructureTable);
DWG_AEC_DECL (AECCImpPipeLabel);
DWG_AEC_DECL (AECCImpPipeNetworkBandLabeling);
DWG_AEC_DECL (AECCImpPipeProfileLabel);
DWG_AEC_DECL (AECCImpPipeSectionLabel);
DWG_AEC_DECL (AECCImpPointScheduleTable);
DWG_AEC_DECL (AECCImpPressureNetworkBandLabeling);
DWG_AEC_DECL (AECCImpPressurePartSectionLabel);
DWG_AEC_DECL (AECCImpPressurePartTable);
DWG_AEC_DECL (AECCImpPressurePipe);
DWG_AEC_DECL (AECCImpPressurePipeLabel);
DWG_AEC_DECL (AECCImpPressurePipeNetwork);
DWG_AEC_DECL (AECCImpPressurePipeProfileLabel);
DWG_AEC_DECL (AECCImpPressurePipeSectionLabel);
DWG_AEC_DECL (AECCImpProfileCrossing);
DWG_AEC_DECL (AECCImpProfileCrossingLabel);
DWG_AEC_DECL (AECCImpProfileDataBandLabeling);
DWG_AEC_DECL (AECCImpProfileProjection);
DWG_AEC_DECL (AECCImpProfileProjectionLabel);
DWG_AEC_DECL (AECCImpProfileViewDepthLabel);
DWG_AEC_DECL (AECCImpQuantityTakeoffAggregateTable);
DWG_AEC_DECL (AECCImpRegionPersistentReactor);
DWG_AEC_DECL (AECCImpRuntimeState);
DWG_AEC_DECL (AECCImpRoadwayState);
DWG_AEC_DECL (AECCImpSampleLine);
DWG_AEC_DECL (AECCSamplingSource);
DWG_AEC_DECL (AECCSectionViewGroup_Unk02);
DWG_AEC_DECL (AECCSectionViewGroup);
DWG_AEC_DECL (AECCMaterialNode_Node);
DWG_AEC_DECL (AECCMaterialNode);
DWG_AEC_DECL (AECCMaterialListNode_VolumeData);
DWG_AEC_DECL (AECCMaterialListNode);
DWG_AEC_DECL (AECCImpSampleLineGroup);
DWG_AEC_DECL (AECCImpSampleLineLabeling);
DWG_AEC_DECL (AECCImpSectionBandLabeling);
DWG_AEC_DECL (AECCImpSectionCorridor);
DWG_AEC_DECL (AECCImpSectionLabeling);
DWG_AEC_DECL (AECCImpSectionCorridorPointLabeling);
DWG_AEC_DECL (AECCImpSectionCrossingLabel);
DWG_AEC_DECL (AECCImpSectionDataBandLabeling);
DWG_AEC_DECL (AECCImpSectionGradeBreakLabeling);
DWG_AEC_DECL (AECCImpSectionOffsetLabeling);
DWG_AEC_DECL (AECCImpSectionMinorOffsetLabeling);
DWG_AEC_DECL (AECCSectionNetworkPart);
DWG_AEC_DECL (AECCImpSectionPipeNetwork_ObsoleteLblData);
DWG_AEC_DECL (AECCImpSectionPipeNetwork);
DWG_AEC_DECL (AECCSectionPressurePart);
DWG_AEC_DECL (AECCSectionPressurePipe);
DWG_AEC_DECL (AECCImpSectionPressurePipeNetwork);
DWG_AEC_DECL (AECCImpSectionProjection);
DWG_AEC_DECL (AECCImpSectionProjectionLabel);
DWG_AEC_DECL (AECCImpSectionSegmentBandLabeling);
DWG_AEC_DECL (AECCImpSectionSegmentLabeling);
DWG_AEC_DECL (AECCImpSectionViewDepthLabel);
DWG_AEC_DECL (AECCImpSectionViewQuantityTakeoffTable);
DWG_AEC_DECL (AECCImpSectionalDataBandLabeling);
DWG_AEC_DECL (AECCImpSheet);
DWG_AEC_DECL (AECCSmartReferenceArray);
DWG_AEC_DECL (AECCImpSpanningPipeLabel);
DWG_AEC_DECL (AECCImpSpanningPipeProfileLabel);
DWG_AEC_DECL (AECCImpSpeedBandLabeling);
DWG_AEC_DECL (AECCImpStaElevLabel);
DWG_AEC_DECL (AECCImpStaOffsetLabel);
DWG_AEC_DECL (AECCImpStructure);
DWG_AEC_DECL (AECCImpStructureLabel);
DWG_AEC_DECL (AECCImpStructureProfileLabel);
DWG_AEC_DECL (AECCImpStructureSectionLabel);
DWG_AEC_DECL (AECCSubassemblyLabelTraits);
DWG_AEC_DECL (AECCSubassemblyLinkLabelTraits);
DWG_AEC_DECL (AECCImpSubassembly);
DWG_AEC_DECL (AECCImpSuperElevationBandLabeling);
DWG_AEC_DECL (AECCImpSuperelevationDiagram);
DWG_AEC_DECL (AECCSurfaceDef);
DWG_AEC_DECL (AECCSurfaceDefReference);
DWG_AEC_DECL (AECCSurfaceDefPointGroup);
DWG_AEC_DECL (AECCSurfaceDefAddPoint);
DWG_AEC_DECL (AECCSurfaceDefDeletePoint);
DWG_AEC_DECL (AECCSurfaceDefVolume);
DWG_AEC_DECL (AECCSurfaceDefVolumeGrid);
DWG_AEC_DECL (AECCSurfaceDefFile);
DWG_AEC_DECL (AECCSurfaceDefLegacyTinFile);
DWG_AEC_DECL (AECCSurfaceDefVolumeTin);
DWG_AEC_DECL (AECCSurfaceDefGridPointFile);
DWG_AEC_DECL (AECCSurfaceDefMovePoint);
DWG_AEC_DECL (AECCSurfaceDefSwapEdge);
DWG_AEC_DECL (AECCSurfaceDefSmooth);
DWG_AEC_DECL (AECCSurfaceDefPaste);
DWG_AEC_DECL (AECCSurfaceDefBreakLine);
DWG_AEC_DECL (AECCSurfaceDefBoundary);
DWG_AEC_DECL (AECCSurfaceDefWall);
DWG_AEC_DECL (AECCSurfaceDefRiseLower);
DWG_AEC_DECL (AECCSurfaceDefAddGridPoint);
DWG_AEC_DECL (AECCSurfaceDefDeleteGridPoint);
DWG_AEC_DECL (AECCSurfaceDefModifyPoint);
DWG_AEC_DECL (AECCSurfaceDefModifyGridPoint);
DWG_AEC_DECL (AECCSurfaceDefAddLine);
DWG_AEC_DECL (AECCSurfaceDefDeleteLine);
DWG_AEC_DECL (AECCSurfaceDefBreakLineNonDestructive);
DWG_AEC_DECL (AECCSurfaceDefMinimizeFlatAreas);
DWG_AEC_DECL (AECCSurfaceDefContour);
DWG_AEC_DECL (AECCSurfaceDefGridPointFile2012);
DWG_AEC_DECL (AECCSurfaceDefGradingGroup);
DWG_AEC_DECL (AECCSurfaceDefPointFile);
DWG_AEC_DECL (AECCSurfaceDefDrawingObject);
DWG_AEC_DECL (AECCSurfaceDefXMLFile);
DWG_AEC_DECL (AECCSurfaceDefTransform);
DWG_AEC_DECL (AECCSurfaceDefDeleteMultipleLines);
DWG_AEC_DECL (AECCSurfaceDefDeleteMultiplePoints);
DWG_AEC_DECL (AECCSurfaceDefModifyMultiplePoints);
DWG_AEC_DECL (AECCSurfaceDefCreateSnapshot);
DWG_AEC_DECL (AECCSurfaceDefFromCorridor);
DWG_AEC_DECL (AECCSurfaceDefUnknownDrawingObject);
DWG_AEC_DECL (AECCSurfaceDefSimplifySurface);
DWG_AEC_DECL (AECCSurfaceDefCreateCropped);
DWG_AEC_DECL (AECCSurfaceDefCreateCroppedByObject);
DWG_AEC_DECL (AECCSurfaceDefUnknownSurface);
DWG_AEC_DECL (AECCSurfaceDefAddMultiplePoints);
DWG_AEC_DECL (AECCSurfaceDefAddFromIMXFile);
DWG_AEC_DECL (AECCSurfaceDefExtrapolate);
DWG_AEC_DECL (AECCImpSurface_Def);
DWG_AEC_DECL (AECCSurfaceAnalysisNode);
DWG_AEC_DECL (AECCWatershedOffset);
DWG_AEC_DECL (AECCWatershed);
DWG_AEC_DECL (AECCWatershedBPoint);
DWG_AEC_DECL (AECCWatershedBSegment);
DWG_AEC_DECL (AECCWatershedDepression);
DWG_AEC_DECL (AECCWatershedFlatArea);
DWG_AEC_DECL (AECCWatershedMultiDrain);
DWG_AEC_DECL (AECCWatershedMultiDrainNotch);
DWG_AEC_DECL (AECCImpSurface_Watershed);
DWG_AEC_DECL (AECCImpSurface);
DWG_AEC_DECL (AECCImpSurfaceContourLabeling);
DWG_AEC_DECL (AECCImpSurfaceElevLabel);
DWG_AEC_DECL (AECCImpSurfaceGrid_GridData);
DWG_AEC_DECL (AECCImpSurfaceGrid_Data);
DWG_AEC_DECL (AECCImpSurfaceGrid);
DWG_AEC_DECL (AECCImpSurfaceSlopeLabel);
DWG_AEC_DECL (AECCTinTriangulator);
DWG_AEC_DECL (AECCImpSurfaceTin_Data);
DWG_AEC_DECL (AECCImpSurfaceTin);
DWG_AEC_DECL (AECCImpSvFigure);
DWG_AEC_DECL (AECCImpSvFigureLabel);
DWG_AEC_DECL (AECCImpSvFigureSegmentLabel);
DWG_AEC_DECL (AECCSurveyPoint);
DWG_AEC_DECL (AECCSvNetworkSetup);
DWG_AEC_DECL (AECCImpSvNetwork);
DWG_AEC_DECL (AECCVATangent2PtImp);
DWG_AEC_DECL (AECCVATangentThrPtImp);
DWG_AEC_DECL (AECCVACircularCurveImp);
DWG_AEC_DECL (AECCVAArcPointImp);
DWG_AEC_DECL (AECCVAArcRadiusImp);
DWG_AEC_DECL (AECCVACircularCurve3ThroughPtImp);
DWG_AEC_DECL (AECCVACurveImp_Curve2009Data);
DWG_AEC_DECL (AECCVACurveFreeBaseImp);
DWG_AEC_DECL (AECCVACurveFreePointImp);
DWG_AEC_DECL (AECCVACurve3PtImp);
DWG_AEC_DECL (AECCVACurve2PtGradeImp);
DWG_AEC_DECL (AECCVACurve2PtParImp);
DWG_AEC_DECL (AECCVACurveFromEntParamImp);
DWG_AEC_DECL (AECCVACurveFromEntPointGradeImp);
DWG_AEC_DECL (AECCVAAsymmetricParabolaImp);
DWG_AEC_DECL (AECCVAUnkEntityImp);
DWG_AEC_DECL (AECCImpVAlignment_Entity);
DWG_AEC_DECL (AECCImpVAlignment_UnknownStruct4);
DWG_AEC_DECL (AECCImpVAlignment);
DWG_AEC_DECL (AECCImpVAlignmentLabeling);
DWG_AEC_DECL (AECCImpVAlignmentCrestCurveLabeling);
DWG_AEC_DECL (AECCImpVAlignmentHAGeomPointLabeling);
DWG_AEC_DECL (AECCImpVAlignmentLineLabeling);
DWG_AEC_DECL (AECCImpVAlignmentStationLabeling);
DWG_AEC_DECL (AECCImpVAlignmentMinorStationLabeling);
DWG_AEC_DECL (AECCImpVAlignmentPVILabeling);
DWG_AEC_DECL (AECCImpVAlignmentSagCurveLabeling);
DWG_AEC_DECL (AECCImpVerticalGeometryBandLabeling);
DWG_AEC_DECL (AECCImpViewFrame);
DWG_AEC_DECL (AECCImpViewFrameGroup);
DWG_AEC_DECL (AECCImpViewFrameLabeling);
DWG_AEC_DECL (AECCLabelGroupsInLabelSetExtensionObject);
DWG_AEC_DECL (AECCLabelTraits);
DWG_AEC_DECL (AECCNetworkPartDataField);
DWG_AEC_DECL (AECCNetworkPartRecord);
DWG_AEC_DECL (AECCPVI);
DWG_AEC_DECL (AECCSectionPressurePartBase);
DWG_AEC_DECL (AECCSubassemblyEntTraits);
DWG_AEC_DECL (AECCSurfaceOpExtrapolateObject);
DWG_AEC_DECL (AECCUColEquationLinear);
DWG_AEC_DECL (AECCUColEquationNonlinear);
DWG_AEC_DECL (AECCUDbColObject);
DWG_AEC_DECL (AECCUDbColBlock);
DWG_AEC_DECL (AECCUDbColGeometry);
DWG_AEC_DECL (AECCUDbColCircArc2d);
DWG_AEC_DECL (AECCUDbColWorkPlaneLimit);
DWG_AEC_DECL (AECCUDbColConstraint);
DWG_AEC_DECL (AECCUDbColConCoincident);
DWG_AEC_DECL (AECCUDbColConConcentric);
DWG_AEC_DECL (AECCUDbColConEqualDistance);
DWG_AEC_DECL (AECCUDbColConEqualRadius);
DWG_AEC_DECL (AECCUDbColConMidpoint);
DWG_AEC_DECL (AECCUDbColConNormal);
DWG_AEC_DECL (AECCUDbColConParallel);
DWG_AEC_DECL (AECCUDbColConPerpendicular);
DWG_AEC_DECL (AECCUDbColConSymmetric);
DWG_AEC_DECL (AECCUDbColConTangent);
DWG_AEC_DECL (AECCUDbColConnector);
DWG_AEC_DECL (AECCUDbColDimension);
DWG_AEC_DECL (AECCUDbColDimAngle);
DWG_AEC_DECL (AECCUDbColDimRadius);
DWG_AEC_DECL (AECCUDbColDimDiameter);
DWG_AEC_DECL (AECCUDbColDimDistance);
DWG_AEC_DECL (AECCUDbColModelLimit);
DWG_AEC_DECL (AECCUDbColModelDimension);
DWG_AEC_DECL (AECCUDbColDimLength);
DWG_AEC_DECL (AECCUDbColDimMajorRadius);
DWG_AEC_DECL (AECCUDbColDimMinorRadius);
DWG_AEC_DECL (AECCUDbColEllipArc2d);
DWG_AEC_DECL (AECCUDbColLayoutData);
DWG_AEC_DECL (AECCUDbColLine2d);
DWG_AEC_DECL (AECCUDbColModifier);
DWG_AEC_DECL (AECCUDbColModAdd);
DWG_AEC_DECL (AECCUDbColModCutPlane);
DWG_AEC_DECL (AECCUDbColModExtrusion);
DWG_AEC_DECL (AECCUDbColModGroup);
DWG_AEC_DECL (AECCUDbColModPath);
DWG_AEC_DECL (AECCUDbColModSubtract);
DWG_AEC_DECL (AECCUDbColModTransition);
DWG_AEC_DECL (AECCUDbColParameter);
DWG_AEC_DECL (AECCUDbColPoint2d);
DWG_AEC_DECL (AECCUDbColProfile);
DWG_AEC_DECL (AECCUDbColWorkPlane);
DWG_AEC_DECL (AECCUDbColWorkPlaneRef);
DWG_AEC_DECL (AECCUDbDispRepColBlock);
DWG_AEC_DECL (AECCUDbDispRepColCircArc2d);
DWG_AEC_DECL (AECCUDbDispRepColConCoincident);
DWG_AEC_DECL (AECCUDbDispRepColConConcentric);
DWG_AEC_DECL (AECCUDbDispRepColConEqualDistance);
DWG_AEC_DECL (AECCUDbDispRepColConEqualRadius);
DWG_AEC_DECL (AECCUDbDispRepColConMidpoint);
DWG_AEC_DECL (AECCUDbDispRepColConNormal);
DWG_AEC_DECL (AECCUDbDispRepColConParallel);
DWG_AEC_DECL (AECCUDbDispRepColConPerpendicular);
DWG_AEC_DECL (AECCUDbDispRepColConSymmetric);
DWG_AEC_DECL (AECCUDbDispRepColConTangent);
DWG_AEC_DECL (AECCUDbDispRepColConnector);
DWG_AEC_DECL (AECCUDbDispRepColDimAngle);
DWG_AEC_DECL (AECCUDbDispRepColDimRadius);
DWG_AEC_DECL (AECCUDbDispRepColDimDiameter);
DWG_AEC_DECL (AECCUDbDispRepColDimDistance);
DWG_AEC_DECL (AECCUDbDispRepColDimLength);
DWG_AEC_DECL (AECCUDbDispRepColDimMajorRadius);
DWG_AEC_DECL (AECCUDbDispRepColDimMinorRadius);
DWG_AEC_DECL (AECCUDbDispRepColEllipArc2d);
DWG_AEC_DECL (AECCUDbDispRepColLayoutData);
DWG_AEC_DECL (AECCUDbDispRepColLine2d);
DWG_AEC_DECL (AECCUDbDispRepColModAdd);
DWG_AEC_DECL (AECCUDbDispRepColModCutPlane);
DWG_AEC_DECL (AECCUDbDispRepColModExtrusion);
DWG_AEC_DECL (AECCUDbDispRepColModGroup);
DWG_AEC_DECL (AECCUDbDispRepColModPath);
DWG_AEC_DECL (AECCUDbDispRepColModSubtract);
DWG_AEC_DECL (AECCUDbDispRepColModTransition);
DWG_AEC_DECL (AECCUDbDispRepColModifier);
DWG_AEC_DECL (AECCUDbDispRepColPoint2d);
DWG_AEC_DECL (AECCUDbDispRepColProfile);
DWG_AEC_DECL (AECCUDbDispRepColWorkPlane);
DWG_AEC_DECL (AECCUDbDispRepColWorkPlaneRef);
DWG_AEC_DECL (AECCUDbVarsAeccuCol);
DWG_AEC_DECL (AECCUImpColObject);
DWG_AEC_DECL (AECCUImpColBlock);
DWG_AEC_DECL (AECCUImpColGeometry);
DWG_AEC_DECL (AECCUImpColCircArc2d);
DWG_AEC_DECL (AECCUImpColWorkPlaneLimit);
DWG_AEC_DECL (AECCUImpColConstraint);
DWG_AEC_DECL (AECCUImpColConCoincident);
DWG_AEC_DECL (AECCUImpColConConcentric);
DWG_AEC_DECL (AECCUImpColConEqualDistance);
DWG_AEC_DECL (AECCUImpColConEqualRadius);
DWG_AEC_DECL (AECCUImpColConMidpoint);
DWG_AEC_DECL (AECCUImpColConNormal);
DWG_AEC_DECL (AECCUImpColConParallel);
DWG_AEC_DECL (AECCUImpColConPerpendicular);
DWG_AEC_DECL (AECCUImpColConSymmetric);
DWG_AEC_DECL (AECCUImpColConTangent);
DWG_AEC_DECL (AECCUImpColConnector);
DWG_AEC_DECL (AECCUImpColDimension);
DWG_AEC_DECL (AECCUImpColDimAngle);
DWG_AEC_DECL (AECCUImpColDimRadius);
DWG_AEC_DECL (AECCUImpColDimDiameter);
DWG_AEC_DECL (AECCUImpColDimDistance);
DWG_AEC_DECL (AECCUImpColModelLimit);
DWG_AEC_DECL (AECCUImpColModelDimension);
DWG_AEC_DECL (AECCUImpColDimLength);
DWG_AEC_DECL (AECCUImpColDimMajorRadius);
DWG_AEC_DECL (AECCUImpColDimMinorRadius);
DWG_AEC_DECL (AECCUImpColEllipArc2d);
DWG_AEC_DECL (AECCUImpColLayoutData);
DWG_AEC_DECL (AECCUImpColLine2d);
DWG_AEC_DECL (AECCUImpColModifier);
DWG_AEC_DECL (AECCUImpColModAdd);
DWG_AEC_DECL (AECCUImpColModCutPlane);
DWG_AEC_DECL (AECCUImpColModExtrusion);
DWG_AEC_DECL (AECCUImpColModGroup);
DWG_AEC_DECL (AECCUImpColModPath);
DWG_AEC_DECL (AECCUImpColModSubtract);
DWG_AEC_DECL (AECCUImpColModTransition);
DWG_AEC_DECL (AECCUImpColParameter);
DWG_AEC_DECL (AECCUImpColPoint2d);
DWG_AEC_DECL (AECCUImpColProfile);
DWG_AEC_DECL (AECCUImpColWorkPlane);
DWG_AEC_DECL (AECCUImpColWorkPlaneRef);
DWG_AEC_DECL (AECCVAArcPoint);
DWG_AEC_DECL (AECCVAArcRadius);
DWG_AEC_DECL (AECCVAAsymmetricParabola);
DWG_AEC_DECL (AECCVABaseCurve);
DWG_AEC_DECL (AECCVACircularCurve);
DWG_AEC_DECL (AECCVACircularCurve3ThroughPt);
DWG_AEC_DECL (AECCVACurve);
DWG_AEC_DECL (AECCVACurve2PtGrade);
DWG_AEC_DECL (AECCVACurve2PtPar);
DWG_AEC_DECL (AECCVACurve3Pt);
DWG_AEC_DECL (AECCVACurveFreeBase);
DWG_AEC_DECL (AECCVACurveFreeKValue);
DWG_AEC_DECL (AECCVACurveFreeLength);
DWG_AEC_DECL (AECCVACurveFreePoint);
DWG_AEC_DECL (AECCVACurveFreeRadius);
DWG_AEC_DECL (AECCVACurveFromEntParam);
DWG_AEC_DECL (AECCVACurveFromEntPointGrade);
DWG_AEC_DECL (AECCVAEntity);
DWG_AEC_DECL (AECCVATangent);
DWG_AEC_DECL (AECCVATangent2Pt);
DWG_AEC_DECL (AECCVATangentFree);
DWG_AEC_DECL (AECCVATangentThrPt);
DWG_AEC_DECL (AECCVAUnkEntity);

#ifdef IS_DECODER
/* the class of a registered imp class id */
static Dwg_AEC_Type
aecc_type_of_classid (const BITCODE_BS classid)
{
  switch (classid)
    {
    default:
      return DWG_AEC_TYPE_NONE;
    }
}

static const struct aecc_classname
{
  const char *const name;
  const Dwg_AECC_Type type;
} aecc_classnames[] = {
  { "AECCImpAppurtenanceLabel", DWG_AEC_TYPE_AECCImpAppurtenanceLabel },
  { "AECCImpFittingLabel", DWG_AEC_TYPE_AECCImpFittingLabel },
  { "AeccDbObjectIdNotificationData", DWG_AEC_TYPE_AECCDbObjectIdNotificationData },
  { "AeccImpAppurtenance", DWG_AEC_TYPE_AECCImpAppurtenance },
  { "AeccImpAppurtenanceProfileLabel", DWG_AEC_TYPE_AECCImpAppurtenanceProfileLabel },
  { "AeccImpAssembly", DWG_AEC_TYPE_AECCImpAssembly },
  { "AeccImpBuildingSite", DWG_AEC_TYPE_AECCImpBuildingSite },
  { "AeccImpCatchmentArea", DWG_AEC_TYPE_AECCImpCatchmentArea },
  { "AeccImpCatchmentAreaLabel", DWG_AEC_TYPE_AECCImpCatchmentAreaLabel },
  { "AeccImpCorridor", DWG_AEC_TYPE_AECCImpCorridor },
  { "AeccImpCrossingPipeProfileLabel", DWG_AEC_TYPE_AECCImpCrossingPipeProfileLabel },
  { "AeccImpCrossingPressurePipeProfileLabel", DWG_AEC_TYPE_AECCImpCrossingPressurePipeProfileLabel },
  { "AeccImpDictRecord", DWG_AEC_TYPE_AECCImpDictRecord },
  { "AeccImpEnt", DWG_AEC_TYPE_AECCImpEnt },
  { "AeccImpFitting", DWG_AEC_TYPE_AECCImpFitting },
  { "AeccImpFittingProfileLabel", DWG_AEC_TYPE_AECCImpFittingProfileLabel },
  { "AeccImpFlowSegmentLabel", DWG_AEC_TYPE_AECCImpFlowSegmentLabel },
  { "AeccImpGeo", DWG_AEC_TYPE_AECCImpGeo },
  { "AeccImpGeo_aec", DWG_AEC_TYPE_AECCImpGeo_aec },
  { "AeccImpGraphProfileNetworkPart", DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart },
  { "AeccImpGraphProfilePressurePart", DWG_AEC_TYPE_AECCImpGraphProfilePressurePart },
  { "AeccImpInterference", DWG_AEC_TYPE_AECCImpInterference },
  { "AeccImpInterferenceCheck", DWG_AEC_TYPE_AECCImpInterferenceCheck },
  { "AeccImpInternalPointsAPI", DWG_AEC_TYPE_AECCImpInternalPointsAPI },
  { "AeccImpIntersection", DWG_AEC_TYPE_AECCImpIntersection },
  { "AeccImpIntersectionBase", DWG_AEC_TYPE_AECCImpIntersectionBase },
  { "AeccImpNetwork", DWG_AEC_TYPE_AECCImpNetwork },
  { "AeccImpNetworkBase", DWG_AEC_TYPE_AECCImpNetworkBase },
  { "AeccImpNetworkPart", DWG_AEC_TYPE_AECCImpNetworkPart },
  { "AeccImpNetworkPartConnector", DWG_AEC_TYPE_AECCImpNetworkPartConnector },
  { "AeccImpNetworkPartDef", DWG_AEC_TYPE_AECCImpNetworkPartDef },
  { "AeccImpNetworkState", DWG_AEC_TYPE_AECCImpNetworkState },
  { "AeccImpObj", DWG_AEC_TYPE_AECCImpObj },
  { "AeccImpPartProfileLabel", DWG_AEC_TYPE_AECCImpPartProfileLabel },
  { "AeccImpPartSectionLabel", DWG_AEC_TYPE_AECCImpPartSectionLabel },
  { "AeccImpPipe", DWG_AEC_TYPE_AECCImpPipe },
  { "AeccImpPipeAndStructureTable", DWG_AEC_TYPE_AECCImpPipeAndStructureTable },
  { "AeccImpPipeLabel", DWG_AEC_TYPE_AECCImpPipeLabel },
  { "AeccImpPipeProfileLabel", DWG_AEC_TYPE_AECCImpPipeProfileLabel },
  { "AeccImpPipeProfileLabelBase", DWG_AEC_TYPE_AECCImpPipeProfileLabelBase },
  { "AeccImpPipeSectionLabel", DWG_AEC_TYPE_AECCImpPipeSectionLabel },
  { "AeccImpPressurePart", DWG_AEC_TYPE_AECCImpPressurePart },
  { "AeccImpPressurePartLabel", DWG_AEC_TYPE_AECCImpPressurePartLabel },
  { "AeccImpPressurePartProfileLabel", DWG_AEC_TYPE_AECCImpPressurePartProfileLabel },
  { "AeccImpPressurePartSectionLabel", DWG_AEC_TYPE_AECCImpPressurePartSectionLabel },
  { "AeccImpPressurePartTable", DWG_AEC_TYPE_AECCImpPressurePartTable },
  { "AeccImpPressurePipe", DWG_AEC_TYPE_AECCImpPressurePipe },
  { "AeccImpPressurePipeLabel", DWG_AEC_TYPE_AECCImpPressurePipeLabel },
  { "AeccImpPressurePipeNetwork", DWG_AEC_TYPE_AECCImpPressurePipeNetwork },
  { "AeccImpPressurePipeProfileLabel", DWG_AEC_TYPE_AECCImpPressurePipeProfileLabel },
  { "AeccImpPressurePipeProfileLabelBase", DWG_AEC_TYPE_AECCImpPressurePipeProfileLabelBase },
  { "AeccImpPressurePipeSectionLabel", DWG_AEC_TYPE_AECCImpPressurePipeSectionLabel },
  { "AeccImpRoadwayState", DWG_AEC_TYPE_AECCImpRoadwayState },
  { "AeccImpRuntimeState", DWG_AEC_TYPE_AECCImpRuntimeState },
  { "AeccImpSectionCorridor", DWG_AEC_TYPE_AECCImpSectionCorridor },
  { "AeccImpSectionCorridorPointLabeling", DWG_AEC_TYPE_AECCImpSectionCorridorPointLabeling },
  { "AeccImpSectionPipeNetwork", DWG_AEC_TYPE_AECCImpSectionPipeNetwork },
  { "AeccImpSectionPressurePipeNetwork", DWG_AEC_TYPE_AECCImpSectionPressurePipeNetwork },
  { "AeccImpSpanningPipeLabel", DWG_AEC_TYPE_AECCImpSpanningPipeLabel },
  { "AeccImpSpanningPipeProfileLabel", DWG_AEC_TYPE_AECCImpSpanningPipeProfileLabel },
  { "AeccImpStructure", DWG_AEC_TYPE_AECCImpStructure },
  { "AeccImpStructureLabel", DWG_AEC_TYPE_AECCImpStructureLabel },
  { "AeccImpStructureProfileLabel", DWG_AEC_TYPE_AECCImpStructureProfileLabel },
  { "AeccImpStructureSectionLabel", DWG_AEC_TYPE_AECCImpStructureSectionLabel },
  { "AeccImpSubassembly", DWG_AEC_TYPE_AECCImpSubassembly },
  { "AeccNetworkPartDataField", DWG_AEC_TYPE_AECCNetworkPartDataField },
  { "AeccNetworkPartRecord", DWG_AEC_TYPE_AECCNetworkPartRecord },
  { "AeccuImpColBlock", DWG_AEC_TYPE_AECCUImpColBlock },
  { "AeccuImpColCircArc2d", DWG_AEC_TYPE_AECCUImpColCircArc2d },
  { "AeccuImpColConCoincident", DWG_AEC_TYPE_AECCUImpColConCoincident },
  { "AeccuImpColConConcentric", DWG_AEC_TYPE_AECCUImpColConConcentric },
  { "AeccuImpColConEqualDistance", DWG_AEC_TYPE_AECCUImpColConEqualDistance },
  { "AeccuImpColConEqualRadius", DWG_AEC_TYPE_AECCUImpColConEqualRadius },
  { "AeccuImpColConMidpoint", DWG_AEC_TYPE_AECCUImpColConMidpoint },
  { "AeccuImpColConNormal", DWG_AEC_TYPE_AECCUImpColConNormal },
  { "AeccuImpColConParallel", DWG_AEC_TYPE_AECCUImpColConParallel },
  { "AeccuImpColConPerpendicular", DWG_AEC_TYPE_AECCUImpColConPerpendicular },
  { "AeccuImpColConSymmetric", DWG_AEC_TYPE_AECCUImpColConSymmetric },
  { "AeccuImpColConTangent", DWG_AEC_TYPE_AECCUImpColConTangent },
  { "AeccuImpColConnector", DWG_AEC_TYPE_AECCUImpColConnector },
  { "AeccuImpColConstraint", DWG_AEC_TYPE_AECCUImpColConstraint },
  { "AeccuImpColDimAngle", DWG_AEC_TYPE_AECCUImpColDimAngle },
  { "AeccuImpColDimDiameter", DWG_AEC_TYPE_AECCUImpColDimDiameter },
  { "AeccuImpColDimDistance", DWG_AEC_TYPE_AECCUImpColDimDistance },
  { "AeccuImpColDimLength", DWG_AEC_TYPE_AECCUImpColDimLength },
  { "AeccuImpColDimMajorRadius", DWG_AEC_TYPE_AECCUImpColDimMajorRadius },
  { "AeccuImpColDimMinorRadius", DWG_AEC_TYPE_AECCUImpColDimMinorRadius },
  { "AeccuImpColDimRadius", DWG_AEC_TYPE_AECCUImpColDimRadius },
  { "AeccuImpColDimension", DWG_AEC_TYPE_AECCUImpColDimension },
  { "AeccuImpColEllipArc2d", DWG_AEC_TYPE_AECCUImpColEllipArc2d },
  { "AeccuImpColGeometry", DWG_AEC_TYPE_AECCUImpColGeometry },
  { "AeccuImpColLayoutData", DWG_AEC_TYPE_AECCUImpColLayoutData },
  { "AeccuImpColLine2d", DWG_AEC_TYPE_AECCUImpColLine2d },
  { "AeccuImpColModAdd", DWG_AEC_TYPE_AECCUImpColModAdd },
  { "AeccuImpColModCutPlane", DWG_AEC_TYPE_AECCUImpColModCutPlane },
  { "AeccuImpColModExtrusion", DWG_AEC_TYPE_AECCUImpColModExtrusion },
  { "AeccuImpColModGroup", DWG_AEC_TYPE_AECCUImpColModGroup },
  { "AeccuImpColModPath", DWG_AEC_TYPE_AECCUImpColModPath },
  { "AeccuImpColModSubtract", DWG_AEC_TYPE_AECCUImpColModSubtract },
  { "AeccuImpColModTransition", DWG_AEC_TYPE_AECCUImpColModTransition },
  { "AeccuImpColModelDimension", DWG_AEC_TYPE_AECCUImpColModelDimension },
  { "AeccuImpColModelLimit", DWG_AEC_TYPE_AECCUImpColModelLimit },
  { "AeccuImpColModifier", DWG_AEC_TYPE_AECCUImpColModifier },
  { "AeccuImpColObject", DWG_AEC_TYPE_AECCUImpColObject },
  { "AeccuImpColParameter", DWG_AEC_TYPE_AECCUImpColParameter },
  { "AeccuImpColPoint2d", DWG_AEC_TYPE_AECCUImpColPoint2d },
  { "AeccuImpColProfile", DWG_AEC_TYPE_AECCUImpColProfile },
  { "AeccuImpColWorkPlane", DWG_AEC_TYPE_AECCUImpColWorkPlane },
  { "AeccuImpColWorkPlaneLimit", DWG_AEC_TYPE_AECCUImpColWorkPlaneLimit },
  { "AeccuImpColWorkPlaneRef", DWG_AEC_TYPE_AECCUImpColWorkPlaneRef },
};

/* the class of a class name */
static Dwg_AEC_Type
aecc_type_of_name (const char *name)
{
  for (unsigned i = 0; i < ARRAY_SIZE (aecc_classnames); i++)
    {
      if (strEQ (name, aecc_classnames[i].name))
        return (Dwg_AEC_Type)aecc_classnames[i].type;
    }
  return DWG_AEC_TYPE_NONE;
}

static size_t
aecc_sizeof (const Dwg_AEC_Type type)
{
  switch ((int)type)
    {
    case DWG_AEC_TYPE_AECCAlignmentCantCriticalStation:
      return sizeof (Dwg_AECCAlignmentCantCriticalStation);
    case DWG_AEC_TYPE_AECCAlignmentCrossSlope:
      return sizeof (Dwg_AECCAlignmentCrossSlope);
    case DWG_AEC_TYPE_AECCAlignmentCurve:
      return sizeof (Dwg_AECCAlignmentCurve);
    case DWG_AEC_TYPE_AECCAlignmentCurveData:
      return sizeof (Dwg_AECCAlignmentCurveData);
    case DWG_AEC_TYPE_AECCAlignmentCurveData_Cant:
      return sizeof (Dwg_AECCAlignmentCurveData_Cant);
    case DWG_AEC_TYPE_AECCAlignmentCurveDetails:
      return sizeof (Dwg_AECCAlignmentCurveDetails);
    case DWG_AEC_TYPE_AECCAlignmentCurveDetails_SuperelevationCriteriaInfo:
      return sizeof (Dwg_AECCAlignmentCurveDetails_SuperelevationCriteriaInfo);
    case DWG_AEC_TYPE_AECCAlignmentCurveDetails_UnknownSECriteriaData:
      return sizeof (Dwg_AECCAlignmentCurveDetails_UnknownSECriteriaData);
    case DWG_AEC_TYPE_AECCAlignmentCurveGeometry:
      return sizeof (Dwg_AECCAlignmentCurveGeometry);
    case DWG_AEC_TYPE_AECCAlignmentCurveLabel:
      return sizeof (Dwg_AECCAlignmentCurveLabel);
    case DWG_AEC_TYPE_AECCAlignmentCurveStationData:
      return sizeof (Dwg_AECCAlignmentCurveStationData);
    case DWG_AEC_TYPE_AECCAlignmentDesignSpeed:
      return sizeof (Dwg_AECCAlignmentDesignSpeed);
    case DWG_AEC_TYPE_AECCAlignmentDesignSpeedLabel:
      return sizeof (Dwg_AECCAlignmentDesignSpeedLabel);
    case DWG_AEC_TYPE_AECCAlignmentEntity:
      return sizeof (Dwg_AECCAlignmentEntity);
    case DWG_AEC_TYPE_AECCAlignmentEntityIndex:
      return sizeof (Dwg_AECCAlignmentEntityIndex);
    case DWG_AEC_TYPE_AECCAlignmentGeometryPointLabel:
      return sizeof (Dwg_AECCAlignmentGeometryPointLabel);
    case DWG_AEC_TYPE_AECCAlignmentLabelData:
      return sizeof (Dwg_AECCAlignmentLabelData);
    case DWG_AEC_TYPE_AECCAlignmentLabelItem:
      return sizeof (Dwg_AECCAlignmentLabelItem);
    case DWG_AEC_TYPE_AECCAlignmentLabelOffset:
      return sizeof (Dwg_AECCAlignmentLabelOffset);
    case DWG_AEC_TYPE_AECCAlignmentLabelOffsetInt:
      return sizeof (Dwg_AECCAlignmentLabelOffsetInt);
    case DWG_AEC_TYPE_AECCAlignmentLineLabel:
      return sizeof (Dwg_AECCAlignmentLineLabel);
    case DWG_AEC_TYPE_AECCAlignmentMajorStationLabel:
      return sizeof (Dwg_AECCAlignmentMajorStationLabel);
    case DWG_AEC_TYPE_AECCAlignmentMaskingRegion:
      return sizeof (Dwg_AECCAlignmentMaskingRegion);
    case DWG_AEC_TYPE_AECCAlignmentMaskingRegion_UnkData02:
      return sizeof (Dwg_AECCAlignmentMaskingRegion_UnkData02);
    case DWG_AEC_TYPE_AECCAlignmentMinorStationLabel:
      return sizeof (Dwg_AECCAlignmentMinorStationLabel);
    case DWG_AEC_TYPE_AECCAlignmentSECriteriaProps:
      return sizeof (Dwg_AECCAlignmentSECriteriaProps);
    case DWG_AEC_TYPE_AECCAlignmentSECriticalStation:
      return sizeof (Dwg_AECCAlignmentSECriticalStation);
    case DWG_AEC_TYPE_AECCAlignmentSEData:
      return sizeof (Dwg_AECCAlignmentSEData);
    case DWG_AEC_TYPE_AECCAlignmentSELane:
      return sizeof (Dwg_AECCAlignmentSELane);
    case DWG_AEC_TYPE_AECCAlignmentSELimits:
      return sizeof (Dwg_AECCAlignmentSELimits);
    case DWG_AEC_TYPE_AECCAlignmentSEParameter:
      return sizeof (Dwg_AECCAlignmentSEParameter);
    case DWG_AEC_TYPE_AECCAlignmentSegmentLabel:
      return sizeof (Dwg_AECCAlignmentSegmentLabel);
    case DWG_AEC_TYPE_AECCAlignmentSegmentLabelData:
      return sizeof (Dwg_AECCAlignmentSegmentLabelData);
    case DWG_AEC_TYPE_AECCAlignmentSpiralLabel:
      return sizeof (Dwg_AECCAlignmentSpiralLabel);
    case DWG_AEC_TYPE_AECCAlignmentStationEquationLabel:
      return sizeof (Dwg_AECCAlignmentStationEquationLabel);
    case DWG_AEC_TYPE_AECCAlignmentStationEquations:
      return sizeof (Dwg_AECCAlignmentStationEquations);
    case DWG_AEC_TYPE_AECCAlignmentSuperElevation:
      return sizeof (Dwg_AECCAlignmentSuperElevation);
    case DWG_AEC_TYPE_AECCAlignmentTangentIntersectionLabel:
      return sizeof (Dwg_AECCAlignmentTangentIntersectionLabel);
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj:
      return sizeof (Dwg_AECCAlignmentUnkSubObj);
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj2:
      return sizeof (Dwg_AECCAlignmentUnkSubObj2);
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj3:
      return sizeof (Dwg_AECCAlignmentUnkSubObj3);
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj4:
      return sizeof (Dwg_AECCAlignmentUnkSubObj4);
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj5:
      return sizeof (Dwg_AECCAlignmentUnkSubObj5);
    case DWG_AEC_TYPE_AECCAssemblyGroup:
      return sizeof (Dwg_AECCAssemblyGroup);
    case DWG_AEC_TYPE_AECCAssemblyGroupEntry:
      return sizeof (Dwg_AECCAssemblyGroupEntry);
    case DWG_AEC_TYPE_AECCAssemblyOffsetNode:
      return sizeof (Dwg_AECCAssemblyOffsetNode);
    case DWG_AEC_TYPE_AECCBFParabola:
      return sizeof (Dwg_AECCBFParabola);
    case DWG_AEC_TYPE_AECCBFParabolaImp:
      return sizeof (Dwg_AECCBFParabolaImp);
    case DWG_AEC_TYPE_AECCBFVAlignFixedParabola:
      return sizeof (Dwg_AECCBFVAlignFixedParabola);
    case DWG_AEC_TYPE_AECCBFVAlignFixedParabolaImp:
      return sizeof (Dwg_AECCBFVAlignFixedParabolaImp);
    case DWG_AEC_TYPE_AECCBFVAlignFloatParabola:
      return sizeof (Dwg_AECCBFVAlignFloatParabola);
    case DWG_AEC_TYPE_AECCBFVAlignFloatParabolaImp:
      return sizeof (Dwg_AECCBFVAlignFloatParabolaImp);
    case DWG_AEC_TYPE_AECCBaseLabelTraits:
      return sizeof (Dwg_AECCBaseLabelTraits);
    case DWG_AEC_TYPE_AECCBinaryData:
      return sizeof (Dwg_AECCBinaryData);
    case DWG_AEC_TYPE_AECCBinaryDataString:
      return sizeof (Dwg_AECCBinaryDataString);
    case DWG_AEC_TYPE_AECCBridgeProjectionInfo:
      return sizeof (Dwg_AECCBridgeProjectionInfo);
    case DWG_AEC_TYPE_AECCCornerRadiusAlignmentData:
      return sizeof (Dwg_AECCCornerRadiusAlignmentData);
    case DWG_AEC_TYPE_AECCCorridorBaseline:
      return sizeof (Dwg_AECCCorridorBaseline);
    case DWG_AEC_TYPE_AECCCorridorFeatureCollection:
      return sizeof (Dwg_AECCCorridorFeatureCollection);
    case DWG_AEC_TYPE_AECCCorridorFeatureItem:
      return sizeof (Dwg_AECCCorridorFeatureItem);
    case DWG_AEC_TYPE_AECCCorridorFeatureStyle:
      return sizeof (Dwg_AECCCorridorFeatureStyle);
    case DWG_AEC_TYPE_AECCCorridorItem:
      return sizeof (Dwg_AECCCorridorItem);
    case DWG_AEC_TYPE_AECCCorridorItem_AngularCorrection:
      return sizeof (Dwg_AECCCorridorItem_AngularCorrection);
    case DWG_AEC_TYPE_AECCCorridorOffsetData:
      return sizeof (Dwg_AECCCorridorOffsetData);
    case DWG_AEC_TYPE_AECCCorridorPart:
      return sizeof (Dwg_AECCCorridorPart);
    case DWG_AEC_TYPE_AECCCorridorRegion:
      return sizeof (Dwg_AECCCorridorRegion);
    case DWG_AEC_TYPE_AECCCorridorSlopePattern:
      return sizeof (Dwg_AECCCorridorSlopePattern);
    case DWG_AEC_TYPE_AECCCorridorSlopePattern_FeatureLineInfo:
      return sizeof (Dwg_AECCCorridorSlopePattern_FeatureLineInfo);
    case DWG_AEC_TYPE_AECCCorridorStation:
      return sizeof (Dwg_AECCCorridorStation);
    case DWG_AEC_TYPE_AECCDbAlignStnLabelsDlgTemplate:
      return sizeof (Dwg_AECCDbAlignStnLabelsDlgTemplate);
    case DWG_AEC_TYPE_AECCDbAlignment:
      return sizeof (Dwg_AECCDbAlignment);
    case DWG_AEC_TYPE_AECCDbAlignmentCantLabeling:
      return sizeof (Dwg_AECCDbAlignmentCantLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentCurveLabel:
      return sizeof (Dwg_AECCDbAlignmentCurveLabel);
    case DWG_AEC_TYPE_AECCDbAlignmentDesignCheckSet:
      return sizeof (Dwg_AECCDbAlignmentDesignCheckSet);
    case DWG_AEC_TYPE_AECCDbAlignmentDesignSpeedLabeling:
      return sizeof (Dwg_AECCDbAlignmentDesignSpeedLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentGeomPointLabeling:
      return sizeof (Dwg_AECCDbAlignmentGeomPointLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentIndexedPILabel:
      return sizeof (Dwg_AECCDbAlignmentIndexedPILabel);
    case DWG_AEC_TYPE_AECCDbAlignmentLabeling:
      return sizeof (Dwg_AECCDbAlignmentLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentMinorStationLabeling:
      return sizeof (Dwg_AECCDbAlignmentMinorStationLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentPILabel:
      return sizeof (Dwg_AECCDbAlignmentPILabel);
    case DWG_AEC_TYPE_AECCDbAlignmentPILabeling:
      return sizeof (Dwg_AECCDbAlignmentPILabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentParcelNode:
      return sizeof (Dwg_AECCDbAlignmentParcelNode);
    case DWG_AEC_TYPE_AECCDbAlignmentSpiralLabel:
      return sizeof (Dwg_AECCDbAlignmentSpiralLabel);
    case DWG_AEC_TYPE_AECCDbAlignmentStaEquLabeling:
      return sizeof (Dwg_AECCDbAlignmentStaEquLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentStationLabeling:
      return sizeof (Dwg_AECCDbAlignmentStationLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentStyle:
      return sizeof (Dwg_AECCDbAlignmentStyle);
    case DWG_AEC_TYPE_AECCDbAlignmentSuperelevationLabeling:
      return sizeof (Dwg_AECCDbAlignmentSuperelevationLabeling);
    case DWG_AEC_TYPE_AECCDbAlignmentTable:
      return sizeof (Dwg_AECCDbAlignmentTable);
    case DWG_AEC_TYPE_AECCDbAlignmentTangentLabel:
      return sizeof (Dwg_AECCDbAlignmentTangentLabel);
    case DWG_AEC_TYPE_AECCDbAlignmentVAGeomPointLabeling:
      return sizeof (Dwg_AECCDbAlignmentVAGeomPointLabeling);
    case DWG_AEC_TYPE_AECCDbAnnotation:
      return sizeof (Dwg_AECCDbAnnotation);
    case DWG_AEC_TYPE_AECCDbAppurtenance:
      return sizeof (Dwg_AECCDbAppurtenance);
    case DWG_AEC_TYPE_AECCDbAppurtenanceLabel:
      return sizeof (Dwg_AECCDbAppurtenanceLabel);
    case DWG_AEC_TYPE_AECCDbAppurtenanceProfileLabel:
      return sizeof (Dwg_AECCDbAppurtenanceProfileLabel);
    case DWG_AEC_TYPE_AECCDbAppurtenanceStyle:
      return sizeof (Dwg_AECCDbAppurtenanceStyle);
    case DWG_AEC_TYPE_AECCDbAssembly:
      return sizeof (Dwg_AECCDbAssembly);
    case DWG_AEC_TYPE_AECCDbAssemblyStyle:
      return sizeof (Dwg_AECCDbAssemblyStyle);
    case DWG_AEC_TYPE_AECCDbAutoCorridorFeatureLine:
      return sizeof (Dwg_AECCDbAutoCorridorFeatureLine);
    case DWG_AEC_TYPE_AECCDbAutoFeatureLabeling:
      return sizeof (Dwg_AECCDbAutoFeatureLabeling);
    case DWG_AEC_TYPE_AECCDbAutoFeatureLine:
      return sizeof (Dwg_AECCDbAutoFeatureLine);
    case DWG_AEC_TYPE_AECCDbBandStyleSetData:
      return sizeof (Dwg_AECCDbBandStyleSetData);
    case DWG_AEC_TYPE_AECCDbBuildingElementCol:
      return sizeof (Dwg_AECCDbBuildingElementCol);
    case DWG_AEC_TYPE_AECCDbBuildingSite:
      return sizeof (Dwg_AECCDbBuildingSite);
    case DWG_AEC_TYPE_AECCDbBuildingSiteStyle:
      return sizeof (Dwg_AECCDbBuildingSiteStyle);
    case DWG_AEC_TYPE_AECCDbCFDBBoundedVolume:
      return sizeof (Dwg_AECCDbCFDBBoundedVolume);
    case DWG_AEC_TYPE_AECCDbCFDBData:
      return sizeof (Dwg_AECCDbCFDBData);
    case DWG_AEC_TYPE_AECCDbCFDBVolumeSet:
      return sizeof (Dwg_AECCDbCFDBVolumeSet);
    case DWG_AEC_TYPE_AECCDbCFDBVolumeSurface:
      return sizeof (Dwg_AECCDbCFDBVolumeSurface);
    case DWG_AEC_TYPE_AECCDbCSVGrid:
      return sizeof (Dwg_AECCDbCSVGrid);
    case DWG_AEC_TYPE_AECCDbCSVViewportConfig:
      return sizeof (Dwg_AECCDbCSVViewportConfig);
    case DWG_AEC_TYPE_AECCDbCantBandLabeling:
      return sizeof (Dwg_AECCDbCantBandLabeling);
    case DWG_AEC_TYPE_AECCDbCantDiagram:
      return sizeof (Dwg_AECCDbCantDiagram);
    case DWG_AEC_TYPE_AECCDbCatchmentArea:
      return sizeof (Dwg_AECCDbCatchmentArea);
    case DWG_AEC_TYPE_AECCDbCatchmentAreaGroup:
      return sizeof (Dwg_AECCDbCatchmentAreaGroup);
    case DWG_AEC_TYPE_AECCDbCatchmentAreaGroups:
      return sizeof (Dwg_AECCDbCatchmentAreaGroups);
    case DWG_AEC_TYPE_AECCDbCatchmentAreaLabel:
      return sizeof (Dwg_AECCDbCatchmentAreaLabel);
    case DWG_AEC_TYPE_AECCDbCatchmentAreaStyle:
      return sizeof (Dwg_AECCDbCatchmentAreaStyle);
    case DWG_AEC_TYPE_AECCDbCivilViewportConfig:
      return sizeof (Dwg_AECCDbCivilViewportConfig);
    case DWG_AEC_TYPE_AECCDbClassFolderNode:
      return sizeof (Dwg_AECCDbClassFolderNode);
    case DWG_AEC_TYPE_AECCDbClassNode:
      return sizeof (Dwg_AECCDbClassNode);
    case DWG_AEC_TYPE_AECCDbCogoBandLabeling:
      return sizeof (Dwg_AECCDbCogoBandLabeling);
    case DWG_AEC_TYPE_AECCDbCogoPoint:
      return sizeof (Dwg_AECCDbCogoPoint);
    case DWG_AEC_TYPE_AECCDbCorridor:
      return sizeof (Dwg_AECCDbCorridor);
    case DWG_AEC_TYPE_AECCDbCorridorStyle:
      return sizeof (Dwg_AECCDbCorridorStyle);
    case DWG_AEC_TYPE_AECCDbCrossingPipeProfileLabel:
      return sizeof (Dwg_AECCDbCrossingPipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbCrossingPressurePipeProfileLabel:
      return sizeof (Dwg_AECCDbCrossingPressurePipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbCurveScheduleTable:
      return sizeof (Dwg_AECCDbCurveScheduleTable);
    case DWG_AEC_TYPE_AECCDbDictRecord:
      return sizeof (Dwg_AECCDbDictRecord);
    case DWG_AEC_TYPE_AECCDbDispRep:
      return sizeof (Dwg_AECCDbDispRep);
    case DWG_AEC_TYPE_AECCDbDispRepAppurtenance:
      return sizeof (Dwg_AECCDbDispRepAppurtenance);
    case DWG_AEC_TYPE_AECCDbDispRepAppurtenanceCSV:
      return sizeof (Dwg_AECCDbDispRepAppurtenanceCSV);
    case DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLine:
      return sizeof (Dwg_AECCDbDispRepAutoCorridorFeatureLine);
    case DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLineProfile:
      return sizeof (Dwg_AECCDbDispRepAutoCorridorFeatureLineProfile);
    case DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLineSection:
      return sizeof (Dwg_AECCDbDispRepAutoCorridorFeatureLineSection);
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLine:
      return sizeof (Dwg_AECCDbDispRepAutoFeatureLine);
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineCSV:
      return sizeof (Dwg_AECCDbDispRepAutoFeatureLineCSV);
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineProfile:
      return sizeof (Dwg_AECCDbDispRepAutoFeatureLineProfile);
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineSection:
      return sizeof (Dwg_AECCDbDispRepAutoFeatureLineSection);
    case DWG_AEC_TYPE_AECCDbDispRepBSUtilConnector:
      return sizeof (Dwg_AECCDbDispRepBSUtilConnector);
    case DWG_AEC_TYPE_AECCDbDispRepBuildingSite:
      return sizeof (Dwg_AECCDbDispRepBuildingSite);
    case DWG_AEC_TYPE_AECCDbDispRepCSVStationSlider:
      return sizeof (Dwg_AECCDbDispRepCSVStationSlider);
    case DWG_AEC_TYPE_AECCDbDispRepCantDiagram:
      return sizeof (Dwg_AECCDbDispRepCantDiagram);
    case DWG_AEC_TYPE_AECCDbDispRepCatchmentArea:
      return sizeof (Dwg_AECCDbDispRepCatchmentArea);
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLine:
      return sizeof (Dwg_AECCDbDispRepFeatureLine);
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLineCSV:
      return sizeof (Dwg_AECCDbDispRepFeatureLineCSV);
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLineProfile:
      return sizeof (Dwg_AECCDbDispRepFeatureLineProfile);
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLineSection:
      return sizeof (Dwg_AECCDbDispRepFeatureLineSection);
    case DWG_AEC_TYPE_AECCDbDispRepFitting:
      return sizeof (Dwg_AECCDbDispRepFitting);
    case DWG_AEC_TYPE_AECCDbDispRepFittingCSV:
      return sizeof (Dwg_AECCDbDispRepFittingCSV);
    case DWG_AEC_TYPE_AECCDbDispRepGrading:
      return sizeof (Dwg_AECCDbDispRepGrading);
    case DWG_AEC_TYPE_AECCDbDispRepGraph:
      return sizeof (Dwg_AECCDbDispRepGraph);
    case DWG_AEC_TYPE_AECCDbDispRepGraphCrossSection:
      return sizeof (Dwg_AECCDbDispRepGraphCrossSection);
    case DWG_AEC_TYPE_AECCDbDispRepGraphMassHaulView:
      return sizeof (Dwg_AECCDbDispRepGraphMassHaulView);
    case DWG_AEC_TYPE_AECCDbDispRepGraphProfile:
      return sizeof (Dwg_AECCDbDispRepGraphProfile);
    case DWG_AEC_TYPE_AECCDbDispRepGraphProfileNetworkPart:
      return sizeof (Dwg_AECCDbDispRepGraphProfileNetworkPart);
    case DWG_AEC_TYPE_AECCDbDispRepGraphProfilePressurePart:
      return sizeof (Dwg_AECCDbDispRepGraphProfilePressurePart);
    case DWG_AEC_TYPE_AECCDbDispRepHydroRegion:
      return sizeof (Dwg_AECCDbDispRepHydroRegion);
    case DWG_AEC_TYPE_AECCDbDispRepInterference:
      return sizeof (Dwg_AECCDbDispRepInterference);
    case DWG_AEC_TYPE_AECCDbDispRepInterferenceCSV:
      return sizeof (Dwg_AECCDbDispRepInterferenceCSV);
    case DWG_AEC_TYPE_AECCDbDispRepInterferenceCheck:
      return sizeof (Dwg_AECCDbDispRepInterferenceCheck);
    case DWG_AEC_TYPE_AECCDbDispRepIntersection:
      return sizeof (Dwg_AECCDbDispRepIntersection);
    case DWG_AEC_TYPE_AECCDbDispRepMassHaulLine:
      return sizeof (Dwg_AECCDbDispRepMassHaulLine);
    case DWG_AEC_TYPE_AECCDbDispRepMatchLine:
      return sizeof (Dwg_AECCDbDispRepMatchLine);
    case DWG_AEC_TYPE_AECCDbDispRepMaterialSection:
      return sizeof (Dwg_AECCDbDispRepMaterialSection);
    case DWG_AEC_TYPE_AECCDbDispRepNetwork:
      return sizeof (Dwg_AECCDbDispRepNetwork);
    case DWG_AEC_TYPE_AECCDbDispRepPipe:
      return sizeof (Dwg_AECCDbDispRepPipe);
    case DWG_AEC_TYPE_AECCDbDispRepPipeCSV:
      return sizeof (Dwg_AECCDbDispRepPipeCSV);
    case DWG_AEC_TYPE_AECCDbDispRepPressurePartCSV:
      return sizeof (Dwg_AECCDbDispRepPressurePartCSV);
    case DWG_AEC_TYPE_AECCDbDispRepPressurePipe:
      return sizeof (Dwg_AECCDbDispRepPressurePipe);
    case DWG_AEC_TYPE_AECCDbDispRepPressurePipeCSV:
      return sizeof (Dwg_AECCDbDispRepPressurePipeCSV);
    case DWG_AEC_TYPE_AECCDbDispRepPressurePipeNetwork:
      return sizeof (Dwg_AECCDbDispRepPressurePipeNetwork);
    case DWG_AEC_TYPE_AECCDbDispRepProfileCrossing:
      return sizeof (Dwg_AECCDbDispRepProfileCrossing);
    case DWG_AEC_TYPE_AECCDbDispRepProfileProjection:
      return sizeof (Dwg_AECCDbDispRepProfileProjection);
    case DWG_AEC_TYPE_AECCDbDispRepQuantityTakeoffAggregateTable:
      return sizeof (Dwg_AECCDbDispRepQuantityTakeoffAggregateTable);
    case DWG_AEC_TYPE_AECCDbDispRepRehabWarningMarker:
      return sizeof (Dwg_AECCDbDispRepRehabWarningMarker);
    case DWG_AEC_TYPE_AECCDbDispRepSampleLine:
      return sizeof (Dwg_AECCDbDispRepSampleLine);
    case DWG_AEC_TYPE_AECCDbDispRepSampleLineGroup:
      return sizeof (Dwg_AECCDbDispRepSampleLineGroup);
    case DWG_AEC_TYPE_AECCDbDispRepSection:
      return sizeof (Dwg_AECCDbDispRepSection);
    case DWG_AEC_TYPE_AECCDbDispRepSectionCorridor:
      return sizeof (Dwg_AECCDbDispRepSectionCorridor);
    case DWG_AEC_TYPE_AECCDbDispRepSectionPipeNetwork:
      return sizeof (Dwg_AECCDbDispRepSectionPipeNetwork);
    case DWG_AEC_TYPE_AECCDbDispRepSectionPressurePipeNetwork:
      return sizeof (Dwg_AECCDbDispRepSectionPressurePipeNetwork);
    case DWG_AEC_TYPE_AECCDbDispRepSectionProjection:
      return sizeof (Dwg_AECCDbDispRepSectionProjection);
    case DWG_AEC_TYPE_AECCDbDispRepSectionViewQuantityTakeoffTable:
      return sizeof (Dwg_AECCDbDispRepSectionViewQuantityTakeoffTable);
    case DWG_AEC_TYPE_AECCDbDispRepSheet:
      return sizeof (Dwg_AECCDbDispRepSheet);
    case DWG_AEC_TYPE_AECCDbDispRepStructure:
      return sizeof (Dwg_AECCDbDispRepStructure);
    case DWG_AEC_TYPE_AECCDbDispRepStructureCSV:
      return sizeof (Dwg_AECCDbDispRepStructureCSV);
    case DWG_AEC_TYPE_AECCDbDispRepSuperelevationDiagram:
      return sizeof (Dwg_AECCDbDispRepSuperelevationDiagram);
    case DWG_AEC_TYPE_AECCDbDispRepSurface:
      return sizeof (Dwg_AECCDbDispRepSurface);
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceGrid:
      return sizeof (Dwg_AECCDbDispRepSurfaceGrid);
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceGridCSV:
      return sizeof (Dwg_AECCDbDispRepSurfaceGridCSV);
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceTin:
      return sizeof (Dwg_AECCDbDispRepSurfaceTin);
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceTinCSV:
      return sizeof (Dwg_AECCDbDispRepSurfaceTinCSV);
    case DWG_AEC_TYPE_AECCDbDispRepVAlignment:
      return sizeof (Dwg_AECCDbDispRepVAlignment);
    case DWG_AEC_TYPE_AECCDbDispRepVAlignmentCSV:
      return sizeof (Dwg_AECCDbDispRepVAlignmentCSV);
    case DWG_AEC_TYPE_AECCDbDispRepViewFrame:
      return sizeof (Dwg_AECCDbDispRepViewFrame);
    case DWG_AEC_TYPE_AECCDbDistanceBandLabeling:
      return sizeof (Dwg_AECCDbDistanceBandLabeling);
    case DWG_AEC_TYPE_AECCDbEntity:
      return sizeof (Dwg_AECCDbEntity);
    case DWG_AEC_TYPE_AECCDbExternalDataReference:
      return sizeof (Dwg_AECCDbExternalDataReference);
    case DWG_AEC_TYPE_AECCDbExternalDataReferencesNode:
      return sizeof (Dwg_AECCDbExternalDataReferencesNode);
    case DWG_AEC_TYPE_AECCDbFace:
      return sizeof (Dwg_AECCDbFace);
    case DWG_AEC_TYPE_AECCDbFaceScheduleTable:
      return sizeof (Dwg_AECCDbFaceScheduleTable);
    case DWG_AEC_TYPE_AECCDbFeature:
      return sizeof (Dwg_AECCDbFeature);
    case DWG_AEC_TYPE_AECCDbFeatureLabel:
      return sizeof (Dwg_AECCDbFeatureLabel);
    case DWG_AEC_TYPE_AECCDbFeatureLine:
      return sizeof (Dwg_AECCDbFeatureLine);
    case DWG_AEC_TYPE_AECCDbFeatureLineStyle:
      return sizeof (Dwg_AECCDbFeatureLineStyle);
    case DWG_AEC_TYPE_AECCDbFeatureStyle:
      return sizeof (Dwg_AECCDbFeatureStyle);
    case DWG_AEC_TYPE_AECCDbFitting:
      return sizeof (Dwg_AECCDbFitting);
    case DWG_AEC_TYPE_AECCDbFittingLabel:
      return sizeof (Dwg_AECCDbFittingLabel);
    case DWG_AEC_TYPE_AECCDbFittingProfileLabel:
      return sizeof (Dwg_AECCDbFittingProfileLabel);
    case DWG_AEC_TYPE_AECCDbFittingStyle:
      return sizeof (Dwg_AECCDbFittingStyle);
    case DWG_AEC_TYPE_AECCDbFlowSegmentLabel:
      return sizeof (Dwg_AECCDbFlowSegmentLabel);
    case DWG_AEC_TYPE_AECCDbFormatManagerObject:
      return sizeof (Dwg_AECCDbFormatManagerObject);
    case DWG_AEC_TYPE_AECCDbGeneralLabel:
      return sizeof (Dwg_AECCDbGeneralLabel);
    case DWG_AEC_TYPE_AECCDbGeo:
      return sizeof (Dwg_AECCDbGeo);
    case DWG_AEC_TYPE_AECCDbGeo_aec:
      return sizeof (Dwg_AECCDbGeo_aec);
    case DWG_AEC_TYPE_AECCDbGrading:
      return sizeof (Dwg_AECCDbGrading);
    case DWG_AEC_TYPE_AECCDbGradingCriteria:
      return sizeof (Dwg_AECCDbGradingCriteria);
    case DWG_AEC_TYPE_AECCDbGradingCriteriaSet:
      return sizeof (Dwg_AECCDbGradingCriteriaSet);
    case DWG_AEC_TYPE_AECCDbGradingGroup:
      return sizeof (Dwg_AECCDbGradingGroup);
    case DWG_AEC_TYPE_AECCDbGradingStyle:
      return sizeof (Dwg_AECCDbGradingStyle);
    case DWG_AEC_TYPE_AECCDbGraph:
      return sizeof (Dwg_AECCDbGraph);
    case DWG_AEC_TYPE_AECCDbGraphBandStyleSet:
      return sizeof (Dwg_AECCDbGraphBandStyleSet);
    case DWG_AEC_TYPE_AECCDbGraphCrossSection:
      return sizeof (Dwg_AECCDbGraphCrossSection);
    case DWG_AEC_TYPE_AECCDbGraphMassHaulView:
      return sizeof (Dwg_AECCDbGraphMassHaulView);
    case DWG_AEC_TYPE_AECCDbGraphProfile:
      return sizeof (Dwg_AECCDbGraphProfile);
    case DWG_AEC_TYPE_AECCDbGraphProfileBandStyleSet:
      return sizeof (Dwg_AECCDbGraphProfileBandStyleSet);
    case DWG_AEC_TYPE_AECCDbGraphProfileNetworkPart:
      return sizeof (Dwg_AECCDbGraphProfileNetworkPart);
    case DWG_AEC_TYPE_AECCDbGraphProfilePressurePart:
      return sizeof (Dwg_AECCDbGraphProfilePressurePart);
    case DWG_AEC_TYPE_AECCDbGraphProfileStylePipeNetworkBand:
      return sizeof (Dwg_AECCDbGraphProfileStylePipeNetworkBand);
    case DWG_AEC_TYPE_AECCDbGraphProfileStylePressureNetworkBand:
      return sizeof (Dwg_AECCDbGraphProfileStylePressureNetworkBand);
    case DWG_AEC_TYPE_AECCDbGraphSectionBandStyleSet:
      return sizeof (Dwg_AECCDbGraphSectionBandStyleSet);
    case DWG_AEC_TYPE_AECCDbGraphStyle:
      return sizeof (Dwg_AECCDbGraphStyle);
    case DWG_AEC_TYPE_AECCDbGraphStyleBands:
      return sizeof (Dwg_AECCDbGraphStyleBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleCant:
      return sizeof (Dwg_AECCDbGraphStyleCant);
    case DWG_AEC_TYPE_AECCDbGraphStyleCantBands:
      return sizeof (Dwg_AECCDbGraphStyleCantBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleCogoBands:
      return sizeof (Dwg_AECCDbGraphStyleCogoBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleCrossSection:
      return sizeof (Dwg_AECCDbGraphStyleCrossSection);
    case DWG_AEC_TYPE_AECCDbGraphStyleHorGeometryBands:
      return sizeof (Dwg_AECCDbGraphStyleHorGeometryBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleMassHaulView:
      return sizeof (Dwg_AECCDbGraphStyleMassHaulView);
    case DWG_AEC_TYPE_AECCDbGraphStyleProfile:
      return sizeof (Dwg_AECCDbGraphStyleProfile);
    case DWG_AEC_TYPE_AECCDbGraphStyleProfileBands:
      return sizeof (Dwg_AECCDbGraphStyleProfileBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleProfileDataBands:
      return sizeof (Dwg_AECCDbGraphStyleProfileDataBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleRoadDesignBands:
      return sizeof (Dwg_AECCDbGraphStyleRoadDesignBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionBands:
      return sizeof (Dwg_AECCDbGraphStyleSectionBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionDataBands:
      return sizeof (Dwg_AECCDbGraphStyleSectionDataBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionRoadSurfaceBands:
      return sizeof (Dwg_AECCDbGraphStyleSectionRoadSurfaceBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionalDataBands:
      return sizeof (Dwg_AECCDbGraphStyleSectionalDataBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleSpeedBands:
      return sizeof (Dwg_AECCDbGraphStyleSpeedBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleSuperElevationBands:
      return sizeof (Dwg_AECCDbGraphStyleSuperElevationBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleSuperelevation:
      return sizeof (Dwg_AECCDbGraphStyleSuperelevation);
    case DWG_AEC_TYPE_AECCDbGraphStyleTwoAlignsDistanceBands:
      return sizeof (Dwg_AECCDbGraphStyleTwoAlignsDistanceBands);
    case DWG_AEC_TYPE_AECCDbGraphStyleVertGeometryBands:
      return sizeof (Dwg_AECCDbGraphStyleVertGeometryBands);
    case DWG_AEC_TYPE_AECCDbHorizontalGeometryBandLabeling:
      return sizeof (Dwg_AECCDbHorizontalGeometryBandLabeling);
    case DWG_AEC_TYPE_AECCDbImportStormSewerDefaults:
      return sizeof (Dwg_AECCDbImportStormSewerDefaults);
    case DWG_AEC_TYPE_AECCDbInterference:
      return sizeof (Dwg_AECCDbInterference);
    case DWG_AEC_TYPE_AECCDbInterferenceCheck:
      return sizeof (Dwg_AECCDbInterferenceCheck);
    case DWG_AEC_TYPE_AECCDbInterferenceStyle:
      return sizeof (Dwg_AECCDbInterferenceStyle);
    case DWG_AEC_TYPE_AECCDbInternalPointsAPI:
      return sizeof (Dwg_AECCDbInternalPointsAPI);
    case DWG_AEC_TYPE_AECCDbIntersection:
      return sizeof (Dwg_AECCDbIntersection);
    case DWG_AEC_TYPE_AECCDbIntersectionBase:
      return sizeof (Dwg_AECCDbIntersectionBase);
    case DWG_AEC_TYPE_AECCDbIntersectionBaseStyle:
      return sizeof (Dwg_AECCDbIntersectionBaseStyle);
    case DWG_AEC_TYPE_AECCDbIntersectionLocationLabel:
      return sizeof (Dwg_AECCDbIntersectionLocationLabel);
    case DWG_AEC_TYPE_AECCDbIntersectionStyle:
      return sizeof (Dwg_AECCDbIntersectionStyle);
    case DWG_AEC_TYPE_AECCDbLabel:
      return sizeof (Dwg_AECCDbLabel);
    case DWG_AEC_TYPE_AECCDbLabelNode:
      return sizeof (Dwg_AECCDbLabelNode);
    case DWG_AEC_TYPE_AECCDbLabelStyle:
      return sizeof (Dwg_AECCDbLabelStyle);
    case DWG_AEC_TYPE_AECCDbLabelStyleBlock:
      return sizeof (Dwg_AECCDbLabelStyleBlock);
    case DWG_AEC_TYPE_AECCDbLabelStyleCollector:
      return sizeof (Dwg_AECCDbLabelStyleCollector);
    case DWG_AEC_TYPE_AECCDbLabelStyleCollector_Component:
      return sizeof (Dwg_AECCDbLabelStyleCollector_Component);
    case DWG_AEC_TYPE_AECCDbLabelStyleRadialLine:
      return sizeof (Dwg_AECCDbLabelStyleRadialLine);
    case DWG_AEC_TYPE_AECCDbLabelStyleText:
      return sizeof (Dwg_AECCDbLabelStyleText);
    case DWG_AEC_TYPE_AECCDbLabelStyleTextIterator:
      return sizeof (Dwg_AECCDbLabelStyleTextIterator);
    case DWG_AEC_TYPE_AECCDbLabelStyleTextIteratorCurveOrSpiral:
      return sizeof (Dwg_AECCDbLabelStyleTextIteratorCurveOrSpiral);
    case DWG_AEC_TYPE_AECCDbLabelStyleTextPropFieldObject:
      return sizeof (Dwg_AECCDbLabelStyleTextPropFieldObject);
    case DWG_AEC_TYPE_AECCDbLabelStyleTick:
      return sizeof (Dwg_AECCDbLabelStyleTick);
    case DWG_AEC_TYPE_AECCDbLabelStyleVectorArrow:
      return sizeof (Dwg_AECCDbLabelStyleVectorArrow);
    case DWG_AEC_TYPE_AECCDbLabeling:
      return sizeof (Dwg_AECCDbLabeling);
    case DWG_AEC_TYPE_AECCDbLegendScheduleTable:
      return sizeof (Dwg_AECCDbLegendScheduleTable);
    case DWG_AEC_TYPE_AECCDbLegendScheduleTableStyle:
      return sizeof (Dwg_AECCDbLegendScheduleTableStyle);
    case DWG_AEC_TYPE_AECCDbLocalCoordSys:
      return sizeof (Dwg_AECCDbLocalCoordSys);
    case DWG_AEC_TYPE_AECCDbLotLine:
      return sizeof (Dwg_AECCDbLotLine);
    case DWG_AEC_TYPE_AECCDbLotLineScheduleTable:
      return sizeof (Dwg_AECCDbLotLineScheduleTable);
    case DWG_AEC_TYPE_AECCDbMapcheck:
      return sizeof (Dwg_AECCDbMapcheck);
    case DWG_AEC_TYPE_AECCDbMarkerStyle:
      return sizeof (Dwg_AECCDbMarkerStyle);
    case DWG_AEC_TYPE_AECCDbMarkerStyleBlockMap:
      return sizeof (Dwg_AECCDbMarkerStyleBlockMap);
    case DWG_AEC_TYPE_AECCDbMassHaulLine:
      return sizeof (Dwg_AECCDbMassHaulLine);
    case DWG_AEC_TYPE_AECCDbMassHaulLineStyle:
      return sizeof (Dwg_AECCDbMassHaulLineStyle);
    case DWG_AEC_TYPE_AECCDbMatchLine:
      return sizeof (Dwg_AECCDbMatchLine);
    case DWG_AEC_TYPE_AECCDbMatchLineLabeling:
      return sizeof (Dwg_AECCDbMatchLineLabeling);
    case DWG_AEC_TYPE_AECCDbMatchLineStyle:
      return sizeof (Dwg_AECCDbMatchLineStyle);
    case DWG_AEC_TYPE_AECCDbMaterialSection:
      return sizeof (Dwg_AECCDbMaterialSection);
    case DWG_AEC_TYPE_AECCDbMaterialStyle:
      return sizeof (Dwg_AECCDbMaterialStyle);
    case DWG_AEC_TYPE_AECCDbNameTemplatesNode:
      return sizeof (Dwg_AECCDbNameTemplatesNode);
    case DWG_AEC_TYPE_AECCDbNameTemplatesRoot:
      return sizeof (Dwg_AECCDbNameTemplatesRoot);
    case DWG_AEC_TYPE_AECCDbNetwork:
      return sizeof (Dwg_AECCDbNetwork);
    case DWG_AEC_TYPE_AECCDbNetworkBase:
      return sizeof (Dwg_AECCDbNetworkBase);
    case DWG_AEC_TYPE_AECCDbNetworkCatalogDef:
      return sizeof (Dwg_AECCDbNetworkCatalogDef);
    case DWG_AEC_TYPE_AECCDbNetworkPart:
      return sizeof (Dwg_AECCDbNetworkPart);
    case DWG_AEC_TYPE_AECCDbNetworkPartConnector:
      return sizeof (Dwg_AECCDbNetworkPartConnector);
    case DWG_AEC_TYPE_AECCDbNetworkPartDef:
      return sizeof (Dwg_AECCDbNetworkPartDef);
    case DWG_AEC_TYPE_AECCDbNetworkPartRules:
      return sizeof (Dwg_AECCDbNetworkPartRules);
    case DWG_AEC_TYPE_AECCDbNetworkPipeRunsDataObject:
      return sizeof (Dwg_AECCDbNetworkPipeRunsDataObject);
    case DWG_AEC_TYPE_AECCDbNetworkPipeRunsDataObject_VariantBucket:
      return sizeof (Dwg_AECCDbNetworkPipeRunsDataObject_VariantBucket);
    case DWG_AEC_TYPE_AECCDbNetworkRule:
      return sizeof (Dwg_AECCDbNetworkRule);
    case DWG_AEC_TYPE_AECCDbNetworkState:
      return sizeof (Dwg_AECCDbNetworkState);
    case DWG_AEC_TYPE_AECCDbNoteLabel:
      return sizeof (Dwg_AECCDbNoteLabel);
    case DWG_AEC_TYPE_AECCDbObject:
      return sizeof (Dwg_AECCDbObject);
    case DWG_AEC_TYPE_AECCDbObjectIdNotificationData:
      return sizeof (Dwg_AECCDbObjectIdNotificationData);
    case DWG_AEC_TYPE_AECCDbOffsetAlignmentInfo:
      return sizeof (Dwg_AECCDbOffsetAlignmentInfo);
    case DWG_AEC_TYPE_AECCDbOffsetElevLabel:
      return sizeof (Dwg_AECCDbOffsetElevLabel);
    case DWG_AEC_TYPE_AECCDbPG:
      return sizeof (Dwg_AECCDbPG);
    case DWG_AEC_TYPE_AECCDbParcelFaceLabel:
      return sizeof (Dwg_AECCDbParcelFaceLabel);
    case DWG_AEC_TYPE_AECCDbParcelNode:
      return sizeof (Dwg_AECCDbParcelNode);
    case DWG_AEC_TYPE_AECCDbParcelSegmentLabel:
      return sizeof (Dwg_AECCDbParcelSegmentLabel);
    case DWG_AEC_TYPE_AECCDbParcelSegmentTable:
      return sizeof (Dwg_AECCDbParcelSegmentTable);
    case DWG_AEC_TYPE_AECCDbParcelStyle:
      return sizeof (Dwg_AECCDbParcelStyle);
    case DWG_AEC_TYPE_AECCDbPartFamilyItem:
      return sizeof (Dwg_AECCDbPartFamilyItem);
    case DWG_AEC_TYPE_AECCDbPartList:
      return sizeof (Dwg_AECCDbPartList);
    case DWG_AEC_TYPE_AECCDbPartProfileLabel:
      return sizeof (Dwg_AECCDbPartProfileLabel);
    case DWG_AEC_TYPE_AECCDbPartPropertyMappings:
      return sizeof (Dwg_AECCDbPartPropertyMappings);
    case DWG_AEC_TYPE_AECCDbPartSectionLabel:
      return sizeof (Dwg_AECCDbPartSectionLabel);
    case DWG_AEC_TYPE_AECCDbPartSizeFilter:
      return sizeof (Dwg_AECCDbPartSizeFilter);
    case DWG_AEC_TYPE_AECCDbPipe:
      return sizeof (Dwg_AECCDbPipe);
    case DWG_AEC_TYPE_AECCDbPipeAndStructureTable:
      return sizeof (Dwg_AECCDbPipeAndStructureTable);
    case DWG_AEC_TYPE_AECCDbPipeLabel:
      return sizeof (Dwg_AECCDbPipeLabel);
    case DWG_AEC_TYPE_AECCDbPipeNetworkBandLabeling:
      return sizeof (Dwg_AECCDbPipeNetworkBandLabeling);
    case DWG_AEC_TYPE_AECCDbPipeProfileLabel:
      return sizeof (Dwg_AECCDbPipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbPipeProfileLabelBase:
      return sizeof (Dwg_AECCDbPipeProfileLabelBase);
    case DWG_AEC_TYPE_AECCDbPipeRules:
      return sizeof (Dwg_AECCDbPipeRules);
    case DWG_AEC_TYPE_AECCDbPipeSectionLabel:
      return sizeof (Dwg_AECCDbPipeSectionLabel);
    case DWG_AEC_TYPE_AECCDbPipeStyle:
      return sizeof (Dwg_AECCDbPipeStyle);
    case DWG_AEC_TYPE_AECCDbPipeStyleBase:
      return sizeof (Dwg_AECCDbPipeStyleBase);
    case DWG_AEC_TYPE_AECCDbPipeStyleExtension:
      return sizeof (Dwg_AECCDbPipeStyleExtension);
    case DWG_AEC_TYPE_AECCDbPointCloudData:
      return sizeof (Dwg_AECCDbPointCloudData);
    case DWG_AEC_TYPE_AECCDbPointCloudDataImpl:
      return sizeof (Dwg_AECCDbPointCloudDataImpl);
    case DWG_AEC_TYPE_AECCDbPointCloudStyle:
      return sizeof (Dwg_AECCDbPointCloudStyle);
    case DWG_AEC_TYPE_AECCDbPointDescKey2:
      return sizeof (Dwg_AECCDbPointDescKey2);
    case DWG_AEC_TYPE_AECCDbPointDescKeySet:
      return sizeof (Dwg_AECCDbPointDescKeySet);
    case DWG_AEC_TYPE_AECCDbPointDescKeySetsNode:
      return sizeof (Dwg_AECCDbPointDescKeySetsNode);
    case DWG_AEC_TYPE_AECCDbPointGroup:
      return sizeof (Dwg_AECCDbPointGroup);
    case DWG_AEC_TYPE_AECCDbPointGroupsNode:
      return sizeof (Dwg_AECCDbPointGroupsNode);
    case DWG_AEC_TYPE_AECCDbPointScheduleTable:
      return sizeof (Dwg_AECCDbPointScheduleTable);
    case DWG_AEC_TYPE_AECCDbPointStyle:
      return sizeof (Dwg_AECCDbPointStyle);
    case DWG_AEC_TYPE_AECCDbPointsNode:
      return sizeof (Dwg_AECCDbPointsNode);
    case DWG_AEC_TYPE_AECCDbPressureNetworkBandLabeling:
      return sizeof (Dwg_AECCDbPressureNetworkBandLabeling);
    case DWG_AEC_TYPE_AECCDbPressurePart:
      return sizeof (Dwg_AECCDbPressurePart);
    case DWG_AEC_TYPE_AECCDbPressurePartLabel:
      return sizeof (Dwg_AECCDbPressurePartLabel);
    case DWG_AEC_TYPE_AECCDbPressurePartList:
      return sizeof (Dwg_AECCDbPressurePartList);
    case DWG_AEC_TYPE_AECCDbPressurePartProfileLabel:
      return sizeof (Dwg_AECCDbPressurePartProfileLabel);
    case DWG_AEC_TYPE_AECCDbPressurePartSectionLabel:
      return sizeof (Dwg_AECCDbPressurePartSectionLabel);
    case DWG_AEC_TYPE_AECCDbPressurePartTable:
      return sizeof (Dwg_AECCDbPressurePartTable);
    case DWG_AEC_TYPE_AECCDbPressurePipe:
      return sizeof (Dwg_AECCDbPressurePipe);
    case DWG_AEC_TYPE_AECCDbPressurePipeLabel:
      return sizeof (Dwg_AECCDbPressurePipeLabel);
    case DWG_AEC_TYPE_AECCDbPressurePipeNetwork:
      return sizeof (Dwg_AECCDbPressurePipeNetwork);
    case DWG_AEC_TYPE_AECCDbPressurePipeProfileLabel:
      return sizeof (Dwg_AECCDbPressurePipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbPressurePipeProfileLabelBase:
      return sizeof (Dwg_AECCDbPressurePipeProfileLabelBase);
    case DWG_AEC_TYPE_AECCDbPressurePipeSectionLabel:
      return sizeof (Dwg_AECCDbPressurePipeSectionLabel);
    case DWG_AEC_TYPE_AECCDbPressurePipeStyle:
      return sizeof (Dwg_AECCDbPressurePipeStyle);
    case DWG_AEC_TYPE_AECCDbProfileBandLabeling:
      return sizeof (Dwg_AECCDbProfileBandLabeling);
    case DWG_AEC_TYPE_AECCDbProfileBandStyleSetData:
      return sizeof (Dwg_AECCDbProfileBandStyleSetData);
    case DWG_AEC_TYPE_AECCDbProfileCrossing:
      return sizeof (Dwg_AECCDbProfileCrossing);
    case DWG_AEC_TYPE_AECCDbProfileCrossingLabel:
      return sizeof (Dwg_AECCDbProfileCrossingLabel);
    case DWG_AEC_TYPE_AECCDbProfileDataBandLabeling:
      return sizeof (Dwg_AECCDbProfileDataBandLabeling);
    case DWG_AEC_TYPE_AECCDbProfileProjection:
      return sizeof (Dwg_AECCDbProfileProjection);
    case DWG_AEC_TYPE_AECCDbProfileProjectionLabel:
      return sizeof (Dwg_AECCDbProfileProjectionLabel);
    case DWG_AEC_TYPE_AECCDbProfileSectionEntityStyle:
      return sizeof (Dwg_AECCDbProfileSectionEntityStyle);
    case DWG_AEC_TYPE_AECCDbProfileViewDepthLabel:
      return sizeof (Dwg_AECCDbProfileViewDepthLabel);
    case DWG_AEC_TYPE_AECCDbQuantityTakeoffAggregateTable:
      return sizeof (Dwg_AECCDbQuantityTakeoffAggregateTable);
    case DWG_AEC_TYPE_AECCDbQuantityTakeoffCriteria:
      return sizeof (Dwg_AECCDbQuantityTakeoffCriteria);
    case DWG_AEC_TYPE_AECCDbQuantityTakeoffCriteria_MaterialDefs:
      return sizeof (Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs);
    case DWG_AEC_TYPE_AECCDbQueryStatement:
      return sizeof (Dwg_AECCDbQueryStatement);
    case DWG_AEC_TYPE_AECCDbReferencedItemHost:
      return sizeof (Dwg_AECCDbReferencedItemHost);
    case DWG_AEC_TYPE_AECCDbReferencedStyleCache:
      return sizeof (Dwg_AECCDbReferencedStyleCache);
    case DWG_AEC_TYPE_AECCDbReferencedStyleInfoHost:
      return sizeof (Dwg_AECCDbReferencedStyleInfoHost);
    case DWG_AEC_TYPE_AECCDbReferencedStyleInfoIndex:
      return sizeof (Dwg_AECCDbReferencedStyleInfoIndex);
    case DWG_AEC_TYPE_AECCDbReferencedTemplateHost:
      return sizeof (Dwg_AECCDbReferencedTemplateHost);
    case DWG_AEC_TYPE_AECCDbReferencedTemplateRecordList:
      return sizeof (Dwg_AECCDbReferencedTemplateRecordList);
    case DWG_AEC_TYPE_AECCDbRegionPersistentReactor:
      return sizeof (Dwg_AECCDbRegionPersistentReactor);
    case DWG_AEC_TYPE_AECCDbRoadwayLinkStyle:
      return sizeof (Dwg_AECCDbRoadwayLinkStyle);
    case DWG_AEC_TYPE_AECCDbRoadwayMarkerStyle:
      return sizeof (Dwg_AECCDbRoadwayMarkerStyle);
    case DWG_AEC_TYPE_AECCDbRoadwayShapeStyle:
      return sizeof (Dwg_AECCDbRoadwayShapeStyle);
    case DWG_AEC_TYPE_AECCDbRoadwayState:
      return sizeof (Dwg_AECCDbRoadwayState);
    case DWG_AEC_TYPE_AECCDbRoadwayStyleSet:
      return sizeof (Dwg_AECCDbRoadwayStyleSet);
    case DWG_AEC_TYPE_AECCDbRoadwayStyleSet_CustomStyles:
      return sizeof (Dwg_AECCDbRoadwayStyleSet_CustomStyles);
    case DWG_AEC_TYPE_AECCDbRoadwayStyleSet_Traits:
      return sizeof (Dwg_AECCDbRoadwayStyleSet_Traits);
    case DWG_AEC_TYPE_AECCDbRootSettingsNode:
      return sizeof (Dwg_AECCDbRootSettingsNode);
    case DWG_AEC_TYPE_AECCDbRuntimeState:
      return sizeof (Dwg_AECCDbRuntimeState);
    case DWG_AEC_TYPE_AECCDbSampleLine:
      return sizeof (Dwg_AECCDbSampleLine);
    case DWG_AEC_TYPE_AECCDbSampleLineGroup:
      return sizeof (Dwg_AECCDbSampleLineGroup);
    case DWG_AEC_TYPE_AECCDbSampleLineGroupStyle:
      return sizeof (Dwg_AECCDbSampleLineGroupStyle);
    case DWG_AEC_TYPE_AECCDbSampleLineLabeling:
      return sizeof (Dwg_AECCDbSampleLineLabeling);
    case DWG_AEC_TYPE_AECCDbSampleLineStyle:
      return sizeof (Dwg_AECCDbSampleLineStyle);
    case DWG_AEC_TYPE_AECCDbScheduleTable:
      return sizeof (Dwg_AECCDbScheduleTable);
    case DWG_AEC_TYPE_AECCDbScheduleTableStyle:
      return sizeof (Dwg_AECCDbScheduleTableStyle);
    case DWG_AEC_TYPE_AECCDbSection:
      return sizeof (Dwg_AECCDbSection);
    case DWG_AEC_TYPE_AECCDbSectionBandLabeling:
      return sizeof (Dwg_AECCDbSectionBandLabeling);
    case DWG_AEC_TYPE_AECCDbSectionBandStyleSetData:
      return sizeof (Dwg_AECCDbSectionBandStyleSetData);
    case DWG_AEC_TYPE_AECCDbSectionCorridor:
      return sizeof (Dwg_AECCDbSectionCorridor);
    case DWG_AEC_TYPE_AECCDbSectionCorridorPointLabeling:
      return sizeof (Dwg_AECCDbSectionCorridorPointLabeling);
    case DWG_AEC_TYPE_AECCDbSectionCrossingLabel:
      return sizeof (Dwg_AECCDbSectionCrossingLabel);
    case DWG_AEC_TYPE_AECCDbSectionDataBandLabeling:
      return sizeof (Dwg_AECCDbSectionDataBandLabeling);
    case DWG_AEC_TYPE_AECCDbSectionGradeBreakLabeling:
      return sizeof (Dwg_AECCDbSectionGradeBreakLabeling);
    case DWG_AEC_TYPE_AECCDbSectionLabeling:
      return sizeof (Dwg_AECCDbSectionLabeling);
    case DWG_AEC_TYPE_AECCDbSectionLabelsDlgTemplate:
      return sizeof (Dwg_AECCDbSectionLabelsDlgTemplate);
    case DWG_AEC_TYPE_AECCDbSectionMinorOffsetLabeling:
      return sizeof (Dwg_AECCDbSectionMinorOffsetLabeling);
    case DWG_AEC_TYPE_AECCDbSectionOffsetLabeling:
      return sizeof (Dwg_AECCDbSectionOffsetLabeling);
    case DWG_AEC_TYPE_AECCDbSectionPipeNetwork:
      return sizeof (Dwg_AECCDbSectionPipeNetwork);
    case DWG_AEC_TYPE_AECCDbSectionPressurePipeNetwork:
      return sizeof (Dwg_AECCDbSectionPressurePipeNetwork);
    case DWG_AEC_TYPE_AECCDbSectionProjection:
      return sizeof (Dwg_AECCDbSectionProjection);
    case DWG_AEC_TYPE_AECCDbSectionProjectionLabel:
      return sizeof (Dwg_AECCDbSectionProjectionLabel);
    case DWG_AEC_TYPE_AECCDbSectionSegmentBandLabeling:
      return sizeof (Dwg_AECCDbSectionSegmentBandLabeling);
    case DWG_AEC_TYPE_AECCDbSectionSegmentLabeling:
      return sizeof (Dwg_AECCDbSectionSegmentLabeling);
    case DWG_AEC_TYPE_AECCDbSectionStyle:
      return sizeof (Dwg_AECCDbSectionStyle);
    case DWG_AEC_TYPE_AECCDbSectionViewDepthLabel:
      return sizeof (Dwg_AECCDbSectionViewDepthLabel);
    case DWG_AEC_TYPE_AECCDbSectionViewQuantityTakeoffTable:
      return sizeof (Dwg_AECCDbSectionViewQuantityTakeoffTable);
    case DWG_AEC_TYPE_AECCDbSectionalDataBandLabeling:
      return sizeof (Dwg_AECCDbSectionalDataBandLabeling);
    case DWG_AEC_TYPE_AECCDbSettingsNode:
      return sizeof (Dwg_AECCDbSettingsNode);
    case DWG_AEC_TYPE_AECCDbSheet:
      return sizeof (Dwg_AECCDbSheet);
    case DWG_AEC_TYPE_AECCDbSheetStyle:
      return sizeof (Dwg_AECCDbSheetStyle);
    case DWG_AEC_TYPE_AECCDbSlopePatternStyle:
      return sizeof (Dwg_AECCDbSlopePatternStyle);
    case DWG_AEC_TYPE_AECCDbSpanningPipeLabel:
      return sizeof (Dwg_AECCDbSpanningPipeLabel);
    case DWG_AEC_TYPE_AECCDbSpanningPipeProfileLabel:
      return sizeof (Dwg_AECCDbSpanningPipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbSpeedBandLabeling:
      return sizeof (Dwg_AECCDbSpeedBandLabeling);
    case DWG_AEC_TYPE_AECCDbStaElevLabel:
      return sizeof (Dwg_AECCDbStaElevLabel);
    case DWG_AEC_TYPE_AECCDbStaOffsetLabel:
      return sizeof (Dwg_AECCDbStaOffsetLabel);
    case DWG_AEC_TYPE_AECCDbStationFormatStyle:
      return sizeof (Dwg_AECCDbStationFormatStyle);
    case DWG_AEC_TYPE_AECCDbStructure:
      return sizeof (Dwg_AECCDbStructure);
    case DWG_AEC_TYPE_AECCDbStructureLabel:
      return sizeof (Dwg_AECCDbStructureLabel);
    case DWG_AEC_TYPE_AECCDbStructureProfileLabel:
      return sizeof (Dwg_AECCDbStructureProfileLabel);
    case DWG_AEC_TYPE_AECCDbStructureRules:
      return sizeof (Dwg_AECCDbStructureRules);
    case DWG_AEC_TYPE_AECCDbStructureSectionLabel:
      return sizeof (Dwg_AECCDbStructureSectionLabel);
    case DWG_AEC_TYPE_AECCDbStructureStyle:
      return sizeof (Dwg_AECCDbStructureStyle);
    case DWG_AEC_TYPE_AECCDbStyle:
      return sizeof (Dwg_AECCDbStyle);
    case DWG_AEC_TYPE_AECCDbSubAssemblyStyle:
      return sizeof (Dwg_AECCDbSubAssemblyStyle);
    case DWG_AEC_TYPE_AECCDbSubassembly:
      return sizeof (Dwg_AECCDbSubassembly);
    case DWG_AEC_TYPE_AECCDbSuperElevationBandLabeling:
      return sizeof (Dwg_AECCDbSuperElevationBandLabeling);
    case DWG_AEC_TYPE_AECCDbSuperelevationDiagram:
      return sizeof (Dwg_AECCDbSuperelevationDiagram);
    case DWG_AEC_TYPE_AECCDbSurface:
      return sizeof (Dwg_AECCDbSurface);
    case DWG_AEC_TYPE_AECCDbSurfaceContourLabeling:
      return sizeof (Dwg_AECCDbSurfaceContourLabeling);
    case DWG_AEC_TYPE_AECCDbSurfaceElevLabel:
      return sizeof (Dwg_AECCDbSurfaceElevLabel);
    case DWG_AEC_TYPE_AECCDbSurfaceGrid:
      return sizeof (Dwg_AECCDbSurfaceGrid);
    case DWG_AEC_TYPE_AECCDbSurfaceSlopeLabel:
      return sizeof (Dwg_AECCDbSurfaceSlopeLabel);
    case DWG_AEC_TYPE_AECCDbSurfaceStyle:
      return sizeof (Dwg_AECCDbSurfaceStyle);
    case DWG_AEC_TYPE_AECCDbSurfaceTin:
      return sizeof (Dwg_AECCDbSurfaceTin);
    case DWG_AEC_TYPE_AECCDbSvFigure:
      return sizeof (Dwg_AECCDbSvFigure);
    case DWG_AEC_TYPE_AECCDbSvFigureLabel:
      return sizeof (Dwg_AECCDbSvFigureLabel);
    case DWG_AEC_TYPE_AECCDbSvFigureSegmentLabel:
      return sizeof (Dwg_AECCDbSvFigureSegmentLabel);
    case DWG_AEC_TYPE_AECCDbSvFigureStyle:
      return sizeof (Dwg_AECCDbSvFigureStyle);
    case DWG_AEC_TYPE_AECCDbSvNetwork:
      return sizeof (Dwg_AECCDbSvNetwork);
    case DWG_AEC_TYPE_AECCDbSvNetworkStyle:
      return sizeof (Dwg_AECCDbSvNetworkStyle);
    case DWG_AEC_TYPE_AECCDbTagManager:
      return sizeof (Dwg_AECCDbTagManager);
    case DWG_AEC_TYPE_AECCDbTreeNode:
      return sizeof (Dwg_AECCDbTreeNode);
    case DWG_AEC_TYPE_AECCDbTreeNodeCloneHelper:
      return sizeof (Dwg_AECCDbTreeNodeCloneHelper);
    case DWG_AEC_TYPE_AECCDbTrueSectionPipeNetwork:
      return sizeof (Dwg_AECCDbTrueSectionPipeNetwork);
    case DWG_AEC_TYPE_AECCDbUsedPropertySetPathHost:
      return sizeof (Dwg_AECCDbUsedPropertySetPathHost);
    case DWG_AEC_TYPE_AECCDbUserDefinedAttribute:
      return sizeof (Dwg_AECCDbUserDefinedAttribute);
    case DWG_AEC_TYPE_AECCDbUserDefinedAttributeClassification:
      return sizeof (Dwg_AECCDbUserDefinedAttributeClassification);
    case DWG_AEC_TYPE_AECCDbVAlignFixedArcHLPtInfos:
      return sizeof (Dwg_AECCDbVAlignFixedArcHLPtInfos);
    case DWG_AEC_TYPE_AECCDbVAlignFixedParabolaHLPtInfos:
      return sizeof (Dwg_AECCDbVAlignFixedParabolaHLPtInfos);
    case DWG_AEC_TYPE_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos:
      return sizeof (Dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos);
    case DWG_AEC_TYPE_AECCDbVAlignFloatTangentGradeLenInfos:
      return sizeof (Dwg_AECCDbVAlignFloatTangentGradeLenInfos);
    case DWG_AEC_TYPE_AECCDbVAlignFreeCircleInfos:
      return sizeof (Dwg_AECCDbVAlignFreeCircleInfos);
    case DWG_AEC_TYPE_AECCDbVAlignFreeCurveConstraintLockInfos:
      return sizeof (Dwg_AECCDbVAlignFreeCurveConstraintLockInfos);
    case DWG_AEC_TYPE_AECCDbVAlignFreeParabolaPassPtInfos:
      return sizeof (Dwg_AECCDbVAlignFreeParabolaPassPtInfos);
    case DWG_AEC_TYPE_AECCDbVAlignNotificationInfos:
      return sizeof (Dwg_AECCDbVAlignNotificationInfos);
    case DWG_AEC_TYPE_AECCDbVAlignStnLabelsDlgTemplate:
      return sizeof (Dwg_AECCDbVAlignStnLabelsDlgTemplate);
    case DWG_AEC_TYPE_AECCDbVAlignment:
      return sizeof (Dwg_AECCDbVAlignment);
    case DWG_AEC_TYPE_AECCDbVAlignmentCrestCurveLabeling:
      return sizeof (Dwg_AECCDbVAlignmentCrestCurveLabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentDesignCheckSet:
      return sizeof (Dwg_AECCDbVAlignmentDesignCheckSet);
    case DWG_AEC_TYPE_AECCDbVAlignmentHAGeomPointLabeling:
      return sizeof (Dwg_AECCDbVAlignmentHAGeomPointLabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentLabeling:
      return sizeof (Dwg_AECCDbVAlignmentLabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentLineLabeling:
      return sizeof (Dwg_AECCDbVAlignmentLineLabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentMinorStationLabeling:
      return sizeof (Dwg_AECCDbVAlignmentMinorStationLabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentPVILabeling:
      return sizeof (Dwg_AECCDbVAlignmentPVILabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentSagCurveLabeling:
      return sizeof (Dwg_AECCDbVAlignmentSagCurveLabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentStationLabeling:
      return sizeof (Dwg_AECCDbVAlignmentStationLabeling);
    case DWG_AEC_TYPE_AECCDbVAlignmentStyle:
      return sizeof (Dwg_AECCDbVAlignmentStyle);
    case DWG_AEC_TYPE_AECCDbVAlignmentStyleExtension:
      return sizeof (Dwg_AECCDbVAlignmentStyleExtension);
    case DWG_AEC_TYPE_AECCDbVerticalGeometryBandLabeling:
      return sizeof (Dwg_AECCDbVerticalGeometryBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignment:
      return sizeof (Dwg_AECCDbViewAlignment);
    case DWG_AEC_TYPE_AECCDbViewAlignmentCSV:
      return sizeof (Dwg_AECCDbViewAlignmentCSV);
    case DWG_AEC_TYPE_AECCDbViewAlignmentCantLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentCantLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentCurveLabel:
      return sizeof (Dwg_AECCDbViewAlignmentCurveLabel);
    case DWG_AEC_TYPE_AECCDbViewAlignmentDesignSpeedLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentDesignSpeedLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentGeomPointLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentGeomPointLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentIndexedPILabel:
      return sizeof (Dwg_AECCDbViewAlignmentIndexedPILabel);
    case DWG_AEC_TYPE_AECCDbViewAlignmentMinorStationLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentMinorStationLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentPILabel:
      return sizeof (Dwg_AECCDbViewAlignmentPILabel);
    case DWG_AEC_TYPE_AECCDbViewAlignmentPILabeling:
      return sizeof (Dwg_AECCDbViewAlignmentPILabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentSpiralLabel:
      return sizeof (Dwg_AECCDbViewAlignmentSpiralLabel);
    case DWG_AEC_TYPE_AECCDbViewAlignmentStaEquLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentStaEquLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentStationLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentStationLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentSuperelevationLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentSuperelevationLabeling);
    case DWG_AEC_TYPE_AECCDbViewAlignmentTable:
      return sizeof (Dwg_AECCDbViewAlignmentTable);
    case DWG_AEC_TYPE_AECCDbViewAlignmentTangentLabel:
      return sizeof (Dwg_AECCDbViewAlignmentTangentLabel);
    case DWG_AEC_TYPE_AECCDbViewAlignmentVAGeomPointLabeling:
      return sizeof (Dwg_AECCDbViewAlignmentVAGeomPointLabeling);
    case DWG_AEC_TYPE_AECCDbViewAppurtenanceLabel:
      return sizeof (Dwg_AECCDbViewAppurtenanceLabel);
    case DWG_AEC_TYPE_AECCDbViewAppurtenanceProfileLabel:
      return sizeof (Dwg_AECCDbViewAppurtenanceProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewAssembly:
      return sizeof (Dwg_AECCDbViewAssembly);
    case DWG_AEC_TYPE_AECCDbViewCatchmentAreaLabel:
      return sizeof (Dwg_AECCDbViewCatchmentAreaLabel);
    case DWG_AEC_TYPE_AECCDbViewCorridor:
      return sizeof (Dwg_AECCDbViewCorridor);
    case DWG_AEC_TYPE_AECCDbViewCrossingPipeProfileLabel:
      return sizeof (Dwg_AECCDbViewCrossingPipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewCrossingPressurePipeProfileLabel:
      return sizeof (Dwg_AECCDbViewCrossingPressurePipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewCurveScheduleTable:
      return sizeof (Dwg_AECCDbViewCurveScheduleTable);
    case DWG_AEC_TYPE_AECCDbViewFace:
      return sizeof (Dwg_AECCDbViewFace);
    case DWG_AEC_TYPE_AECCDbViewFaceScheduleTable:
      return sizeof (Dwg_AECCDbViewFaceScheduleTable);
    case DWG_AEC_TYPE_AECCDbViewFeature:
      return sizeof (Dwg_AECCDbViewFeature);
    case DWG_AEC_TYPE_AECCDbViewFeatureLabel:
      return sizeof (Dwg_AECCDbViewFeatureLabel);
    case DWG_AEC_TYPE_AECCDbViewFittingLabel:
      return sizeof (Dwg_AECCDbViewFittingLabel);
    case DWG_AEC_TYPE_AECCDbViewFittingProfileLabel:
      return sizeof (Dwg_AECCDbViewFittingProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewFlowSegmentLabel:
      return sizeof (Dwg_AECCDbViewFlowSegmentLabel);
    case DWG_AEC_TYPE_AECCDbViewFrame:
      return sizeof (Dwg_AECCDbViewFrame);
    case DWG_AEC_TYPE_AECCDbViewFrameGroup:
      return sizeof (Dwg_AECCDbViewFrameGroup);
    case DWG_AEC_TYPE_AECCDbViewFrameLabeling:
      return sizeof (Dwg_AECCDbViewFrameLabeling);
    case DWG_AEC_TYPE_AECCDbViewFrameStyle:
      return sizeof (Dwg_AECCDbViewFrameStyle);
    case DWG_AEC_TYPE_AECCDbViewGeneralLabel:
      return sizeof (Dwg_AECCDbViewGeneralLabel);
    case DWG_AEC_TYPE_AECCDbViewHorizontalGeometryBandLabeling:
      return sizeof (Dwg_AECCDbViewHorizontalGeometryBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewIntersectionLocationLabel:
      return sizeof (Dwg_AECCDbViewIntersectionLocationLabel);
    case DWG_AEC_TYPE_AECCDbViewLabeling:
      return sizeof (Dwg_AECCDbViewLabeling);
    case DWG_AEC_TYPE_AECCDbViewLegendScheduleTable:
      return sizeof (Dwg_AECCDbViewLegendScheduleTable);
    case DWG_AEC_TYPE_AECCDbViewLineBetweenPointsLabel:
      return sizeof (Dwg_AECCDbViewLineBetweenPointsLabel);
    case DWG_AEC_TYPE_AECCDbViewLotLine:
      return sizeof (Dwg_AECCDbViewLotLine);
    case DWG_AEC_TYPE_AECCDbViewLotLineCSV:
      return sizeof (Dwg_AECCDbViewLotLineCSV);
    case DWG_AEC_TYPE_AECCDbViewLotLineScheduleTable:
      return sizeof (Dwg_AECCDbViewLotLineScheduleTable);
    case DWG_AEC_TYPE_AECCDbViewMatchLineLabeling:
      return sizeof (Dwg_AECCDbViewMatchLineLabeling);
    case DWG_AEC_TYPE_AECCDbViewNoteLabel:
      return sizeof (Dwg_AECCDbViewNoteLabel);
    case DWG_AEC_TYPE_AECCDbViewOffsetElevLabel:
      return sizeof (Dwg_AECCDbViewOffsetElevLabel);
    case DWG_AEC_TYPE_AECCDbViewParcelBoundary:
      return sizeof (Dwg_AECCDbViewParcelBoundary);
    case DWG_AEC_TYPE_AECCDbViewParcelFaceLabel:
      return sizeof (Dwg_AECCDbViewParcelFaceLabel);
    case DWG_AEC_TYPE_AECCDbViewParcelSegmentLabel:
      return sizeof (Dwg_AECCDbViewParcelSegmentLabel);
    case DWG_AEC_TYPE_AECCDbViewParcelSegmentTable:
      return sizeof (Dwg_AECCDbViewParcelSegmentTable);
    case DWG_AEC_TYPE_AECCDbViewPipeAndStructureTable:
      return sizeof (Dwg_AECCDbViewPipeAndStructureTable);
    case DWG_AEC_TYPE_AECCDbViewPipeLabel:
      return sizeof (Dwg_AECCDbViewPipeLabel);
    case DWG_AEC_TYPE_AECCDbViewPipeNetworkBandLabeling:
      return sizeof (Dwg_AECCDbViewPipeNetworkBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewPipeProfileLabel:
      return sizeof (Dwg_AECCDbViewPipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewPipeSectionLabel:
      return sizeof (Dwg_AECCDbViewPipeSectionLabel);
    case DWG_AEC_TYPE_AECCDbViewPointEnt:
      return sizeof (Dwg_AECCDbViewPointEnt);
    case DWG_AEC_TYPE_AECCDbViewPointGroup:
      return sizeof (Dwg_AECCDbViewPointGroup);
    case DWG_AEC_TYPE_AECCDbViewPointScheduleTable:
      return sizeof (Dwg_AECCDbViewPointScheduleTable);
    case DWG_AEC_TYPE_AECCDbViewPortNode:
      return sizeof (Dwg_AECCDbViewPortNode);
    case DWG_AEC_TYPE_AECCDbViewPressurePartTable:
      return sizeof (Dwg_AECCDbViewPressurePartTable);
    case DWG_AEC_TYPE_AECCDbViewPressurePipeLabel:
      return sizeof (Dwg_AECCDbViewPressurePipeLabel);
    case DWG_AEC_TYPE_AECCDbViewPressurePipeProfileLabel:
      return sizeof (Dwg_AECCDbViewPressurePipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewPressurePipeSectionLabel:
      return sizeof (Dwg_AECCDbViewPressurePipeSectionLabel);
    case DWG_AEC_TYPE_AECCDbViewProfileCrossingLabeling:
      return sizeof (Dwg_AECCDbViewProfileCrossingLabeling);
    case DWG_AEC_TYPE_AECCDbViewProfileDataBandLabeling:
      return sizeof (Dwg_AECCDbViewProfileDataBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewProfileProjectionLabeling:
      return sizeof (Dwg_AECCDbViewProfileProjectionLabeling);
    case DWG_AEC_TYPE_AECCDbViewProfileViewDepthLabel:
      return sizeof (Dwg_AECCDbViewProfileViewDepthLabel);
    case DWG_AEC_TYPE_AECCDbViewRehabNoteLabel:
      return sizeof (Dwg_AECCDbViewRehabNoteLabel);
    case DWG_AEC_TYPE_AECCDbViewRightofWay:
      return sizeof (Dwg_AECCDbViewRightofWay);
    case DWG_AEC_TYPE_AECCDbViewSampleLineLabeling:
      return sizeof (Dwg_AECCDbViewSampleLineLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionCorridorPointLabeling:
      return sizeof (Dwg_AECCDbViewSectionCorridorPointLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionCrossingLabeling:
      return sizeof (Dwg_AECCDbViewSectionCrossingLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionDataBandLabeling:
      return sizeof (Dwg_AECCDbViewSectionDataBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionGradeBreakLabeling:
      return sizeof (Dwg_AECCDbViewSectionGradeBreakLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionMinorOffsetLabeling:
      return sizeof (Dwg_AECCDbViewSectionMinorOffsetLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionOffsetLabeling:
      return sizeof (Dwg_AECCDbViewSectionOffsetLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionProjectionLabeling:
      return sizeof (Dwg_AECCDbViewSectionProjectionLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionSegmentBandLabeling:
      return sizeof (Dwg_AECCDbViewSectionSegmentBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionSegmentLabeling:
      return sizeof (Dwg_AECCDbViewSectionSegmentLabeling);
    case DWG_AEC_TYPE_AECCDbViewSectionViewDepthLabel:
      return sizeof (Dwg_AECCDbViewSectionViewDepthLabel);
    case DWG_AEC_TYPE_AECCDbViewSectionalDataBandLabeling:
      return sizeof (Dwg_AECCDbViewSectionalDataBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewSpanningPipeLabel:
      return sizeof (Dwg_AECCDbViewSpanningPipeLabel);
    case DWG_AEC_TYPE_AECCDbViewSpanningPipeProfileLabel:
      return sizeof (Dwg_AECCDbViewSpanningPipeProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewStaElevLabel:
      return sizeof (Dwg_AECCDbViewStaElevLabel);
    case DWG_AEC_TYPE_AECCDbViewStaOffsetLabel:
      return sizeof (Dwg_AECCDbViewStaOffsetLabel);
    case DWG_AEC_TYPE_AECCDbViewStructureLabel:
      return sizeof (Dwg_AECCDbViewStructureLabel);
    case DWG_AEC_TYPE_AECCDbViewStructureProfileLabel:
      return sizeof (Dwg_AECCDbViewStructureProfileLabel);
    case DWG_AEC_TYPE_AECCDbViewStructureSectionLabel:
      return sizeof (Dwg_AECCDbViewStructureSectionLabel);
    case DWG_AEC_TYPE_AECCDbViewSubassembly:
      return sizeof (Dwg_AECCDbViewSubassembly);
    case DWG_AEC_TYPE_AECCDbViewSuperElevationBandLabeling:
      return sizeof (Dwg_AECCDbViewSuperElevationBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewSurfaceContourLabeling:
      return sizeof (Dwg_AECCDbViewSurfaceContourLabeling);
    case DWG_AEC_TYPE_AECCDbViewSurfaceElevLabel:
      return sizeof (Dwg_AECCDbViewSurfaceElevLabel);
    case DWG_AEC_TYPE_AECCDbViewSurfaceSlopeLabel:
      return sizeof (Dwg_AECCDbViewSurfaceSlopeLabel);
    case DWG_AEC_TYPE_AECCDbViewSvFigure:
      return sizeof (Dwg_AECCDbViewSvFigure);
    case DWG_AEC_TYPE_AECCDbViewSvFigureCSV:
      return sizeof (Dwg_AECCDbViewSvFigureCSV);
    case DWG_AEC_TYPE_AECCDbViewSvFigureLabel:
      return sizeof (Dwg_AECCDbViewSvFigureLabel);
    case DWG_AEC_TYPE_AECCDbViewSvFigureProfile:
      return sizeof (Dwg_AECCDbViewSvFigureProfile);
    case DWG_AEC_TYPE_AECCDbViewSvFigureSection:
      return sizeof (Dwg_AECCDbViewSvFigureSection);
    case DWG_AEC_TYPE_AECCDbViewSvFigureSegmentLabel:
      return sizeof (Dwg_AECCDbViewSvFigureSegmentLabel);
    case DWG_AEC_TYPE_AECCDbViewSvNetwork:
      return sizeof (Dwg_AECCDbViewSvNetwork);
    case DWG_AEC_TYPE_AECCDbViewTangentIntersectionTable:
      return sizeof (Dwg_AECCDbViewTangentIntersectionTable);
    case DWG_AEC_TYPE_AECCDbViewVAlignmentCrestCurveLabeling:
      return sizeof (Dwg_AECCDbViewVAlignmentCrestCurveLabeling);
    case DWG_AEC_TYPE_AECCDbViewVAlignmentHAGeomPointLabeling:
      return sizeof (Dwg_AECCDbViewVAlignmentHAGeomPointLabeling);
    case DWG_AEC_TYPE_AECCDbViewVAlignmentLineLabeling:
      return sizeof (Dwg_AECCDbViewVAlignmentLineLabeling);
    case DWG_AEC_TYPE_AECCDbViewVAlignmentMinorStationLabeling:
      return sizeof (Dwg_AECCDbViewVAlignmentMinorStationLabeling);
    case DWG_AEC_TYPE_AECCDbViewVAlignmentPVILabeling:
      return sizeof (Dwg_AECCDbViewVAlignmentPVILabeling);
    case DWG_AEC_TYPE_AECCDbViewVAlignmentSagCurveLabeling:
      return sizeof (Dwg_AECCDbViewVAlignmentSagCurveLabeling);
    case DWG_AEC_TYPE_AECCDbViewVAlignmentStationLabeling:
      return sizeof (Dwg_AECCDbViewVAlignmentStationLabeling);
    case DWG_AEC_TYPE_AECCDbViewVerticalGeometryBandLabeling:
      return sizeof (Dwg_AECCDbViewVerticalGeometryBandLabeling);
    case DWG_AEC_TYPE_AECCDbViewViewFrameLabeling:
      return sizeof (Dwg_AECCDbViewViewFrameLabeling);
    case DWG_AEC_TYPE_AECCDbViewportConfig:
      return sizeof (Dwg_AECCDbViewportConfig);
    case DWG_AEC_TYPE_AECCDbXTreeNode:
      return sizeof (Dwg_AECCDbXTreeNode);
    case DWG_AEC_TYPE_AECCExpressionData:
      return sizeof (Dwg_AECCExpressionData);
    case DWG_AEC_TYPE_AECCFeatureLabelTraits:
      return sizeof (Dwg_AECCFeatureLabelTraits);
    case DWG_AEC_TYPE_AECCFormatManagerItem:
      return sizeof (Dwg_AECCFormatManagerItem);
    case DWG_AEC_TYPE_AECCGraphAxis:
      return sizeof (Dwg_AECCGraphAxis);
    case DWG_AEC_TYPE_AECCGraphComp:
      return sizeof (Dwg_AECCGraphComp);
    case DWG_AEC_TYPE_AECCGraphCurvesLabel:
      return sizeof (Dwg_AECCGraphCurvesLabel);
    case DWG_AEC_TYPE_AECCGraphGridComp:
      return sizeof (Dwg_AECCGraphGridComp);
    case DWG_AEC_TYPE_AECCGraphGridComp_rd2007:
      return sizeof (Dwg_AECCGraphGridComp_rd2007);
    case DWG_AEC_TYPE_AECCGraphLine:
      return sizeof (Dwg_AECCGraphLine);
    case DWG_AEC_TYPE_AECCGraphSegmentLabel:
      return sizeof (Dwg_AECCGraphSegmentLabel);
    case DWG_AEC_TYPE_AECCGraphSplitPart:
      return sizeof (Dwg_AECCGraphSplitPart);
    case DWG_AEC_TYPE_AECCGraph_AECCAxisCache:
      return sizeof (Dwg_AECCGraph_AECCAxisCache);
    case DWG_AEC_TYPE_AECCGraph_AECCPartCache:
      return sizeof (Dwg_AECCGraph_AECCPartCache);
    case DWG_AEC_TYPE_AECCImpAlignment:
      return sizeof (Dwg_AECCImpAlignment);
    case DWG_AEC_TYPE_AECCImpAlignmentCantLabeling:
      return sizeof (Dwg_AECCImpAlignmentCantLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentCurveLabel:
      return sizeof (Dwg_AECCImpAlignmentCurveLabel);
    case DWG_AEC_TYPE_AECCImpAlignmentDesignSpeedLabeling:
      return sizeof (Dwg_AECCImpAlignmentDesignSpeedLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentGeomPointLabeling:
      return sizeof (Dwg_AECCImpAlignmentGeomPointLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentIndexedPILabel:
      return sizeof (Dwg_AECCImpAlignmentIndexedPILabel);
    case DWG_AEC_TYPE_AECCImpAlignmentLabeling:
      return sizeof (Dwg_AECCImpAlignmentLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentMinorStationLabeling:
      return sizeof (Dwg_AECCImpAlignmentMinorStationLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentPILabel:
      return sizeof (Dwg_AECCImpAlignmentPILabel);
    case DWG_AEC_TYPE_AECCImpAlignmentPILabeling:
      return sizeof (Dwg_AECCImpAlignmentPILabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentSpiralLabel:
      return sizeof (Dwg_AECCImpAlignmentSpiralLabel);
    case DWG_AEC_TYPE_AECCImpAlignmentStaEquLabeling:
      return sizeof (Dwg_AECCImpAlignmentStaEquLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentStationLabeling:
      return sizeof (Dwg_AECCImpAlignmentStationLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentSuperelevationLabeling:
      return sizeof (Dwg_AECCImpAlignmentSuperelevationLabeling);
    case DWG_AEC_TYPE_AECCImpAlignmentTable:
      return sizeof (Dwg_AECCImpAlignmentTable);
    case DWG_AEC_TYPE_AECCImpAlignmentTangentLabel:
      return sizeof (Dwg_AECCImpAlignmentTangentLabel);
    case DWG_AEC_TYPE_AECCImpAlignmentVAGeomPointLabeling:
      return sizeof (Dwg_AECCImpAlignmentVAGeomPointLabeling);
    case DWG_AEC_TYPE_AECCImpAllPointsGroup:
      return sizeof (Dwg_AECCImpAllPointsGroup);
    case DWG_AEC_TYPE_AECCImpAllPointsPG:
      return sizeof (Dwg_AECCImpAllPointsPG);
    case DWG_AEC_TYPE_AECCImpAppurtenance:
      return sizeof (Dwg_AECCImpAppurtenance);
    case DWG_AEC_TYPE_AECCImpAppurtenanceLabel:
      return sizeof (Dwg_AECCImpAppurtenanceLabel);
    case DWG_AEC_TYPE_AECCImpAppurtenanceProfileLabel:
      return sizeof (Dwg_AECCImpAppurtenanceProfileLabel);
    case DWG_AEC_TYPE_AECCImpAssembly:
      return sizeof (Dwg_AECCImpAssembly);
    case DWG_AEC_TYPE_AECCImpAutoCorridorFeatureLine:
      return sizeof (Dwg_AECCImpAutoCorridorFeatureLine);
    case DWG_AEC_TYPE_AECCImpAutoFeatureLabeling:
      return sizeof (Dwg_AECCImpAutoFeatureLabeling);
    case DWG_AEC_TYPE_AECCImpAutoFeatureLine:
      return sizeof (Dwg_AECCImpAutoFeatureLine);
    case DWG_AEC_TYPE_AECCImpBuildingSite:
      return sizeof (Dwg_AECCImpBuildingSite);
    case DWG_AEC_TYPE_AECCImpCantBandLabeling:
      return sizeof (Dwg_AECCImpCantBandLabeling);
    case DWG_AEC_TYPE_AECCImpCantDiagram:
      return sizeof (Dwg_AECCImpCantDiagram);
    case DWG_AEC_TYPE_AECCImpCatchmentArea:
      return sizeof (Dwg_AECCImpCatchmentArea);
    case DWG_AEC_TYPE_AECCImpCatchmentAreaLabel:
      return sizeof (Dwg_AECCImpCatchmentAreaLabel);
    case DWG_AEC_TYPE_AECCImpCatchmentArea_Tc:
      return sizeof (Dwg_AECCImpCatchmentArea_Tc);
    case DWG_AEC_TYPE_AECCImpCogoBandLabeling:
      return sizeof (Dwg_AECCImpCogoBandLabeling);
    case DWG_AEC_TYPE_AECCImpCorridor:
      return sizeof (Dwg_AECCImpCorridor);
    case DWG_AEC_TYPE_AECCImpCorridor_Datum:
      return sizeof (Dwg_AECCImpCorridor_Datum);
    case DWG_AEC_TYPE_AECCImpCorridor_Datum2:
      return sizeof (Dwg_AECCImpCorridor_Datum2);
    case DWG_AEC_TYPE_AECCImpCorridor_DatumDef:
      return sizeof (Dwg_AECCImpCorridor_DatumDef);
    case DWG_AEC_TYPE_AECCImpCorridor_SurfaceData:
      return sizeof (Dwg_AECCImpCorridor_SurfaceData);
    case DWG_AEC_TYPE_AECCImpCrossingPipeProfileLabel:
      return sizeof (Dwg_AECCImpCrossingPipeProfileLabel);
    case DWG_AEC_TYPE_AECCImpCrossingPressurePipeProfileLabel:
      return sizeof (Dwg_AECCImpCrossingPressurePipeProfileLabel);
    case DWG_AEC_TYPE_AECCImpCurveScheduleTable:
      return sizeof (Dwg_AECCImpCurveScheduleTable);
    case DWG_AEC_TYPE_AECCImpDictRecord:
      return sizeof (Dwg_AECCImpDictRecord);
    case DWG_AEC_TYPE_AECCImpDistanceBandLabeling:
      return sizeof (Dwg_AECCImpDistanceBandLabeling);
    case DWG_AEC_TYPE_AECCImpEnt:
      return sizeof (Dwg_AECCImpEnt);
    case DWG_AEC_TYPE_AECCImpFace:
      return sizeof (Dwg_AECCImpFace);
    case DWG_AEC_TYPE_AECCImpFaceScheduleTable:
      return sizeof (Dwg_AECCImpFaceScheduleTable);
    case DWG_AEC_TYPE_AECCImpFeature:
      return sizeof (Dwg_AECCImpFeature);
    case DWG_AEC_TYPE_AECCImpFeatureLabel:
      return sizeof (Dwg_AECCImpFeatureLabel);
    case DWG_AEC_TYPE_AECCImpFeatureLine:
      return sizeof (Dwg_AECCImpFeatureLine);
    case DWG_AEC_TYPE_AECCImpFitting:
      return sizeof (Dwg_AECCImpFitting);
    case DWG_AEC_TYPE_AECCImpFittingLabel:
      return sizeof (Dwg_AECCImpFittingLabel);
    case DWG_AEC_TYPE_AECCImpFittingProfileLabel:
      return sizeof (Dwg_AECCImpFittingProfileLabel);
    case DWG_AEC_TYPE_AECCImpFlowSegmentLabel:
      return sizeof (Dwg_AECCImpFlowSegmentLabel);
    case DWG_AEC_TYPE_AECCImpGeneralLabel:
      return sizeof (Dwg_AECCImpGeneralLabel);
    case DWG_AEC_TYPE_AECCImpGeo:
      return sizeof (Dwg_AECCImpGeo);
    case DWG_AEC_TYPE_AECCImpGeo_aec:
      return sizeof (Dwg_AECCImpGeo_aec);
    case DWG_AEC_TYPE_AECCImpGrading:
      return sizeof (Dwg_AECCImpGrading);
    case DWG_AEC_TYPE_AECCImpGraph:
      return sizeof (Dwg_AECCImpGraph);
    case DWG_AEC_TYPE_AECCImpGraphCrossSection:
      return sizeof (Dwg_AECCImpGraphCrossSection);
    case DWG_AEC_TYPE_AECCImpGraphLine:
      return sizeof (Dwg_AECCImpGraphLine);
    case DWG_AEC_TYPE_AECCImpGraphMassHaulView:
      return sizeof (Dwg_AECCImpGraphMassHaulView);
    case DWG_AEC_TYPE_AECCImpGraphProfile:
      return sizeof (Dwg_AECCImpGraphProfile);
    case DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart:
      return sizeof (Dwg_AECCImpGraphProfileNetworkPart);
    case DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart_PipeLabels:
      return sizeof (Dwg_AECCImpGraphProfileNetworkPart_PipeLabels);
    case DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart_StructureLabels:
      return sizeof (Dwg_AECCImpGraphProfileNetworkPart_StructureLabels);
    case DWG_AEC_TYPE_AECCImpGraphProfilePressurePart:
      return sizeof (Dwg_AECCImpGraphProfilePressurePart);
    case DWG_AEC_TYPE_AECCImpHorizontalGeometryBandLabeling:
      return sizeof (Dwg_AECCImpHorizontalGeometryBandLabeling);
    case DWG_AEC_TYPE_AECCImpInterference:
      return sizeof (Dwg_AECCImpInterference);
    case DWG_AEC_TYPE_AECCImpInterferenceCheck:
      return sizeof (Dwg_AECCImpInterferenceCheck);
    case DWG_AEC_TYPE_AECCImpInternalPointGroup:
      return sizeof (Dwg_AECCImpInternalPointGroup);
    case DWG_AEC_TYPE_AECCImpInternalPointsAPI:
      return sizeof (Dwg_AECCImpInternalPointsAPI);
    case DWG_AEC_TYPE_AECCImpIntersection:
      return sizeof (Dwg_AECCImpIntersection);
    case DWG_AEC_TYPE_AECCImpIntersectionBase:
      return sizeof (Dwg_AECCImpIntersectionBase);
    case DWG_AEC_TYPE_AECCImpIntersectionLocationLabel:
      return sizeof (Dwg_AECCImpIntersectionLocationLabel);
    case DWG_AEC_TYPE_AECCImpLabel:
      return sizeof (Dwg_AECCImpLabel);
    case DWG_AEC_TYPE_AECCImpLabeling:
      return sizeof (Dwg_AECCImpLabeling);
    case DWG_AEC_TYPE_AECCImpLegendScheduleTable:
      return sizeof (Dwg_AECCImpLegendScheduleTable);
    case DWG_AEC_TYPE_AECCImpLotLine:
      return sizeof (Dwg_AECCImpLotLine);
    case DWG_AEC_TYPE_AECCImpLotLineScheduleTable:
      return sizeof (Dwg_AECCImpLotLineScheduleTable);
    case DWG_AEC_TYPE_AECCImpMarkerStyleBlockMap:
      return sizeof (Dwg_AECCImpMarkerStyleBlockMap);
    case DWG_AEC_TYPE_AECCImpMassHaulLine:
      return sizeof (Dwg_AECCImpMassHaulLine);
    case DWG_AEC_TYPE_AECCImpMassHaulLine_AreaDesc:
      return sizeof (Dwg_AECCImpMassHaulLine_AreaDesc);
    case DWG_AEC_TYPE_AECCImpMassHaulLine_LineDesc:
      return sizeof (Dwg_AECCImpMassHaulLine_LineDesc);
    case DWG_AEC_TYPE_AECCImpMatchLine:
      return sizeof (Dwg_AECCImpMatchLine);
    case DWG_AEC_TYPE_AECCImpMatchLineLabeling:
      return sizeof (Dwg_AECCImpMatchLineLabeling);
    case DWG_AEC_TYPE_AECCImpMaterialSection:
      return sizeof (Dwg_AECCImpMaterialSection);
    case DWG_AEC_TYPE_AECCImpNetwork:
      return sizeof (Dwg_AECCImpNetwork);
    case DWG_AEC_TYPE_AECCImpNetworkBase:
      return sizeof (Dwg_AECCImpNetworkBase);
    case DWG_AEC_TYPE_AECCImpNetworkPart:
      return sizeof (Dwg_AECCImpNetworkPart);
    case DWG_AEC_TYPE_AECCImpNetworkPartConnector:
      return sizeof (Dwg_AECCImpNetworkPartConnector);
    case DWG_AEC_TYPE_AECCImpNetworkPartDef:
      return sizeof (Dwg_AECCImpNetworkPartDef);
    case DWG_AEC_TYPE_AECCImpNetworkState:
      return sizeof (Dwg_AECCImpNetworkState);
    case DWG_AEC_TYPE_AECCImpNoteLabel:
      return sizeof (Dwg_AECCImpNoteLabel);
    case DWG_AEC_TYPE_AECCImpObj:
      return sizeof (Dwg_AECCImpObj);
    case DWG_AEC_TYPE_AECCImpOffsetElevLabel:
      return sizeof (Dwg_AECCImpOffsetElevLabel);
    case DWG_AEC_TYPE_AECCImpPG:
      return sizeof (Dwg_AECCImpPG);
    case DWG_AEC_TYPE_AECCImpParcelFaceLabel:
      return sizeof (Dwg_AECCImpParcelFaceLabel);
    case DWG_AEC_TYPE_AECCImpParcelSegmentLabel:
      return sizeof (Dwg_AECCImpParcelSegmentLabel);
    case DWG_AEC_TYPE_AECCImpParcelSegmentTable:
      return sizeof (Dwg_AECCImpParcelSegmentTable);
    case DWG_AEC_TYPE_AECCImpPartProfileLabel:
      return sizeof (Dwg_AECCImpPartProfileLabel);
    case DWG_AEC_TYPE_AECCImpPartSectionLabel:
      return sizeof (Dwg_AECCImpPartSectionLabel);
    case DWG_AEC_TYPE_AECCImpPipe:
      return sizeof (Dwg_AECCImpPipe);
    case DWG_AEC_TYPE_AECCImpPipeAndStructureTable:
      return sizeof (Dwg_AECCImpPipeAndStructureTable);
    case DWG_AEC_TYPE_AECCImpPipeLabel:
      return sizeof (Dwg_AECCImpPipeLabel);
    case DWG_AEC_TYPE_AECCImpPipeNetworkBandLabeling:
      return sizeof (Dwg_AECCImpPipeNetworkBandLabeling);
    case DWG_AEC_TYPE_AECCImpPipeProfileLabel:
      return sizeof (Dwg_AECCImpPipeProfileLabel);
    case DWG_AEC_TYPE_AECCImpPipeProfileLabelBase:
      return sizeof (Dwg_AECCImpPipeProfileLabelBase);
    case DWG_AEC_TYPE_AECCImpPipeSectionLabel:
      return sizeof (Dwg_AECCImpPipeSectionLabel);
    case DWG_AEC_TYPE_AECCImpPointGroup:
      return sizeof (Dwg_AECCImpPointGroup);
    case DWG_AEC_TYPE_AECCImpPointScheduleTable:
      return sizeof (Dwg_AECCImpPointScheduleTable);
    case DWG_AEC_TYPE_AECCImpPressureNetworkBandLabeling:
      return sizeof (Dwg_AECCImpPressureNetworkBandLabeling);
    case DWG_AEC_TYPE_AECCImpPressurePart:
      return sizeof (Dwg_AECCImpPressurePart);
    case DWG_AEC_TYPE_AECCImpPressurePartLabel:
      return sizeof (Dwg_AECCImpPressurePartLabel);
    case DWG_AEC_TYPE_AECCImpPressurePartProfileLabel:
      return sizeof (Dwg_AECCImpPressurePartProfileLabel);
    case DWG_AEC_TYPE_AECCImpPressurePartSectionLabel:
      return sizeof (Dwg_AECCImpPressurePartSectionLabel);
    case DWG_AEC_TYPE_AECCImpPressurePartTable:
      return sizeof (Dwg_AECCImpPressurePartTable);
    case DWG_AEC_TYPE_AECCImpPressurePipe:
      return sizeof (Dwg_AECCImpPressurePipe);
    case DWG_AEC_TYPE_AECCImpPressurePipeLabel:
      return sizeof (Dwg_AECCImpPressurePipeLabel);
    case DWG_AEC_TYPE_AECCImpPressurePipeNetwork:
      return sizeof (Dwg_AECCImpPressurePipeNetwork);
    case DWG_AEC_TYPE_AECCImpPressurePipeProfileLabel:
      return sizeof (Dwg_AECCImpPressurePipeProfileLabel);
    case DWG_AEC_TYPE_AECCImpPressurePipeProfileLabelBase:
      return sizeof (Dwg_AECCImpPressurePipeProfileLabelBase);
    case DWG_AEC_TYPE_AECCImpPressurePipeSectionLabel:
      return sizeof (Dwg_AECCImpPressurePipeSectionLabel);
    case DWG_AEC_TYPE_AECCImpProfileBandLabeling:
      return sizeof (Dwg_AECCImpProfileBandLabeling);
    case DWG_AEC_TYPE_AECCImpProfileCrossing:
      return sizeof (Dwg_AECCImpProfileCrossing);
    case DWG_AEC_TYPE_AECCImpProfileCrossingLabel:
      return sizeof (Dwg_AECCImpProfileCrossingLabel);
    case DWG_AEC_TYPE_AECCImpProfileDataBandLabeling:
      return sizeof (Dwg_AECCImpProfileDataBandLabeling);
    case DWG_AEC_TYPE_AECCImpProfileProjection:
      return sizeof (Dwg_AECCImpProfileProjection);
    case DWG_AEC_TYPE_AECCImpProfileProjectionLabel:
      return sizeof (Dwg_AECCImpProfileProjectionLabel);
    case DWG_AEC_TYPE_AECCImpProfileViewDepthLabel:
      return sizeof (Dwg_AECCImpProfileViewDepthLabel);
    case DWG_AEC_TYPE_AECCImpQuantityTakeoffAggregateTable:
      return sizeof (Dwg_AECCImpQuantityTakeoffAggregateTable);
    case DWG_AEC_TYPE_AECCImpRegionPersistentReactor:
      return sizeof (Dwg_AECCImpRegionPersistentReactor);
    case DWG_AEC_TYPE_AECCImpRoadwayState:
      return sizeof (Dwg_AECCImpRoadwayState);
    case DWG_AEC_TYPE_AECCImpRuntimeState:
      return sizeof (Dwg_AECCImpRuntimeState);
    case DWG_AEC_TYPE_AECCImpSampleLine:
      return sizeof (Dwg_AECCImpSampleLine);
    case DWG_AEC_TYPE_AECCImpSampleLineGroup:
      return sizeof (Dwg_AECCImpSampleLineGroup);
    case DWG_AEC_TYPE_AECCImpSampleLineLabeling:
      return sizeof (Dwg_AECCImpSampleLineLabeling);
    case DWG_AEC_TYPE_AECCImpScheduleTable:
      return sizeof (Dwg_AECCImpScheduleTable);
    case DWG_AEC_TYPE_AECCImpScheduleTable_Alignment:
      return sizeof (Dwg_AECCImpScheduleTable_Alignment);
    case DWG_AEC_TYPE_AECCImpScheduleTable_AlignmentSegmentLabelData:
      return sizeof (Dwg_AECCImpScheduleTable_AlignmentSegmentLabelData);
    case DWG_AEC_TYPE_AECCImpSection:
      return sizeof (Dwg_AECCImpSection);
    case DWG_AEC_TYPE_AECCImpSectionBandLabeling:
      return sizeof (Dwg_AECCImpSectionBandLabeling);
    case DWG_AEC_TYPE_AECCImpSectionCorridor:
      return sizeof (Dwg_AECCImpSectionCorridor);
    case DWG_AEC_TYPE_AECCImpSectionCorridorPointLabeling:
      return sizeof (Dwg_AECCImpSectionCorridorPointLabeling);
    case DWG_AEC_TYPE_AECCImpSectionCrossingLabel:
      return sizeof (Dwg_AECCImpSectionCrossingLabel);
    case DWG_AEC_TYPE_AECCImpSectionDataBandLabeling:
      return sizeof (Dwg_AECCImpSectionDataBandLabeling);
    case DWG_AEC_TYPE_AECCImpSectionGradeBreakLabeling:
      return sizeof (Dwg_AECCImpSectionGradeBreakLabeling);
    case DWG_AEC_TYPE_AECCImpSectionLabeling:
      return sizeof (Dwg_AECCImpSectionLabeling);
    case DWG_AEC_TYPE_AECCImpSectionMinorOffsetLabeling:
      return sizeof (Dwg_AECCImpSectionMinorOffsetLabeling);
    case DWG_AEC_TYPE_AECCImpSectionOffsetLabeling:
      return sizeof (Dwg_AECCImpSectionOffsetLabeling);
    case DWG_AEC_TYPE_AECCImpSectionPipeNetwork:
      return sizeof (Dwg_AECCImpSectionPipeNetwork);
    case DWG_AEC_TYPE_AECCImpSectionPipeNetwork_ObsoleteLblData:
      return sizeof (Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData);
    case DWG_AEC_TYPE_AECCImpSectionPressurePipeNetwork:
      return sizeof (Dwg_AECCImpSectionPressurePipeNetwork);
    case DWG_AEC_TYPE_AECCImpSectionProjection:
      return sizeof (Dwg_AECCImpSectionProjection);
    case DWG_AEC_TYPE_AECCImpSectionProjectionLabel:
      return sizeof (Dwg_AECCImpSectionProjectionLabel);
    case DWG_AEC_TYPE_AECCImpSectionSegmentBandLabeling:
      return sizeof (Dwg_AECCImpSectionSegmentBandLabeling);
    case DWG_AEC_TYPE_AECCImpSectionSegmentLabeling:
      return sizeof (Dwg_AECCImpSectionSegmentLabeling);
    case DWG_AEC_TYPE_AECCImpSectionViewDepthLabel:
      return sizeof (Dwg_AECCImpSectionViewDepthLabel);
    case DWG_AEC_TYPE_AECCImpSectionViewQuantityTakeoffTable:
      return sizeof (Dwg_AECCImpSectionViewQuantityTakeoffTable);
    case DWG_AEC_TYPE_AECCImpSectionalDataBandLabeling:
      return sizeof (Dwg_AECCImpSectionalDataBandLabeling);
    case DWG_AEC_TYPE_AECCImpSheet:
      return sizeof (Dwg_AECCImpSheet);
    case DWG_AEC_TYPE_AECCImpSpanningPipeLabel:
      return sizeof (Dwg_AECCImpSpanningPipeLabel);
    case DWG_AEC_TYPE_AECCImpSpanningPipeProfileLabel:
      return sizeof (Dwg_AECCImpSpanningPipeProfileLabel);
    case DWG_AEC_TYPE_AECCImpSpeedBandLabeling:
      return sizeof (Dwg_AECCImpSpeedBandLabeling);
    case DWG_AEC_TYPE_AECCImpStaElevLabel:
      return sizeof (Dwg_AECCImpStaElevLabel);
    case DWG_AEC_TYPE_AECCImpStaOffsetLabel:
      return sizeof (Dwg_AECCImpStaOffsetLabel);
    case DWG_AEC_TYPE_AECCImpStructure:
      return sizeof (Dwg_AECCImpStructure);
    case DWG_AEC_TYPE_AECCImpStructureLabel:
      return sizeof (Dwg_AECCImpStructureLabel);
    case DWG_AEC_TYPE_AECCImpStructureProfileLabel:
      return sizeof (Dwg_AECCImpStructureProfileLabel);
    case DWG_AEC_TYPE_AECCImpStructureSectionLabel:
      return sizeof (Dwg_AECCImpStructureSectionLabel);
    case DWG_AEC_TYPE_AECCImpSubassembly:
      return sizeof (Dwg_AECCImpSubassembly);
    case DWG_AEC_TYPE_AECCImpSuperElevationBandLabeling:
      return sizeof (Dwg_AECCImpSuperElevationBandLabeling);
    case DWG_AEC_TYPE_AECCImpSuperelevationDiagram:
      return sizeof (Dwg_AECCImpSuperelevationDiagram);
    case DWG_AEC_TYPE_AECCImpSurface:
      return sizeof (Dwg_AECCImpSurface);
    case DWG_AEC_TYPE_AECCImpSurfaceContourLabeling:
      return sizeof (Dwg_AECCImpSurfaceContourLabeling);
    case DWG_AEC_TYPE_AECCImpSurfaceElevLabel:
      return sizeof (Dwg_AECCImpSurfaceElevLabel);
    case DWG_AEC_TYPE_AECCImpSurfaceGrid:
      return sizeof (Dwg_AECCImpSurfaceGrid);
    case DWG_AEC_TYPE_AECCImpSurfaceGrid_Data:
      return sizeof (Dwg_AECCImpSurfaceGrid_Data);
    case DWG_AEC_TYPE_AECCImpSurfaceGrid_GridData:
      return sizeof (Dwg_AECCImpSurfaceGrid_GridData);
    case DWG_AEC_TYPE_AECCImpSurfaceSlopeLabel:
      return sizeof (Dwg_AECCImpSurfaceSlopeLabel);
    case DWG_AEC_TYPE_AECCImpSurfaceTin:
      return sizeof (Dwg_AECCImpSurfaceTin);
    case DWG_AEC_TYPE_AECCImpSurfaceTin_Data:
      return sizeof (Dwg_AECCImpSurfaceTin_Data);
    case DWG_AEC_TYPE_AECCImpSurface_Def:
      return sizeof (Dwg_AECCImpSurface_Def);
    case DWG_AEC_TYPE_AECCImpSurface_Watershed:
      return sizeof (Dwg_AECCImpSurface_Watershed);
    case DWG_AEC_TYPE_AECCImpSvFigure:
      return sizeof (Dwg_AECCImpSvFigure);
    case DWG_AEC_TYPE_AECCImpSvFigureLabel:
      return sizeof (Dwg_AECCImpSvFigureLabel);
    case DWG_AEC_TYPE_AECCImpSvFigureSegmentLabel:
      return sizeof (Dwg_AECCImpSvFigureSegmentLabel);
    case DWG_AEC_TYPE_AECCImpSvNetwork:
      return sizeof (Dwg_AECCImpSvNetwork);
    case DWG_AEC_TYPE_AECCImpVAlignment:
      return sizeof (Dwg_AECCImpVAlignment);
    case DWG_AEC_TYPE_AECCImpVAlignmentCrestCurveLabeling:
      return sizeof (Dwg_AECCImpVAlignmentCrestCurveLabeling);
    case DWG_AEC_TYPE_AECCImpVAlignmentHAGeomPointLabeling:
      return sizeof (Dwg_AECCImpVAlignmentHAGeomPointLabeling);
    case DWG_AEC_TYPE_AECCImpVAlignmentLabeling:
      return sizeof (Dwg_AECCImpVAlignmentLabeling);
    case DWG_AEC_TYPE_AECCImpVAlignmentLineLabeling:
      return sizeof (Dwg_AECCImpVAlignmentLineLabeling);
    case DWG_AEC_TYPE_AECCImpVAlignmentMinorStationLabeling:
      return sizeof (Dwg_AECCImpVAlignmentMinorStationLabeling);
    case DWG_AEC_TYPE_AECCImpVAlignmentPVILabeling:
      return sizeof (Dwg_AECCImpVAlignmentPVILabeling);
    case DWG_AEC_TYPE_AECCImpVAlignmentSagCurveLabeling:
      return sizeof (Dwg_AECCImpVAlignmentSagCurveLabeling);
    case DWG_AEC_TYPE_AECCImpVAlignmentStationLabeling:
      return sizeof (Dwg_AECCImpVAlignmentStationLabeling);
    case DWG_AEC_TYPE_AECCImpVAlignment_Entity:
      return sizeof (Dwg_AECCImpVAlignment_Entity);
    case DWG_AEC_TYPE_AECCImpVAlignment_UnknownStruct4:
      return sizeof (Dwg_AECCImpVAlignment_UnknownStruct4);
    case DWG_AEC_TYPE_AECCImpVerticalGeometryBandLabeling:
      return sizeof (Dwg_AECCImpVerticalGeometryBandLabeling);
    case DWG_AEC_TYPE_AECCImpViewFrame:
      return sizeof (Dwg_AECCImpViewFrame);
    case DWG_AEC_TYPE_AECCImpViewFrameGroup:
      return sizeof (Dwg_AECCImpViewFrameGroup);
    case DWG_AEC_TYPE_AECCImpViewFrameLabeling:
      return sizeof (Dwg_AECCImpViewFrameLabeling);
    case DWG_AEC_TYPE_AECCIntersectingAlignmentInfo:
      return sizeof (Dwg_AECCIntersectingAlignmentInfo);
    case DWG_AEC_TYPE_AECCLabelGroupsInLabelSetExtensionObject:
      return sizeof (Dwg_AECCLabelGroupsInLabelSetExtensionObject);
    case DWG_AEC_TYPE_AECCLabelTraits:
      return sizeof (Dwg_AECCLabelTraits);
    case DWG_AEC_TYPE_AECCLabeling:
      return sizeof (Dwg_AECCLabeling);
    case DWG_AEC_TYPE_AECCLabelingComp:
      return sizeof (Dwg_AECCLabelingComp);
    case DWG_AEC_TYPE_AECCLabeling_Group:
      return sizeof (Dwg_AECCLabeling_Group);
    case DWG_AEC_TYPE_AECCLabeling_Group2:
      return sizeof (Dwg_AECCLabeling_Group2);
    case DWG_AEC_TYPE_AECCLabeling_Leaf:
      return sizeof (Dwg_AECCLabeling_Leaf);
    case DWG_AEC_TYPE_AECCMapCheckSide:
      return sizeof (Dwg_AECCMapCheckSide);
    case DWG_AEC_TYPE_AECCMapCheckSide_SideInfo:
      return sizeof (Dwg_AECCMapCheckSide_SideInfo);
    case DWG_AEC_TYPE_AECCMaterialListNode:
      return sizeof (Dwg_AECCMaterialListNode);
    case DWG_AEC_TYPE_AECCMaterialListNode_VolumeData:
      return sizeof (Dwg_AECCMaterialListNode_VolumeData);
    case DWG_AEC_TYPE_AECCMaterialNode:
      return sizeof (Dwg_AECCMaterialNode);
    case DWG_AEC_TYPE_AECCMaterialNode_Node:
      return sizeof (Dwg_AECCMaterialNode_Node);
    case DWG_AEC_TYPE_AECCMatrix3dBinary:
      return sizeof (Dwg_AECCMatrix3dBinary);
    case DWG_AEC_TYPE_AECCNetworkPartDataField:
      return sizeof (Dwg_AECCNetworkPartDataField);
    case DWG_AEC_TYPE_AECCNetworkPartDataFieldData:
      return sizeof (Dwg_AECCNetworkPartDataFieldData);
    case DWG_AEC_TYPE_AECCNetworkPartRecord:
      return sizeof (Dwg_AECCNetworkPartRecord);
    case DWG_AEC_TYPE_AECCPVI:
      return sizeof (Dwg_AECCPVI);
    case DWG_AEC_TYPE_AECCPartGroup:
      return sizeof (Dwg_AECCPartGroup);
    case DWG_AEC_TYPE_AECCPartSize:
      return sizeof (Dwg_AECCPartSize);
    case DWG_AEC_TYPE_AECCPressurePartConnection:
      return sizeof (Dwg_AECCPressurePartConnection);
    case DWG_AEC_TYPE_AECCProjectionInfo:
      return sizeof (Dwg_AECCProjectionInfo);
    case DWG_AEC_TYPE_AECCQueryLine:
      return sizeof (Dwg_AECCQueryLine);
    case DWG_AEC_TYPE_AECCSamplingSource:
      return sizeof (Dwg_AECCSamplingSource);
    case DWG_AEC_TYPE_AECCScriptProperty:
      return sizeof (Dwg_AECCScriptProperty);
    case DWG_AEC_TYPE_AECCScriptPropertyCollection:
      return sizeof (Dwg_AECCScriptPropertyCollection);
    case DWG_AEC_TYPE_AECCScriptPropertyGroup:
      return sizeof (Dwg_AECCScriptPropertyGroup);
    case DWG_AEC_TYPE_AECCSectionNetworkPart:
      return sizeof (Dwg_AECCSectionNetworkPart);
    case DWG_AEC_TYPE_AECCSectionPressurePart:
      return sizeof (Dwg_AECCSectionPressurePart);
    case DWG_AEC_TYPE_AECCSectionPressurePartBase:
      return sizeof (Dwg_AECCSectionPressurePartBase);
    case DWG_AEC_TYPE_AECCSectionPressurePipe:
      return sizeof (Dwg_AECCSectionPressurePipe);
    case DWG_AEC_TYPE_AECCSectionViewGroup:
      return sizeof (Dwg_AECCSectionViewGroup);
    case DWG_AEC_TYPE_AECCSectionViewGroup_Unk02:
      return sizeof (Dwg_AECCSectionViewGroup_Unk02);
    case DWG_AEC_TYPE_AECCSiteEdge:
      return sizeof (Dwg_AECCSiteEdge);
    case DWG_AEC_TYPE_AECCSiteFace:
      return sizeof (Dwg_AECCSiteFace);
    case DWG_AEC_TYPE_AECCSiteFeature:
      return sizeof (Dwg_AECCSiteFeature);
    case DWG_AEC_TYPE_AECCSiteFeature_Grading:
      return sizeof (Dwg_AECCSiteFeature_Grading);
    case DWG_AEC_TYPE_AECCSiteFeature_Item:
      return sizeof (Dwg_AECCSiteFeature_Item);
    case DWG_AEC_TYPE_AECCSiteFeature_Sub:
      return sizeof (Dwg_AECCSiteFeature_Sub);
    case DWG_AEC_TYPE_AECCSiteGrading:
      return sizeof (Dwg_AECCSiteGrading);
    case DWG_AEC_TYPE_AECCSiteGradingBase:
      return sizeof (Dwg_AECCSiteGradingBase);
    case DWG_AEC_TYPE_AECCSiteGradingPart:
      return sizeof (Dwg_AECCSiteGradingPart);
    case DWG_AEC_TYPE_AECCSiteItem:
      return sizeof (Dwg_AECCSiteItem);
    case DWG_AEC_TYPE_AECCSiteItemElevation:
      return sizeof (Dwg_AECCSiteItemElevation);
    case DWG_AEC_TYPE_AECCSiteItemGradingCriteria:
      return sizeof (Dwg_AECCSiteItemGradingCriteria);
    case DWG_AEC_TYPE_AECCSiteNode:
      return sizeof (Dwg_AECCSiteNode);
    case DWG_AEC_TYPE_AECCSlopePatternComponent:
      return sizeof (Dwg_AECCSlopePatternComponent);
    case DWG_AEC_TYPE_AECCSmartReference:
      return sizeof (Dwg_AECCSmartReference);
    case DWG_AEC_TYPE_AECCSmartReferenceArray:
      return sizeof (Dwg_AECCSmartReferenceArray);
    case DWG_AEC_TYPE_AECCSmartReferencePropSet:
      return sizeof (Dwg_AECCSmartReferencePropSet);
    case DWG_AEC_TYPE_AECCSmartReferenceTables:
      return sizeof (Dwg_AECCSmartReferenceTables);
    case DWG_AEC_TYPE_AECCSmartString:
      return sizeof (Dwg_AECCSmartString);
    case DWG_AEC_TYPE_AECCSubassemblyData:
      return sizeof (Dwg_AECCSubassemblyData);
    case DWG_AEC_TYPE_AECCSubassemblyEnt:
      return sizeof (Dwg_AECCSubassemblyEnt);
    case DWG_AEC_TYPE_AECCSubassemblyEntTraits:
      return sizeof (Dwg_AECCSubassemblyEntTraits);
    case DWG_AEC_TYPE_AECCSubassemblyLabelTraits:
      return sizeof (Dwg_AECCSubassemblyLabelTraits);
    case DWG_AEC_TYPE_AECCSubassemblyLink:
      return sizeof (Dwg_AECCSubassemblyLink);
    case DWG_AEC_TYPE_AECCSubassemblyLinkLabelTraits:
      return sizeof (Dwg_AECCSubassemblyLinkLabelTraits);
    case DWG_AEC_TYPE_AECCSubassemblyPoint:
      return sizeof (Dwg_AECCSubassemblyPoint);
    case DWG_AEC_TYPE_AECCSubassemblyShape:
      return sizeof (Dwg_AECCSubassemblyShape);
    case DWG_AEC_TYPE_AECCSuperElevationRegion:
      return sizeof (Dwg_AECCSuperElevationRegion);
    case DWG_AEC_TYPE_AECCSurfaceAnalysisNode:
      return sizeof (Dwg_AECCSurfaceAnalysisNode);
    case DWG_AEC_TYPE_AECCSurfaceDef:
      return sizeof (Dwg_AECCSurfaceDef);
    case DWG_AEC_TYPE_AECCSurfaceDefAddFromIMXFile:
      return sizeof (Dwg_AECCSurfaceDefAddFromIMXFile);
    case DWG_AEC_TYPE_AECCSurfaceDefAddGridPoint:
      return sizeof (Dwg_AECCSurfaceDefAddGridPoint);
    case DWG_AEC_TYPE_AECCSurfaceDefAddLine:
      return sizeof (Dwg_AECCSurfaceDefAddLine);
    case DWG_AEC_TYPE_AECCSurfaceDefAddMultiplePoints:
      return sizeof (Dwg_AECCSurfaceDefAddMultiplePoints);
    case DWG_AEC_TYPE_AECCSurfaceDefAddPoint:
      return sizeof (Dwg_AECCSurfaceDefAddPoint);
    case DWG_AEC_TYPE_AECCSurfaceDefBoundary:
      return sizeof (Dwg_AECCSurfaceDefBoundary);
    case DWG_AEC_TYPE_AECCSurfaceDefBreakLine:
      return sizeof (Dwg_AECCSurfaceDefBreakLine);
    case DWG_AEC_TYPE_AECCSurfaceDefBreakLineNonDestructive:
      return sizeof (Dwg_AECCSurfaceDefBreakLineNonDestructive);
    case DWG_AEC_TYPE_AECCSurfaceDefContour:
      return sizeof (Dwg_AECCSurfaceDefContour);
    case DWG_AEC_TYPE_AECCSurfaceDefCreateCropped:
      return sizeof (Dwg_AECCSurfaceDefCreateCropped);
    case DWG_AEC_TYPE_AECCSurfaceDefCreateCroppedByObject:
      return sizeof (Dwg_AECCSurfaceDefCreateCroppedByObject);
    case DWG_AEC_TYPE_AECCSurfaceDefCreateSnapshot:
      return sizeof (Dwg_AECCSurfaceDefCreateSnapshot);
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteGridPoint:
      return sizeof (Dwg_AECCSurfaceDefDeleteGridPoint);
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteLine:
      return sizeof (Dwg_AECCSurfaceDefDeleteLine);
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteMultipleLines:
      return sizeof (Dwg_AECCSurfaceDefDeleteMultipleLines);
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteMultiplePoints:
      return sizeof (Dwg_AECCSurfaceDefDeleteMultiplePoints);
    case DWG_AEC_TYPE_AECCSurfaceDefDeletePoint:
      return sizeof (Dwg_AECCSurfaceDefDeletePoint);
    case DWG_AEC_TYPE_AECCSurfaceDefDrawingObject:
      return sizeof (Dwg_AECCSurfaceDefDrawingObject);
    case DWG_AEC_TYPE_AECCSurfaceDefExtrapolate:
      return sizeof (Dwg_AECCSurfaceDefExtrapolate);
    case DWG_AEC_TYPE_AECCSurfaceDefFile:
      return sizeof (Dwg_AECCSurfaceDefFile);
    case DWG_AEC_TYPE_AECCSurfaceDefFromCorridor:
      return sizeof (Dwg_AECCSurfaceDefFromCorridor);
    case DWG_AEC_TYPE_AECCSurfaceDefGradingGroup:
      return sizeof (Dwg_AECCSurfaceDefGradingGroup);
    case DWG_AEC_TYPE_AECCSurfaceDefGridPointFile:
      return sizeof (Dwg_AECCSurfaceDefGridPointFile);
    case DWG_AEC_TYPE_AECCSurfaceDefGridPointFile2012:
      return sizeof (Dwg_AECCSurfaceDefGridPointFile2012);
    case DWG_AEC_TYPE_AECCSurfaceDefLegacyTinFile:
      return sizeof (Dwg_AECCSurfaceDefLegacyTinFile);
    case DWG_AEC_TYPE_AECCSurfaceDefMinimizeFlatAreas:
      return sizeof (Dwg_AECCSurfaceDefMinimizeFlatAreas);
    case DWG_AEC_TYPE_AECCSurfaceDefModifyGridPoint:
      return sizeof (Dwg_AECCSurfaceDefModifyGridPoint);
    case DWG_AEC_TYPE_AECCSurfaceDefModifyMultiplePoints:
      return sizeof (Dwg_AECCSurfaceDefModifyMultiplePoints);
    case DWG_AEC_TYPE_AECCSurfaceDefModifyPoint:
      return sizeof (Dwg_AECCSurfaceDefModifyPoint);
    case DWG_AEC_TYPE_AECCSurfaceDefMovePoint:
      return sizeof (Dwg_AECCSurfaceDefMovePoint);
    case DWG_AEC_TYPE_AECCSurfaceDefPaste:
      return sizeof (Dwg_AECCSurfaceDefPaste);
    case DWG_AEC_TYPE_AECCSurfaceDefPointFile:
      return sizeof (Dwg_AECCSurfaceDefPointFile);
    case DWG_AEC_TYPE_AECCSurfaceDefPointGroup:
      return sizeof (Dwg_AECCSurfaceDefPointGroup);
    case DWG_AEC_TYPE_AECCSurfaceDefReference:
      return sizeof (Dwg_AECCSurfaceDefReference);
    case DWG_AEC_TYPE_AECCSurfaceDefRiseLower:
      return sizeof (Dwg_AECCSurfaceDefRiseLower);
    case DWG_AEC_TYPE_AECCSurfaceDefSimplifySurface:
      return sizeof (Dwg_AECCSurfaceDefSimplifySurface);
    case DWG_AEC_TYPE_AECCSurfaceDefSmooth:
      return sizeof (Dwg_AECCSurfaceDefSmooth);
    case DWG_AEC_TYPE_AECCSurfaceDefSwapEdge:
      return sizeof (Dwg_AECCSurfaceDefSwapEdge);
    case DWG_AEC_TYPE_AECCSurfaceDefTransform:
      return sizeof (Dwg_AECCSurfaceDefTransform);
    case DWG_AEC_TYPE_AECCSurfaceDefUnknownDrawingObject:
      return sizeof (Dwg_AECCSurfaceDefUnknownDrawingObject);
    case DWG_AEC_TYPE_AECCSurfaceDefUnknownSurface:
      return sizeof (Dwg_AECCSurfaceDefUnknownSurface);
    case DWG_AEC_TYPE_AECCSurfaceDefVolume:
      return sizeof (Dwg_AECCSurfaceDefVolume);
    case DWG_AEC_TYPE_AECCSurfaceDefVolumeGrid:
      return sizeof (Dwg_AECCSurfaceDefVolumeGrid);
    case DWG_AEC_TYPE_AECCSurfaceDefVolumeTin:
      return sizeof (Dwg_AECCSurfaceDefVolumeTin);
    case DWG_AEC_TYPE_AECCSurfaceDefWall:
      return sizeof (Dwg_AECCSurfaceDefWall);
    case DWG_AEC_TYPE_AECCSurfaceDefXMLFile:
      return sizeof (Dwg_AECCSurfaceDefXMLFile);
    case DWG_AEC_TYPE_AECCSurfaceOpExtrapolateObject:
      return sizeof (Dwg_AECCSurfaceOpExtrapolateObject);
    case DWG_AEC_TYPE_AECCSurveyPoint:
      return sizeof (Dwg_AECCSurveyPoint);
    case DWG_AEC_TYPE_AECCSvNetworkSetup:
      return sizeof (Dwg_AECCSvNetworkSetup);
    case DWG_AEC_TYPE_AECCTinTriangulator:
      return sizeof (Dwg_AECCTinTriangulator);
    case DWG_AEC_TYPE_AECCUColEquationLinear:
      return sizeof (Dwg_AECCUColEquationLinear);
    case DWG_AEC_TYPE_AECCUColEquationNonlinear:
      return sizeof (Dwg_AECCUColEquationNonlinear);
    case DWG_AEC_TYPE_AECCUDbColBlock:
      return sizeof (Dwg_AECCUDbColBlock);
    case DWG_AEC_TYPE_AECCUDbColCircArc2d:
      return sizeof (Dwg_AECCUDbColCircArc2d);
    case DWG_AEC_TYPE_AECCUDbColConCoincident:
      return sizeof (Dwg_AECCUDbColConCoincident);
    case DWG_AEC_TYPE_AECCUDbColConConcentric:
      return sizeof (Dwg_AECCUDbColConConcentric);
    case DWG_AEC_TYPE_AECCUDbColConEqualDistance:
      return sizeof (Dwg_AECCUDbColConEqualDistance);
    case DWG_AEC_TYPE_AECCUDbColConEqualRadius:
      return sizeof (Dwg_AECCUDbColConEqualRadius);
    case DWG_AEC_TYPE_AECCUDbColConMidpoint:
      return sizeof (Dwg_AECCUDbColConMidpoint);
    case DWG_AEC_TYPE_AECCUDbColConNormal:
      return sizeof (Dwg_AECCUDbColConNormal);
    case DWG_AEC_TYPE_AECCUDbColConParallel:
      return sizeof (Dwg_AECCUDbColConParallel);
    case DWG_AEC_TYPE_AECCUDbColConPerpendicular:
      return sizeof (Dwg_AECCUDbColConPerpendicular);
    case DWG_AEC_TYPE_AECCUDbColConSymmetric:
      return sizeof (Dwg_AECCUDbColConSymmetric);
    case DWG_AEC_TYPE_AECCUDbColConTangent:
      return sizeof (Dwg_AECCUDbColConTangent);
    case DWG_AEC_TYPE_AECCUDbColConnector:
      return sizeof (Dwg_AECCUDbColConnector);
    case DWG_AEC_TYPE_AECCUDbColConstraint:
      return sizeof (Dwg_AECCUDbColConstraint);
    case DWG_AEC_TYPE_AECCUDbColDimAngle:
      return sizeof (Dwg_AECCUDbColDimAngle);
    case DWG_AEC_TYPE_AECCUDbColDimDiameter:
      return sizeof (Dwg_AECCUDbColDimDiameter);
    case DWG_AEC_TYPE_AECCUDbColDimDistance:
      return sizeof (Dwg_AECCUDbColDimDistance);
    case DWG_AEC_TYPE_AECCUDbColDimLength:
      return sizeof (Dwg_AECCUDbColDimLength);
    case DWG_AEC_TYPE_AECCUDbColDimMajorRadius:
      return sizeof (Dwg_AECCUDbColDimMajorRadius);
    case DWG_AEC_TYPE_AECCUDbColDimMinorRadius:
      return sizeof (Dwg_AECCUDbColDimMinorRadius);
    case DWG_AEC_TYPE_AECCUDbColDimRadius:
      return sizeof (Dwg_AECCUDbColDimRadius);
    case DWG_AEC_TYPE_AECCUDbColDimension:
      return sizeof (Dwg_AECCUDbColDimension);
    case DWG_AEC_TYPE_AECCUDbColEllipArc2d:
      return sizeof (Dwg_AECCUDbColEllipArc2d);
    case DWG_AEC_TYPE_AECCUDbColGeometry:
      return sizeof (Dwg_AECCUDbColGeometry);
    case DWG_AEC_TYPE_AECCUDbColLayoutData:
      return sizeof (Dwg_AECCUDbColLayoutData);
    case DWG_AEC_TYPE_AECCUDbColLine2d:
      return sizeof (Dwg_AECCUDbColLine2d);
    case DWG_AEC_TYPE_AECCUDbColModAdd:
      return sizeof (Dwg_AECCUDbColModAdd);
    case DWG_AEC_TYPE_AECCUDbColModCutPlane:
      return sizeof (Dwg_AECCUDbColModCutPlane);
    case DWG_AEC_TYPE_AECCUDbColModExtrusion:
      return sizeof (Dwg_AECCUDbColModExtrusion);
    case DWG_AEC_TYPE_AECCUDbColModGroup:
      return sizeof (Dwg_AECCUDbColModGroup);
    case DWG_AEC_TYPE_AECCUDbColModPath:
      return sizeof (Dwg_AECCUDbColModPath);
    case DWG_AEC_TYPE_AECCUDbColModSubtract:
      return sizeof (Dwg_AECCUDbColModSubtract);
    case DWG_AEC_TYPE_AECCUDbColModTransition:
      return sizeof (Dwg_AECCUDbColModTransition);
    case DWG_AEC_TYPE_AECCUDbColModelDimension:
      return sizeof (Dwg_AECCUDbColModelDimension);
    case DWG_AEC_TYPE_AECCUDbColModelLimit:
      return sizeof (Dwg_AECCUDbColModelLimit);
    case DWG_AEC_TYPE_AECCUDbColModifier:
      return sizeof (Dwg_AECCUDbColModifier);
    case DWG_AEC_TYPE_AECCUDbColObject:
      return sizeof (Dwg_AECCUDbColObject);
    case DWG_AEC_TYPE_AECCUDbColParameter:
      return sizeof (Dwg_AECCUDbColParameter);
    case DWG_AEC_TYPE_AECCUDbColPoint2d:
      return sizeof (Dwg_AECCUDbColPoint2d);
    case DWG_AEC_TYPE_AECCUDbColProfile:
      return sizeof (Dwg_AECCUDbColProfile);
    case DWG_AEC_TYPE_AECCUDbColWorkPlane:
      return sizeof (Dwg_AECCUDbColWorkPlane);
    case DWG_AEC_TYPE_AECCUDbColWorkPlaneLimit:
      return sizeof (Dwg_AECCUDbColWorkPlaneLimit);
    case DWG_AEC_TYPE_AECCUDbColWorkPlaneRef:
      return sizeof (Dwg_AECCUDbColWorkPlaneRef);
    case DWG_AEC_TYPE_AECCUDbDispRepColBlock:
      return sizeof (Dwg_AECCUDbDispRepColBlock);
    case DWG_AEC_TYPE_AECCUDbDispRepColCircArc2d:
      return sizeof (Dwg_AECCUDbDispRepColCircArc2d);
    case DWG_AEC_TYPE_AECCUDbDispRepColConCoincident:
      return sizeof (Dwg_AECCUDbDispRepColConCoincident);
    case DWG_AEC_TYPE_AECCUDbDispRepColConConcentric:
      return sizeof (Dwg_AECCUDbDispRepColConConcentric);
    case DWG_AEC_TYPE_AECCUDbDispRepColConEqualDistance:
      return sizeof (Dwg_AECCUDbDispRepColConEqualDistance);
    case DWG_AEC_TYPE_AECCUDbDispRepColConEqualRadius:
      return sizeof (Dwg_AECCUDbDispRepColConEqualRadius);
    case DWG_AEC_TYPE_AECCUDbDispRepColConMidpoint:
      return sizeof (Dwg_AECCUDbDispRepColConMidpoint);
    case DWG_AEC_TYPE_AECCUDbDispRepColConNormal:
      return sizeof (Dwg_AECCUDbDispRepColConNormal);
    case DWG_AEC_TYPE_AECCUDbDispRepColConParallel:
      return sizeof (Dwg_AECCUDbDispRepColConParallel);
    case DWG_AEC_TYPE_AECCUDbDispRepColConPerpendicular:
      return sizeof (Dwg_AECCUDbDispRepColConPerpendicular);
    case DWG_AEC_TYPE_AECCUDbDispRepColConSymmetric:
      return sizeof (Dwg_AECCUDbDispRepColConSymmetric);
    case DWG_AEC_TYPE_AECCUDbDispRepColConTangent:
      return sizeof (Dwg_AECCUDbDispRepColConTangent);
    case DWG_AEC_TYPE_AECCUDbDispRepColConnector:
      return sizeof (Dwg_AECCUDbDispRepColConnector);
    case DWG_AEC_TYPE_AECCUDbDispRepColDimAngle:
      return sizeof (Dwg_AECCUDbDispRepColDimAngle);
    case DWG_AEC_TYPE_AECCUDbDispRepColDimDiameter:
      return sizeof (Dwg_AECCUDbDispRepColDimDiameter);
    case DWG_AEC_TYPE_AECCUDbDispRepColDimDistance:
      return sizeof (Dwg_AECCUDbDispRepColDimDistance);
    case DWG_AEC_TYPE_AECCUDbDispRepColDimLength:
      return sizeof (Dwg_AECCUDbDispRepColDimLength);
    case DWG_AEC_TYPE_AECCUDbDispRepColDimMajorRadius:
      return sizeof (Dwg_AECCUDbDispRepColDimMajorRadius);
    case DWG_AEC_TYPE_AECCUDbDispRepColDimMinorRadius:
      return sizeof (Dwg_AECCUDbDispRepColDimMinorRadius);
    case DWG_AEC_TYPE_AECCUDbDispRepColDimRadius:
      return sizeof (Dwg_AECCUDbDispRepColDimRadius);
    case DWG_AEC_TYPE_AECCUDbDispRepColEllipArc2d:
      return sizeof (Dwg_AECCUDbDispRepColEllipArc2d);
    case DWG_AEC_TYPE_AECCUDbDispRepColLayoutData:
      return sizeof (Dwg_AECCUDbDispRepColLayoutData);
    case DWG_AEC_TYPE_AECCUDbDispRepColLine2d:
      return sizeof (Dwg_AECCUDbDispRepColLine2d);
    case DWG_AEC_TYPE_AECCUDbDispRepColModAdd:
      return sizeof (Dwg_AECCUDbDispRepColModAdd);
    case DWG_AEC_TYPE_AECCUDbDispRepColModCutPlane:
      return sizeof (Dwg_AECCUDbDispRepColModCutPlane);
    case DWG_AEC_TYPE_AECCUDbDispRepColModExtrusion:
      return sizeof (Dwg_AECCUDbDispRepColModExtrusion);
    case DWG_AEC_TYPE_AECCUDbDispRepColModGroup:
      return sizeof (Dwg_AECCUDbDispRepColModGroup);
    case DWG_AEC_TYPE_AECCUDbDispRepColModPath:
      return sizeof (Dwg_AECCUDbDispRepColModPath);
    case DWG_AEC_TYPE_AECCUDbDispRepColModSubtract:
      return sizeof (Dwg_AECCUDbDispRepColModSubtract);
    case DWG_AEC_TYPE_AECCUDbDispRepColModTransition:
      return sizeof (Dwg_AECCUDbDispRepColModTransition);
    case DWG_AEC_TYPE_AECCUDbDispRepColModifier:
      return sizeof (Dwg_AECCUDbDispRepColModifier);
    case DWG_AEC_TYPE_AECCUDbDispRepColPoint2d:
      return sizeof (Dwg_AECCUDbDispRepColPoint2d);
    case DWG_AEC_TYPE_AECCUDbDispRepColProfile:
      return sizeof (Dwg_AECCUDbDispRepColProfile);
    case DWG_AEC_TYPE_AECCUDbDispRepColWorkPlane:
      return sizeof (Dwg_AECCUDbDispRepColWorkPlane);
    case DWG_AEC_TYPE_AECCUDbDispRepColWorkPlaneRef:
      return sizeof (Dwg_AECCUDbDispRepColWorkPlaneRef);
    case DWG_AEC_TYPE_AECCUDbVarsAeccuCol:
      return sizeof (Dwg_AECCUDbVarsAeccuCol);
    case DWG_AEC_TYPE_AECCUImpColBlock:
      return sizeof (Dwg_AECCUImpColBlock);
    case DWG_AEC_TYPE_AECCUImpColCircArc2d:
      return sizeof (Dwg_AECCUImpColCircArc2d);
    case DWG_AEC_TYPE_AECCUImpColConCoincident:
      return sizeof (Dwg_AECCUImpColConCoincident);
    case DWG_AEC_TYPE_AECCUImpColConConcentric:
      return sizeof (Dwg_AECCUImpColConConcentric);
    case DWG_AEC_TYPE_AECCUImpColConEqualDistance:
      return sizeof (Dwg_AECCUImpColConEqualDistance);
    case DWG_AEC_TYPE_AECCUImpColConEqualRadius:
      return sizeof (Dwg_AECCUImpColConEqualRadius);
    case DWG_AEC_TYPE_AECCUImpColConMidpoint:
      return sizeof (Dwg_AECCUImpColConMidpoint);
    case DWG_AEC_TYPE_AECCUImpColConNormal:
      return sizeof (Dwg_AECCUImpColConNormal);
    case DWG_AEC_TYPE_AECCUImpColConParallel:
      return sizeof (Dwg_AECCUImpColConParallel);
    case DWG_AEC_TYPE_AECCUImpColConPerpendicular:
      return sizeof (Dwg_AECCUImpColConPerpendicular);
    case DWG_AEC_TYPE_AECCUImpColConSymmetric:
      return sizeof (Dwg_AECCUImpColConSymmetric);
    case DWG_AEC_TYPE_AECCUImpColConTangent:
      return sizeof (Dwg_AECCUImpColConTangent);
    case DWG_AEC_TYPE_AECCUImpColConnector:
      return sizeof (Dwg_AECCUImpColConnector);
    case DWG_AEC_TYPE_AECCUImpColConstraint:
      return sizeof (Dwg_AECCUImpColConstraint);
    case DWG_AEC_TYPE_AECCUImpColDimAngle:
      return sizeof (Dwg_AECCUImpColDimAngle);
    case DWG_AEC_TYPE_AECCUImpColDimDiameter:
      return sizeof (Dwg_AECCUImpColDimDiameter);
    case DWG_AEC_TYPE_AECCUImpColDimDistance:
      return sizeof (Dwg_AECCUImpColDimDistance);
    case DWG_AEC_TYPE_AECCUImpColDimLength:
      return sizeof (Dwg_AECCUImpColDimLength);
    case DWG_AEC_TYPE_AECCUImpColDimMajorRadius:
      return sizeof (Dwg_AECCUImpColDimMajorRadius);
    case DWG_AEC_TYPE_AECCUImpColDimMinorRadius:
      return sizeof (Dwg_AECCUImpColDimMinorRadius);
    case DWG_AEC_TYPE_AECCUImpColDimRadius:
      return sizeof (Dwg_AECCUImpColDimRadius);
    case DWG_AEC_TYPE_AECCUImpColDimension:
      return sizeof (Dwg_AECCUImpColDimension);
    case DWG_AEC_TYPE_AECCUImpColEllipArc2d:
      return sizeof (Dwg_AECCUImpColEllipArc2d);
    case DWG_AEC_TYPE_AECCUImpColGeometry:
      return sizeof (Dwg_AECCUImpColGeometry);
    case DWG_AEC_TYPE_AECCUImpColLayoutData:
      return sizeof (Dwg_AECCUImpColLayoutData);
    case DWG_AEC_TYPE_AECCUImpColLine2d:
      return sizeof (Dwg_AECCUImpColLine2d);
    case DWG_AEC_TYPE_AECCUImpColModAdd:
      return sizeof (Dwg_AECCUImpColModAdd);
    case DWG_AEC_TYPE_AECCUImpColModCutPlane:
      return sizeof (Dwg_AECCUImpColModCutPlane);
    case DWG_AEC_TYPE_AECCUImpColModExtrusion:
      return sizeof (Dwg_AECCUImpColModExtrusion);
    case DWG_AEC_TYPE_AECCUImpColModGroup:
      return sizeof (Dwg_AECCUImpColModGroup);
    case DWG_AEC_TYPE_AECCUImpColModPath:
      return sizeof (Dwg_AECCUImpColModPath);
    case DWG_AEC_TYPE_AECCUImpColModSubtract:
      return sizeof (Dwg_AECCUImpColModSubtract);
    case DWG_AEC_TYPE_AECCUImpColModTransition:
      return sizeof (Dwg_AECCUImpColModTransition);
    case DWG_AEC_TYPE_AECCUImpColModelDimension:
      return sizeof (Dwg_AECCUImpColModelDimension);
    case DWG_AEC_TYPE_AECCUImpColModelLimit:
      return sizeof (Dwg_AECCUImpColModelLimit);
    case DWG_AEC_TYPE_AECCUImpColModifier:
      return sizeof (Dwg_AECCUImpColModifier);
    case DWG_AEC_TYPE_AECCUImpColObject:
      return sizeof (Dwg_AECCUImpColObject);
    case DWG_AEC_TYPE_AECCUImpColParameter:
      return sizeof (Dwg_AECCUImpColParameter);
    case DWG_AEC_TYPE_AECCUImpColPoint2d:
      return sizeof (Dwg_AECCUImpColPoint2d);
    case DWG_AEC_TYPE_AECCUImpColProfile:
      return sizeof (Dwg_AECCUImpColProfile);
    case DWG_AEC_TYPE_AECCUImpColWorkPlane:
      return sizeof (Dwg_AECCUImpColWorkPlane);
    case DWG_AEC_TYPE_AECCUImpColWorkPlaneLimit:
      return sizeof (Dwg_AECCUImpColWorkPlaneLimit);
    case DWG_AEC_TYPE_AECCUImpColWorkPlaneRef:
      return sizeof (Dwg_AECCUImpColWorkPlaneRef);
    case DWG_AEC_TYPE_AECCUnicodeContainer:
      return sizeof (Dwg_AECCUnicodeContainer);
    case DWG_AEC_TYPE_AECCUnknownGroupData:
      return sizeof (Dwg_AECCUnknownGroupData);
    case DWG_AEC_TYPE_AECCVAArcPoint:
      return sizeof (Dwg_AECCVAArcPoint);
    case DWG_AEC_TYPE_AECCVAArcPointImp:
      return sizeof (Dwg_AECCVAArcPointImp);
    case DWG_AEC_TYPE_AECCVAArcRadius:
      return sizeof (Dwg_AECCVAArcRadius);
    case DWG_AEC_TYPE_AECCVAArcRadiusImp:
      return sizeof (Dwg_AECCVAArcRadiusImp);
    case DWG_AEC_TYPE_AECCVAAsymmetricParabola:
      return sizeof (Dwg_AECCVAAsymmetricParabola);
    case DWG_AEC_TYPE_AECCVAAsymmetricParabolaImp:
      return sizeof (Dwg_AECCVAAsymmetricParabolaImp);
    case DWG_AEC_TYPE_AECCVABaseCurve:
      return sizeof (Dwg_AECCVABaseCurve);
    case DWG_AEC_TYPE_AECCVACircularCurve:
      return sizeof (Dwg_AECCVACircularCurve);
    case DWG_AEC_TYPE_AECCVACircularCurve3ThroughPt:
      return sizeof (Dwg_AECCVACircularCurve3ThroughPt);
    case DWG_AEC_TYPE_AECCVACircularCurve3ThroughPtImp:
      return sizeof (Dwg_AECCVACircularCurve3ThroughPtImp);
    case DWG_AEC_TYPE_AECCVACircularCurveImp:
      return sizeof (Dwg_AECCVACircularCurveImp);
    case DWG_AEC_TYPE_AECCVACurve:
      return sizeof (Dwg_AECCVACurve);
    case DWG_AEC_TYPE_AECCVACurve2PtGrade:
      return sizeof (Dwg_AECCVACurve2PtGrade);
    case DWG_AEC_TYPE_AECCVACurve2PtGradeImp:
      return sizeof (Dwg_AECCVACurve2PtGradeImp);
    case DWG_AEC_TYPE_AECCVACurve2PtPar:
      return sizeof (Dwg_AECCVACurve2PtPar);
    case DWG_AEC_TYPE_AECCVACurve2PtParImp:
      return sizeof (Dwg_AECCVACurve2PtParImp);
    case DWG_AEC_TYPE_AECCVACurve3Pt:
      return sizeof (Dwg_AECCVACurve3Pt);
    case DWG_AEC_TYPE_AECCVACurve3PtImp:
      return sizeof (Dwg_AECCVACurve3PtImp);
    case DWG_AEC_TYPE_AECCVACurveFreeBase:
      return sizeof (Dwg_AECCVACurveFreeBase);
    case DWG_AEC_TYPE_AECCVACurveFreeBaseImp:
      return sizeof (Dwg_AECCVACurveFreeBaseImp);
    case DWG_AEC_TYPE_AECCVACurveFreeKValue:
      return sizeof (Dwg_AECCVACurveFreeKValue);
    case DWG_AEC_TYPE_AECCVACurveFreeLength:
      return sizeof (Dwg_AECCVACurveFreeLength);
    case DWG_AEC_TYPE_AECCVACurveFreePoint:
      return sizeof (Dwg_AECCVACurveFreePoint);
    case DWG_AEC_TYPE_AECCVACurveFreePointImp:
      return sizeof (Dwg_AECCVACurveFreePointImp);
    case DWG_AEC_TYPE_AECCVACurveFreeRadius:
      return sizeof (Dwg_AECCVACurveFreeRadius);
    case DWG_AEC_TYPE_AECCVACurveFromEntParam:
      return sizeof (Dwg_AECCVACurveFromEntParam);
    case DWG_AEC_TYPE_AECCVACurveFromEntParamImp:
      return sizeof (Dwg_AECCVACurveFromEntParamImp);
    case DWG_AEC_TYPE_AECCVACurveFromEntPointGrade:
      return sizeof (Dwg_AECCVACurveFromEntPointGrade);
    case DWG_AEC_TYPE_AECCVACurveFromEntPointGradeImp:
      return sizeof (Dwg_AECCVACurveFromEntPointGradeImp);
    case DWG_AEC_TYPE_AECCVACurveImp:
      return sizeof (Dwg_AECCVACurveImp);
    case DWG_AEC_TYPE_AECCVACurveImp_Curve2009Data:
      return sizeof (Dwg_AECCVACurveImp_Curve2009Data);
    case DWG_AEC_TYPE_AECCVAEntity:
      return sizeof (Dwg_AECCVAEntity);
    case DWG_AEC_TYPE_AECCVAEntityImp:
      return sizeof (Dwg_AECCVAEntityImp);
    case DWG_AEC_TYPE_AECCVAHighLowPointArc:
      return sizeof (Dwg_AECCVAHighLowPointArc);
    case DWG_AEC_TYPE_AECCVAHighLowPointArcImp:
      return sizeof (Dwg_AECCVAHighLowPointArcImp);
    case DWG_AEC_TYPE_AECCVAHighLowPointParabola:
      return sizeof (Dwg_AECCVAHighLowPointParabola);
    case DWG_AEC_TYPE_AECCVAHighLowPointParabolaImp:
      return sizeof (Dwg_AECCVAHighLowPointParabolaImp);
    case DWG_AEC_TYPE_AECCVATangent:
      return sizeof (Dwg_AECCVATangent);
    case DWG_AEC_TYPE_AECCVATangent2Pt:
      return sizeof (Dwg_AECCVATangent2Pt);
    case DWG_AEC_TYPE_AECCVATangent2PtImp:
      return sizeof (Dwg_AECCVATangent2PtImp);
    case DWG_AEC_TYPE_AECCVATangentFree:
      return sizeof (Dwg_AECCVATangentFree);
    case DWG_AEC_TYPE_AECCVATangentThrPt:
      return sizeof (Dwg_AECCVATangentThrPt);
    case DWG_AEC_TYPE_AECCVATangentThrPtImp:
      return sizeof (Dwg_AECCVATangentThrPtImp);
    case DWG_AEC_TYPE_AECCVAUnkEntity:
      return sizeof (Dwg_AECCVAUnkEntity);
    case DWG_AEC_TYPE_AECCVAUnkEntityImp:
      return sizeof (Dwg_AECCVAUnkEntityImp);
    case DWG_AEC_TYPE_AECCVariant:
      return sizeof (Dwg_AECCVariant);
    case DWG_AEC_TYPE_AECCVariant1:
      return sizeof (Dwg_AECCVariant1);
    case DWG_AEC_TYPE_AECCVariant2:
      return sizeof (Dwg_AECCVariant2);
    case DWG_AEC_TYPE_AECCVariantArray:
      return sizeof (Dwg_AECCVariantArray);
    case DWG_AEC_TYPE_AECCVariantExpression:
      return sizeof (Dwg_AECCVariantExpression);
    case DWG_AEC_TYPE_AECCWatershed:
      return sizeof (Dwg_AECCWatershed);
    case DWG_AEC_TYPE_AECCWatershedBPoint:
      return sizeof (Dwg_AECCWatershedBPoint);
    case DWG_AEC_TYPE_AECCWatershedBSegment:
      return sizeof (Dwg_AECCWatershedBSegment);
    case DWG_AEC_TYPE_AECCWatershedDepression:
      return sizeof (Dwg_AECCWatershedDepression);
    case DWG_AEC_TYPE_AECCWatershedFlatArea:
      return sizeof (Dwg_AECCWatershedFlatArea);
    case DWG_AEC_TYPE_AECCWatershedMultiDrain:
      return sizeof (Dwg_AECCWatershedMultiDrain);
    case DWG_AEC_TYPE_AECCWatershedMultiDrainNotch:
      return sizeof (Dwg_AECCWatershedMultiDrainNotch);
    case DWG_AEC_TYPE_AECCWatershedOffset:
      return sizeof (Dwg_AECCWatershedOffset);
    case DWG_AEC_TYPE_AECCXRefHeader:
      return sizeof (Dwg_AECCXRefHeader);
    default:
      return 0;
    }
}
#endif /* IS_DECODER */

/* any owned implementation object of an AECC class, with the header already
   handled by the AEC_ImpObj */
static int DWG_PRIVATE_N (ACTION, AECC_ImpObj) (
    Dwg_AEC_ImpObj *restrict _obj, Bit_Chain *dat, Bit_Chain *hdl_dat,
    Bit_Chain *str_dat, Dwg_Object *restrict obj)
{
  int error = 0;
  switch ((int)_obj->type)
    {
    case DWG_AEC_TYPE_AECCAlignmentCantCriticalStation:
      AEC_DISPATCH (AECCAlignmentCantCriticalStation);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCrossSlope:
      AEC_DISPATCH (AECCAlignmentCrossSlope);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurve:
      AEC_DISPATCH (AECCAlignmentCurve);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveData:
      AEC_DISPATCH (AECCAlignmentCurveData);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveData_Cant:
      AEC_DISPATCH (AECCAlignmentCurveData_Cant);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveDetails:
      AEC_DISPATCH (AECCAlignmentCurveDetails);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveDetails_SuperelevationCriteriaInfo:
      AEC_DISPATCH (AECCAlignmentCurveDetails_SuperelevationCriteriaInfo);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveDetails_UnknownSECriteriaData:
      AEC_DISPATCH (AECCAlignmentCurveDetails_UnknownSECriteriaData);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveGeometry:
      AEC_DISPATCH (AECCAlignmentCurveGeometry);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveLabel:
      AEC_DISPATCH (AECCAlignmentCurveLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentCurveStationData:
      AEC_DISPATCH (AECCAlignmentCurveStationData);
      break;
    case DWG_AEC_TYPE_AECCAlignmentDesignSpeed:
      AEC_DISPATCH (AECCAlignmentDesignSpeed);
      break;
    case DWG_AEC_TYPE_AECCAlignmentDesignSpeedLabel:
      AEC_DISPATCH (AECCAlignmentDesignSpeedLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentEntity:
      AEC_DISPATCH (AECCAlignmentEntity);
      break;
    case DWG_AEC_TYPE_AECCAlignmentEntityIndex:
      AEC_DISPATCH (AECCAlignmentEntityIndex);
      break;
    case DWG_AEC_TYPE_AECCAlignmentGeometryPointLabel:
      AEC_DISPATCH (AECCAlignmentGeometryPointLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentLabelData:
      AEC_DISPATCH (AECCAlignmentLabelData);
      break;
    case DWG_AEC_TYPE_AECCAlignmentLabelItem:
      AEC_DISPATCH (AECCAlignmentLabelItem);
      break;
    case DWG_AEC_TYPE_AECCAlignmentLabelOffset:
      AEC_DISPATCH (AECCAlignmentLabelOffset);
      break;
    case DWG_AEC_TYPE_AECCAlignmentLabelOffsetInt:
      AEC_DISPATCH (AECCAlignmentLabelOffsetInt);
      break;
    case DWG_AEC_TYPE_AECCAlignmentLineLabel:
      AEC_DISPATCH (AECCAlignmentLineLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentMajorStationLabel:
      AEC_DISPATCH (AECCAlignmentMajorStationLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentMaskingRegion:
      AEC_DISPATCH (AECCAlignmentMaskingRegion);
      break;
    case DWG_AEC_TYPE_AECCAlignmentMaskingRegion_UnkData02:
      AEC_DISPATCH (AECCAlignmentMaskingRegion_UnkData02);
      break;
    case DWG_AEC_TYPE_AECCAlignmentMinorStationLabel:
      AEC_DISPATCH (AECCAlignmentMinorStationLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSECriteriaProps:
      AEC_DISPATCH (AECCAlignmentSECriteriaProps);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSECriticalStation:
      AEC_DISPATCH (AECCAlignmentSECriticalStation);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSEData:
      AEC_DISPATCH (AECCAlignmentSEData);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSELane:
      AEC_DISPATCH (AECCAlignmentSELane);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSELimits:
      AEC_DISPATCH (AECCAlignmentSELimits);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSEParameter:
      AEC_DISPATCH (AECCAlignmentSEParameter);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSegmentLabel:
      AEC_DISPATCH (AECCAlignmentSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSegmentLabelData:
      AEC_DISPATCH (AECCAlignmentSegmentLabelData);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSpiralLabel:
      AEC_DISPATCH (AECCAlignmentSpiralLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentStationEquationLabel:
      AEC_DISPATCH (AECCAlignmentStationEquationLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentStationEquations:
      AEC_DISPATCH (AECCAlignmentStationEquations);
      break;
    case DWG_AEC_TYPE_AECCAlignmentSuperElevation:
      AEC_DISPATCH (AECCAlignmentSuperElevation);
      break;
    case DWG_AEC_TYPE_AECCAlignmentTangentIntersectionLabel:
      AEC_DISPATCH (AECCAlignmentTangentIntersectionLabel);
      break;
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj:
      AEC_DISPATCH (AECCAlignmentUnkSubObj);
      break;
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj2:
      AEC_DISPATCH (AECCAlignmentUnkSubObj2);
      break;
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj3:
      AEC_DISPATCH (AECCAlignmentUnkSubObj3);
      break;
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj4:
      AEC_DISPATCH (AECCAlignmentUnkSubObj4);
      break;
    case DWG_AEC_TYPE_AECCAlignmentUnkSubObj5:
      AEC_DISPATCH (AECCAlignmentUnkSubObj5);
      break;
    case DWG_AEC_TYPE_AECCAssemblyGroup:
      AEC_DISPATCH (AECCAssemblyGroup);
      break;
    case DWG_AEC_TYPE_AECCAssemblyGroupEntry:
      AEC_DISPATCH (AECCAssemblyGroupEntry);
      break;
    case DWG_AEC_TYPE_AECCAssemblyOffsetNode:
      AEC_DISPATCH (AECCAssemblyOffsetNode);
      break;
    case DWG_AEC_TYPE_AECCBFParabola:
      AEC_DISPATCH (AECCBFParabola);
      break;
    case DWG_AEC_TYPE_AECCBFParabolaImp:
      AEC_DISPATCH (AECCBFParabolaImp);
      break;
    case DWG_AEC_TYPE_AECCBFVAlignFixedParabola:
      AEC_DISPATCH (AECCBFVAlignFixedParabola);
      break;
    case DWG_AEC_TYPE_AECCBFVAlignFixedParabolaImp:
      AEC_DISPATCH (AECCBFVAlignFixedParabolaImp);
      break;
    case DWG_AEC_TYPE_AECCBFVAlignFloatParabola:
      AEC_DISPATCH (AECCBFVAlignFloatParabola);
      break;
    case DWG_AEC_TYPE_AECCBFVAlignFloatParabolaImp:
      AEC_DISPATCH (AECCBFVAlignFloatParabolaImp);
      break;
    case DWG_AEC_TYPE_AECCBaseLabelTraits:
      AEC_DISPATCH (AECCBaseLabelTraits);
      break;
    case DWG_AEC_TYPE_AECCBinaryData:
      AEC_DISPATCH (AECCBinaryData);
      break;
    case DWG_AEC_TYPE_AECCBinaryDataString:
      AEC_DISPATCH (AECCBinaryDataString);
      break;
    case DWG_AEC_TYPE_AECCBridgeProjectionInfo:
      AEC_DISPATCH (AECCBridgeProjectionInfo);
      break;
    case DWG_AEC_TYPE_AECCCornerRadiusAlignmentData:
      AEC_DISPATCH (AECCCornerRadiusAlignmentData);
      break;
    case DWG_AEC_TYPE_AECCCorridorBaseline:
      AEC_DISPATCH (AECCCorridorBaseline);
      break;
    case DWG_AEC_TYPE_AECCCorridorFeatureCollection:
      AEC_DISPATCH (AECCCorridorFeatureCollection);
      break;
    case DWG_AEC_TYPE_AECCCorridorFeatureItem:
      AEC_DISPATCH (AECCCorridorFeatureItem);
      break;
    case DWG_AEC_TYPE_AECCCorridorFeatureStyle:
      AEC_DISPATCH (AECCCorridorFeatureStyle);
      break;
    case DWG_AEC_TYPE_AECCCorridorItem:
      AEC_DISPATCH (AECCCorridorItem);
      break;
    case DWG_AEC_TYPE_AECCCorridorItem_AngularCorrection:
      AEC_DISPATCH (AECCCorridorItem_AngularCorrection);
      break;
    case DWG_AEC_TYPE_AECCCorridorOffsetData:
      AEC_DISPATCH (AECCCorridorOffsetData);
      break;
    case DWG_AEC_TYPE_AECCCorridorPart:
      AEC_DISPATCH (AECCCorridorPart);
      break;
    case DWG_AEC_TYPE_AECCCorridorRegion:
      AEC_DISPATCH (AECCCorridorRegion);
      break;
    case DWG_AEC_TYPE_AECCCorridorSlopePattern:
      AEC_DISPATCH (AECCCorridorSlopePattern);
      break;
    case DWG_AEC_TYPE_AECCCorridorSlopePattern_FeatureLineInfo:
      AEC_DISPATCH (AECCCorridorSlopePattern_FeatureLineInfo);
      break;
    case DWG_AEC_TYPE_AECCCorridorStation:
      AEC_DISPATCH (AECCCorridorStation);
      break;
    case DWG_AEC_TYPE_AECCDbAlignStnLabelsDlgTemplate:
      AEC_DISPATCH (AECCDbAlignStnLabelsDlgTemplate);
      break;
    case DWG_AEC_TYPE_AECCDbAlignment:
      AEC_DISPATCH (AECCDbAlignment);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentCantLabeling:
      AEC_DISPATCH (AECCDbAlignmentCantLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentCurveLabel:
      AEC_DISPATCH (AECCDbAlignmentCurveLabel);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentDesignCheckSet:
      AEC_DISPATCH (AECCDbAlignmentDesignCheckSet);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentDesignSpeedLabeling:
      AEC_DISPATCH (AECCDbAlignmentDesignSpeedLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentGeomPointLabeling:
      AEC_DISPATCH (AECCDbAlignmentGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentIndexedPILabel:
      AEC_DISPATCH (AECCDbAlignmentIndexedPILabel);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentLabeling:
      AEC_DISPATCH (AECCDbAlignmentLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentMinorStationLabeling:
      AEC_DISPATCH (AECCDbAlignmentMinorStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentPILabel:
      AEC_DISPATCH (AECCDbAlignmentPILabel);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentPILabeling:
      AEC_DISPATCH (AECCDbAlignmentPILabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentParcelNode:
      AEC_DISPATCH (AECCDbAlignmentParcelNode);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentSpiralLabel:
      AEC_DISPATCH (AECCDbAlignmentSpiralLabel);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentStaEquLabeling:
      AEC_DISPATCH (AECCDbAlignmentStaEquLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentStationLabeling:
      AEC_DISPATCH (AECCDbAlignmentStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentStyle:
      AEC_DISPATCH (AECCDbAlignmentStyle);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentSuperelevationLabeling:
      AEC_DISPATCH (AECCDbAlignmentSuperelevationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentTable:
      AEC_DISPATCH (AECCDbAlignmentTable);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentTangentLabel:
      AEC_DISPATCH (AECCDbAlignmentTangentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbAlignmentVAGeomPointLabeling:
      AEC_DISPATCH (AECCDbAlignmentVAGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAnnotation:
      AEC_DISPATCH (AECCDbAnnotation);
      break;
    case DWG_AEC_TYPE_AECCDbAppurtenance:
      AEC_DISPATCH (AECCDbAppurtenance);
      break;
    case DWG_AEC_TYPE_AECCDbAppurtenanceLabel:
      AEC_DISPATCH (AECCDbAppurtenanceLabel);
      break;
    case DWG_AEC_TYPE_AECCDbAppurtenanceProfileLabel:
      AEC_DISPATCH (AECCDbAppurtenanceProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbAppurtenanceStyle:
      AEC_DISPATCH (AECCDbAppurtenanceStyle);
      break;
    case DWG_AEC_TYPE_AECCDbAssembly:
      AEC_DISPATCH (AECCDbAssembly);
      break;
    case DWG_AEC_TYPE_AECCDbAssemblyStyle:
      AEC_DISPATCH (AECCDbAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECCDbAutoCorridorFeatureLine:
      AEC_DISPATCH (AECCDbAutoCorridorFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCDbAutoFeatureLabeling:
      AEC_DISPATCH (AECCDbAutoFeatureLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbAutoFeatureLine:
      AEC_DISPATCH (AECCDbAutoFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCDbBandStyleSetData:
      AEC_DISPATCH (AECCDbBandStyleSetData);
      break;
    case DWG_AEC_TYPE_AECCDbBuildingElementCol:
      AEC_DISPATCH (AECCDbBuildingElementCol);
      break;
    case DWG_AEC_TYPE_AECCDbBuildingSite:
      AEC_DISPATCH (AECCDbBuildingSite);
      break;
    case DWG_AEC_TYPE_AECCDbBuildingSiteStyle:
      AEC_DISPATCH (AECCDbBuildingSiteStyle);
      break;
    case DWG_AEC_TYPE_AECCDbCFDBBoundedVolume:
      AEC_DISPATCH (AECCDbCFDBBoundedVolume);
      break;
    case DWG_AEC_TYPE_AECCDbCFDBData:
      AEC_DISPATCH (AECCDbCFDBData);
      break;
    case DWG_AEC_TYPE_AECCDbCFDBVolumeSet:
      AEC_DISPATCH (AECCDbCFDBVolumeSet);
      break;
    case DWG_AEC_TYPE_AECCDbCFDBVolumeSurface:
      AEC_DISPATCH (AECCDbCFDBVolumeSurface);
      break;
    case DWG_AEC_TYPE_AECCDbCSVGrid:
      AEC_DISPATCH (AECCDbCSVGrid);
      break;
    case DWG_AEC_TYPE_AECCDbCSVViewportConfig:
      AEC_DISPATCH (AECCDbCSVViewportConfig);
      break;
    case DWG_AEC_TYPE_AECCDbCantBandLabeling:
      AEC_DISPATCH (AECCDbCantBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbCantDiagram:
      AEC_DISPATCH (AECCDbCantDiagram);
      break;
    case DWG_AEC_TYPE_AECCDbCatchmentArea:
      AEC_DISPATCH (AECCDbCatchmentArea);
      break;
    case DWG_AEC_TYPE_AECCDbCatchmentAreaGroup:
      AEC_DISPATCH (AECCDbCatchmentAreaGroup);
      break;
    case DWG_AEC_TYPE_AECCDbCatchmentAreaGroups:
      AEC_DISPATCH (AECCDbCatchmentAreaGroups);
      break;
    case DWG_AEC_TYPE_AECCDbCatchmentAreaLabel:
      AEC_DISPATCH (AECCDbCatchmentAreaLabel);
      break;
    case DWG_AEC_TYPE_AECCDbCatchmentAreaStyle:
      AEC_DISPATCH (AECCDbCatchmentAreaStyle);
      break;
    case DWG_AEC_TYPE_AECCDbCivilViewportConfig:
      AEC_DISPATCH (AECCDbCivilViewportConfig);
      break;
    case DWG_AEC_TYPE_AECCDbClassFolderNode:
      AEC_DISPATCH (AECCDbClassFolderNode);
      break;
    case DWG_AEC_TYPE_AECCDbClassNode:
      AEC_DISPATCH (AECCDbClassNode);
      break;
    case DWG_AEC_TYPE_AECCDbCogoBandLabeling:
      AEC_DISPATCH (AECCDbCogoBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbCogoPoint:
      AEC_DISPATCH (AECCDbCogoPoint);
      break;
    case DWG_AEC_TYPE_AECCDbCorridor:
      AEC_DISPATCH (AECCDbCorridor);
      break;
    case DWG_AEC_TYPE_AECCDbCorridorStyle:
      AEC_DISPATCH (AECCDbCorridorStyle);
      break;
    case DWG_AEC_TYPE_AECCDbCrossingPipeProfileLabel:
      AEC_DISPATCH (AECCDbCrossingPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbCrossingPressurePipeProfileLabel:
      AEC_DISPATCH (AECCDbCrossingPressurePipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbCurveScheduleTable:
      AEC_DISPATCH (AECCDbCurveScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbDictRecord:
      AEC_DISPATCH (AECCDbDictRecord);
      break;
    case DWG_AEC_TYPE_AECCDbDispRep:
      AEC_DISPATCH (AECCDbDispRep);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAppurtenance:
      AEC_DISPATCH (AECCDbDispRepAppurtenance);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAppurtenanceCSV:
      AEC_DISPATCH (AECCDbDispRepAppurtenanceCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLine:
      AEC_DISPATCH (AECCDbDispRepAutoCorridorFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLineProfile:
      AEC_DISPATCH (AECCDbDispRepAutoCorridorFeatureLineProfile);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLineSection:
      AEC_DISPATCH (AECCDbDispRepAutoCorridorFeatureLineSection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLine:
      AEC_DISPATCH (AECCDbDispRepAutoFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineCSV:
      AEC_DISPATCH (AECCDbDispRepAutoFeatureLineCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineProfile:
      AEC_DISPATCH (AECCDbDispRepAutoFeatureLineProfile);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineSection:
      AEC_DISPATCH (AECCDbDispRepAutoFeatureLineSection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepBSUtilConnector:
      AEC_DISPATCH (AECCDbDispRepBSUtilConnector);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepBuildingSite:
      AEC_DISPATCH (AECCDbDispRepBuildingSite);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepCSVStationSlider:
      AEC_DISPATCH (AECCDbDispRepCSVStationSlider);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepCantDiagram:
      AEC_DISPATCH (AECCDbDispRepCantDiagram);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepCatchmentArea:
      AEC_DISPATCH (AECCDbDispRepCatchmentArea);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLine:
      AEC_DISPATCH (AECCDbDispRepFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLineCSV:
      AEC_DISPATCH (AECCDbDispRepFeatureLineCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLineProfile:
      AEC_DISPATCH (AECCDbDispRepFeatureLineProfile);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepFeatureLineSection:
      AEC_DISPATCH (AECCDbDispRepFeatureLineSection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepFitting:
      AEC_DISPATCH (AECCDbDispRepFitting);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepFittingCSV:
      AEC_DISPATCH (AECCDbDispRepFittingCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepGrading:
      AEC_DISPATCH (AECCDbDispRepGrading);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepGraph:
      AEC_DISPATCH (AECCDbDispRepGraph);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepGraphCrossSection:
      AEC_DISPATCH (AECCDbDispRepGraphCrossSection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepGraphMassHaulView:
      AEC_DISPATCH (AECCDbDispRepGraphMassHaulView);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepGraphProfile:
      AEC_DISPATCH (AECCDbDispRepGraphProfile);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepGraphProfileNetworkPart:
      AEC_DISPATCH (AECCDbDispRepGraphProfileNetworkPart);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepGraphProfilePressurePart:
      AEC_DISPATCH (AECCDbDispRepGraphProfilePressurePart);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepHydroRegion:
      AEC_DISPATCH (AECCDbDispRepHydroRegion);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepInterference:
      AEC_DISPATCH (AECCDbDispRepInterference);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepInterferenceCSV:
      AEC_DISPATCH (AECCDbDispRepInterferenceCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepInterferenceCheck:
      AEC_DISPATCH (AECCDbDispRepInterferenceCheck);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepIntersection:
      AEC_DISPATCH (AECCDbDispRepIntersection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepMassHaulLine:
      AEC_DISPATCH (AECCDbDispRepMassHaulLine);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepMatchLine:
      AEC_DISPATCH (AECCDbDispRepMatchLine);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepMaterialSection:
      AEC_DISPATCH (AECCDbDispRepMaterialSection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepNetwork:
      AEC_DISPATCH (AECCDbDispRepNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepPipe:
      AEC_DISPATCH (AECCDbDispRepPipe);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepPipeCSV:
      AEC_DISPATCH (AECCDbDispRepPipeCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepPressurePartCSV:
      AEC_DISPATCH (AECCDbDispRepPressurePartCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepPressurePipe:
      AEC_DISPATCH (AECCDbDispRepPressurePipe);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepPressurePipeCSV:
      AEC_DISPATCH (AECCDbDispRepPressurePipeCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepPressurePipeNetwork:
      AEC_DISPATCH (AECCDbDispRepPressurePipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepProfileCrossing:
      AEC_DISPATCH (AECCDbDispRepProfileCrossing);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepProfileProjection:
      AEC_DISPATCH (AECCDbDispRepProfileProjection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepQuantityTakeoffAggregateTable:
      AEC_DISPATCH (AECCDbDispRepQuantityTakeoffAggregateTable);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepRehabWarningMarker:
      AEC_DISPATCH (AECCDbDispRepRehabWarningMarker);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSampleLine:
      AEC_DISPATCH (AECCDbDispRepSampleLine);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSampleLineGroup:
      AEC_DISPATCH (AECCDbDispRepSampleLineGroup);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSection:
      AEC_DISPATCH (AECCDbDispRepSection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSectionCorridor:
      AEC_DISPATCH (AECCDbDispRepSectionCorridor);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSectionPipeNetwork:
      AEC_DISPATCH (AECCDbDispRepSectionPipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSectionPressurePipeNetwork:
      AEC_DISPATCH (AECCDbDispRepSectionPressurePipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSectionProjection:
      AEC_DISPATCH (AECCDbDispRepSectionProjection);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSectionViewQuantityTakeoffTable:
      AEC_DISPATCH (AECCDbDispRepSectionViewQuantityTakeoffTable);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSheet:
      AEC_DISPATCH (AECCDbDispRepSheet);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepStructure:
      AEC_DISPATCH (AECCDbDispRepStructure);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepStructureCSV:
      AEC_DISPATCH (AECCDbDispRepStructureCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSuperelevationDiagram:
      AEC_DISPATCH (AECCDbDispRepSuperelevationDiagram);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSurface:
      AEC_DISPATCH (AECCDbDispRepSurface);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceGrid:
      AEC_DISPATCH (AECCDbDispRepSurfaceGrid);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceGridCSV:
      AEC_DISPATCH (AECCDbDispRepSurfaceGridCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceTin:
      AEC_DISPATCH (AECCDbDispRepSurfaceTin);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepSurfaceTinCSV:
      AEC_DISPATCH (AECCDbDispRepSurfaceTinCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepVAlignment:
      AEC_DISPATCH (AECCDbDispRepVAlignment);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepVAlignmentCSV:
      AEC_DISPATCH (AECCDbDispRepVAlignmentCSV);
      break;
    case DWG_AEC_TYPE_AECCDbDispRepViewFrame:
      AEC_DISPATCH (AECCDbDispRepViewFrame);
      break;
    case DWG_AEC_TYPE_AECCDbDistanceBandLabeling:
      AEC_DISPATCH (AECCDbDistanceBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbEntity:
      AEC_DISPATCH (AECCDbEntity);
      break;
    case DWG_AEC_TYPE_AECCDbExternalDataReference:
      AEC_DISPATCH (AECCDbExternalDataReference);
      break;
    case DWG_AEC_TYPE_AECCDbExternalDataReferencesNode:
      AEC_DISPATCH (AECCDbExternalDataReferencesNode);
      break;
    case DWG_AEC_TYPE_AECCDbFace:
      AEC_DISPATCH (AECCDbFace);
      break;
    case DWG_AEC_TYPE_AECCDbFaceScheduleTable:
      AEC_DISPATCH (AECCDbFaceScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbFeature:
      AEC_DISPATCH (AECCDbFeature);
      break;
    case DWG_AEC_TYPE_AECCDbFeatureLabel:
      AEC_DISPATCH (AECCDbFeatureLabel);
      break;
    case DWG_AEC_TYPE_AECCDbFeatureLine:
      AEC_DISPATCH (AECCDbFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCDbFeatureLineStyle:
      AEC_DISPATCH (AECCDbFeatureLineStyle);
      break;
    case DWG_AEC_TYPE_AECCDbFeatureStyle:
      AEC_DISPATCH (AECCDbFeatureStyle);
      break;
    case DWG_AEC_TYPE_AECCDbFitting:
      AEC_DISPATCH (AECCDbFitting);
      break;
    case DWG_AEC_TYPE_AECCDbFittingLabel:
      AEC_DISPATCH (AECCDbFittingLabel);
      break;
    case DWG_AEC_TYPE_AECCDbFittingProfileLabel:
      AEC_DISPATCH (AECCDbFittingProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbFittingStyle:
      AEC_DISPATCH (AECCDbFittingStyle);
      break;
    case DWG_AEC_TYPE_AECCDbFlowSegmentLabel:
      AEC_DISPATCH (AECCDbFlowSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbFormatManagerObject:
      AEC_DISPATCH (AECCDbFormatManagerObject);
      break;
    case DWG_AEC_TYPE_AECCDbGeneralLabel:
      AEC_DISPATCH (AECCDbGeneralLabel);
      break;
    case DWG_AEC_TYPE_AECCDbGeo:
      AEC_DISPATCH (AECCDbGeo);
      break;
    case DWG_AEC_TYPE_AECCDbGeo_aec:
      AEC_DISPATCH (AECCDbGeo_aec);
      break;
    case DWG_AEC_TYPE_AECCDbGrading:
      AEC_DISPATCH (AECCDbGrading);
      break;
    case DWG_AEC_TYPE_AECCDbGradingCriteria:
      AEC_DISPATCH (AECCDbGradingCriteria);
      break;
    case DWG_AEC_TYPE_AECCDbGradingCriteriaSet:
      AEC_DISPATCH (AECCDbGradingCriteriaSet);
      break;
    case DWG_AEC_TYPE_AECCDbGradingGroup:
      AEC_DISPATCH (AECCDbGradingGroup);
      break;
    case DWG_AEC_TYPE_AECCDbGradingStyle:
      AEC_DISPATCH (AECCDbGradingStyle);
      break;
    case DWG_AEC_TYPE_AECCDbGraph:
      AEC_DISPATCH (AECCDbGraph);
      break;
    case DWG_AEC_TYPE_AECCDbGraphBandStyleSet:
      AEC_DISPATCH (AECCDbGraphBandStyleSet);
      break;
    case DWG_AEC_TYPE_AECCDbGraphCrossSection:
      AEC_DISPATCH (AECCDbGraphCrossSection);
      break;
    case DWG_AEC_TYPE_AECCDbGraphMassHaulView:
      AEC_DISPATCH (AECCDbGraphMassHaulView);
      break;
    case DWG_AEC_TYPE_AECCDbGraphProfile:
      AEC_DISPATCH (AECCDbGraphProfile);
      break;
    case DWG_AEC_TYPE_AECCDbGraphProfileBandStyleSet:
      AEC_DISPATCH (AECCDbGraphProfileBandStyleSet);
      break;
    case DWG_AEC_TYPE_AECCDbGraphProfileNetworkPart:
      AEC_DISPATCH (AECCDbGraphProfileNetworkPart);
      break;
    case DWG_AEC_TYPE_AECCDbGraphProfilePressurePart:
      AEC_DISPATCH (AECCDbGraphProfilePressurePart);
      break;
    case DWG_AEC_TYPE_AECCDbGraphProfileStylePipeNetworkBand:
      AEC_DISPATCH (AECCDbGraphProfileStylePipeNetworkBand);
      break;
    case DWG_AEC_TYPE_AECCDbGraphProfileStylePressureNetworkBand:
      AEC_DISPATCH (AECCDbGraphProfileStylePressureNetworkBand);
      break;
    case DWG_AEC_TYPE_AECCDbGraphSectionBandStyleSet:
      AEC_DISPATCH (AECCDbGraphSectionBandStyleSet);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyle:
      AEC_DISPATCH (AECCDbGraphStyle);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleBands:
      AEC_DISPATCH (AECCDbGraphStyleBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleCant:
      AEC_DISPATCH (AECCDbGraphStyleCant);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleCantBands:
      AEC_DISPATCH (AECCDbGraphStyleCantBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleCogoBands:
      AEC_DISPATCH (AECCDbGraphStyleCogoBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleCrossSection:
      AEC_DISPATCH (AECCDbGraphStyleCrossSection);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleHorGeometryBands:
      AEC_DISPATCH (AECCDbGraphStyleHorGeometryBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleMassHaulView:
      AEC_DISPATCH (AECCDbGraphStyleMassHaulView);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleProfile:
      AEC_DISPATCH (AECCDbGraphStyleProfile);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleProfileBands:
      AEC_DISPATCH (AECCDbGraphStyleProfileBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleProfileDataBands:
      AEC_DISPATCH (AECCDbGraphStyleProfileDataBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleRoadDesignBands:
      AEC_DISPATCH (AECCDbGraphStyleRoadDesignBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionBands:
      AEC_DISPATCH (AECCDbGraphStyleSectionBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionDataBands:
      AEC_DISPATCH (AECCDbGraphStyleSectionDataBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionRoadSurfaceBands:
      AEC_DISPATCH (AECCDbGraphStyleSectionRoadSurfaceBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleSectionalDataBands:
      AEC_DISPATCH (AECCDbGraphStyleSectionalDataBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleSpeedBands:
      AEC_DISPATCH (AECCDbGraphStyleSpeedBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleSuperElevationBands:
      AEC_DISPATCH (AECCDbGraphStyleSuperElevationBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleSuperelevation:
      AEC_DISPATCH (AECCDbGraphStyleSuperelevation);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleTwoAlignsDistanceBands:
      AEC_DISPATCH (AECCDbGraphStyleTwoAlignsDistanceBands);
      break;
    case DWG_AEC_TYPE_AECCDbGraphStyleVertGeometryBands:
      AEC_DISPATCH (AECCDbGraphStyleVertGeometryBands);
      break;
    case DWG_AEC_TYPE_AECCDbHorizontalGeometryBandLabeling:
      AEC_DISPATCH (AECCDbHorizontalGeometryBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbImportStormSewerDefaults:
      AEC_DISPATCH (AECCDbImportStormSewerDefaults);
      break;
    case DWG_AEC_TYPE_AECCDbInterference:
      AEC_DISPATCH (AECCDbInterference);
      break;
    case DWG_AEC_TYPE_AECCDbInterferenceCheck:
      AEC_DISPATCH (AECCDbInterferenceCheck);
      break;
    case DWG_AEC_TYPE_AECCDbInterferenceStyle:
      AEC_DISPATCH (AECCDbInterferenceStyle);
      break;
    case DWG_AEC_TYPE_AECCDbInternalPointsAPI:
      AEC_DISPATCH (AECCDbInternalPointsAPI);
      break;
    case DWG_AEC_TYPE_AECCDbIntersection:
      AEC_DISPATCH (AECCDbIntersection);
      break;
    case DWG_AEC_TYPE_AECCDbIntersectionBase:
      AEC_DISPATCH (AECCDbIntersectionBase);
      break;
    case DWG_AEC_TYPE_AECCDbIntersectionBaseStyle:
      AEC_DISPATCH (AECCDbIntersectionBaseStyle);
      break;
    case DWG_AEC_TYPE_AECCDbIntersectionLocationLabel:
      AEC_DISPATCH (AECCDbIntersectionLocationLabel);
      break;
    case DWG_AEC_TYPE_AECCDbIntersectionStyle:
      AEC_DISPATCH (AECCDbIntersectionStyle);
      break;
    case DWG_AEC_TYPE_AECCDbLabel:
      AEC_DISPATCH (AECCDbLabel);
      break;
    case DWG_AEC_TYPE_AECCDbLabelNode:
      AEC_DISPATCH (AECCDbLabelNode);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyle:
      AEC_DISPATCH (AECCDbLabelStyle);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleBlock:
      AEC_DISPATCH (AECCDbLabelStyleBlock);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleCollector:
      AEC_DISPATCH (AECCDbLabelStyleCollector);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleCollector_Component:
      AEC_DISPATCH (AECCDbLabelStyleCollector_Component);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleRadialLine:
      AEC_DISPATCH (AECCDbLabelStyleRadialLine);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleText:
      AEC_DISPATCH (AECCDbLabelStyleText);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleTextIterator:
      AEC_DISPATCH (AECCDbLabelStyleTextIterator);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleTextIteratorCurveOrSpiral:
      AEC_DISPATCH (AECCDbLabelStyleTextIteratorCurveOrSpiral);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleTextPropFieldObject:
      AEC_DISPATCH (AECCDbLabelStyleTextPropFieldObject);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleTick:
      AEC_DISPATCH (AECCDbLabelStyleTick);
      break;
    case DWG_AEC_TYPE_AECCDbLabelStyleVectorArrow:
      AEC_DISPATCH (AECCDbLabelStyleVectorArrow);
      break;
    case DWG_AEC_TYPE_AECCDbLabeling:
      AEC_DISPATCH (AECCDbLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbLegendScheduleTable:
      AEC_DISPATCH (AECCDbLegendScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbLegendScheduleTableStyle:
      AEC_DISPATCH (AECCDbLegendScheduleTableStyle);
      break;
    case DWG_AEC_TYPE_AECCDbLocalCoordSys:
      AEC_DISPATCH (AECCDbLocalCoordSys);
      break;
    case DWG_AEC_TYPE_AECCDbLotLine:
      AEC_DISPATCH (AECCDbLotLine);
      break;
    case DWG_AEC_TYPE_AECCDbLotLineScheduleTable:
      AEC_DISPATCH (AECCDbLotLineScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbMapcheck:
      AEC_DISPATCH (AECCDbMapcheck);
      break;
    case DWG_AEC_TYPE_AECCDbMarkerStyle:
      AEC_DISPATCH (AECCDbMarkerStyle);
      break;
    case DWG_AEC_TYPE_AECCDbMarkerStyleBlockMap:
      AEC_DISPATCH (AECCDbMarkerStyleBlockMap);
      break;
    case DWG_AEC_TYPE_AECCDbMassHaulLine:
      AEC_DISPATCH (AECCDbMassHaulLine);
      break;
    case DWG_AEC_TYPE_AECCDbMassHaulLineStyle:
      AEC_DISPATCH (AECCDbMassHaulLineStyle);
      break;
    case DWG_AEC_TYPE_AECCDbMatchLine:
      AEC_DISPATCH (AECCDbMatchLine);
      break;
    case DWG_AEC_TYPE_AECCDbMatchLineLabeling:
      AEC_DISPATCH (AECCDbMatchLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbMatchLineStyle:
      AEC_DISPATCH (AECCDbMatchLineStyle);
      break;
    case DWG_AEC_TYPE_AECCDbMaterialSection:
      AEC_DISPATCH (AECCDbMaterialSection);
      break;
    case DWG_AEC_TYPE_AECCDbMaterialStyle:
      AEC_DISPATCH (AECCDbMaterialStyle);
      break;
    case DWG_AEC_TYPE_AECCDbNameTemplatesNode:
      AEC_DISPATCH (AECCDbNameTemplatesNode);
      break;
    case DWG_AEC_TYPE_AECCDbNameTemplatesRoot:
      AEC_DISPATCH (AECCDbNameTemplatesRoot);
      break;
    case DWG_AEC_TYPE_AECCDbNetwork:
      AEC_DISPATCH (AECCDbNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkBase:
      AEC_DISPATCH (AECCDbNetworkBase);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkCatalogDef:
      AEC_DISPATCH (AECCDbNetworkCatalogDef);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkPart:
      AEC_DISPATCH (AECCDbNetworkPart);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkPartConnector:
      AEC_DISPATCH (AECCDbNetworkPartConnector);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkPartDef:
      AEC_DISPATCH (AECCDbNetworkPartDef);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkPartRules:
      AEC_DISPATCH (AECCDbNetworkPartRules);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkPipeRunsDataObject:
      AEC_DISPATCH (AECCDbNetworkPipeRunsDataObject);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkPipeRunsDataObject_VariantBucket:
      AEC_DISPATCH (AECCDbNetworkPipeRunsDataObject_VariantBucket);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkRule:
      AEC_DISPATCH (AECCDbNetworkRule);
      break;
    case DWG_AEC_TYPE_AECCDbNetworkState:
      AEC_DISPATCH (AECCDbNetworkState);
      break;
    case DWG_AEC_TYPE_AECCDbNoteLabel:
      AEC_DISPATCH (AECCDbNoteLabel);
      break;
    case DWG_AEC_TYPE_AECCDbObject:
      AEC_DISPATCH (AECCDbObject);
      break;
    case DWG_AEC_TYPE_AECCDbObjectIdNotificationData:
      AEC_DISPATCH (AECCDbObjectIdNotificationData);
      break;
    case DWG_AEC_TYPE_AECCDbOffsetAlignmentInfo:
      AEC_DISPATCH (AECCDbOffsetAlignmentInfo);
      break;
    case DWG_AEC_TYPE_AECCDbOffsetElevLabel:
      AEC_DISPATCH (AECCDbOffsetElevLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPG:
      AEC_DISPATCH (AECCDbPG);
      break;
    case DWG_AEC_TYPE_AECCDbParcelFaceLabel:
      AEC_DISPATCH (AECCDbParcelFaceLabel);
      break;
    case DWG_AEC_TYPE_AECCDbParcelNode:
      AEC_DISPATCH (AECCDbParcelNode);
      break;
    case DWG_AEC_TYPE_AECCDbParcelSegmentLabel:
      AEC_DISPATCH (AECCDbParcelSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbParcelSegmentTable:
      AEC_DISPATCH (AECCDbParcelSegmentTable);
      break;
    case DWG_AEC_TYPE_AECCDbParcelStyle:
      AEC_DISPATCH (AECCDbParcelStyle);
      break;
    case DWG_AEC_TYPE_AECCDbPartFamilyItem:
      AEC_DISPATCH (AECCDbPartFamilyItem);
      break;
    case DWG_AEC_TYPE_AECCDbPartList:
      AEC_DISPATCH (AECCDbPartList);
      break;
    case DWG_AEC_TYPE_AECCDbPartProfileLabel:
      AEC_DISPATCH (AECCDbPartProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPartPropertyMappings:
      AEC_DISPATCH (AECCDbPartPropertyMappings);
      break;
    case DWG_AEC_TYPE_AECCDbPartSectionLabel:
      AEC_DISPATCH (AECCDbPartSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPartSizeFilter:
      AEC_DISPATCH (AECCDbPartSizeFilter);
      break;
    case DWG_AEC_TYPE_AECCDbPipe:
      AEC_DISPATCH (AECCDbPipe);
      break;
    case DWG_AEC_TYPE_AECCDbPipeAndStructureTable:
      AEC_DISPATCH (AECCDbPipeAndStructureTable);
      break;
    case DWG_AEC_TYPE_AECCDbPipeLabel:
      AEC_DISPATCH (AECCDbPipeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPipeNetworkBandLabeling:
      AEC_DISPATCH (AECCDbPipeNetworkBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbPipeProfileLabel:
      AEC_DISPATCH (AECCDbPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPipeProfileLabelBase:
      AEC_DISPATCH (AECCDbPipeProfileLabelBase);
      break;
    case DWG_AEC_TYPE_AECCDbPipeRules:
      AEC_DISPATCH (AECCDbPipeRules);
      break;
    case DWG_AEC_TYPE_AECCDbPipeSectionLabel:
      AEC_DISPATCH (AECCDbPipeSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPipeStyle:
      AEC_DISPATCH (AECCDbPipeStyle);
      break;
    case DWG_AEC_TYPE_AECCDbPipeStyleBase:
      AEC_DISPATCH (AECCDbPipeStyleBase);
      break;
    case DWG_AEC_TYPE_AECCDbPipeStyleExtension:
      AEC_DISPATCH (AECCDbPipeStyleExtension);
      break;
    case DWG_AEC_TYPE_AECCDbPointCloudData:
      AEC_DISPATCH (AECCDbPointCloudData);
      break;
    case DWG_AEC_TYPE_AECCDbPointCloudDataImpl:
      AEC_DISPATCH (AECCDbPointCloudDataImpl);
      break;
    case DWG_AEC_TYPE_AECCDbPointCloudStyle:
      AEC_DISPATCH (AECCDbPointCloudStyle);
      break;
    case DWG_AEC_TYPE_AECCDbPointDescKey2:
      AEC_DISPATCH (AECCDbPointDescKey2);
      break;
    case DWG_AEC_TYPE_AECCDbPointDescKeySet:
      AEC_DISPATCH (AECCDbPointDescKeySet);
      break;
    case DWG_AEC_TYPE_AECCDbPointDescKeySetsNode:
      AEC_DISPATCH (AECCDbPointDescKeySetsNode);
      break;
    case DWG_AEC_TYPE_AECCDbPointGroup:
      AEC_DISPATCH (AECCDbPointGroup);
      break;
    case DWG_AEC_TYPE_AECCDbPointGroupsNode:
      AEC_DISPATCH (AECCDbPointGroupsNode);
      break;
    case DWG_AEC_TYPE_AECCDbPointScheduleTable:
      AEC_DISPATCH (AECCDbPointScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbPointStyle:
      AEC_DISPATCH (AECCDbPointStyle);
      break;
    case DWG_AEC_TYPE_AECCDbPointsNode:
      AEC_DISPATCH (AECCDbPointsNode);
      break;
    case DWG_AEC_TYPE_AECCDbPressureNetworkBandLabeling:
      AEC_DISPATCH (AECCDbPressureNetworkBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePart:
      AEC_DISPATCH (AECCDbPressurePart);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePartLabel:
      AEC_DISPATCH (AECCDbPressurePartLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePartList:
      AEC_DISPATCH (AECCDbPressurePartList);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePartProfileLabel:
      AEC_DISPATCH (AECCDbPressurePartProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePartSectionLabel:
      AEC_DISPATCH (AECCDbPressurePartSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePartTable:
      AEC_DISPATCH (AECCDbPressurePartTable);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePipe:
      AEC_DISPATCH (AECCDbPressurePipe);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePipeLabel:
      AEC_DISPATCH (AECCDbPressurePipeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePipeNetwork:
      AEC_DISPATCH (AECCDbPressurePipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePipeProfileLabel:
      AEC_DISPATCH (AECCDbPressurePipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePipeProfileLabelBase:
      AEC_DISPATCH (AECCDbPressurePipeProfileLabelBase);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePipeSectionLabel:
      AEC_DISPATCH (AECCDbPressurePipeSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbPressurePipeStyle:
      AEC_DISPATCH (AECCDbPressurePipeStyle);
      break;
    case DWG_AEC_TYPE_AECCDbProfileBandLabeling:
      AEC_DISPATCH (AECCDbProfileBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbProfileBandStyleSetData:
      AEC_DISPATCH (AECCDbProfileBandStyleSetData);
      break;
    case DWG_AEC_TYPE_AECCDbProfileCrossing:
      AEC_DISPATCH (AECCDbProfileCrossing);
      break;
    case DWG_AEC_TYPE_AECCDbProfileCrossingLabel:
      AEC_DISPATCH (AECCDbProfileCrossingLabel);
      break;
    case DWG_AEC_TYPE_AECCDbProfileDataBandLabeling:
      AEC_DISPATCH (AECCDbProfileDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbProfileProjection:
      AEC_DISPATCH (AECCDbProfileProjection);
      break;
    case DWG_AEC_TYPE_AECCDbProfileProjectionLabel:
      AEC_DISPATCH (AECCDbProfileProjectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbProfileSectionEntityStyle:
      AEC_DISPATCH (AECCDbProfileSectionEntityStyle);
      break;
    case DWG_AEC_TYPE_AECCDbProfileViewDepthLabel:
      AEC_DISPATCH (AECCDbProfileViewDepthLabel);
      break;
    case DWG_AEC_TYPE_AECCDbQuantityTakeoffAggregateTable:
      AEC_DISPATCH (AECCDbQuantityTakeoffAggregateTable);
      break;
    case DWG_AEC_TYPE_AECCDbQuantityTakeoffCriteria:
      AEC_DISPATCH (AECCDbQuantityTakeoffCriteria);
      break;
    case DWG_AEC_TYPE_AECCDbQuantityTakeoffCriteria_MaterialDefs:
      AEC_DISPATCH (AECCDbQuantityTakeoffCriteria_MaterialDefs);
      break;
    case DWG_AEC_TYPE_AECCDbQueryStatement:
      AEC_DISPATCH (AECCDbQueryStatement);
      break;
    case DWG_AEC_TYPE_AECCDbReferencedItemHost:
      AEC_DISPATCH (AECCDbReferencedItemHost);
      break;
    case DWG_AEC_TYPE_AECCDbReferencedStyleCache:
      AEC_DISPATCH (AECCDbReferencedStyleCache);
      break;
    case DWG_AEC_TYPE_AECCDbReferencedStyleInfoHost:
      AEC_DISPATCH (AECCDbReferencedStyleInfoHost);
      break;
    case DWG_AEC_TYPE_AECCDbReferencedStyleInfoIndex:
      AEC_DISPATCH (AECCDbReferencedStyleInfoIndex);
      break;
    case DWG_AEC_TYPE_AECCDbReferencedTemplateHost:
      AEC_DISPATCH (AECCDbReferencedTemplateHost);
      break;
    case DWG_AEC_TYPE_AECCDbReferencedTemplateRecordList:
      AEC_DISPATCH (AECCDbReferencedTemplateRecordList);
      break;
    case DWG_AEC_TYPE_AECCDbRegionPersistentReactor:
      AEC_DISPATCH (AECCDbRegionPersistentReactor);
      break;
    case DWG_AEC_TYPE_AECCDbRoadwayLinkStyle:
      AEC_DISPATCH (AECCDbRoadwayLinkStyle);
      break;
    case DWG_AEC_TYPE_AECCDbRoadwayMarkerStyle:
      AEC_DISPATCH (AECCDbRoadwayMarkerStyle);
      break;
    case DWG_AEC_TYPE_AECCDbRoadwayShapeStyle:
      AEC_DISPATCH (AECCDbRoadwayShapeStyle);
      break;
    case DWG_AEC_TYPE_AECCDbRoadwayState:
      AEC_DISPATCH (AECCDbRoadwayState);
      break;
    case DWG_AEC_TYPE_AECCDbRoadwayStyleSet:
      AEC_DISPATCH (AECCDbRoadwayStyleSet);
      break;
    case DWG_AEC_TYPE_AECCDbRoadwayStyleSet_CustomStyles:
      AEC_DISPATCH (AECCDbRoadwayStyleSet_CustomStyles);
      break;
    case DWG_AEC_TYPE_AECCDbRoadwayStyleSet_Traits:
      AEC_DISPATCH (AECCDbRoadwayStyleSet_Traits);
      break;
    case DWG_AEC_TYPE_AECCDbRootSettingsNode:
      AEC_DISPATCH (AECCDbRootSettingsNode);
      break;
    case DWG_AEC_TYPE_AECCDbRuntimeState:
      AEC_DISPATCH (AECCDbRuntimeState);
      break;
    case DWG_AEC_TYPE_AECCDbSampleLine:
      AEC_DISPATCH (AECCDbSampleLine);
      break;
    case DWG_AEC_TYPE_AECCDbSampleLineGroup:
      AEC_DISPATCH (AECCDbSampleLineGroup);
      break;
    case DWG_AEC_TYPE_AECCDbSampleLineGroupStyle:
      AEC_DISPATCH (AECCDbSampleLineGroupStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSampleLineLabeling:
      AEC_DISPATCH (AECCDbSampleLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSampleLineStyle:
      AEC_DISPATCH (AECCDbSampleLineStyle);
      break;
    case DWG_AEC_TYPE_AECCDbScheduleTable:
      AEC_DISPATCH (AECCDbScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbScheduleTableStyle:
      AEC_DISPATCH (AECCDbScheduleTableStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSection:
      AEC_DISPATCH (AECCDbSection);
      break;
    case DWG_AEC_TYPE_AECCDbSectionBandLabeling:
      AEC_DISPATCH (AECCDbSectionBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionBandStyleSetData:
      AEC_DISPATCH (AECCDbSectionBandStyleSetData);
      break;
    case DWG_AEC_TYPE_AECCDbSectionCorridor:
      AEC_DISPATCH (AECCDbSectionCorridor);
      break;
    case DWG_AEC_TYPE_AECCDbSectionCorridorPointLabeling:
      AEC_DISPATCH (AECCDbSectionCorridorPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionCrossingLabel:
      AEC_DISPATCH (AECCDbSectionCrossingLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSectionDataBandLabeling:
      AEC_DISPATCH (AECCDbSectionDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionGradeBreakLabeling:
      AEC_DISPATCH (AECCDbSectionGradeBreakLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionLabeling:
      AEC_DISPATCH (AECCDbSectionLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionLabelsDlgTemplate:
      AEC_DISPATCH (AECCDbSectionLabelsDlgTemplate);
      break;
    case DWG_AEC_TYPE_AECCDbSectionMinorOffsetLabeling:
      AEC_DISPATCH (AECCDbSectionMinorOffsetLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionOffsetLabeling:
      AEC_DISPATCH (AECCDbSectionOffsetLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionPipeNetwork:
      AEC_DISPATCH (AECCDbSectionPipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbSectionPressurePipeNetwork:
      AEC_DISPATCH (AECCDbSectionPressurePipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbSectionProjection:
      AEC_DISPATCH (AECCDbSectionProjection);
      break;
    case DWG_AEC_TYPE_AECCDbSectionProjectionLabel:
      AEC_DISPATCH (AECCDbSectionProjectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSectionSegmentBandLabeling:
      AEC_DISPATCH (AECCDbSectionSegmentBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionSegmentLabeling:
      AEC_DISPATCH (AECCDbSectionSegmentLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSectionStyle:
      AEC_DISPATCH (AECCDbSectionStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSectionViewDepthLabel:
      AEC_DISPATCH (AECCDbSectionViewDepthLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSectionViewQuantityTakeoffTable:
      AEC_DISPATCH (AECCDbSectionViewQuantityTakeoffTable);
      break;
    case DWG_AEC_TYPE_AECCDbSectionalDataBandLabeling:
      AEC_DISPATCH (AECCDbSectionalDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSettingsNode:
      AEC_DISPATCH (AECCDbSettingsNode);
      break;
    case DWG_AEC_TYPE_AECCDbSheet:
      AEC_DISPATCH (AECCDbSheet);
      break;
    case DWG_AEC_TYPE_AECCDbSheetStyle:
      AEC_DISPATCH (AECCDbSheetStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSlopePatternStyle:
      AEC_DISPATCH (AECCDbSlopePatternStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSpanningPipeLabel:
      AEC_DISPATCH (AECCDbSpanningPipeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSpanningPipeProfileLabel:
      AEC_DISPATCH (AECCDbSpanningPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSpeedBandLabeling:
      AEC_DISPATCH (AECCDbSpeedBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbStaElevLabel:
      AEC_DISPATCH (AECCDbStaElevLabel);
      break;
    case DWG_AEC_TYPE_AECCDbStaOffsetLabel:
      AEC_DISPATCH (AECCDbStaOffsetLabel);
      break;
    case DWG_AEC_TYPE_AECCDbStationFormatStyle:
      AEC_DISPATCH (AECCDbStationFormatStyle);
      break;
    case DWG_AEC_TYPE_AECCDbStructure:
      AEC_DISPATCH (AECCDbStructure);
      break;
    case DWG_AEC_TYPE_AECCDbStructureLabel:
      AEC_DISPATCH (AECCDbStructureLabel);
      break;
    case DWG_AEC_TYPE_AECCDbStructureProfileLabel:
      AEC_DISPATCH (AECCDbStructureProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbStructureRules:
      AEC_DISPATCH (AECCDbStructureRules);
      break;
    case DWG_AEC_TYPE_AECCDbStructureSectionLabel:
      AEC_DISPATCH (AECCDbStructureSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbStructureStyle:
      AEC_DISPATCH (AECCDbStructureStyle);
      break;
    case DWG_AEC_TYPE_AECCDbStyle:
      AEC_DISPATCH (AECCDbStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSubAssemblyStyle:
      AEC_DISPATCH (AECCDbSubAssemblyStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSubassembly:
      AEC_DISPATCH (AECCDbSubassembly);
      break;
    case DWG_AEC_TYPE_AECCDbSuperElevationBandLabeling:
      AEC_DISPATCH (AECCDbSuperElevationBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSuperelevationDiagram:
      AEC_DISPATCH (AECCDbSuperelevationDiagram);
      break;
    case DWG_AEC_TYPE_AECCDbSurface:
      AEC_DISPATCH (AECCDbSurface);
      break;
    case DWG_AEC_TYPE_AECCDbSurfaceContourLabeling:
      AEC_DISPATCH (AECCDbSurfaceContourLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbSurfaceElevLabel:
      AEC_DISPATCH (AECCDbSurfaceElevLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSurfaceGrid:
      AEC_DISPATCH (AECCDbSurfaceGrid);
      break;
    case DWG_AEC_TYPE_AECCDbSurfaceSlopeLabel:
      AEC_DISPATCH (AECCDbSurfaceSlopeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSurfaceStyle:
      AEC_DISPATCH (AECCDbSurfaceStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSurfaceTin:
      AEC_DISPATCH (AECCDbSurfaceTin);
      break;
    case DWG_AEC_TYPE_AECCDbSvFigure:
      AEC_DISPATCH (AECCDbSvFigure);
      break;
    case DWG_AEC_TYPE_AECCDbSvFigureLabel:
      AEC_DISPATCH (AECCDbSvFigureLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSvFigureSegmentLabel:
      AEC_DISPATCH (AECCDbSvFigureSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbSvFigureStyle:
      AEC_DISPATCH (AECCDbSvFigureStyle);
      break;
    case DWG_AEC_TYPE_AECCDbSvNetwork:
      AEC_DISPATCH (AECCDbSvNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbSvNetworkStyle:
      AEC_DISPATCH (AECCDbSvNetworkStyle);
      break;
    case DWG_AEC_TYPE_AECCDbTagManager:
      AEC_DISPATCH (AECCDbTagManager);
      break;
    case DWG_AEC_TYPE_AECCDbTreeNode:
      AEC_DISPATCH (AECCDbTreeNode);
      break;
    case DWG_AEC_TYPE_AECCDbTreeNodeCloneHelper:
      AEC_DISPATCH (AECCDbTreeNodeCloneHelper);
      break;
    case DWG_AEC_TYPE_AECCDbTrueSectionPipeNetwork:
      AEC_DISPATCH (AECCDbTrueSectionPipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbUsedPropertySetPathHost:
      AEC_DISPATCH (AECCDbUsedPropertySetPathHost);
      break;
    case DWG_AEC_TYPE_AECCDbUserDefinedAttribute:
      AEC_DISPATCH (AECCDbUserDefinedAttribute);
      break;
    case DWG_AEC_TYPE_AECCDbUserDefinedAttributeClassification:
      AEC_DISPATCH (AECCDbUserDefinedAttributeClassification);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignFixedArcHLPtInfos:
      AEC_DISPATCH (AECCDbVAlignFixedArcHLPtInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignFixedParabolaHLPtInfos:
      AEC_DISPATCH (AECCDbVAlignFixedParabolaHLPtInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos:
      AEC_DISPATCH (AECCDbVAlignFixedParabolaHLPtPatsPeakInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignFloatTangentGradeLenInfos:
      AEC_DISPATCH (AECCDbVAlignFloatTangentGradeLenInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignFreeCircleInfos:
      AEC_DISPATCH (AECCDbVAlignFreeCircleInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignFreeCurveConstraintLockInfos:
      AEC_DISPATCH (AECCDbVAlignFreeCurveConstraintLockInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignFreeParabolaPassPtInfos:
      AEC_DISPATCH (AECCDbVAlignFreeParabolaPassPtInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignNotificationInfos:
      AEC_DISPATCH (AECCDbVAlignNotificationInfos);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignStnLabelsDlgTemplate:
      AEC_DISPATCH (AECCDbVAlignStnLabelsDlgTemplate);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignment:
      AEC_DISPATCH (AECCDbVAlignment);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentCrestCurveLabeling:
      AEC_DISPATCH (AECCDbVAlignmentCrestCurveLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentDesignCheckSet:
      AEC_DISPATCH (AECCDbVAlignmentDesignCheckSet);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentHAGeomPointLabeling:
      AEC_DISPATCH (AECCDbVAlignmentHAGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentLabeling:
      AEC_DISPATCH (AECCDbVAlignmentLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentLineLabeling:
      AEC_DISPATCH (AECCDbVAlignmentLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentMinorStationLabeling:
      AEC_DISPATCH (AECCDbVAlignmentMinorStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentPVILabeling:
      AEC_DISPATCH (AECCDbVAlignmentPVILabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentSagCurveLabeling:
      AEC_DISPATCH (AECCDbVAlignmentSagCurveLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentStationLabeling:
      AEC_DISPATCH (AECCDbVAlignmentStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentStyle:
      AEC_DISPATCH (AECCDbVAlignmentStyle);
      break;
    case DWG_AEC_TYPE_AECCDbVAlignmentStyleExtension:
      AEC_DISPATCH (AECCDbVAlignmentStyleExtension);
      break;
    case DWG_AEC_TYPE_AECCDbVerticalGeometryBandLabeling:
      AEC_DISPATCH (AECCDbVerticalGeometryBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignment:
      AEC_DISPATCH (AECCDbViewAlignment);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentCSV:
      AEC_DISPATCH (AECCDbViewAlignmentCSV);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentCantLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentCantLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentCurveLabel:
      AEC_DISPATCH (AECCDbViewAlignmentCurveLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentDesignSpeedLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentDesignSpeedLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentGeomPointLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentIndexedPILabel:
      AEC_DISPATCH (AECCDbViewAlignmentIndexedPILabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentMinorStationLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentMinorStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentPILabel:
      AEC_DISPATCH (AECCDbViewAlignmentPILabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentPILabeling:
      AEC_DISPATCH (AECCDbViewAlignmentPILabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentSpiralLabel:
      AEC_DISPATCH (AECCDbViewAlignmentSpiralLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentStaEquLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentStaEquLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentStationLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentSuperelevationLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentSuperelevationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentTable:
      AEC_DISPATCH (AECCDbViewAlignmentTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentTangentLabel:
      AEC_DISPATCH (AECCDbViewAlignmentTangentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewAlignmentVAGeomPointLabeling:
      AEC_DISPATCH (AECCDbViewAlignmentVAGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewAppurtenanceLabel:
      AEC_DISPATCH (AECCDbViewAppurtenanceLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewAppurtenanceProfileLabel:
      AEC_DISPATCH (AECCDbViewAppurtenanceProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewAssembly:
      AEC_DISPATCH (AECCDbViewAssembly);
      break;
    case DWG_AEC_TYPE_AECCDbViewCatchmentAreaLabel:
      AEC_DISPATCH (AECCDbViewCatchmentAreaLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewCorridor:
      AEC_DISPATCH (AECCDbViewCorridor);
      break;
    case DWG_AEC_TYPE_AECCDbViewCrossingPipeProfileLabel:
      AEC_DISPATCH (AECCDbViewCrossingPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewCrossingPressurePipeProfileLabel:
      AEC_DISPATCH (AECCDbViewCrossingPressurePipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewCurveScheduleTable:
      AEC_DISPATCH (AECCDbViewCurveScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewFace:
      AEC_DISPATCH (AECCDbViewFace);
      break;
    case DWG_AEC_TYPE_AECCDbViewFaceScheduleTable:
      AEC_DISPATCH (AECCDbViewFaceScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewFeature:
      AEC_DISPATCH (AECCDbViewFeature);
      break;
    case DWG_AEC_TYPE_AECCDbViewFeatureLabel:
      AEC_DISPATCH (AECCDbViewFeatureLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewFittingLabel:
      AEC_DISPATCH (AECCDbViewFittingLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewFittingProfileLabel:
      AEC_DISPATCH (AECCDbViewFittingProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewFlowSegmentLabel:
      AEC_DISPATCH (AECCDbViewFlowSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewFrame:
      AEC_DISPATCH (AECCDbViewFrame);
      break;
    case DWG_AEC_TYPE_AECCDbViewFrameGroup:
      AEC_DISPATCH (AECCDbViewFrameGroup);
      break;
    case DWG_AEC_TYPE_AECCDbViewFrameLabeling:
      AEC_DISPATCH (AECCDbViewFrameLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewFrameStyle:
      AEC_DISPATCH (AECCDbViewFrameStyle);
      break;
    case DWG_AEC_TYPE_AECCDbViewGeneralLabel:
      AEC_DISPATCH (AECCDbViewGeneralLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewHorizontalGeometryBandLabeling:
      AEC_DISPATCH (AECCDbViewHorizontalGeometryBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewIntersectionLocationLabel:
      AEC_DISPATCH (AECCDbViewIntersectionLocationLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewLabeling:
      AEC_DISPATCH (AECCDbViewLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewLegendScheduleTable:
      AEC_DISPATCH (AECCDbViewLegendScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewLineBetweenPointsLabel:
      AEC_DISPATCH (AECCDbViewLineBetweenPointsLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewLotLine:
      AEC_DISPATCH (AECCDbViewLotLine);
      break;
    case DWG_AEC_TYPE_AECCDbViewLotLineCSV:
      AEC_DISPATCH (AECCDbViewLotLineCSV);
      break;
    case DWG_AEC_TYPE_AECCDbViewLotLineScheduleTable:
      AEC_DISPATCH (AECCDbViewLotLineScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewMatchLineLabeling:
      AEC_DISPATCH (AECCDbViewMatchLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewNoteLabel:
      AEC_DISPATCH (AECCDbViewNoteLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewOffsetElevLabel:
      AEC_DISPATCH (AECCDbViewOffsetElevLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewParcelBoundary:
      AEC_DISPATCH (AECCDbViewParcelBoundary);
      break;
    case DWG_AEC_TYPE_AECCDbViewParcelFaceLabel:
      AEC_DISPATCH (AECCDbViewParcelFaceLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewParcelSegmentLabel:
      AEC_DISPATCH (AECCDbViewParcelSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewParcelSegmentTable:
      AEC_DISPATCH (AECCDbViewParcelSegmentTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewPipeAndStructureTable:
      AEC_DISPATCH (AECCDbViewPipeAndStructureTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewPipeLabel:
      AEC_DISPATCH (AECCDbViewPipeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewPipeNetworkBandLabeling:
      AEC_DISPATCH (AECCDbViewPipeNetworkBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewPipeProfileLabel:
      AEC_DISPATCH (AECCDbViewPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewPipeSectionLabel:
      AEC_DISPATCH (AECCDbViewPipeSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewPointEnt:
      AEC_DISPATCH (AECCDbViewPointEnt);
      break;
    case DWG_AEC_TYPE_AECCDbViewPointGroup:
      AEC_DISPATCH (AECCDbViewPointGroup);
      break;
    case DWG_AEC_TYPE_AECCDbViewPointScheduleTable:
      AEC_DISPATCH (AECCDbViewPointScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewPortNode:
      AEC_DISPATCH (AECCDbViewPortNode);
      break;
    case DWG_AEC_TYPE_AECCDbViewPressurePartTable:
      AEC_DISPATCH (AECCDbViewPressurePartTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewPressurePipeLabel:
      AEC_DISPATCH (AECCDbViewPressurePipeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewPressurePipeProfileLabel:
      AEC_DISPATCH (AECCDbViewPressurePipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewPressurePipeSectionLabel:
      AEC_DISPATCH (AECCDbViewPressurePipeSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewProfileCrossingLabeling:
      AEC_DISPATCH (AECCDbViewProfileCrossingLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewProfileDataBandLabeling:
      AEC_DISPATCH (AECCDbViewProfileDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewProfileProjectionLabeling:
      AEC_DISPATCH (AECCDbViewProfileProjectionLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewProfileViewDepthLabel:
      AEC_DISPATCH (AECCDbViewProfileViewDepthLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewRehabNoteLabel:
      AEC_DISPATCH (AECCDbViewRehabNoteLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewRightofWay:
      AEC_DISPATCH (AECCDbViewRightofWay);
      break;
    case DWG_AEC_TYPE_AECCDbViewSampleLineLabeling:
      AEC_DISPATCH (AECCDbViewSampleLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionCorridorPointLabeling:
      AEC_DISPATCH (AECCDbViewSectionCorridorPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionCrossingLabeling:
      AEC_DISPATCH (AECCDbViewSectionCrossingLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionDataBandLabeling:
      AEC_DISPATCH (AECCDbViewSectionDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionGradeBreakLabeling:
      AEC_DISPATCH (AECCDbViewSectionGradeBreakLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionMinorOffsetLabeling:
      AEC_DISPATCH (AECCDbViewSectionMinorOffsetLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionOffsetLabeling:
      AEC_DISPATCH (AECCDbViewSectionOffsetLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionProjectionLabeling:
      AEC_DISPATCH (AECCDbViewSectionProjectionLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionSegmentBandLabeling:
      AEC_DISPATCH (AECCDbViewSectionSegmentBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionSegmentLabeling:
      AEC_DISPATCH (AECCDbViewSectionSegmentLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionViewDepthLabel:
      AEC_DISPATCH (AECCDbViewSectionViewDepthLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewSectionalDataBandLabeling:
      AEC_DISPATCH (AECCDbViewSectionalDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSpanningPipeLabel:
      AEC_DISPATCH (AECCDbViewSpanningPipeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewSpanningPipeProfileLabel:
      AEC_DISPATCH (AECCDbViewSpanningPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewStaElevLabel:
      AEC_DISPATCH (AECCDbViewStaElevLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewStaOffsetLabel:
      AEC_DISPATCH (AECCDbViewStaOffsetLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewStructureLabel:
      AEC_DISPATCH (AECCDbViewStructureLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewStructureProfileLabel:
      AEC_DISPATCH (AECCDbViewStructureProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewStructureSectionLabel:
      AEC_DISPATCH (AECCDbViewStructureSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewSubassembly:
      AEC_DISPATCH (AECCDbViewSubassembly);
      break;
    case DWG_AEC_TYPE_AECCDbViewSuperElevationBandLabeling:
      AEC_DISPATCH (AECCDbViewSuperElevationBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSurfaceContourLabeling:
      AEC_DISPATCH (AECCDbViewSurfaceContourLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewSurfaceElevLabel:
      AEC_DISPATCH (AECCDbViewSurfaceElevLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewSurfaceSlopeLabel:
      AEC_DISPATCH (AECCDbViewSurfaceSlopeLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewSvFigure:
      AEC_DISPATCH (AECCDbViewSvFigure);
      break;
    case DWG_AEC_TYPE_AECCDbViewSvFigureCSV:
      AEC_DISPATCH (AECCDbViewSvFigureCSV);
      break;
    case DWG_AEC_TYPE_AECCDbViewSvFigureLabel:
      AEC_DISPATCH (AECCDbViewSvFigureLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewSvFigureProfile:
      AEC_DISPATCH (AECCDbViewSvFigureProfile);
      break;
    case DWG_AEC_TYPE_AECCDbViewSvFigureSection:
      AEC_DISPATCH (AECCDbViewSvFigureSection);
      break;
    case DWG_AEC_TYPE_AECCDbViewSvFigureSegmentLabel:
      AEC_DISPATCH (AECCDbViewSvFigureSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCDbViewSvNetwork:
      AEC_DISPATCH (AECCDbViewSvNetwork);
      break;
    case DWG_AEC_TYPE_AECCDbViewTangentIntersectionTable:
      AEC_DISPATCH (AECCDbViewTangentIntersectionTable);
      break;
    case DWG_AEC_TYPE_AECCDbViewVAlignmentCrestCurveLabeling:
      AEC_DISPATCH (AECCDbViewVAlignmentCrestCurveLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewVAlignmentHAGeomPointLabeling:
      AEC_DISPATCH (AECCDbViewVAlignmentHAGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewVAlignmentLineLabeling:
      AEC_DISPATCH (AECCDbViewVAlignmentLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewVAlignmentMinorStationLabeling:
      AEC_DISPATCH (AECCDbViewVAlignmentMinorStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewVAlignmentPVILabeling:
      AEC_DISPATCH (AECCDbViewVAlignmentPVILabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewVAlignmentSagCurveLabeling:
      AEC_DISPATCH (AECCDbViewVAlignmentSagCurveLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewVAlignmentStationLabeling:
      AEC_DISPATCH (AECCDbViewVAlignmentStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewVerticalGeometryBandLabeling:
      AEC_DISPATCH (AECCDbViewVerticalGeometryBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewViewFrameLabeling:
      AEC_DISPATCH (AECCDbViewViewFrameLabeling);
      break;
    case DWG_AEC_TYPE_AECCDbViewportConfig:
      AEC_DISPATCH (AECCDbViewportConfig);
      break;
    case DWG_AEC_TYPE_AECCDbXTreeNode:
      AEC_DISPATCH (AECCDbXTreeNode);
      break;
    case DWG_AEC_TYPE_AECCExpressionData:
      AEC_DISPATCH (AECCExpressionData);
      break;
    case DWG_AEC_TYPE_AECCFeatureLabelTraits:
      AEC_DISPATCH (AECCFeatureLabelTraits);
      break;
    case DWG_AEC_TYPE_AECCFormatManagerItem:
      AEC_DISPATCH (AECCFormatManagerItem);
      break;
    case DWG_AEC_TYPE_AECCGraphAxis:
      AEC_DISPATCH (AECCGraphAxis);
      break;
    case DWG_AEC_TYPE_AECCGraphComp:
      AEC_DISPATCH (AECCGraphComp);
      break;
    case DWG_AEC_TYPE_AECCGraphCurvesLabel:
      AEC_DISPATCH (AECCGraphCurvesLabel);
      break;
    case DWG_AEC_TYPE_AECCGraphGridComp:
      AEC_DISPATCH (AECCGraphGridComp);
      break;
    case DWG_AEC_TYPE_AECCGraphGridComp_rd2007:
      AEC_DISPATCH (AECCGraphGridComp_rd2007);
      break;
    case DWG_AEC_TYPE_AECCGraphLine:
      AEC_DISPATCH (AECCGraphLine);
      break;
    case DWG_AEC_TYPE_AECCGraphSegmentLabel:
      AEC_DISPATCH (AECCGraphSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCGraphSplitPart:
      AEC_DISPATCH (AECCGraphSplitPart);
      break;
    case DWG_AEC_TYPE_AECCGraph_AECCAxisCache:
      AEC_DISPATCH (AECCGraph_AECCAxisCache);
      break;
    case DWG_AEC_TYPE_AECCGraph_AECCPartCache:
      AEC_DISPATCH (AECCGraph_AECCPartCache);
      break;
    case DWG_AEC_TYPE_AECCImpAlignment:
      AEC_DISPATCH (AECCImpAlignment);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentCantLabeling:
      AEC_DISPATCH (AECCImpAlignmentCantLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentCurveLabel:
      AEC_DISPATCH (AECCImpAlignmentCurveLabel);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentDesignSpeedLabeling:
      AEC_DISPATCH (AECCImpAlignmentDesignSpeedLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentGeomPointLabeling:
      AEC_DISPATCH (AECCImpAlignmentGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentIndexedPILabel:
      AEC_DISPATCH (AECCImpAlignmentIndexedPILabel);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentLabeling:
      AEC_DISPATCH (AECCImpAlignmentLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentMinorStationLabeling:
      AEC_DISPATCH (AECCImpAlignmentMinorStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentPILabel:
      AEC_DISPATCH (AECCImpAlignmentPILabel);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentPILabeling:
      AEC_DISPATCH (AECCImpAlignmentPILabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentSpiralLabel:
      AEC_DISPATCH (AECCImpAlignmentSpiralLabel);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentStaEquLabeling:
      AEC_DISPATCH (AECCImpAlignmentStaEquLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentStationLabeling:
      AEC_DISPATCH (AECCImpAlignmentStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentSuperelevationLabeling:
      AEC_DISPATCH (AECCImpAlignmentSuperelevationLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentTable:
      AEC_DISPATCH (AECCImpAlignmentTable);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentTangentLabel:
      AEC_DISPATCH (AECCImpAlignmentTangentLabel);
      break;
    case DWG_AEC_TYPE_AECCImpAlignmentVAGeomPointLabeling:
      AEC_DISPATCH (AECCImpAlignmentVAGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAllPointsGroup:
      AEC_DISPATCH (AECCImpAllPointsGroup);
      break;
    case DWG_AEC_TYPE_AECCImpAllPointsPG:
      AEC_DISPATCH (AECCImpAllPointsPG);
      break;
    case DWG_AEC_TYPE_AECCImpAppurtenance:
      AEC_DISPATCH (AECCImpAppurtenance);
      break;
    case DWG_AEC_TYPE_AECCImpAppurtenanceLabel:
      AEC_DISPATCH (AECCImpAppurtenanceLabel);
      break;
    case DWG_AEC_TYPE_AECCImpAppurtenanceProfileLabel:
      AEC_DISPATCH (AECCImpAppurtenanceProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpAssembly:
      AEC_DISPATCH (AECCImpAssembly);
      break;
    case DWG_AEC_TYPE_AECCImpAutoCorridorFeatureLine:
      AEC_DISPATCH (AECCImpAutoCorridorFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCImpAutoFeatureLabeling:
      AEC_DISPATCH (AECCImpAutoFeatureLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpAutoFeatureLine:
      AEC_DISPATCH (AECCImpAutoFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCImpBuildingSite:
      AEC_DISPATCH (AECCImpBuildingSite);
      break;
    case DWG_AEC_TYPE_AECCImpCantBandLabeling:
      AEC_DISPATCH (AECCImpCantBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpCantDiagram:
      AEC_DISPATCH (AECCImpCantDiagram);
      break;
    case DWG_AEC_TYPE_AECCImpCatchmentArea:
      AEC_DISPATCH (AECCImpCatchmentArea);
      break;
    case DWG_AEC_TYPE_AECCImpCatchmentAreaLabel:
      AEC_DISPATCH (AECCImpCatchmentAreaLabel);
      break;
    case DWG_AEC_TYPE_AECCImpCatchmentArea_Tc:
      AEC_DISPATCH (AECCImpCatchmentArea_Tc);
      break;
    case DWG_AEC_TYPE_AECCImpCogoBandLabeling:
      AEC_DISPATCH (AECCImpCogoBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpCorridor:
      AEC_DISPATCH (AECCImpCorridor);
      break;
    case DWG_AEC_TYPE_AECCImpCorridor_Datum:
      AEC_DISPATCH (AECCImpCorridor_Datum);
      break;
    case DWG_AEC_TYPE_AECCImpCorridor_Datum2:
      AEC_DISPATCH (AECCImpCorridor_Datum2);
      break;
    case DWG_AEC_TYPE_AECCImpCorridor_DatumDef:
      AEC_DISPATCH (AECCImpCorridor_DatumDef);
      break;
    case DWG_AEC_TYPE_AECCImpCorridor_SurfaceData:
      AEC_DISPATCH (AECCImpCorridor_SurfaceData);
      break;
    case DWG_AEC_TYPE_AECCImpCrossingPipeProfileLabel:
      AEC_DISPATCH (AECCImpCrossingPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpCrossingPressurePipeProfileLabel:
      AEC_DISPATCH (AECCImpCrossingPressurePipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpCurveScheduleTable:
      AEC_DISPATCH (AECCImpCurveScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCImpDictRecord:
      AEC_DISPATCH (AECCImpDictRecord);
      break;
    case DWG_AEC_TYPE_AECCImpDistanceBandLabeling:
      AEC_DISPATCH (AECCImpDistanceBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpEnt:
      AEC_DISPATCH (AECCImpEnt);
      break;
    case DWG_AEC_TYPE_AECCImpFace:
      AEC_DISPATCH (AECCImpFace);
      break;
    case DWG_AEC_TYPE_AECCImpFaceScheduleTable:
      AEC_DISPATCH (AECCImpFaceScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCImpFeature:
      AEC_DISPATCH (AECCImpFeature);
      break;
    case DWG_AEC_TYPE_AECCImpFeatureLabel:
      AEC_DISPATCH (AECCImpFeatureLabel);
      break;
    case DWG_AEC_TYPE_AECCImpFeatureLine:
      AEC_DISPATCH (AECCImpFeatureLine);
      break;
    case DWG_AEC_TYPE_AECCImpFitting:
      AEC_DISPATCH (AECCImpFitting);
      break;
    case DWG_AEC_TYPE_AECCImpFittingLabel:
      AEC_DISPATCH (AECCImpFittingLabel);
      break;
    case DWG_AEC_TYPE_AECCImpFittingProfileLabel:
      AEC_DISPATCH (AECCImpFittingProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpFlowSegmentLabel:
      AEC_DISPATCH (AECCImpFlowSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCImpGeneralLabel:
      AEC_DISPATCH (AECCImpGeneralLabel);
      break;
    case DWG_AEC_TYPE_AECCImpGeo:
      AEC_DISPATCH (AECCImpGeo);
      break;
    case DWG_AEC_TYPE_AECCImpGeo_aec:
      AEC_DISPATCH (AECCImpGeo_aec);
      break;
    case DWG_AEC_TYPE_AECCImpGrading:
      AEC_DISPATCH (AECCImpGrading);
      break;
    case DWG_AEC_TYPE_AECCImpGraph:
      AEC_DISPATCH (AECCImpGraph);
      break;
    case DWG_AEC_TYPE_AECCImpGraphCrossSection:
      AEC_DISPATCH (AECCImpGraphCrossSection);
      break;
    case DWG_AEC_TYPE_AECCImpGraphLine:
      AEC_DISPATCH (AECCImpGraphLine);
      break;
    case DWG_AEC_TYPE_AECCImpGraphMassHaulView:
      AEC_DISPATCH (AECCImpGraphMassHaulView);
      break;
    case DWG_AEC_TYPE_AECCImpGraphProfile:
      AEC_DISPATCH (AECCImpGraphProfile);
      break;
    case DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart:
      AEC_DISPATCH (AECCImpGraphProfileNetworkPart);
      break;
    case DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart_PipeLabels:
      AEC_DISPATCH (AECCImpGraphProfileNetworkPart_PipeLabels);
      break;
    case DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart_StructureLabels:
      AEC_DISPATCH (AECCImpGraphProfileNetworkPart_StructureLabels);
      break;
    case DWG_AEC_TYPE_AECCImpGraphProfilePressurePart:
      AEC_DISPATCH (AECCImpGraphProfilePressurePart);
      break;
    case DWG_AEC_TYPE_AECCImpHorizontalGeometryBandLabeling:
      AEC_DISPATCH (AECCImpHorizontalGeometryBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpInterference:
      AEC_DISPATCH (AECCImpInterference);
      break;
    case DWG_AEC_TYPE_AECCImpInterferenceCheck:
      AEC_DISPATCH (AECCImpInterferenceCheck);
      break;
    case DWG_AEC_TYPE_AECCImpInternalPointGroup:
      AEC_DISPATCH (AECCImpInternalPointGroup);
      break;
    case DWG_AEC_TYPE_AECCImpInternalPointsAPI:
      AEC_DISPATCH (AECCImpInternalPointsAPI);
      break;
    case DWG_AEC_TYPE_AECCImpIntersection:
      AEC_DISPATCH (AECCImpIntersection);
      break;
    case DWG_AEC_TYPE_AECCImpIntersectionBase:
      AEC_DISPATCH (AECCImpIntersectionBase);
      break;
    case DWG_AEC_TYPE_AECCImpIntersectionLocationLabel:
      AEC_DISPATCH (AECCImpIntersectionLocationLabel);
      break;
    case DWG_AEC_TYPE_AECCImpLabel:
      AEC_DISPATCH (AECCImpLabel);
      break;
    case DWG_AEC_TYPE_AECCImpLabeling:
      AEC_DISPATCH (AECCImpLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpLegendScheduleTable:
      AEC_DISPATCH (AECCImpLegendScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCImpLotLine:
      AEC_DISPATCH (AECCImpLotLine);
      break;
    case DWG_AEC_TYPE_AECCImpLotLineScheduleTable:
      AEC_DISPATCH (AECCImpLotLineScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCImpMarkerStyleBlockMap:
      AEC_DISPATCH (AECCImpMarkerStyleBlockMap);
      break;
    case DWG_AEC_TYPE_AECCImpMassHaulLine:
      AEC_DISPATCH (AECCImpMassHaulLine);
      break;
    case DWG_AEC_TYPE_AECCImpMassHaulLine_AreaDesc:
      AEC_DISPATCH (AECCImpMassHaulLine_AreaDesc);
      break;
    case DWG_AEC_TYPE_AECCImpMassHaulLine_LineDesc:
      AEC_DISPATCH (AECCImpMassHaulLine_LineDesc);
      break;
    case DWG_AEC_TYPE_AECCImpMatchLine:
      AEC_DISPATCH (AECCImpMatchLine);
      break;
    case DWG_AEC_TYPE_AECCImpMatchLineLabeling:
      AEC_DISPATCH (AECCImpMatchLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpMaterialSection:
      AEC_DISPATCH (AECCImpMaterialSection);
      break;
    case DWG_AEC_TYPE_AECCImpNetwork:
      AEC_DISPATCH (AECCImpNetwork);
      break;
    case DWG_AEC_TYPE_AECCImpNetworkBase:
      AEC_DISPATCH (AECCImpNetworkBase);
      break;
    case DWG_AEC_TYPE_AECCImpNetworkPart:
      AEC_DISPATCH (AECCImpNetworkPart);
      break;
    case DWG_AEC_TYPE_AECCImpNetworkPartConnector:
      AEC_DISPATCH (AECCImpNetworkPartConnector);
      break;
    case DWG_AEC_TYPE_AECCImpNetworkPartDef:
      AEC_DISPATCH (AECCImpNetworkPartDef);
      break;
    case DWG_AEC_TYPE_AECCImpNetworkState:
      AEC_DISPATCH (AECCImpNetworkState);
      break;
    case DWG_AEC_TYPE_AECCImpNoteLabel:
      AEC_DISPATCH (AECCImpNoteLabel);
      break;
    case DWG_AEC_TYPE_AECCImpObj:
      AEC_DISPATCH (AECCImpObj);
      break;
    case DWG_AEC_TYPE_AECCImpOffsetElevLabel:
      AEC_DISPATCH (AECCImpOffsetElevLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPG:
      AEC_DISPATCH (AECCImpPG);
      break;
    case DWG_AEC_TYPE_AECCImpParcelFaceLabel:
      AEC_DISPATCH (AECCImpParcelFaceLabel);
      break;
    case DWG_AEC_TYPE_AECCImpParcelSegmentLabel:
      AEC_DISPATCH (AECCImpParcelSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCImpParcelSegmentTable:
      AEC_DISPATCH (AECCImpParcelSegmentTable);
      break;
    case DWG_AEC_TYPE_AECCImpPartProfileLabel:
      AEC_DISPATCH (AECCImpPartProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPartSectionLabel:
      AEC_DISPATCH (AECCImpPartSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPipe:
      AEC_DISPATCH (AECCImpPipe);
      break;
    case DWG_AEC_TYPE_AECCImpPipeAndStructureTable:
      AEC_DISPATCH (AECCImpPipeAndStructureTable);
      break;
    case DWG_AEC_TYPE_AECCImpPipeLabel:
      AEC_DISPATCH (AECCImpPipeLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPipeNetworkBandLabeling:
      AEC_DISPATCH (AECCImpPipeNetworkBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpPipeProfileLabel:
      AEC_DISPATCH (AECCImpPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPipeProfileLabelBase:
      AEC_DISPATCH (AECCImpPipeProfileLabelBase);
      break;
    case DWG_AEC_TYPE_AECCImpPipeSectionLabel:
      AEC_DISPATCH (AECCImpPipeSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPointGroup:
      AEC_DISPATCH (AECCImpPointGroup);
      break;
    case DWG_AEC_TYPE_AECCImpPointScheduleTable:
      AEC_DISPATCH (AECCImpPointScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCImpPressureNetworkBandLabeling:
      AEC_DISPATCH (AECCImpPressureNetworkBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePart:
      AEC_DISPATCH (AECCImpPressurePart);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePartLabel:
      AEC_DISPATCH (AECCImpPressurePartLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePartProfileLabel:
      AEC_DISPATCH (AECCImpPressurePartProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePartSectionLabel:
      AEC_DISPATCH (AECCImpPressurePartSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePartTable:
      AEC_DISPATCH (AECCImpPressurePartTable);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePipe:
      AEC_DISPATCH (AECCImpPressurePipe);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePipeLabel:
      AEC_DISPATCH (AECCImpPressurePipeLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePipeNetwork:
      AEC_DISPATCH (AECCImpPressurePipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePipeProfileLabel:
      AEC_DISPATCH (AECCImpPressurePipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePipeProfileLabelBase:
      AEC_DISPATCH (AECCImpPressurePipeProfileLabelBase);
      break;
    case DWG_AEC_TYPE_AECCImpPressurePipeSectionLabel:
      AEC_DISPATCH (AECCImpPressurePipeSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCImpProfileBandLabeling:
      AEC_DISPATCH (AECCImpProfileBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpProfileCrossing:
      AEC_DISPATCH (AECCImpProfileCrossing);
      break;
    case DWG_AEC_TYPE_AECCImpProfileCrossingLabel:
      AEC_DISPATCH (AECCImpProfileCrossingLabel);
      break;
    case DWG_AEC_TYPE_AECCImpProfileDataBandLabeling:
      AEC_DISPATCH (AECCImpProfileDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpProfileProjection:
      AEC_DISPATCH (AECCImpProfileProjection);
      break;
    case DWG_AEC_TYPE_AECCImpProfileProjectionLabel:
      AEC_DISPATCH (AECCImpProfileProjectionLabel);
      break;
    case DWG_AEC_TYPE_AECCImpProfileViewDepthLabel:
      AEC_DISPATCH (AECCImpProfileViewDepthLabel);
      break;
    case DWG_AEC_TYPE_AECCImpQuantityTakeoffAggregateTable:
      AEC_DISPATCH (AECCImpQuantityTakeoffAggregateTable);
      break;
    case DWG_AEC_TYPE_AECCImpRegionPersistentReactor:
      AEC_DISPATCH (AECCImpRegionPersistentReactor);
      break;
    case DWG_AEC_TYPE_AECCImpRoadwayState:
      AEC_DISPATCH (AECCImpRoadwayState);
      break;
    case DWG_AEC_TYPE_AECCImpRuntimeState:
      AEC_DISPATCH (AECCImpRuntimeState);
      break;
    case DWG_AEC_TYPE_AECCImpSampleLine:
      AEC_DISPATCH (AECCImpSampleLine);
      break;
    case DWG_AEC_TYPE_AECCImpSampleLineGroup:
      AEC_DISPATCH (AECCImpSampleLineGroup);
      break;
    case DWG_AEC_TYPE_AECCImpSampleLineLabeling:
      AEC_DISPATCH (AECCImpSampleLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpScheduleTable:
      AEC_DISPATCH (AECCImpScheduleTable);
      break;
    case DWG_AEC_TYPE_AECCImpScheduleTable_Alignment:
      AEC_DISPATCH (AECCImpScheduleTable_Alignment);
      break;
    case DWG_AEC_TYPE_AECCImpScheduleTable_AlignmentSegmentLabelData:
      AEC_DISPATCH (AECCImpScheduleTable_AlignmentSegmentLabelData);
      break;
    case DWG_AEC_TYPE_AECCImpSection:
      AEC_DISPATCH (AECCImpSection);
      break;
    case DWG_AEC_TYPE_AECCImpSectionBandLabeling:
      AEC_DISPATCH (AECCImpSectionBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionCorridor:
      AEC_DISPATCH (AECCImpSectionCorridor);
      break;
    case DWG_AEC_TYPE_AECCImpSectionCorridorPointLabeling:
      AEC_DISPATCH (AECCImpSectionCorridorPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionCrossingLabel:
      AEC_DISPATCH (AECCImpSectionCrossingLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSectionDataBandLabeling:
      AEC_DISPATCH (AECCImpSectionDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionGradeBreakLabeling:
      AEC_DISPATCH (AECCImpSectionGradeBreakLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionLabeling:
      AEC_DISPATCH (AECCImpSectionLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionMinorOffsetLabeling:
      AEC_DISPATCH (AECCImpSectionMinorOffsetLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionOffsetLabeling:
      AEC_DISPATCH (AECCImpSectionOffsetLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionPipeNetwork:
      AEC_DISPATCH (AECCImpSectionPipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCImpSectionPipeNetwork_ObsoleteLblData:
      AEC_DISPATCH (AECCImpSectionPipeNetwork_ObsoleteLblData);
      break;
    case DWG_AEC_TYPE_AECCImpSectionPressurePipeNetwork:
      AEC_DISPATCH (AECCImpSectionPressurePipeNetwork);
      break;
    case DWG_AEC_TYPE_AECCImpSectionProjection:
      AEC_DISPATCH (AECCImpSectionProjection);
      break;
    case DWG_AEC_TYPE_AECCImpSectionProjectionLabel:
      AEC_DISPATCH (AECCImpSectionProjectionLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSectionSegmentBandLabeling:
      AEC_DISPATCH (AECCImpSectionSegmentBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionSegmentLabeling:
      AEC_DISPATCH (AECCImpSectionSegmentLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSectionViewDepthLabel:
      AEC_DISPATCH (AECCImpSectionViewDepthLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSectionViewQuantityTakeoffTable:
      AEC_DISPATCH (AECCImpSectionViewQuantityTakeoffTable);
      break;
    case DWG_AEC_TYPE_AECCImpSectionalDataBandLabeling:
      AEC_DISPATCH (AECCImpSectionalDataBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSheet:
      AEC_DISPATCH (AECCImpSheet);
      break;
    case DWG_AEC_TYPE_AECCImpSpanningPipeLabel:
      AEC_DISPATCH (AECCImpSpanningPipeLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSpanningPipeProfileLabel:
      AEC_DISPATCH (AECCImpSpanningPipeProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSpeedBandLabeling:
      AEC_DISPATCH (AECCImpSpeedBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpStaElevLabel:
      AEC_DISPATCH (AECCImpStaElevLabel);
      break;
    case DWG_AEC_TYPE_AECCImpStaOffsetLabel:
      AEC_DISPATCH (AECCImpStaOffsetLabel);
      break;
    case DWG_AEC_TYPE_AECCImpStructure:
      AEC_DISPATCH (AECCImpStructure);
      break;
    case DWG_AEC_TYPE_AECCImpStructureLabel:
      AEC_DISPATCH (AECCImpStructureLabel);
      break;
    case DWG_AEC_TYPE_AECCImpStructureProfileLabel:
      AEC_DISPATCH (AECCImpStructureProfileLabel);
      break;
    case DWG_AEC_TYPE_AECCImpStructureSectionLabel:
      AEC_DISPATCH (AECCImpStructureSectionLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSubassembly:
      AEC_DISPATCH (AECCImpSubassembly);
      break;
    case DWG_AEC_TYPE_AECCImpSuperElevationBandLabeling:
      AEC_DISPATCH (AECCImpSuperElevationBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSuperelevationDiagram:
      AEC_DISPATCH (AECCImpSuperelevationDiagram);
      break;
    case DWG_AEC_TYPE_AECCImpSurface:
      AEC_DISPATCH (AECCImpSurface);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceContourLabeling:
      AEC_DISPATCH (AECCImpSurfaceContourLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceElevLabel:
      AEC_DISPATCH (AECCImpSurfaceElevLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceGrid:
      AEC_DISPATCH (AECCImpSurfaceGrid);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceGrid_Data:
      AEC_DISPATCH (AECCImpSurfaceGrid_Data);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceGrid_GridData:
      AEC_DISPATCH (AECCImpSurfaceGrid_GridData);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceSlopeLabel:
      AEC_DISPATCH (AECCImpSurfaceSlopeLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceTin:
      AEC_DISPATCH (AECCImpSurfaceTin);
      break;
    case DWG_AEC_TYPE_AECCImpSurfaceTin_Data:
      AEC_DISPATCH (AECCImpSurfaceTin_Data);
      break;
    case DWG_AEC_TYPE_AECCImpSurface_Def:
      AEC_DISPATCH (AECCImpSurface_Def);
      break;
    case DWG_AEC_TYPE_AECCImpSurface_Watershed:
      AEC_DISPATCH (AECCImpSurface_Watershed);
      break;
    case DWG_AEC_TYPE_AECCImpSvFigure:
      AEC_DISPATCH (AECCImpSvFigure);
      break;
    case DWG_AEC_TYPE_AECCImpSvFigureLabel:
      AEC_DISPATCH (AECCImpSvFigureLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSvFigureSegmentLabel:
      AEC_DISPATCH (AECCImpSvFigureSegmentLabel);
      break;
    case DWG_AEC_TYPE_AECCImpSvNetwork:
      AEC_DISPATCH (AECCImpSvNetwork);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignment:
      AEC_DISPATCH (AECCImpVAlignment);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentCrestCurveLabeling:
      AEC_DISPATCH (AECCImpVAlignmentCrestCurveLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentHAGeomPointLabeling:
      AEC_DISPATCH (AECCImpVAlignmentHAGeomPointLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentLabeling:
      AEC_DISPATCH (AECCImpVAlignmentLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentLineLabeling:
      AEC_DISPATCH (AECCImpVAlignmentLineLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentMinorStationLabeling:
      AEC_DISPATCH (AECCImpVAlignmentMinorStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentPVILabeling:
      AEC_DISPATCH (AECCImpVAlignmentPVILabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentSagCurveLabeling:
      AEC_DISPATCH (AECCImpVAlignmentSagCurveLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignmentStationLabeling:
      AEC_DISPATCH (AECCImpVAlignmentStationLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignment_Entity:
      AEC_DISPATCH (AECCImpVAlignment_Entity);
      break;
    case DWG_AEC_TYPE_AECCImpVAlignment_UnknownStruct4:
      AEC_DISPATCH (AECCImpVAlignment_UnknownStruct4);
      break;
    case DWG_AEC_TYPE_AECCImpVerticalGeometryBandLabeling:
      AEC_DISPATCH (AECCImpVerticalGeometryBandLabeling);
      break;
    case DWG_AEC_TYPE_AECCImpViewFrame:
      AEC_DISPATCH (AECCImpViewFrame);
      break;
    case DWG_AEC_TYPE_AECCImpViewFrameGroup:
      AEC_DISPATCH (AECCImpViewFrameGroup);
      break;
    case DWG_AEC_TYPE_AECCImpViewFrameLabeling:
      AEC_DISPATCH (AECCImpViewFrameLabeling);
      break;
    case DWG_AEC_TYPE_AECCIntersectingAlignmentInfo:
      AEC_DISPATCH (AECCIntersectingAlignmentInfo);
      break;
    case DWG_AEC_TYPE_AECCLabelGroupsInLabelSetExtensionObject:
      AEC_DISPATCH (AECCLabelGroupsInLabelSetExtensionObject);
      break;
    case DWG_AEC_TYPE_AECCLabelTraits:
      AEC_DISPATCH (AECCLabelTraits);
      break;
    case DWG_AEC_TYPE_AECCLabeling:
      AEC_DISPATCH (AECCLabeling);
      break;
    case DWG_AEC_TYPE_AECCLabelingComp:
      AEC_DISPATCH (AECCLabelingComp);
      break;
    case DWG_AEC_TYPE_AECCLabeling_Group:
      AEC_DISPATCH (AECCLabeling_Group);
      break;
    case DWG_AEC_TYPE_AECCLabeling_Group2:
      AEC_DISPATCH (AECCLabeling_Group2);
      break;
    case DWG_AEC_TYPE_AECCLabeling_Leaf:
      AEC_DISPATCH (AECCLabeling_Leaf);
      break;
    case DWG_AEC_TYPE_AECCMapCheckSide:
      AEC_DISPATCH (AECCMapCheckSide);
      break;
    case DWG_AEC_TYPE_AECCMapCheckSide_SideInfo:
      AEC_DISPATCH (AECCMapCheckSide_SideInfo);
      break;
    case DWG_AEC_TYPE_AECCMaterialListNode:
      AEC_DISPATCH (AECCMaterialListNode);
      break;
    case DWG_AEC_TYPE_AECCMaterialListNode_VolumeData:
      AEC_DISPATCH (AECCMaterialListNode_VolumeData);
      break;
    case DWG_AEC_TYPE_AECCMaterialNode:
      AEC_DISPATCH (AECCMaterialNode);
      break;
    case DWG_AEC_TYPE_AECCMaterialNode_Node:
      AEC_DISPATCH (AECCMaterialNode_Node);
      break;
    case DWG_AEC_TYPE_AECCMatrix3dBinary:
      AEC_DISPATCH (AECCMatrix3dBinary);
      break;
    case DWG_AEC_TYPE_AECCNetworkPartDataField:
      AEC_DISPATCH (AECCNetworkPartDataField);
      break;
    case DWG_AEC_TYPE_AECCNetworkPartDataFieldData:
      AEC_DISPATCH (AECCNetworkPartDataFieldData);
      break;
    case DWG_AEC_TYPE_AECCNetworkPartRecord:
      AEC_DISPATCH (AECCNetworkPartRecord);
      break;
    case DWG_AEC_TYPE_AECCPVI:
      AEC_DISPATCH (AECCPVI);
      break;
    case DWG_AEC_TYPE_AECCPartGroup:
      AEC_DISPATCH (AECCPartGroup);
      break;
    case DWG_AEC_TYPE_AECCPartSize:
      AEC_DISPATCH (AECCPartSize);
      break;
    case DWG_AEC_TYPE_AECCPressurePartConnection:
      AEC_DISPATCH (AECCPressurePartConnection);
      break;
    case DWG_AEC_TYPE_AECCProjectionInfo:
      AEC_DISPATCH (AECCProjectionInfo);
      break;
    case DWG_AEC_TYPE_AECCQueryLine:
      AEC_DISPATCH (AECCQueryLine);
      break;
    case DWG_AEC_TYPE_AECCSamplingSource:
      AEC_DISPATCH (AECCSamplingSource);
      break;
    case DWG_AEC_TYPE_AECCScriptProperty:
      AEC_DISPATCH (AECCScriptProperty);
      break;
    case DWG_AEC_TYPE_AECCScriptPropertyCollection:
      AEC_DISPATCH (AECCScriptPropertyCollection);
      break;
    case DWG_AEC_TYPE_AECCScriptPropertyGroup:
      AEC_DISPATCH (AECCScriptPropertyGroup);
      break;
    case DWG_AEC_TYPE_AECCSectionNetworkPart:
      AEC_DISPATCH (AECCSectionNetworkPart);
      break;
    case DWG_AEC_TYPE_AECCSectionPressurePart:
      AEC_DISPATCH (AECCSectionPressurePart);
      break;
    case DWG_AEC_TYPE_AECCSectionPressurePartBase:
      AEC_DISPATCH (AECCSectionPressurePartBase);
      break;
    case DWG_AEC_TYPE_AECCSectionPressurePipe:
      AEC_DISPATCH (AECCSectionPressurePipe);
      break;
    case DWG_AEC_TYPE_AECCSectionViewGroup:
      AEC_DISPATCH (AECCSectionViewGroup);
      break;
    case DWG_AEC_TYPE_AECCSectionViewGroup_Unk02:
      AEC_DISPATCH (AECCSectionViewGroup_Unk02);
      break;
    case DWG_AEC_TYPE_AECCSiteEdge:
      AEC_DISPATCH (AECCSiteEdge);
      break;
    case DWG_AEC_TYPE_AECCSiteFace:
      AEC_DISPATCH (AECCSiteFace);
      break;
    case DWG_AEC_TYPE_AECCSiteFeature:
      AEC_DISPATCH (AECCSiteFeature);
      break;
    case DWG_AEC_TYPE_AECCSiteFeature_Grading:
      AEC_DISPATCH (AECCSiteFeature_Grading);
      break;
    case DWG_AEC_TYPE_AECCSiteFeature_Item:
      AEC_DISPATCH (AECCSiteFeature_Item);
      break;
    case DWG_AEC_TYPE_AECCSiteFeature_Sub:
      AEC_DISPATCH (AECCSiteFeature_Sub);
      break;
    case DWG_AEC_TYPE_AECCSiteGrading:
      AEC_DISPATCH (AECCSiteGrading);
      break;
    case DWG_AEC_TYPE_AECCSiteGradingBase:
      AEC_DISPATCH (AECCSiteGradingBase);
      break;
    case DWG_AEC_TYPE_AECCSiteGradingPart:
      AEC_DISPATCH (AECCSiteGradingPart);
      break;
    case DWG_AEC_TYPE_AECCSiteItem:
      AEC_DISPATCH (AECCSiteItem);
      break;
    case DWG_AEC_TYPE_AECCSiteItemElevation:
      AEC_DISPATCH (AECCSiteItemElevation);
      break;
    case DWG_AEC_TYPE_AECCSiteItemGradingCriteria:
      AEC_DISPATCH (AECCSiteItemGradingCriteria);
      break;
    case DWG_AEC_TYPE_AECCSiteNode:
      AEC_DISPATCH (AECCSiteNode);
      break;
    case DWG_AEC_TYPE_AECCSlopePatternComponent:
      AEC_DISPATCH (AECCSlopePatternComponent);
      break;
    case DWG_AEC_TYPE_AECCSmartReference:
      AEC_DISPATCH (AECCSmartReference);
      break;
    case DWG_AEC_TYPE_AECCSmartReferenceArray:
      AEC_DISPATCH (AECCSmartReferenceArray);
      break;
    case DWG_AEC_TYPE_AECCSmartReferencePropSet:
      AEC_DISPATCH (AECCSmartReferencePropSet);
      break;
    case DWG_AEC_TYPE_AECCSmartReferenceTables:
      AEC_DISPATCH (AECCSmartReferenceTables);
      break;
    case DWG_AEC_TYPE_AECCSmartString:
      AEC_DISPATCH (AECCSmartString);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyData:
      AEC_DISPATCH (AECCSubassemblyData);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyEnt:
      AEC_DISPATCH (AECCSubassemblyEnt);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyEntTraits:
      AEC_DISPATCH (AECCSubassemblyEntTraits);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyLabelTraits:
      AEC_DISPATCH (AECCSubassemblyLabelTraits);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyLink:
      AEC_DISPATCH (AECCSubassemblyLink);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyLinkLabelTraits:
      AEC_DISPATCH (AECCSubassemblyLinkLabelTraits);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyPoint:
      AEC_DISPATCH (AECCSubassemblyPoint);
      break;
    case DWG_AEC_TYPE_AECCSubassemblyShape:
      AEC_DISPATCH (AECCSubassemblyShape);
      break;
    case DWG_AEC_TYPE_AECCSuperElevationRegion:
      AEC_DISPATCH (AECCSuperElevationRegion);
      break;
    case DWG_AEC_TYPE_AECCSurfaceAnalysisNode:
      AEC_DISPATCH (AECCSurfaceAnalysisNode);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDef:
      AEC_DISPATCH (AECCSurfaceDef);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefAddFromIMXFile:
      AEC_DISPATCH (AECCSurfaceDefAddFromIMXFile);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefAddGridPoint:
      AEC_DISPATCH (AECCSurfaceDefAddGridPoint);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefAddLine:
      AEC_DISPATCH (AECCSurfaceDefAddLine);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefAddMultiplePoints:
      AEC_DISPATCH (AECCSurfaceDefAddMultiplePoints);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefAddPoint:
      AEC_DISPATCH (AECCSurfaceDefAddPoint);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefBoundary:
      AEC_DISPATCH (AECCSurfaceDefBoundary);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefBreakLine:
      AEC_DISPATCH (AECCSurfaceDefBreakLine);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefBreakLineNonDestructive:
      AEC_DISPATCH (AECCSurfaceDefBreakLineNonDestructive);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefContour:
      AEC_DISPATCH (AECCSurfaceDefContour);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefCreateCropped:
      AEC_DISPATCH (AECCSurfaceDefCreateCropped);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefCreateCroppedByObject:
      AEC_DISPATCH (AECCSurfaceDefCreateCroppedByObject);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefCreateSnapshot:
      AEC_DISPATCH (AECCSurfaceDefCreateSnapshot);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteGridPoint:
      AEC_DISPATCH (AECCSurfaceDefDeleteGridPoint);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteLine:
      AEC_DISPATCH (AECCSurfaceDefDeleteLine);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteMultipleLines:
      AEC_DISPATCH (AECCSurfaceDefDeleteMultipleLines);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefDeleteMultiplePoints:
      AEC_DISPATCH (AECCSurfaceDefDeleteMultiplePoints);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefDeletePoint:
      AEC_DISPATCH (AECCSurfaceDefDeletePoint);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefDrawingObject:
      AEC_DISPATCH (AECCSurfaceDefDrawingObject);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefExtrapolate:
      AEC_DISPATCH (AECCSurfaceDefExtrapolate);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefFile:
      AEC_DISPATCH (AECCSurfaceDefFile);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefFromCorridor:
      AEC_DISPATCH (AECCSurfaceDefFromCorridor);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefGradingGroup:
      AEC_DISPATCH (AECCSurfaceDefGradingGroup);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefGridPointFile:
      AEC_DISPATCH (AECCSurfaceDefGridPointFile);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefGridPointFile2012:
      AEC_DISPATCH (AECCSurfaceDefGridPointFile2012);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefLegacyTinFile:
      AEC_DISPATCH (AECCSurfaceDefLegacyTinFile);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefMinimizeFlatAreas:
      AEC_DISPATCH (AECCSurfaceDefMinimizeFlatAreas);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefModifyGridPoint:
      AEC_DISPATCH (AECCSurfaceDefModifyGridPoint);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefModifyMultiplePoints:
      AEC_DISPATCH (AECCSurfaceDefModifyMultiplePoints);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefModifyPoint:
      AEC_DISPATCH (AECCSurfaceDefModifyPoint);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefMovePoint:
      AEC_DISPATCH (AECCSurfaceDefMovePoint);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefPaste:
      AEC_DISPATCH (AECCSurfaceDefPaste);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefPointFile:
      AEC_DISPATCH (AECCSurfaceDefPointFile);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefPointGroup:
      AEC_DISPATCH (AECCSurfaceDefPointGroup);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefReference:
      AEC_DISPATCH (AECCSurfaceDefReference);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefRiseLower:
      AEC_DISPATCH (AECCSurfaceDefRiseLower);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefSimplifySurface:
      AEC_DISPATCH (AECCSurfaceDefSimplifySurface);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefSmooth:
      AEC_DISPATCH (AECCSurfaceDefSmooth);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefSwapEdge:
      AEC_DISPATCH (AECCSurfaceDefSwapEdge);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefTransform:
      AEC_DISPATCH (AECCSurfaceDefTransform);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefUnknownDrawingObject:
      AEC_DISPATCH (AECCSurfaceDefUnknownDrawingObject);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefUnknownSurface:
      AEC_DISPATCH (AECCSurfaceDefUnknownSurface);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefVolume:
      AEC_DISPATCH (AECCSurfaceDefVolume);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefVolumeGrid:
      AEC_DISPATCH (AECCSurfaceDefVolumeGrid);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefVolumeTin:
      AEC_DISPATCH (AECCSurfaceDefVolumeTin);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefWall:
      AEC_DISPATCH (AECCSurfaceDefWall);
      break;
    case DWG_AEC_TYPE_AECCSurfaceDefXMLFile:
      AEC_DISPATCH (AECCSurfaceDefXMLFile);
      break;
    case DWG_AEC_TYPE_AECCSurfaceOpExtrapolateObject:
      AEC_DISPATCH (AECCSurfaceOpExtrapolateObject);
      break;
    case DWG_AEC_TYPE_AECCSurveyPoint:
      AEC_DISPATCH (AECCSurveyPoint);
      break;
    case DWG_AEC_TYPE_AECCSvNetworkSetup:
      AEC_DISPATCH (AECCSvNetworkSetup);
      break;
    case DWG_AEC_TYPE_AECCTinTriangulator:
      AEC_DISPATCH (AECCTinTriangulator);
      break;
    case DWG_AEC_TYPE_AECCUColEquationLinear:
      AEC_DISPATCH (AECCUColEquationLinear);
      break;
    case DWG_AEC_TYPE_AECCUColEquationNonlinear:
      AEC_DISPATCH (AECCUColEquationNonlinear);
      break;
    case DWG_AEC_TYPE_AECCUDbColBlock:
      AEC_DISPATCH (AECCUDbColBlock);
      break;
    case DWG_AEC_TYPE_AECCUDbColCircArc2d:
      AEC_DISPATCH (AECCUDbColCircArc2d);
      break;
    case DWG_AEC_TYPE_AECCUDbColConCoincident:
      AEC_DISPATCH (AECCUDbColConCoincident);
      break;
    case DWG_AEC_TYPE_AECCUDbColConConcentric:
      AEC_DISPATCH (AECCUDbColConConcentric);
      break;
    case DWG_AEC_TYPE_AECCUDbColConEqualDistance:
      AEC_DISPATCH (AECCUDbColConEqualDistance);
      break;
    case DWG_AEC_TYPE_AECCUDbColConEqualRadius:
      AEC_DISPATCH (AECCUDbColConEqualRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbColConMidpoint:
      AEC_DISPATCH (AECCUDbColConMidpoint);
      break;
    case DWG_AEC_TYPE_AECCUDbColConNormal:
      AEC_DISPATCH (AECCUDbColConNormal);
      break;
    case DWG_AEC_TYPE_AECCUDbColConParallel:
      AEC_DISPATCH (AECCUDbColConParallel);
      break;
    case DWG_AEC_TYPE_AECCUDbColConPerpendicular:
      AEC_DISPATCH (AECCUDbColConPerpendicular);
      break;
    case DWG_AEC_TYPE_AECCUDbColConSymmetric:
      AEC_DISPATCH (AECCUDbColConSymmetric);
      break;
    case DWG_AEC_TYPE_AECCUDbColConTangent:
      AEC_DISPATCH (AECCUDbColConTangent);
      break;
    case DWG_AEC_TYPE_AECCUDbColConnector:
      AEC_DISPATCH (AECCUDbColConnector);
      break;
    case DWG_AEC_TYPE_AECCUDbColConstraint:
      AEC_DISPATCH (AECCUDbColConstraint);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimAngle:
      AEC_DISPATCH (AECCUDbColDimAngle);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimDiameter:
      AEC_DISPATCH (AECCUDbColDimDiameter);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimDistance:
      AEC_DISPATCH (AECCUDbColDimDistance);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimLength:
      AEC_DISPATCH (AECCUDbColDimLength);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimMajorRadius:
      AEC_DISPATCH (AECCUDbColDimMajorRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimMinorRadius:
      AEC_DISPATCH (AECCUDbColDimMinorRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimRadius:
      AEC_DISPATCH (AECCUDbColDimRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbColDimension:
      AEC_DISPATCH (AECCUDbColDimension);
      break;
    case DWG_AEC_TYPE_AECCUDbColEllipArc2d:
      AEC_DISPATCH (AECCUDbColEllipArc2d);
      break;
    case DWG_AEC_TYPE_AECCUDbColGeometry:
      AEC_DISPATCH (AECCUDbColGeometry);
      break;
    case DWG_AEC_TYPE_AECCUDbColLayoutData:
      AEC_DISPATCH (AECCUDbColLayoutData);
      break;
    case DWG_AEC_TYPE_AECCUDbColLine2d:
      AEC_DISPATCH (AECCUDbColLine2d);
      break;
    case DWG_AEC_TYPE_AECCUDbColModAdd:
      AEC_DISPATCH (AECCUDbColModAdd);
      break;
    case DWG_AEC_TYPE_AECCUDbColModCutPlane:
      AEC_DISPATCH (AECCUDbColModCutPlane);
      break;
    case DWG_AEC_TYPE_AECCUDbColModExtrusion:
      AEC_DISPATCH (AECCUDbColModExtrusion);
      break;
    case DWG_AEC_TYPE_AECCUDbColModGroup:
      AEC_DISPATCH (AECCUDbColModGroup);
      break;
    case DWG_AEC_TYPE_AECCUDbColModPath:
      AEC_DISPATCH (AECCUDbColModPath);
      break;
    case DWG_AEC_TYPE_AECCUDbColModSubtract:
      AEC_DISPATCH (AECCUDbColModSubtract);
      break;
    case DWG_AEC_TYPE_AECCUDbColModTransition:
      AEC_DISPATCH (AECCUDbColModTransition);
      break;
    case DWG_AEC_TYPE_AECCUDbColModelDimension:
      AEC_DISPATCH (AECCUDbColModelDimension);
      break;
    case DWG_AEC_TYPE_AECCUDbColModelLimit:
      AEC_DISPATCH (AECCUDbColModelLimit);
      break;
    case DWG_AEC_TYPE_AECCUDbColModifier:
      AEC_DISPATCH (AECCUDbColModifier);
      break;
    case DWG_AEC_TYPE_AECCUDbColObject:
      AEC_DISPATCH (AECCUDbColObject);
      break;
    case DWG_AEC_TYPE_AECCUDbColParameter:
      AEC_DISPATCH (AECCUDbColParameter);
      break;
    case DWG_AEC_TYPE_AECCUDbColPoint2d:
      AEC_DISPATCH (AECCUDbColPoint2d);
      break;
    case DWG_AEC_TYPE_AECCUDbColProfile:
      AEC_DISPATCH (AECCUDbColProfile);
      break;
    case DWG_AEC_TYPE_AECCUDbColWorkPlane:
      AEC_DISPATCH (AECCUDbColWorkPlane);
      break;
    case DWG_AEC_TYPE_AECCUDbColWorkPlaneLimit:
      AEC_DISPATCH (AECCUDbColWorkPlaneLimit);
      break;
    case DWG_AEC_TYPE_AECCUDbColWorkPlaneRef:
      AEC_DISPATCH (AECCUDbColWorkPlaneRef);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColBlock:
      AEC_DISPATCH (AECCUDbDispRepColBlock);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColCircArc2d:
      AEC_DISPATCH (AECCUDbDispRepColCircArc2d);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConCoincident:
      AEC_DISPATCH (AECCUDbDispRepColConCoincident);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConConcentric:
      AEC_DISPATCH (AECCUDbDispRepColConConcentric);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConEqualDistance:
      AEC_DISPATCH (AECCUDbDispRepColConEqualDistance);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConEqualRadius:
      AEC_DISPATCH (AECCUDbDispRepColConEqualRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConMidpoint:
      AEC_DISPATCH (AECCUDbDispRepColConMidpoint);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConNormal:
      AEC_DISPATCH (AECCUDbDispRepColConNormal);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConParallel:
      AEC_DISPATCH (AECCUDbDispRepColConParallel);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConPerpendicular:
      AEC_DISPATCH (AECCUDbDispRepColConPerpendicular);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConSymmetric:
      AEC_DISPATCH (AECCUDbDispRepColConSymmetric);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConTangent:
      AEC_DISPATCH (AECCUDbDispRepColConTangent);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColConnector:
      AEC_DISPATCH (AECCUDbDispRepColConnector);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColDimAngle:
      AEC_DISPATCH (AECCUDbDispRepColDimAngle);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColDimDiameter:
      AEC_DISPATCH (AECCUDbDispRepColDimDiameter);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColDimDistance:
      AEC_DISPATCH (AECCUDbDispRepColDimDistance);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColDimLength:
      AEC_DISPATCH (AECCUDbDispRepColDimLength);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColDimMajorRadius:
      AEC_DISPATCH (AECCUDbDispRepColDimMajorRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColDimMinorRadius:
      AEC_DISPATCH (AECCUDbDispRepColDimMinorRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColDimRadius:
      AEC_DISPATCH (AECCUDbDispRepColDimRadius);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColEllipArc2d:
      AEC_DISPATCH (AECCUDbDispRepColEllipArc2d);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColLayoutData:
      AEC_DISPATCH (AECCUDbDispRepColLayoutData);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColLine2d:
      AEC_DISPATCH (AECCUDbDispRepColLine2d);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModAdd:
      AEC_DISPATCH (AECCUDbDispRepColModAdd);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModCutPlane:
      AEC_DISPATCH (AECCUDbDispRepColModCutPlane);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModExtrusion:
      AEC_DISPATCH (AECCUDbDispRepColModExtrusion);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModGroup:
      AEC_DISPATCH (AECCUDbDispRepColModGroup);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModPath:
      AEC_DISPATCH (AECCUDbDispRepColModPath);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModSubtract:
      AEC_DISPATCH (AECCUDbDispRepColModSubtract);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModTransition:
      AEC_DISPATCH (AECCUDbDispRepColModTransition);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColModifier:
      AEC_DISPATCH (AECCUDbDispRepColModifier);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColPoint2d:
      AEC_DISPATCH (AECCUDbDispRepColPoint2d);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColProfile:
      AEC_DISPATCH (AECCUDbDispRepColProfile);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColWorkPlane:
      AEC_DISPATCH (AECCUDbDispRepColWorkPlane);
      break;
    case DWG_AEC_TYPE_AECCUDbDispRepColWorkPlaneRef:
      AEC_DISPATCH (AECCUDbDispRepColWorkPlaneRef);
      break;
    case DWG_AEC_TYPE_AECCUDbVarsAeccuCol:
      AEC_DISPATCH (AECCUDbVarsAeccuCol);
      break;
    case DWG_AEC_TYPE_AECCUImpColBlock:
      AEC_DISPATCH (AECCUImpColBlock);
      break;
    case DWG_AEC_TYPE_AECCUImpColCircArc2d:
      AEC_DISPATCH (AECCUImpColCircArc2d);
      break;
    case DWG_AEC_TYPE_AECCUImpColConCoincident:
      AEC_DISPATCH (AECCUImpColConCoincident);
      break;
    case DWG_AEC_TYPE_AECCUImpColConConcentric:
      AEC_DISPATCH (AECCUImpColConConcentric);
      break;
    case DWG_AEC_TYPE_AECCUImpColConEqualDistance:
      AEC_DISPATCH (AECCUImpColConEqualDistance);
      break;
    case DWG_AEC_TYPE_AECCUImpColConEqualRadius:
      AEC_DISPATCH (AECCUImpColConEqualRadius);
      break;
    case DWG_AEC_TYPE_AECCUImpColConMidpoint:
      AEC_DISPATCH (AECCUImpColConMidpoint);
      break;
    case DWG_AEC_TYPE_AECCUImpColConNormal:
      AEC_DISPATCH (AECCUImpColConNormal);
      break;
    case DWG_AEC_TYPE_AECCUImpColConParallel:
      AEC_DISPATCH (AECCUImpColConParallel);
      break;
    case DWG_AEC_TYPE_AECCUImpColConPerpendicular:
      AEC_DISPATCH (AECCUImpColConPerpendicular);
      break;
    case DWG_AEC_TYPE_AECCUImpColConSymmetric:
      AEC_DISPATCH (AECCUImpColConSymmetric);
      break;
    case DWG_AEC_TYPE_AECCUImpColConTangent:
      AEC_DISPATCH (AECCUImpColConTangent);
      break;
    case DWG_AEC_TYPE_AECCUImpColConnector:
      AEC_DISPATCH (AECCUImpColConnector);
      break;
    case DWG_AEC_TYPE_AECCUImpColConstraint:
      AEC_DISPATCH (AECCUImpColConstraint);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimAngle:
      AEC_DISPATCH (AECCUImpColDimAngle);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimDiameter:
      AEC_DISPATCH (AECCUImpColDimDiameter);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimDistance:
      AEC_DISPATCH (AECCUImpColDimDistance);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimLength:
      AEC_DISPATCH (AECCUImpColDimLength);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimMajorRadius:
      AEC_DISPATCH (AECCUImpColDimMajorRadius);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimMinorRadius:
      AEC_DISPATCH (AECCUImpColDimMinorRadius);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimRadius:
      AEC_DISPATCH (AECCUImpColDimRadius);
      break;
    case DWG_AEC_TYPE_AECCUImpColDimension:
      AEC_DISPATCH (AECCUImpColDimension);
      break;
    case DWG_AEC_TYPE_AECCUImpColEllipArc2d:
      AEC_DISPATCH (AECCUImpColEllipArc2d);
      break;
    case DWG_AEC_TYPE_AECCUImpColGeometry:
      AEC_DISPATCH (AECCUImpColGeometry);
      break;
    case DWG_AEC_TYPE_AECCUImpColLayoutData:
      AEC_DISPATCH (AECCUImpColLayoutData);
      break;
    case DWG_AEC_TYPE_AECCUImpColLine2d:
      AEC_DISPATCH (AECCUImpColLine2d);
      break;
    case DWG_AEC_TYPE_AECCUImpColModAdd:
      AEC_DISPATCH (AECCUImpColModAdd);
      break;
    case DWG_AEC_TYPE_AECCUImpColModCutPlane:
      AEC_DISPATCH (AECCUImpColModCutPlane);
      break;
    case DWG_AEC_TYPE_AECCUImpColModExtrusion:
      AEC_DISPATCH (AECCUImpColModExtrusion);
      break;
    case DWG_AEC_TYPE_AECCUImpColModGroup:
      AEC_DISPATCH (AECCUImpColModGroup);
      break;
    case DWG_AEC_TYPE_AECCUImpColModPath:
      AEC_DISPATCH (AECCUImpColModPath);
      break;
    case DWG_AEC_TYPE_AECCUImpColModSubtract:
      AEC_DISPATCH (AECCUImpColModSubtract);
      break;
    case DWG_AEC_TYPE_AECCUImpColModTransition:
      AEC_DISPATCH (AECCUImpColModTransition);
      break;
    case DWG_AEC_TYPE_AECCUImpColModelDimension:
      AEC_DISPATCH (AECCUImpColModelDimension);
      break;
    case DWG_AEC_TYPE_AECCUImpColModelLimit:
      AEC_DISPATCH (AECCUImpColModelLimit);
      break;
    case DWG_AEC_TYPE_AECCUImpColModifier:
      AEC_DISPATCH (AECCUImpColModifier);
      break;
    case DWG_AEC_TYPE_AECCUImpColObject:
      AEC_DISPATCH (AECCUImpColObject);
      break;
    case DWG_AEC_TYPE_AECCUImpColParameter:
      AEC_DISPATCH (AECCUImpColParameter);
      break;
    case DWG_AEC_TYPE_AECCUImpColPoint2d:
      AEC_DISPATCH (AECCUImpColPoint2d);
      break;
    case DWG_AEC_TYPE_AECCUImpColProfile:
      AEC_DISPATCH (AECCUImpColProfile);
      break;
    case DWG_AEC_TYPE_AECCUImpColWorkPlane:
      AEC_DISPATCH (AECCUImpColWorkPlane);
      break;
    case DWG_AEC_TYPE_AECCUImpColWorkPlaneLimit:
      AEC_DISPATCH (AECCUImpColWorkPlaneLimit);
      break;
    case DWG_AEC_TYPE_AECCUImpColWorkPlaneRef:
      AEC_DISPATCH (AECCUImpColWorkPlaneRef);
      break;
    case DWG_AEC_TYPE_AECCUnicodeContainer:
      AEC_DISPATCH (AECCUnicodeContainer);
      break;
    case DWG_AEC_TYPE_AECCUnknownGroupData:
      AEC_DISPATCH (AECCUnknownGroupData);
      break;
    case DWG_AEC_TYPE_AECCVAArcPoint:
      AEC_DISPATCH (AECCVAArcPoint);
      break;
    case DWG_AEC_TYPE_AECCVAArcPointImp:
      AEC_DISPATCH (AECCVAArcPointImp);
      break;
    case DWG_AEC_TYPE_AECCVAArcRadius:
      AEC_DISPATCH (AECCVAArcRadius);
      break;
    case DWG_AEC_TYPE_AECCVAArcRadiusImp:
      AEC_DISPATCH (AECCVAArcRadiusImp);
      break;
    case DWG_AEC_TYPE_AECCVAAsymmetricParabola:
      AEC_DISPATCH (AECCVAAsymmetricParabola);
      break;
    case DWG_AEC_TYPE_AECCVAAsymmetricParabolaImp:
      AEC_DISPATCH (AECCVAAsymmetricParabolaImp);
      break;
    case DWG_AEC_TYPE_AECCVABaseCurve:
      AEC_DISPATCH (AECCVABaseCurve);
      break;
    case DWG_AEC_TYPE_AECCVACircularCurve:
      AEC_DISPATCH (AECCVACircularCurve);
      break;
    case DWG_AEC_TYPE_AECCVACircularCurve3ThroughPt:
      AEC_DISPATCH (AECCVACircularCurve3ThroughPt);
      break;
    case DWG_AEC_TYPE_AECCVACircularCurve3ThroughPtImp:
      AEC_DISPATCH (AECCVACircularCurve3ThroughPtImp);
      break;
    case DWG_AEC_TYPE_AECCVACircularCurveImp:
      AEC_DISPATCH (AECCVACircularCurveImp);
      break;
    case DWG_AEC_TYPE_AECCVACurve:
      AEC_DISPATCH (AECCVACurve);
      break;
    case DWG_AEC_TYPE_AECCVACurve2PtGrade:
      AEC_DISPATCH (AECCVACurve2PtGrade);
      break;
    case DWG_AEC_TYPE_AECCVACurve2PtGradeImp:
      AEC_DISPATCH (AECCVACurve2PtGradeImp);
      break;
    case DWG_AEC_TYPE_AECCVACurve2PtPar:
      AEC_DISPATCH (AECCVACurve2PtPar);
      break;
    case DWG_AEC_TYPE_AECCVACurve2PtParImp:
      AEC_DISPATCH (AECCVACurve2PtParImp);
      break;
    case DWG_AEC_TYPE_AECCVACurve3Pt:
      AEC_DISPATCH (AECCVACurve3Pt);
      break;
    case DWG_AEC_TYPE_AECCVACurve3PtImp:
      AEC_DISPATCH (AECCVACurve3PtImp);
      break;
    case DWG_AEC_TYPE_AECCVACurveFreeBase:
      AEC_DISPATCH (AECCVACurveFreeBase);
      break;
    case DWG_AEC_TYPE_AECCVACurveFreeBaseImp:
      AEC_DISPATCH (AECCVACurveFreeBaseImp);
      break;
    case DWG_AEC_TYPE_AECCVACurveFreeKValue:
      AEC_DISPATCH (AECCVACurveFreeKValue);
      break;
    case DWG_AEC_TYPE_AECCVACurveFreeLength:
      AEC_DISPATCH (AECCVACurveFreeLength);
      break;
    case DWG_AEC_TYPE_AECCVACurveFreePoint:
      AEC_DISPATCH (AECCVACurveFreePoint);
      break;
    case DWG_AEC_TYPE_AECCVACurveFreePointImp:
      AEC_DISPATCH (AECCVACurveFreePointImp);
      break;
    case DWG_AEC_TYPE_AECCVACurveFreeRadius:
      AEC_DISPATCH (AECCVACurveFreeRadius);
      break;
    case DWG_AEC_TYPE_AECCVACurveFromEntParam:
      AEC_DISPATCH (AECCVACurveFromEntParam);
      break;
    case DWG_AEC_TYPE_AECCVACurveFromEntParamImp:
      AEC_DISPATCH (AECCVACurveFromEntParamImp);
      break;
    case DWG_AEC_TYPE_AECCVACurveFromEntPointGrade:
      AEC_DISPATCH (AECCVACurveFromEntPointGrade);
      break;
    case DWG_AEC_TYPE_AECCVACurveFromEntPointGradeImp:
      AEC_DISPATCH (AECCVACurveFromEntPointGradeImp);
      break;
    case DWG_AEC_TYPE_AECCVACurveImp:
      AEC_DISPATCH (AECCVACurveImp);
      break;
    case DWG_AEC_TYPE_AECCVACurveImp_Curve2009Data:
      AEC_DISPATCH (AECCVACurveImp_Curve2009Data);
      break;
    case DWG_AEC_TYPE_AECCVAEntity:
      AEC_DISPATCH (AECCVAEntity);
      break;
    case DWG_AEC_TYPE_AECCVAEntityImp:
      AEC_DISPATCH (AECCVAEntityImp);
      break;
    case DWG_AEC_TYPE_AECCVAHighLowPointArc:
      AEC_DISPATCH (AECCVAHighLowPointArc);
      break;
    case DWG_AEC_TYPE_AECCVAHighLowPointArcImp:
      AEC_DISPATCH (AECCVAHighLowPointArcImp);
      break;
    case DWG_AEC_TYPE_AECCVAHighLowPointParabola:
      AEC_DISPATCH (AECCVAHighLowPointParabola);
      break;
    case DWG_AEC_TYPE_AECCVAHighLowPointParabolaImp:
      AEC_DISPATCH (AECCVAHighLowPointParabolaImp);
      break;
    case DWG_AEC_TYPE_AECCVATangent:
      AEC_DISPATCH (AECCVATangent);
      break;
    case DWG_AEC_TYPE_AECCVATangent2Pt:
      AEC_DISPATCH (AECCVATangent2Pt);
      break;
    case DWG_AEC_TYPE_AECCVATangent2PtImp:
      AEC_DISPATCH (AECCVATangent2PtImp);
      break;
    case DWG_AEC_TYPE_AECCVATangentFree:
      AEC_DISPATCH (AECCVATangentFree);
      break;
    case DWG_AEC_TYPE_AECCVATangentThrPt:
      AEC_DISPATCH (AECCVATangentThrPt);
      break;
    case DWG_AEC_TYPE_AECCVATangentThrPtImp:
      AEC_DISPATCH (AECCVATangentThrPtImp);
      break;
    case DWG_AEC_TYPE_AECCVAUnkEntity:
      AEC_DISPATCH (AECCVAUnkEntity);
      break;
    case DWG_AEC_TYPE_AECCVAUnkEntityImp:
      AEC_DISPATCH (AECCVAUnkEntityImp);
      break;
    case DWG_AEC_TYPE_AECCVariant:
      AEC_DISPATCH (AECCVariant);
      break;
    case DWG_AEC_TYPE_AECCVariant1:
      AEC_DISPATCH (AECCVariant1);
      break;
    case DWG_AEC_TYPE_AECCVariant2:
      AEC_DISPATCH (AECCVariant2);
      break;
    case DWG_AEC_TYPE_AECCVariantArray:
      AEC_DISPATCH (AECCVariantArray);
      break;
    case DWG_AEC_TYPE_AECCVariantExpression:
      AEC_DISPATCH (AECCVariantExpression);
      break;
    case DWG_AEC_TYPE_AECCWatershed:
      AEC_DISPATCH (AECCWatershed);
      break;
    case DWG_AEC_TYPE_AECCWatershedBPoint:
      AEC_DISPATCH (AECCWatershedBPoint);
      break;
    case DWG_AEC_TYPE_AECCWatershedBSegment:
      AEC_DISPATCH (AECCWatershedBSegment);
      break;
    case DWG_AEC_TYPE_AECCWatershedDepression:
      AEC_DISPATCH (AECCWatershedDepression);
      break;
    case DWG_AEC_TYPE_AECCWatershedFlatArea:
      AEC_DISPATCH (AECCWatershedFlatArea);
      break;
    case DWG_AEC_TYPE_AECCWatershedMultiDrain:
      AEC_DISPATCH (AECCWatershedMultiDrain);
      break;
    case DWG_AEC_TYPE_AECCWatershedMultiDrainNotch:
      AEC_DISPATCH (AECCWatershedMultiDrainNotch);
      break;
    case DWG_AEC_TYPE_AECCWatershedOffset:
      AEC_DISPATCH (AECCWatershedOffset);
      break;
    case DWG_AEC_TYPE_AECCXRefHeader:
      AEC_DISPATCH (AECCXRefHeader);
      break;
    default:
      break;
    }
  return error;
}

#include "aecc.spec"

#ifdef AECC_PLUGIN

/* The entries of the aecc plugin, one per action: dwg_decode_AECC,
   dwg_encode_AECC, ... They dispatch by the type of the object. */
#  undef DWG_ENTITY
#  undef DWG_OBJECT
#  define DWG_ENTITY(token)                                                   \
    case DWG_TYPE_##token:                                                    \
      return DWG_FUNC_N (ACTION, token) (dat, obj);
#  define DWG_OBJECT(token) DWG_ENTITY (token)

EXPORT int DWG_FUNC_N (ACTION, AECC) (Bit_Chain *restrict dat,
                                      Dwg_Object *restrict obj);
EXPORT int
DWG_FUNC_N (ACTION, AECC) (Bit_Chain *restrict dat, Dwg_Object *restrict obj)
{
#  ifdef IS_FREE
  /* the versions of the dwg, for the common data */
  pdat = *dat;
#  endif
  switch (obj->fixedtype)
    {
#  include "aecc.inc"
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
EXPORT int DWG_PRIVATE_N (ACTION, AECC) (Bit_Chain *restrict dat,
                                         Dwg_Object *restrict obj);
EXPORT int
DWG_PRIVATE_N (ACTION, AECC) (Bit_Chain *restrict dat,
                              Dwg_Object *restrict obj)
{
  pdat = *dat;
  switch (obj->fixedtype)
    {
#    include "aecc.inc"
    default:
      break;
    }
  return DWG_ERR_UNHANDLEDCLASS;
}
#  endif

#  ifdef IS_DECODER
/* The plugin must be of the same libredwg */
EXPORT unsigned long dwg_abi_AECC (void);
EXPORT unsigned long
dwg_abi_AECC (void)
{
  return DWG_PLUGIN_ABI;
}
#  endif

#endif /* AECC_PLUGIN */
// clang-format on
