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
 * dwg-aecc.h: the structs of the AECC classes, Civil 3D.
 * A part of dwg.h, which includes it.
 * written by Reini Urban
 */

#ifndef DWG_H
#  include "dwg.h"
#elif !defined DWG_AECC_H
#  define DWG_AECC_H

/* Start of the AECC classes */
/* AECC: Civil 3D, with the ODA Civil names.
   The classes extend the AEC classes of dwg-aec.h: the types of the owned
   implementation objects continue the Dwg_AEC_Type, and with a Civil 3D
   version.
   Generated from the Aecc*.tx modules. */

typedef enum DWG_AECC_TYPE
{
  DWG_AEC_TYPE_AECCAlignmentCantCriticalStation = DWG_AEC_TYPE_MAX + 1,
  DWG_AEC_TYPE_AECCAlignmentCrossSlope,
  DWG_AEC_TYPE_AECCAlignmentCurve,
  DWG_AEC_TYPE_AECCAlignmentCurveData,
  DWG_AEC_TYPE_AECCAlignmentCurveData_Cant,
  DWG_AEC_TYPE_AECCAlignmentCurveDetails,
  DWG_AEC_TYPE_AECCAlignmentCurveDetails_SuperelevationCriteriaInfo,
  DWG_AEC_TYPE_AECCAlignmentCurveDetails_UnknownSECriteriaData,
  DWG_AEC_TYPE_AECCAlignmentCurveGeometry,
  DWG_AEC_TYPE_AECCAlignmentCurveLabel,
  DWG_AEC_TYPE_AECCAlignmentCurveStationData,
  DWG_AEC_TYPE_AECCAlignmentDesignSpeed,
  DWG_AEC_TYPE_AECCAlignmentDesignSpeedLabel,
  DWG_AEC_TYPE_AECCAlignmentEntity,
  DWG_AEC_TYPE_AECCAlignmentEntityIndex,
  DWG_AEC_TYPE_AECCAlignmentGeometryPointLabel,
  DWG_AEC_TYPE_AECCAlignmentLabelData,
  DWG_AEC_TYPE_AECCAlignmentLabelItem,
  DWG_AEC_TYPE_AECCAlignmentLabelOffset,
  DWG_AEC_TYPE_AECCAlignmentLabelOffsetInt,
  DWG_AEC_TYPE_AECCAlignmentLineLabel,
  DWG_AEC_TYPE_AECCAlignmentMajorStationLabel,
  DWG_AEC_TYPE_AECCAlignmentMaskingRegion,
  DWG_AEC_TYPE_AECCAlignmentMaskingRegion_UnkData02,
  DWG_AEC_TYPE_AECCAlignmentMinorStationLabel,
  DWG_AEC_TYPE_AECCAlignmentSECriteriaProps,
  DWG_AEC_TYPE_AECCAlignmentSECriticalStation,
  DWG_AEC_TYPE_AECCAlignmentSEData,
  DWG_AEC_TYPE_AECCAlignmentSELane,
  DWG_AEC_TYPE_AECCAlignmentSELimits,
  DWG_AEC_TYPE_AECCAlignmentSEParameter,
  DWG_AEC_TYPE_AECCAlignmentSegmentLabel,
  DWG_AEC_TYPE_AECCAlignmentSegmentLabelData,
  DWG_AEC_TYPE_AECCAlignmentSpiralLabel,
  DWG_AEC_TYPE_AECCAlignmentStationEquationLabel,
  DWG_AEC_TYPE_AECCAlignmentStationEquations,
  DWG_AEC_TYPE_AECCAlignmentSuperElevation,
  DWG_AEC_TYPE_AECCAlignmentTangentIntersectionLabel,
  DWG_AEC_TYPE_AECCAlignmentUnkSubObj,
  DWG_AEC_TYPE_AECCAlignmentUnkSubObj2,
  DWG_AEC_TYPE_AECCAlignmentUnkSubObj3,
  DWG_AEC_TYPE_AECCAlignmentUnkSubObj4,
  DWG_AEC_TYPE_AECCAlignmentUnkSubObj5,
  DWG_AEC_TYPE_AECCAssemblyGroup,
  DWG_AEC_TYPE_AECCAssemblyGroupEntry,
  DWG_AEC_TYPE_AECCAssemblyOffsetNode,
  DWG_AEC_TYPE_AECCBFParabola,
  DWG_AEC_TYPE_AECCBFParabolaImp,
  DWG_AEC_TYPE_AECCBFVAlignFixedParabola,
  DWG_AEC_TYPE_AECCBFVAlignFixedParabolaImp,
  DWG_AEC_TYPE_AECCBFVAlignFloatParabola,
  DWG_AEC_TYPE_AECCBFVAlignFloatParabolaImp,
  DWG_AEC_TYPE_AECCBaseLabelTraits,
  DWG_AEC_TYPE_AECCBinaryData,
  DWG_AEC_TYPE_AECCBinaryDataString,
  DWG_AEC_TYPE_AECCBridgeProjectionInfo,
  DWG_AEC_TYPE_AECCCornerRadiusAlignmentData,
  DWG_AEC_TYPE_AECCCorridorBaseline,
  DWG_AEC_TYPE_AECCCorridorFeatureCollection,
  DWG_AEC_TYPE_AECCCorridorFeatureItem,
  DWG_AEC_TYPE_AECCCorridorFeatureStyle,
  DWG_AEC_TYPE_AECCCorridorItem,
  DWG_AEC_TYPE_AECCCorridorItem_AngularCorrection,
  DWG_AEC_TYPE_AECCCorridorOffsetData,
  DWG_AEC_TYPE_AECCCorridorPart,
  DWG_AEC_TYPE_AECCCorridorRegion,
  DWG_AEC_TYPE_AECCCorridorSlopePattern,
  DWG_AEC_TYPE_AECCCorridorSlopePattern_FeatureLineInfo,
  DWG_AEC_TYPE_AECCCorridorStation,
  DWG_AEC_TYPE_AECCDbAlignStnLabelsDlgTemplate,
  DWG_AEC_TYPE_AECCDbAlignment,
  DWG_AEC_TYPE_AECCDbAlignmentCantLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentCurveLabel,
  DWG_AEC_TYPE_AECCDbAlignmentDesignCheckSet,
  DWG_AEC_TYPE_AECCDbAlignmentDesignSpeedLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentGeomPointLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentIndexedPILabel,
  DWG_AEC_TYPE_AECCDbAlignmentLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentMinorStationLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentPILabel,
  DWG_AEC_TYPE_AECCDbAlignmentPILabeling,
  DWG_AEC_TYPE_AECCDbAlignmentParcelNode,
  DWG_AEC_TYPE_AECCDbAlignmentSpiralLabel,
  DWG_AEC_TYPE_AECCDbAlignmentStaEquLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentStationLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentStyle,
  DWG_AEC_TYPE_AECCDbAlignmentSuperelevationLabeling,
  DWG_AEC_TYPE_AECCDbAlignmentTable,
  DWG_AEC_TYPE_AECCDbAlignmentTangentLabel,
  DWG_AEC_TYPE_AECCDbAlignmentVAGeomPointLabeling,
  DWG_AEC_TYPE_AECCDbAnnotation,
  DWG_AEC_TYPE_AECCDbAppurtenance,
  DWG_AEC_TYPE_AECCDbAppurtenanceLabel,
  DWG_AEC_TYPE_AECCDbAppurtenanceProfileLabel,
  DWG_AEC_TYPE_AECCDbAppurtenanceStyle,
  DWG_AEC_TYPE_AECCDbAssembly,
  DWG_AEC_TYPE_AECCDbAssemblyStyle,
  DWG_AEC_TYPE_AECCDbAutoCorridorFeatureLine,
  DWG_AEC_TYPE_AECCDbAutoFeatureLabeling,
  DWG_AEC_TYPE_AECCDbAutoFeatureLine,
  DWG_AEC_TYPE_AECCDbBandStyleSetData,
  DWG_AEC_TYPE_AECCDbBuildingElementCol,
  DWG_AEC_TYPE_AECCDbBuildingSite,
  DWG_AEC_TYPE_AECCDbBuildingSiteStyle,
  DWG_AEC_TYPE_AECCDbCFDBBoundedVolume,
  DWG_AEC_TYPE_AECCDbCFDBData,
  DWG_AEC_TYPE_AECCDbCFDBVolumeSet,
  DWG_AEC_TYPE_AECCDbCFDBVolumeSurface,
  DWG_AEC_TYPE_AECCDbCSVGrid,
  DWG_AEC_TYPE_AECCDbCSVViewportConfig,
  DWG_AEC_TYPE_AECCDbCantBandLabeling,
  DWG_AEC_TYPE_AECCDbCantDiagram,
  DWG_AEC_TYPE_AECCDbCatchmentArea,
  DWG_AEC_TYPE_AECCDbCatchmentAreaGroup,
  DWG_AEC_TYPE_AECCDbCatchmentAreaGroups,
  DWG_AEC_TYPE_AECCDbCatchmentAreaLabel,
  DWG_AEC_TYPE_AECCDbCatchmentAreaStyle,
  DWG_AEC_TYPE_AECCDbCivilViewportConfig,
  DWG_AEC_TYPE_AECCDbClassFolderNode,
  DWG_AEC_TYPE_AECCDbClassNode,
  DWG_AEC_TYPE_AECCDbCogoBandLabeling,
  DWG_AEC_TYPE_AECCDbCogoPoint,
  DWG_AEC_TYPE_AECCDbCorridor,
  DWG_AEC_TYPE_AECCDbCorridorStyle,
  DWG_AEC_TYPE_AECCDbCrossingPipeProfileLabel,
  DWG_AEC_TYPE_AECCDbCrossingPressurePipeProfileLabel,
  DWG_AEC_TYPE_AECCDbCurveScheduleTable,
  DWG_AEC_TYPE_AECCDbDictRecord,
  DWG_AEC_TYPE_AECCDbDispRep,
  DWG_AEC_TYPE_AECCDbDispRepAppurtenance,
  DWG_AEC_TYPE_AECCDbDispRepAppurtenanceCSV,
  DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLine,
  DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLineProfile,
  DWG_AEC_TYPE_AECCDbDispRepAutoCorridorFeatureLineSection,
  DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLine,
  DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineCSV,
  DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineProfile,
  DWG_AEC_TYPE_AECCDbDispRepAutoFeatureLineSection,
  DWG_AEC_TYPE_AECCDbDispRepBSUtilConnector,
  DWG_AEC_TYPE_AECCDbDispRepBuildingSite,
  DWG_AEC_TYPE_AECCDbDispRepCSVStationSlider,
  DWG_AEC_TYPE_AECCDbDispRepCantDiagram,
  DWG_AEC_TYPE_AECCDbDispRepCatchmentArea,
  DWG_AEC_TYPE_AECCDbDispRepFeatureLine,
  DWG_AEC_TYPE_AECCDbDispRepFeatureLineCSV,
  DWG_AEC_TYPE_AECCDbDispRepFeatureLineProfile,
  DWG_AEC_TYPE_AECCDbDispRepFeatureLineSection,
  DWG_AEC_TYPE_AECCDbDispRepFitting,
  DWG_AEC_TYPE_AECCDbDispRepFittingCSV,
  DWG_AEC_TYPE_AECCDbDispRepGrading,
  DWG_AEC_TYPE_AECCDbDispRepGraph,
  DWG_AEC_TYPE_AECCDbDispRepGraphCrossSection,
  DWG_AEC_TYPE_AECCDbDispRepGraphMassHaulView,
  DWG_AEC_TYPE_AECCDbDispRepGraphProfile,
  DWG_AEC_TYPE_AECCDbDispRepGraphProfileNetworkPart,
  DWG_AEC_TYPE_AECCDbDispRepGraphProfilePressurePart,
  DWG_AEC_TYPE_AECCDbDispRepHydroRegion,
  DWG_AEC_TYPE_AECCDbDispRepInterference,
  DWG_AEC_TYPE_AECCDbDispRepInterferenceCSV,
  DWG_AEC_TYPE_AECCDbDispRepInterferenceCheck,
  DWG_AEC_TYPE_AECCDbDispRepIntersection,
  DWG_AEC_TYPE_AECCDbDispRepMassHaulLine,
  DWG_AEC_TYPE_AECCDbDispRepMatchLine,
  DWG_AEC_TYPE_AECCDbDispRepMaterialSection,
  DWG_AEC_TYPE_AECCDbDispRepNetwork,
  DWG_AEC_TYPE_AECCDbDispRepPipe,
  DWG_AEC_TYPE_AECCDbDispRepPipeCSV,
  DWG_AEC_TYPE_AECCDbDispRepPressurePartCSV,
  DWG_AEC_TYPE_AECCDbDispRepPressurePipe,
  DWG_AEC_TYPE_AECCDbDispRepPressurePipeCSV,
  DWG_AEC_TYPE_AECCDbDispRepPressurePipeNetwork,
  DWG_AEC_TYPE_AECCDbDispRepProfileCrossing,
  DWG_AEC_TYPE_AECCDbDispRepProfileProjection,
  DWG_AEC_TYPE_AECCDbDispRepQuantityTakeoffAggregateTable,
  DWG_AEC_TYPE_AECCDbDispRepRehabWarningMarker,
  DWG_AEC_TYPE_AECCDbDispRepSampleLine,
  DWG_AEC_TYPE_AECCDbDispRepSampleLineGroup,
  DWG_AEC_TYPE_AECCDbDispRepSection,
  DWG_AEC_TYPE_AECCDbDispRepSectionCorridor,
  DWG_AEC_TYPE_AECCDbDispRepSectionPipeNetwork,
  DWG_AEC_TYPE_AECCDbDispRepSectionPressurePipeNetwork,
  DWG_AEC_TYPE_AECCDbDispRepSectionProjection,
  DWG_AEC_TYPE_AECCDbDispRepSectionViewQuantityTakeoffTable,
  DWG_AEC_TYPE_AECCDbDispRepSheet,
  DWG_AEC_TYPE_AECCDbDispRepStructure,
  DWG_AEC_TYPE_AECCDbDispRepStructureCSV,
  DWG_AEC_TYPE_AECCDbDispRepSuperelevationDiagram,
  DWG_AEC_TYPE_AECCDbDispRepSurface,
  DWG_AEC_TYPE_AECCDbDispRepSurfaceGrid,
  DWG_AEC_TYPE_AECCDbDispRepSurfaceGridCSV,
  DWG_AEC_TYPE_AECCDbDispRepSurfaceTin,
  DWG_AEC_TYPE_AECCDbDispRepSurfaceTinCSV,
  DWG_AEC_TYPE_AECCDbDispRepVAlignment,
  DWG_AEC_TYPE_AECCDbDispRepVAlignmentCSV,
  DWG_AEC_TYPE_AECCDbDispRepViewFrame,
  DWG_AEC_TYPE_AECCDbDistanceBandLabeling,
  DWG_AEC_TYPE_AECCDbEntity,
  DWG_AEC_TYPE_AECCDbExternalDataReference,
  DWG_AEC_TYPE_AECCDbExternalDataReferencesNode,
  DWG_AEC_TYPE_AECCDbFace,
  DWG_AEC_TYPE_AECCDbFaceScheduleTable,
  DWG_AEC_TYPE_AECCDbFeature,
  DWG_AEC_TYPE_AECCDbFeatureLabel,
  DWG_AEC_TYPE_AECCDbFeatureLine,
  DWG_AEC_TYPE_AECCDbFeatureLineStyle,
  DWG_AEC_TYPE_AECCDbFeatureStyle,
  DWG_AEC_TYPE_AECCDbFitting,
  DWG_AEC_TYPE_AECCDbFittingLabel,
  DWG_AEC_TYPE_AECCDbFittingProfileLabel,
  DWG_AEC_TYPE_AECCDbFittingStyle,
  DWG_AEC_TYPE_AECCDbFlowSegmentLabel,
  DWG_AEC_TYPE_AECCDbFormatManagerObject,
  DWG_AEC_TYPE_AECCDbGeneralLabel,
  DWG_AEC_TYPE_AECCDbGeo,
  DWG_AEC_TYPE_AECCDbGeo_aec,
  DWG_AEC_TYPE_AECCDbGrading,
  DWG_AEC_TYPE_AECCDbGradingCriteria,
  DWG_AEC_TYPE_AECCDbGradingCriteriaSet,
  DWG_AEC_TYPE_AECCDbGradingGroup,
  DWG_AEC_TYPE_AECCDbGradingStyle,
  DWG_AEC_TYPE_AECCDbGraph,
  DWG_AEC_TYPE_AECCDbGraphBandStyleSet,
  DWG_AEC_TYPE_AECCDbGraphCrossSection,
  DWG_AEC_TYPE_AECCDbGraphMassHaulView,
  DWG_AEC_TYPE_AECCDbGraphProfile,
  DWG_AEC_TYPE_AECCDbGraphProfileBandStyleSet,
  DWG_AEC_TYPE_AECCDbGraphProfileNetworkPart,
  DWG_AEC_TYPE_AECCDbGraphProfilePressurePart,
  DWG_AEC_TYPE_AECCDbGraphProfileStylePipeNetworkBand,
  DWG_AEC_TYPE_AECCDbGraphProfileStylePressureNetworkBand,
  DWG_AEC_TYPE_AECCDbGraphSectionBandStyleSet,
  DWG_AEC_TYPE_AECCDbGraphStyle,
  DWG_AEC_TYPE_AECCDbGraphStyleBands,
  DWG_AEC_TYPE_AECCDbGraphStyleCant,
  DWG_AEC_TYPE_AECCDbGraphStyleCantBands,
  DWG_AEC_TYPE_AECCDbGraphStyleCogoBands,
  DWG_AEC_TYPE_AECCDbGraphStyleCrossSection,
  DWG_AEC_TYPE_AECCDbGraphStyleHorGeometryBands,
  DWG_AEC_TYPE_AECCDbGraphStyleMassHaulView,
  DWG_AEC_TYPE_AECCDbGraphStyleProfile,
  DWG_AEC_TYPE_AECCDbGraphStyleProfileBands,
  DWG_AEC_TYPE_AECCDbGraphStyleProfileDataBands,
  DWG_AEC_TYPE_AECCDbGraphStyleRoadDesignBands,
  DWG_AEC_TYPE_AECCDbGraphStyleSectionBands,
  DWG_AEC_TYPE_AECCDbGraphStyleSectionDataBands,
  DWG_AEC_TYPE_AECCDbGraphStyleSectionRoadSurfaceBands,
  DWG_AEC_TYPE_AECCDbGraphStyleSectionalDataBands,
  DWG_AEC_TYPE_AECCDbGraphStyleSpeedBands,
  DWG_AEC_TYPE_AECCDbGraphStyleSuperElevationBands,
  DWG_AEC_TYPE_AECCDbGraphStyleSuperelevation,
  DWG_AEC_TYPE_AECCDbGraphStyleTwoAlignsDistanceBands,
  DWG_AEC_TYPE_AECCDbGraphStyleVertGeometryBands,
  DWG_AEC_TYPE_AECCDbHorizontalGeometryBandLabeling,
  DWG_AEC_TYPE_AECCDbImportStormSewerDefaults,
  DWG_AEC_TYPE_AECCDbInterference,
  DWG_AEC_TYPE_AECCDbInterferenceCheck,
  DWG_AEC_TYPE_AECCDbInterferenceStyle,
  DWG_AEC_TYPE_AECCDbInternalPointsAPI,
  DWG_AEC_TYPE_AECCDbIntersection,
  DWG_AEC_TYPE_AECCDbIntersectionBase,
  DWG_AEC_TYPE_AECCDbIntersectionBaseStyle,
  DWG_AEC_TYPE_AECCDbIntersectionLocationLabel,
  DWG_AEC_TYPE_AECCDbIntersectionStyle,
  DWG_AEC_TYPE_AECCDbLabel,
  DWG_AEC_TYPE_AECCDbLabelNode,
  DWG_AEC_TYPE_AECCDbLabelStyle,
  DWG_AEC_TYPE_AECCDbLabelStyleBlock,
  DWG_AEC_TYPE_AECCDbLabelStyleCollector,
  DWG_AEC_TYPE_AECCDbLabelStyleCollector_Component,
  DWG_AEC_TYPE_AECCDbLabelStyleRadialLine,
  DWG_AEC_TYPE_AECCDbLabelStyleText,
  DWG_AEC_TYPE_AECCDbLabelStyleTextIterator,
  DWG_AEC_TYPE_AECCDbLabelStyleTextIteratorCurveOrSpiral,
  DWG_AEC_TYPE_AECCDbLabelStyleTextPropFieldObject,
  DWG_AEC_TYPE_AECCDbLabelStyleTick,
  DWG_AEC_TYPE_AECCDbLabelStyleVectorArrow,
  DWG_AEC_TYPE_AECCDbLabeling,
  DWG_AEC_TYPE_AECCDbLegendScheduleTable,
  DWG_AEC_TYPE_AECCDbLegendScheduleTableStyle,
  DWG_AEC_TYPE_AECCDbLocalCoordSys,
  DWG_AEC_TYPE_AECCDbLotLine,
  DWG_AEC_TYPE_AECCDbLotLineScheduleTable,
  DWG_AEC_TYPE_AECCDbMapcheck,
  DWG_AEC_TYPE_AECCDbMarkerStyle,
  DWG_AEC_TYPE_AECCDbMarkerStyleBlockMap,
  DWG_AEC_TYPE_AECCDbMassHaulLine,
  DWG_AEC_TYPE_AECCDbMassHaulLineStyle,
  DWG_AEC_TYPE_AECCDbMatchLine,
  DWG_AEC_TYPE_AECCDbMatchLineLabeling,
  DWG_AEC_TYPE_AECCDbMatchLineStyle,
  DWG_AEC_TYPE_AECCDbMaterialSection,
  DWG_AEC_TYPE_AECCDbMaterialStyle,
  DWG_AEC_TYPE_AECCDbNameTemplatesNode,
  DWG_AEC_TYPE_AECCDbNameTemplatesRoot,
  DWG_AEC_TYPE_AECCDbNetwork,
  DWG_AEC_TYPE_AECCDbNetworkBase,
  DWG_AEC_TYPE_AECCDbNetworkCatalogDef,
  DWG_AEC_TYPE_AECCDbNetworkPart,
  DWG_AEC_TYPE_AECCDbNetworkPartConnector,
  DWG_AEC_TYPE_AECCDbNetworkPartDef,
  DWG_AEC_TYPE_AECCDbNetworkPartRules,
  DWG_AEC_TYPE_AECCDbNetworkPipeRunsDataObject,
  DWG_AEC_TYPE_AECCDbNetworkPipeRunsDataObject_VariantBucket,
  DWG_AEC_TYPE_AECCDbNetworkRule,
  DWG_AEC_TYPE_AECCDbNetworkState,
  DWG_AEC_TYPE_AECCDbNoteLabel,
  DWG_AEC_TYPE_AECCDbObject,
  DWG_AEC_TYPE_AECCDbObjectIdNotificationData,
  DWG_AEC_TYPE_AECCDbOffsetAlignmentInfo,
  DWG_AEC_TYPE_AECCDbOffsetElevLabel,
  DWG_AEC_TYPE_AECCDbPG,
  DWG_AEC_TYPE_AECCDbParcelFaceLabel,
  DWG_AEC_TYPE_AECCDbParcelNode,
  DWG_AEC_TYPE_AECCDbParcelSegmentLabel,
  DWG_AEC_TYPE_AECCDbParcelSegmentTable,
  DWG_AEC_TYPE_AECCDbParcelStyle,
  DWG_AEC_TYPE_AECCDbPartFamilyItem,
  DWG_AEC_TYPE_AECCDbPartList,
  DWG_AEC_TYPE_AECCDbPartProfileLabel,
  DWG_AEC_TYPE_AECCDbPartPropertyMappings,
  DWG_AEC_TYPE_AECCDbPartSectionLabel,
  DWG_AEC_TYPE_AECCDbPartSizeFilter,
  DWG_AEC_TYPE_AECCDbPipe,
  DWG_AEC_TYPE_AECCDbPipeAndStructureTable,
  DWG_AEC_TYPE_AECCDbPipeLabel,
  DWG_AEC_TYPE_AECCDbPipeNetworkBandLabeling,
  DWG_AEC_TYPE_AECCDbPipeProfileLabel,
  DWG_AEC_TYPE_AECCDbPipeProfileLabelBase,
  DWG_AEC_TYPE_AECCDbPipeRules,
  DWG_AEC_TYPE_AECCDbPipeSectionLabel,
  DWG_AEC_TYPE_AECCDbPipeStyle,
  DWG_AEC_TYPE_AECCDbPipeStyleBase,
  DWG_AEC_TYPE_AECCDbPipeStyleExtension,
  DWG_AEC_TYPE_AECCDbPointCloudData,
  DWG_AEC_TYPE_AECCDbPointCloudDataImpl,
  DWG_AEC_TYPE_AECCDbPointCloudStyle,
  DWG_AEC_TYPE_AECCDbPointDescKey2,
  DWG_AEC_TYPE_AECCDbPointDescKeySet,
  DWG_AEC_TYPE_AECCDbPointDescKeySetsNode,
  DWG_AEC_TYPE_AECCDbPointGroup,
  DWG_AEC_TYPE_AECCDbPointGroupsNode,
  DWG_AEC_TYPE_AECCDbPointScheduleTable,
  DWG_AEC_TYPE_AECCDbPointStyle,
  DWG_AEC_TYPE_AECCDbPointsNode,
  DWG_AEC_TYPE_AECCDbPressureNetworkBandLabeling,
  DWG_AEC_TYPE_AECCDbPressurePart,
  DWG_AEC_TYPE_AECCDbPressurePartLabel,
  DWG_AEC_TYPE_AECCDbPressurePartList,
  DWG_AEC_TYPE_AECCDbPressurePartProfileLabel,
  DWG_AEC_TYPE_AECCDbPressurePartSectionLabel,
  DWG_AEC_TYPE_AECCDbPressurePartTable,
  DWG_AEC_TYPE_AECCDbPressurePipe,
  DWG_AEC_TYPE_AECCDbPressurePipeLabel,
  DWG_AEC_TYPE_AECCDbPressurePipeNetwork,
  DWG_AEC_TYPE_AECCDbPressurePipeProfileLabel,
  DWG_AEC_TYPE_AECCDbPressurePipeProfileLabelBase,
  DWG_AEC_TYPE_AECCDbPressurePipeSectionLabel,
  DWG_AEC_TYPE_AECCDbPressurePipeStyle,
  DWG_AEC_TYPE_AECCDbProfileBandLabeling,
  DWG_AEC_TYPE_AECCDbProfileBandStyleSetData,
  DWG_AEC_TYPE_AECCDbProfileCrossing,
  DWG_AEC_TYPE_AECCDbProfileCrossingLabel,
  DWG_AEC_TYPE_AECCDbProfileDataBandLabeling,
  DWG_AEC_TYPE_AECCDbProfileProjection,
  DWG_AEC_TYPE_AECCDbProfileProjectionLabel,
  DWG_AEC_TYPE_AECCDbProfileSectionEntityStyle,
  DWG_AEC_TYPE_AECCDbProfileViewDepthLabel,
  DWG_AEC_TYPE_AECCDbQuantityTakeoffAggregateTable,
  DWG_AEC_TYPE_AECCDbQuantityTakeoffCriteria,
  DWG_AEC_TYPE_AECCDbQuantityTakeoffCriteria_MaterialDefs,
  DWG_AEC_TYPE_AECCDbQueryStatement,
  DWG_AEC_TYPE_AECCDbReferencedItemHost,
  DWG_AEC_TYPE_AECCDbReferencedStyleCache,
  DWG_AEC_TYPE_AECCDbReferencedStyleInfoHost,
  DWG_AEC_TYPE_AECCDbReferencedStyleInfoIndex,
  DWG_AEC_TYPE_AECCDbReferencedTemplateHost,
  DWG_AEC_TYPE_AECCDbReferencedTemplateRecordList,
  DWG_AEC_TYPE_AECCDbRegionPersistentReactor,
  DWG_AEC_TYPE_AECCDbRoadwayLinkStyle,
  DWG_AEC_TYPE_AECCDbRoadwayMarkerStyle,
  DWG_AEC_TYPE_AECCDbRoadwayShapeStyle,
  DWG_AEC_TYPE_AECCDbRoadwayState,
  DWG_AEC_TYPE_AECCDbRoadwayStyleSet,
  DWG_AEC_TYPE_AECCDbRoadwayStyleSet_CustomStyles,
  DWG_AEC_TYPE_AECCDbRoadwayStyleSet_Traits,
  DWG_AEC_TYPE_AECCDbRootSettingsNode,
  DWG_AEC_TYPE_AECCDbRuntimeState,
  DWG_AEC_TYPE_AECCDbSampleLine,
  DWG_AEC_TYPE_AECCDbSampleLineGroup,
  DWG_AEC_TYPE_AECCDbSampleLineGroupStyle,
  DWG_AEC_TYPE_AECCDbSampleLineLabeling,
  DWG_AEC_TYPE_AECCDbSampleLineStyle,
  DWG_AEC_TYPE_AECCDbScheduleTable,
  DWG_AEC_TYPE_AECCDbScheduleTableStyle,
  DWG_AEC_TYPE_AECCDbSection,
  DWG_AEC_TYPE_AECCDbSectionBandLabeling,
  DWG_AEC_TYPE_AECCDbSectionBandStyleSetData,
  DWG_AEC_TYPE_AECCDbSectionCorridor,
  DWG_AEC_TYPE_AECCDbSectionCorridorPointLabeling,
  DWG_AEC_TYPE_AECCDbSectionCrossingLabel,
  DWG_AEC_TYPE_AECCDbSectionDataBandLabeling,
  DWG_AEC_TYPE_AECCDbSectionGradeBreakLabeling,
  DWG_AEC_TYPE_AECCDbSectionLabeling,
  DWG_AEC_TYPE_AECCDbSectionLabelsDlgTemplate,
  DWG_AEC_TYPE_AECCDbSectionMinorOffsetLabeling,
  DWG_AEC_TYPE_AECCDbSectionOffsetLabeling,
  DWG_AEC_TYPE_AECCDbSectionPipeNetwork,
  DWG_AEC_TYPE_AECCDbSectionPressurePipeNetwork,
  DWG_AEC_TYPE_AECCDbSectionProjection,
  DWG_AEC_TYPE_AECCDbSectionProjectionLabel,
  DWG_AEC_TYPE_AECCDbSectionSegmentBandLabeling,
  DWG_AEC_TYPE_AECCDbSectionSegmentLabeling,
  DWG_AEC_TYPE_AECCDbSectionStyle,
  DWG_AEC_TYPE_AECCDbSectionViewDepthLabel,
  DWG_AEC_TYPE_AECCDbSectionViewQuantityTakeoffTable,
  DWG_AEC_TYPE_AECCDbSectionalDataBandLabeling,
  DWG_AEC_TYPE_AECCDbSettingsNode,
  DWG_AEC_TYPE_AECCDbSheet,
  DWG_AEC_TYPE_AECCDbSheetStyle,
  DWG_AEC_TYPE_AECCDbSlopePatternStyle,
  DWG_AEC_TYPE_AECCDbSpanningPipeLabel,
  DWG_AEC_TYPE_AECCDbSpanningPipeProfileLabel,
  DWG_AEC_TYPE_AECCDbSpeedBandLabeling,
  DWG_AEC_TYPE_AECCDbStaElevLabel,
  DWG_AEC_TYPE_AECCDbStaOffsetLabel,
  DWG_AEC_TYPE_AECCDbStationFormatStyle,
  DWG_AEC_TYPE_AECCDbStructure,
  DWG_AEC_TYPE_AECCDbStructureLabel,
  DWG_AEC_TYPE_AECCDbStructureProfileLabel,
  DWG_AEC_TYPE_AECCDbStructureRules,
  DWG_AEC_TYPE_AECCDbStructureSectionLabel,
  DWG_AEC_TYPE_AECCDbStructureStyle,
  DWG_AEC_TYPE_AECCDbStyle,
  DWG_AEC_TYPE_AECCDbSubAssemblyStyle,
  DWG_AEC_TYPE_AECCDbSubassembly,
  DWG_AEC_TYPE_AECCDbSuperElevationBandLabeling,
  DWG_AEC_TYPE_AECCDbSuperelevationDiagram,
  DWG_AEC_TYPE_AECCDbSurface,
  DWG_AEC_TYPE_AECCDbSurfaceContourLabeling,
  DWG_AEC_TYPE_AECCDbSurfaceElevLabel,
  DWG_AEC_TYPE_AECCDbSurfaceGrid,
  DWG_AEC_TYPE_AECCDbSurfaceSlopeLabel,
  DWG_AEC_TYPE_AECCDbSurfaceStyle,
  DWG_AEC_TYPE_AECCDbSurfaceTin,
  DWG_AEC_TYPE_AECCDbSvFigure,
  DWG_AEC_TYPE_AECCDbSvFigureLabel,
  DWG_AEC_TYPE_AECCDbSvFigureSegmentLabel,
  DWG_AEC_TYPE_AECCDbSvFigureStyle,
  DWG_AEC_TYPE_AECCDbSvNetwork,
  DWG_AEC_TYPE_AECCDbSvNetworkStyle,
  DWG_AEC_TYPE_AECCDbTagManager,
  DWG_AEC_TYPE_AECCDbTreeNode,
  DWG_AEC_TYPE_AECCDbTreeNodeCloneHelper,
  DWG_AEC_TYPE_AECCDbTrueSectionPipeNetwork,
  DWG_AEC_TYPE_AECCDbUsedPropertySetPathHost,
  DWG_AEC_TYPE_AECCDbUserDefinedAttribute,
  DWG_AEC_TYPE_AECCDbUserDefinedAttributeClassification,
  DWG_AEC_TYPE_AECCDbVAlignFixedArcHLPtInfos,
  DWG_AEC_TYPE_AECCDbVAlignFixedParabolaHLPtInfos,
  DWG_AEC_TYPE_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos,
  DWG_AEC_TYPE_AECCDbVAlignFloatTangentGradeLenInfos,
  DWG_AEC_TYPE_AECCDbVAlignFreeCircleInfos,
  DWG_AEC_TYPE_AECCDbVAlignFreeCurveConstraintLockInfos,
  DWG_AEC_TYPE_AECCDbVAlignFreeParabolaPassPtInfos,
  DWG_AEC_TYPE_AECCDbVAlignNotificationInfos,
  DWG_AEC_TYPE_AECCDbVAlignStnLabelsDlgTemplate,
  DWG_AEC_TYPE_AECCDbVAlignment,
  DWG_AEC_TYPE_AECCDbVAlignmentCrestCurveLabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentDesignCheckSet,
  DWG_AEC_TYPE_AECCDbVAlignmentHAGeomPointLabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentLabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentLineLabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentMinorStationLabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentPVILabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentSagCurveLabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentStationLabeling,
  DWG_AEC_TYPE_AECCDbVAlignmentStyle,
  DWG_AEC_TYPE_AECCDbVAlignmentStyleExtension,
  DWG_AEC_TYPE_AECCDbVerticalGeometryBandLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignment,
  DWG_AEC_TYPE_AECCDbViewAlignmentCSV,
  DWG_AEC_TYPE_AECCDbViewAlignmentCantLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentCurveLabel,
  DWG_AEC_TYPE_AECCDbViewAlignmentDesignSpeedLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentGeomPointLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentIndexedPILabel,
  DWG_AEC_TYPE_AECCDbViewAlignmentMinorStationLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentPILabel,
  DWG_AEC_TYPE_AECCDbViewAlignmentPILabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentSpiralLabel,
  DWG_AEC_TYPE_AECCDbViewAlignmentStaEquLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentStationLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentSuperelevationLabeling,
  DWG_AEC_TYPE_AECCDbViewAlignmentTable,
  DWG_AEC_TYPE_AECCDbViewAlignmentTangentLabel,
  DWG_AEC_TYPE_AECCDbViewAlignmentVAGeomPointLabeling,
  DWG_AEC_TYPE_AECCDbViewAppurtenanceLabel,
  DWG_AEC_TYPE_AECCDbViewAppurtenanceProfileLabel,
  DWG_AEC_TYPE_AECCDbViewAssembly,
  DWG_AEC_TYPE_AECCDbViewCatchmentAreaLabel,
  DWG_AEC_TYPE_AECCDbViewCorridor,
  DWG_AEC_TYPE_AECCDbViewCrossingPipeProfileLabel,
  DWG_AEC_TYPE_AECCDbViewCrossingPressurePipeProfileLabel,
  DWG_AEC_TYPE_AECCDbViewCurveScheduleTable,
  DWG_AEC_TYPE_AECCDbViewFace,
  DWG_AEC_TYPE_AECCDbViewFaceScheduleTable,
  DWG_AEC_TYPE_AECCDbViewFeature,
  DWG_AEC_TYPE_AECCDbViewFeatureLabel,
  DWG_AEC_TYPE_AECCDbViewFittingLabel,
  DWG_AEC_TYPE_AECCDbViewFittingProfileLabel,
  DWG_AEC_TYPE_AECCDbViewFlowSegmentLabel,
  DWG_AEC_TYPE_AECCDbViewFrame,
  DWG_AEC_TYPE_AECCDbViewFrameGroup,
  DWG_AEC_TYPE_AECCDbViewFrameLabeling,
  DWG_AEC_TYPE_AECCDbViewFrameStyle,
  DWG_AEC_TYPE_AECCDbViewGeneralLabel,
  DWG_AEC_TYPE_AECCDbViewHorizontalGeometryBandLabeling,
  DWG_AEC_TYPE_AECCDbViewIntersectionLocationLabel,
  DWG_AEC_TYPE_AECCDbViewLabeling,
  DWG_AEC_TYPE_AECCDbViewLegendScheduleTable,
  DWG_AEC_TYPE_AECCDbViewLineBetweenPointsLabel,
  DWG_AEC_TYPE_AECCDbViewLotLine,
  DWG_AEC_TYPE_AECCDbViewLotLineCSV,
  DWG_AEC_TYPE_AECCDbViewLotLineScheduleTable,
  DWG_AEC_TYPE_AECCDbViewMatchLineLabeling,
  DWG_AEC_TYPE_AECCDbViewNoteLabel,
  DWG_AEC_TYPE_AECCDbViewOffsetElevLabel,
  DWG_AEC_TYPE_AECCDbViewParcelBoundary,
  DWG_AEC_TYPE_AECCDbViewParcelFaceLabel,
  DWG_AEC_TYPE_AECCDbViewParcelSegmentLabel,
  DWG_AEC_TYPE_AECCDbViewParcelSegmentTable,
  DWG_AEC_TYPE_AECCDbViewPipeAndStructureTable,
  DWG_AEC_TYPE_AECCDbViewPipeLabel,
  DWG_AEC_TYPE_AECCDbViewPipeNetworkBandLabeling,
  DWG_AEC_TYPE_AECCDbViewPipeProfileLabel,
  DWG_AEC_TYPE_AECCDbViewPipeSectionLabel,
  DWG_AEC_TYPE_AECCDbViewPointEnt,
  DWG_AEC_TYPE_AECCDbViewPointGroup,
  DWG_AEC_TYPE_AECCDbViewPointScheduleTable,
  DWG_AEC_TYPE_AECCDbViewPortNode,
  DWG_AEC_TYPE_AECCDbViewPressurePartTable,
  DWG_AEC_TYPE_AECCDbViewPressurePipeLabel,
  DWG_AEC_TYPE_AECCDbViewPressurePipeProfileLabel,
  DWG_AEC_TYPE_AECCDbViewPressurePipeSectionLabel,
  DWG_AEC_TYPE_AECCDbViewProfileCrossingLabeling,
  DWG_AEC_TYPE_AECCDbViewProfileDataBandLabeling,
  DWG_AEC_TYPE_AECCDbViewProfileProjectionLabeling,
  DWG_AEC_TYPE_AECCDbViewProfileViewDepthLabel,
  DWG_AEC_TYPE_AECCDbViewRehabNoteLabel,
  DWG_AEC_TYPE_AECCDbViewRightofWay,
  DWG_AEC_TYPE_AECCDbViewSampleLineLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionCorridorPointLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionCrossingLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionDataBandLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionGradeBreakLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionMinorOffsetLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionOffsetLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionProjectionLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionSegmentBandLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionSegmentLabeling,
  DWG_AEC_TYPE_AECCDbViewSectionViewDepthLabel,
  DWG_AEC_TYPE_AECCDbViewSectionalDataBandLabeling,
  DWG_AEC_TYPE_AECCDbViewSpanningPipeLabel,
  DWG_AEC_TYPE_AECCDbViewSpanningPipeProfileLabel,
  DWG_AEC_TYPE_AECCDbViewStaElevLabel,
  DWG_AEC_TYPE_AECCDbViewStaOffsetLabel,
  DWG_AEC_TYPE_AECCDbViewStructureLabel,
  DWG_AEC_TYPE_AECCDbViewStructureProfileLabel,
  DWG_AEC_TYPE_AECCDbViewStructureSectionLabel,
  DWG_AEC_TYPE_AECCDbViewSubassembly,
  DWG_AEC_TYPE_AECCDbViewSuperElevationBandLabeling,
  DWG_AEC_TYPE_AECCDbViewSurfaceContourLabeling,
  DWG_AEC_TYPE_AECCDbViewSurfaceElevLabel,
  DWG_AEC_TYPE_AECCDbViewSurfaceSlopeLabel,
  DWG_AEC_TYPE_AECCDbViewSvFigure,
  DWG_AEC_TYPE_AECCDbViewSvFigureCSV,
  DWG_AEC_TYPE_AECCDbViewSvFigureLabel,
  DWG_AEC_TYPE_AECCDbViewSvFigureProfile,
  DWG_AEC_TYPE_AECCDbViewSvFigureSection,
  DWG_AEC_TYPE_AECCDbViewSvFigureSegmentLabel,
  DWG_AEC_TYPE_AECCDbViewSvNetwork,
  DWG_AEC_TYPE_AECCDbViewTangentIntersectionTable,
  DWG_AEC_TYPE_AECCDbViewVAlignmentCrestCurveLabeling,
  DWG_AEC_TYPE_AECCDbViewVAlignmentHAGeomPointLabeling,
  DWG_AEC_TYPE_AECCDbViewVAlignmentLineLabeling,
  DWG_AEC_TYPE_AECCDbViewVAlignmentMinorStationLabeling,
  DWG_AEC_TYPE_AECCDbViewVAlignmentPVILabeling,
  DWG_AEC_TYPE_AECCDbViewVAlignmentSagCurveLabeling,
  DWG_AEC_TYPE_AECCDbViewVAlignmentStationLabeling,
  DWG_AEC_TYPE_AECCDbViewVerticalGeometryBandLabeling,
  DWG_AEC_TYPE_AECCDbViewViewFrameLabeling,
  DWG_AEC_TYPE_AECCDbViewportConfig,
  DWG_AEC_TYPE_AECCDbXTreeNode,
  DWG_AEC_TYPE_AECCExpressionData,
  DWG_AEC_TYPE_AECCFeatureLabelTraits,
  DWG_AEC_TYPE_AECCFormatManagerItem,
  DWG_AEC_TYPE_AECCGraphAxis,
  DWG_AEC_TYPE_AECCGraphComp,
  DWG_AEC_TYPE_AECCGraphCurvesLabel,
  DWG_AEC_TYPE_AECCGraphGridComp,
  DWG_AEC_TYPE_AECCGraphGridComp_rd2007,
  DWG_AEC_TYPE_AECCGraphLine,
  DWG_AEC_TYPE_AECCGraphSegmentLabel,
  DWG_AEC_TYPE_AECCGraphSplitPart,
  DWG_AEC_TYPE_AECCGraph_AECCAxisCache,
  DWG_AEC_TYPE_AECCGraph_AECCPartCache,
  DWG_AEC_TYPE_AECCImpAlignment,
  DWG_AEC_TYPE_AECCImpAlignmentCantLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentCurveLabel,
  DWG_AEC_TYPE_AECCImpAlignmentDesignSpeedLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentGeomPointLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentIndexedPILabel,
  DWG_AEC_TYPE_AECCImpAlignmentLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentMinorStationLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentPILabel,
  DWG_AEC_TYPE_AECCImpAlignmentPILabeling,
  DWG_AEC_TYPE_AECCImpAlignmentSpiralLabel,
  DWG_AEC_TYPE_AECCImpAlignmentStaEquLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentStationLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentSuperelevationLabeling,
  DWG_AEC_TYPE_AECCImpAlignmentTable,
  DWG_AEC_TYPE_AECCImpAlignmentTangentLabel,
  DWG_AEC_TYPE_AECCImpAlignmentVAGeomPointLabeling,
  DWG_AEC_TYPE_AECCImpAllPointsGroup,
  DWG_AEC_TYPE_AECCImpAllPointsPG,
  DWG_AEC_TYPE_AECCImpAppurtenance,
  DWG_AEC_TYPE_AECCImpAppurtenanceLabel,
  DWG_AEC_TYPE_AECCImpAppurtenanceProfileLabel,
  DWG_AEC_TYPE_AECCImpAssembly,
  DWG_AEC_TYPE_AECCImpAutoCorridorFeatureLine,
  DWG_AEC_TYPE_AECCImpAutoFeatureLabeling,
  DWG_AEC_TYPE_AECCImpAutoFeatureLine,
  DWG_AEC_TYPE_AECCImpBuildingSite,
  DWG_AEC_TYPE_AECCImpCantBandLabeling,
  DWG_AEC_TYPE_AECCImpCantDiagram,
  DWG_AEC_TYPE_AECCImpCatchmentArea,
  DWG_AEC_TYPE_AECCImpCatchmentAreaLabel,
  DWG_AEC_TYPE_AECCImpCatchmentArea_Tc,
  DWG_AEC_TYPE_AECCImpCogoBandLabeling,
  DWG_AEC_TYPE_AECCImpCorridor,
  DWG_AEC_TYPE_AECCImpCorridor_Datum,
  DWG_AEC_TYPE_AECCImpCorridor_Datum2,
  DWG_AEC_TYPE_AECCImpCorridor_DatumDef,
  DWG_AEC_TYPE_AECCImpCorridor_SurfaceData,
  DWG_AEC_TYPE_AECCImpCrossingPipeProfileLabel,
  DWG_AEC_TYPE_AECCImpCrossingPressurePipeProfileLabel,
  DWG_AEC_TYPE_AECCImpCurveScheduleTable,
  DWG_AEC_TYPE_AECCImpDictRecord,
  DWG_AEC_TYPE_AECCImpDistanceBandLabeling,
  DWG_AEC_TYPE_AECCImpEnt,
  DWG_AEC_TYPE_AECCImpFace,
  DWG_AEC_TYPE_AECCImpFaceScheduleTable,
  DWG_AEC_TYPE_AECCImpFeature,
  DWG_AEC_TYPE_AECCImpFeatureLabel,
  DWG_AEC_TYPE_AECCImpFeatureLine,
  DWG_AEC_TYPE_AECCImpFitting,
  DWG_AEC_TYPE_AECCImpFittingLabel,
  DWG_AEC_TYPE_AECCImpFittingProfileLabel,
  DWG_AEC_TYPE_AECCImpFlowSegmentLabel,
  DWG_AEC_TYPE_AECCImpGeneralLabel,
  DWG_AEC_TYPE_AECCImpGeo,
  DWG_AEC_TYPE_AECCImpGeo_aec,
  DWG_AEC_TYPE_AECCImpGrading,
  DWG_AEC_TYPE_AECCImpGraph,
  DWG_AEC_TYPE_AECCImpGraphCrossSection,
  DWG_AEC_TYPE_AECCImpGraphLine,
  DWG_AEC_TYPE_AECCImpGraphMassHaulView,
  DWG_AEC_TYPE_AECCImpGraphProfile,
  DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart,
  DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart_PipeLabels,
  DWG_AEC_TYPE_AECCImpGraphProfileNetworkPart_StructureLabels,
  DWG_AEC_TYPE_AECCImpGraphProfilePressurePart,
  DWG_AEC_TYPE_AECCImpHorizontalGeometryBandLabeling,
  DWG_AEC_TYPE_AECCImpInterference,
  DWG_AEC_TYPE_AECCImpInterferenceCheck,
  DWG_AEC_TYPE_AECCImpInternalPointGroup,
  DWG_AEC_TYPE_AECCImpInternalPointsAPI,
  DWG_AEC_TYPE_AECCImpIntersection,
  DWG_AEC_TYPE_AECCImpIntersectionBase,
  DWG_AEC_TYPE_AECCImpIntersectionLocationLabel,
  DWG_AEC_TYPE_AECCImpLabel,
  DWG_AEC_TYPE_AECCImpLabeling,
  DWG_AEC_TYPE_AECCImpLegendScheduleTable,
  DWG_AEC_TYPE_AECCImpLotLine,
  DWG_AEC_TYPE_AECCImpLotLineScheduleTable,
  DWG_AEC_TYPE_AECCImpMarkerStyleBlockMap,
  DWG_AEC_TYPE_AECCImpMassHaulLine,
  DWG_AEC_TYPE_AECCImpMassHaulLine_AreaDesc,
  DWG_AEC_TYPE_AECCImpMassHaulLine_LineDesc,
  DWG_AEC_TYPE_AECCImpMatchLine,
  DWG_AEC_TYPE_AECCImpMatchLineLabeling,
  DWG_AEC_TYPE_AECCImpMaterialSection,
  DWG_AEC_TYPE_AECCImpNetwork,
  DWG_AEC_TYPE_AECCImpNetworkBase,
  DWG_AEC_TYPE_AECCImpNetworkPart,
  DWG_AEC_TYPE_AECCImpNetworkPartConnector,
  DWG_AEC_TYPE_AECCImpNetworkPartDef,
  DWG_AEC_TYPE_AECCImpNetworkState,
  DWG_AEC_TYPE_AECCImpNoteLabel,
  DWG_AEC_TYPE_AECCImpObj,
  DWG_AEC_TYPE_AECCImpOffsetElevLabel,
  DWG_AEC_TYPE_AECCImpPG,
  DWG_AEC_TYPE_AECCImpParcelFaceLabel,
  DWG_AEC_TYPE_AECCImpParcelSegmentLabel,
  DWG_AEC_TYPE_AECCImpParcelSegmentTable,
  DWG_AEC_TYPE_AECCImpPartProfileLabel,
  DWG_AEC_TYPE_AECCImpPartSectionLabel,
  DWG_AEC_TYPE_AECCImpPipe,
  DWG_AEC_TYPE_AECCImpPipeAndStructureTable,
  DWG_AEC_TYPE_AECCImpPipeLabel,
  DWG_AEC_TYPE_AECCImpPipeNetworkBandLabeling,
  DWG_AEC_TYPE_AECCImpPipeProfileLabel,
  DWG_AEC_TYPE_AECCImpPipeProfileLabelBase,
  DWG_AEC_TYPE_AECCImpPipeSectionLabel,
  DWG_AEC_TYPE_AECCImpPointGroup,
  DWG_AEC_TYPE_AECCImpPointScheduleTable,
  DWG_AEC_TYPE_AECCImpPressureNetworkBandLabeling,
  DWG_AEC_TYPE_AECCImpPressurePart,
  DWG_AEC_TYPE_AECCImpPressurePartLabel,
  DWG_AEC_TYPE_AECCImpPressurePartProfileLabel,
  DWG_AEC_TYPE_AECCImpPressurePartSectionLabel,
  DWG_AEC_TYPE_AECCImpPressurePartTable,
  DWG_AEC_TYPE_AECCImpPressurePipe,
  DWG_AEC_TYPE_AECCImpPressurePipeLabel,
  DWG_AEC_TYPE_AECCImpPressurePipeNetwork,
  DWG_AEC_TYPE_AECCImpPressurePipeProfileLabel,
  DWG_AEC_TYPE_AECCImpPressurePipeProfileLabelBase,
  DWG_AEC_TYPE_AECCImpPressurePipeSectionLabel,
  DWG_AEC_TYPE_AECCImpProfileBandLabeling,
  DWG_AEC_TYPE_AECCImpProfileCrossing,
  DWG_AEC_TYPE_AECCImpProfileCrossingLabel,
  DWG_AEC_TYPE_AECCImpProfileDataBandLabeling,
  DWG_AEC_TYPE_AECCImpProfileProjection,
  DWG_AEC_TYPE_AECCImpProfileProjectionLabel,
  DWG_AEC_TYPE_AECCImpProfileViewDepthLabel,
  DWG_AEC_TYPE_AECCImpQuantityTakeoffAggregateTable,
  DWG_AEC_TYPE_AECCImpRegionPersistentReactor,
  DWG_AEC_TYPE_AECCImpRoadwayState,
  DWG_AEC_TYPE_AECCImpRuntimeState,
  DWG_AEC_TYPE_AECCImpSampleLine,
  DWG_AEC_TYPE_AECCImpSampleLineGroup,
  DWG_AEC_TYPE_AECCImpSampleLineLabeling,
  DWG_AEC_TYPE_AECCImpScheduleTable,
  DWG_AEC_TYPE_AECCImpScheduleTable_Alignment,
  DWG_AEC_TYPE_AECCImpScheduleTable_AlignmentSegmentLabelData,
  DWG_AEC_TYPE_AECCImpSection,
  DWG_AEC_TYPE_AECCImpSectionBandLabeling,
  DWG_AEC_TYPE_AECCImpSectionCorridor,
  DWG_AEC_TYPE_AECCImpSectionCorridorPointLabeling,
  DWG_AEC_TYPE_AECCImpSectionCrossingLabel,
  DWG_AEC_TYPE_AECCImpSectionDataBandLabeling,
  DWG_AEC_TYPE_AECCImpSectionGradeBreakLabeling,
  DWG_AEC_TYPE_AECCImpSectionLabeling,
  DWG_AEC_TYPE_AECCImpSectionMinorOffsetLabeling,
  DWG_AEC_TYPE_AECCImpSectionOffsetLabeling,
  DWG_AEC_TYPE_AECCImpSectionPipeNetwork,
  DWG_AEC_TYPE_AECCImpSectionPipeNetwork_ObsoleteLblData,
  DWG_AEC_TYPE_AECCImpSectionPressurePipeNetwork,
  DWG_AEC_TYPE_AECCImpSectionProjection,
  DWG_AEC_TYPE_AECCImpSectionProjectionLabel,
  DWG_AEC_TYPE_AECCImpSectionSegmentBandLabeling,
  DWG_AEC_TYPE_AECCImpSectionSegmentLabeling,
  DWG_AEC_TYPE_AECCImpSectionViewDepthLabel,
  DWG_AEC_TYPE_AECCImpSectionViewQuantityTakeoffTable,
  DWG_AEC_TYPE_AECCImpSectionalDataBandLabeling,
  DWG_AEC_TYPE_AECCImpSheet,
  DWG_AEC_TYPE_AECCImpSpanningPipeLabel,
  DWG_AEC_TYPE_AECCImpSpanningPipeProfileLabel,
  DWG_AEC_TYPE_AECCImpSpeedBandLabeling,
  DWG_AEC_TYPE_AECCImpStaElevLabel,
  DWG_AEC_TYPE_AECCImpStaOffsetLabel,
  DWG_AEC_TYPE_AECCImpStructure,
  DWG_AEC_TYPE_AECCImpStructureLabel,
  DWG_AEC_TYPE_AECCImpStructureProfileLabel,
  DWG_AEC_TYPE_AECCImpStructureSectionLabel,
  DWG_AEC_TYPE_AECCImpSubassembly,
  DWG_AEC_TYPE_AECCImpSuperElevationBandLabeling,
  DWG_AEC_TYPE_AECCImpSuperelevationDiagram,
  DWG_AEC_TYPE_AECCImpSurface,
  DWG_AEC_TYPE_AECCImpSurfaceContourLabeling,
  DWG_AEC_TYPE_AECCImpSurfaceElevLabel,
  DWG_AEC_TYPE_AECCImpSurfaceGrid,
  DWG_AEC_TYPE_AECCImpSurfaceGrid_Data,
  DWG_AEC_TYPE_AECCImpSurfaceGrid_GridData,
  DWG_AEC_TYPE_AECCImpSurfaceSlopeLabel,
  DWG_AEC_TYPE_AECCImpSurfaceTin,
  DWG_AEC_TYPE_AECCImpSurfaceTin_Data,
  DWG_AEC_TYPE_AECCImpSurface_Def,
  DWG_AEC_TYPE_AECCImpSurface_Watershed,
  DWG_AEC_TYPE_AECCImpSvFigure,
  DWG_AEC_TYPE_AECCImpSvFigureLabel,
  DWG_AEC_TYPE_AECCImpSvFigureSegmentLabel,
  DWG_AEC_TYPE_AECCImpSvNetwork,
  DWG_AEC_TYPE_AECCImpVAlignment,
  DWG_AEC_TYPE_AECCImpVAlignmentCrestCurveLabeling,
  DWG_AEC_TYPE_AECCImpVAlignmentHAGeomPointLabeling,
  DWG_AEC_TYPE_AECCImpVAlignmentLabeling,
  DWG_AEC_TYPE_AECCImpVAlignmentLineLabeling,
  DWG_AEC_TYPE_AECCImpVAlignmentMinorStationLabeling,
  DWG_AEC_TYPE_AECCImpVAlignmentPVILabeling,
  DWG_AEC_TYPE_AECCImpVAlignmentSagCurveLabeling,
  DWG_AEC_TYPE_AECCImpVAlignmentStationLabeling,
  DWG_AEC_TYPE_AECCImpVAlignment_Entity,
  DWG_AEC_TYPE_AECCImpVAlignment_UnknownStruct4,
  DWG_AEC_TYPE_AECCImpVerticalGeometryBandLabeling,
  DWG_AEC_TYPE_AECCImpViewFrame,
  DWG_AEC_TYPE_AECCImpViewFrameGroup,
  DWG_AEC_TYPE_AECCImpViewFrameLabeling,
  DWG_AEC_TYPE_AECCIntersectingAlignmentInfo,
  DWG_AEC_TYPE_AECCLabelGroupsInLabelSetExtensionObject,
  DWG_AEC_TYPE_AECCLabelTraits,
  DWG_AEC_TYPE_AECCLabeling,
  DWG_AEC_TYPE_AECCLabelingComp,
  DWG_AEC_TYPE_AECCLabeling_Group,
  DWG_AEC_TYPE_AECCLabeling_Group2,
  DWG_AEC_TYPE_AECCLabeling_Leaf,
  DWG_AEC_TYPE_AECCMapCheckSide,
  DWG_AEC_TYPE_AECCMapCheckSide_SideInfo,
  DWG_AEC_TYPE_AECCMaterialListNode,
  DWG_AEC_TYPE_AECCMaterialListNode_VolumeData,
  DWG_AEC_TYPE_AECCMaterialNode,
  DWG_AEC_TYPE_AECCMaterialNode_Node,
  DWG_AEC_TYPE_AECCMatrix3dBinary,
  DWG_AEC_TYPE_AECCNetworkPartDataField,
  DWG_AEC_TYPE_AECCNetworkPartDataFieldData,
  DWG_AEC_TYPE_AECCNetworkPartRecord,
  DWG_AEC_TYPE_AECCPVI,
  DWG_AEC_TYPE_AECCPartGroup,
  DWG_AEC_TYPE_AECCPartSize,
  DWG_AEC_TYPE_AECCPressurePartConnection,
  DWG_AEC_TYPE_AECCProjectionInfo,
  DWG_AEC_TYPE_AECCQueryLine,
  DWG_AEC_TYPE_AECCSamplingSource,
  DWG_AEC_TYPE_AECCScriptProperty,
  DWG_AEC_TYPE_AECCScriptPropertyCollection,
  DWG_AEC_TYPE_AECCScriptPropertyGroup,
  DWG_AEC_TYPE_AECCSectionNetworkPart,
  DWG_AEC_TYPE_AECCSectionPressurePart,
  DWG_AEC_TYPE_AECCSectionPressurePartBase,
  DWG_AEC_TYPE_AECCSectionPressurePipe,
  DWG_AEC_TYPE_AECCSectionViewGroup,
  DWG_AEC_TYPE_AECCSectionViewGroup_Unk02,
  DWG_AEC_TYPE_AECCSiteEdge,
  DWG_AEC_TYPE_AECCSiteFace,
  DWG_AEC_TYPE_AECCSiteFeature,
  DWG_AEC_TYPE_AECCSiteFeature_Grading,
  DWG_AEC_TYPE_AECCSiteFeature_Item,
  DWG_AEC_TYPE_AECCSiteFeature_Sub,
  DWG_AEC_TYPE_AECCSiteGrading,
  DWG_AEC_TYPE_AECCSiteGradingBase,
  DWG_AEC_TYPE_AECCSiteGradingPart,
  DWG_AEC_TYPE_AECCSiteItem,
  DWG_AEC_TYPE_AECCSiteItemElevation,
  DWG_AEC_TYPE_AECCSiteItemGradingCriteria,
  DWG_AEC_TYPE_AECCSiteNode,
  DWG_AEC_TYPE_AECCSlopePatternComponent,
  DWG_AEC_TYPE_AECCSmartReference,
  DWG_AEC_TYPE_AECCSmartReferenceArray,
  DWG_AEC_TYPE_AECCSmartReferencePropSet,
  DWG_AEC_TYPE_AECCSmartReferenceTables,
  DWG_AEC_TYPE_AECCSmartString,
  DWG_AEC_TYPE_AECCSubassemblyData,
  DWG_AEC_TYPE_AECCSubassemblyEnt,
  DWG_AEC_TYPE_AECCSubassemblyEntTraits,
  DWG_AEC_TYPE_AECCSubassemblyLabelTraits,
  DWG_AEC_TYPE_AECCSubassemblyLink,
  DWG_AEC_TYPE_AECCSubassemblyLinkLabelTraits,
  DWG_AEC_TYPE_AECCSubassemblyPoint,
  DWG_AEC_TYPE_AECCSubassemblyShape,
  DWG_AEC_TYPE_AECCSuperElevationRegion,
  DWG_AEC_TYPE_AECCSurfaceAnalysisNode,
  DWG_AEC_TYPE_AECCSurfaceDef,
  DWG_AEC_TYPE_AECCSurfaceDefAddFromIMXFile,
  DWG_AEC_TYPE_AECCSurfaceDefAddGridPoint,
  DWG_AEC_TYPE_AECCSurfaceDefAddLine,
  DWG_AEC_TYPE_AECCSurfaceDefAddMultiplePoints,
  DWG_AEC_TYPE_AECCSurfaceDefAddPoint,
  DWG_AEC_TYPE_AECCSurfaceDefBoundary,
  DWG_AEC_TYPE_AECCSurfaceDefBreakLine,
  DWG_AEC_TYPE_AECCSurfaceDefBreakLineNonDestructive,
  DWG_AEC_TYPE_AECCSurfaceDefContour,
  DWG_AEC_TYPE_AECCSurfaceDefCreateCropped,
  DWG_AEC_TYPE_AECCSurfaceDefCreateCroppedByObject,
  DWG_AEC_TYPE_AECCSurfaceDefCreateSnapshot,
  DWG_AEC_TYPE_AECCSurfaceDefDeleteGridPoint,
  DWG_AEC_TYPE_AECCSurfaceDefDeleteLine,
  DWG_AEC_TYPE_AECCSurfaceDefDeleteMultipleLines,
  DWG_AEC_TYPE_AECCSurfaceDefDeleteMultiplePoints,
  DWG_AEC_TYPE_AECCSurfaceDefDeletePoint,
  DWG_AEC_TYPE_AECCSurfaceDefDrawingObject,
  DWG_AEC_TYPE_AECCSurfaceDefExtrapolate,
  DWG_AEC_TYPE_AECCSurfaceDefFile,
  DWG_AEC_TYPE_AECCSurfaceDefFromCorridor,
  DWG_AEC_TYPE_AECCSurfaceDefGradingGroup,
  DWG_AEC_TYPE_AECCSurfaceDefGridPointFile,
  DWG_AEC_TYPE_AECCSurfaceDefGridPointFile2012,
  DWG_AEC_TYPE_AECCSurfaceDefLegacyTinFile,
  DWG_AEC_TYPE_AECCSurfaceDefMinimizeFlatAreas,
  DWG_AEC_TYPE_AECCSurfaceDefModifyGridPoint,
  DWG_AEC_TYPE_AECCSurfaceDefModifyMultiplePoints,
  DWG_AEC_TYPE_AECCSurfaceDefModifyPoint,
  DWG_AEC_TYPE_AECCSurfaceDefMovePoint,
  DWG_AEC_TYPE_AECCSurfaceDefPaste,
  DWG_AEC_TYPE_AECCSurfaceDefPointFile,
  DWG_AEC_TYPE_AECCSurfaceDefPointGroup,
  DWG_AEC_TYPE_AECCSurfaceDefReference,
  DWG_AEC_TYPE_AECCSurfaceDefRiseLower,
  DWG_AEC_TYPE_AECCSurfaceDefSimplifySurface,
  DWG_AEC_TYPE_AECCSurfaceDefSmooth,
  DWG_AEC_TYPE_AECCSurfaceDefSwapEdge,
  DWG_AEC_TYPE_AECCSurfaceDefTransform,
  DWG_AEC_TYPE_AECCSurfaceDefUnknownDrawingObject,
  DWG_AEC_TYPE_AECCSurfaceDefUnknownSurface,
  DWG_AEC_TYPE_AECCSurfaceDefVolume,
  DWG_AEC_TYPE_AECCSurfaceDefVolumeGrid,
  DWG_AEC_TYPE_AECCSurfaceDefVolumeTin,
  DWG_AEC_TYPE_AECCSurfaceDefWall,
  DWG_AEC_TYPE_AECCSurfaceDefXMLFile,
  DWG_AEC_TYPE_AECCSurfaceOpExtrapolateObject,
  DWG_AEC_TYPE_AECCSurveyPoint,
  DWG_AEC_TYPE_AECCSvNetworkSetup,
  DWG_AEC_TYPE_AECCTinTriangulator,
  DWG_AEC_TYPE_AECCUColEquationLinear,
  DWG_AEC_TYPE_AECCUColEquationNonlinear,
  DWG_AEC_TYPE_AECCUDbColBlock,
  DWG_AEC_TYPE_AECCUDbColCircArc2d,
  DWG_AEC_TYPE_AECCUDbColConCoincident,
  DWG_AEC_TYPE_AECCUDbColConConcentric,
  DWG_AEC_TYPE_AECCUDbColConEqualDistance,
  DWG_AEC_TYPE_AECCUDbColConEqualRadius,
  DWG_AEC_TYPE_AECCUDbColConMidpoint,
  DWG_AEC_TYPE_AECCUDbColConNormal,
  DWG_AEC_TYPE_AECCUDbColConParallel,
  DWG_AEC_TYPE_AECCUDbColConPerpendicular,
  DWG_AEC_TYPE_AECCUDbColConSymmetric,
  DWG_AEC_TYPE_AECCUDbColConTangent,
  DWG_AEC_TYPE_AECCUDbColConnector,
  DWG_AEC_TYPE_AECCUDbColConstraint,
  DWG_AEC_TYPE_AECCUDbColDimAngle,
  DWG_AEC_TYPE_AECCUDbColDimDiameter,
  DWG_AEC_TYPE_AECCUDbColDimDistance,
  DWG_AEC_TYPE_AECCUDbColDimLength,
  DWG_AEC_TYPE_AECCUDbColDimMajorRadius,
  DWG_AEC_TYPE_AECCUDbColDimMinorRadius,
  DWG_AEC_TYPE_AECCUDbColDimRadius,
  DWG_AEC_TYPE_AECCUDbColDimension,
  DWG_AEC_TYPE_AECCUDbColEllipArc2d,
  DWG_AEC_TYPE_AECCUDbColGeometry,
  DWG_AEC_TYPE_AECCUDbColLayoutData,
  DWG_AEC_TYPE_AECCUDbColLine2d,
  DWG_AEC_TYPE_AECCUDbColModAdd,
  DWG_AEC_TYPE_AECCUDbColModCutPlane,
  DWG_AEC_TYPE_AECCUDbColModExtrusion,
  DWG_AEC_TYPE_AECCUDbColModGroup,
  DWG_AEC_TYPE_AECCUDbColModPath,
  DWG_AEC_TYPE_AECCUDbColModSubtract,
  DWG_AEC_TYPE_AECCUDbColModTransition,
  DWG_AEC_TYPE_AECCUDbColModelDimension,
  DWG_AEC_TYPE_AECCUDbColModelLimit,
  DWG_AEC_TYPE_AECCUDbColModifier,
  DWG_AEC_TYPE_AECCUDbColObject,
  DWG_AEC_TYPE_AECCUDbColParameter,
  DWG_AEC_TYPE_AECCUDbColPoint2d,
  DWG_AEC_TYPE_AECCUDbColProfile,
  DWG_AEC_TYPE_AECCUDbColWorkPlane,
  DWG_AEC_TYPE_AECCUDbColWorkPlaneLimit,
  DWG_AEC_TYPE_AECCUDbColWorkPlaneRef,
  DWG_AEC_TYPE_AECCUDbDispRepColBlock,
  DWG_AEC_TYPE_AECCUDbDispRepColCircArc2d,
  DWG_AEC_TYPE_AECCUDbDispRepColConCoincident,
  DWG_AEC_TYPE_AECCUDbDispRepColConConcentric,
  DWG_AEC_TYPE_AECCUDbDispRepColConEqualDistance,
  DWG_AEC_TYPE_AECCUDbDispRepColConEqualRadius,
  DWG_AEC_TYPE_AECCUDbDispRepColConMidpoint,
  DWG_AEC_TYPE_AECCUDbDispRepColConNormal,
  DWG_AEC_TYPE_AECCUDbDispRepColConParallel,
  DWG_AEC_TYPE_AECCUDbDispRepColConPerpendicular,
  DWG_AEC_TYPE_AECCUDbDispRepColConSymmetric,
  DWG_AEC_TYPE_AECCUDbDispRepColConTangent,
  DWG_AEC_TYPE_AECCUDbDispRepColConnector,
  DWG_AEC_TYPE_AECCUDbDispRepColDimAngle,
  DWG_AEC_TYPE_AECCUDbDispRepColDimDiameter,
  DWG_AEC_TYPE_AECCUDbDispRepColDimDistance,
  DWG_AEC_TYPE_AECCUDbDispRepColDimLength,
  DWG_AEC_TYPE_AECCUDbDispRepColDimMajorRadius,
  DWG_AEC_TYPE_AECCUDbDispRepColDimMinorRadius,
  DWG_AEC_TYPE_AECCUDbDispRepColDimRadius,
  DWG_AEC_TYPE_AECCUDbDispRepColEllipArc2d,
  DWG_AEC_TYPE_AECCUDbDispRepColLayoutData,
  DWG_AEC_TYPE_AECCUDbDispRepColLine2d,
  DWG_AEC_TYPE_AECCUDbDispRepColModAdd,
  DWG_AEC_TYPE_AECCUDbDispRepColModCutPlane,
  DWG_AEC_TYPE_AECCUDbDispRepColModExtrusion,
  DWG_AEC_TYPE_AECCUDbDispRepColModGroup,
  DWG_AEC_TYPE_AECCUDbDispRepColModPath,
  DWG_AEC_TYPE_AECCUDbDispRepColModSubtract,
  DWG_AEC_TYPE_AECCUDbDispRepColModTransition,
  DWG_AEC_TYPE_AECCUDbDispRepColModifier,
  DWG_AEC_TYPE_AECCUDbDispRepColPoint2d,
  DWG_AEC_TYPE_AECCUDbDispRepColProfile,
  DWG_AEC_TYPE_AECCUDbDispRepColWorkPlane,
  DWG_AEC_TYPE_AECCUDbDispRepColWorkPlaneRef,
  DWG_AEC_TYPE_AECCUDbVarsAeccuCol,
  DWG_AEC_TYPE_AECCUImpColBlock,
  DWG_AEC_TYPE_AECCUImpColCircArc2d,
  DWG_AEC_TYPE_AECCUImpColConCoincident,
  DWG_AEC_TYPE_AECCUImpColConConcentric,
  DWG_AEC_TYPE_AECCUImpColConEqualDistance,
  DWG_AEC_TYPE_AECCUImpColConEqualRadius,
  DWG_AEC_TYPE_AECCUImpColConMidpoint,
  DWG_AEC_TYPE_AECCUImpColConNormal,
  DWG_AEC_TYPE_AECCUImpColConParallel,
  DWG_AEC_TYPE_AECCUImpColConPerpendicular,
  DWG_AEC_TYPE_AECCUImpColConSymmetric,
  DWG_AEC_TYPE_AECCUImpColConTangent,
  DWG_AEC_TYPE_AECCUImpColConnector,
  DWG_AEC_TYPE_AECCUImpColConstraint,
  DWG_AEC_TYPE_AECCUImpColDimAngle,
  DWG_AEC_TYPE_AECCUImpColDimDiameter,
  DWG_AEC_TYPE_AECCUImpColDimDistance,
  DWG_AEC_TYPE_AECCUImpColDimLength,
  DWG_AEC_TYPE_AECCUImpColDimMajorRadius,
  DWG_AEC_TYPE_AECCUImpColDimMinorRadius,
  DWG_AEC_TYPE_AECCUImpColDimRadius,
  DWG_AEC_TYPE_AECCUImpColDimension,
  DWG_AEC_TYPE_AECCUImpColEllipArc2d,
  DWG_AEC_TYPE_AECCUImpColGeometry,
  DWG_AEC_TYPE_AECCUImpColLayoutData,
  DWG_AEC_TYPE_AECCUImpColLine2d,
  DWG_AEC_TYPE_AECCUImpColModAdd,
  DWG_AEC_TYPE_AECCUImpColModCutPlane,
  DWG_AEC_TYPE_AECCUImpColModExtrusion,
  DWG_AEC_TYPE_AECCUImpColModGroup,
  DWG_AEC_TYPE_AECCUImpColModPath,
  DWG_AEC_TYPE_AECCUImpColModSubtract,
  DWG_AEC_TYPE_AECCUImpColModTransition,
  DWG_AEC_TYPE_AECCUImpColModelDimension,
  DWG_AEC_TYPE_AECCUImpColModelLimit,
  DWG_AEC_TYPE_AECCUImpColModifier,
  DWG_AEC_TYPE_AECCUImpColObject,
  DWG_AEC_TYPE_AECCUImpColParameter,
  DWG_AEC_TYPE_AECCUImpColPoint2d,
  DWG_AEC_TYPE_AECCUImpColProfile,
  DWG_AEC_TYPE_AECCUImpColWorkPlane,
  DWG_AEC_TYPE_AECCUImpColWorkPlaneLimit,
  DWG_AEC_TYPE_AECCUImpColWorkPlaneRef,
  DWG_AEC_TYPE_AECCUnicodeContainer,
  DWG_AEC_TYPE_AECCUnknownGroupData,
  DWG_AEC_TYPE_AECCVAArcPoint,
  DWG_AEC_TYPE_AECCVAArcPointImp,
  DWG_AEC_TYPE_AECCVAArcRadius,
  DWG_AEC_TYPE_AECCVAArcRadiusImp,
  DWG_AEC_TYPE_AECCVAAsymmetricParabola,
  DWG_AEC_TYPE_AECCVAAsymmetricParabolaImp,
  DWG_AEC_TYPE_AECCVABaseCurve,
  DWG_AEC_TYPE_AECCVACircularCurve,
  DWG_AEC_TYPE_AECCVACircularCurve3ThroughPt,
  DWG_AEC_TYPE_AECCVACircularCurve3ThroughPtImp,
  DWG_AEC_TYPE_AECCVACircularCurveImp,
  DWG_AEC_TYPE_AECCVACurve,
  DWG_AEC_TYPE_AECCVACurve2PtGrade,
  DWG_AEC_TYPE_AECCVACurve2PtGradeImp,
  DWG_AEC_TYPE_AECCVACurve2PtPar,
  DWG_AEC_TYPE_AECCVACurve2PtParImp,
  DWG_AEC_TYPE_AECCVACurve3Pt,
  DWG_AEC_TYPE_AECCVACurve3PtImp,
  DWG_AEC_TYPE_AECCVACurveFreeBase,
  DWG_AEC_TYPE_AECCVACurveFreeBaseImp,
  DWG_AEC_TYPE_AECCVACurveFreeKValue,
  DWG_AEC_TYPE_AECCVACurveFreeLength,
  DWG_AEC_TYPE_AECCVACurveFreePoint,
  DWG_AEC_TYPE_AECCVACurveFreePointImp,
  DWG_AEC_TYPE_AECCVACurveFreeRadius,
  DWG_AEC_TYPE_AECCVACurveFromEntParam,
  DWG_AEC_TYPE_AECCVACurveFromEntParamImp,
  DWG_AEC_TYPE_AECCVACurveFromEntPointGrade,
  DWG_AEC_TYPE_AECCVACurveFromEntPointGradeImp,
  DWG_AEC_TYPE_AECCVACurveImp,
  DWG_AEC_TYPE_AECCVACurveImp_Curve2009Data,
  DWG_AEC_TYPE_AECCVAEntity,
  DWG_AEC_TYPE_AECCVAEntityImp,
  DWG_AEC_TYPE_AECCVAHighLowPointArc,
  DWG_AEC_TYPE_AECCVAHighLowPointArcImp,
  DWG_AEC_TYPE_AECCVAHighLowPointParabola,
  DWG_AEC_TYPE_AECCVAHighLowPointParabolaImp,
  DWG_AEC_TYPE_AECCVATangent,
  DWG_AEC_TYPE_AECCVATangent2Pt,
  DWG_AEC_TYPE_AECCVATangent2PtImp,
  DWG_AEC_TYPE_AECCVATangentFree,
  DWG_AEC_TYPE_AECCVATangentThrPt,
  DWG_AEC_TYPE_AECCVATangentThrPtImp,
  DWG_AEC_TYPE_AECCVAUnkEntity,
  DWG_AEC_TYPE_AECCVAUnkEntityImp,
  DWG_AEC_TYPE_AECCVariant,
  DWG_AEC_TYPE_AECCVariant1,
  DWG_AEC_TYPE_AECCVariant2,
  DWG_AEC_TYPE_AECCVariantArray,
  DWG_AEC_TYPE_AECCVariantExpression,
  DWG_AEC_TYPE_AECCWatershed,
  DWG_AEC_TYPE_AECCWatershedBPoint,
  DWG_AEC_TYPE_AECCWatershedBSegment,
  DWG_AEC_TYPE_AECCWatershedDepression,
  DWG_AEC_TYPE_AECCWatershedFlatArea,
  DWG_AEC_TYPE_AECCWatershedMultiDrain,
  DWG_AEC_TYPE_AECCWatershedMultiDrainNotch,
  DWG_AEC_TYPE_AECCWatershedOffset,
  DWG_AEC_TYPE_AECCXRefHeader,
  DWG_AECC_TYPE_MAX
} Dwg_AECC_Type;

/* AECCAlignmentCurveGeometry (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCurveGeometry
{
  BITCODE_H parent_alignment;
  BITCODE_B unknown_20;
  BITCODE_BL segment_id1;
  BITCODE_BL spiral_sub_type1;
  BITCODE_BL segment_id2;
  BITCODE_BL spiral_sub_type2;
} Dwg_AECCAlignmentCurveGeometry;

/* AECCAlignmentCurveStationData (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCurveStationData
{
  BITCODE_BL generic_type;
  BITCODE_H unknown_28;
  BITCODE_BL sub_type;
  BITCODE_T unknown_38;
  BITCODE_BD station_offset;
  BITCODE_BD param;
  Dwg_AECCAlignmentCurveGeometry curve_geometry;
} Dwg_AECCAlignmentCurveStationData;

/* AECCAlignmentSEParameter (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSEParameter
{
  Dwg_AECCAlignmentCurveStationData station_data;
  BITCODE_BD curve_smoothing;
  BITCODE_BD parameter_value;
} Dwg_AECCAlignmentSEParameter;

/* AECCAlignmentCantCriticalStation (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCantCriticalStation
{
  Dwg_AECCAlignmentCurveStationData station_data;
  Dwg_AECCAlignmentSEParameter parameter;
} Dwg_AECCAlignmentCantCriticalStation;

/* AECCAlignmentCrossSlope (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCrossSlope
{
  BITCODE_BL direction_type;
  BITCODE_BL transition_region_type;
  BITCODE_BL lane_shoulder_type;
} Dwg_AECCAlignmentCrossSlope;

/* AECCAlignmentCurve (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCurve
{
  Dwg_AECCAlignmentCurveGeometry segment_id;
  BITCODE_T unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_B unknown_30;
} Dwg_AECCAlignmentCurve;

typedef struct _dwg_AECCExpressionData_tokens
{
  BITCODE_RL token;
} Dwg_AECCExpressionData_tokens;

/* AECCExpressionData (AecBase.tx) */
typedef struct _dwg_AECCExpressionData
{
  BITCODE_BL num_property_ids;
  BITCODE_BL *property_ids;
  BITCODE_T unknown_18;
  BITCODE_BL num_tokens;
  Dwg_AECCExpressionData_tokens *tokens;
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_30;
} Dwg_AECCExpressionData;

/* AECCAlignmentSECriteriaProps (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSECriteriaProps
{
  BITCODE_T unknown_18;
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_T cant_pivot_method;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_BL unknown_44;
  BITCODE_BL unknown_48;
  BITCODE_BL unknown_4c;
  BITCODE_BL unknown_50;
  BITCODE_BL unknown_54;
  BITCODE_BL unknown_58;
  BITCODE_BL pivot_method;
  Dwg_AECCExpressionData variant_expression1;
  Dwg_AECCExpressionData variant_expression2;
  BITCODE_BL unknown_5c;
  BITCODE_BL unknown_60;
  BITCODE_BD normal_lane_width;
  BITCODE_BD normal_shoulder_width;
  BITCODE_BD unknown_78;
  BITCODE_BD normal_lane_slope;
  BITCODE_BD normal_shoulder_slope;
  BITCODE_BD unknown_90;
  BITCODE_BD unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_BD unknown_a8;
  BITCODE_BD unknown_f0;
  BITCODE_BL unknown_b0;
  BITCODE_BD unknown_f8;
  BITCODE_BL unknown_b4;
  BITCODE_BL unknown_b8;
  BITCODE_BL unknown_bc;
  BITCODE_BL unknown_c0;
  BITCODE_BD unknown_c8;
  BITCODE_BL unknown_d0;
  BITCODE_BL unknown_d4;
  BITCODE_BD unknown_d8;
  BITCODE_BL unknown_e0;
  BITCODE_BL unknown_e4;
  BITCODE_B unknown_ec;
  BITCODE_B unknown_ed;
  BITCODE_B unknown_ee;
  BITCODE_B unknown_ef;
} Dwg_AECCAlignmentSECriteriaProps;

/* AECCAlignmentCurveDetails_UnknownSECriteriaData (AecBase.tx) */
typedef struct _dwg_AECCAlignmentCurveDetails_UnknownSECriteriaData
{
  BITCODE_BL unknown_0;
  BITCODE_T unknown_8;
  BITCODE_BL unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BL unknown_20;
} Dwg_AECCAlignmentCurveDetails_UnknownSECriteriaData;

/* AECCAlignmentCurveDetails_SuperelevationCriteriaInfo (AecBase.tx) */
typedef struct _dwg_AECCAlignmentCurveDetails_SuperelevationCriteriaInfo
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
  BITCODE_BL unknown_10;
  BITCODE_BL unknown_14;
  BITCODE_BL unknown_30;
  Dwg_AECCAlignmentCurveDetails_UnknownSECriteriaData unknown_38;
  Dwg_AECCAlignmentCurveDetails_UnknownSECriteriaData unknown_60;
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
} Dwg_AECCAlignmentCurveDetails_SuperelevationCriteriaInfo;

/* AECCAlignmentCurveDetails (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCurveDetails
{
  BITCODE_B has_criteria_props;
  Dwg_AECCAlignmentSECriteriaProps criteria_props;
  BITCODE_B has_criteria_info;
  Dwg_AECCAlignmentCurveDetails_SuperelevationCriteriaInfo criteria_info;
  BITCODE_B unknown_b1;
  BITCODE_B unknown_b2;
  BITCODE_B unknown_b3;
  BITCODE_BD unknown_b8;
  BITCODE_BD unknown_c0;
  BITCODE_B unknown_c8;
  BITCODE_B unknown_c9;
  BITCODE_B unknown_ca;
  BITCODE_BD unknown_d8;
  BITCODE_BD unknown_e0;
  BITCODE_BD unknown_e8;
  BITCODE_BD unknown_d0;
} Dwg_AECCAlignmentCurveDetails;

/* AECCAlignmentSEData (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSEData
{
  Dwg_AECCAlignmentCrossSlope cross_slope;
  Dwg_AECCAlignmentSEParameter parameter;
} Dwg_AECCAlignmentSEData;

typedef struct _dwg_AECCAlignmentSECriticalStation_se_data
{
  Dwg_AECCAlignmentSEData item;
} Dwg_AECCAlignmentSECriticalStation_se_data;

/* AECCAlignmentSECriticalStation (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSECriticalStation
{
  Dwg_AECCAlignmentCurveStationData station_data;
  BITCODE_BL num_se_data;
  Dwg_AECCAlignmentSECriticalStation_se_data *se_data;
} Dwg_AECCAlignmentSECriticalStation;

typedef struct _dwg_AECCAlignmentCurveData_se_critical_stations
{
  Dwg_AECCAlignmentSECriticalStation item;
} Dwg_AECCAlignmentCurveData_se_critical_stations;

typedef struct _dwg_AECCAlignmentCurveData_station_data
{
  Dwg_AECCAlignmentCurveStationData item;
} Dwg_AECCAlignmentCurveData_station_data;

/* AECCAlignmentCurveData (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCurveData
{
  Dwg_AECCAlignmentCurveGeometry entity_subtype;
  Dwg_AECCAlignmentCurveGeometry unknown_20;
  Dwg_AECCAlignmentCurveDetails curve_details;
  BITCODE_BL num_se_critical_stations;
  Dwg_AECCAlignmentCurveData_se_critical_stations *se_critical_stations;
  BITCODE_BL num_station_data;
  Dwg_AECCAlignmentCurveData_station_data *station_data;
} Dwg_AECCAlignmentCurveData;

typedef struct _dwg_AECCAlignmentCurveData_Cant_cant_critical_stations
{
  Dwg_AECCAlignmentCantCriticalStation item;
} Dwg_AECCAlignmentCurveData_Cant_cant_critical_stations;

typedef struct _dwg_AECCAlignmentCurveData_Cant_station_data
{
  Dwg_AECCAlignmentCurveStationData item;
} Dwg_AECCAlignmentCurveData_Cant_station_data;

/* AECCAlignmentCurveData_Cant (AecBase.tx) */
typedef struct _dwg_AECCAlignmentCurveData_Cant
{
  Dwg_AECCAlignmentCurveGeometry entity_subtype;
  Dwg_AECCAlignmentCurveGeometry unknown_20;
  Dwg_AECCAlignmentCurveDetails curve_details;
  BITCODE_BL num_cant_critical_stations;
  Dwg_AECCAlignmentCurveData_Cant_cant_critical_stations *cant_critical_stations;
  BITCODE_BL num_station_data;
  Dwg_AECCAlignmentCurveData_Cant_station_data *station_data;
  BITCODE_BD equilibrium_cant;
  BITCODE_BD maximum_allowable_cant_deficiency;
} Dwg_AECCAlignmentCurveData_Cant;

/* AECCSmartString (AecBase.tx) */
typedef struct _dwg_AECCSmartString
{
  BITCODE_BL id;
  BITCODE_T text;
} Dwg_AECCSmartString;

/* AECCBinaryDataString (AecBase.tx) */
typedef struct _dwg_AECCBinaryDataString
{
  BITCODE_BL num_bytes;
  BITCODE_TF data;
  BITCODE_BS num_chars;
  BITCODE_TF chars;
} Dwg_AECCBinaryDataString;

/* AECCSmartReference (AecBase.tx) */
typedef struct _dwg_AECCSmartReference
{
  BITCODE_RC type;
  BITCODE_H soft_target;
  BITCODE_H target;
  BITCODE_RC flag;
  BITCODE_T handle;
  BITCODE_H path;
} Dwg_AECCSmartReference;

/* AECCVariantExpression (AecBase.tx) */
typedef struct _dwg_AECCVariantExpression
{
  BITCODE_T expression;
  BITCODE_B has_expression; /* expression is not empty */
  Dwg_AECCExpressionData data;
} Dwg_AECCVariantExpression;

typedef struct _dwg_AECCVariant2_variants
{
  BITCODE_B unused;
} Dwg_AECCVariant2_variants;

typedef struct _dwg_AECCVariant2_records
{
  BITCODE_TF record;
} Dwg_AECCVariant2_records;

/* AECCVariant2 (AecBase.tx) */
typedef struct _dwg_AECCVariant2
{
  BITCODE_BL id;
  BITCODE_T name;
  BITCODE_BL int32_value;
  BITCODE_BD double_value;
  BITCODE_RC bool_value;
  BITCODE_T string_value;
  BITCODE_2RD point2d_value;
  BITCODE_3BD point3d_value;
  BITCODE_BL smart_string_id;
  Dwg_AECCSmartString smart_string_value;
  BITCODE_BL num_int32_array_value;
  BITCODE_BL *int32_array_value;
  BITCODE_BL num_double_array_value;
  BITCODE_BD *double_array_value;
  BITCODE_CMC color_value;
  BITCODE_H soft_pointer_value;
  BITCODE_H hard_pointer_value;
  BITCODE_H soft_owner_value;
  BITCODE_H hard_owner_value;
  BITCODE_TF int64_value;
  BITCODE_TF guid_value;
  Dwg_AECCBinaryDataString binary_string_value;
  BITCODE_BL num_variants;
  Dwg_AECCVariant2_variants *variants;
  Dwg_AECCSmartReference reference_value;
  Dwg_AECCVariantExpression expression_value;
  BITCODE_BL num_records;
  Dwg_AECCVariant2_records *records;
} Dwg_AECCVariant2;

typedef struct _dwg_AECCVariant1_variants
{
  Dwg_AECCVariant2 variant;
} Dwg_AECCVariant1_variants;

typedef struct _dwg_AECCVariant1_records
{
  BITCODE_TF record;
} Dwg_AECCVariant1_records;

/* AECCVariant1 (AecBase.tx) */
typedef struct _dwg_AECCVariant1
{
  BITCODE_BL id;
  BITCODE_T name;
  BITCODE_BL int32_value;
  BITCODE_BD double_value;
  BITCODE_RC bool_value;
  BITCODE_T string_value;
  BITCODE_2RD point2d_value;
  BITCODE_3BD point3d_value;
  BITCODE_BL smart_string_id;
  Dwg_AECCSmartString smart_string_value;
  BITCODE_BL num_int32_array_value;
  BITCODE_BL *int32_array_value;
  BITCODE_BL num_double_array_value;
  BITCODE_BD *double_array_value;
  BITCODE_CMC color_value;
  BITCODE_H soft_pointer_value;
  BITCODE_H hard_pointer_value;
  BITCODE_H soft_owner_value;
  BITCODE_H hard_owner_value;
  BITCODE_TF int64_value;
  BITCODE_TF guid_value;
  Dwg_AECCBinaryDataString binary_string_value;
  BITCODE_BL num_variants;
  Dwg_AECCVariant1_variants *variants;
  Dwg_AECCSmartReference reference_value;
  Dwg_AECCVariantExpression expression_value;
  BITCODE_BL num_records;
  Dwg_AECCVariant1_records *records;
} Dwg_AECCVariant1;

typedef struct _dwg_AECCVariant_variants
{
  Dwg_AECCVariant1 variant;
} Dwg_AECCVariant_variants;

typedef struct _dwg_AECCVariant_records
{
  BITCODE_TF record;
} Dwg_AECCVariant_records;

/* AECCVariant (AecBase.tx) */
typedef struct _dwg_AECCVariant
{
  BITCODE_BL id;
  BITCODE_T name;
  BITCODE_BL int32_value;
  BITCODE_BD double_value;
  BITCODE_RC bool_value;
  BITCODE_T string_value;
  BITCODE_2RD point2d_value;
  BITCODE_3BD point3d_value;
  BITCODE_BL smart_string_id;
  Dwg_AECCSmartString smart_string_value;
  BITCODE_BL num_int32_array_value;
  BITCODE_BL *int32_array_value;
  BITCODE_BL num_double_array_value;
  BITCODE_BD *double_array_value;
  BITCODE_CMC color_value;
  BITCODE_H soft_pointer_value;
  BITCODE_H hard_pointer_value;
  BITCODE_H soft_owner_value;
  BITCODE_H hard_owner_value;
  BITCODE_TF int64_value;
  BITCODE_TF guid_value;
  Dwg_AECCBinaryDataString binary_string_value;
  BITCODE_BL num_variants;
  Dwg_AECCVariant_variants *variants;
  Dwg_AECCSmartReference reference_value;
  Dwg_AECCVariantExpression expression_value;
  BITCODE_BL num_records;
  Dwg_AECCVariant_records *records;
} Dwg_AECCVariant;

typedef struct _dwg_AECCVariantArray_variants
{
  Dwg_AECCVariant variant;
} Dwg_AECCVariantArray_variants;

/* AECCVariantArray (AecBase.tx) */
typedef struct _dwg_AECCVariantArray
{
  BITCODE_BL num_variants;
  Dwg_AECCVariantArray_variants *variants;
} Dwg_AECCVariantArray;

/* AECCBaseLabelTraits (AeccLand.tx) */
typedef struct _dwg_AECCBaseLabelTraits
{
  BITCODE_B unknown_18;
  Dwg_AECCVariantArray unknown_20;
  BITCODE_RC unknown_38;
} Dwg_AECCBaseLabelTraits;

/* AECCAlignmentLabelOffset (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentLabelOffset
{
  BITCODE_BD unknown_40;
  BITCODE_BL unknown_48;
  Dwg_AECCBaseLabelTraits traits;
} Dwg_AECCAlignmentLabelOffset;

/* AECCAlignmentLabelOffsetInt (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentLabelOffsetInt
{
  BITCODE_BD int_offset;
  Dwg_AECCAlignmentLabelOffset offset;
} Dwg_AECCAlignmentLabelOffsetInt;

typedef struct _dwg_AECCAlignmentLabelItem_unknown_60
{
  Dwg_AECCAlignmentLabelOffsetInt item;
} Dwg_AECCAlignmentLabelItem_unknown_60;

/* AECCAlignmentLabelItem (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentLabelItem
{
  BITCODE_BL unknown_18;
  Dwg_AECCSmartString unknown_20;
  BITCODE_H label_style;
  BITCODE_B is_start_station_enabled;
  BITCODE_B is_end_station_enabled;
  BITCODE_BD start_station;
  BITCODE_BD end_station;
  BITCODE_BL dimension_anchor_opt;
  BITCODE_BD dimension_anchor_value;
  BITCODE_BD unknown_58;
  BITCODE_BL num_unknown_60;
  Dwg_AECCAlignmentLabelItem_unknown_60 *unknown_60;
  BITCODE_B has_unknown_78;
  Dwg_AECCAlignmentLabelOffset unknown_78;
  BITCODE_B has_unknown_80;
  Dwg_AECCAlignmentLabelOffset unknown_80;
} Dwg_AECCAlignmentLabelItem;

/* AECCAlignmentLabelData (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentLabelData
{
  BITCODE_BD parameter;
  BITCODE_BL segment_number;
  Dwg_AECCBaseLabelTraits traits;
  BITCODE_BL id;
  BITCODE_BL unknown_50;
  BITCODE_BL subentity_id;
} Dwg_AECCAlignmentLabelData;

/* AECCAlignmentSegmentLabelData (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSegmentLabelData
{
  Dwg_AECCAlignmentLabelData base;
  BITCODE_BL unknown_58;
} Dwg_AECCAlignmentSegmentLabelData;

typedef struct _dwg_AECCAlignmentSegmentLabel_label_data
{
  BITCODE_BL data_type;
  Dwg_AECCAlignmentSegmentLabelData data;
} Dwg_AECCAlignmentSegmentLabel_label_data;

/* AECCAlignmentSegmentLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSegmentLabel
{
  Dwg_AECCAlignmentLabelItem base;
  BITCODE_BL num_label_data;
  Dwg_AECCAlignmentSegmentLabel_label_data *label_data;
} Dwg_AECCAlignmentSegmentLabel;

/* AECCAlignmentCurveLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentCurveLabel
{
  Dwg_AECCAlignmentSegmentLabel base;
} Dwg_AECCAlignmentCurveLabel;

/* AECCAlignmentDesignSpeed (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentDesignSpeed
{
  BITCODE_BS speed_number;
  BITCODE_BD station;
  BITCODE_BD value;
  BITCODE_T comment;
  BITCODE_TF guid;
} Dwg_AECCAlignmentDesignSpeed;

/* AECCAlignmentMajorStationLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentMajorStationLabel
{
  Dwg_AECCAlignmentLabelItem base;
  BITCODE_BD increment;
  BITCODE_BL num_unknown_88;
  BITCODE_BD *unknown_88;
} Dwg_AECCAlignmentMajorStationLabel;

/* AECCAlignmentDesignSpeedLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentDesignSpeedLabel
{
  Dwg_AECCAlignmentMajorStationLabel base;
} Dwg_AECCAlignmentDesignSpeedLabel;

typedef struct _dwg_AECCAlignmentEntity_regression_data
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_B unknown_30;
  BITCODE_B unknown_31;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
  BITCODE_BL unknown_3c;
} Dwg_AECCAlignmentEntity_regression_data;

typedef struct _dwg_AECCAlignmentEntity_segments
{
  BITCODE_BL type;
  BITCODE_BL num_points;
  BITCODE_2RD *points;
} Dwg_AECCAlignmentEntity_segments;

/* AECCAlignmentEntity (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentEntity
{
  BITCODE_BL type;
  BITCODE_BL insertion_rule;
  BITCODE_B has_insertion_point;
  BITCODE_2RD insertion_point;
  BITCODE_B cbd_unknown_c;
  BITCODE_T cbd_unknown_10;
  BITCODE_T cbd_unknown_18;
  BITCODE_T cbd_unknown_20;
  BITCODE_BD cbd_unknown_28;
  BITCODE_BD cbd_unknown_30;
  BITCODE_BD cbd_unknown_38;
  BITCODE_BL num_cbd_unknown_40;
  BITCODE_BD *cbd_unknown_40;
  BITCODE_BL id;
  BITCODE_BL entity_id_before;
  BITCODE_BL entity_id_after;
  BITCODE_BL spiral_type;
  BITCODE_BL subtype;
  BITCODE_BL enum_6;
  BITCODE_BD double_4;
  BITCODE_BD double_14;
  BITCODE_BD double_5;
  BITCODE_BD double_15;
  BITCODE_BD double_6;
  BITCODE_BD double_18;
  BITCODE_2RD start_point;
  BITCODE_BD double_9;
  BITCODE_2RD point_d;
  BITCODE_BD double_8;
  BITCODE_BD double_19;
  BITCODE_2RD end_point;
  BITCODE_BD double_b;
  BITCODE_2RD point_e;
  BITCODE_BD double_a;
  BITCODE_B is_clockwise;
  BITCODE_2RD pass_through_point;
  BITCODE_BD double_2;
  BITCODE_T text_7;
  BITCODE_BL int_7;
  BITCODE_BL int_6;
  BITCODE_BL num_regression_data;
  Dwg_AECCAlignmentEntity_regression_data *regression_data;
  BITCODE_BL int_8;
  BITCODE_B bool_9;
  BITCODE_H object_1;
  BITCODE_BL int_9;
  BITCODE_B bool_a;
  BITCODE_2RD point_4;
  BITCODE_BD double_1;
  BITCODE_B bool_1;
  BITCODE_2RD vector_1;
  BITCODE_B bool_b;
  BITCODE_BL int_a;
  BITCODE_BL int_b;
  BITCODE_2RD point_5;
  BITCODE_B bool_c;
  BITCODE_BL int_c;
  BITCODE_BD double_3;
  BITCODE_BD double_f;
  BITCODE_BD double_1a;
  BITCODE_BD double_1b;
  BITCODE_BD double_1c;
  BITCODE_BD double_e;
  BITCODE_BD double_c;
  BITCODE_BD double_d;
  BITCODE_BD double_10;
  BITCODE_2RD point_b;
  BITCODE_2RD point_a;
  BITCODE_BL num_segments;
  Dwg_AECCAlignmentEntity_segments *segments;
  BITCODE_BD double_16;
  BITCODE_BD double_17;
} Dwg_AECCAlignmentEntity;

/* AECCAlignmentEntityIndex (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentEntityIndex
{
  BITCODE_BD num;
  BITCODE_T curve_group_index;
  BITCODE_T curve_group_sub_entity_index;
} Dwg_AECCAlignmentEntityIndex;

/* AECCAlignmentGeometryPointLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentGeometryPointLabel
{
  Dwg_AECCAlignmentLabelItem base;
  BITCODE_BL num_vec_88;
  BITCODE_BD *vec_88;
} Dwg_AECCAlignmentGeometryPointLabel;

/* AECCAlignmentLineLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentLineLabel
{
  Dwg_AECCAlignmentSegmentLabel base;
} Dwg_AECCAlignmentLineLabel;

/* AECCAlignmentMaskingRegion_UnkData02 (AecBase.tx) */
typedef struct _dwg_AECCAlignmentMaskingRegion_UnkData02
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  BITCODE_BL unknown_20;
  BITCODE_2RD unknown_28;
  BITCODE_2RD unknown_38;
} Dwg_AECCAlignmentMaskingRegion_UnkData02;

/* AECCAlignmentMaskingRegion (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentMaskingRegion
{
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_B unknown_28;
  BITCODE_T unknown_30;
  Dwg_AECCAlignmentMaskingRegion_UnkData02 unknown_48;
  Dwg_AECCAlignmentMaskingRegion_UnkData02 unknown_90;
  BITCODE_TF unknown_38;
  BITCODE_TF unknown_40;
} Dwg_AECCAlignmentMaskingRegion;

/* AECCAlignmentMinorStationLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentMinorStationLabel
{
  Dwg_AECCAlignmentMajorStationLabel base;
  BITCODE_BL parent_station;
} Dwg_AECCAlignmentMinorStationLabel;

/* AECCAlignmentSELane (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSELane
{
  Dwg_AECCAlignmentCrossSlope cross_slope;
  BITCODE_T unknown_20;
} Dwg_AECCAlignmentSELane;

/* AECCAlignmentSELimits (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSELimits
{
  Dwg_AECCAlignmentSELane lane;
  Dwg_AECCAlignmentSEParameter unknown_20;
  Dwg_AECCAlignmentSEParameter unknown_28;
} Dwg_AECCAlignmentSELimits;

/* AECCAlignmentSpiralLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSpiralLabel
{
  Dwg_AECCAlignmentSegmentLabel base;
} Dwg_AECCAlignmentSpiralLabel;

/* AECCAlignmentStationEquationLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentStationEquationLabel
{
  Dwg_AECCAlignmentMajorStationLabel base;
} Dwg_AECCAlignmentStationEquationLabel;

/* AECCAlignmentStationEquations (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentStationEquations
{
  BITCODE_BS equation_version;
  BITCODE_BD raw_station_back;
  BITCODE_TF guid;
  BITCODE_BD station_back;
  BITCODE_BD station_ahead;
  BITCODE_B is_increasing;
  BITCODE_T comment;
  BITCODE_T equation;
} Dwg_AECCAlignmentStationEquations;

/* AECCAlignmentSuperElevation (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentSuperElevation
{
  BITCODE_BD station;
  BITCODE_BL super_elevation_point_type;
  BITCODE_BL const_1;
  BITCODE_BD left_outside_shoulder;
  BITCODE_BD left_outside_lane;
  BITCODE_BD left_inside_shoulder;
  BITCODE_BD left_inside_lane;
  BITCODE_BL const_2;
  BITCODE_BD right_outside_shoulder;
  BITCODE_BD right_outside_lane;
  BITCODE_BD right_inside_shoulder;
  BITCODE_BD right_inside_lane;
  BITCODE_BD smoothing_curve_length;
  BITCODE_T unknown_70;
  BITCODE_BL unknown_78;
} Dwg_AECCAlignmentSuperElevation;

typedef struct _dwg_AECCAlignmentTangentIntersectionLabel_label_data
{
  BITCODE_BL data_type;
  Dwg_AECCAlignmentLabelData data;
} Dwg_AECCAlignmentTangentIntersectionLabel_label_data;

/* AECCAlignmentTangentIntersectionLabel (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentTangentIntersectionLabel
{
  Dwg_AECCAlignmentLabelItem base;
  BITCODE_BL num_label_data;
  Dwg_AECCAlignmentTangentIntersectionLabel_label_data *label_data;
} Dwg_AECCAlignmentTangentIntersectionLabel;

/* AECCAlignmentUnkSubObj (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentUnkSubObj
{
  BITCODE_TF guid;
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_B unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_BL unknown_58;
  BITCODE_BL unknown_5c;
  BITCODE_BL unknown_60;
  BITCODE_2RD unknown_68;
  BITCODE_2RD unknown_78;
  BITCODE_2RD unknown_88;
} Dwg_AECCAlignmentUnkSubObj;

/* AECCAlignmentUnkSubObj2 (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentUnkSubObj2
{
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_BD unknown_30;
  BITCODE_BD unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_BL unknown_44;
  BITCODE_BL unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_BL unknown_68;
  BITCODE_BL unknown_6c;
  BITCODE_BL unknown_70;
} Dwg_AECCAlignmentUnkSubObj2;

/* AECCAlignmentUnkSubObj3 (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentUnkSubObj3
{
  BITCODE_BL type;
  BITCODE_BD unknown_20;
  BITCODE_BL unknown_28;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_BD unknown_68;
  BITCODE_BD unknown_70;
  BITCODE_BD unknown_30;
  BITCODE_BL num_unknown_40;
  BITCODE_BD *unknown_40;
  BITCODE_BL unknown_38;
  BITCODE_BL unknown_2c;
} Dwg_AECCAlignmentUnkSubObj3;

typedef struct _dwg_AECCAlignmentUnkSubObj4_unknown_68
{
  Dwg_AECCAlignmentUnkSubObj2 item;
} Dwg_AECCAlignmentUnkSubObj4_unknown_68;

/* AECCAlignmentUnkSubObj4 (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentUnkSubObj4
{
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  BITCODE_H unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_B unknown_30;
  BITCODE_BD unknown_38;
  BITCODE_B unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_B has_unknown_60;
  Dwg_AECCAlignmentUnkSubObj3 unknown_60;
  Dwg_AECCAlignmentUnkSubObj4_unknown_68 *unknown_68;
  BITCODE_B unknown_80;
  BITCODE_B unknown_81;
  BITCODE_H unknown_88;
} Dwg_AECCAlignmentUnkSubObj4;

/* AECCAlignmentUnkSubObj5 (AeccLand.tx) */
typedef struct _dwg_AECCAlignmentUnkSubObj5
{
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  Dwg_AECCAlignmentUnkSubObj2 unknown_20;
  BITCODE_BD unknown_28;
} Dwg_AECCAlignmentUnkSubObj5;

/* AeccDbObjectIdNotificationData (AeccvBase.tx) */
typedef struct _dwg_AECCDbObjectIdNotificationData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_RC object_ref_type;
  BITCODE_H object_ref_soft_target;
  BITCODE_H object_ref_target;
  BITCODE_RC object_ref_flag;
  BITCODE_T object_ref_handle;
  BITCODE_H object_ref_path;
  BITCODE_RC flags;
  BITCODE_T object_version_guid;
  BITCODE_RC unknown_78;
  BITCODE_BS c3d_version;
} Dwg_AECCDbObjectIdNotificationData;

/* AECCAssemblyGroupEntry (AeccRoadway.tx) */
typedef struct _dwg_AECCAssemblyGroupEntry
{
  BITCODE_H subassembly_id;
  BITCODE_H base_subassembly_id;
  Dwg_AECCDbObjectIdNotificationData subassembly_ref;
  Dwg_AECCDbObjectIdNotificationData base_subassembly_ref;
  BITCODE_BL base_point_index;
  BITCODE_BD offset;
  BITCODE_BD unknown_128;
} Dwg_AECCAssemblyGroupEntry;

typedef struct _dwg_AECCAssemblyGroup_entries
{
  Dwg_AECCAssemblyGroupEntry entry;
} Dwg_AECCAssemblyGroup_entries;

/* AECCAssemblyGroup (AeccRoadway.tx) */
typedef struct _dwg_AECCAssemblyGroup
{
  BITCODE_T name;
  BITCODE_T description;
  BITCODE_BL num_entries;
  Dwg_AECCAssemblyGroup_entries *entries;
} Dwg_AECCAssemblyGroup;

typedef struct _dwg_AECCAssemblyOffsetNode_groups
{
  Dwg_AECCAssemblyGroup group;
} Dwg_AECCAssemblyOffsetNode_groups;

/* AECCAssemblyOffsetNode (AeccRoadway.tx) */
typedef struct _dwg_AECCAssemblyOffsetNode
{
  BITCODE_TF guid;
  BITCODE_T name;
  BITCODE_BD offset;
  BITCODE_BD unknown_30;
  BITCODE_BL num_groups;
  Dwg_AECCAssemblyOffsetNode_groups *groups;
} Dwg_AECCAssemblyOffsetNode;

/* AECCVAEntityImp (AecBase.tx) */
typedef struct _dwg_AECCVAEntityImp
{
  BITCODE_BL id;
  BITCODE_BL prev_id;
  BITCODE_BL next_id;
} Dwg_AECCVAEntityImp;

/* AECCVACurveImp (AecBase.tx) */
typedef struct _dwg_AECCVACurveImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_BL unknown_54;
} Dwg_AECCVACurveImp;

typedef struct _dwg_AECCBFParabolaImp_regression_data
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_B unknown_30;
  BITCODE_B unknown_31;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
  BITCODE_BL unknown_3c;
} Dwg_AECCBFParabolaImp_regression_data;

/* AECCBFParabolaImp (AecBase.tx) */
typedef struct _dwg_AECCBFParabolaImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_T unknown_90;
  BITCODE_BL unknown_98;
  BITCODE_BL unknown_9c;
  BITCODE_BL num_regression_data;
  Dwg_AECCBFParabolaImp_regression_data *regression_data;
  BITCODE_BL unknown_a8;
  BITCODE_B unknown_ac;
  BITCODE_H unknown_b0;
  BITCODE_BL unknown_b8;
} Dwg_AECCBFParabolaImp;

/* AECCBFParabola (AeccLand.tx) */
typedef struct _dwg_AECCBFParabola
{
  Dwg_AECCBFParabolaImp imp;
} Dwg_AECCBFParabola;

/* AECCBFVAlignFixedParabolaImp (AecBase.tx) */
typedef struct _dwg_AECCBFVAlignFixedParabolaImp
{
  Dwg_AECCBFParabolaImp base;
  BITCODE_2RD start_point;
  BITCODE_2RD unknown_d0;
  BITCODE_2RD end_point;
  BITCODE_BD unknown_f0;
  BITCODE_BD unknown_f8;
  BITCODE_B unknown_100;
  BITCODE_T unknown_108;
  BITCODE_BD unknown_110;
  BITCODE_BD unknown_118;
  BITCODE_BD unknown_120;
} Dwg_AECCBFVAlignFixedParabolaImp;

/* AECCBFVAlignFixedParabola (AeccLand.tx) */
typedef struct _dwg_AECCBFVAlignFixedParabola
{
  Dwg_AECCBFVAlignFixedParabolaImp imp;
} Dwg_AECCBFVAlignFixedParabola;

/* AECCBFVAlignFloatParabolaImp (AecBase.tx) */
typedef struct _dwg_AECCBFVAlignFloatParabolaImp
{
  Dwg_AECCBFParabolaImp base;
  BITCODE_B unknown_bc;
  BITCODE_BL unknown_c0;
  BITCODE_2RD unknown_c8;
  BITCODE_BL unknown_d8;
  BITCODE_BD unknown_e0;
  BITCODE_BD unknown_e8;
  BITCODE_BD unknown_f0;
  BITCODE_B unknown_f8;
  BITCODE_T unknown_100;
  BITCODE_BD unknown_108;
  BITCODE_BD unknown_110;
  BITCODE_BD unknown_118;
} Dwg_AECCBFVAlignFloatParabolaImp;

/* AECCBFVAlignFloatParabola (AeccLand.tx) */
typedef struct _dwg_AECCBFVAlignFloatParabola
{
  Dwg_AECCBFVAlignFloatParabolaImp imp;
} Dwg_AECCBFVAlignFloatParabola;

/* AECCBinaryData (AecBase.tx) */
typedef struct _dwg_AECCBinaryData
{
  BITCODE_BL num_bytes;
  BITCODE_TF data;
} Dwg_AECCBinaryData;

/* AECCProjectionInfo (AeccLand.tx) */
typedef struct _dwg_AECCProjectionInfo
{
  BITCODE_H projection_object;
  BITCODE_H style;
  BITCODE_BL elevation_options;
  BITCODE_H elevation_source;
  BITCODE_BD projection_elevation;
} Dwg_AECCProjectionInfo;

/* AECCBridgeProjectionInfo (AeccLand.tx) */
typedef struct _dwg_AECCBridgeProjectionInfo
{
  Dwg_AECCProjectionInfo base;
  BITCODE_B has_label_set;
  BITCODE_H label_set;
} Dwg_AECCBridgeProjectionInfo;

/* AECCCornerRadiusAlignmentData (AeccLand.tx) */
typedef struct _dwg_AECCCornerRadiusAlignmentData
{
  BITCODE_B has_unknown_20;
  Dwg_AECCAlignmentUnkSubObj4 unknown_20;
  BITCODE_B has_unknown_30;
  Dwg_AECCAlignmentUnkSubObj4 unknown_30;
  BITCODE_B has_unknown_40;
  Dwg_AECCAlignmentUnkSubObj5 unknown_40;
  BITCODE_B unknown_68;
  BITCODE_H unknown_48;
  BITCODE_H unknown_70;
  BITCODE_3BD unknown_78;
  BITCODE_BL unknown_50;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
} Dwg_AECCCornerRadiusAlignmentData;

/* AECCSubassemblyEnt (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyEnt
{
  BITCODE_BL num_vec_18;
  BITCODE_T *vec_18;
} Dwg_AECCSubassemblyEnt;

/* AECCSubassemblyPoint (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyPoint
{
  Dwg_AECCSubassemblyEnt base;
  BITCODE_BL automatic_property;
  BITCODE_BD unknown_38;
  BITCODE_BD location;
  BITCODE_BD unknown_48;
  BITCODE_3BD unknown_50;
} Dwg_AECCSubassemblyPoint;

typedef struct _dwg_AECCSubassemblyLink_point_indices
{
  BITCODE_RL index;
} Dwg_AECCSubassemblyLink_point_indices;

/* AECCSubassemblyLink (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyLink
{
  Dwg_AECCSubassemblyEnt base;
  BITCODE_BL display_type;
  BITCODE_B unknown_34;
  BITCODE_BD unknown_r1;
  BITCODE_BL num_point_indices;
  Dwg_AECCSubassemblyLink_point_indices *point_indices;
  BITCODE_BL num_point_indices_r1;
  BITCODE_BL *point_indices_r1;
} Dwg_AECCSubassemblyLink;

typedef struct _dwg_AECCSubassemblyShape_link_indices
{
  BITCODE_RL index;
} Dwg_AECCSubassemblyShape_link_indices;

typedef struct _dwg_AECCSubassemblyShape_unknown_50
{
  BITCODE_BL num_indices;
  BITCODE_BL *indices;
} Dwg_AECCSubassemblyShape_unknown_50;

/* AECCSubassemblyShape (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyShape
{
  Dwg_AECCSubassemblyEnt base;
  BITCODE_BL unknown_30;
  BITCODE_BL num_link_indices_r1;
  BITCODE_BL *link_indices_r1;
  BITCODE_BL num_link_indices;
  Dwg_AECCSubassemblyShape_link_indices *link_indices;
  BITCODE_BL num_unknown_50;
  Dwg_AECCSubassemblyShape_unknown_50 *unknown_50;
} Dwg_AECCSubassemblyShape;

typedef struct _dwg_AECCScriptProperty_object_refs
{
  BITCODE_H object_id;
  Dwg_AECCDbObjectIdNotificationData object_ref;
} Dwg_AECCScriptProperty_object_refs;

typedef struct _dwg_AECCScriptProperty_values
{
  BITCODE_T unknown_0;
  BITCODE_T unknown_8;
  BITCODE_BL unknown_10;
} Dwg_AECCScriptProperty_values;

/* AECCScriptProperty (AeccvBase.tx) */
typedef struct _dwg_AECCScriptProperty
{
  BITCODE_T name;
  BITCODE_BL type;
  BITCODE_BL unknown_24;
  BITCODE_T unknown_28;
  BITCODE_T unknown_30;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_B bool_value;
  BITCODE_BL int32_value;
  BITCODE_BD double_value;
  BITCODE_T string_value;
  BITCODE_H object_id;
  Dwg_AECCDbObjectIdNotificationData object_ref;
  BITCODE_3BD point3d_value;
  BITCODE_BL num_object_refs;
  Dwg_AECCScriptProperty_object_refs *object_refs;
  BITCODE_BL unknown_148;
  BITCODE_B unknown_e0;
  BITCODE_BS unknown_fa;
  BITCODE_T unknown_100;
  BITCODE_BS unknown_108;
  BITCODE_RCd unknown_10a;
  BITCODE_H unknown_e8;
  BITCODE_RC unknown_10b;
  BITCODE_BS unknown_10c;
  BITCODE_T unknown_f0;
  BITCODE_B unknown_f8;
  BITCODE_B has_values_list;
  BITCODE_BL num_values;
  Dwg_AECCScriptProperty_values *values;
  BITCODE_BS unknown_128;
  BITCODE_B unknown_12a;
} Dwg_AECCScriptProperty;

typedef struct _dwg_AECCScriptPropertyGroup_properties
{
  Dwg_AECCScriptProperty property;
} Dwg_AECCScriptPropertyGroup_properties;

/* AECCScriptPropertyGroup (AecBase.tx) */
typedef struct _dwg_AECCScriptPropertyGroup
{
  BITCODE_BL num_properties;
  Dwg_AECCScriptPropertyGroup_properties *properties;
} Dwg_AECCScriptPropertyGroup;

typedef struct _dwg_AECCSubassemblyData_points
{
  Dwg_AECCSubassemblyPoint point;
} Dwg_AECCSubassemblyData_points;

typedef struct _dwg_AECCSubassemblyData_links
{
  Dwg_AECCSubassemblyLink link;
} Dwg_AECCSubassemblyData_links;

typedef struct _dwg_AECCSubassemblyData_shapes
{
  Dwg_AECCSubassemblyShape shape;
} Dwg_AECCSubassemblyData_shapes;

typedef struct _dwg_AECCSubassemblyData_input_parameters_r1
{
  Dwg_AECCScriptPropertyGroup group;
} Dwg_AECCSubassemblyData_input_parameters_r1;

typedef struct _dwg_AECCSubassemblyData_input_parameters
{
  Dwg_AECCScriptPropertyGroup group;
} Dwg_AECCSubassemblyData_input_parameters;

typedef struct _dwg_AECCSubassemblyData_overridden_parameters_r1
{
  Dwg_AECCScriptPropertyGroup group;
} Dwg_AECCSubassemblyData_overridden_parameters_r1;

typedef struct _dwg_AECCSubassemblyData_overridden_parameters
{
  Dwg_AECCScriptPropertyGroup group;
} Dwg_AECCSubassemblyData_overridden_parameters;

/* AECCSubassemblyData (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyData
{
  BITCODE_BL has_overriden_geometry;
  BITCODE_H subassembly_id;
  Dwg_AECCDbObjectIdNotificationData subassembly_ref;
  BITCODE_BL num_points;
  Dwg_AECCSubassemblyData_points *points;
  BITCODE_BL num_links;
  Dwg_AECCSubassemblyData_links *links;
  BITCODE_BL num_shapes;
  Dwg_AECCSubassemblyData_shapes *shapes;
  BITCODE_3BD unknown_108;
  BITCODE_BD unknown_120;
  Dwg_AECCSubassemblyData_input_parameters_r1 *input_parameters_r1;
  Dwg_AECCSubassemblyData_input_parameters *input_parameters;
  Dwg_AECCSubassemblyData_overridden_parameters_r1 *overridden_parameters_r1;
  Dwg_AECCSubassemblyData_overridden_parameters *overridden_parameters;
  BITCODE_B unknown_r1_a;
  BITCODE_BL status;
  BITCODE_BL display_mode;
  BITCODE_B unknown_r1_b;
  BITCODE_BL unknown_100;
} Dwg_AECCSubassemblyData;

typedef struct _dwg_AECCCorridorItem_AngularCorrection_matrix
{
  BITCODE_BD value;
} Dwg_AECCCorridorItem_AngularCorrection_matrix;

/* AECCCorridorItem_AngularCorrection (AecBase.tx) */
typedef struct _dwg_AECCCorridorItem_AngularCorrection
{
  BITCODE_B is_valid;
  Dwg_AECCCorridorItem_AngularCorrection_matrix *matrix;
  BITCODE_3BD unknown_50;
} Dwg_AECCCorridorItem_AngularCorrection;

typedef struct _dwg_AECCCorridorItem_offset_nodes
{
  Dwg_AECCAssemblyOffsetNode node;
} Dwg_AECCCorridorItem_offset_nodes;

typedef struct _dwg_AECCCorridorItem_subassemblies
{
  BITCODE_H subassembly_id;
  Dwg_AECCDbObjectIdNotificationData subassembly_ref;
  Dwg_AECCSubassemblyData data;
} Dwg_AECCCorridorItem_subassemblies;

/* AECCCorridorItem (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorItem
{
  Dwg_AECCAssemblyOffsetNode base_node;
  BITCODE_BL num_offset_nodes;
  Dwg_AECCCorridorItem_offset_nodes *offset_nodes;
  BITCODE_BL num_subassemblies;
  Dwg_AECCCorridorItem_subassemblies *subassemblies;
  BITCODE_BL has_overriden_geometry;
  BITCODE_B is_correction_required;
  Dwg_AECCCorridorItem_AngularCorrection correction_58;
  Dwg_AECCCorridorItem_AngularCorrection correction_c0;
  BITCODE_BD unknown_128;
  BITCODE_BD unknown_130;
  BITCODE_B unknown_138;
  BITCODE_B unknown_139;
} Dwg_AECCCorridorItem;

/* AECCCorridorStation (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorStation
{
  BITCODE_BD station;
  Dwg_AECCCorridorItem item;
} Dwg_AECCCorridorStation;

typedef struct _dwg_AECCCorridorOffsetData_mapping
{
  BITCODE_BD key;
  BITCODE_BD value;
} Dwg_AECCCorridorOffsetData_mapping;

/* AECCCorridorOffsetData (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorOffsetData
{
  BITCODE_TF guid;
  BITCODE_H alignment_r1;
  BITCODE_H v_alignment_r1;
  BITCODE_H unknown_38;
  BITCODE_H unknown_40;
  BITCODE_H alignment;
  BITCODE_H v_alignment;
  BITCODE_TF unknown_28;
  BITCODE_BD unknown_58;
  BITCODE_TF unknown_30;
  BITCODE_BD unknown_60;
  BITCODE_B unknown_68;
  BITCODE_B unknown_69;
  BITCODE_BL num_mapping;
  Dwg_AECCCorridorOffsetData_mapping *mapping;
} Dwg_AECCCorridorOffsetData;

typedef struct _dwg_AECCCorridorRegion_stations
{
  Dwg_AECCCorridorStation station;
} Dwg_AECCCorridorRegion_stations;

typedef struct _dwg_AECCCorridorRegion_offset_nodes
{
  Dwg_AECCAssemblyOffsetNode node;
} Dwg_AECCCorridorRegion_offset_nodes;

typedef struct _dwg_AECCCorridorRegion_unknown_98
{
  BITCODE_BD unknown_0;
  BITCODE_T unknown_8;
} Dwg_AECCCorridorRegion_unknown_98;

typedef struct _dwg_AECCCorridorRegion_offset_data
{
  Dwg_AECCCorridorOffsetData data;
} Dwg_AECCCorridorRegion_offset_data;

typedef struct _dwg_AECCCorridorRegion_properties_r1
{
  Dwg_AECCScriptPropertyGroup group;
} Dwg_AECCCorridorRegion_properties_r1;

typedef struct _dwg_AECCCorridorRegion_properties
{
  Dwg_AECCScriptPropertyGroup group;
} Dwg_AECCCorridorRegion_properties;

typedef struct _dwg_AECCCorridorRegion_script_properties
{
  BITCODE_H unknown_0;
  Dwg_AECCCorridorRegion_properties_r1 *properties_r1;
  Dwg_AECCCorridorRegion_properties *properties;
} Dwg_AECCCorridorRegion_script_properties;

/* AECCCorridorRegion (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorRegion
{
  BITCODE_BL num_stations;
  Dwg_AECCCorridorRegion_stations *stations;
  BITCODE_H assembly;
  Dwg_AECCAssemblyOffsetNode base_node;
  BITCODE_BL num_offset_nodes;
  Dwg_AECCCorridorRegion_offset_nodes *offset_nodes;
  BITCODE_T unknown_58;
  BITCODE_T unknown_60;
  BITCODE_TF unknown_128;
  BITCODE_BD start_station;
  BITCODE_TF unknown_130;
  BITCODE_BD end_station;
  BITCODE_B unknown_78;
  BITCODE_B unknown_79;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
  BITCODE_BL unknown_90;
  BITCODE_BL num_unknown_98;
  Dwg_AECCCorridorRegion_unknown_98 *unknown_98;
  BITCODE_BD unknown_b0;
  BITCODE_BD unknown_b8;
  BITCODE_TF guid;
  BITCODE_BL unknown_138;
  BITCODE_BL unknown_13c;
  BITCODE_BL num_offset_data;
  Dwg_AECCCorridorRegion_offset_data *offset_data;
  BITCODE_BL num_script_properties;
  Dwg_AECCCorridorRegion_script_properties *script_properties;
  BITCODE_BL num_unknown_f0;
  BITCODE_BD *unknown_f0;
  BITCODE_B is_visible;
  BITCODE_BL unknown_10c;
  BITCODE_T unknown_110;
} Dwg_AECCCorridorRegion;

typedef struct _dwg_AECCCorridorFeatureItem_points
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_B unknown_20;
} Dwg_AECCCorridorFeatureItem_points;

typedef struct _dwg_AECCCorridorFeatureItem_lines
{
  BITCODE_BL num_points;
  Dwg_AECCCorridorFeatureItem_points *points;
} Dwg_AECCCorridorFeatureItem_lines;

/* AECCCorridorFeatureItem (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorFeatureItem
{
  BITCODE_T unknown_18;
  BITCODE_BL num_lines;
  Dwg_AECCCorridorFeatureItem_lines *lines;
} Dwg_AECCCorridorFeatureItem;

typedef struct _dwg_AECCCorridorFeatureCollection_items
{
  Dwg_AECCCorridorFeatureItem item;
} Dwg_AECCCorridorFeatureCollection_items;

/* AECCCorridorFeatureCollection (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorFeatureCollection
{
  BITCODE_B unknown_18;
  BITCODE_H alignment;
  BITCODE_TF unknown_28;
  BITCODE_BL num_items;
  Dwg_AECCCorridorFeatureCollection_items *items;
} Dwg_AECCCorridorFeatureCollection;

typedef struct _dwg_AECCCorridorBaseline_regions
{
  Dwg_AECCCorridorRegion region;
} Dwg_AECCCorridorBaseline_regions;

typedef struct _dwg_AECCCorridorBaseline_cached_features
{
  Dwg_AECCCorridorFeatureCollection features;
} Dwg_AECCCorridorBaseline_cached_features;

typedef struct _dwg_AECCCorridorBaseline_manually_added_stations
{
  BITCODE_TF station_guid;
  BITCODE_BD station;
  BITCODE_T description;
} Dwg_AECCCorridorBaseline_manually_added_stations;

/* AECCCorridorBaseline (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorBaseline
{
  BITCODE_H unknown_18;
  BITCODE_H alignment;
  BITCODE_H v_alignment;
  BITCODE_BL num_regions;
  Dwg_AECCCorridorBaseline_regions *regions;
  BITCODE_BL num_cached_features;
  Dwg_AECCCorridorBaseline_cached_features *cached_features;
  BITCODE_B unknown_60;
  BITCODE_B unknown_61;
  BITCODE_BL unknown_80;
  BITCODE_B unknown_62;
  BITCODE_T unknown_68;
  BITCODE_TF guid;
  BITCODE_BL num_manually_added_stations;
  Dwg_AECCCorridorBaseline_manually_added_stations *manually_added_stations;
} Dwg_AECCCorridorBaseline;

/* AECCCorridorFeatureStyle (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorFeatureStyle
{
  BITCODE_T unknown_18;
  BITCODE_B unknown_20;
  BITCODE_B is_connected;
  BITCODE_H feature_line_style;
  BITCODE_BL num_unknown_30;
  BITCODE_T *unknown_30;
} Dwg_AECCCorridorFeatureStyle;

typedef struct _dwg_AECCCorridorPart_items
{
  Dwg_AECCCorridorItem item;
} Dwg_AECCCorridorPart_items;

/* AECCCorridorPart (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorPart
{
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  BITCODE_T unknown_28;
  BITCODE_BL unknown_20;
  BITCODE_BL num_items;
  Dwg_AECCCorridorPart_items *items;
  Dwg_AECCCorridorItem item_r1;
} Dwg_AECCCorridorPart;

/* AECCCorridorSlopePattern_FeatureLineInfo (AecBase.tx) */
typedef struct _dwg_AECCCorridorSlopePattern_FeatureLineInfo
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_T unknown_8;
  BITCODE_B unknown_10;
} Dwg_AECCCorridorSlopePattern_FeatureLineInfo;

/* AECCCorridorSlopePattern (AeccRoadway.tx) */
typedef struct _dwg_AECCCorridorSlopePattern
{
  Dwg_AECCCorridorSlopePattern_FeatureLineInfo feature_line_18;
  Dwg_AECCCorridorSlopePattern_FeatureLineInfo feature_line_30;
  BITCODE_B unknown_48;
  BITCODE_B unknown_49;
  BITCODE_H unknown_50;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_B unknown_68;
  BITCODE_B unknown_69;
} Dwg_AECCCorridorSlopePattern;

typedef struct _dwg_AECCDbTreeNode_children
{
  BITCODE_H node;
  Dwg_AECCSmartString name;
} Dwg_AECCDbTreeNode_children;

typedef struct _dwg_AECCDbTreeNode_ref_children
{
  BITCODE_H node;
  Dwg_AECCSmartString name;
} Dwg_AECCDbTreeNode_ref_children;

typedef struct _dwg_AECCDbTreeNode_rows
{
  BITCODE_BL key;
  BITCODE_H value;
} Dwg_AECCDbTreeNode_rows;

typedef struct _dwg_AECCDbTreeNode_attribute_tables
{
  BITCODE_BL id;
  BITCODE_T name;
  BITCODE_T class_name;
  BITCODE_BL num_rows;
  BITCODE_B class_name_is_class_AeccAttributeTable_int_class_AcDbHardPointerId_; /* class_name is "class AeccAttributeTable<int,class AcDbHardPointerId>" */
  Dwg_AECCDbTreeNode_rows *rows;
} Dwg_AECCDbTreeNode_attribute_tables;

typedef struct _dwg_AECCDbTreeNode_property_dependents
{
  BITCODE_BL id;
  BITCODE_T name;
  BITCODE_H node;
} Dwg_AECCDbTreeNode_property_dependents;

/* AeccDbTreeNode, AECC_TREE_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbTreeNode
{
  BITCODE_BS c3d_version;
  Dwg_AECCSmartString name;
  BITCODE_T description;
  BITCODE_BL num_children;
  Dwg_AECCDbTreeNode_children *children;
  BITCODE_BL num_ref_children;
  Dwg_AECCDbTreeNode_ref_children *ref_children;
  Dwg_AECCVariantArray properties_r1;
  BITCODE_B has_properties;
  Dwg_AECCVariantArray properties;
  BITCODE_B has_attribute_tables;
  BITCODE_BL num_attribute_tables;
  Dwg_AECCDbTreeNode_attribute_tables *attribute_tables;
  BITCODE_BL num_property_dependents;
  Dwg_AECCDbTreeNode_property_dependents *property_dependents;
} Dwg_AECCDbTreeNode;

/* AeccDbXTreeNode, AECC_XTREE_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbXTreeNode
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL num_references;
  BITCODE_H *references;
} Dwg_AECCDbXTreeNode;

typedef struct _dwg_AECCDbStyle_components
{
  BITCODE_BL id;
  Dwg_AECDispCompEnt component;
} Dwg_AECCDbStyle_components;

typedef struct _dwg_AECCDbStyle_display_comps
{
  BITCODE_BL num_components;
  Dwg_AECCDbStyle_components *components;
} Dwg_AECCDbStyle_display_comps;

typedef struct _dwg_AECCDbStyle_components_34
{
  BITCODE_BL id;
  Dwg_AECDispCompEnt component;
} Dwg_AECCDbStyle_components_34;

typedef struct _dwg_AECCDbStyle_display_comps_34
{
  BITCODE_BL num_components;
  Dwg_AECCDbStyle_components_34 *components_34;
} Dwg_AECCDbStyle_display_comps_34;

typedef struct _dwg_AECCDbStyle_hatches
{
  BITCODE_BL id;
  Dwg_AECDispCompHatch hatch;
} Dwg_AECCDbStyle_hatches;

typedef struct _dwg_AECCDbStyle_display_hatches
{
  BITCODE_BL num_hatches;
  Dwg_AECCDbStyle_hatches *hatches;
} Dwg_AECCDbStyle_display_hatches;

typedef struct _dwg_AECCDbStyle_hatches_34
{
  BITCODE_BL id;
  Dwg_AECDispCompHatch hatch;
} Dwg_AECCDbStyle_hatches_34;

typedef struct _dwg_AECCDbStyle_display_hatches_34
{
  BITCODE_BL num_hatches;
  Dwg_AECCDbStyle_hatches_34 *hatches_34;
} Dwg_AECCDbStyle_display_hatches_34;

/* AeccDbStyle, AECC_STYLE (AeccvBase.tx) */
typedef struct _dwg_AECCDbStyle
{
  Dwg_AECCDbXTreeNode base;
  Dwg_AECCDbStyle_display_comps *display_comps;
  Dwg_AECCDbStyle_display_comps_34 *display_comps_34;
  Dwg_AECCDbStyle_display_hatches *display_hatches;
  Dwg_AECCDbStyle_display_hatches_34 *display_hatches_34;
} Dwg_AECCDbStyle;

typedef struct _dwg_AECCDbAlignStnLabelsDlgTemplate_labels
{
  BITCODE_T labeling_class;
  Dwg_AECCVariantArray properties;
  BITCODE_B unknown_20;
  BITCODE_B labeling_class_is_AeccDbAlignmentGeomPointLabeling; /* labeling_class is "AeccDbAlignmentGeomPointLabeling" */
  BITCODE_BL num_geometry_point_types;
  BITCODE_BL *geometry_point_types;
  BITCODE_B labeling_class_is_AeccDbAlignmentVAGeomPointLabeling; /* labeling_class is "AeccDbAlignmentVAGeomPointLabeling" */
  BITCODE_B labeling_class_is_AeccDbVAlignmentHAGeomPointLabeling; /* labeling_class is "AeccDbVAlignmentHAGeomPointLabeling" */
  BITCODE_B labeling_class_is_AeccDbAlignmentSuperelevationLabeling; /* labeling_class is "AeccDbAlignmentSuperelevationLabeling" */
  BITCODE_B labeling_class_is_AeccDbAlignmentCantLabeling; /* labeling_class is "AeccDbAlignmentCantLabeling" */
  BITCODE_BL unknown_40;
  BITCODE_BL labeling_type;
  Dwg_AECCSmartString unknown_name;
  BITCODE_H label_style;
  BITCODE_B unknown_b1;
  BITCODE_B unknown_b2;
  BITCODE_BD unknown_bd1;
  BITCODE_BD unknown_bd2;
  BITCODE_BD increment;
  BITCODE_BL unknown_enum;
  BITCODE_BD unknown_bd3;
  BITCODE_BD unknown_bd4;
  BITCODE_B unknown_b3;
  BITCODE_B unknown_b4;
} Dwg_AECCDbAlignStnLabelsDlgTemplate_labels;

typedef struct _dwg_AECCDbAlignStnLabelsDlgTemplate_labels_r1
{
  BITCODE_BL labeling_type;
  Dwg_AECCSmartString unknown_name;
  BITCODE_H label_style;
  BITCODE_B unknown_b1;
  BITCODE_B unknown_b2;
  BITCODE_BD unknown_bd1;
  BITCODE_BD unknown_bd2;
  BITCODE_BD increment;
  BITCODE_BL unknown_enum;
  BITCODE_BD unknown_bd3;
  BITCODE_BD unknown_bd4;
  BITCODE_B unknown_b3;
  BITCODE_B unknown_b4;
} Dwg_AECCDbAlignStnLabelsDlgTemplate_labels_r1;

/* AeccDbAlignStnLabelsDlgTemplate, AECC_ALIGNMENT_LABEL_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignStnLabelsDlgTemplate
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_labels;
  Dwg_AECCDbAlignStnLabelsDlgTemplate_labels *labels;
  BITCODE_BL num_labels_r1;
  Dwg_AECCDbAlignStnLabelsDlgTemplate_labels_r1 *labels_r1;
} Dwg_AECCDbAlignStnLabelsDlgTemplate;

/* AeccDbEntity, AECC_ENTITY (AeccvBase.tx) */
typedef struct _dwg_AECCDbEntity
{
  Dwg_AECDbEntity base;
  BITCODE_BS c3d_version;
} Dwg_AECCDbEntity;

/* AeccDbFeature, AECC_FEATURE (AeccLand.tx) */
typedef struct _dwg_AECCDbFeature
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbFeature;

/* AeccDbAlignment, AECC_ALIGNMENT (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignment
{
  Dwg_AECCDbFeature base;
} Dwg_AECCDbAlignment;

/* AeccDbLabeling, AECC_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbLabeling
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbLabeling;

/* AeccDbAutoFeatureLabeling, AECC_AUTO_FEATURE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAutoFeatureLabeling
{
  Dwg_AECCDbLabeling base;
} Dwg_AECCDbAutoFeatureLabeling;

/* AeccDbAlignmentLabeling, AECC_ALIGNMENT_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbAlignmentLabeling;

/* AeccDbAlignmentCantLabeling, AECC_ALIGNMENT_CANT_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentCantLabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentCantLabeling;

/* AeccDbLabel, AECC_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbLabel
{
  Dwg_AECCDbLabeling base;
} Dwg_AECCDbLabel;

/* AeccDbFeatureLabel, AECC_FEATURE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbFeatureLabel
{
  Dwg_AECCDbLabel base;
} Dwg_AECCDbFeatureLabel;

/* AeccDbAlignmentCurveLabel, AECC_ALIGNMENT_CURVE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentCurveLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbAlignmentCurveLabel;

typedef struct _dwg_AECCDbAlignmentDesignCheckSet_design_checks
{
  BITCODE_BL unknown_0;
  BITCODE_B unknown_4;
  BITCODE_H unknown_8;
  BITCODE_BL unknown_10;
  BITCODE_BL unknown_14;
  BITCODE_T unknown_18;
  BITCODE_BL unknown_20;
} Dwg_AECCDbAlignmentDesignCheckSet_design_checks;

/* AeccDbAlignmentDesignCheckSet, AECC_ALIGNMENT_DESIGN_CHECK_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentDesignCheckSet
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_design_checks;
  Dwg_AECCDbAlignmentDesignCheckSet_design_checks *design_checks;
} Dwg_AECCDbAlignmentDesignCheckSet;

/* AeccDbAlignmentDesignSpeedLabeling, AECC_ALIGNMENT_DESIGNSPEED_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentDesignSpeedLabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentDesignSpeedLabeling;

/* AeccDbAlignmentGeomPointLabeling, AECC_ALIGNMENT_GEOMPOINT_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentGeomPointLabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentGeomPointLabeling;

/* AeccDbAlignmentIndexedPILabel, AECC_ALIGNMENT_INDEXED_PI_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentIndexedPILabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbAlignmentIndexedPILabel;

/* AeccDbAlignmentStationLabeling, AECC_ALIGNMENT_STATION_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentStationLabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentStationLabeling;

/* AeccDbAlignmentMinorStationLabeling, AECC_ALIGNMENT_MINOR_STATION_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentMinorStationLabeling
{
  Dwg_AECCDbAlignmentStationLabeling base;
} Dwg_AECCDbAlignmentMinorStationLabeling;

/* AeccDbAlignmentPILabel, AECC_ALIGNMENT_PI_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentPILabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbAlignmentPILabel;

/* AeccDbAlignmentPILabeling, AECC_ALIGNMENT_PI_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentPILabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentPILabeling;

/* AeccDbAlignmentParcelNode, AECC_ALIGNMENT_PARCEL_NODE (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentParcelNode
{
  Dwg_AECCDbTreeNode base;
} Dwg_AECCDbAlignmentParcelNode;

/* AeccDbAlignmentSpiralLabel, AECC_ALIGNMENT_SPIRAL_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentSpiralLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbAlignmentSpiralLabel;

/* AeccDbAlignmentStaEquLabeling, AECC_ALIGNMENT_STAEQU_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentStaEquLabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentStaEquLabeling;

/* AeccDbAlignmentStyle, AECC_ALIGNMENT_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbAlignmentStyle;

/* AeccDbAlignmentSuperelevationLabeling, AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentSuperelevationLabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentSuperelevationLabeling;

/* AeccDbScheduleTable, AECC_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbScheduleTable
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbScheduleTable;

/* AeccDbAlignmentTable, AECC_ALIGNMENT_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbAlignmentTable;

/* AeccDbAlignmentTangentLabel, AECC_ALIGNMENT_TANGENT_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentTangentLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbAlignmentTangentLabel;

/* AeccDbAlignmentVAGeomPointLabeling, AECC_ALIGNMENT_VAGEOMPOINT_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbAlignmentVAGeomPointLabeling
{
  Dwg_AECCDbAlignmentLabeling base;
} Dwg_AECCDbAlignmentVAGeomPointLabeling;

typedef struct _dwg_AECCDbAnnotation_unknown_160
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_T unknown_8;
} Dwg_AECCDbAnnotation_unknown_160;

/* AeccDbAnnotation, AECC_ANNOTATION (AeccLand.tx) */
typedef struct _dwg_AECCDbAnnotation
{
  Dwg_AECCDbStyle base;
  BITCODE_BL unknown_140;
  BITCODE_BL unknown_144;
  BITCODE_H text_style;
  BITCODE_H unknown_r1;
  BITCODE_BD text_height;
  Dwg_AECCSmartString text_height_expr;
  Dwg_AECCDbAnnotation_unknown_160 *unknown_160;
  BITCODE_BL unknown_178;
  BITCODE_H label_style_collector;
  BITCODE_BL overridden_flags;
  BITCODE_BL overridden_flags2;
  BITCODE_BL locked_flags;
  BITCODE_BL locked_flags2;
  BITCODE_B collector_visibility;
  BITCODE_B visibility;
  BITCODE_B background_mask;
  BITCODE_B tag_display_mode;
  Dwg_AECCSmartString anchor_component;
  BITCODE_BL anchor_point;
  BITCODE_BL orientation_reference;
  BITCODE_BL forced_insertion;
  BITCODE_B force_inside_curve_b;
  BITCODE_BL force_inside_curve;
  BITCODE_BL comp_layout_mode;
  BITCODE_BL plan_readable;
  BITCODE_BD readability_bias;
  BITCODE_B flip_anchors_with_text;
  BITCODE_BD x_offset;
  Dwg_AECCSmartString x_offset_expr;
  BITCODE_BD y_offset;
  Dwg_AECCSmartString y_offset_expr;
  BITCODE_B border_visibility;
  BITCODE_BD border_gap;
  BITCODE_B leader_visibility;
  BITCODE_B unknown_201;
  BITCODE_B leader_type;
  BITCODE_B unknown_208;
  BITCODE_BD leader_arrow_head_size;
  BITCODE_H leader_arrow_head_style;
  BITCODE_CMC color;
  BITCODE_H layer;
  BITCODE_H linetype;
  BITCODE_BL lineweight;
  BITCODE_CMC border_color;
  BITCODE_H border_linetype;
  BITCODE_BL border_lineweight;
  BITCODE_BL border_type;
  BITCODE_CMC leader_color;
  BITCODE_H leader_linetype;
  BITCODE_BL leader_lineweight;
  BITCODE_BL leader_attachment;
  BITCODE_BL num_unknown_2b8;
  BITCODE_H *unknown_2b8;
  Dwg_AECCVariantArray unknown_2d0;
  BITCODE_BL class_overridden_flags;
  BITCODE_BL class_locked_flags;
} Dwg_AECCDbAnnotation;

/* AeccDbGeo_aec, AECC_GEO_AEC (AeccvBase.tx) */
typedef struct _dwg_AECCDbGeo_aec
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbGeo_aec;

/* AeccDbGeo, AECC_GEO (AeccvBase.tx) */
typedef struct _dwg_AECCDbGeo
{
  Dwg_AECCDbGeo_aec base;
} Dwg_AECCDbGeo;

/* AeccDbPressurePart, AECC_PRESSURE_PART (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePart
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbPressurePart;

/* AeccDbAppurtenance, AECC_APPURTENANCE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbAppurtenance
{
  Dwg_AECCDbPressurePart base;
} Dwg_AECCDbAppurtenance;

/* AeccDbPressurePartLabel, AECC_PRESSUREPART_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePartLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbPressurePartLabel;

/* AeccDbAppurtenanceLabel, AECC_APPURTENANCE_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbAppurtenanceLabel
{
  Dwg_AECCDbPressurePartLabel base;
} Dwg_AECCDbAppurtenanceLabel;

/* AeccDbPressurePartProfileLabel, DUMMY_DXF_NAME (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePartProfileLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbPressurePartProfileLabel;

/* AeccDbAppurtenanceProfileLabel, AECC_APPURTENANCE_PROFILE_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbAppurtenanceProfileLabel
{
  Dwg_AECCDbPressurePartProfileLabel base;
} Dwg_AECCDbAppurtenanceProfileLabel;

/* AeccDbAppurtenanceStyle, AECC_APPURTENANCE_STYLE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbAppurtenanceStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbAppurtenanceStyle;

/* AeccDbAssembly, AECC_ASSEMBLY (AeccRoadway.tx) */
typedef struct _dwg_AECCDbAssembly
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbAssembly;

/* AeccDbAssemblyStyle, AECC_ASSEMBLY_STYLE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbAssemblyStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbAssemblyStyle;

/* AeccDbFeatureLine, AECC_FEATURE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbFeatureLine
{
  Dwg_AECCDbFeature base;
} Dwg_AECCDbFeatureLine;

/* AeccDbAutoCorridorFeatureLine, AECC_AUTO_CORRIDOR_FEATURE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbAutoCorridorFeatureLine
{
  Dwg_AECCDbFeatureLine base;
} Dwg_AECCDbAutoCorridorFeatureLine;

/* AeccDbAutoFeatureLine, AECC_AUTO_FEATURE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbAutoFeatureLine
{
  Dwg_AECCDbFeatureLine base;
} Dwg_AECCDbAutoFeatureLine;

/* AECCDbBandStyleSetData (AeccLand.tx) */
typedef struct _dwg_AECCDbBandStyleSetData
{
  BITCODE_H band_style;
  BITCODE_BD gap;
  BITCODE_BL flags;
  BITCODE_BD weeding;
  BITCODE_H data_source;
  BITCODE_B is_label_end_offset;
  BITCODE_BL stagger_labels;
  BITCODE_BD stagger_line_height;
} Dwg_AECCDbBandStyleSetData;

typedef struct _dwg_AECCDbBuildingElementCol_doors
{
  BITCODE_T unknown_8;
  BITCODE_T unknown_c;
  BITCODE_T unknown_10;
  BITCODE_BL num_unknown_18;
  BITCODE_H *unknown_18;
  BITCODE_B unknown_30;
  BITCODE_B unknown_31;
} Dwg_AECCDbBuildingElementCol_doors;

typedef struct _dwg_AECCDbBuildingElementCol_floors
{
  BITCODE_T unknown_8;
  BITCODE_T unknown_c;
  BITCODE_T unknown_10;
  BITCODE_BL num_unknown_18;
  BITCODE_H *unknown_18;
  BITCODE_BD unknown_30;
} Dwg_AECCDbBuildingElementCol_floors;

typedef struct _dwg_AECCDbBuildingElementCol_roofs
{
  BITCODE_T unknown_8;
  BITCODE_T unknown_c;
  BITCODE_T unknown_10;
  BITCODE_BL num_unknown_18;
  BITCODE_H *unknown_18;
  BITCODE_BD unknown_30;
  BITCODE_BD unknown_38;
  BITCODE_T unknown_40;
} Dwg_AECCDbBuildingElementCol_roofs;

typedef struct _dwg_AECCDbBuildingElementCol_utility_connections
{
  BITCODE_T unknown_8;
  BITCODE_T unknown_10;
  BITCODE_T unknown_18;
  BITCODE_3BD unknown_20;
} Dwg_AECCDbBuildingElementCol_utility_connections;

/* AeccDbBuildingElementCol, AECC_BUILDINGELEMENTCOL (AeccBuildingSite.dbx) */
typedef struct _dwg_AECCDbBuildingElementCol
{
  BITCODE_BS c3d_version;
  BITCODE_T unknown_18;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_BL unknown_48;
  BITCODE_T unknown_20;
  BITCODE_BD unknown_50;
  BITCODE_T unknown_28;
  BITCODE_T unknown_30;
  BITCODE_BL num_doors;
  Dwg_AECCDbBuildingElementCol_doors *doors;
  BITCODE_BL num_floors;
  Dwg_AECCDbBuildingElementCol_floors *floors;
  BITCODE_BL num_roofs;
  Dwg_AECCDbBuildingElementCol_roofs *roofs;
  BITCODE_BL num_utility_connections;
  Dwg_AECCDbBuildingElementCol_utility_connections *utility_connections;
  BITCODE_RC unknown_e8;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_44;
  BITCODE_BL unknown_40;
} Dwg_AECCDbBuildingElementCol;

/* AeccDbBuildingSite, AECC_BUILDINGSITE (AeccBuildingSite.dbx) */
typedef struct _dwg_AECCDbBuildingSite
{
  Dwg_AECDbMvBlockRef base;
  BITCODE_BS c3d_version;
} Dwg_AECCDbBuildingSite;

/* AeccDbBuildingSiteStyle, AECC_BUILDING_SITE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbBuildingSiteStyle
{
  Dwg_AECCDbStyle base;
  BITCODE_H marker_style;
} Dwg_AECCDbBuildingSiteStyle;

/* AeccDbCFDBBoundedVolume, AECC_DB_CFDB_BOUNDED_VOL_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbCFDBBoundedVolume
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL entry_id;
  BITCODE_BL modified_count;
  BITCODE_T unknown_b8;
  BITCODE_H unknown_c0;
  BITCODE_H unknown_c8;
  BITCODE_B unknown_100;
  BITCODE_BD unknown_d0;
  BITCODE_BD unknown_d8;
  BITCODE_BD unknown_e0;
  BITCODE_BD unknown_e8;
  BITCODE_B unknown_101;
  BITCODE_BD unknown_f0;
} Dwg_AECCDbCFDBBoundedVolume;

/* AeccDbCFDBData, AECC_DB_CFDBDATA (AeccLand.tx) */
typedef struct _dwg_AECCDbCFDBData
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL unknown_b8;
  BITCODE_BL next_volume_set_id;
} Dwg_AECCDbCFDBData;

/* AeccDbCFDBVolumeSet, AECC_DB_CFDB_VOLUME_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbCFDBVolumeSet
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL entry_id;
  BITCODE_T set_name;
  BITCODE_BL next_volume_surface_id;
} Dwg_AECCDbCFDBVolumeSet;

/* AeccDbCFDBVolumeSurface, AECC_DB_CFDB_VOLUME_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbCFDBVolumeSurface
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL entry_id;
  BITCODE_BL modified_count;
  BITCODE_BL next_bounded_volume_id;
  BITCODE_H volume_surface;
  BITCODE_B unknown_d0;
  BITCODE_BD unknown_d8;
  BITCODE_BD unknown_e0;
  BITCODE_B unknown_e8;
} Dwg_AECCDbCFDBVolumeSurface;

/* AeccDbCSVGrid, AECC_CSVGRID (AeccRoadway.dbx) */
typedef struct _dwg_AECCDbCSVGrid
{
  BITCODE_BS c3d_version;
} Dwg_AECCDbCSVGrid;

/* AeccDbViewportConfig, AECC_VIEWPORT_CONFIG (AeccLand.tx) */
typedef struct _dwg_AECCDbViewportConfig
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbViewportConfig;

/* AeccDbCSVViewportConfig, AECC_CSV_VIEWPORT_CONFIG (AeccRoadway.tx) */
typedef struct _dwg_AECCDbCSVViewportConfig
{
  Dwg_AECCDbViewportConfig base;
} Dwg_AECCDbCSVViewportConfig;

/* AECCLand100, AECC_PROFILEBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileBandLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbProfileBandLabeling;

/* AeccDbCantBandLabeling, AECC_CANT_BAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbCantBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbCantBandLabeling;

/* AeccDbCantDiagram, AECC_CANT_DIAGRAM_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbCantDiagram
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbCantDiagram;

/* AeccDbCatchmentArea, AECC_CATCHMENT (AeccHydrology.dbx) */
typedef struct _dwg_AECCDbCatchmentArea
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbCatchmentArea;

/* AeccDbCatchmentAreaGroup, AECC_STR_CATCHMENT_AREA_GROUP (AeccHydrology.dbx) */
typedef struct _dwg_AECCDbCatchmentAreaGroup
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL num_catchment_areas;
  BITCODE_H *catchment_areas;
} Dwg_AECCDbCatchmentAreaGroup;

typedef struct _dwg_AECCDbCatchmentAreaGroups_groups
{
  BITCODE_H group_owned;
  BITCODE_H group;
} Dwg_AECCDbCatchmentAreaGroups_groups;

/* AeccDbCatchmentAreaGroups, AECC_STR_CATCHMENT_AREA_GROUPS (AeccHydrology.dbx) */
typedef struct _dwg_AECCDbCatchmentAreaGroups
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL num_groups;
  Dwg_AECCDbCatchmentAreaGroups_groups *groups;
} Dwg_AECCDbCatchmentAreaGroups;

/* AeccDbCatchmentAreaLabel, AECC_CATCHMENTAREA_LABEL (AeccHydrology.dbx) */
typedef struct _dwg_AECCDbCatchmentAreaLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbCatchmentAreaLabel;

/* AeccDbCatchmentAreaStyle, AECC_CATCHMENT_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbCatchmentAreaStyle
{
  Dwg_AECCDbStyle base;
  BITCODE_BL unknown_1;
  BITCODE_BL unknown_2;
  BITCODE_H unknown_h1;
  BITCODE_H unknown_h2;
  BITCODE_H unknown_h3;
} Dwg_AECCDbCatchmentAreaStyle;

/* AeccDbCivilViewportConfig, AECC_CIVIL_VIEWPORT_CONFIG (AeccRoadway.tx) */
typedef struct _dwg_AECCDbCivilViewportConfig
{
  Dwg_AECCDbViewportConfig base;
} Dwg_AECCDbCivilViewportConfig;

/* AeccDbClassFolderNode, AECC_CLASS_FOLDER_NODE (AeccLand.tx) */
typedef struct _dwg_AECCDbClassFolderNode
{
  Dwg_AECCDbTreeNode base;
} Dwg_AECCDbClassFolderNode;

/* AeccDbClassNode, AECC_CLASS_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbClassNode
{
  Dwg_AECCDbTreeNode base;
  BITCODE_T unknown_d8;
  BITCODE_H unknown_e0;
  BITCODE_BL num_unknown_r1;
  BITCODE_BL *unknown_r1;
  BITCODE_BL unknown_r1_bl;
} Dwg_AECCDbClassNode;

/* AeccDbCogoBandLabeling, AECC_COGO_BAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbCogoBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbCogoBandLabeling;

typedef struct _dwg_AECCDbCogoPoint_label_overrides
{
  BITCODE_BL unknown_0;
  BITCODE_3BD unknown_8;
} Dwg_AECCDbCogoPoint_label_overrides;

typedef struct _dwg_AECCDbCogoPoint_projection_point_on_graph
{
  Dwg_AECCProjectionInfo item;
} Dwg_AECCDbCogoPoint_projection_point_on_graph;

typedef struct _dwg_AECCDbCogoPoint_unknown_a0
{
  Dwg_AECCProjectionInfo item;
} Dwg_AECCDbCogoPoint_unknown_a0;

/* AeccDbCogoPoint, AECC_COGO_POINT (AeccLand.tx) */
typedef struct _dwg_AECCDbCogoPoint
{
  BITCODE_BS c3d_version;
  BITCODE_BL index;
  BITCODE_B is_nested;
  BITCODE_B has_properties;
  Dwg_AECCVariantArray properties;
  BITCODE_B unknown_40;
  BITCODE_BL num_label_overrides;
  Dwg_AECCDbCogoPoint_label_overrides *label_overrides;
  BITCODE_BL num_projection_point_on_graph;
  Dwg_AECCDbCogoPoint_projection_point_on_graph *projection_point_on_graph;
  BITCODE_BL num_unknown_a0;
  Dwg_AECCDbCogoPoint_unknown_a0 *unknown_a0;
} Dwg_AECCDbCogoPoint;

/* AeccDbCorridor, AECC_CORRIDOR (AeccRoadway.tx) */
typedef struct _dwg_AECCDbCorridor
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbCorridor;

/* AeccDbCorridorStyle, AECC_CORRIDOR_STYLE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbCorridorStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbCorridorStyle;

/* AeccDbPartProfileLabel, AECC_PART_PROFILE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPartProfileLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbPartProfileLabel;

/* AeccDbPipeProfileLabelBase, DUMMY_DXF_NAME (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeProfileLabelBase
{
  Dwg_AECCDbPartProfileLabel base;
} Dwg_AECCDbPipeProfileLabelBase;

/* AeccDbCrossingPipeProfileLabel, AECC_CROSSING__PIPE_PROFILE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbCrossingPipeProfileLabel
{
  Dwg_AECCDbPipeProfileLabelBase base;
} Dwg_AECCDbCrossingPipeProfileLabel;

/* AeccDbPressurePipeProfileLabelBase, DUMMY_DXF_NAME (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePipeProfileLabelBase
{
  Dwg_AECCDbPressurePartProfileLabel base;
} Dwg_AECCDbPressurePipeProfileLabelBase;

/* AeccDbCrossingPressurePipeProfileLabel, AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbCrossingPressurePipeProfileLabel
{
  Dwg_AECCDbPressurePipeProfileLabelBase base;
} Dwg_AECCDbCrossingPressurePipeProfileLabel;

/* AeccDbCurveScheduleTable, AECC_CURVE_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbCurveScheduleTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbCurveScheduleTable;

/* AeccDbDictRecord, AECC_DICT_RECORD (AeccvBase.tx) */
typedef struct _dwg_AECCDbDictRecord
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS c3d_version;
} Dwg_AECCDbDictRecord;

/* AeccDbDispRep, AECC_DISP_REP (AeccvBase.tx) */
typedef struct _dwg_AECCDbDispRep
{
  Dwg_AECDbDispRep base;
  BITCODE_BS c3d_version;
} Dwg_AECCDbDispRep;

/* AeccDbDispRepAppurtenance, AECC_DISP_REP_APPURTENANCE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepAppurtenance
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAppurtenance;

/* AeccDbDispRepAppurtenanceCSV, AECC_DISP_REP_APPURTENANCE_CSV (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepAppurtenanceCSV
{
  Dwg_AECCDbDispRep base;
  BITCODE_BS c3d_version;
} Dwg_AECCDbDispRepAppurtenanceCSV;

/* AeccDbDispRepAutoCorridorFeatureLine, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepAutoCorridorFeatureLine
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAutoCorridorFeatureLine;

/* AeccDbDispRepAutoCorridorFeatureLineProfile, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepAutoCorridorFeatureLineProfile
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAutoCorridorFeatureLineProfile;

/* AeccDbDispRepAutoCorridorFeatureLineSection, AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepAutoCorridorFeatureLineSection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAutoCorridorFeatureLineSection;

/* AeccDbDispRepAutoFeatureLine, AECC_DISP_REP_AUTO_FEATURE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepAutoFeatureLine
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAutoFeatureLine;

/* AeccDbDispRepAutoFeatureLineCSV, AECC_DISP_REP_AUTO_FEATURE_LINE_CSV (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepAutoFeatureLineCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAutoFeatureLineCSV;

/* AeccDbDispRepAutoFeatureLineProfile, AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepAutoFeatureLineProfile
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAutoFeatureLineProfile;

/* AeccDbDispRepAutoFeatureLineSection, AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepAutoFeatureLineSection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepAutoFeatureLineSection;

/* AeccDbDispRepBSUtilConnector, AECC_DISP_REP_BUILDINGUTIL_CONNECTOR (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepBSUtilConnector
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepBSUtilConnector;

/* AeccDbDispRepBuildingSite, AECC_DISP_REP_BUILDINGSITE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepBuildingSite
{
  Dwg_AECDbDispRepMvBlockRef base;
  BITCODE_BS class_version;
} Dwg_AECCDbDispRepBuildingSite;

/* AeccDbDispRepCSVStationSlider, AECC_DISP_REP_CSVSTATIONSLIDER (AeccRoadway.tx) */
typedef struct _dwg_AECCDbDispRepCSVStationSlider
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepCSVStationSlider;

/* AeccDbDispRepSuperelevationDiagram, AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSuperelevationDiagram
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSuperelevationDiagram;

/* AeccDbDispRepCantDiagram, AECC_DISP_REP_CANT_DIAGRAM_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepCantDiagram
{
  Dwg_AECCDbDispRepSuperelevationDiagram base;
  BITCODE_BS class_version;
} Dwg_AECCDbDispRepCantDiagram;

/* AeccDbDispRepCatchmentArea, AECC_DISP_REP_CATCHMENT_AREA (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepCatchmentArea
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepCatchmentArea;

/* AeccDbDispRepFeatureLine, AECC_DISP_REP_FEATURE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepFeatureLine
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepFeatureLine;

/* AeccDbDispRepFeatureLineCSV, AECC_DISP_REP_FEATURE_LINE_CSV (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepFeatureLineCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepFeatureLineCSV;

/* AeccDbDispRepFeatureLineProfile, AECC_DISP_REP_FEATURE_LINE_PROFILE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepFeatureLineProfile
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepFeatureLineProfile;

/* AeccDbDispRepFeatureLineSection, AECC_DISP_REP_FEATURE_LINE_SECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepFeatureLineSection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepFeatureLineSection;

/* AeccDbDispRepFitting, AECC_DISP_REP_FITTING (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepFitting
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepFitting;

/* AeccDbDispRepFittingCSV, AECC_DISP_REP_FITTING_CSV (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepFittingCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepFittingCSV;

/* AeccDbDispRepGrading, AECC_DISP_REP_GRADING (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepGrading
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepGrading;

/* AeccDbDispRepGraph, AECC_DISP_REP_GRAPH (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepGraph
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepGraph;

/* AeccDbDispRepGraphCrossSection, AECC_DISP_REP_SECTION_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepGraphCrossSection
{
  Dwg_AECCDbDispRepGraph base;
} Dwg_AECCDbDispRepGraphCrossSection;

/* AeccDbDispRepGraphMassHaulView, AECC_DISP_REP_MASS_HAUL_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepGraphMassHaulView
{
  Dwg_AECCDbDispRepGraph base;
} Dwg_AECCDbDispRepGraphMassHaulView;

/* AeccDbDispRepGraphProfile, AECC_DISP_REP_PROFILE_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepGraphProfile
{
  Dwg_AECCDbDispRepGraph base;
} Dwg_AECCDbDispRepGraphProfile;

/* AeccDbDispRepGraphProfileNetworkPart, AECC_DISP_REP_GRAPHPROFILE_NETWORKPART (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepGraphProfileNetworkPart
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepGraphProfileNetworkPart;

/* AeccDbDispRepGraphProfilePressurePart, AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepGraphProfilePressurePart
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepGraphProfilePressurePart;

/* AeccDbDispRepHydroRegion, AECC_DISP_REP_HYDRO_REGION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepHydroRegion
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepHydroRegion;

/* AeccDbDispRepInterference, AECC_DISP_REP_INTERFERENCE_PART (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepInterference
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepInterference;

/* AeccDbDispRepInterferenceCSV, AECC_DISP_REP_INTERFERENCE_PART_SECTION (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepInterferenceCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepInterferenceCSV;

/* AeccDbDispRepInterferenceCheck, AECC_DISP_REP_INTERFERENCE_CHECK (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepInterferenceCheck
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepInterferenceCheck;

/* AeccDbDispRepIntersection, AECC_DISP_REP_INTERSECTION (AeccRoadway.tx) */
typedef struct _dwg_AECCDbDispRepIntersection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepIntersection;

/* AeccDbDispRepMassHaulLine, AECC_DISP_REP_MASSHAULLINE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepMassHaulLine
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepMassHaulLine;

/* AeccDbDispRepMatchLine, AECC_DISP_REP_MATCH_LINE (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbDispRepMatchLine
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepMatchLine;

/* AeccDbDispRepMaterialSection, AECC_DISP_REP_MATERIAL_SECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepMaterialSection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepMaterialSection;

/* AeccDbDispRepNetwork, AECC_DISP_REP_NETWORK (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepNetwork
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepNetwork;

/* AeccDbDispRepPipe, AECC_DISP_REP_PIPE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepPipe
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepPipe;

/* AeccDbDispRepPipeCSV, AECC_DISP_REP_PIPE_CSV (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepPipeCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepPipeCSV;

/* AeccDbDispRepPressurePartCSV, AECC_DISP_REP_PRESSURE_PART_CSV (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepPressurePartCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepPressurePartCSV;

/* AeccDbDispRepPressurePipe, AECC_DISP_REP_PRESSURE_PIPE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepPressurePipe
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepPressurePipe;

/* AeccDbDispRepPressurePipeCSV, AECC_DISP_REP_PRESSURE_PIPE_CSV (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepPressurePipeCSV
{
  Dwg_AECCDbDispRepPressurePartCSV base;
  BITCODE_BS c3d_version;
} Dwg_AECCDbDispRepPressurePipeCSV;

/* AeccDbDispRepPressurePipeNetwork, AECC_DISP_REP_PRESSUREPIPENETWORK (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepPressurePipeNetwork
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepPressurePipeNetwork;

/* AeccDbDispRepProfileCrossing, AECC_DISP_REP_PROFILE_CROSSING (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepProfileCrossing
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepProfileCrossing;

/* AeccDbDispRepProfileProjection, AECC_DISP_REP_PROFILE_PROJECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepProfileProjection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepProfileProjection;

/* AeccDbDispRepQuantityTakeoffAggregateTable, AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepQuantityTakeoffAggregateTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepQuantityTakeoffAggregateTable;

/* AeccDbDispRepRehabWarningMarker, AECC_DISP_REP_REHAB_WARNING_MARKER (AeccRoadway.tx) */
typedef struct _dwg_AECCDbDispRepRehabWarningMarker
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepRehabWarningMarker;

/* AeccDbDispRepSampleLine, AECC_DISP_REP_SAMPLE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSampleLine
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSampleLine;

/* AeccDbDispRepSampleLineGroup, AECC_DISP_REP_SAMPLE_LINE_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSampleLineGroup
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSampleLineGroup;

/* AeccDbDispRepSection, AECC_DISP_REP_SECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSection;

/* AeccDbDispRepSectionCorridor, AECC_DISP_REP_SECTION_CORRIDOR (AeccRoadway.tx) */
typedef struct _dwg_AECCDbDispRepSectionCorridor
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSectionCorridor;

/* AeccDbDispRepSectionPipeNetwork, AECC_DISP_REP_SECTION_PIPENETWORK (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepSectionPipeNetwork
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSectionPipeNetwork;

/* AeccDbDispRepSectionPressurePipeNetwork, AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbDispRepSectionPressurePipeNetwork
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSectionPressurePipeNetwork;

/* AeccDbDispRepSectionProjection, AECC_DISP_REP_SECTION_PROJECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSectionProjection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSectionProjection;

/* AeccDbDispRepSectionViewQuantityTakeoffTable, AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSectionViewQuantityTakeoffTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSectionViewQuantityTakeoffTable;

/* AeccDbDispRepSheet, AECC_DISP_REP_SHEET (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSheet
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSheet;

/* AeccDbDispRepStructure, AECC_DISP_REP_STRUCTURE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepStructure
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepStructure;

/* AeccDbDispRepStructureCSV, AECC_DISP_REP_STRUCTURE_CSV (AeccNetwork.tx) */
typedef struct _dwg_AECCDbDispRepStructureCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepStructureCSV;

/* AeccDbDispRepSurface, AECC_DISP_REP_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSurface
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSurface;

/* AeccDbDispRepSurfaceGrid, AECC_DISP_REP_GRID_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSurfaceGrid
{
  Dwg_AECCDbDispRepSurface base;
} Dwg_AECCDbDispRepSurfaceGrid;

/* AeccDbDispRepSurfaceGridCSV, AECC_DISP_REP_GRID_SURFACE_CSV (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSurfaceGridCSV
{
  Dwg_AECCDbDispRep base;
  BITCODE_BS class_version;
} Dwg_AECCDbDispRepSurfaceGridCSV;

/* AeccDbDispRepSurfaceTin, AECC_DISP_REP_TIN_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSurfaceTin
{
  Dwg_AECCDbDispRepSurface base;
} Dwg_AECCDbDispRepSurfaceTin;

/* AeccDbDispRepSurfaceTinCSV, AECC_DISP_REP_TIN_SURFACE_CSV (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepSurfaceTinCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepSurfaceTinCSV;

/* AeccDbDispRepVAlignment, AECC_DISP_REP_PROFILE (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepVAlignment
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepVAlignment;

/* AeccDbDispRepVAlignmentCSV, AECC_DISP_REP_VALIGNMENT_CSV (AeccLand.tx) */
typedef struct _dwg_AECCDbDispRepVAlignmentCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepVAlignmentCSV;

/* AeccDbDispRepViewFrame, AECC_DISP_REP_VIEW_FRAME (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbDispRepViewFrame
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbDispRepViewFrame;

/* AeccDbDistanceBandLabeling, AECC_DISTANCE_BAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbDistanceBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbDistanceBandLabeling;

/* AeccDbExternalDataReference, AECC_EXTERNAL_REFERENCE (AeccLand.tx) */
typedef struct _dwg_AECCDbExternalDataReference
{
  Dwg_AECCDbTreeNode base;
  BITCODE_T database_name;
  BITCODE_T table_name;
  BITCODE_T index_column;
  BITCODE_T value_column;
  BITCODE_B uses_security;
  BITCODE_T username;
  Dwg_AECCBinaryData password;
} Dwg_AECCDbExternalDataReference;

/* AeccDbExternalDataReferencesNode, AECC_EXTERNAL_REFERENCE_NODE (AeccLand.tx) */
typedef struct _dwg_AECCDbExternalDataReferencesNode
{
  Dwg_AECCDbTreeNode base;
} Dwg_AECCDbExternalDataReferencesNode;

/* AeccDbFace, AECC_PARCEL (AeccLand.tx) */
typedef struct _dwg_AECCDbFace
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbFace;

/* AeccDbFaceScheduleTable, AECC_PARCEL_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbFaceScheduleTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbFaceScheduleTable;

/* AeccDbFeatureLineStyle, AECC_FEATURELINE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbFeatureLineStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbFeatureLineStyle;

/* AECCFeatureLabelTraits (AeccLand.tx) */
typedef struct _dwg_AECCFeatureLabelTraits
{
  BITCODE_BD parameter;
  BITCODE_BL line_number;
  BITCODE_B unknown_24;
  BITCODE_RC is_flipped;
  BITCODE_H label_style;
  BITCODE_3BD unknown_30;
  BITCODE_BL id;
  BITCODE_BL unknown_4c;
  BITCODE_BL unknown_50;
} Dwg_AECCFeatureLabelTraits;

/* AECCSiteItem (AeccLand.tx) */
typedef struct _dwg_AECCSiteItem
{
  Dwg_AECCFeatureLabelTraits label_traits;
} Dwg_AECCSiteItem;

/* AECCSiteItemElevation (AeccLand.tx) */
typedef struct _dwg_AECCSiteItemElevation
{
  Dwg_AECCSiteItem base;
  BITCODE_BD elevation;
  BITCODE_B unknown_30;
  BITCODE_BD unknown_38;
} Dwg_AECCSiteItemElevation;

/* AECCSiteItemGradingCriteria (AeccLand.tx) */
typedef struct _dwg_AECCSiteItemGradingCriteria
{
  Dwg_AECCSiteItem base;
  BITCODE_H grading_criteria;
} Dwg_AECCSiteItemGradingCriteria;

/* AECCSiteFeature_Item (AecBase.tx) */
typedef struct _dwg_AECCSiteFeature_Item
{
  BITCODE_BL type;
  Dwg_AECCSiteItem item;
  Dwg_AECCSiteItemElevation elevation;
  Dwg_AECCSiteItemGradingCriteria grading_criteria;
} Dwg_AECCSiteFeature_Item;

/* AECCSiteGradingBase (AeccLand.tx) */
typedef struct _dwg_AECCSiteGradingBase
{
  BITCODE_BL id;
  BITCODE_BL unknown_20;
  BITCODE_BD angle;
  BITCODE_BL unknown_r1_a;
  BITCODE_BD unknown_r1_b;
  BITCODE_BL unknown_r1_c;
  BITCODE_B unknown_r1_d;
  BITCODE_RC unknown_r1_e;
  BITCODE_H unknown_r1_f;
  BITCODE_3BD unknown_r1_g;
  BITCODE_BL unknown_r1_h;
  BITCODE_BL item_id1;
  BITCODE_BL item_id2;
  BITCODE_BL daylight_line1_id;
  BITCODE_H daylight_line1_feature_id;
  BITCODE_BL daylight_line2_id;
  BITCODE_H daylight_line2_feature_id;
} Dwg_AECCSiteGradingBase;

/* AECCSiteGradingPart (AeccLand.tx) */
typedef struct _dwg_AECCSiteGradingPart
{
  Dwg_AECCSiteGradingBase base;
  BITCODE_H projection_line1_feature_id;
  BITCODE_BL projection_line1_id;
  BITCODE_H projection_line2_feature_id;
  BITCODE_BL projection_line2_id;
  BITCODE_BL is_cut;
} Dwg_AECCSiteGradingPart;

/* AECCSiteGrading (AeccLand.tx) */
typedef struct _dwg_AECCSiteGrading
{
  Dwg_AECCSiteGradingBase base;
  BITCODE_H grading_fill_style;
  BITCODE_H grading_cut_style;
  BITCODE_H grading_group;
  BITCODE_BL unknown_70;
  BITCODE_BL unknown_74;
  BITCODE_BL first_part_id;
  BITCODE_H base_grading;
} Dwg_AECCSiteGrading;

/* AECCSiteFeature_Grading (AecBase.tx) */
typedef struct _dwg_AECCSiteFeature_Grading
{
  BITCODE_BL type;
  Dwg_AECCSiteGradingBase base_;
  Dwg_AECCSiteGradingPart part;
  Dwg_AECCSiteGrading grading;
} Dwg_AECCSiteFeature_Grading;

/* AECCSiteEdge (AeccLand.tx) */
typedef struct _dwg_AECCSiteEdge
{
  BITCODE_BL type;
  BITCODE_BL flags;
  BITCODE_BL point_id;
  BITCODE_BL left_face;
  BITCODE_BL right_face;
  BITCODE_BD bulge;
  BITCODE_BL unknown_38;
  BITCODE_2RD unknown_40;
  BITCODE_BD unknown_50;
  BITCODE_BL unknown_58;
} Dwg_AECCSiteEdge;

typedef struct _dwg_AECCSiteFeature_Sub_edges
{
  Dwg_AECCSiteEdge edge;
} Dwg_AECCSiteFeature_Sub_edges;

typedef struct _dwg_AECCSiteFeature_Sub_items_r1
{
  Dwg_AECCSiteFeature_Item item;
} Dwg_AECCSiteFeature_Sub_items_r1;

typedef struct _dwg_AECCSiteFeature_Sub_gradings_r1
{
  Dwg_AECCSiteFeature_Grading grading;
} Dwg_AECCSiteFeature_Sub_gradings_r1;

typedef struct _dwg_AECCSiteFeature_Sub_sub_features
{
  BITCODE_B unused;
} Dwg_AECCSiteFeature_Sub_sub_features;

/* AECCSiteFeature_Sub (AecBase.tx) */
typedef struct _dwg_AECCSiteFeature_Sub
{
  BITCODE_BL type;
  BITCODE_BL id;
  BITCODE_H object_id;
  BITCODE_H unknown_28;
  BITCODE_BL flags;
  BITCODE_BL num_edges;
  BITCODE_BL unknown_34;
  Dwg_AECCSiteFeature_Sub_edges *edges;
  BITCODE_BL num_items_r1;
  Dwg_AECCSiteFeature_Sub_items_r1 *items_r1;
  BITCODE_BL num_item_ids;
  BITCODE_BL *item_ids;
  BITCODE_BL num_unknown_68;
  BITCODE_BL *unknown_68;
  BITCODE_BL num_gradings_r1;
  Dwg_AECCSiteFeature_Sub_gradings_r1 *gradings_r1;
  BITCODE_BL num_grading_ids;
  BITCODE_BL *grading_ids;
  BITCODE_BL unknown_98;
  BITCODE_BL unknown_9c;
  BITCODE_BL unknown_a0;
  BITCODE_BL num_sub_features;
  Dwg_AECCSiteFeature_Sub_sub_features *sub_features;
  BITCODE_BL unknown_a4;
  BITCODE_2RD unknown_a8;
  BITCODE_2RD unknown_b8;
} Dwg_AECCSiteFeature_Sub;

typedef struct _dwg_AECCSiteFeature_edges
{
  Dwg_AECCSiteEdge edge;
} Dwg_AECCSiteFeature_edges;

typedef struct _dwg_AECCSiteFeature_items_r1
{
  Dwg_AECCSiteFeature_Item item;
} Dwg_AECCSiteFeature_items_r1;

typedef struct _dwg_AECCSiteFeature_gradings_r1
{
  Dwg_AECCSiteFeature_Grading grading;
} Dwg_AECCSiteFeature_gradings_r1;

typedef struct _dwg_AECCSiteFeature_sub_features
{
  Dwg_AECCSiteFeature_Sub feature;
} Dwg_AECCSiteFeature_sub_features;

/* AECCSiteFeature (AeccLand.tx) */
typedef struct _dwg_AECCSiteFeature
{
  BITCODE_BL type;
  BITCODE_BL id;
  BITCODE_H object_id;
  BITCODE_H unknown_28;
  BITCODE_BL flags;
  BITCODE_BL num_edges;
  BITCODE_BL unknown_34;
  Dwg_AECCSiteFeature_edges *edges;
  BITCODE_BL num_items_r1;
  Dwg_AECCSiteFeature_items_r1 *items_r1;
  BITCODE_BL num_item_ids;
  BITCODE_BL *item_ids;
  BITCODE_BL num_unknown_68;
  BITCODE_BL *unknown_68;
  BITCODE_BL num_gradings_r1;
  Dwg_AECCSiteFeature_gradings_r1 *gradings_r1;
  BITCODE_BL num_grading_ids;
  BITCODE_BL *grading_ids;
  BITCODE_BL unknown_98;
  BITCODE_BL unknown_9c;
  BITCODE_BL unknown_a0;
  BITCODE_BL num_sub_features;
  Dwg_AECCSiteFeature_sub_features *sub_features;
  BITCODE_BL unknown_a4;
  BITCODE_2RD unknown_a8;
  BITCODE_2RD unknown_b8;
} Dwg_AECCSiteFeature;

typedef struct _dwg_AECCSiteFace_contours
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
} Dwg_AECCSiteFace_contours;

/* AECCSiteFace (AeccLand.tx) */
typedef struct _dwg_AECCSiteFace
{
  BITCODE_BL id;
  BITCODE_BL unknown_1c;
  BITCODE_H parcel;
  BITCODE_H grading;
  BITCODE_BL unknown_30;
  BITCODE_BL num_contours;
  Dwg_AECCSiteFace_contours *contours;
} Dwg_AECCSiteFace;

typedef struct _dwg_AECCSiteNode_items
{
  BITCODE_BL id;
  Dwg_AECCSiteFeature_Item item;
} Dwg_AECCSiteNode_items;

typedef struct _dwg_AECCSiteNode_gradings
{
  BITCODE_BL id;
  Dwg_AECCSiteFeature_Grading grading;
} Dwg_AECCSiteNode_gradings;

typedef struct _dwg_AECCSiteNode_points
{
  BITCODE_BL id;
  BITCODE_3BD point;
  BITCODE_B unknown_20;
  BITCODE_BD unknown_28;
} Dwg_AECCSiteNode_points;

typedef struct _dwg_AECCSiteNode_features
{
  Dwg_AECCSiteFeature feature;
} Dwg_AECCSiteNode_features;

typedef struct _dwg_AECCSiteNode_faces
{
  Dwg_AECCSiteFace face;
} Dwg_AECCSiteNode_faces;

/* AECCSiteNode (AeccLand.tx) */
typedef struct _dwg_AECCSiteNode
{
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  BITCODE_BL sub_entry_data_type;
  BITCODE_BL unknown_24;
  BITCODE_BL num_items;
  Dwg_AECCSiteNode_items *items;
  BITCODE_BL unknown_58;
  BITCODE_BL num_gradings;
  Dwg_AECCSiteNode_gradings *gradings;
  BITCODE_BL unknown_90;
  BITCODE_BL unknown_94;
  BITCODE_BL num_points;
  Dwg_AECCSiteNode_points *points;
  BITCODE_BL unknown_c8;
  BITCODE_BL unknown_cc;
  BITCODE_BL num_features;
  Dwg_AECCSiteNode_features *features;
  BITCODE_BL unknown_e8;
  BITCODE_BL num_faces;
  Dwg_AECCSiteNode_faces *faces;
} Dwg_AECCSiteNode;

/* AeccDbFeatureStyle, AECC_FEATURE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbFeatureStyle
{
  Dwg_AECCDbTreeNode base;
  Dwg_AECCSiteNode site;
  BITCODE_BL num_unknown_c0;
  BITCODE_H *unknown_c0;
  BITCODE_BL unknown_d8;
  BITCODE_BL unknown_dc;
  BITCODE_BL unknown_e0;
  BITCODE_BL unknown_e4;
  BITCODE_BL unknown_e8;
  BITCODE_BL unknown_ec;
  BITCODE_BL unknown_f0;
  BITCODE_BL unknown_f4;
  BITCODE_BL unknown_f8;
  BITCODE_BL unknown_fc;
  BITCODE_BL unknown_100;
  BITCODE_BL unknown_104;
  BITCODE_BL num_unknown_108;
  BITCODE_BL *unknown_108;
  BITCODE_BL num_unknown_120;
  BITCODE_BL *unknown_120;
  BITCODE_BL num_unknown_138;
  BITCODE_BL *unknown_138;
  BITCODE_BL num_unknown_150;
  BITCODE_BL *unknown_150;
  BITCODE_BL num_unknown_168;
  BITCODE_BL *unknown_168;
  BITCODE_BL num_unknown_180;
  BITCODE_BL *unknown_180;
} Dwg_AECCDbFeatureStyle;

/* AeccDbFitting, AECC_FITTING (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbFitting
{
  Dwg_AECCDbPressurePart base;
} Dwg_AECCDbFitting;

/* AeccDbFittingLabel, AECC_FITTING_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbFittingLabel
{
  Dwg_AECCDbPressurePartLabel base;
} Dwg_AECCDbFittingLabel;

/* AeccDbFittingProfileLabel, AECC_FITTING_PROFILE_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbFittingProfileLabel
{
  Dwg_AECCDbPressurePartProfileLabel base;
} Dwg_AECCDbFittingProfileLabel;

/* AeccDbFittingStyle, AECC_FITTING_STYLE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbFittingStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbFittingStyle;

/* AeccDbFlowSegmentLabel, AECC_FLOWPATH_LABEL (AeccHydrology.dbx) */
typedef struct _dwg_AECCDbFlowSegmentLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbFlowSegmentLabel;

/* AeccDbFormatManagerObject, AECC_FORMAT_MANAGER_OBJECT (AeccvBase.tx) */
typedef struct _dwg_AECCDbFormatManagerObject
{
  Dwg_AECCDbTreeNode base;
  Dwg_AECCSmartString unknown_r1;
  BITCODE_RC file_type;
  BITCODE_T format;
  BITCODE_T unknown_c8;
  BITCODE_T unknown_d0;
  BITCODE_T unknown_d8;
  BITCODE_T unknown_e0;
  BITCODE_B unknown_e8;
  BITCODE_B unknown_e9;
  BITCODE_B unknown_ea;
  BITCODE_B unknown_eb;
} Dwg_AECCDbFormatManagerObject;

/* AeccDbGeneralLabel, AECC_GENERAL_SEGMENT_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbGeneralLabel
{
  Dwg_AECCDbLabel base;
} Dwg_AECCDbGeneralLabel;

/* AeccDbGrading, AECC_GRADING (AeccLand.tx) */
typedef struct _dwg_AECCDbGrading
{
  Dwg_AECCDbFace base;
} Dwg_AECCDbGrading;

/* AeccDbGradingCriteria, AECC_GRADING_CRITERIA (AeccLand.tx) */
typedef struct _dwg_AECCDbGradingCriteria
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbGradingCriteria;

/* AeccDbGradingCriteriaSet, AECC_GRADING_CRITERIA_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbGradingCriteriaSet
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_criteria;
  BITCODE_H *criteria;
} Dwg_AECCDbGradingCriteriaSet;

/* AeccDbGradingGroup, AECC_GRADING_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbGradingGroup
{
  Dwg_AECCDbTreeNode base;
  BITCODE_H owned_site;
  BITCODE_BL num_gradings;
  BITCODE_H *gradings;
  BITCODE_B is_surface_automatic_created;
  BITCODE_H surface;
  BITCODE_B is_volume_base_surface;
  BITCODE_H volume_base_surface;
  BITCODE_BD tesselation_spacing;
  BITCODE_BD tesselation_angle;
} Dwg_AECCDbGradingGroup;

/* AeccDbGradingStyle, AECC_GRADING_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGradingStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbGradingStyle;

/* AeccDbGraph, AECC_GRAPH (AeccLand.tx) */
typedef struct _dwg_AECCDbGraph
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbGraph;

typedef struct _dwg_AECCDbGraphBandStyleSet_bands
{
  BITCODE_B unused;
} Dwg_AECCDbGraphBandStyleSet_bands;

/* AeccDbGraphBandStyleSet, AECC_BAND_STYLE_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphBandStyleSet
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_bands;
  Dwg_AECCDbGraphBandStyleSet_bands *bands;
  BITCODE_B unknown_158;
} Dwg_AECCDbGraphBandStyleSet;

/* AeccDbGraphCrossSection, AECC_GRAPH_SECTION_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphCrossSection
{
  Dwg_AECCDbGraph base;
} Dwg_AECCDbGraphCrossSection;

/* AeccDbGraphMassHaulView, AECC_MASS_HAUL_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphMassHaulView
{
  Dwg_AECCDbGraph base;
} Dwg_AECCDbGraphMassHaulView;

/* AeccDbGraphProfile, AECC_PROFILE_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphProfile
{
  Dwg_AECCDbGraph base;
} Dwg_AECCDbGraphProfile;

/* AECCDbProfileBandStyleSetData (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileBandStyleSetData
{
  Dwg_AECCDbBandStyleSetData base;
  BITCODE_H parent_line;
  BITCODE_H graph1;
  BITCODE_H graph2;
  BITCODE_TF material_list;
  BITCODE_TF material;
  BITCODE_B unknown_88;
  BITCODE_B unknown_89;
  BITCODE_BL num_vertical_geometry_points;
  BITCODE_BL *vertical_geometry_points;
  BITCODE_BL num_horizontal_geometry_points;
  BITCODE_BL *horizontal_geometry_points;
  BITCODE_BL band_number;
  BITCODE_BD major_interval;
  BITCODE_BD minor_interval;
  BITCODE_BD unknown_108;
  BITCODE_BD unknown_110;
  BITCODE_BD unknown_118;
  BITCODE_B unknown_120;
  BITCODE_H unknown_128;
} Dwg_AECCDbProfileBandStyleSetData;

typedef struct _dwg_AECCDbGraphProfileBandStyleSet_bands
{
  Dwg_AECCDbProfileBandStyleSetData band;
} Dwg_AECCDbGraphProfileBandStyleSet_bands;

/* AeccDbGraphProfileBandStyleSet, AECC_PROFILE_VIEW_BAND_STYLE_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphProfileBandStyleSet
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_bands;
  Dwg_AECCDbGraphProfileBandStyleSet_bands *bands;
  BITCODE_B unknown_158;
} Dwg_AECCDbGraphProfileBandStyleSet;

/* AeccDbGraphProfileNetworkPart, AECC_GRAPH_PROFILE_NETWORK_PART (AeccNetwork.tx) */
typedef struct _dwg_AECCDbGraphProfileNetworkPart
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbGraphProfileNetworkPart;

/* AeccDbGraphProfilePressurePart, AECC_GRAPH_PROFILE_PRESSURE_PART (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbGraphProfilePressurePart
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbGraphProfilePressurePart;

/* AeccDbGraphStyleBands, AECC_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleBands
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbGraphStyleBands;

/* AeccDbGraphStyleProfileBands, AECC_PROFILE_VIEW_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleProfileBands
{
  Dwg_AECCDbGraphStyleBands base;
} Dwg_AECCDbGraphStyleProfileBands;

/* AeccDbGraphProfileStylePipeNetworkBand, AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphProfileStylePipeNetworkBand
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphProfileStylePipeNetworkBand;

/* AeccDbGraphProfileStylePressureNetworkBand, AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphProfileStylePressureNetworkBand
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphProfileStylePressureNetworkBand;

/* AECCDbSectionBandStyleSetData (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionBandStyleSetData
{
  Dwg_AECCDbBandStyleSetData base;
  BITCODE_H parent_line;
  BITCODE_H graph1;
  BITCODE_H graph2;
  BITCODE_B is_label_end_offset2;
  BITCODE_BL band_number;
  BITCODE_BD major_interval;
  BITCODE_BD minor_interval;
} Dwg_AECCDbSectionBandStyleSetData;

typedef struct _dwg_AECCDbGraphSectionBandStyleSet_bands
{
  Dwg_AECCDbSectionBandStyleSetData band;
} Dwg_AECCDbGraphSectionBandStyleSet_bands;

/* AeccDbGraphSectionBandStyleSet, AECC_SECTION_VIEW_BAND_STYLE_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphSectionBandStyleSet
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_bands;
  Dwg_AECCDbGraphSectionBandStyleSet_bands *bands;
  BITCODE_B unknown_158;
} Dwg_AECCDbGraphSectionBandStyleSet;

/* AeccDbGraphStyle, AECC_GRAPH_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbGraphStyle;

/* AeccDbGraphStyleSuperelevation, AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleSuperelevation
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbGraphStyleSuperelevation;

/* AeccDbGraphStyleCant, AECC_CANT_DIAGRAM_VIEW_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleCant
{
  Dwg_AECCDbGraphStyleSuperelevation base;
} Dwg_AECCDbGraphStyleCant;

/* AeccDbGraphStyleCantBands, AECC_PROFILE_VIEW_CANT_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleCantBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleCantBands;

/* AeccDbGraphStyleCogoBands, AECC_PROFILE_VIEW_COGO_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleCogoBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleCogoBands;

/* AeccDbGraphStyleCrossSection, AECC_SECTION_VIEW_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleCrossSection
{
  Dwg_AECCDbGraphStyle base;
} Dwg_AECCDbGraphStyleCrossSection;

/* AeccDbGraphStyleHorGeometryBands, AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleHorGeometryBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleHorGeometryBands;

/* AeccDbGraphStyleMassHaulView, AECC_MASS_HAUL_VIEW_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleMassHaulView
{
  Dwg_AECCDbGraphStyle base;
} Dwg_AECCDbGraphStyleMassHaulView;

/* AeccDbGraphStyleProfile, AECC_PROFILE_VIEW_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleProfile
{
  Dwg_AECCDbGraphStyle base;
} Dwg_AECCDbGraphStyleProfile;

/* AeccDbGraphStyleProfileDataBands, AECC_PROFILE_VIEW_DATA_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleProfileDataBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleProfileDataBands;

/* AeccDbGraphStyleRoadDesignBands, AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleRoadDesignBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleRoadDesignBands;

/* AeccDbGraphStyleSectionBands, AECC_SECTION_VIEW_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleSectionBands
{
  Dwg_AECCDbGraphStyleBands base;
} Dwg_AECCDbGraphStyleSectionBands;

/* AeccDbGraphStyleSectionDataBands, AECC_SECTION_VIEW_DATA_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleSectionDataBands
{
  Dwg_AECCDbGraphStyleSectionBands base;
} Dwg_AECCDbGraphStyleSectionDataBands;

/* AeccDbGraphStyleSectionRoadSurfaceBands, AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleSectionRoadSurfaceBands
{
  Dwg_AECCDbGraphStyleSectionBands base;
} Dwg_AECCDbGraphStyleSectionRoadSurfaceBands;

/* AeccDbGraphStyleSectionalDataBands, AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleSectionalDataBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleSectionalDataBands;

/* AeccDbGraphStyleSpeedBands, AECC_PROFILE_VIEW_SPEED_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleSpeedBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleSpeedBands;

/* AeccDbGraphStyleSuperElevationBands, AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleSuperElevationBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleSuperElevationBands;

/* AeccDbGraphStyleTwoAlignsDistanceBands, AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleTwoAlignsDistanceBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleTwoAlignsDistanceBands;

/* AeccDbGraphStyleVertGeometryBands, AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbGraphStyleVertGeometryBands
{
  Dwg_AECCDbGraphStyleProfileBands base;
} Dwg_AECCDbGraphStyleVertGeometryBands;

/* AECCLand100, AECC_HORIZONTALGEOMETRYBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbHorizontalGeometryBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbHorizontalGeometryBandLabeling;

typedef struct _dwg_AECCDbImportStormSewerDefaults_unknown_b8
{
  BITCODE_T text;
} Dwg_AECCDbImportStormSewerDefaults_unknown_b8;

typedef struct _dwg_AECCDbImportStormSewerDefaults_unknown_d0
{
  BITCODE_T name;
  BITCODE_BL value;
} Dwg_AECCDbImportStormSewerDefaults_unknown_d0;

typedef struct _dwg_AECCDbImportStormSewerDefaults_unknown_e8
{
  BITCODE_T name;
  BITCODE_BL value;
} Dwg_AECCDbImportStormSewerDefaults_unknown_e8;

/* AeccDbImportStormSewerDefaults, AECC_IMPORT_STORM_SEWER_DEFAULTS (AeccNetwork.tx) */
typedef struct _dwg_AECCDbImportStormSewerDefaults
{
  Dwg_AECCDbTreeNode base;
  Dwg_AECCDbImportStormSewerDefaults_unknown_b8 *unknown_b8;
  BITCODE_BL num_unknown_d0;
  Dwg_AECCDbImportStormSewerDefaults_unknown_d0 *unknown_d0;
  BITCODE_BL num_unknown_e8;
  Dwg_AECCDbImportStormSewerDefaults_unknown_e8 *unknown_e8;
} Dwg_AECCDbImportStormSewerDefaults;

/* AeccDbInterference, AECC_INTERFERENCE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbInterference
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbInterference;

/* AeccDbInterferenceCheck, AECC_INTERFERENCE_CHECK (AeccNetwork.tx) */
typedef struct _dwg_AECCDbInterferenceCheck
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbInterferenceCheck;

/* AeccDbInterferenceStyle, AECC_INTERFERENCE_STYLE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbInterferenceStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbInterferenceStyle;

/* AeccDbObject, AECC_OBJECT (AeccvBase.tx) */
typedef struct _dwg_AECCDbObject
{
  Dwg_AECDbObject base;
  BITCODE_BS c3d_version;
} Dwg_AECCDbObject;

/* AeccDbInternalPointsAPI, AECC_INTERNAL_POINTS_API (AeccLand.dbx) */
typedef struct _dwg_AECCDbInternalPointsAPI
{
  Dwg_AECCDbObject base;
} Dwg_AECCDbInternalPointsAPI;

/* AeccDbIntersectionBase, AECC_INTERSECTION_BASE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbIntersectionBase
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbIntersectionBase;

/* AeccDbIntersection, AECC_INTERSECTION (AeccRoadway.tx) */
typedef struct _dwg_AECCDbIntersection
{
  Dwg_AECCDbIntersectionBase base;
} Dwg_AECCDbIntersection;

/* AeccDbIntersectionBaseStyle, AECC_INTERSECTION_STYLE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbIntersectionBaseStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbIntersectionBaseStyle;

/* AeccDbIntersectionLocationLabel, AECC_INTERSECTION_LOCATION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbIntersectionLocationLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbIntersectionLocationLabel;

/* AeccDbIntersectionStyle, AECC_INTERSECTION_STYLE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbIntersectionStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbIntersectionStyle;

/* AeccDbLabelStyle, AECC_LABEL_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyle
{
  Dwg_AECCDbAnnotation base;
} Dwg_AECCDbLabelStyle;

/* AECCDbLabelStyleCollector_Component (AecBase.tx) */
typedef struct _dwg_AECCDbLabelStyleCollector_Component
{
  BITCODE_BL unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BL unknown_10;
  BITCODE_B unknown_14;
  BITCODE_RC unknown_15;
  BITCODE_H unknown_18;
  BITCODE_BL unknown_20;
  BITCODE_3BD unknown_28;
  BITCODE_B unknown_40;
} Dwg_AECCDbLabelStyleCollector_Component;

typedef struct _dwg_AECCDbLabelStyleCollector_indexed_components
{
  Dwg_AECCDbLabelStyleCollector_Component component;
  BITCODE_BL index;
} Dwg_AECCDbLabelStyleCollector_indexed_components;

typedef struct _dwg_AECCDbLabelStyleCollector_components
{
  BITCODE_H component;
} Dwg_AECCDbLabelStyleCollector_components;

/* AeccDbLabelStyleCollector, AECC_LABEL_COLLECTOR_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleCollector
{
  Dwg_AECCDbLabelStyle base;
  BITCODE_B unknown_310;
  BITCODE_B display_mode;
  BITCODE_BD leader_text_height;
  BITCODE_B collector_border_visibility;
  BITCODE_BD border_and_leader_gap;
  BITCODE_BL collector_border_type;
  BITCODE_B collector_background_mask;
  BITCODE_B leader_justification;
  BITCODE_CMC leader_text_color;
  BITCODE_H collector_border_linetype;
  BITCODE_BL collector_border_lineweight;
  BITCODE_H unknown_r1;
  BITCODE_BL num_components;
  Dwg_AECCDbLabelStyleCollector_indexed_components *indexed_components;
  Dwg_AECCDbLabelStyleCollector_components *components;
  BITCODE_BL num_components_by_order;
  BITCODE_H *components_by_order;
  BITCODE_BD unknown_3b8;
  BITCODE_H unknown_3b0;
} Dwg_AECCDbLabelStyleCollector;

/* AeccDbLabelNode, AECC_LABEL_NODE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelNode
{
  Dwg_AECCDbLabelStyleCollector base;
} Dwg_AECCDbLabelNode;

/* AeccDbLabelStyleBlock, AECC_LABEL_BLOCK_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleBlock
{
  Dwg_AECCDbLabelStyle base;
  BITCODE_H block;
  BITCODE_BD angle;
  Dwg_AECCSmartString angle_expr;
  BITCODE_BD height;
  Dwg_AECCSmartString height_expr;
  BITCODE_BL attachment;
  BITCODE_H parent_;
} Dwg_AECCDbLabelStyleBlock;

/* AeccDbLabelStyleRadialLine, AECC_LABEL_RADIAL_LINE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleRadialLine
{
  Dwg_AECCDbLabelStyle base;
  BITCODE_B use_end_point_anchor;
  BITCODE_T end_point_anchor_component;
  BITCODE_BL end_point_anchor_point;
  BITCODE_BD start_point_x_offset;
  Dwg_AECCSmartString start_point_x_offset_expr;
  BITCODE_BD start_point_y_offset;
  Dwg_AECCSmartString start_point_y_offset_expr;
  BITCODE_BD end_point_x_offset;
  Dwg_AECCSmartString end_point_x_offset_expr;
  BITCODE_BD end_point_y_offset;
  Dwg_AECCSmartString end_point_y_offset_expr;
  BITCODE_BD length;
  Dwg_AECCSmartString length_expr;
  BITCODE_BD angle;
  Dwg_AECCSmartString angle_expr;
  BITCODE_BL length_type;
  BITCODE_BD length_percentage;
  BITCODE_BL unknown_370;
  BITCODE_H parent_;
} Dwg_AECCDbLabelStyleRadialLine;

/* AeccDbLabelStyleText, AECC_LABEL_TEXT_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleText
{
  Dwg_AECCDbLabelStyle base;
  BITCODE_BS num_chars;
  BITCODE_TF chars;
  Dwg_AECCBinaryData contents;
  BITCODE_BD angle;
  Dwg_AECCSmartString angle_expr;
  BITCODE_BL attachment;
  BITCODE_BL justification;
  BITCODE_B is_allow_curved_text;
  BITCODE_BD unknown_340;
  Dwg_AECCSmartString unknown_348;
  BITCODE_H parent_;
} Dwg_AECCDbLabelStyleText;

/* AeccDbLabelStyleTextIterator, AECC_LABEL_TEXT_ITERATOR_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleTextIterator
{
  Dwg_AECCDbLabelStyleText base;
  BITCODE_BL vector_id;
} Dwg_AECCDbLabelStyleTextIterator;

/* AeccDbLabelStyleTextIteratorCurveOrSpiral, AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleTextIteratorCurveOrSpiral
{
  Dwg_AECCDbLabelStyleTextIterator base;
  BITCODE_BL unknown_368;
  BITCODE_BL unknown_36c;
  Dwg_AECCBinaryData spiral_context;
} Dwg_AECCDbLabelStyleTextIteratorCurveOrSpiral;

/* AeccDbLabelStyleTextPropFieldObject, AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleTextPropFieldObject
{
  Dwg_AECCDbLabelStyleText base;
  BITCODE_B unknown_358;
  Dwg_AECCSmartString reference_class;
} Dwg_AECCDbLabelStyleTextPropFieldObject;

/* AeccDbLabelStyleTick, AECC_LABEL_TICK_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleTick
{
  Dwg_AECCDbLabelStyleBlock base;
  BITCODE_BL is_align_with_object_overridden;
  BITCODE_BL is_align_with_object_locked;
  BITCODE_B is_align_with_object;
} Dwg_AECCDbLabelStyleTick;

/* AeccDbLabelStyleVectorArrow, AECC_LABEL_VECTOR_ARROW_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLabelStyleVectorArrow
{
  Dwg_AECCDbLabelStyle base;
  BITCODE_BL fixed_length;
  BITCODE_BD length;
  Dwg_AECCSmartString length_expr;
  BITCODE_BD arrow_head_size;
  Dwg_AECCSmartString arrow_head_size_expr;
  BITCODE_H arrow_head_style;
  BITCODE_BD rotation_angle;
  Dwg_AECCSmartString rotation_angle_expr;
  BITCODE_H parent_;
} Dwg_AECCDbLabelStyleVectorArrow;

/* AeccDbLegendScheduleTable, AECC_LEGEND_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLegendScheduleTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbLegendScheduleTable;

/* AECCUnicodeContainer (AecBase.tx) */
typedef struct _dwg_AECCUnicodeContainer
{
  Dwg_AECCBinaryDataString unicode_text;
  BITCODE_T text;
} Dwg_AECCUnicodeContainer;

typedef struct _dwg_AECCDbLegendScheduleTableStyle_data
{
  BITCODE_BL data_type;
  Dwg_AECCUnicodeContainer text;
} Dwg_AECCDbLegendScheduleTableStyle_data;

typedef struct _dwg_AECCDbLegendScheduleTableStyle_components
{
  BITCODE_BL unknown_0;
  BITCODE_T unknown_8;
  BITCODE_T unknown_18;
  BITCODE_T unknown_10;
} Dwg_AECCDbLegendScheduleTableStyle_components;

typedef struct _dwg_AECCDbLegendScheduleTableStyle_columns
{
  BITCODE_BL num_data;
  Dwg_AECCDbLegendScheduleTableStyle_data *data;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BD width;
  BITCODE_BL num_components;
  Dwg_AECCDbLegendScheduleTableStyle_components *components;
} Dwg_AECCDbLegendScheduleTableStyle_columns;

typedef struct _dwg_AECCDbLegendScheduleTableStyle_legend_columns_components
{
  BITCODE_BL unknown_0;
  BITCODE_T unknown_8;
  BITCODE_T unknown_10;
  BITCODE_T unknown_18;
} Dwg_AECCDbLegendScheduleTableStyle_legend_columns_components;

typedef struct _dwg_AECCDbLegendScheduleTableStyle_legend_columns
{
  BITCODE_BL num_data;
  Dwg_AECCDbLegendScheduleTableStyle_data *data;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BD width;
  BITCODE_BL num_components;
  Dwg_AECCDbLegendScheduleTableStyle_legend_columns_components *components;
} Dwg_AECCDbLegendScheduleTableStyle_legend_columns;

typedef struct _dwg_AECCDbLegendScheduleTableStyle_unknown_258
{
  BITCODE_BL value;
} Dwg_AECCDbLegendScheduleTableStyle_unknown_258;

/* AeccDbLegendScheduleTableStyle, AECC_LEGEND_TABLE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLegendScheduleTableStyle
{
  Dwg_AECCDbStyle base;
  BITCODE_BL type;
  BITCODE_BL num_columns;
  Dwg_AECCDbLegendScheduleTableStyle_columns *columns;
  BITCODE_BD data_text_height;
  BITCODE_BD header_text_height;
  BITCODE_BD title_text_height;
  BITCODE_H title_text_style;
  BITCODE_H header_text_style;
  BITCODE_H data_text_style;
  Dwg_AECCUnicodeContainer title;
  BITCODE_BL title_justification;
  BITCODE_BL sorting_column;
  BITCODE_B is_sorting_ascending;
  BITCODE_B is_wrap_text;
  BITCODE_B is_maintain_view_orientation;
  BITCODE_B is_repeat_title_in_split_tables;
  BITCODE_B is_repeat_column_headers_in_split_tables;
  BITCODE_B unknown_1b0;
  BITCODE_B unknown_1b1;
  BITCODE_T unknown_1c0;
  BITCODE_RC unknown_1c8;
  BITCODE_BL unknown_1cc;
  BITCODE_BL legend_num_columns;
  Dwg_AECCDbLegendScheduleTableStyle_legend_columns *legend_columns;
  BITCODE_BD legend_data_text_height;
  BITCODE_BD legend_header_text_height;
  BITCODE_BD legend_title_text_height;
  BITCODE_H legend_title_text_style;
  BITCODE_H legend_header_text_style;
  BITCODE_H legend_data_text_style;
  Dwg_AECCUnicodeContainer legend_title;
  BITCODE_BL legend_title_justification;
  BITCODE_BL legend_sorting_column;
  BITCODE_B legend_is_sorting_ascending;
  BITCODE_B legend_is_wrap_text;
  BITCODE_B legend_is_maintain_view_orientation;
  BITCODE_B legend_is_repeat_title_in_split_tables;
  BITCODE_B legend_is_repeat_column_headers_in_split_tables;
  BITCODE_B legend_unknown_1b0;
  BITCODE_B legend_unknown_1b1;
  BITCODE_BL unknown_238;
  BITCODE_BL num_unknown_240;
  BITCODE_T *unknown_240;
  BITCODE_RC num_unknown_258;
  Dwg_AECCDbLegendScheduleTableStyle_unknown_258 *unknown_258;
} Dwg_AECCDbLegendScheduleTableStyle;

typedef struct _dwg_AECCDbLocalCoordSys_unknown_60
{
  BITCODE_RD value;
} Dwg_AECCDbLocalCoordSys_unknown_60;

/* AeccDbLocalCoordSys, AECC_LOCAL_COORDINATE_SYSTEM (AeccLand.tx) */
typedef struct _dwg_AECCDbLocalCoordSys
{
  Dwg_AECCDbTreeNode base;
  BITCODE_T coord_sys_name;
  Dwg_AECCDbLocalCoordSys_unknown_60 *unknown_60;
  BITCODE_RL unknown_58;
  BITCODE_RC unknown_54;
  BITCODE_TF padding;
} Dwg_AECCDbLocalCoordSys;

/* AeccDbLotLine, AECC_PARCEL_SEGMENT (AeccLand.tx) */
typedef struct _dwg_AECCDbLotLine
{
  Dwg_AECCDbFeature base;
} Dwg_AECCDbLotLine;

/* AeccDbLotLineScheduleTable, AECC_LINE_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbLotLineScheduleTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbLotLineScheduleTable;

/* AECCMapCheckSide_SideInfo (AecBase.tx) */
typedef struct _dwg_AECCMapCheckSide_SideInfo
{
  BITCODE_2RD unknown_0;
  BITCODE_BS unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_B unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_2RD unknown_30;
  BITCODE_BS unknown_40;
  BITCODE_BS unknown_42;
  BITCODE_BD unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_B unknown_68;
  BITCODE_B unknown_69;
  BITCODE_B unknown_6a;
  BITCODE_B unknown_6b;
  BITCODE_B unknown_6c;
  BITCODE_B unknown_6d;
  BITCODE_BD unknown_70;
  BITCODE_2RD unknown_78;
  BITCODE_BD unknown_88;
  BITCODE_BD unknown_90;
  BITCODE_BS unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_BD unknown_a8;
  BITCODE_B unknown_b0;
  BITCODE_B unknown_b1;
} Dwg_AECCMapCheckSide_SideInfo;

/* AECCMapCheckSide (AeccLand.tx) */
typedef struct _dwg_AECCMapCheckSide
{
  Dwg_AECCMapCheckSide_SideInfo unknown_18;
  Dwg_AECCMapCheckSide_SideInfo unknown_d0;
} Dwg_AECCMapCheckSide;

typedef struct _dwg_AECCDbMapcheck_sides
{
  Dwg_AECCMapCheckSide side;
} Dwg_AECCDbMapcheck_sides;

/* AeccDbMapcheck, AECC_MAPCHECK (AeccLand.tx) */
typedef struct _dwg_AECCDbMapcheck
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BS unknown_b8;
  BITCODE_T unknown_c0;
  BITCODE_2RD unknown_c8;
  BITCODE_BD unknown_d8;
  BITCODE_BD unknown_e0;
  BITCODE_BD unknown_e8;
  BITCODE_BD unknown_f0;
  BITCODE_BD unknown_f8;
  BITCODE_BL num_sides;
  Dwg_AECCDbMapcheck_sides *sides;
  BITCODE_B unknown_100;
  BITCODE_B unknown_101;
} Dwg_AECCDbMapcheck;

/* AeccDbMarkerStyle, AECC_MARKER_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbMarkerStyle
{
  Dwg_AECCDbStyle base;
  BITCODE_H block_id;
  BITCODE_BS symbol;
  BITCODE_BD rotation_angle;
  BITCODE_BD size;
  BITCODE_RC scaling_method;
  BITCODE_RC marker_mode;
  BITCODE_BD fixed_scale;
  BITCODE_BD unknown_170;
  BITCODE_BD unknown_178;
  BITCODE_RC orientation_reference;
  BITCODE_BL block;
} Dwg_AECCDbMarkerStyle;

/* AeccDbMarkerStyleBlockMap, AECC_DBMARKER_STYLE_BLOCK_MAP (AeccLand.tx) */
typedef struct _dwg_AECCDbMarkerStyleBlockMap
{
  Dwg_AECCDbObject base;
} Dwg_AECCDbMarkerStyleBlockMap;

/* AeccDbMassHaulLine, AECC_MASSHAULLINE (AeccLand.tx) */
typedef struct _dwg_AECCDbMassHaulLine
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbMassHaulLine;

/* AeccDbMassHaulLineStyle, AECC_MASS_HAUL_LINE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbMassHaulLineStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbMassHaulLineStyle;

/* AeccDbMatchLine, AECC_MATCHLINE (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbMatchLine
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbMatchLine;

/* AeccDbMatchLineLabeling, AECC_MATCHLINE_LABEL_GROUP (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbMatchLineLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbMatchLineLabeling;

/* AeccDbMatchLineStyle, AECC_MATCHLINE_STYLE (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbMatchLineStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbMatchLineStyle;

/* AeccDbSection, AECC_SECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbSection
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbSection;

/* AeccDbMaterialSection, AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbMaterialSection
{
  Dwg_AECCDbSection base;
} Dwg_AECCDbMaterialSection;

/* AeccDbMaterialStyle, AECC_MATERIAL_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbMaterialStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbMaterialStyle;

typedef struct _dwg_AECCDbNameTemplatesNode_templates
{
  BITCODE_T unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
  BITCODE_BL unknown_10;
} Dwg_AECCDbNameTemplatesNode_templates;

/* AeccDbNameTemplatesNode, AECC_NAME_TEMPLATES_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbNameTemplatesNode
{
  Dwg_AECCDbXTreeNode base;
  BITCODE_BL num_templates;
  Dwg_AECCDbNameTemplatesNode_templates *templates;
} Dwg_AECCDbNameTemplatesNode;

/* AeccDbNameTemplatesRoot, AECC_NAME_TEMPLATES_ROOT (AeccvBase.tx) */
typedef struct _dwg_AECCDbNameTemplatesRoot
{
  Dwg_AECCDbXTreeNode base;
} Dwg_AECCDbNameTemplatesRoot;

/* AeccDbNetworkBase, AECC_NETWORK_BASE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetworkBase
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbNetworkBase;

/* AeccDbNetwork, AECC_NETWORK (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetwork
{
  Dwg_AECCDbNetworkBase base;
} Dwg_AECCDbNetwork;

typedef struct _dwg_AECCDbNetworkCatalogDef_unknown_c0
{
  BITCODE_T unknown_0;
  BITCODE_T unknown_8;
  BITCODE_BL unknown_10;
} Dwg_AECCDbNetworkCatalogDef_unknown_c0;

typedef struct _dwg_AECCDbNetworkCatalogDef_unknown_d8
{
  BITCODE_T unknown_0;
  BITCODE_T unknown_8;
} Dwg_AECCDbNetworkCatalogDef_unknown_d8;

typedef struct _dwg_AECCDbNetworkCatalogDef_unknown_108
{
  BITCODE_RS value;
} Dwg_AECCDbNetworkCatalogDef_unknown_108;

/* AeccDbNetworkCatalogDef, AECC_NETWORK_PART_CATALOG_DEF_NODE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetworkCatalogDef
{
  Dwg_AECCDbTreeNode base;
  Dwg_AEC_ImpObj part_record;
  BITCODE_BS num_unknown_c0;
  Dwg_AECCDbNetworkCatalogDef_unknown_c0 *unknown_c0;
  BITCODE_BS num_unknown_d8;
  Dwg_AECCDbNetworkCatalogDef_unknown_d8 *unknown_d8;
  BITCODE_BS unknown_f0;
  BITCODE_BS unknown_f2;
  BITCODE_TF unknown_f8_r1;
  BITCODE_TF unknown_f8;
  BITCODE_BS num_unknown_108;
  Dwg_AECCDbNetworkCatalogDef_unknown_108 *unknown_108;
} Dwg_AECCDbNetworkCatalogDef;

/* AeccDbNetworkPart, AECC_NETWORK_PART (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetworkPart
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbNetworkPart;

/* AeccDbNetworkPartConnector, AECC_NETWORK_PART_CONNECTOR (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetworkPartConnector
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbNetworkPartConnector;

/* AeccDbNetworkPartDef, AECC_NETWORK_PART_DEF (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetworkPartDef
{
  Dwg_AECCDbDictRecord base;
} Dwg_AECCDbNetworkPartDef;

/* AeccDbNetworkPartRules, AECC_NETWORK_PART_RULES (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetworkPartRules
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_rules;
  BITCODE_H *rules;
} Dwg_AECCDbNetworkPartRules;

/* AECCDbNetworkPipeRunsDataObject_VariantBucket (AecBase.tx) */
typedef struct _dwg_AECCDbNetworkPipeRunsDataObject_VariantBucket
{
  Dwg_AECCVariantArray properties;
  BITCODE_B unknown_18;
} Dwg_AECCDbNetworkPipeRunsDataObject_VariantBucket;

/* AeccDbNetworkPipeRunsDataObject, AECC_NETWORK_PIPE_RUNS (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbNetworkPipeRunsDataObject
{
  BITCODE_BS c3d_version;
  Dwg_AECCDbNetworkPipeRunsDataObject_VariantBucket root;
} Dwg_AECCDbNetworkPipeRunsDataObject;

typedef struct _dwg_AECCScriptPropertyCollection_groups
{
  Dwg_AECCScriptPropertyGroup group;
} Dwg_AECCScriptPropertyCollection_groups;

/* AECCScriptPropertyCollection (AeccvBase.tx) */
typedef struct _dwg_AECCScriptPropertyCollection
{
  Dwg_AECCScriptPropertyCollection_groups *groups;
} Dwg_AECCScriptPropertyCollection;

/* AeccDbNetworkRule, AECC_NETWORK_RULE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbNetworkRule
{
  Dwg_AECCDbXTreeNode base;
  BITCODE_H unknown_d8;
  BITCODE_BL unknown_e0;
  BITCODE_BL unknown_e4;
  BITCODE_BL unknown_e8;
  BITCODE_T unknown_f0;
  BITCODE_T unknown_f8;
  BITCODE_T unknown_100;
  Dwg_AECCScriptPropertyCollection unknown_108;
} Dwg_AECCDbNetworkRule;

/* AeccDbRuntimeState, AECC_RUNTIMESTATE (AeccvBase.tx) */
typedef struct _dwg_AECCDbRuntimeState
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbRuntimeState;

/* AeccDbNetworkState, AECC_CIVILBASESTATE (AeccvBase.tx) */
typedef struct _dwg_AECCDbNetworkState
{
  Dwg_AECCDbRuntimeState base;
} Dwg_AECCDbNetworkState;

/* AeccDbNoteLabel, AECC_GENERAL_NOTE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbNoteLabel
{
  Dwg_AECCDbLabel base;
} Dwg_AECCDbNoteLabel;

typedef struct _dwg_AECCDbOffsetAlignmentInfo_unknown_38
{
  Dwg_AECCAlignmentUnkSubObj2 item;
} Dwg_AECCDbOffsetAlignmentInfo_unknown_38;

typedef struct _dwg_AECCDbOffsetAlignmentInfo_unknown_50
{
  Dwg_AECCAlignmentUnkSubObj3 item;
} Dwg_AECCDbOffsetAlignmentInfo_unknown_50;

typedef struct _dwg_AECCDbOffsetAlignmentInfo_unknown_68
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL num_unknown_8;
  BITCODE_BL *unknown_8;
} Dwg_AECCDbOffsetAlignmentInfo_unknown_68;

typedef struct _dwg_AECCDbOffsetAlignmentInfo_unknown_98
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  BITCODE_BL unknown_20;
  BITCODE_2RD unknown_28;
  BITCODE_2RD unknown_38;
} Dwg_AECCDbOffsetAlignmentInfo_unknown_98;

typedef struct _dwg_AECCDbOffsetAlignmentInfo_unknown_80
{
  BITCODE_BD unknown_0;
  BITCODE_TF guid;
} Dwg_AECCDbOffsetAlignmentInfo_unknown_80;

/* AECCDbOffsetAlignmentInfo (AeccLand.tx) */
typedef struct _dwg_AECCDbOffsetAlignmentInfo
{
  BITCODE_H unknown_18;
  BITCODE_BD unknown_30;
  BITCODE_BL unknown_28;
  BITCODE_B unknown_20;
  BITCODE_B unknown_21;
  BITCODE_BL unknown_24;
  BITCODE_BL num_unknown_38;
  Dwg_AECCDbOffsetAlignmentInfo_unknown_38 *unknown_38;
  BITCODE_BL num_unknown_50;
  Dwg_AECCDbOffsetAlignmentInfo_unknown_50 *unknown_50;
  BITCODE_BL num_unknown_68;
  Dwg_AECCDbOffsetAlignmentInfo_unknown_68 *unknown_68;
  BITCODE_BL num_unknown_98;
  Dwg_AECCDbOffsetAlignmentInfo_unknown_98 *unknown_98;
  BITCODE_BL num_unknown_80;
  Dwg_AECCDbOffsetAlignmentInfo_unknown_80 *unknown_80;
  BITCODE_BL type;
  BITCODE_BL unknown_b4;
  BITCODE_BD unknown_b8;
  BITCODE_BD unknown_c0;
  BITCODE_BL num_unknown_d8;
  BITCODE_BL *unknown_d8;
  BITCODE_BL num_unknown_f0;
  BITCODE_BL *unknown_f0;
  BITCODE_BL unknown_c8;
  BITCODE_BL num_unknown_108;
  BITCODE_BL *unknown_108;
  BITCODE_BL unknown_cc;
  BITCODE_BL unknown_d0;
} Dwg_AECCDbOffsetAlignmentInfo;

/* AeccDbOffsetElevLabel, AECC_OFFSET_ELEVATION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbOffsetElevLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbOffsetElevLabel;

typedef struct _dwg_AECCImpPG_points
{
  BITCODE_RL id;
} Dwg_AECCImpPG_points;

/* AeccImpPG (AeccLand.tx) */
typedef struct _dwg_AECCImpPG
{
  BITCODE_BS flags;
  BITCODE_BL priority;
  BITCODE_H label_style;
  BITCODE_H point_style;
  BITCODE_BL point_count;
  Dwg_AECCImpPG_points *points;
  BITCODE_H query_statement;
  BITCODE_H own_query_statement;
  BITCODE_B unknown_78;
  BITCODE_B unknown_79;
  BITCODE_H own_points_node;
  BITCODE_H own_point_groups_node;
  BITCODE_H points_node;
  BITCODE_H point_groups_node;
  BITCODE_BL unknown_7c;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
  BITCODE_BD min_point_elevation;
  BITCODE_BD unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_BD max_point_elevation;
  BITCODE_BD point_group_elevation;
  Dwg_AECCSmartString raw_description;
  BITCODE_H settings_node;
  BITCODE_H point_elevation_ext_data_ref;
  BITCODE_H raw_description_ext_data_ref;
  Dwg_AECCSmartString unknown_100;
  BITCODE_BL unknown_108;
  BITCODE_BL unknown_10c;
  Dwg_AECCSmartString unknown_110;
  BITCODE_BL unknown_118;
  BITCODE_BL unknown_11c;
  BITCODE_BS unknown_120;
  BITCODE_BS unknown_122;
  BITCODE_TF unknown_124;
  BITCODE_BL unknown_12c;
  BITCODE_BS unknown_130;
  BITCODE_BS unknown_132;
  BITCODE_TF unknown_134;
  BITCODE_BL unknown_13c;
} Dwg_AECCImpPG;

/* AeccImpAllPointsPG (AeccLand.tx) */
typedef struct _dwg_AECCImpAllPointsPG
{
  Dwg_AECCImpPG base;
} Dwg_AECCImpAllPointsPG;

/* AeccDbPG, AECC_POINT_PG (AeccLand.tx) */
typedef struct _dwg_AECCDbPG
{
  Dwg_AECCDbTreeNode base;
  BITCODE_T imp_class;
  BITCODE_B imp_class_is_AeccImpPG; /* imp_class is "AeccImpPG" */
  Dwg_AECCImpPG imp;
  BITCODE_B imp_class_is_AeccImpAllPointsPG; /* imp_class is "AeccImpAllPointsPG" */
  Dwg_AECCImpAllPointsPG all_points_imp;
} Dwg_AECCDbPG;

/* AeccDbParcelFaceLabel, AECC_PARCEL_FACE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbParcelFaceLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbParcelFaceLabel;

/* AeccDbParcelNode, AECC_PARCEL_NODE (AeccLand.tx) */
typedef struct _dwg_AECCDbParcelNode
{
  Dwg_AECCDbXTreeNode base;
  BITCODE_H unknown_d8;
  BITCODE_H unknown_e0;
  BITCODE_H unknown_e8;
} Dwg_AECCDbParcelNode;

/* AeccDbParcelSegmentLabel, AECC_PARCEL_SEGMENT_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbParcelSegmentLabel
{
  Dwg_AECCDbGeneralLabel base;
} Dwg_AECCDbParcelSegmentLabel;

/* AeccDbParcelSegmentTable, AECC_PARCEL_SEGMENT_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbParcelSegmentTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbParcelSegmentTable;

/* AeccDbParcelStyle, AECC_PARCEL_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbParcelStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbParcelStyle;

/* AeccDbPartFamilyItem, AECC_NETWORK_PART_FAMILY_ITEM (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPartFamilyItem
{
  Dwg_AECCDbXTreeNode base;
  BITCODE_T unknown_d8;
  BITCODE_T unknown_e0;
  BITCODE_BL type;
  BITCODE_T unknown_f0;
  BITCODE_T unknown_f8;
  BITCODE_BL unknown_100;
} Dwg_AECCDbPartFamilyItem;

/* AeccDbPartList, AECC_NETWORK_PART_LIST (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPartList
{
  Dwg_AECCDbStyle base;
  BITCODE_T unknown_140;
  BITCODE_T unknown_148;
  BITCODE_T unknown_150;
  BITCODE_T unknown_158;
} Dwg_AECCDbPartList;

/* AeccDbPartPropertyMappings, AECC_PART_PROPERTY_MAPPINGS (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPartPropertyMappings
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL unknown_b8;
} Dwg_AECCDbPartPropertyMappings;

/* AeccDbPartSectionLabel, AECC_PART_SECTION_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPartSectionLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbPartSectionLabel;

/* AeccDbPartSizeFilter, AECC_PART_SIZE_FILTER (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPartSizeFilter
{
  Dwg_AECCDbXTreeNode base;
  Dwg_AEC_ImpObj part_record;
  BITCODE_BL unknown_e0;
  BITCODE_H unknown_e8;
  BITCODE_H unknown_f0;
  BITCODE_H unknown_f8;
  BITCODE_BL num_unknown_100;
  BITCODE_T *unknown_100;
} Dwg_AECCDbPartSizeFilter;

/* AeccDbPipe, AECC_PIPE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipe
{
  Dwg_AECCDbNetworkPart base;
} Dwg_AECCDbPipe;

/* AeccDbPipeAndStructureTable, AECC_PIPE_STRUCTURE_TABLE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeAndStructureTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbPipeAndStructureTable;

/* AeccDbPipeLabel, AECC_PIPE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbPipeLabel;

/* AECCLand100, AECC_PIPENETWORKBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbPipeNetworkBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbPipeNetworkBandLabeling;

/* AeccDbPipeProfileLabel, AECC_PIPE_PROFILE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeProfileLabel
{
  Dwg_AECCDbPipeProfileLabelBase base;
} Dwg_AECCDbPipeProfileLabel;

/* AeccDbPipeRules, AECC_PIPE_RULES (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeRules
{
  Dwg_AECCDbNetworkPartRules base;
} Dwg_AECCDbPipeRules;

/* AeccDbPipeSectionLabel, AECC_PIPE_SECTION_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeSectionLabel
{
  Dwg_AECCDbPartSectionLabel base;
} Dwg_AECCDbPipeSectionLabel;

/* AeccDbPipeStyleBase, AECC_PIPE_STYLE_BASE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeStyleBase
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbPipeStyleBase;

/* AeccDbPipeStyle, AECC_PIPE_STYLE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeStyle
{
  Dwg_AECCDbPipeStyleBase base;
} Dwg_AECCDbPipeStyle;

/* AeccDbPipeStyleExtension, AECC_PIPE_STYLE_EXTENSION (AeccNetwork.tx) */
typedef struct _dwg_AECCDbPipeStyleExtension
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbPipeStyleExtension;

typedef struct _dwg_AECCDbPointCloudDataImpl_elevation_ranges
{
  BITCODE_BS unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
} Dwg_AECCDbPointCloudDataImpl_elevation_ranges;

typedef struct _dwg_AECCDbPointCloudDataImpl_source_files
{
  BITCODE_T unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
  BITCODE_H unknown_10;
} Dwg_AECCDbPointCloudDataImpl_source_files;

/* AeccDbPointCloudDataImpl, AECC_POINTCLOUD_DATA_IMPL (AeccPointCloud.tx) */
typedef struct _dwg_AECCDbPointCloudDataImpl
{
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_H unknown_30;
  BITCODE_BL num_elevation_ranges;
  Dwg_AECCDbPointCloudDataImpl_elevation_ranges *elevation_ranges;
  BITCODE_BD unknown_50;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_BL unknown_68;
  BITCODE_BL unknown_6c;
  BITCODE_BL unknown_70;
  BITCODE_B unknown_74;
  BITCODE_BL num_source_files;
  Dwg_AECCDbPointCloudDataImpl_source_files *source_files;
  BITCODE_B unknown_90;
  BITCODE_B unknown_91;
  BITCODE_B unknown_92;
  BITCODE_B unknown_93;
  BITCODE_B unknown_94;
  BITCODE_BD unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_B unknown_a8;
  BITCODE_BL unknown_ac;
} Dwg_AECCDbPointCloudDataImpl;

/* AeccDbPointCloudData, AECC_POINTCLOUD_DATA (AeccPointCloud.tx) */
typedef struct _dwg_AECCDbPointCloudData
{
  BITCODE_BS c3d_version;
  BITCODE_H impl_owner;
  BITCODE_BL num_impl_reactors;
  BITCODE_H *impl_reactors;
  BITCODE_B impl_is_xdic_missing;
  BITCODE_H impl_xdic;
  BITCODE_H impl_xdic_r2000;
  BITCODE_B impl_has_ds_data;
  Dwg_AECCDbPointCloudDataImpl impl;
} Dwg_AECCDbPointCloudData;

typedef struct _dwg_AECCDbPointCloudStyle_lidar_classification
{
  BITCODE_H unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_B unknown_c;
} Dwg_AECCDbPointCloudStyle_lidar_classification;

/* AeccDbPointCloudStyle, AECC_POINTCLOUD_STYLE (AeccPointCloud.tx) */
typedef struct _dwg_AECCDbPointCloudStyle
{
  Dwg_AECCDbStyle base;
  Dwg_AECCDbPointCloudStyle_lidar_classification *lidar_classification;
} Dwg_AECCDbPointCloudStyle;

/* AeccDbPointDescKey2, AECC_POINT_DESCRIPTION_KEY2 (AeccLand.tx) */
typedef struct _dwg_AECCDbPointDescKey2
{
  Dwg_AECCDbObject base;
  BITCODE_T code;
  Dwg_AECCSmartString format;
  Dwg_AECCSmartString layer;
  BITCODE_BD marker_fixed_rotation;
  BITCODE_BD fixed_scale_factor;
  BITCODE_BS marker_rotate_parameter;
  BITCODE_BS scale_parameter;
  BITCODE_H style;
  BITCODE_H point_label_style;
  BITCODE_BS applied_flags;
  BITCODE_BD label_fixed_rotation;
  BITCODE_BS label_rotate_parameter;
} Dwg_AECCDbPointDescKey2;

/* AeccDbPointDescKeySet, AECC_POINT_DESCRIPTION_KEY_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbPointDescKeySet
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL num_vec_b8;
  BITCODE_H *vec_b8;
} Dwg_AECCDbPointDescKeySet;

/* AeccDbPointDescKeySetsNode, AECC_POINT_DESCRIPTION_KEY_SET_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbPointDescKeySetsNode
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL num_key_sets;
  BITCODE_H *key_sets;
} Dwg_AECCDbPointDescKeySetsNode;

/* AeccDbPointGroup, AECC_POINT_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbPointGroup
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbPointGroup;

/* AeccDbPointGroupsNode, AECC_POINT_GROUP_NODE (AeccLand.tx) */
typedef struct _dwg_AECCDbPointGroupsNode
{
  Dwg_AECCDbTreeNode base;
  BITCODE_H label_style;
  BITCODE_H point_style;
} Dwg_AECCDbPointGroupsNode;

/* AeccDbPointScheduleTable, AECC_POINT_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbPointScheduleTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbPointScheduleTable;

/* AeccDbPointStyle, AECC_POINT_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbPointStyle
{
  Dwg_AECCDbMarkerStyle base;
  BITCODE_RC display_mode;
  BITCODE_BD elevation;
  BITCODE_BD scale_factor;
} Dwg_AECCDbPointStyle;

typedef struct _dwg_AECCDbPointsNode_points
{
  BITCODE_BS unknown_28;
  BITCODE_3BD position;
  BITCODE_BL id;
  BITCODE_BS flags;
} Dwg_AECCDbPointsNode_points;

typedef struct _dwg_AECCDbPointsNode_styles
{
  BITCODE_BL id;
  BITCODE_H style;
} Dwg_AECCDbPointsNode_styles;

typedef struct _dwg_AECCDbPointsNode_label_styles
{
  BITCODE_BL id;
  BITCODE_H style;
} Dwg_AECCDbPointsNode_label_styles;

typedef struct _dwg_AECCDbPointsNode_obs_layers
{
  BITCODE_BL id;
  BITCODE_H layer;
} Dwg_AECCDbPointsNode_obs_layers;

typedef struct _dwg_AECCDbPointsNode_description_formats
{
  BITCODE_BL id;
  Dwg_AECCSmartString text;
} Dwg_AECCDbPointsNode_description_formats;

typedef struct _dwg_AECCDbPointsNode_names1
{
  BITCODE_BL id;
  Dwg_AECCSmartString text;
} Dwg_AECCDbPointsNode_names1;

typedef struct _dwg_AECCDbPointsNode_names2
{
  Dwg_AECCSmartString text;
  BITCODE_BL id;
} Dwg_AECCDbPointsNode_names2;

typedef struct _dwg_AECCDbPointsNode_raw_descriptions
{
  BITCODE_BL id;
  Dwg_AECCSmartString text;
} Dwg_AECCDbPointsNode_raw_descriptions;

typedef struct _dwg_AECCDbPointsNode_unknown_208
{
  BITCODE_BL id;
  BITCODE_BL value;
} Dwg_AECCDbPointsNode_unknown_208;

typedef struct _dwg_AECCDbPointsNode_xy_scales
{
  BITCODE_BL id;
  BITCODE_BD value;
} Dwg_AECCDbPointsNode_xy_scales;

typedef struct _dwg_AECCDbPointsNode_z_scales
{
  BITCODE_BL id;
  BITCODE_BD value;
} Dwg_AECCDbPointsNode_z_scales;

typedef struct _dwg_AECCDbPointsNode_marker_rotations
{
  BITCODE_BL id;
  BITCODE_BD value;
} Dwg_AECCDbPointsNode_marker_rotations;

typedef struct _dwg_AECCDbPointsNode_values
{
  BITCODE_BL id;
  BITCODE_BD value;
} Dwg_AECCDbPointsNode_values;

typedef struct _dwg_AECCDbPointsNode_double_props
{
  Dwg_AECCSmartString name;
  BITCODE_BL num_values;
  Dwg_AECCDbPointsNode_values *values;
} Dwg_AECCDbPointsNode_double_props;

typedef struct _dwg_AECCDbPointsNode_bool_props_values
{
  BITCODE_BL id;
  BITCODE_B value;
} Dwg_AECCDbPointsNode_bool_props_values;

typedef struct _dwg_AECCDbPointsNode_bool_props
{
  Dwg_AECCSmartString name;
  BITCODE_BL num_values;
  Dwg_AECCDbPointsNode_bool_props_values *values;
} Dwg_AECCDbPointsNode_bool_props;

typedef struct _dwg_AECCDbPointsNode_string_props_values
{
  BITCODE_BL id;
  BITCODE_T value;
} Dwg_AECCDbPointsNode_string_props_values;

typedef struct _dwg_AECCDbPointsNode_string_props
{
  Dwg_AECCSmartString name;
  BITCODE_BL num_values;
  Dwg_AECCDbPointsNode_string_props_values *values;
} Dwg_AECCDbPointsNode_string_props;

typedef struct _dwg_AECCDbPointsNode_int32_props_values
{
  BITCODE_BL id;
  BITCODE_BL value;
} Dwg_AECCDbPointsNode_int32_props_values;

typedef struct _dwg_AECCDbPointsNode_int32_props
{
  Dwg_AECCSmartString name;
  BITCODE_BL num_values;
  Dwg_AECCDbPointsNode_int32_props_values *values;
} Dwg_AECCDbPointsNode_int32_props;

typedef struct _dwg_AECCDbPointsNode_offsets
{
  BITCODE_BL key;
  BITCODE_3BD offset;
} Dwg_AECCDbPointsNode_offsets;

typedef struct _dwg_AECCDbPointsNode_offset_data
{
  BITCODE_BL id;
  BITCODE_BL num_offsets;
  Dwg_AECCDbPointsNode_offsets *offsets;
} Dwg_AECCDbPointsNode_offset_data;

typedef struct _dwg_AECCDbPointsNode_overrides
{
  BITCODE_H component;
  BITCODE_BL unknown_8;
  BITCODE_T text;
} Dwg_AECCDbPointsNode_overrides;

typedef struct _dwg_AECCDbPointsNode_label_overrides
{
  BITCODE_BL id;
  BITCODE_BL num_overrides;
  Dwg_AECCDbPointsNode_overrides *overrides;
} Dwg_AECCDbPointsNode_label_overrides;

typedef struct _dwg_AECCDbPointsNode_leader_vertex_positions
{
  BITCODE_BL id;
  BITCODE_BL num_positions;
  BITCODE_3BD *positions;
} Dwg_AECCDbPointsNode_leader_vertex_positions;

typedef struct _dwg_AECCDbPointsNode_label_rotations
{
  BITCODE_BL id;
  BITCODE_BD value;
} Dwg_AECCDbPointsNode_label_rotations;

typedef struct _dwg_AECCDbPointsNode_leader_attachment_options
{
  BITCODE_BL id;
  BITCODE_BL value;
} Dwg_AECCDbPointsNode_leader_attachment_options;

/* AeccDbPointsNode, AECC_POINT_NODE (AeccLand.tx) */
typedef struct _dwg_AECCDbPointsNode
{
  Dwg_AECCDbTreeNode base;
  BITCODE_BL num_points;
  Dwg_AECCDbPointsNode_points *points;
  BITCODE_BL num_styles;
  Dwg_AECCDbPointsNode_styles *styles;
  BITCODE_BL num_label_styles;
  Dwg_AECCDbPointsNode_label_styles *label_styles;
  BITCODE_BL num_obs_layers;
  Dwg_AECCDbPointsNode_obs_layers *obs_layers;
  BITCODE_BL num_description_formats;
  Dwg_AECCDbPointsNode_description_formats *description_formats;
  BITCODE_BL num_names1;
  Dwg_AECCDbPointsNode_names1 *names1;
  BITCODE_BL num_names2;
  Dwg_AECCDbPointsNode_names2 *names2;
  BITCODE_BL num_raw_descriptions;
  Dwg_AECCDbPointsNode_raw_descriptions *raw_descriptions;
  BITCODE_BL num_unknown_208;
  Dwg_AECCDbPointsNode_unknown_208 *unknown_208;
  BITCODE_BL num_xy_scales;
  Dwg_AECCDbPointsNode_xy_scales *xy_scales;
  BITCODE_BL num_z_scales;
  Dwg_AECCDbPointsNode_z_scales *z_scales;
  BITCODE_BL num_marker_rotations;
  Dwg_AECCDbPointsNode_marker_rotations *marker_rotations;
  BITCODE_H udp_class_node;
  BITCODE_BL num_double_props;
  Dwg_AECCDbPointsNode_double_props *double_props;
  BITCODE_BL num_bool_props;
  Dwg_AECCDbPointsNode_bool_props *bool_props;
  BITCODE_BL num_string_props;
  Dwg_AECCDbPointsNode_string_props *string_props;
  BITCODE_BL num_int32_props;
  Dwg_AECCDbPointsNode_int32_props *int32_props;
  BITCODE_BL num_offset_data;
  Dwg_AECCDbPointsNode_offset_data *offset_data;
  BITCODE_BL num_label_overrides;
  Dwg_AECCDbPointsNode_label_overrides *label_overrides;
  BITCODE_BL num_leader_vertex_positions;
  Dwg_AECCDbPointsNode_leader_vertex_positions *leader_vertex_positions;
  BITCODE_BL num_label_rotations;
  Dwg_AECCDbPointsNode_label_rotations *label_rotations;
  BITCODE_BL num_leader_attachment_options;
  Dwg_AECCDbPointsNode_leader_attachment_options *leader_attachment_options;
} Dwg_AECCDbPointsNode;

/* AeccDbPressureNetworkBandLabeling, AECC_PPRESSURENETWORKBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbPressureNetworkBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbPressureNetworkBandLabeling;

/* AECCPartSize (AeccPressurePipes.tx) */
typedef struct _dwg_AECCPartSize
{
  BITCODE_T unknown_18;
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_H style;
  BITCODE_H render_material;
  Dwg_AECImpArray array_40;
} Dwg_AECCPartSize;

typedef struct _dwg_AECCPartGroup_part_sizes
{
  Dwg_AECCPartSize part_size;
} Dwg_AECCPartGroup_part_sizes;

/* AECCPartGroup (AeccPressurePipes.tx) */
typedef struct _dwg_AECCPartGroup
{
  BITCODE_BL id;
  BITCODE_BL num_part_sizes;
  Dwg_AECCPartGroup_part_sizes *part_sizes;
} Dwg_AECCPartGroup;

/* AECCNetworkPartDataFieldData (AeccNetwork.tx) */
typedef struct _dwg_AECCNetworkPartDataFieldData
{
  BITCODE_T id;
  BITCODE_T description;
  BITCODE_T context;
  BITCODE_BS unknown_30;
  BITCODE_BS unknown_32;
  BITCODE_T units;
  BITCODE_B unknown_40;
  BITCODE_BS unknown_42;
  BITCODE_BS value_type;
  BITCODE_BD double_value;
  BITCODE_BS int_value;
  BITCODE_B bool_value;
  BITCODE_T string_value;
  BITCODE_BS unknown_e0;
} Dwg_AECCNetworkPartDataFieldData;

/* AECCUnknownGroupData (AeccPressurePipes.tx) */
typedef struct _dwg_AECCUnknownGroupData
{
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  Dwg_AECCNetworkPartDataFieldData data;
  BITCODE_T unknown_28;
} Dwg_AECCUnknownGroupData;

typedef struct _dwg_AECCDbPressurePartList_pipe_materials
{
  Dwg_AECCPartGroup group;
} Dwg_AECCDbPressurePartList_pipe_materials;

typedef struct _dwg_AECCDbPressurePartList_fitting_types
{
  Dwg_AECCPartGroup group;
} Dwg_AECCDbPressurePartList_fitting_types;

typedef struct _dwg_AECCDbPressurePartList_appurtenance_types
{
  Dwg_AECCPartGroup group;
} Dwg_AECCDbPressurePartList_appurtenance_types;

typedef struct _dwg_AECCDbPressurePartList_unknown_190
{
  Dwg_AECCUnknownGroupData data;
} Dwg_AECCDbPressurePartList_unknown_190;

/* AeccDbPressurePartList, AECC_PRESSURE_PART_LIST (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePartList
{
  Dwg_AECCDbStyle base;
  BITCODE_T unknown_140;
  BITCODE_BL num_pipe_materials;
  Dwg_AECCDbPressurePartList_pipe_materials *pipe_materials;
  BITCODE_BL num_fitting_types;
  Dwg_AECCDbPressurePartList_fitting_types *fitting_types;
  BITCODE_BL num_appurtenance_types;
  Dwg_AECCDbPressurePartList_appurtenance_types *appurtenance_types;
  BITCODE_BL num_unknown_190;
  Dwg_AECCDbPressurePartList_unknown_190 *unknown_190;
} Dwg_AECCDbPressurePartList;

/* AeccDbPressurePartSectionLabel, AECC_PRESSURE_PART_SECTION_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePartSectionLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbPressurePartSectionLabel;

/* AeccDbPressurePartTable, AECC_PRESSURE_PART_TABLE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePartTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbPressurePartTable;

/* AeccDbPressurePipe, AECC_PRESSUREPIPE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePipe
{
  Dwg_AECCDbPressurePart base;
} Dwg_AECCDbPressurePipe;

/* AeccDbPressurePipeLabel, AECC_PRESSUREPIPE_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePipeLabel
{
  Dwg_AECCDbPressurePartLabel base;
} Dwg_AECCDbPressurePipeLabel;

/* AeccDbPressurePipeNetwork, AECC_PRESSUREPIPES_NETWORK (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePipeNetwork
{
  Dwg_AECCDbNetworkBase base;
} Dwg_AECCDbPressurePipeNetwork;

/* AeccDbPressurePipeProfileLabel, AECC_PRESSURE_PIPE_PROFILE_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePipeProfileLabel
{
  Dwg_AECCDbPressurePipeProfileLabelBase base;
} Dwg_AECCDbPressurePipeProfileLabel;

/* AeccDbPressurePipeSectionLabel, AECC_PRESSURE_PIPE_SECTION_LABEL (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePipeSectionLabel
{
  Dwg_AECCDbPressurePartSectionLabel base;
} Dwg_AECCDbPressurePipeSectionLabel;

/* AeccDbPressurePipeStyle, AECC_PRESSURE_PIPE_STYLE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbPressurePipeStyle
{
  Dwg_AECCDbPipeStyleBase base;
} Dwg_AECCDbPressurePipeStyle;

/* AeccDbProfileProjection, AECC_PROFILE_PROJECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileProjection
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbProfileProjection;

/* AeccDbProfileCrossing, AECC_PROFILE_CROSSING (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileCrossing
{
  Dwg_AECCDbProfileProjection base;
} Dwg_AECCDbProfileCrossing;

/* AeccDbProfileCrossingLabel, AECC_PROFILE_CROSSING_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileCrossingLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbProfileCrossingLabel;

/* AECCLand100, AECC_PROFILEDATABAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileDataBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbProfileDataBandLabeling;

/* AeccDbProfileProjectionLabel, AECC_PROFILEPROJECTION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileProjectionLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbProfileProjectionLabel;

/* AeccDbProfileSectionEntityStyle, AECC_PROFILESECTIONENTITY_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileSectionEntityStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbProfileSectionEntityStyle;

/* AeccDbProfileViewDepthLabel, AECC_PROFILE_VIEW_DEPTH_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbProfileViewDepthLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbProfileViewDepthLabel;

/* AeccDbQuantityTakeoffAggregateTable, AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbQuantityTakeoffAggregateTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbQuantityTakeoffAggregateTable;

typedef struct _dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs_defs
{
  BITCODE_T name;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
} Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs_defs;

/* AECCDbQuantityTakeoffCriteria_MaterialDefs (AecBase.tx) */
typedef struct _dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs
{
  BITCODE_BL num_defs;
  Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs_defs *defs;
} Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs;

typedef struct _dwg_AECCDbQuantityTakeoffCriteria_sub_criterias
{
  BITCODE_T name;
  Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs surfaces;
} Dwg_AECCDbQuantityTakeoffCriteria_sub_criterias;

typedef struct _dwg_AECCDbQuantityTakeoffCriteria_materials
{
  BITCODE_T name;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BL num_sub_criterias;
  Dwg_AECCDbQuantityTakeoffCriteria_sub_criterias *sub_criterias;
  Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs surfaces;
  Dwg_AECCDbQuantityTakeoffCriteria_MaterialDefs shapes;
  BITCODE_H unknown_70;
} Dwg_AECCDbQuantityTakeoffCriteria_materials;

/* AeccDbQuantityTakeoffCriteria, AECC_QUANTITY_TAKEOFF_CRITERIA (AeccRoadway.tx) */
typedef struct _dwg_AECCDbQuantityTakeoffCriteria
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_materials;
  Dwg_AECCDbQuantityTakeoffCriteria_materials *materials;
} Dwg_AECCDbQuantityTakeoffCriteria;

/* AECCQueryLine (AeccvBase.tx) */
typedef struct _dwg_AECCQueryLine
{
  BITCODE_BL property_id;
  BITCODE_B is_left_parenthesis;
  BITCODE_B is_right_parenthesis;
  BITCODE_RC operator_;
  BITCODE_RC set_operator;
  BITCODE_T value;
} Dwg_AECCQueryLine;

typedef struct _dwg_AECCDbQueryStatement_lines_r1
{
  Dwg_AECCQueryLine line;
} Dwg_AECCDbQueryStatement_lines_r1;

typedef struct _dwg_AECCDbQueryStatement_lines
{
  Dwg_AECCQueryLine line;
} Dwg_AECCDbQueryStatement_lines;

/* AeccDbQueryStatement, AECC_QUERY_STATEMENT (AeccvBase.tx) */
typedef struct _dwg_AECCDbQueryStatement
{
  Dwg_AECCDbTreeNode base;
  BITCODE_B modify_query;
  BITCODE_B case_sensitive;
  BITCODE_RC num_lines_rc;
  Dwg_AECCDbQueryStatement_lines_r1 *lines_r1;
  BITCODE_BL num_lines;
  Dwg_AECCDbQueryStatement_lines *lines;
} Dwg_AECCDbQueryStatement;

typedef struct _dwg_AECCDbReferencedItemHost_unknown_40
{
  BITCODE_H key;
  BITCODE_H value;
} Dwg_AECCDbReferencedItemHost_unknown_40;

typedef struct _dwg_AECCDbReferencedItemHost_unknown_30
{
  BITCODE_H key;
  BITCODE_H item;
} Dwg_AECCDbReferencedItemHost_unknown_30;

/* AeccDbReferencedItemHost, AECC_REFERENCED_ITEM_HOST (AeccvBase.dbx) */
typedef struct _dwg_AECCDbReferencedItemHost
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_unknown_40;
  Dwg_AECCDbReferencedItemHost_unknown_40 *unknown_40;
  BITCODE_BL num_unknown_30;
  Dwg_AECCDbReferencedItemHost_unknown_30 *unknown_30;
  BITCODE_BL num_unknown_20;
  BITCODE_T *unknown_20;
  BITCODE_BS unknown_18;
} Dwg_AECCDbReferencedItemHost;

typedef struct _dwg_AECCDbReferencedStyleCache_styles
{
  BITCODE_H key;
  BITCODE_H style;
} Dwg_AECCDbReferencedStyleCache_styles;

/* AeccDbReferencedStyleCache, AECC_REFERENCED_STYLE_CACHE (AeccvBase.dbx) */
typedef struct _dwg_AECCDbReferencedStyleCache
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_styles;
  Dwg_AECCDbReferencedStyleCache_styles *styles;
} Dwg_AECCDbReferencedStyleCache;

/* AeccDbReferencedStyleInfoHost, AECC_REFERENCED_STYLE_INFO_HOST (AeccvBase.dbx) */
typedef struct _dwg_AECCDbReferencedStyleInfoHost
{
  BITCODE_BS c3d_version;
  BITCODE_H unknown_18;
  BITCODE_H unknown_20;
} Dwg_AECCDbReferencedStyleInfoHost;

typedef struct _dwg_AECCDbReferencedStyleInfoIndex_items
{
  BITCODE_H key;
  BITCODE_H value;
} Dwg_AECCDbReferencedStyleInfoIndex_items;

/* AeccDbReferencedStyleInfoIndex, AECC_REFERENCED_STYLE_INFO_INDEX (AeccvBase.dbx) */
typedef struct _dwg_AECCDbReferencedStyleInfoIndex
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_items;
  Dwg_AECCDbReferencedStyleInfoIndex_items *items;
} Dwg_AECCDbReferencedStyleInfoIndex;

/* AeccDbReferencedTemplateHost, AECC_REFERENCED_TEMPLATE_HOST (AeccvBase.dbx) */
typedef struct _dwg_AECCDbReferencedTemplateHost
{
  BITCODE_BS c3d_version;
  BITCODE_H unknown_18;
  BITCODE_BL num_unknown_20;
  BITCODE_H *unknown_20;
} Dwg_AECCDbReferencedTemplateHost;

/* AeccDbReferencedTemplateRecordList, AECC_REFERENCED_TEMPLATE_RECORD_LIST (AeccvBase.dbx) */
typedef struct _dwg_AECCDbReferencedTemplateRecordList
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_records;
  BITCODE_H *records;
} Dwg_AECCDbReferencedTemplateRecordList;

/* AeccDbRegionPersistentReactor, AECC_REGION_PERSISTENT_REACTOR (AeccLand.tx) */
typedef struct _dwg_AECCDbRegionPersistentReactor
{
  Dwg_AECCDbObject base;
} Dwg_AECCDbRegionPersistentReactor;

/* AeccDbRoadwayLinkStyle, AECC_ROADWAYLINK_STYLE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbRoadwayLinkStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbRoadwayLinkStyle;

/* AeccDbRoadwayMarkerStyle, AECC_ROADWAYMARKER_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbRoadwayMarkerStyle
{
  Dwg_AECCDbMarkerStyle base;
} Dwg_AECCDbRoadwayMarkerStyle;

/* AeccDbRoadwayShapeStyle, AECC_ROADWAYSHAPE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbRoadwayShapeStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbRoadwayShapeStyle;

/* AeccDbRoadwayState, AECC_ROADWAYSTATE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbRoadwayState
{
  Dwg_AECCDbRuntimeState base;
} Dwg_AECCDbRoadwayState;

/* AECCDbRoadwayStyleSet_Traits (AecBase.tx) */
typedef struct _dwg_AECCDbRoadwayStyleSet_Traits
{
  BITCODE_BL unknown_18;
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_H style;
  BITCODE_H label_style;
  BITCODE_H feature_line_style;
  BITCODE_BL unknown_48;
  BITCODE_H area_fill_style;
  BITCODE_H render_material;
  BITCODE_BL num_unknown_60;
  BITCODE_T *unknown_60;
  BITCODE_T unknown_78;
} Dwg_AECCDbRoadwayStyleSet_Traits;

typedef struct _dwg_AECCDbRoadwayStyleSet_CustomStyles_styles
{
  BITCODE_T name;
  Dwg_AECCDbRoadwayStyleSet_Traits traits;
} Dwg_AECCDbRoadwayStyleSet_CustomStyles_styles;

/* AECCDbRoadwayStyleSet_CustomStyles (AecBase.tx) */
typedef struct _dwg_AECCDbRoadwayStyleSet_CustomStyles
{
  BITCODE_BL num_styles;
  Dwg_AECCDbRoadwayStyleSet_CustomStyles_styles *styles;
} Dwg_AECCDbRoadwayStyleSet_CustomStyles;

/* AeccDbRoadwayStyleSet, AECC_ROADWAY_STYLE_SET (AeccRoadway.tx) */
typedef struct _dwg_AECCDbRoadwayStyleSet
{
  Dwg_AECCDbStyle base;
  Dwg_AECCDbRoadwayStyleSet_Traits unknown_160;
  Dwg_AECCDbRoadwayStyleSet_Traits unknown_158;
  Dwg_AECCDbRoadwayStyleSet_Traits unknown_168;
  Dwg_AECCDbRoadwayStyleSet_Traits unknown_148;
  Dwg_AECCDbRoadwayStyleSet_Traits unknown_140;
  Dwg_AECCDbRoadwayStyleSet_Traits unknown_150;
  Dwg_AECCDbRoadwayStyleSet_CustomStyles custom_point_code;
  Dwg_AECCDbRoadwayStyleSet_CustomStyles custom_link_code;
  Dwg_AECCDbRoadwayStyleSet_CustomStyles custom_shape_code;
} Dwg_AECCDbRoadwayStyleSet;

/* AeccDbSettingsNode, AECC_SETTINGS_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbSettingsNode
{
  Dwg_AECCDbTreeNode base;
  BITCODE_T unknown_b8;
} Dwg_AECCDbSettingsNode;

/* AeccDbRootSettingsNode, AECC_ROOT_SETTINGS_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbRootSettingsNode
{
  Dwg_AECCDbSettingsNode base;
} Dwg_AECCDbRootSettingsNode;

/* AeccDbSampleLine, AECC_SAMPLE_LINE (AeccLand.tx) */
typedef struct _dwg_AECCDbSampleLine
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbSampleLine;

/* AeccDbSampleLineGroup, AECC_SAMPLE_LINE_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSampleLineGroup
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbSampleLineGroup;

/* AeccDbSampleLineGroupStyle, AECC_SAMPLE_LINE_GROUP_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbSampleLineGroupStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbSampleLineGroupStyle;

/* AeccDbSampleLineLabeling, AECC_SAMPLELINE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbSampleLineLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbSampleLineLabeling;

/* AeccDbSampleLineStyle, AECC_SAMPLE_LINE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbSampleLineStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbSampleLineStyle;

typedef struct _dwg_AECCDbScheduleTableStyle_data
{
  BITCODE_BL data_type;
  Dwg_AECCUnicodeContainer text;
} Dwg_AECCDbScheduleTableStyle_data;

typedef struct _dwg_AECCDbScheduleTableStyle_components
{
  BITCODE_BL unknown_0;
  BITCODE_T unknown_8;
  BITCODE_T unknown_18;
  BITCODE_T unknown_10;
} Dwg_AECCDbScheduleTableStyle_components;

typedef struct _dwg_AECCDbScheduleTableStyle_columns
{
  BITCODE_BL num_data;
  Dwg_AECCDbScheduleTableStyle_data *data;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BD width;
  BITCODE_BL num_components;
  Dwg_AECCDbScheduleTableStyle_components *components;
} Dwg_AECCDbScheduleTableStyle_columns;

/* AeccDbScheduleTableStyle, AECC_TABLE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbScheduleTableStyle
{
  Dwg_AECCDbStyle base;
  BITCODE_BL type;
  BITCODE_BL num_columns;
  Dwg_AECCDbScheduleTableStyle_columns *columns;
  BITCODE_BD data_text_height;
  BITCODE_BD header_text_height;
  BITCODE_BD title_text_height;
  BITCODE_H title_text_style;
  BITCODE_H header_text_style;
  BITCODE_H data_text_style;
  Dwg_AECCUnicodeContainer title;
  BITCODE_BL title_justification;
  BITCODE_BL sorting_column;
  BITCODE_B is_sorting_ascending;
  BITCODE_B is_wrap_text;
  BITCODE_B is_maintain_view_orientation;
  BITCODE_B is_repeat_title_in_split_tables;
  BITCODE_B is_repeat_column_headers_in_split_tables;
  BITCODE_B unknown_1b0;
  BITCODE_B unknown_1b1;
} Dwg_AECCDbScheduleTableStyle;

/* AECCLand100, AECC_SECTIONBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionBandLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbSectionBandLabeling;

/* AeccDbSectionCorridor, AECC_SECTION_CORRIDOR (AeccRoadway.tx) */
typedef struct _dwg_AECCDbSectionCorridor
{
  Dwg_AECCDbSection base;
} Dwg_AECCDbSectionCorridor;

/* AeccDbSectionLabeling, AECC_SECTION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbSectionLabeling;

/* AeccDbSectionCorridorPointLabeling, AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP (AeccRoadway.dbx) */
typedef struct _dwg_AECCDbSectionCorridorPointLabeling
{
  Dwg_AECCDbSectionLabeling base;
} Dwg_AECCDbSectionCorridorPointLabeling;

/* AeccDbSectionCrossingLabel, AECC_SECTION_CROSSING_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionCrossingLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSectionCrossingLabel;

/* AECCLand100, AECC_SECTIONDATABAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionDataBandLabeling
{
  Dwg_AECCDbSectionBandLabeling base;
} Dwg_AECCDbSectionDataBandLabeling;

/* AeccDbSectionGradeBreakLabeling, AECC_SECTION_GRADEBREAK_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionGradeBreakLabeling
{
  Dwg_AECCDbSectionLabeling base;
} Dwg_AECCDbSectionGradeBreakLabeling;

/* AeccDbSectionLabelsDlgTemplate, AECC_SECTION_LABEL_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionLabelsDlgTemplate
{
  Dwg_AECCDbAlignStnLabelsDlgTemplate base;
} Dwg_AECCDbSectionLabelsDlgTemplate;

/* AeccDbSectionOffsetLabeling, AECC_SECTION_OFFSET_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionOffsetLabeling
{
  Dwg_AECCDbSectionLabeling base;
} Dwg_AECCDbSectionOffsetLabeling;

/* AeccDbSectionMinorOffsetLabeling, AECC_SECTION_MINOR_OFFSET_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionMinorOffsetLabeling
{
  Dwg_AECCDbSectionOffsetLabeling base;
} Dwg_AECCDbSectionMinorOffsetLabeling;

/* AeccDbSectionPipeNetwork, AECC_SECTION_PIPE_NETWORK (AeccNetwork.tx) */
typedef struct _dwg_AECCDbSectionPipeNetwork
{
  Dwg_AECCDbSection base;
} Dwg_AECCDbSectionPipeNetwork;

/* AeccDbSectionPressurePipeNetwork, AECC_SECTION_PRESSUREPIPE_NETWORK (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbSectionPressurePipeNetwork
{
  Dwg_AECCDbSection base;
} Dwg_AECCDbSectionPressurePipeNetwork;

/* AeccDbSectionProjection, AECC_SECTION_PROJECTION (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionProjection
{
  Dwg_AECCDbSection base;
} Dwg_AECCDbSectionProjection;

/* AeccDbSectionProjectionLabel, AECC_SECTION_PROJECTION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionProjectionLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSectionProjectionLabel;

/* AECCLand100, AECC_SECTIONSEGMENTBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionSegmentBandLabeling
{
  Dwg_AECCDbSectionBandLabeling base;
} Dwg_AECCDbSectionSegmentBandLabeling;

/* AeccDbSectionSegmentLabeling, AECC_SECTION_SEGMENT_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionSegmentLabeling
{
  Dwg_AECCDbSectionLabeling base;
} Dwg_AECCDbSectionSegmentLabeling;

/* AeccDbSectionStyle, AECC_SECTION_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbSectionStyle;

/* AeccDbSectionViewDepthLabel, AECC_SECTION_VIEW_DEPTH_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionViewDepthLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSectionViewDepthLabel;

/* AeccDbSectionViewQuantityTakeoffTable, AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionViewQuantityTakeoffTable
{
  Dwg_AECCDbScheduleTable base;
} Dwg_AECCDbSectionViewQuantityTakeoffTable;

/* AECCLand100, AECC_SECTIONALDTABAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSectionalDataBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbSectionalDataBandLabeling;

/* AeccDbSheet, AECC_SHEET (AeccLand.tx) */
typedef struct _dwg_AECCDbSheet
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbSheet;

/* AeccDbSheetStyle, AECC_SHEET_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbSheetStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbSheetStyle;

/* AECCSlopePatternComponent (AeccLand.tx) */
typedef struct _dwg_AECCSlopePatternComponent
{
  BITCODE_BS line_lenght_type;
  BITCODE_BD lenght;
  BITCODE_BD percent_of_lenght;
  BITCODE_BD maximum_lenght;
  BITCODE_BD grade1;
  BITCODE_BD percent_of_length1;
  BITCODE_BD grade2;
  BITCODE_BD percent_of_length2;
  BITCODE_CMC color;
  BITCODE_H line_type;
  BITCODE_BL line_weight;
  BITCODE_BS offset_type;
  BITCODE_BD offset_distance;
  BITCODE_BD offset_percent_of_lenght;
  BITCODE_BD offset_minimum_distance;
  BITCODE_BD offset_maximum_distance;
  BITCODE_BS pattern_start;
  BITCODE_BD radial_offset_angle;
  BITCODE_B unknown_b8;
  BITCODE_BS offset_number_of_lines;
  BITCODE_BS symbol_type;
  BITCODE_H symbol_block_id;
  BITCODE_BS unknown_c8;
  BITCODE_BS symbol_lenght_type;
  BITCODE_BD symbol_lenght;
  BITCODE_BD symbol_percent_of_lenght;
  BITCODE_BD symbol_width_ratio;
  BITCODE_BS symbol_number_of_lines;
  BITCODE_CMC symbol_color;
  BITCODE_H symbol_line_type;
  BITCODE_BL symbol_line_weight;
} Dwg_AECCSlopePatternComponent;

typedef struct _dwg_AECCDbSlopePatternStyle_pattern_components
{
  Dwg_AECCSlopePatternComponent component;
} Dwg_AECCDbSlopePatternStyle_pattern_components;

/* AeccDbSlopePatternStyle, AECC_SLOPE_PATTERN_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbSlopePatternStyle
{
  Dwg_AECCDbStyle base;
  BITCODE_BL num_components;
  Dwg_AECCDbSlopePatternStyle_pattern_components *pattern_components;
} Dwg_AECCDbSlopePatternStyle;

/* AeccDbSpanningPipeLabel, AECC_SPANNING_PIPE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbSpanningPipeLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSpanningPipeLabel;

/* AeccDbSpanningPipeProfileLabel, AECC_SPANNING_PIPE_PROFILE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbSpanningPipeProfileLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSpanningPipeProfileLabel;

/* AeccDbSpeedBandLabeling, AECC_SPEED_BAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSpeedBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbSpeedBandLabeling;

/* AeccDbStaElevLabel, AECC_STATION_ELEVATION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbStaElevLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbStaElevLabel;

/* AeccDbStaOffsetLabel, AECC_STATION_OFFSET_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbStaOffsetLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbStaOffsetLabel;

/* AeccDbStationFormatStyle, AECC_STATION_FORMAT_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbStationFormatStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbStationFormatStyle;

/* AeccDbStructure, AECC_STRUCTURE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbStructure
{
  Dwg_AECCDbNetworkPart base;
} Dwg_AECCDbStructure;

/* AeccDbStructureLabel, AECC_STRUCTURE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbStructureLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbStructureLabel;

/* AeccDbStructureProfileLabel, AECC_STRUCTURE_PROFILE_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbStructureProfileLabel
{
  Dwg_AECCDbPartProfileLabel base;
} Dwg_AECCDbStructureProfileLabel;

/* AeccDbStructureRules, AECC_STRUCTURE_RULES (AeccNetwork.tx) */
typedef struct _dwg_AECCDbStructureRules
{
  Dwg_AECCDbNetworkPartRules base;
} Dwg_AECCDbStructureRules;

/* AeccDbStructureSectionLabel, AECC_STRUCTURE_SECTION_LABEL (AeccNetwork.tx) */
typedef struct _dwg_AECCDbStructureSectionLabel
{
  Dwg_AECCDbPartSectionLabel base;
} Dwg_AECCDbStructureSectionLabel;

/* AeccDbStructureStyle, AECC_STUCTURE_STYLE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbStructureStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbStructureStyle;

/* AeccDbSubAssemblyStyle, AECC_SUBASSEMBLY_STYLE (AeccRoadway.tx) */
typedef struct _dwg_AECCDbSubAssemblyStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbSubAssemblyStyle;

/* AeccDbSubassembly, AECC_SUBASSEMBLY (AeccRoadway.tx) */
typedef struct _dwg_AECCDbSubassembly
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbSubassembly;

/* AECCLand100, AECC_SUPERELEVATIONBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbSuperElevationBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbSuperElevationBandLabeling;

/* AeccDbSuperelevationDiagram, AECC_SUPERELEVATION_DIAGRAM_VIEW (AeccLand.tx) */
typedef struct _dwg_AECCDbSuperelevationDiagram
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbSuperelevationDiagram;

/* AeccDbSurface, AECC_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbSurface
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbSurface;

/* AeccDbSurfaceContourLabeling, AECC_SURFACE_CONTOUR_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbSurfaceContourLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbSurfaceContourLabeling;

/* AeccDbSurfaceElevLabel, AECC_SURFACE_ELEVATION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbSurfaceElevLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSurfaceElevLabel;

/* AeccDbSurfaceGrid, AECC_GRID_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbSurfaceGrid
{
  Dwg_AECCDbSurface base;
} Dwg_AECCDbSurfaceGrid;

/* AeccDbSurfaceSlopeLabel, AECC_SURFACE_SLOPE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbSurfaceSlopeLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSurfaceSlopeLabel;

typedef struct _dwg_AECCDbSurfaceStyle_contour_traits
{
  BITCODE_CMC unknown_0;
  BITCODE_H unknown_20;
  BITCODE_H unknown_28;
  BITCODE_CMC unknown_30;
  BITCODE_CMC unknown_50;
  BITCODE_BS unknown_70;
  BITCODE_BS unknown_74;
} Dwg_AECCDbSurfaceStyle_contour_traits;

/* AeccDbSurfaceStyle, AECC_SURFACE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbSurfaceStyle
{
  Dwg_AECCDbStyle base;
  BITCODE_RC num_contour_traits;
  Dwg_AECCDbSurfaceStyle_contour_traits *contour_traits;
} Dwg_AECCDbSurfaceStyle;

/* AeccDbSurfaceTin, AECC_TIN_SURFACE (AeccLand.tx) */
typedef struct _dwg_AECCDbSurfaceTin
{
  Dwg_AECCDbSurface base;
} Dwg_AECCDbSurfaceTin;

/* AeccDbSvFigure, AECC_SVFIGURE (AeccSurvey.tx) */
typedef struct _dwg_AECCDbSvFigure
{
  Dwg_AECCDbFeatureLine base;
} Dwg_AECCDbSvFigure;

/* AeccDbSvFigureLabel, AECC_SURVERY_FIGURE_LABEL (AeccSurvey.tx) */
typedef struct _dwg_AECCDbSvFigureLabel
{
  Dwg_AECCDbFeatureLabel base;
} Dwg_AECCDbSvFigureLabel;

/* AeccDbSvFigureSegmentLabel, AECC_SVFIGURE_SEGMENT_LABEL (AeccSurvey.tx) */
typedef struct _dwg_AECCDbSvFigureSegmentLabel
{
  Dwg_AECCDbGeneralLabel base;
} Dwg_AECCDbSvFigureSegmentLabel;

/* AeccDbSvFigureStyle, AECC_SVFIGURE_STYLE (AeccSurvey.tx) */
typedef struct _dwg_AECCDbSvFigureStyle
{
  Dwg_AECCDbFeatureLineStyle base;
} Dwg_AECCDbSvFigureStyle;

/* AeccDbSvNetwork, AECC_SVNETWORK (AeccSurvey.tx) */
typedef struct _dwg_AECCDbSvNetwork
{
  Dwg_AECCDbEntity base;
} Dwg_AECCDbSvNetwork;

/* AeccDbSvNetworkStyle, AECC_SVNETWORK_STYLE (AeccSurvey.tx) */
typedef struct _dwg_AECCDbSvNetworkStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbSvNetworkStyle;

typedef struct _dwg_AECCDbTagManager_tags_108
{
  BITCODE_H object;
  BITCODE_BL first;
  BITCODE_BL second;
} Dwg_AECCDbTagManager_tags_108;

typedef struct _dwg_AECCDbTagManager_tags_138
{
  BITCODE_H object;
  BITCODE_BL first;
  BITCODE_BL second;
} Dwg_AECCDbTagManager_tags_138;

typedef struct _dwg_AECCDbTagManager_tags_168
{
  BITCODE_H object;
  BITCODE_BL first;
  BITCODE_BL second;
} Dwg_AECCDbTagManager_tags_168;

/* AeccDbTagManager, AECC_TAG_MANAGER (AeccLand.tx) */
typedef struct _dwg_AECCDbTagManager
{
  Dwg_AECCDbXTreeNode base;
  BITCODE_BL unknown_d8;
  BITCODE_BL unknown_dc;
  BITCODE_BL unknown_e0;
  BITCODE_BL unknown_e4;
  BITCODE_BL unknown_e8;
  BITCODE_BL unknown_ec;
  BITCODE_BL unknown_f0;
  BITCODE_BL unknown_f4;
  BITCODE_BL unknown_f8;
  BITCODE_BL unknown_fc;
  BITCODE_BL unknown_100;
  BITCODE_BL unknown_104;
  BITCODE_BL num_tags_108;
  Dwg_AECCDbTagManager_tags_108 *tags_108;
  BITCODE_BL num_tags_138;
  Dwg_AECCDbTagManager_tags_138 *tags_138;
  BITCODE_BL num_tags_168;
  Dwg_AECCDbTagManager_tags_168 *tags_168;
} Dwg_AECCDbTagManager;

/* AeccDbTreeNodeCloneHelper, AECC_TREE_NODE_CLONE_HELPER (AeccvBase.tx) */
typedef struct _dwg_AECCDbTreeNodeCloneHelper
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_nodes;
  BITCODE_H *nodes;
} Dwg_AECCDbTreeNodeCloneHelper;

typedef struct _dwg_AECCDbTrueSectionPipeNetwork_parts
{
  BITCODE_BL id;
  BITCODE_BL num_unknown_8;
  BITCODE_H *unknown_8;
  BITCODE_BL num_unknown_20;
  BITCODE_H *unknown_20;
} Dwg_AECCDbTrueSectionPipeNetwork_parts;

typedef struct _dwg_AECCDbTrueSectionPipeNetwork_items
{
  BITCODE_H key;
  BITCODE_BL num_parts;
  Dwg_AECCDbTrueSectionPipeNetwork_parts *parts;
} Dwg_AECCDbTrueSectionPipeNetwork_items;

/* AeccDbTrueSectionPipeNetwork, AECC_NETWORK_TRUESECTION (AeccNetwork.dbx) */
typedef struct _dwg_AECCDbTrueSectionPipeNetwork
{
  BITCODE_BS c3d_version;
  BITCODE_H unknown_28;
  BITCODE_BL num_items;
  Dwg_AECCDbTrueSectionPipeNetwork_items *items;
} Dwg_AECCDbTrueSectionPipeNetwork;

typedef struct _dwg_AECCDbUsedPropertySetPathHost_mappings
{
  BITCODE_T path;
  BITCODE_BL unknown_8;
} Dwg_AECCDbUsedPropertySetPathHost_mappings;

/* AeccDbUsedPropertySetPathHost, AECC_USED_PROPERTYSET_PATH_HOST (AeccLand.tx) */
typedef struct _dwg_AECCDbUsedPropertySetPathHost
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_mappings;
  Dwg_AECCDbUsedPropertySetPathHost_mappings *mappings;
} Dwg_AECCDbUsedPropertySetPathHost;

/* AeccDbUserDefinedAttribute, AECC_USER_DEFINED_ATTRIBUTE (AeccvBase.tx) */
typedef struct _dwg_AECCDbUserDefinedAttribute
{
  Dwg_AECCDbTreeNode base;
  Dwg_AECCVariant default_value;
  BITCODE_BL guid_name_id;
  BITCODE_T guid_name;
  BITCODE_T type_name;
  BITCODE_B has_type_name; /* type_name is not empty */
  BITCODE_B type_name_is_AeccAttributeTypeInfoExpression; /* type_name is "AeccAttributeTypeInfoExpression" */
  BITCODE_T expression;
  BITCODE_B use_default_value;
  BITCODE_B has_bounds;
  Dwg_AECCVariant lower_bound;
  Dwg_AECCVariant upper_bound;
  BITCODE_BL num_enum_values;
  BITCODE_T *enum_values;
  BITCODE_H attribute_node;
  BITCODE_B unknown_140;
  BITCODE_T display_name;
  BITCODE_T attribute_description;
  Dwg_AECCSmartString udp_classification_name;
  BITCODE_BL unknown_160;
} Dwg_AECCDbUserDefinedAttribute;

/* AeccDbUserDefinedAttributeClassification, AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION (AeccvBase.tx) */
typedef struct _dwg_AECCDbUserDefinedAttributeClassification
{
  Dwg_AECCDbTreeNode base;
} Dwg_AECCDbUserDefinedAttributeClassification;

/* AECCVAHighLowPointArcImp (AecBase.tx) */
typedef struct _dwg_AECCVAHighLowPointArcImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_BL is_crest;
  BITCODE_2RD unknown_58;
  BITCODE_BD unknown_68;
  BITCODE_BD unknown_70;
} Dwg_AECCVAHighLowPointArcImp;

/* AECCVAHighLowPointArc (AeccLand.tx) */
typedef struct _dwg_AECCVAHighLowPointArc
{
  Dwg_AECCVAHighLowPointArcImp imp;
} Dwg_AECCVAHighLowPointArc;

typedef struct _dwg_AECCDbVAlignFixedArcHLPtInfos_entities
{
  Dwg_AECCVAHighLowPointArc entity;
} Dwg_AECCDbVAlignFixedArcHLPtInfos_entities;

/* AeccDbVAlignFixedArcHLPtInfos, AECC_DB_FIXED_ARC_HLPT (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignFixedArcHLPtInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_entities;
  Dwg_AECCDbVAlignFixedArcHLPtInfos_entities *entities;
} Dwg_AECCDbVAlignFixedArcHLPtInfos;

/* AECCVAHighLowPointParabolaImp (AecBase.tx) */
typedef struct _dwg_AECCVAHighLowPointParabolaImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_BL is_crest;
  BITCODE_BL unknown_58;
  BITCODE_2RD unknown_60;
  BITCODE_BD unknown_70;
  BITCODE_BD unknown_78;
} Dwg_AECCVAHighLowPointParabolaImp;

/* AECCVAHighLowPointParabola (AeccLand.tx) */
typedef struct _dwg_AECCVAHighLowPointParabola
{
  Dwg_AECCVAHighLowPointParabolaImp imp;
} Dwg_AECCVAHighLowPointParabola;

typedef struct _dwg_AECCDbVAlignFixedParabolaHLPtInfos_entities
{
  Dwg_AECCVAHighLowPointParabola entity;
} Dwg_AECCDbVAlignFixedParabolaHLPtInfos_entities;

/* AeccDbVAlignFixedParabolaHLPtInfos, AECC_DB_FIXED_PARABOLA_HLPT (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignFixedParabolaHLPtInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_entities;
  Dwg_AECCDbVAlignFixedParabolaHLPtInfos_entities *entities;
} Dwg_AECCDbVAlignFixedParabolaHLPtInfos;

typedef struct _dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos_infos
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
} Dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos_infos;

/* AeccDbVAlignFixedParabolaHLPtPatsPeakInfos, AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_infos;
  Dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos_infos *infos;
} Dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos;

/* AeccDbVAlignFloatTangentGradeLenInfos, AECC_DB_FLOAT_TANGENT_GRADELEN (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignFloatTangentGradeLenInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_unknown_20;
  BITCODE_BL *unknown_20;
} Dwg_AECCDbVAlignFloatTangentGradeLenInfos;

typedef struct _dwg_AECCDbVAlignFreeCircleInfos_entities
{
  BITCODE_BL id;
  BITCODE_BL prev_id;
  BITCODE_BL next_id;
  BITCODE_BL type;
  BITCODE_2RD point;
  BITCODE_BD value;
} Dwg_AECCDbVAlignFreeCircleInfos_entities;

/* AeccDbVAlignFreeCircleInfos, AECC_ENTITYCIRCLEINFOS (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignFreeCircleInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_entities;
  Dwg_AECCDbVAlignFreeCircleInfos_entities *entities;
} Dwg_AECCDbVAlignFreeCircleInfos;

typedef struct _dwg_AECCDbVAlignFreeCurveConstraintLockInfos_infos
{
  BITCODE_BL unknown_0;
  BITCODE_B unknown_4;
} Dwg_AECCDbVAlignFreeCurveConstraintLockInfos_infos;

/* AeccDbVAlignFreeCurveConstraintLockInfos, AECC_FCCL_INFOS (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignFreeCurveConstraintLockInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_infos;
  Dwg_AECCDbVAlignFreeCurveConstraintLockInfos_infos *infos;
} Dwg_AECCDbVAlignFreeCurveConstraintLockInfos;

typedef struct _dwg_AECCDbVAlignFreeParabolaPassPtInfos_entities
{
  BITCODE_BL id;
  BITCODE_BL prev_id;
  BITCODE_BL next_id;
  BITCODE_3BD pass_point;
} Dwg_AECCDbVAlignFreeParabolaPassPtInfos_entities;

/* AeccDbVAlignFreeParabolaPassPtInfos, AECC_ENTITYEXTENDPARAM (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignFreeParabolaPassPtInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_entities;
  Dwg_AECCDbVAlignFreeParabolaPassPtInfos_entities *entities;
} Dwg_AECCDbVAlignFreeParabolaPassPtInfos;

/* AeccDbVAlignNotificationInfos, AECC_NOTIFICATIONINFOS (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignNotificationInfos
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_entity_ids;
  BITCODE_BL *entity_ids;
  BITCODE_B unknown_38;
  BITCODE_B unknown_39;
  BITCODE_B unknown_3a;
} Dwg_AECCDbVAlignNotificationInfos;

/* AeccDbVAlignStnLabelsDlgTemplate, AECC_PROFILE_LABEL_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignStnLabelsDlgTemplate
{
  Dwg_AECCDbAlignStnLabelsDlgTemplate base;
} Dwg_AECCDbVAlignStnLabelsDlgTemplate;

/* AeccDbVAlignment, AECC_PROFILE (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignment
{
  Dwg_AECCDbFeature base;
} Dwg_AECCDbVAlignment;

/* AeccDbVAlignmentLabeling, AECC_VALIGNMENT_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbVAlignmentLabeling;

/* AeccDbVAlignmentCrestCurveLabeling, AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentCrestCurveLabeling
{
  Dwg_AECCDbVAlignmentLabeling base;
} Dwg_AECCDbVAlignmentCrestCurveLabeling;

/* AeccDbVAlignmentDesignCheckSet, AECC_PROFILE_DESIGN_CHECK_SET (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentDesignCheckSet
{
  Dwg_AECCDbAlignmentDesignCheckSet base;
} Dwg_AECCDbVAlignmentDesignCheckSet;

/* AeccDbVAlignmentHAGeomPointLabeling, AECC_VALIGNMENT_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentHAGeomPointLabeling
{
  Dwg_AECCDbVAlignmentLabeling base;
} Dwg_AECCDbVAlignmentHAGeomPointLabeling;

/* AeccDbVAlignmentLineLabeling, AECC_VALIGNMENT_LINE_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentLineLabeling
{
  Dwg_AECCDbVAlignmentLabeling base;
} Dwg_AECCDbVAlignmentLineLabeling;

/* AeccDbVAlignmentStationLabeling, AECC_VALIGNMENT_STATION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentStationLabeling
{
  Dwg_AECCDbVAlignmentLabeling base;
} Dwg_AECCDbVAlignmentStationLabeling;

/* AeccDbVAlignmentMinorStationLabeling, AECC_VALIGNMENT_MINOR_STATION_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentMinorStationLabeling
{
  Dwg_AECCDbVAlignmentStationLabeling base;
} Dwg_AECCDbVAlignmentMinorStationLabeling;

/* AeccDbVAlignmentPVILabeling, AECC_VALIGNMENT_PVI_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentPVILabeling
{
  Dwg_AECCDbVAlignmentLabeling base;
} Dwg_AECCDbVAlignmentPVILabeling;

/* AeccDbVAlignmentSagCurveLabeling, AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentSagCurveLabeling
{
  Dwg_AECCDbVAlignmentLabeling base;
} Dwg_AECCDbVAlignmentSagCurveLabeling;

/* AeccDbVAlignmentStyle, AECC_PROFILE_STYLE (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbVAlignmentStyle;

/* AeccDbVAlignmentStyleExtension, AECC_VALIGNMENT_STYLE_EXTENSION (AeccLand.tx) */
typedef struct _dwg_AECCDbVAlignmentStyleExtension
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbVAlignmentStyleExtension;

/* AECCLand100, AECC_VERTICALGEOMETRYBAND_LABELGROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbVerticalGeometryBandLabeling
{
  Dwg_AECCDbProfileBandLabeling base;
} Dwg_AECCDbVerticalGeometryBandLabeling;

/* AeccDbViewAlignment, AECC_DISP_REP_ALIGNMENT (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignment
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewAlignment;

/* AeccDbViewAlignmentCSV, AECC_DISP_REP_ALIGNMENT_CSV (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewAlignmentCSV;

/* AeccDbViewLabeling, AECC_DISP_REP_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewLabeling
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewLabeling;

/* AeccDbViewAlignmentCantLabeling, AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentCantLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentCantLabeling;

/* AeccDbViewAlignmentCurveLabel, AECC_DISP_REP_ALIGNMENT_CURVE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentCurveLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentCurveLabel;

/* AeccDbViewAlignmentDesignSpeedLabeling, AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentDesignSpeedLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentDesignSpeedLabeling;

/* AeccDbViewAlignmentGeomPointLabeling, AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentGeomPointLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentGeomPointLabeling;

/* AeccDbViewAlignmentIndexedPILabel, AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentIndexedPILabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentIndexedPILabel;

/* AeccDbViewAlignmentMinorStationLabeling, AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentMinorStationLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentMinorStationLabeling;

/* AeccDbViewAlignmentPILabel, AECC_DISP_REP_ALIGNMENT_PI_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentPILabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentPILabel;

/* AeccDbViewAlignmentPILabeling, AECC_DISP_REP_ALIGNMENT_PI_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentPILabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentPILabeling;

/* AeccDbViewAlignmentSpiralLabel, AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentSpiralLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentSpiralLabel;

/* AeccDbViewAlignmentStaEquLabeling, AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentStaEquLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentStaEquLabeling;

/* AeccDbViewAlignmentStationLabeling, AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentStationLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentStationLabeling;

/* AeccDbViewAlignmentSuperelevationLabeling, AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentSuperelevationLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentSuperelevationLabeling;

/* AeccDbViewAlignmentTable, AECC_DISP_REP_ALIGNMENT_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewAlignmentTable;

/* AeccDbViewAlignmentTangentLabel, AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentTangentLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentTangentLabel;

/* AeccDbViewAlignmentVAGeomPointLabeling, AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAlignmentVAGeomPointLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAlignmentVAGeomPointLabeling;

/* AeccDbViewAppurtenanceLabel, AECC_DISP_REP_APPURTENANCE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAppurtenanceLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAppurtenanceLabel;

/* AeccDbViewAppurtenanceProfileLabel, AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewAppurtenanceProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewAppurtenanceProfileLabel;

/* AeccDbViewAssembly, AECC_DISP_REP_ASSEMBLY (AeccRoadway.tx) */
typedef struct _dwg_AECCDbViewAssembly
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewAssembly;

/* AeccDbViewCatchmentAreaLabel, AECC_DISP_REP_CATCHMENT_AREA_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewCatchmentAreaLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewCatchmentAreaLabel;

/* AeccDbViewCorridor, AECC_DISP_REP_CORRIDOR (AeccRoadway.tx) */
typedef struct _dwg_AECCDbViewCorridor
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewCorridor;

/* AeccDbViewCrossingPipeProfileLabel, AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewCrossingPipeProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewCrossingPipeProfileLabel;

/* AeccDbViewCrossingPressurePipeProfileLabel, AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewCrossingPressurePipeProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewCrossingPressurePipeProfileLabel;

/* AeccDbViewCurveScheduleTable, AECC_DISP_REP_CURVE_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewCurveScheduleTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewCurveScheduleTable;

/* AeccDbViewFace, AECC_DISP_REP_FACE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewFace
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewFace;

/* AeccDbViewFaceScheduleTable, AECC_DISP_REP_PARCEL_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewFaceScheduleTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewFaceScheduleTable;

/* AeccDbViewFeature, AECC_DISP_REP_FEATURE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewFeature
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewFeature;

/* AeccDbViewFeatureLabel, AECC_DISP_REP_FEATURE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewFeatureLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewFeatureLabel;

/* AeccDbViewFittingLabel, AECC_DISP_REP_FITTING_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewFittingLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewFittingLabel;

/* AeccDbViewFittingProfileLabel, AECC_DISP_REP_FITTING_PROFILE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewFittingProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewFittingProfileLabel;

/* AeccDbViewFlowSegmentLabel, AECC_DISP_REP_FLOW_SEGMENT_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewFlowSegmentLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewFlowSegmentLabel;

/* AeccDbViewFrame, AECC_VIEWFRAME (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbViewFrame
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbViewFrame;

/* AeccDbViewFrameGroup, AECC_PLANPROD (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbViewFrameGroup
{
  Dwg_AECCDbGeo base;
} Dwg_AECCDbViewFrameGroup;

/* AeccDbViewFrameLabeling, AECC_VIEWFRAME_LABEL_GROUP (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbViewFrameLabeling
{
  Dwg_AECCDbAutoFeatureLabeling base;
} Dwg_AECCDbViewFrameLabeling;

/* AeccDbViewFrameStyle, AECC_VIEW_FRAME_STYLE (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbViewFrameStyle
{
  Dwg_AECCDbStyle base;
} Dwg_AECCDbViewFrameStyle;

/* AeccDbViewGeneralLabel, AECC_DISP_REP_GENERAL_SEGMENT_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewGeneralLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewGeneralLabel;

/* AeccDbViewHorizontalGeometryBandLabeling, AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewHorizontalGeometryBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewHorizontalGeometryBandLabeling;

/* AeccDbViewIntersectionLocationLabel, AECC_DISP_REP_INTERSECTION_LOCATION_LABELING (AeccRoadway.tx) */
typedef struct _dwg_AECCDbViewIntersectionLocationLabel
{
  Dwg_AECCDbDispRep base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewIntersectionLocationLabel;

/* AeccDbViewLegendScheduleTable, AECC_DISP_REP_LEGEND_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewLegendScheduleTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewLegendScheduleTable;

/* AeccDbViewLineBetweenPointsLabel, AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewLineBetweenPointsLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewLineBetweenPointsLabel;

/* AeccDbViewLotLine, AECC_DISP_REP_PARCEL_SEGMENT (AeccLand.tx) */
typedef struct _dwg_AECCDbViewLotLine
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewLotLine;

/* AeccDbViewLotLineCSV, AECC_DISP_REP_LOTLINE_CSV (AeccLand.tx) */
typedef struct _dwg_AECCDbViewLotLineCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewLotLineCSV;

/* AeccDbViewLotLineScheduleTable, AECC_DISP_REP_LINE_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewLotLineScheduleTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewLotLineScheduleTable;

/* AeccDbViewMatchLineLabeling, AECC_DISP_REP_MATCHLINE_LABELING (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbViewMatchLineLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewMatchLineLabeling;

/* AeccDbViewNoteLabel, AECC_DISP_REP_NOTE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewNoteLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewNoteLabel;

/* AeccDbViewOffsetElevLabel, AECC_DISP_REP_OFFSET_ELEV_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewOffsetElevLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewOffsetElevLabel;

/* AeccDbViewParcelBoundary, AECC_DISP_REP_PARCEL_BOUNDARY (AeccLand.tx) */
typedef struct _dwg_AECCDbViewParcelBoundary
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewParcelBoundary;

/* AeccDbViewParcelFaceLabel, AECC_DISP_REP_PARCEL_FACE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewParcelFaceLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewParcelFaceLabel;

/* AeccDbViewParcelSegmentLabel, AECC_DISP_REP_PARCEL_SEGMENT_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewParcelSegmentLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewParcelSegmentLabel;

/* AeccDbViewParcelSegmentTable, AECC_DISP_REP_PARCEL_SEGMENT_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewParcelSegmentTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewParcelSegmentTable;

/* AeccDbViewPipeAndStructureTable, AECC_DISP_REP_PIPE_TABLE (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewPipeAndStructureTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewPipeAndStructureTable;

/* AeccDbViewPipeLabel, AECC_DISP_REP_PIPE_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewPipeLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewPipeLabel;

/* AeccDbViewPipeNetworkBandLabeling, AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewPipeNetworkBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewPipeNetworkBandLabeling;

/* AeccDbViewPipeProfileLabel, AECC_DISP_REP_PIPE_PROFILE_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewPipeProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewPipeProfileLabel;

/* AeccDbViewPipeSectionLabel, AECC_DISP_REP_PIPE_SECTION_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewPipeSectionLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewPipeSectionLabel;

/* AeccDbViewPointEnt, AECC_DISP_REP_POINT_ENT (AeccLand.tx) */
typedef struct _dwg_AECCDbViewPointEnt
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewPointEnt;

/* AeccDbViewPointGroup, AECC_DISP_REP_POINT_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewPointGroup
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewPointGroup;

/* AeccDbViewPointScheduleTable, AECC_DISP_REP_POINT_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewPointScheduleTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewPointScheduleTable;

/* AeccDbViewPortNode, AECC_VIEWPORT_NODE (AeccvBase.tx) */
typedef struct _dwg_AECCDbViewPortNode
{
  Dwg_AECCDbTreeNode base;
  BITCODE_H viewport;
  BITCODE_T viewport_key;
  BITCODE_T unknown_c8;
  BITCODE_T unknown_d0;
  BITCODE_T unknown_d8;
  BITCODE_T unknown_e0;
  BITCODE_T unknown_e8;
} Dwg_AECCDbViewPortNode;

/* AeccDbViewPressurePartTable, AECC_DISP_REP_PRESSURE_PART_TABLE (AeccPressurePipes.tx) */
typedef struct _dwg_AECCDbViewPressurePartTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewPressurePartTable;

/* AeccDbViewPressurePipeLabel, AECC_DISP_REP_PRESSURE_PIPE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewPressurePipeLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewPressurePipeLabel;

/* AeccDbViewPressurePipeProfileLabel, AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewPressurePipeProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewPressurePipeProfileLabel;

/* AeccDbViewPressurePipeSectionLabel, AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewPressurePipeSectionLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewPressurePipeSectionLabel;

/* AeccDbViewProfileCrossingLabeling, AECC_DISP_REP_PROFILE_CROSSING_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewProfileCrossingLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewProfileCrossingLabeling;

/* AeccDbViewProfileDataBandLabeling, AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewProfileDataBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewProfileDataBandLabeling;

/* AeccDbViewProfileProjectionLabeling, AECC_DISP_REP_PROFILE_PROJECTION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewProfileProjectionLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewProfileProjectionLabeling;

/* AeccDbViewProfileViewDepthLabel, AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewProfileViewDepthLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewProfileViewDepthLabel;

/* AeccDbViewRehabNoteLabel, AECC_DISP_REP_REHAB_NOTE_LABEL (AeccUiRoadway.arx) */
typedef struct _dwg_AECCDbViewRehabNoteLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewRehabNoteLabel;

/* AeccDbViewRightofWay, AECC_DISP_REP_RIGHT_OF_WAY (AeccLand.tx) */
typedef struct _dwg_AECCDbViewRightofWay
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewRightofWay;

/* AeccDbViewSampleLineLabeling, AECC_DISP_REP_SAMPLELINE_LABELING (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSampleLineLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSampleLineLabeling;

/* AeccDbViewSectionCorridorPointLabeling, AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionCorridorPointLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionCorridorPointLabeling;

/* AeccDbViewSectionCrossingLabeling, AECC_DISP_REP_SECTION_CROSSING_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionCrossingLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionCrossingLabeling;

/* AeccDbViewSectionDataBandLabeling, AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionDataBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionDataBandLabeling;

/* AeccDbViewSectionGradeBreakLabeling, AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionGradeBreakLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionGradeBreakLabeling;

/* AeccDbViewSectionMinorOffsetLabeling, AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionMinorOffsetLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionMinorOffsetLabeling;

/* AeccDbViewSectionOffsetLabeling, AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionOffsetLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionOffsetLabeling;

/* AeccDbViewSectionProjectionLabeling, AECC_DISP_REP_SECTION_PROJECTION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionProjectionLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionProjectionLabeling;

/* AeccDbViewSectionSegmentBandLabeling, AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionSegmentBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionSegmentBandLabeling;

/* AeccDbViewSectionSegmentLabeling, AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionSegmentLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionSegmentLabeling;

/* AeccDbViewSectionViewDepthLabel, AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionViewDepthLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionViewDepthLabel;

/* AeccDbViewSectionalDataBandLabeling, AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSectionalDataBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSectionalDataBandLabeling;

/* AeccDbViewSpanningPipeLabel, AECC_DISP_REP_SPANNING_PIPE_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewSpanningPipeLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSpanningPipeLabel;

/* AeccDbViewSpanningPipeProfileLabel, AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewSpanningPipeProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSpanningPipeProfileLabel;

/* AeccDbViewStaElevLabel, AECC_DISP_REP_STATION_ELEV_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewStaElevLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewStaElevLabel;

/* AeccDbViewStaOffsetLabel, AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewStaOffsetLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewStaOffsetLabel;

/* AeccDbViewStructureLabel, AECC_DISP_REP_STRUCTURE_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewStructureLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewStructureLabel;

/* AeccDbViewStructureProfileLabel, AECC_DISP_REP_STRUCTURE_PROFILE_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewStructureProfileLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewStructureProfileLabel;

/* AeccDbViewStructureSectionLabel, AECC_DISP_REP_STRUCTURE_SECTION_LABELING (AeccNetwork.tx) */
typedef struct _dwg_AECCDbViewStructureSectionLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewStructureSectionLabel;

/* AeccDbViewSubassembly, AECC_DISP_REP_SUBASSEMBLY (AeccRoadway.tx) */
typedef struct _dwg_AECCDbViewSubassembly
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewSubassembly;

/* AeccDbViewSuperElevationBandLabeling, AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSuperElevationBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSuperElevationBandLabeling;

/* AeccDbViewSurfaceContourLabeling, AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSurfaceContourLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSurfaceContourLabeling;

/* AeccDbViewSurfaceElevLabel, AECC_DISP_REP_SURFACE_ELEVATION_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSurfaceElevLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSurfaceElevLabel;

/* AeccDbViewSurfaceSlopeLabel, AECC_DISP_REP_SURFACE_SLOPE_LABEL (AeccLand.tx) */
typedef struct _dwg_AECCDbViewSurfaceSlopeLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSurfaceSlopeLabel;

/* AeccDbViewSvFigure, AECC_DISP_REP_SVFIGURE (AeccSurvey.tx) */
typedef struct _dwg_AECCDbViewSvFigure
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewSvFigure;

/* AeccDbViewSvFigureCSV, AECC_DISP_REP_SVFIGURE_CSV (AeccSurvey.tx) */
typedef struct _dwg_AECCDbViewSvFigureCSV
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewSvFigureCSV;

/* AeccDbViewSvFigureLabel, AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP (AeccSurvey.tx) */
typedef struct _dwg_AECCDbViewSvFigureLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSvFigureLabel;

/* AeccDbViewSvFigureProfile, AECC_DISP_REP_SVFIGURE_PROFILE (AeccSurvey.tx) */
typedef struct _dwg_AECCDbViewSvFigureProfile
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewSvFigureProfile;

/* AeccDbViewSvFigureSection, AECC_DISP_REP_SVFIGURE_SECTION (AeccSurvey.tx) */
typedef struct _dwg_AECCDbViewSvFigureSection
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewSvFigureSection;

/* AeccDbViewSvFigureSegmentLabel, AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL (AeccSurvey.tx) */
typedef struct _dwg_AECCDbViewSvFigureSegmentLabel
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewSvFigureSegmentLabel;

/* AeccDbViewSvNetwork, AECC_DISP_REP_SVNETWORK (AeccSurvey.tx) */
typedef struct _dwg_AECCDbViewSvNetwork
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewSvNetwork;

/* AeccDbViewTangentIntersectionTable, AECC_DISP_REP_TANGENT_INTERSECTION_TABLE (AeccLand.tx) */
typedef struct _dwg_AECCDbViewTangentIntersectionTable
{
  Dwg_AECCDbDispRep base;
} Dwg_AECCDbViewTangentIntersectionTable;

/* AeccDbViewVAlignmentCrestCurveLabeling, AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVAlignmentCrestCurveLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVAlignmentCrestCurveLabeling;

/* AeccDbViewVAlignmentHAGeomPointLabeling, AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVAlignmentHAGeomPointLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVAlignmentHAGeomPointLabeling;

/* AeccDbViewVAlignmentLineLabeling, AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVAlignmentLineLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVAlignmentLineLabeling;

/* AeccDbViewVAlignmentMinorStationLabeling, AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVAlignmentMinorStationLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVAlignmentMinorStationLabeling;

/* AeccDbViewVAlignmentPVILabeling, AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVAlignmentPVILabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVAlignmentPVILabeling;

/* AeccDbViewVAlignmentSagCurveLabeling, AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVAlignmentSagCurveLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVAlignmentSagCurveLabeling;

/* AeccDbViewVAlignmentStationLabeling, AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVAlignmentStationLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVAlignmentStationLabeling;

/* AeccDbViewVerticalGeometryBandLabeling, AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP (AeccLand.tx) */
typedef struct _dwg_AECCDbViewVerticalGeometryBandLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewVerticalGeometryBandLabeling;

/* AeccDbViewViewFrameLabeling, AECC_DISP_REP_VIEWFRAME_LABELING (AeccPlanProd.tx) */
typedef struct _dwg_AECCDbViewViewFrameLabeling
{
  Dwg_AECCDbViewLabeling base;
  BITCODE_BS class_version;
} Dwg_AECCDbViewViewFrameLabeling;

/* AECCFormatManagerItem (AeccvBase.tx) */
typedef struct _dwg_AECCFormatManagerItem
{
  BITCODE_B unused;
} Dwg_AECCFormatManagerItem;

typedef struct _dwg_AECCGraph_AECCAxisCache_cache_titles
{
  BITCODE_BL type;
  BITCODE_T text1;
  BITCODE_T text2;
  BITCODE_BL unknown_int;
  Dwg_AECCBinaryDataString text;
  BITCODE_BD height;
  BITCODE_3BD position;
  BITCODE_3BD direction;
  BITCODE_BD double1;
  BITCODE_BD double2;
  BITCODE_BD double3;
  BITCODE_BL location;
} Dwg_AECCGraph_AECCAxisCache_cache_titles;

typedef struct _dwg_AECCGraph_AECCAxisCache_cache_ticks
{
  BITCODE_BL tick_type;
  BITCODE_3BD position;
  BITCODE_3BD direction;
  BITCODE_3BD unknown_vector;
  BITCODE_BD value;
} Dwg_AECCGraph_AECCAxisCache_cache_ticks;

/* AECCGraph_AECCAxisCache (AecBase.tx) */
typedef struct _dwg_AECCGraph_AECCAxisCache
{
  BITCODE_BL cache_type;
  BITCODE_3BD cache_vector_r1;
  BITCODE_BD cache_double1;
  BITCODE_BD cache_double2;
  BITCODE_BD cache_double3;
  BITCODE_3BD cache_vector1;
  BITCODE_3BD cache_vector2;
  BITCODE_3BD cache_vector3;
  BITCODE_BD cache_double4;
  BITCODE_BD cache_double5;
  BITCODE_BD cache_double6;
  BITCODE_BL cache_int1;
  BITCODE_BL cache_int2;
  BITCODE_T cache_text1;
  BITCODE_T cache_text2;
  BITCODE_BL num_cache_titles;
  Dwg_AECCGraph_AECCAxisCache_cache_titles *cache_titles;
  BITCODE_BL cache_int3;
  BITCODE_BD cache_double7;
  BITCODE_BD cache_double8;
  BITCODE_BD cache_double9;
  BITCODE_BD cache_double10;
  BITCODE_BD cache_double11;
  BITCODE_BL num_cache_ticks;
  Dwg_AECCGraph_AECCAxisCache_cache_ticks *cache_ticks;
} Dwg_AECCGraph_AECCAxisCache;

/* AECCGraphAxis (AeccLand.tx) */
typedef struct _dwg_AECCGraphAxis
{
  BITCODE_BL type;
  BITCODE_3BD unknown_20;
  BITCODE_3BD axis_vector;
  BITCODE_3BD unknown_50;
  BITCODE_3BD unknown_68;
  BITCODE_BL unknown_80;
  Dwg_AECCBinaryDataString title;
  BITCODE_BD unknown_90;
  BITCODE_3BD title_insertion_point;
  BITCODE_3BD title_offset;
  BITCODE_BD title_text_height;
  BITCODE_BD unknown_d0;
  BITCODE_BD title_rotation;
  BITCODE_BL unknown_e0;
  Dwg_AECCGraph_AECCAxisCache cache;
} Dwg_AECCGraphAxis;

/* AECCGraphComp (AeccLand.tx) */
typedef struct _dwg_AECCGraphComp
{
  BITCODE_3BD origin;
  BITCODE_T view_name;
  BITCODE_T view_description;
  BITCODE_BL graph_type;
  BITCODE_BL flags;
  BITCODE_3BD botom_left_in_cs;
  BITCODE_3BD origin_in_cs;
  BITCODE_3BD top_right_in_cs;
  BITCODE_3BD botom_left_with_offset;
  BITCODE_3BD origin_with_offset;
  BITCODE_3BD top_right;
  BITCODE_BL unknown_48;
  Dwg_AECCBinaryDataString title;
  BITCODE_BD unknown_58;
  BITCODE_3BD title_insertion_point;
  BITCODE_3BD title_offset;
  BITCODE_BD title_text_height;
  BITCODE_BD unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_BL title_location;
} Dwg_AECCGraphComp;

/* AECCGraphCurvesLabel (AeccLand.tx) */
typedef struct _dwg_AECCGraphCurvesLabel
{
  Dwg_AECCAlignmentLabelItem base;
  BITCODE_BL num_unknown_88;
  BITCODE_BL *unknown_88;
} Dwg_AECCGraphCurvesLabel;

typedef struct _dwg_AECCGraph_AECCPartCache_cache_ticks
{
  BITCODE_BL type;
  BITCODE_3BD position;
  BITCODE_3BD direction;
} Dwg_AECCGraph_AECCPartCache_cache_ticks;

typedef struct _dwg_AECCGraph_AECCPartCache_cache_lines
{
  BITCODE_3BD point1;
  BITCODE_3BD point2;
  BITCODE_3BD point3;
} Dwg_AECCGraph_AECCPartCache_cache_lines;

typedef struct _dwg_AECCGraph_AECCPartCache_points
{
  BITCODE_BL type;
  BITCODE_3BD point;
} Dwg_AECCGraph_AECCPartCache_points;

typedef struct _dwg_AECCGraph_AECCPartCache_cache_parts
{
  BITCODE_BL type;
  BITCODE_3BD point1;
  BITCODE_3BD point2;
  BITCODE_T text1;
  BITCODE_T text2;
  BITCODE_T text3;
  BITCODE_BL num_points;
  Dwg_AECCGraph_AECCPartCache_points *points;
} Dwg_AECCGraph_AECCPartCache_cache_parts;

/* AECCGraph_AECCPartCache (AecBase.tx) */
typedef struct _dwg_AECCGraph_AECCPartCache
{
  BITCODE_BL cache_type;
  BITCODE_3BD cache_origin;
  BITCODE_BL num_cache_ticks;
  Dwg_AECCGraph_AECCPartCache_cache_ticks *cache_ticks;
  BITCODE_BL num_cache_lines;
  Dwg_AECCGraph_AECCPartCache_cache_lines *cache_lines;
  BITCODE_BL num_cache_parts;
  Dwg_AECCGraph_AECCPartCache_cache_parts *cache_parts;
} Dwg_AECCGraph_AECCPartCache;

typedef struct _dwg_AECCGraphGridComp_axes
{
  Dwg_AECCGraphAxis axis;
} Dwg_AECCGraphGridComp_axes;

/* AECCGraphGridComp (AeccLand.tx) */
typedef struct _dwg_AECCGraphGridComp
{
  BITCODE_BL graph_type;
  BITCODE_BL flags;
  BITCODE_3BD origin;
  BITCODE_3BD unknown_140;
  BITCODE_BD unknown_158;
  BITCODE_BD vertical_scale;
  BITCODE_BL unknown_168;
  BITCODE_BL unknown_16c;
  BITCODE_T view_name;
  BITCODE_T view_description;
  BITCODE_BL unknown_48;
  Dwg_AECCBinaryData title;
  BITCODE_BD unknown_58;
  BITCODE_3BD title_insertion_point;
  BITCODE_3BD title_offset;
  BITCODE_BD title_text_height;
  BITCODE_BD unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_BL title_location;
  BITCODE_3BD botom_left_in_cs;
  BITCODE_3BD origin_in_cs;
  BITCODE_3BD top_right_in_cs;
  BITCODE_BL num_axes;
  Dwg_AECCGraphGridComp_axes *axes;
  Dwg_AECCGraph_AECCPartCache cache;
  BITCODE_3BD botom_left_with_offset;
  BITCODE_3BD origin_with_offset;
  BITCODE_3BD top_right;
} Dwg_AECCGraphGridComp;

typedef struct _dwg_AECCGraphGridComp_rd2007_axes
{
  Dwg_AECCGraphAxis axis;
} Dwg_AECCGraphGridComp_rd2007_axes;

/* AECCGraphGridComp_rd2007 (AecBase.tx) */
typedef struct _dwg_AECCGraphGridComp_rd2007
{
  BITCODE_BL graph_type;
  BITCODE_BL flags;
  BITCODE_3BD origin;
  BITCODE_3BD unknown_140;
  BITCODE_BD unknown_158;
  BITCODE_BD vertical_scale;
  BITCODE_BL unknown_168;
  BITCODE_BL unknown_16c;
  BITCODE_T view_name;
  BITCODE_T view_description;
  BITCODE_BL unknown_48;
  Dwg_AECCBinaryDataString title;
  BITCODE_BD unknown_58;
  BITCODE_3BD title_insertion_point;
  BITCODE_3BD title_offset;
  BITCODE_BD title_text_height;
  BITCODE_BD unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_BL title_location;
  BITCODE_3BD botom_left_in_cs;
  BITCODE_3BD origin_in_cs;
  BITCODE_3BD top_right_in_cs;
  BITCODE_BL num_axes;
  Dwg_AECCGraphGridComp_rd2007_axes *axes;
  Dwg_AECCGraph_AECCPartCache cache;
} Dwg_AECCGraphGridComp_rd2007;

/* AECCGraphLine (AeccLand.tx) */
typedef struct _dwg_AECCGraphLine
{
  BITCODE_B unused;
} Dwg_AECCGraphLine;

/* AECCGraphSegmentLabel (AeccLand.tx) */
typedef struct _dwg_AECCGraphSegmentLabel
{
  Dwg_AECCAlignmentLabelItem base;
  BITCODE_BL num_unknown_88;
  BITCODE_BL *unknown_88;
} Dwg_AECCGraphSegmentLabel;

/* AECCGraphSplitPart (AeccLand.tx) */
typedef struct _dwg_AECCGraphSplitPart
{
  BITCODE_B unused;
} Dwg_AECCGraphSplitPart;

typedef struct _dwg_AECCImpEnt_label_overrides
{
  BITCODE_BL unknown_0;
  BITCODE_3BD unknown_8;
  BITCODE_B unknown_20;
} Dwg_AECCImpEnt_label_overrides;

typedef struct _dwg_AECCImpEnt_unknown_r1
{
  BITCODE_BL unknown_a;
  BITCODE_BL unknown_b;
} Dwg_AECCImpEnt_unknown_r1;

/* AeccImpEnt (AeccvBase.tx) */
typedef struct _dwg_AECCImpEnt
{
  Dwg_AECImpEnt base;
  BITCODE_BS c3d_version;
  BITCODE_RC flags;
  Dwg_AECCSmartString name;
  BITCODE_T description;
  BITCODE_B has_properties;
  Dwg_AECCVariantArray properties;
  BITCODE_B unknown_a8;
  BITCODE_BL num_label_overrides;
  Dwg_AECCImpEnt_label_overrides *label_overrides;
  BITCODE_T unknown_e8;
  BITCODE_T unknown_f0;
  BITCODE_BL unknown_f8;
  BITCODE_BL unknown_fc;
  BITCODE_TF unknown_100;
  BITCODE_TF unknown_108;
  BITCODE_BL reference_handle_lo;
  BITCODE_BL reference_handle_hi;
  BITCODE_BL unknown_118;
  BITCODE_TF guid;
  BITCODE_H unknown_b0;
  BITCODE_BL num_unknown_r1;
  Dwg_AECCImpEnt_unknown_r1 *unknown_r1;
} Dwg_AECCImpEnt;

/* AeccImpFeature (AeccLand.tx) */
typedef struct _dwg_AECCImpFeature
{
  Dwg_AECCImpEnt base;
  BITCODE_BL unknown_128;
  BITCODE_H feature_style;
  BITCODE_BL feature_id;
  BITCODE_B unknown_13c;
  BITCODE_BL unknown_140;
  BITCODE_BL unknown_144;
  BITCODE_H unknown_148;
  BITCODE_H unknown_150;
} Dwg_AECCImpFeature;

/* AECCSuperElevationRegion (AeccLand.tx) */
typedef struct _dwg_AECCSuperElevationRegion
{
  BITCODE_BL id;
  BITCODE_BD start_station;
  BITCODE_BD end_station;
  BITCODE_BD design_speed1;
  BITCODE_BD design_speed2;
  BITCODE_T unknown_40;
  BITCODE_T unknown_48;
  BITCODE_T unknown_50;
  BITCODE_T unknown_58;
  BITCODE_T unknown_60;
  BITCODE_BL corridor_type;
  BITCODE_BL cross_section_shape;
  BITCODE_BD nominal_width;
  BITCODE_BD normal_lane_slope;
  BITCODE_BD normal_shoulder_slope;
  BITCODE_BL design_speed_look_up;
  BITCODE_BL radius_look_up;
  BITCODE_BL outside_super_elev;
  BITCODE_BD outside_val;
  BITCODE_BL inside_super_elev;
  BITCODE_BD inside_val;
  BITCODE_BL unknown_b0;
  BITCODE_BL station_rounding;
} Dwg_AECCSuperElevationRegion;

typedef struct _dwg_AECCImpAlignment_unknown_5b8
{
  Dwg_AECCAlignmentMajorStationLabel item;
} Dwg_AECCImpAlignment_unknown_5b8;

typedef struct _dwg_AECCImpAlignment_unknown_5c0
{
  Dwg_AECCAlignmentMinorStationLabel item;
} Dwg_AECCImpAlignment_unknown_5c0;

typedef struct _dwg_AECCImpAlignment_unknown_5c8
{
  Dwg_AECCAlignmentGeometryPointLabel item;
} Dwg_AECCImpAlignment_unknown_5c8;

typedef struct _dwg_AECCImpAlignment_unknown_5d0
{
  Dwg_AECCAlignmentMajorStationLabel item;
} Dwg_AECCImpAlignment_unknown_5d0;

typedef struct _dwg_AECCImpAlignment_unknown_5d8
{
  Dwg_AECCAlignmentMajorStationLabel item;
} Dwg_AECCImpAlignment_unknown_5d8;

typedef struct _dwg_AECCImpAlignment_unknown_5e0
{
  Dwg_AECCAlignmentSegmentLabel item;
} Dwg_AECCImpAlignment_unknown_5e0;

typedef struct _dwg_AECCImpAlignment_unknown_5e8
{
  Dwg_AECCAlignmentSegmentLabel item;
} Dwg_AECCImpAlignment_unknown_5e8;

typedef struct _dwg_AECCImpAlignment_unknown_5f0
{
  Dwg_AECCAlignmentSegmentLabel item;
} Dwg_AECCImpAlignment_unknown_5f0;

typedef struct _dwg_AECCImpAlignment_unknown_5f8
{
  Dwg_AECCAlignmentTangentIntersectionLabel item;
} Dwg_AECCImpAlignment_unknown_5f8;

typedef struct _dwg_AECCImpAlignment_unknown_bl6
{
  BITCODE_BL value;
} Dwg_AECCImpAlignment_unknown_bl6;

typedef struct _dwg_AECCImpAlignment_entities
{
  Dwg_AECCAlignmentEntity entity;
} Dwg_AECCImpAlignment_entities;

typedef struct _dwg_AECCImpAlignment_unknown_2d8
{
  Dwg_AECCAlignmentUnkSubObj item;
} Dwg_AECCImpAlignment_unknown_2d8;

typedef struct _dwg_AECCImpAlignment_station_equations
{
  Dwg_AECCAlignmentStationEquations equation;
} Dwg_AECCImpAlignment_station_equations;

typedef struct _dwg_AECCImpAlignment_design_speeds
{
  Dwg_AECCAlignmentDesignSpeed speed;
} Dwg_AECCImpAlignment_design_speeds;

typedef struct _dwg_AECCImpAlignment_super_elevations
{
  Dwg_AECCAlignmentSuperElevation item;
} Dwg_AECCImpAlignment_super_elevations;

typedef struct _dwg_AECCImpAlignment_entity_indexes
{
  Dwg_AECCAlignmentEntityIndex item;
} Dwg_AECCImpAlignment_entity_indexes;

typedef struct _dwg_AECCImpAlignment_super_elevation_regions
{
  Dwg_AECCSuperElevationRegion item;
} Dwg_AECCImpAlignment_super_elevation_regions;

typedef struct _dwg_AECCImpAlignment_unknown_660
{
  Dwg_AECCAlignmentCrossSlope item;
} Dwg_AECCImpAlignment_unknown_660;

typedef struct _dwg_AECCImpAlignment_unknown_678
{
  Dwg_AECCAlignmentCrossSlope item;
} Dwg_AECCImpAlignment_unknown_678;

typedef struct _dwg_AECCImpAlignment_unknown_690
{
  Dwg_AECCAlignmentCrossSlope item;
} Dwg_AECCImpAlignment_unknown_690;

typedef struct _dwg_AECCImpAlignment_unknown_6a8
{
  Dwg_AECCAlignmentCrossSlope item;
} Dwg_AECCImpAlignment_unknown_6a8;

typedef struct _dwg_AECCImpAlignment_se_limits
{
  Dwg_AECCAlignmentSELimits item;
} Dwg_AECCImpAlignment_se_limits;

typedef struct _dwg_AECCImpAlignment_se_lanes
{
  Dwg_AECCAlignmentSELane item;
} Dwg_AECCImpAlignment_se_lanes;

typedef struct _dwg_AECCImpAlignment_curve_data
{
  Dwg_AECCAlignmentCurveData item;
} Dwg_AECCImpAlignment_curve_data;

typedef struct _dwg_AECCImpAlignment_curves
{
  Dwg_AECCAlignmentCurve curve;
} Dwg_AECCImpAlignment_curves;

typedef struct _dwg_AECCImpAlignment_cant_curve_data
{
  Dwg_AECCAlignmentCurveData_Cant item;
} Dwg_AECCImpAlignment_cant_curve_data;

typedef struct _dwg_AECCImpAlignment_masking_regions
{
  Dwg_AECCAlignmentMaskingRegion item;
} Dwg_AECCImpAlignment_masking_regions;

/* AeccImpAlignment (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignment
{
  Dwg_AECCImpFeature base;
  BITCODE_BL num_unknown_5b8;
  Dwg_AECCImpAlignment_unknown_5b8 *unknown_5b8;
  BITCODE_BL num_unknown_5c0;
  Dwg_AECCImpAlignment_unknown_5c0 *unknown_5c0;
  BITCODE_BL num_unknown_5c8;
  Dwg_AECCImpAlignment_unknown_5c8 *unknown_5c8;
  BITCODE_BL num_unknown_5d0;
  Dwg_AECCImpAlignment_unknown_5d0 *unknown_5d0;
  BITCODE_BL num_unknown_5d8;
  Dwg_AECCImpAlignment_unknown_5d8 *unknown_5d8;
  BITCODE_BL num_unknown_5e0;
  Dwg_AECCImpAlignment_unknown_5e0 *unknown_5e0;
  BITCODE_BL num_unknown_5e8;
  Dwg_AECCImpAlignment_unknown_5e8 *unknown_5e8;
  BITCODE_BL num_unknown_5f0;
  Dwg_AECCImpAlignment_unknown_5f0 *unknown_5f0;
  BITCODE_BL num_unknown_5f8;
  Dwg_AECCImpAlignment_unknown_5f8 *unknown_5f8;
  Dwg_AECCImpAlignment_unknown_bl6 *unknown_bl6;
  BITCODE_H unknown_160;
  BITCODE_H unknown_168;
  BITCODE_BL unknown_bl7;
  BITCODE_H unknown_170;
  BITCODE_H style;
  BITCODE_T name;
  BITCODE_BL station_ref_point_entity_id;
  BITCODE_BD station_ref_point_param;
  BITCODE_BD reference_point_station;
  BITCODE_B unknown_1a0;
  BITCODE_B unknown_1a1;
  BITCODE_T unknown_1a8;
  BITCODE_T unknown_1b0;
  BITCODE_B unknown_1b8;
  BITCODE_T unknown_1c0;
  BITCODE_T unknown_1c8;
  BITCODE_T unknown_1d0;
  BITCODE_B unknown_1d8;
  BITCODE_H unknown_1e0;
  BITCODE_B unknown_1e8;
  BITCODE_B unknown_601;
  BITCODE_B unknown_602;
  BITCODE_BD track_width;
  BITCODE_B unknown_603;
  BITCODE_BL first_main_entity_id;
  BITCODE_BL num_entities;
  Dwg_AECCImpAlignment_entities *entities;
  BITCODE_BL num_v_alignments;
  BITCODE_H *v_alignments;
  BITCODE_BL num_graph_profiles;
  BITCODE_H *graph_profiles;
  BITCODE_BL num_s_line_groups;
  BITCODE_H *s_line_groups;
  BITCODE_BL num_unknown_2d8;
  Dwg_AECCImpAlignment_unknown_2d8 *unknown_2d8;
  BITCODE_BL num_station_equations;
  Dwg_AECCImpAlignment_station_equations *station_equations;
  BITCODE_BS unknown_268;
  BITCODE_BL num_design_speeds;
  Dwg_AECCImpAlignment_design_speeds *design_speeds;
  BITCODE_BD station_index_increment;
  BITCODE_T unknown_608;
  BITCODE_BL num_super_elevations;
  Dwg_AECCImpAlignment_super_elevations *super_elevations;
  BITCODE_BL num_entity_indexes;
  Dwg_AECCImpAlignment_entity_indexes *entity_indexes;
  BITCODE_BL num_super_elevation_regions;
  Dwg_AECCImpAlignment_super_elevation_regions *super_elevation_regions;
  BITCODE_BL num_unknown_660;
  Dwg_AECCImpAlignment_unknown_660 *unknown_660;
  BITCODE_BL num_unknown_678;
  Dwg_AECCImpAlignment_unknown_678 *unknown_678;
  BITCODE_BL num_unknown_690;
  Dwg_AECCImpAlignment_unknown_690 *unknown_690;
  BITCODE_BL num_unknown_6a8;
  Dwg_AECCImpAlignment_unknown_6a8 *unknown_6a8;
  BITCODE_BL num_se_limits;
  Dwg_AECCImpAlignment_se_limits *se_limits;
  BITCODE_BL num_se_lanes;
  Dwg_AECCImpAlignment_se_lanes *se_lanes;
  BITCODE_BL num_curve_data;
  Dwg_AECCImpAlignment_curve_data *curve_data;
  BITCODE_B unknown_604;
  BITCODE_BL unknown_610;
  BITCODE_BL num_curves;
  Dwg_AECCImpAlignment_curves *curves;
  BITCODE_BL unknown_628;
  BITCODE_B unknown_605;
  BITCODE_BL num_cant_curve_data;
  Dwg_AECCImpAlignment_cant_curve_data *cant_curve_data;
  BITCODE_BL alignment_type;
  BITCODE_BL unknown_61c;
  BITCODE_BL unknown_620;
  BITCODE_BL unknown_624;
  Dwg_AECCCornerRadiusAlignmentData corner_radius_data;
  BITCODE_BL unknown_62c;
  Dwg_AECCDbOffsetAlignmentInfo offset_alignment_info;
  BITCODE_BL num_masking_regions;
  Dwg_AECCImpAlignment_masking_regions *masking_regions;
  BITCODE_BL unknown_618;
  BITCODE_B unknown_188;
} Dwg_AECCImpAlignment;

/* AECCSmartReferencePropSet (AecBase.tx) */
typedef struct _dwg_AECCSmartReferencePropSet
{
  BITCODE_RC type;
  BITCODE_H soft_target;
  BITCODE_H target;
  BITCODE_RC flag;
  BITCODE_T handle;
  BITCODE_H path;
} Dwg_AECCSmartReferencePropSet;

/* AECCXRefHeader (AecBase.tx) */
typedef struct _dwg_AECCXRefHeader
{
  BITCODE_BS header_version;
  BITCODE_T name;
  BITCODE_BS reference_version;
  Dwg_AECCSmartReferencePropSet reference;
  BITCODE_RCd unknown_40;
  BITCODE_BS unknown_42;
} Dwg_AECCXRefHeader;

/* AECCLabelingComp (AeccLand.tx) */
typedef struct _dwg_AECCLabelingComp
{
  BITCODE_H target_object;
  BITCODE_B unknown_20;
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_40;
  BITCODE_B unknown_44;
  BITCODE_B unknown_45;
  BITCODE_B unknown_46;
} Dwg_AECCLabelingComp;

typedef struct _dwg_AECCLabeling_Leaf_components_r1
{
  Dwg_AECCLabelingComp component;
} Dwg_AECCLabeling_Leaf_components_r1;

typedef struct _dwg_AECCLabeling_Leaf_components
{
  Dwg_AECCLabelingComp component;
} Dwg_AECCLabeling_Leaf_components;

typedef struct _dwg_AECCLabeling_Leaf_viewport_components
{
  BITCODE_H viewport;
  BITCODE_BL num_components;
  Dwg_AECCLabeling_Leaf_components *components;
} Dwg_AECCLabeling_Leaf_viewport_components;

/* AECCLabeling_Leaf (AecBase.tx) */
typedef struct _dwg_AECCLabeling_Leaf
{
  Dwg_AECCVariantArray parameters;
  BITCODE_B unknown_38;
  BITCODE_H feature_r1;
  BITCODE_RC feature_type;
  BITCODE_H feature;
  BITCODE_T feature_handle;
  BITCODE_RC feature_flag;
  BITCODE_B unknown_r2;
  BITCODE_B unknown_r1;
  BITCODE_B unknown_68;
  BITCODE_BL type;
  BITCODE_BL num_unknown_70;
  BITCODE_BL *unknown_70;
  BITCODE_BL num_components_r1;
  Dwg_AECCLabeling_Leaf_components_r1 *components_r1;
  BITCODE_BL num_viewport_components;
  Dwg_AECCLabeling_Leaf_viewport_components *viewport_components;
} Dwg_AECCLabeling_Leaf;

typedef struct _dwg_AECCLabeling_Group2_components_r1
{
  Dwg_AECCLabelingComp component;
} Dwg_AECCLabeling_Group2_components_r1;

typedef struct _dwg_AECCLabeling_Group2_sub_labelings
{
  Dwg_AECCLabeling_Leaf leaf;
} Dwg_AECCLabeling_Group2_sub_labelings;

/* AECCLabeling_Group2 (AecBase.tx) */
typedef struct _dwg_AECCLabeling_Group2
{
  Dwg_AECCVariantArray parameters;
  BITCODE_B unknown_38;
  BITCODE_H feature_r1;
  BITCODE_RC feature_type;
  BITCODE_H feature;
  BITCODE_T feature_handle;
  BITCODE_RC feature_flag;
  BITCODE_B unknown_r2;
  BITCODE_B unknown_r1;
  BITCODE_B unknown_68;
  BITCODE_BL type;
  BITCODE_BL num_unknown_70;
  BITCODE_BL *unknown_70;
  BITCODE_BL num_components_r1;
  Dwg_AECCLabeling_Group2_components_r1 *components_r1;
  BITCODE_BL num_sub_labelings;
  Dwg_AECCLabeling_Group2_sub_labelings *sub_labelings;
} Dwg_AECCLabeling_Group2;

typedef struct _dwg_AECCLabeling_Group_components_r1
{
  Dwg_AECCLabelingComp component;
} Dwg_AECCLabeling_Group_components_r1;

typedef struct _dwg_AECCLabeling_Group_sub_labelings
{
  Dwg_AECCLabeling_Group2 group;
  Dwg_AECCLabeling_Leaf leaf;
} Dwg_AECCLabeling_Group_sub_labelings;

/* AECCLabeling_Group (AecBase.tx) */
typedef struct _dwg_AECCLabeling_Group
{
  Dwg_AECCVariantArray parameters;
  BITCODE_B unknown_38;
  BITCODE_H feature_r1;
  BITCODE_RC feature_type;
  BITCODE_H feature;
  BITCODE_T feature_handle;
  BITCODE_RC feature_flag;
  BITCODE_B unknown_r2;
  BITCODE_B unknown_r1;
  BITCODE_B unknown_68;
  BITCODE_BL type;
  BITCODE_BL num_unknown_70;
  BITCODE_BL *unknown_70;
  BITCODE_BL num_components_r1;
  Dwg_AECCLabeling_Group_components_r1 *components_r1;
  BITCODE_BL num_sub_labelings;
  Dwg_AECCLabeling_Group_sub_labelings *sub_labelings;
} Dwg_AECCLabeling_Group;

typedef struct _dwg_AECCLabeling_components_r1
{
  Dwg_AECCLabelingComp component;
} Dwg_AECCLabeling_components_r1;

typedef struct _dwg_AECCLabeling_sub_labelings
{
  Dwg_AECCLabeling_Group group;
  Dwg_AECCLabeling_Leaf leaf;
} Dwg_AECCLabeling_sub_labelings;

typedef struct _dwg_AECCLabeling_components
{
  Dwg_AECCLabelingComp component;
} Dwg_AECCLabeling_components;

typedef struct _dwg_AECCLabeling_viewport_components
{
  BITCODE_H viewport;
  BITCODE_BL num_components;
  Dwg_AECCLabeling_components *components;
} Dwg_AECCLabeling_viewport_components;

/* AECCLabeling (AeccLand.tx) */
typedef struct _dwg_AECCLabeling
{
  Dwg_AECCVariantArray parameters;
  BITCODE_B unknown_38;
  BITCODE_H feature_r1;
  BITCODE_RC feature_type;
  BITCODE_H feature;
  BITCODE_T feature_handle;
  BITCODE_RC feature_flag;
  BITCODE_B unknown_r2;
  BITCODE_B unknown_r1;
  BITCODE_B unknown_68;
  BITCODE_BL type;
  BITCODE_BL num_available_props;
  BITCODE_BL *available_props;
  BITCODE_BL num_components_r1;
  Dwg_AECCLabeling_components_r1 *components_r1;
  BITCODE_BL num_sub_labelings;
  Dwg_AECCLabeling_sub_labelings *sub_labelings;
  BITCODE_BL num_viewport_components;
  Dwg_AECCLabeling_viewport_components *viewport_components;
} Dwg_AECCLabeling;

typedef struct _dwg_AECCImpLabeling_label_items
{
  Dwg_AECCLabeling item;
} Dwg_AECCImpLabeling_label_items;

typedef struct _dwg_AECCImpLabeling_parameters_r1
{
  BITCODE_BL id;
  BITCODE_B has_value;
  Dwg_AECCVariant value;
} Dwg_AECCImpLabeling_parameters_r1;

/* AeccImpLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpLabeling
{
  Dwg_AECCImpEnt base;
  BITCODE_H base_entity_r1;
  BITCODE_H unknown_128;
  Dwg_AECCXRefHeader base_entity;
  BITCODE_H label_style;
  BITCODE_BL unknown_180;
  BITCODE_B is_multy_point;
  BITCODE_BL unknown_208;
  BITCODE_BL num_label_items;
  Dwg_AECCImpLabeling_label_items *label_items;
  BITCODE_BL num_unknown_1a0;
  BITCODE_BL *unknown_1a0;
  BITCODE_BL type;
  BITCODE_BL num_parameters_r1;
  Dwg_AECCImpLabeling_parameters_r1 *parameters_r1;
  BITCODE_BL num_unknown_1d8;
  BITCODE_BL *unknown_1d8;
  BITCODE_BL dim_type;
  BITCODE_BD dim_value;
  BITCODE_BD weeding;
  BITCODE_BL stagger_type;
  BITCODE_BD stagger_line_height;
  BITCODE_BD unknown_220;
} Dwg_AECCImpLabeling;

/* AeccImpAutoFeatureLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAutoFeatureLabeling
{
  Dwg_AECCImpLabeling base;
  BITCODE_B unknown_270;
  BITCODE_B is_use_start_value;
  BITCODE_B is_use_end_value;
  BITCODE_BD real_start_value;
  BITCODE_BD real_end_value;
} Dwg_AECCImpAutoFeatureLabeling;

/* AeccImpAlignmentLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
} Dwg_AECCImpAlignmentLabeling;

/* AeccImpAlignmentCantLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentCantLabeling
{
  Dwg_AECCImpAlignmentLabeling base;
  BITCODE_BL num_geometry_point_types;
  BITCODE_BL *geometry_point_types;
} Dwg_AECCImpAlignmentCantLabeling;

/* AeccImpLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpLabel
{
  Dwg_AECCImpLabeling base;
  BITCODE_3BD location;
  BITCODE_B unknown_288;
} Dwg_AECCImpLabel;

/* AeccImpFeatureLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpFeatureLabel
{
  Dwg_AECCImpLabel base;
} Dwg_AECCImpFeatureLabel;

/* AeccImpAlignmentCurveLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentCurveLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpAlignmentCurveLabel;

/* AeccImpAlignmentDesignSpeedLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentDesignSpeedLabeling
{
  Dwg_AECCImpAlignmentLabeling base;
} Dwg_AECCImpAlignmentDesignSpeedLabeling;

/* AeccImpAlignmentGeomPointLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentGeomPointLabeling
{
  Dwg_AECCImpAlignmentLabeling base;
  BITCODE_BL num_geometry_point_types;
  BITCODE_BL *geometry_point_types;
} Dwg_AECCImpAlignmentGeomPointLabeling;

/* AeccImpAlignmentIndexedPILabel (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentIndexedPILabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpAlignmentIndexedPILabel;

/* AeccImpAlignmentStationLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentStationLabeling
{
  Dwg_AECCImpAlignmentLabeling base;
  BITCODE_BD increment;
} Dwg_AECCImpAlignmentStationLabeling;

/* AeccImpAlignmentMinorStationLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentMinorStationLabeling
{
  Dwg_AECCImpAlignmentStationLabeling base;
  BITCODE_H major_labeling;
} Dwg_AECCImpAlignmentMinorStationLabeling;

/* AeccImpAlignmentPILabel (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentPILabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpAlignmentPILabel;

/* AeccImpAlignmentPILabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentPILabeling
{
  Dwg_AECCImpAlignmentLabeling base;
} Dwg_AECCImpAlignmentPILabeling;

/* AeccImpAlignmentSpiralLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentSpiralLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpAlignmentSpiralLabel;

/* AeccImpAlignmentStaEquLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentStaEquLabeling
{
  Dwg_AECCImpAlignmentLabeling base;
} Dwg_AECCImpAlignmentStaEquLabeling;

/* AeccImpAlignmentSuperelevationLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentSuperelevationLabeling
{
  Dwg_AECCImpAlignmentLabeling base;
  BITCODE_BL num_geometry_point_types;
  BITCODE_BL *geometry_point_types;
} Dwg_AECCImpAlignmentSuperelevationLabeling;

/* AECCSmartReferenceTables (AecBase.tx) */
typedef struct _dwg_AECCSmartReferenceTables
{
  BITCODE_RC type;
  BITCODE_H soft_target;
  BITCODE_H target;
  BITCODE_RC flag;
  BITCODE_T handle;
  BITCODE_H path;
} Dwg_AECCSmartReferenceTables;

/* AECCImpScheduleTable_AlignmentSegmentLabelData (AecBase.tx) */
typedef struct _dwg_AECCImpScheduleTable_AlignmentSegmentLabelData
{
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_30;
  BITCODE_B unknown_0;
  Dwg_AECCVariantArray unknown_8;
  BITCODE_RC unknown_20;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
  BITCODE_BL unknown_3c;
  BITCODE_BL unknown_40;
} Dwg_AECCImpScheduleTable_AlignmentSegmentLabelData;

typedef struct _dwg_AECCMatrix3dBinary_entries
{
  BITCODE_RD value;
} Dwg_AECCMatrix3dBinary_entries;

/* AECCMatrix3dBinary (AecBase.tx) */
typedef struct _dwg_AECCMatrix3dBinary
{
  Dwg_AECCMatrix3dBinary_entries *entries;
} Dwg_AECCMatrix3dBinary;

typedef struct _dwg_AECCImpScheduleTable_Alignment_entities
{
  Dwg_AECCSmartReferenceTables entity;
} Dwg_AECCImpScheduleTable_Alignment_entities;

typedef struct _dwg_AECCImpScheduleTable_Alignment_labels
{
  BITCODE_B unknown_0;
  BITCODE_H label;
} Dwg_AECCImpScheduleTable_Alignment_labels;

typedef struct _dwg_AECCImpScheduleTable_Alignment_segment_labels
{
  Dwg_AECCImpScheduleTable_AlignmentSegmentLabelData data_r1;
  BITCODE_B unknown_0;
  BITCODE_H label;
} Dwg_AECCImpScheduleTable_Alignment_segment_labels;

typedef struct _dwg_AECCImpScheduleTable_Alignment_labels_3
{
  BITCODE_B unknown_0;
  BITCODE_H label;
} Dwg_AECCImpScheduleTable_Alignment_labels_3;

typedef struct _dwg_AECCImpScheduleTable_Alignment_entity_data
{
  BITCODE_BL type;
  BITCODE_BL num_ids;
  BITCODE_BL *ids;
  BITCODE_BL num_labels;
  Dwg_AECCImpScheduleTable_Alignment_labels *labels;
  BITCODE_BL num_segment_labels;
  Dwg_AECCImpScheduleTable_Alignment_segment_labels *segment_labels;
  BITCODE_BL num_labels_3;
  Dwg_AECCImpScheduleTable_Alignment_labels_3 *labels_3;
} Dwg_AECCImpScheduleTable_Alignment_entity_data;

/* AECCImpScheduleTable_Alignment (AecBase.tx) */
typedef struct _dwg_AECCImpScheduleTable_Alignment
{
  Dwg_AECCImpEnt base;
  BITCODE_H self_id;
  BITCODE_H table_style;
  BITCODE_H next_table;
  BITCODE_H prev_table;
  BITCODE_B prev_table_is_null; /* prev_table is null */
  BITCODE_BL num_entities;
  Dwg_AECCImpScheduleTable_Alignment_entities *entities;
  Dwg_AECCImpScheduleTable_Alignment_entity_data *entity_data;
  BITCODE_3BD table_origin;
  BITCODE_BL rows_limit;
  BITCODE_BL starting_row;
  BITCODE_B is_static_mode;
  BITCODE_B is_tile_across;
  BITCODE_BL tables_limit;
  BITCODE_BD offset;
  Dwg_AECCMatrix3dBinary table_ucs;
  Dwg_AECCMatrix3dBinary unknown_210;
} Dwg_AECCImpScheduleTable_Alignment;

/* AeccImpAlignmentTable (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentTable
{
  Dwg_AECCImpScheduleTable_Alignment base;
  BITCODE_BL type;
} Dwg_AECCImpAlignmentTable;

/* AeccImpAlignmentTangentLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentTangentLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpAlignmentTangentLabel;

/* AeccImpAlignmentVAGeomPointLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpAlignmentVAGeomPointLabeling
{
  Dwg_AECCImpAlignmentLabeling base;
  BITCODE_H profile;
  Dwg_AECCXRefHeader profile_ref;
  BITCODE_BL num_geometry_point_types;
  BITCODE_BL *geometry_point_types;
} Dwg_AECCImpAlignmentVAGeomPointLabeling;

typedef struct _dwg_AECCImpPointGroup_points
{
  BITCODE_RL id;
} Dwg_AECCImpPointGroup_points;

/* AeccImpPointGroup (AeccLand.tx) */
typedef struct _dwg_AECCImpPointGroup
{
  Dwg_AECCImpEnt base;
  BITCODE_BS flags;
  BITCODE_BL priority;
  BITCODE_BL point_count;
  Dwg_AECCImpPointGroup_points *points;
  BITCODE_B unknown_160;
  BITCODE_B unknown_161;
  BITCODE_BL unknown_164;
  BITCODE_BD unknown_168;
  BITCODE_BD unknown_170;
  BITCODE_BD min_point_elevation;
  BITCODE_BD unknown_180;
  BITCODE_BD unknown_188;
  BITCODE_BD max_point_elevation;
  BITCODE_BD point_group_elevation;
  Dwg_AECCSmartString raw_description;
  Dwg_AECCSmartString unknown_1a8;
  BITCODE_RC unknown_1b0;
  BITCODE_RC unknown_1b1;
  BITCODE_RC unknown_1b2;
  BITCODE_RC unknown_1b2_90;
  BITCODE_H label_style;
  BITCODE_H point_style;
  BITCODE_H query_statement;
  BITCODE_H own_query_statement;
  BITCODE_H own_points_node;
  BITCODE_H own_point_groups_node;
  BITCODE_H points_node;
  BITCODE_H point_groups_node;
  BITCODE_H settings_node;
  BITCODE_H point_elevation_ext_data_ref;
  BITCODE_H raw_description_ext_data_ref;
} Dwg_AECCImpPointGroup;

/* AeccImpAllPointsGroup (AeccLand.tx) */
typedef struct _dwg_AECCImpAllPointsGroup
{
  Dwg_AECCImpPointGroup base;
} Dwg_AECCImpAllPointsGroup;

/* AeccImpGeo_aec (AeccvBase.tx) */
typedef struct _dwg_AECCImpGeo_aec
{
  Dwg_AECCImpEnt base;
} Dwg_AECCImpGeo_aec;

/* AeccImpGeo (AeccvBase.tx) */
typedef struct _dwg_AECCImpGeo
{
  Dwg_AECCImpGeo_aec base;
  Dwg_AEC_ECS transform;
  BITCODE_H unknown_190;
} Dwg_AECCImpGeo;

/* AECCPressurePartConnection (AeccPressurePipes.tx) */
typedef struct _dwg_AECCPressurePartConnection
{
  BITCODE_BL unknown_18;
  BITCODE_3BD location;
  BITCODE_3BD direction;
  BITCODE_BD engagement_length;
  BITCODE_H connected_entity;
  BITCODE_BL unknown_60;
  BITCODE_BD diameter_outside;
  BITCODE_BD nominal_diameter;
  BITCODE_BD thickness;
  BITCODE_BD allowable_deflection;
  BITCODE_T joint_end_type;
  BITCODE_T outside_diameter_units;
  BITCODE_T nominal_diameter_units;
  BITCODE_T engagement_length_units;
  BITCODE_T thickness_units;
  BITCODE_T deflection_unit;
} Dwg_AECCPressurePartConnection;

typedef struct _dwg_AECCImpPressurePart_connections
{
  Dwg_AECCPressurePartConnection connection;
} Dwg_AECCImpPressurePart_connections;

typedef struct _dwg_AECCImpPressurePart_unknown_1b8
{
  BITCODE_3BD unknown_0;
  BITCODE_T unknown_18;
  BITCODE_T unknown_20;
  BITCODE_BL unknown_28;
  BITCODE_BL num_unknown_30;
  BITCODE_H *unknown_30;
} Dwg_AECCImpPressurePart_unknown_1b8;

/* AeccImpPressurePart (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePart
{
  Dwg_AECCImpGeo base;
  BITCODE_H network_part_def;
  BITCODE_H style;
  BITCODE_BL num_connections;
  Dwg_AECCImpPressurePart_connections *connections;
  BITCODE_BL num_graphs;
  BITCODE_H *graphs;
  BITCODE_H unknown_1e8;
  BITCODE_BL num_unknown_1b8;
  Dwg_AECCImpPressurePart_unknown_1b8 *unknown_1b8;
  Dwg_AEC_ECS transform;
} Dwg_AECCImpPressurePart;

/* AeccImpAppurtenance (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpAppurtenance
{
  Dwg_AECCImpPressurePart base;
} Dwg_AECCImpAppurtenance;

/* AeccImpPressurePartLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePartLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpPressurePartLabel;

/* AECCImpAppurtenanceLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpAppurtenanceLabel
{
  Dwg_AECCImpPressurePartLabel base;
} Dwg_AECCImpAppurtenanceLabel;

/* AeccImpPressurePartProfileLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePartProfileLabel
{
  Dwg_AECCImpFeatureLabel base;
  Dwg_AECCXRefHeader graph_xref;
} Dwg_AECCImpPressurePartProfileLabel;

/* AeccImpAppurtenanceProfileLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpAppurtenanceProfileLabel
{
  Dwg_AECCImpPressurePartProfileLabel base;
} Dwg_AECCImpAppurtenanceProfileLabel;

typedef struct _dwg_AECCImpAssembly_offset_nodes
{
  Dwg_AECCAssemblyOffsetNode node;
} Dwg_AECCImpAssembly_offset_nodes;

/* AeccImpAssembly (AeccRoadway.tx) */
typedef struct _dwg_AECCImpAssembly
{
  Dwg_AECCImpGeo base;
  BITCODE_H assembly_style;
  BITCODE_T unknown_1a8;
  Dwg_AECCAssemblyOffsetNode base_node;
  BITCODE_BL num_offset_nodes;
  Dwg_AECCImpAssembly_offset_nodes *offset_nodes;
  BITCODE_H unknown_1d0;
  BITCODE_BL unknown_1d8;
  BITCODE_T unknown_1e0;
  BITCODE_BL unknown_1e8;
  BITCODE_BL unknown_1ec;
  BITCODE_B unknown_1f4;
  BITCODE_BL assembly_type;
} Dwg_AECCImpAssembly;

typedef struct _dwg_AECCImpFeatureLine_graph_profile_projections
{
  Dwg_AECCProjectionInfo item;
} Dwg_AECCImpFeatureLine_graph_profile_projections;

typedef struct _dwg_AECCImpFeatureLine_section_crossings
{
  Dwg_AECCProjectionInfo item;
} Dwg_AECCImpFeatureLine_section_crossings;

/* AeccImpFeatureLine (AeccLand.tx) */
typedef struct _dwg_AECCImpFeatureLine
{
  Dwg_AECCImpFeature base;
  BITCODE_H feature_line_style;
  BITCODE_T feature_line_name;
  BITCODE_B has_projections;
  BITCODE_BL num_graph_profile_projections;
  Dwg_AECCImpFeatureLine_graph_profile_projections *graph_profile_projections;
  BITCODE_BL num_section_crossings;
  Dwg_AECCImpFeatureLine_section_crossings *section_crossings;
} Dwg_AECCImpFeatureLine;

/* AeccImpAutoCorridorFeatureLine (AeccLand.tx) */
typedef struct _dwg_AECCImpAutoCorridorFeatureLine
{
  Dwg_AECCImpFeatureLine base;
  BITCODE_H corridor_id;
  BITCODE_H style_id;
  BITCODE_T unknown_1c0;
  BITCODE_TF guid;
  BITCODE_BL unknown_1d0;
  BITCODE_BL unknown_1d4;
  BITCODE_BL unknown_1d8;
  BITCODE_BD unknown_1e0;
  BITCODE_BD unknown_1e8;
  BITCODE_BD unknown_1f0;
  BITCODE_BD unknown_1f8;
  BITCODE_BD unknown_200;
  BITCODE_BD unknown_208;
} Dwg_AECCImpAutoCorridorFeatureLine;

/* AeccImpAutoFeatureLine (AeccLand.tx) */
typedef struct _dwg_AECCImpAutoFeatureLine
{
  Dwg_AECCImpFeatureLine base;
  BITCODE_H unknown_1b0;
  BITCODE_H unknown_1b8;
  BITCODE_BL unknown_1c0;
  BITCODE_BD unknown_1c8;
  BITCODE_B unknown_1e8;
  BITCODE_B unknown_1e9;
  BITCODE_BD unknown_1d0;
  BITCODE_B unknown_1ea;
  BITCODE_BD unknown_1d8;
  BITCODE_B unknown_1eb;
  BITCODE_BD unknown_1e0;
} Dwg_AECCImpAutoFeatureLine;

typedef struct _dwg_AECCImpBuildingSite_rows
{
  BITCODE_BL key;
  BITCODE_H value;
} Dwg_AECCImpBuildingSite_rows;

typedef struct _dwg_AECCImpBuildingSite_attribute_tables
{
  BITCODE_BL id;
  BITCODE_T name;
  BITCODE_T class_name;
  BITCODE_BL num_rows;
  BITCODE_B class_name_is_class_AeccAttributeTable_int_class_AcDbHardPointerId_; /* class_name is "class AeccAttributeTable<int,class AcDbHardPointerId>" */
  Dwg_AECCImpBuildingSite_rows *rows;
} Dwg_AECCImpBuildingSite_attribute_tables;

/* AeccImpBuildingSite (AeccBuildingSite.dbx) */
typedef struct _dwg_AECCImpBuildingSite
{
  Dwg_AECImpMvBlockRef base;
  BITCODE_BS c3d_version;
  Dwg_AECCVariantArray properties;
  BITCODE_B has_attribute_tables;
  BITCODE_BL num_attribute_tables;
  Dwg_AECCImpBuildingSite_attribute_tables *attribute_tables;
  BITCODE_H unknown_288;
} Dwg_AECCImpBuildingSite;

/* AeccImpProfileBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpProfileBandLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
  BITCODE_BL band_number;
} Dwg_AECCImpProfileBandLabeling;

/* AeccImpCantBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpCantBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpCantBandLabeling;

/* AeccImpCantDiagram (AeccLand.tx) */
typedef struct _dwg_AECCImpCantDiagram
{
  Dwg_AECCImpEnt base;
  BITCODE_H alignment;
  BITCODE_H graph_style_cant;
  BITCODE_3BD unknown_138;
  BITCODE_BL unknown_150;
  BITCODE_BD start_station;
  BITCODE_BD end_station;
} Dwg_AECCImpCantDiagram;

typedef struct _dwg_AECCImpCatchmentArea_Tc_flow_datas
{
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BL type;
  BITCODE_BD sheet_20;
  BITCODE_BD sheet_28;
  BITCODE_BL shallow_20;
  BITCODE_BD channel_20;
  BITCODE_BD channel_28;
  BITCODE_BD channel_30;
} Dwg_AECCImpCatchmentArea_Tc_flow_datas;

/* AECCImpCatchmentArea_Tc (AecBase.tx) */
typedef struct _dwg_AECCImpCatchmentArea_Tc
{
  BITCODE_BL type;
  BITCODE_BL num_flow_datas;
  Dwg_AECCImpCatchmentArea_Tc_flow_datas *flow_datas;
  BITCODE_BD time_of_concentration;
} Dwg_AECCImpCatchmentArea_Tc;

typedef struct _dwg_AECCImpCatchmentArea_flow_datas
{
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BL type;
  BITCODE_BD sheet_20;
  BITCODE_BD sheet_28;
  BITCODE_BL shallow_20;
  BITCODE_BD channel_20;
  BITCODE_BD channel_28;
  BITCODE_BD channel_30;
} Dwg_AECCImpCatchmentArea_flow_datas;

typedef struct _dwg_AECCImpCatchmentArea_tcs
{
  Dwg_AECCImpCatchmentArea_Tc tc;
} Dwg_AECCImpCatchmentArea_tcs;

/* AeccImpCatchmentArea (AeccHydrology.dbx) */
typedef struct _dwg_AECCImpCatchmentArea
{
  Dwg_AECCImpEnt base;
  BITCODE_H unknown_198;
  BITCODE_H unknown_180_r1;
  BITCODE_H unknown_180;
  BITCODE_H unknown_188;
  BITCODE_H unused_1;
  BITCODE_H unused_2;
  BITCODE_H unknown_190;
  BITCODE_BL tc_type;
  BITCODE_BL num_flow_datas;
  Dwg_AECCImpCatchmentArea_flow_datas *flow_datas;
  BITCODE_BL tc_method;
  BITCODE_BL num_tcs;
  Dwg_AECCImpCatchmentArea_tcs *tcs;
  BITCODE_BL num_unknown_points_1;
  BITCODE_3BD *unknown_points_1;
  BITCODE_BL num_unknown_points_2;
  BITCODE_3BD *unknown_points_2;
  BITCODE_RC unknown_rc1;
  BITCODE_BL unknown_bl;
  BITCODE_BD unknown_bd1;
  BITCODE_RC unknown_rc2;
  BITCODE_BD unknown_bd2;
  BITCODE_BD unknown_bd3;
  BITCODE_BD unknown_bd4;
} Dwg_AECCImpCatchmentArea;

/* AeccImpCatchmentAreaLabel (AeccHydrology.dbx) */
typedef struct _dwg_AECCImpCatchmentAreaLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpCatchmentAreaLabel;

/* AeccImpCogoBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpCogoBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpCogoBandLabeling;

typedef struct _dwg_AECCImpCorridor_SurfaceData_link_codes
{
  BITCODE_T code;
  BITCODE_B unknown_8;
} Dwg_AECCImpCorridor_SurfaceData_link_codes;

typedef struct _dwg_AECCImpCorridor_SurfaceData_unknown_60
{
  BITCODE_T code;
  BITCODE_B unknown_8;
} Dwg_AECCImpCorridor_SurfaceData_unknown_60;

typedef struct _dwg_AECCImpCorridor_SurfaceData_feature_line_codes
{
  BITCODE_T code;
  BITCODE_B unknown_8;
} Dwg_AECCImpCorridor_SurfaceData_feature_line_codes;

/* AECCImpCorridor_SurfaceData (AecBase.tx) */
typedef struct _dwg_AECCImpCorridor_SurfaceData
{
  BITCODE_TF guid;
  BITCODE_H surface;
  BITCODE_B has_surface;
  BITCODE_T unknown_20;
  BITCODE_B unknown_28;
  BITCODE_B unknown_29;
  BITCODE_H unknown_30;
  BITCODE_H unknown_38;
  BITCODE_H material;
  BITCODE_BL num_link_codes;
  Dwg_AECCImpCorridor_SurfaceData_link_codes *link_codes;
  BITCODE_BL num_unknown_60;
  Dwg_AECCImpCorridor_SurfaceData_unknown_60 *unknown_60;
  BITCODE_BL num_feature_line_codes;
  Dwg_AECCImpCorridor_SurfaceData_feature_line_codes *feature_line_codes;
  BITCODE_BL unknown_90;
} Dwg_AECCImpCorridor_SurfaceData;

/* AECCImpCorridor_DatumDef (AecBase.tx) */
typedef struct _dwg_AECCImpCorridor_DatumDef
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_T unknown_8;
  BITCODE_B unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_B unknown_28;
  BITCODE_B unknown_29;
  BITCODE_B unknown_2a;
  BITCODE_H unknown_30;
  BITCODE_TF unknown_38;
  BITCODE_T unknown_40;
} Dwg_AECCImpCorridor_DatumDef;

typedef struct _dwg_AECCImpCorridor_Datum2_defs
{
  Dwg_AECCImpCorridor_DatumDef definition;
} Dwg_AECCImpCorridor_Datum2_defs;

/* AECCImpCorridor_Datum2 (AecBase.tx) */
typedef struct _dwg_AECCImpCorridor_Datum2
{
  BITCODE_T unknown_0;
  BITCODE_T unknown_8;
  BITCODE_H material;
  BITCODE_BL type;
  BITCODE_BL num_defs;
  Dwg_AECCImpCorridor_Datum2_defs *defs;
  BITCODE_BL num_points;
  BITCODE_3BD *points;
} Dwg_AECCImpCorridor_Datum2;

typedef struct _dwg_AECCImpCorridor_Datum_items
{
  Dwg_AECCImpCorridor_Datum2 item;
} Dwg_AECCImpCorridor_Datum_items;

/* AECCImpCorridor_Datum (AecBase.tx) */
typedef struct _dwg_AECCImpCorridor_Datum
{
  BITCODE_T unknown_0;
  BITCODE_BL num_items;
  Dwg_AECCImpCorridor_Datum_items *items;
} Dwg_AECCImpCorridor_Datum;

typedef struct _dwg_AECCImpCorridor_feature_styles
{
  Dwg_AECCCorridorFeatureStyle feature_style;
} Dwg_AECCImpCorridor_feature_styles;

typedef struct _dwg_AECCImpCorridor_surfaces
{
  Dwg_AECCImpCorridor_SurfaceData surface;
} Dwg_AECCImpCorridor_surfaces;

typedef struct _dwg_AECCImpCorridor_datums
{
  Dwg_AECCImpCorridor_Datum datum;
} Dwg_AECCImpCorridor_datums;

typedef struct _dwg_AECCImpCorridor_slope_patterns
{
  Dwg_AECCCorridorSlopePattern pattern;
} Dwg_AECCImpCorridor_slope_patterns;

typedef struct _dwg_AECCImpCorridor_baselines
{
  Dwg_AECCCorridorBaseline baseline;
} Dwg_AECCImpCorridor_baselines;

typedef struct _dwg_AECCImpCorridor_alignment_datums_r1
{
  BITCODE_BD unknown_a;
  BITCODE_BD unknown_b;
  BITCODE_2RD unknown_c;
  BITCODE_2RD unknown_d;
  BITCODE_H unknown_e;
} Dwg_AECCImpCorridor_alignment_datums_r1;

typedef struct _dwg_AECCImpCorridor_items
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_2RD unknown_10;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_B unknown_30;
  BITCODE_B unknown_31;
  BITCODE_B unknown_32;
} Dwg_AECCImpCorridor_items;

typedef struct _dwg_AECCImpCorridor_alignment_datums
{
  BITCODE_H alignment;
  BITCODE_BL num_items;
  Dwg_AECCImpCorridor_items *items;
} Dwg_AECCImpCorridor_alignment_datums;

typedef struct _dwg_AECCImpCorridor_unknown_230
{
  BITCODE_3BD unknown_0;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_H unknown_28;
} Dwg_AECCImpCorridor_unknown_230;

/* AeccImpCorridor (AeccRoadway.tx) */
typedef struct _dwg_AECCImpCorridor
{
  Dwg_AECCImpEnt base;
  BITCODE_H style;
  BITCODE_H code_set_style_id;
  BITCODE_BL unknown_138;
  BITCODE_BL unknown_13c;
  BITCODE_BL unknown_140;
  BITCODE_B unknown_144;
  BITCODE_BL unknown_148;
  BITCODE_BL num_feature_styles;
  Dwg_AECCImpCorridor_feature_styles *feature_styles;
  BITCODE_BL num_surfaces;
  Dwg_AECCImpCorridor_surfaces *surfaces;
  BITCODE_BD unknown_180;
  BITCODE_BL num_datums;
  Dwg_AECCImpCorridor_datums *datums;
  BITCODE_BL num_slope_patterns;
  Dwg_AECCImpCorridor_slope_patterns *slope_patterns;
  BITCODE_B unknown_1a0;
  BITCODE_B unknown_1a1;
  BITCODE_BL num_unknown_1b0;
  BITCODE_H *unknown_1b0;
  BITCODE_BL unknown_1a4;
  BITCODE_BL num_baselines;
  Dwg_AECCImpCorridor_baselines *baselines;
  BITCODE_3BD unknown_1e8;
  BITCODE_3BD unknown_200;
  BITCODE_BL unknown_1a8;
  BITCODE_BL num_alignment_datums;
  Dwg_AECCImpCorridor_alignment_datums_r1 *alignment_datums_r1;
  Dwg_AECCImpCorridor_alignment_datums *alignment_datums;
  BITCODE_BL num_unknown_230;
  Dwg_AECCImpCorridor_unknown_230 *unknown_230;
} Dwg_AECCImpCorridor;

/* AeccImpPartProfileLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPartProfileLabel
{
  Dwg_AECCImpFeatureLabel base;
  BITCODE_H graph;
  Dwg_AECCXRefHeader graph_xref;
} Dwg_AECCImpPartProfileLabel;

/* AeccImpPipeProfileLabelBase (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPipeProfileLabelBase
{
  Dwg_AECCImpPartProfileLabel base;
} Dwg_AECCImpPipeProfileLabelBase;

/* AeccImpCrossingPipeProfileLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpCrossingPipeProfileLabel
{
  Dwg_AECCImpPipeProfileLabelBase base;
} Dwg_AECCImpCrossingPipeProfileLabel;

/* AeccImpPressurePipeProfileLabelBase (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePipeProfileLabelBase
{
  Dwg_AECCImpPressurePartProfileLabel base;
} Dwg_AECCImpPressurePipeProfileLabelBase;

/* AeccImpCrossingPressurePipeProfileLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpCrossingPressurePipeProfileLabel
{
  Dwg_AECCImpPressurePipeProfileLabelBase base;
} Dwg_AECCImpCrossingPressurePipeProfileLabel;

typedef struct _dwg_AECCImpScheduleTable_entities
{
  Dwg_AECCSmartReferenceTables entity;
} Dwg_AECCImpScheduleTable_entities;

typedef struct _dwg_AECCImpScheduleTable_labels
{
  Dwg_AECCFeatureLabelTraits traits;
} Dwg_AECCImpScheduleTable_labels;

typedef struct _dwg_AECCImpScheduleTable_segment_labels
{
  Dwg_AECCImpScheduleTable_AlignmentSegmentLabelData data_r1;
  BITCODE_B unknown_0;
  BITCODE_H label;
} Dwg_AECCImpScheduleTable_segment_labels;

typedef struct _dwg_AECCImpScheduleTable_labels_3
{
  BITCODE_B unknown_0;
} Dwg_AECCImpScheduleTable_labels_3;

typedef struct _dwg_AECCImpScheduleTable_entity_data
{
  BITCODE_BL type;
  BITCODE_BL num_ids;
  BITCODE_BL *ids;
  BITCODE_BL num_labels;
  Dwg_AECCImpScheduleTable_labels *labels;
  BITCODE_BL num_segment_labels;
  Dwg_AECCImpScheduleTable_segment_labels *segment_labels;
  BITCODE_BL num_labels_3;
  Dwg_AECCImpScheduleTable_labels_3 *labels_3;
} Dwg_AECCImpScheduleTable_entity_data;

/* AeccImpScheduleTable (AeccLand.tx) */
typedef struct _dwg_AECCImpScheduleTable
{
  Dwg_AECCImpEnt base;
  BITCODE_H self_id;
  BITCODE_H table_style;
  BITCODE_H next_table;
  BITCODE_H prev_table;
  BITCODE_B prev_table_is_null; /* prev_table is null */
  BITCODE_BL num_entities;
  Dwg_AECCImpScheduleTable_entities *entities;
  Dwg_AECCImpScheduleTable_entity_data *entity_data;
  BITCODE_3BD table_origin;
  BITCODE_BL rows_limit;
  BITCODE_BL starting_row;
  BITCODE_B is_static_mode;
  BITCODE_B is_tile_across;
  BITCODE_BL tables_limit;
  BITCODE_BD offset;
  Dwg_AECCMatrix3dBinary table_ucs;
  Dwg_AECCMatrix3dBinary unknown_210;
} Dwg_AECCImpScheduleTable;

/* AeccImpCurveScheduleTable (AeccLand.tx) */
typedef struct _dwg_AECCImpCurveScheduleTable
{
  Dwg_AECCImpScheduleTable base;
} Dwg_AECCImpCurveScheduleTable;

/* AeccImpDictRecord (AeccvBase.tx) */
typedef struct _dwg_AECCImpDictRecord
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS c3d_version;
} Dwg_AECCImpDictRecord;

/* AeccImpDistanceBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpDistanceBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpDistanceBandLabeling;

typedef struct _dwg_AECCImpFace_vertices
{
  BITCODE_BL unknown_bl;
  BITCODE_BL id;
  BITCODE_3BD point;
  BITCODE_BL type;
  BITCODE_BL num_ids;
  BITCODE_BL *ids;
} Dwg_AECCImpFace_vertices;

typedef struct _dwg_AECCImpFace_style_references
{
  BITCODE_H unknown_0;
  BITCODE_BL unknown_8;
} Dwg_AECCImpFace_style_references;

typedef struct _dwg_AECCImpFace_obsolete_labels
{
  BITCODE_BD unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_B unknown_c;
  BITCODE_RC unknown_d;
  BITCODE_H unknown_10;
  BITCODE_3BD unknown_18;
  BITCODE_3BD unknown_30;
} Dwg_AECCImpFace_obsolete_labels;

/* AeccImpFace (AeccLand.tx) */
typedef struct _dwg_AECCImpFace
{
  Dwg_AECCImpEnt base;
  BITCODE_BL parcel_number;
  BITCODE_3BD unknown_130;
  BITCODE_3BD unknown_148;
  BITCODE_BL flags;
  BITCODE_H parcel_node;
  BITCODE_H feature_style;
  BITCODE_BL num_vertices;
  Dwg_AECCImpFace_vertices *vertices;
  BITCODE_BL unknown_190;
  BITCODE_H face_style;
  BITCODE_H label_style;
  BITCODE_BL num_styles;
  BITCODE_H *styles;
  BITCODE_BL num_style_references;
  Dwg_AECCImpFace_style_references *style_references;
  BITCODE_BL num_obsolete_labels;
  Dwg_AECCImpFace_obsolete_labels *obsolete_labels;
} Dwg_AECCImpFace;

/* AeccImpFaceScheduleTable (AeccLand.tx) */
typedef struct _dwg_AECCImpFaceScheduleTable
{
  Dwg_AECCImpScheduleTable base;
} Dwg_AECCImpFaceScheduleTable;

/* AeccImpFitting (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpFitting
{
  Dwg_AECCImpPressurePart base;
  BITCODE_B unknown_278;
  BITCODE_BD unknown_280;
  BITCODE_3BD unknown_288;
} Dwg_AECCImpFitting;

/* AECCImpFittingLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpFittingLabel
{
  Dwg_AECCImpPressurePartLabel base;
} Dwg_AECCImpFittingLabel;

/* AeccImpFittingProfileLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpFittingProfileLabel
{
  Dwg_AECCImpPressurePartProfileLabel base;
} Dwg_AECCImpFittingProfileLabel;

/* AeccImpFlowSegmentLabel (AeccHydrology.dbx) */
typedef struct _dwg_AECCImpFlowSegmentLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpFlowSegmentLabel;

/* AeccImpGeneralLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpGeneralLabel
{
  Dwg_AECCImpLabel base;
  BITCODE_BL num_unknown_290;
  BITCODE_BL *unknown_290;
  BITCODE_BL num_unknown_2a8;
  BITCODE_BL *unknown_2a8;
} Dwg_AECCImpGeneralLabel;

/* AeccImpGrading (AeccLand.tx) */
typedef struct _dwg_AECCImpGrading
{
  Dwg_AECCImpFace base;
  BITCODE_BL type;
  BITCODE_BL source_line_id;
  BITCODE_H unknown_200;
  BITCODE_BL unknown_208;
  BITCODE_BL id;
} Dwg_AECCImpGrading;

/* AECCImpGraphLine (AeccLand.tx) */
typedef struct _dwg_AECCImpGraphLine
{
  BITCODE_H graph_line;
  BITCODE_B is_visible;
  BITCODE_B unknown_21;
  BITCODE_B is_style_overriden;
  BITCODE_B unknown_23;
  BITCODE_H graph_line_style;
  BITCODE_H unknown_30;
  BITCODE_B unknown_38;
} Dwg_AECCImpGraphLine;

typedef struct _dwg_AECCImpGraph_graph_lines
{
  Dwg_AECCImpGraphLine line;
} Dwg_AECCImpGraph_graph_lines;

typedef struct _dwg_AECCImpGraph_bands
{
  BITCODE_B unused;
} Dwg_AECCImpGraph_bands;

typedef struct _dwg_AECCImpGraph_parts
{
  Dwg_AECCGraphGridComp part;
} Dwg_AECCImpGraph_parts;

typedef struct _dwg_AECCImpGraph_major_station_labels
{
  Dwg_AECCAlignmentMajorStationLabel item;
} Dwg_AECCImpGraph_major_station_labels;

typedef struct _dwg_AECCImpGraph_minor_station_labels
{
  Dwg_AECCAlignmentMinorStationLabel item;
} Dwg_AECCImpGraph_minor_station_labels;

typedef struct _dwg_AECCImpGraph_geometry_point_labels
{
  Dwg_AECCAlignmentGeometryPointLabel item;
} Dwg_AECCImpGraph_geometry_point_labels;

typedef struct _dwg_AECCImpGraph_unknown_bl6
{
  BITCODE_BL value;
} Dwg_AECCImpGraph_unknown_bl6;

typedef struct _dwg_AECCImpGraph_unknown_50
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraph_unknown_50;

typedef struct _dwg_AECCImpGraph_unknown_68
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraph_unknown_68;

typedef struct _dwg_AECCImpGraph_unknown_80
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraph_unknown_80;

typedef struct _dwg_AECCImpGraph_unknown_98
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraph_unknown_98;

typedef struct _dwg_AECCImpGraph_label_infos
{
  BITCODE_H unknown_0;
  BITCODE_BL num_major_station_labels;
  Dwg_AECCImpGraph_major_station_labels *major_station_labels;
  BITCODE_BL num_minor_station_labels;
  Dwg_AECCImpGraph_minor_station_labels *minor_station_labels;
  BITCODE_BL num_geometry_point_labels;
  Dwg_AECCImpGraph_geometry_point_labels *geometry_point_labels;
  Dwg_AECCImpGraph_unknown_bl6 *unknown_bl6;
  BITCODE_BL num_unknown_50;
  Dwg_AECCImpGraph_unknown_50 *unknown_50;
  BITCODE_BL unknown_bl7;
  BITCODE_BL unknown_bl8;
  BITCODE_BL num_unknown_68;
  Dwg_AECCImpGraph_unknown_68 *unknown_68;
  BITCODE_BL num_unknown_80;
  Dwg_AECCImpGraph_unknown_80 *unknown_80;
  BITCODE_BL num_unknown_98;
  Dwg_AECCImpGraph_unknown_98 *unknown_98;
  BITCODE_H unknown_b0;
  BITCODE_H unknown_b8;
  BITCODE_BL unknown_c0;
  BITCODE_H unknown_c8;
} Dwg_AECCImpGraph_label_infos;

typedef struct _dwg_AECCImpGraph_split_data
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_H unknown_10;
} Dwg_AECCImpGraph_split_data;

typedef struct _dwg_AECCImpGraph_tables
{
  BITCODE_BL unknown_0;
  BITCODE_H unknown_8;
  BITCODE_BD unknown_10;
} Dwg_AECCImpGraph_tables;

typedef struct _dwg_AECCImpGraph_attached_collections
{
  BITCODE_BL unknown_0;
  BITCODE_BL num_tables;
  Dwg_AECCImpGraph_tables *tables;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
} Dwg_AECCImpGraph_attached_collections;

/* AeccImpGraph (AeccLand.tx) */
typedef struct _dwg_AECCImpGraph
{
  Dwg_AECCImpGeo base;
  BITCODE_H graph_style;
  BITCODE_H base_alignment;
  BITCODE_BL num_graph_lines;
  Dwg_AECCImpGraph_graph_lines *graph_lines;
  BITCODE_BL num_bands;
  Dwg_AECCImpGraph_bands *bands;
  BITCODE_B is_match_increment_to_grid_intervals;
  Dwg_AECCGraphGridComp_rd2007 part_r1;
  Dwg_AECCGraphComp main_part;
  BITCODE_BL num_parts;
  Dwg_AECCImpGraph_parts *parts;
  BITCODE_BL num_label_infos;
  Dwg_AECCImpGraph_label_infos *label_infos;
  BITCODE_B is_splitted;
  BITCODE_BL unknown_23c;
  BITCODE_BL num_split_data;
  Dwg_AECCImpGraph_split_data *split_data;
  BITCODE_H unknown_258;
  BITCODE_H unknown_260;
  BITCODE_H unknown_268;
  BITCODE_BD unknown_270;
  BITCODE_BL num_attached_collections;
  Dwg_AECCImpGraph_attached_collections *attached_collections;
  BITCODE_B unknown_2b8;
  BITCODE_BD drafting_buffer_offset_left;
  BITCODE_BD drafting_buffer_offset_right;
  BITCODE_BD drafting_buffer_offset_above;
  BITCODE_BD drafting_buffer_offset_below;
  BITCODE_BL num_unknown_2e0;
  BITCODE_H *unknown_2e0;
} Dwg_AECCImpGraph;

typedef struct _dwg_AECCImpGraphCrossSection_graph_lines
{
  Dwg_AECCImpGraphLine line;
} Dwg_AECCImpGraphCrossSection_graph_lines;

typedef struct _dwg_AECCImpGraphCrossSection_bands
{
  Dwg_AECCDbSectionBandStyleSetData band;
} Dwg_AECCImpGraphCrossSection_bands;

typedef struct _dwg_AECCImpGraphCrossSection_parts
{
  Dwg_AECCGraphGridComp part;
} Dwg_AECCImpGraphCrossSection_parts;

typedef struct _dwg_AECCImpGraphCrossSection_major_station_labels
{
  Dwg_AECCAlignmentMajorStationLabel item;
} Dwg_AECCImpGraphCrossSection_major_station_labels;

typedef struct _dwg_AECCImpGraphCrossSection_minor_station_labels
{
  Dwg_AECCAlignmentMinorStationLabel item;
} Dwg_AECCImpGraphCrossSection_minor_station_labels;

typedef struct _dwg_AECCImpGraphCrossSection_geometry_point_labels
{
  Dwg_AECCAlignmentGeometryPointLabel item;
} Dwg_AECCImpGraphCrossSection_geometry_point_labels;

typedef struct _dwg_AECCImpGraphCrossSection_unknown_bl6
{
  BITCODE_BL value;
} Dwg_AECCImpGraphCrossSection_unknown_bl6;

typedef struct _dwg_AECCImpGraphCrossSection_unknown_50
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphCrossSection_unknown_50;

typedef struct _dwg_AECCImpGraphCrossSection_unknown_68
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphCrossSection_unknown_68;

typedef struct _dwg_AECCImpGraphCrossSection_unknown_80
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphCrossSection_unknown_80;

typedef struct _dwg_AECCImpGraphCrossSection_unknown_98
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphCrossSection_unknown_98;

typedef struct _dwg_AECCImpGraphCrossSection_label_infos
{
  BITCODE_H unknown_0;
  BITCODE_BL num_major_station_labels;
  Dwg_AECCImpGraphCrossSection_major_station_labels *major_station_labels;
  BITCODE_BL num_minor_station_labels;
  Dwg_AECCImpGraphCrossSection_minor_station_labels *minor_station_labels;
  BITCODE_BL num_geometry_point_labels;
  Dwg_AECCImpGraphCrossSection_geometry_point_labels *geometry_point_labels;
  Dwg_AECCImpGraphCrossSection_unknown_bl6 *unknown_bl6;
  BITCODE_BL num_unknown_50;
  Dwg_AECCImpGraphCrossSection_unknown_50 *unknown_50;
  BITCODE_BL unknown_bl7;
  BITCODE_BL unknown_bl8;
  BITCODE_BL num_unknown_68;
  Dwg_AECCImpGraphCrossSection_unknown_68 *unknown_68;
  BITCODE_BL num_unknown_80;
  Dwg_AECCImpGraphCrossSection_unknown_80 *unknown_80;
  BITCODE_BL num_unknown_98;
  Dwg_AECCImpGraphCrossSection_unknown_98 *unknown_98;
  BITCODE_H unknown_b0;
  BITCODE_H unknown_b8;
  BITCODE_BL unknown_c0;
  BITCODE_H unknown_c8;
} Dwg_AECCImpGraphCrossSection_label_infos;

typedef struct _dwg_AECCImpGraphCrossSection_split_data
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_H unknown_10;
} Dwg_AECCImpGraphCrossSection_split_data;

typedef struct _dwg_AECCImpGraphCrossSection_tables
{
  BITCODE_BL unknown_0;
  BITCODE_H unknown_8;
  BITCODE_BD unknown_10;
} Dwg_AECCImpGraphCrossSection_tables;

typedef struct _dwg_AECCImpGraphCrossSection_attached_collections
{
  BITCODE_BL unknown_0;
  BITCODE_BL num_tables;
  Dwg_AECCImpGraphCrossSection_tables *tables;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
} Dwg_AECCImpGraphCrossSection_attached_collections;

typedef struct _dwg_AECCImpGraphCrossSection_view_labels
{
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_bl;
} Dwg_AECCImpGraphCrossSection_view_labels;

typedef struct _dwg_AECCImpGraphCrossSection_pgl_infos
{
  BITCODE_H unknown_0;
  BITCODE_H unknown_8;
  BITCODE_H unknown_10;
  BITCODE_B unknown_18;
  BITCODE_B unknown_19;
} Dwg_AECCImpGraphCrossSection_pgl_infos;

/* AeccImpGraphCrossSection (AeccLand.tx) */
typedef struct _dwg_AECCImpGraphCrossSection
{
  Dwg_AECCImpGeo base;
  BITCODE_H graph_style;
  BITCODE_H base_alignment;
  BITCODE_BL num_graph_lines;
  Dwg_AECCImpGraphCrossSection_graph_lines *graph_lines;
  BITCODE_BL num_bands;
  Dwg_AECCImpGraphCrossSection_bands *bands;
  BITCODE_B is_match_increment_to_grid_intervals;
  Dwg_AECCGraphGridComp_rd2007 part_r1;
  Dwg_AECCGraphComp main_part;
  BITCODE_BL num_parts;
  Dwg_AECCImpGraphCrossSection_parts *parts;
  BITCODE_BL num_label_infos;
  Dwg_AECCImpGraphCrossSection_label_infos *label_infos;
  BITCODE_B is_splitted;
  BITCODE_BL unknown_23c;
  BITCODE_BL num_split_data;
  Dwg_AECCImpGraphCrossSection_split_data *split_data;
  BITCODE_H unknown_258;
  BITCODE_H unknown_260;
  BITCODE_H unknown_268;
  BITCODE_BD unknown_270;
  BITCODE_BL num_attached_collections;
  Dwg_AECCImpGraphCrossSection_attached_collections *attached_collections;
  BITCODE_B unknown_2b8;
  BITCODE_BD drafting_buffer_offset_left;
  BITCODE_BD drafting_buffer_offset_right;
  BITCODE_BD drafting_buffer_offset_above;
  BITCODE_BD drafting_buffer_offset_below;
  BITCODE_BL num_unknown_2e0;
  BITCODE_H *unknown_2e0;
  BITCODE_BL unknown_300;
  BITCODE_H unknown_308;
  BITCODE_H unknown_310;
  BITCODE_H unknown_318;
  BITCODE_BL unknown_320;
  BITCODE_BL num_view_labels;
  Dwg_AECCImpGraphCrossSection_view_labels *view_labels;
  BITCODE_BL num_pgl_infos;
  Dwg_AECCImpGraphCrossSection_pgl_infos *pgl_infos;
  BITCODE_BL num_unknown_358;
  BITCODE_H *unknown_358;
  BITCODE_BL unknown_370;
  BITCODE_BL num_unknown_378;
  BITCODE_H *unknown_378;
  BITCODE_BL unknown_390;
  BITCODE_BL num_unknown_398;
  BITCODE_H *unknown_398;
  BITCODE_BL unknown_3b0;
  BITCODE_BL num_unknown_3b8;
  BITCODE_H *unknown_3b8;
  BITCODE_BL unknown_3d0;
  BITCODE_BL unknown_3d4;
  BITCODE_BL unknown_3d8;
  BITCODE_BL num_unknown_3e0;
  BITCODE_H *unknown_3e0;
} Dwg_AECCImpGraphCrossSection;

/* AeccImpGraphMassHaulView (AeccLand.tx) */
typedef struct _dwg_AECCImpGraphMassHaulView
{
  Dwg_AECCImpGraph base;
  BITCODE_H mass_haul_line;
} Dwg_AECCImpGraphMassHaulView;

typedef struct _dwg_AECCImpGraphProfile_graph_lines
{
  Dwg_AECCImpGraphLine line;
} Dwg_AECCImpGraphProfile_graph_lines;

typedef struct _dwg_AECCImpGraphProfile_bands
{
  Dwg_AECCDbProfileBandStyleSetData band;
} Dwg_AECCImpGraphProfile_bands;

typedef struct _dwg_AECCImpGraphProfile_parts
{
  Dwg_AECCGraphGridComp part;
} Dwg_AECCImpGraphProfile_parts;

typedef struct _dwg_AECCImpGraphProfile_major_station_labels
{
  Dwg_AECCAlignmentMajorStationLabel item;
} Dwg_AECCImpGraphProfile_major_station_labels;

typedef struct _dwg_AECCImpGraphProfile_minor_station_labels
{
  Dwg_AECCAlignmentMinorStationLabel item;
} Dwg_AECCImpGraphProfile_minor_station_labels;

typedef struct _dwg_AECCImpGraphProfile_geometry_point_labels
{
  Dwg_AECCAlignmentGeometryPointLabel item;
} Dwg_AECCImpGraphProfile_geometry_point_labels;

typedef struct _dwg_AECCImpGraphProfile_unknown_bl6
{
  BITCODE_BL value;
} Dwg_AECCImpGraphProfile_unknown_bl6;

typedef struct _dwg_AECCImpGraphProfile_unknown_50
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphProfile_unknown_50;

typedef struct _dwg_AECCImpGraphProfile_unknown_68
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphProfile_unknown_68;

typedef struct _dwg_AECCImpGraphProfile_unknown_80
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphProfile_unknown_80;

typedef struct _dwg_AECCImpGraphProfile_unknown_98
{
  Dwg_AECCGraphSegmentLabel item;
} Dwg_AECCImpGraphProfile_unknown_98;

typedef struct _dwg_AECCImpGraphProfile_label_infos
{
  BITCODE_H unknown_0;
  BITCODE_BL num_major_station_labels;
  Dwg_AECCImpGraphProfile_major_station_labels *major_station_labels;
  BITCODE_BL num_minor_station_labels;
  Dwg_AECCImpGraphProfile_minor_station_labels *minor_station_labels;
  BITCODE_BL num_geometry_point_labels;
  Dwg_AECCImpGraphProfile_geometry_point_labels *geometry_point_labels;
  Dwg_AECCImpGraphProfile_unknown_bl6 *unknown_bl6;
  BITCODE_BL num_unknown_50;
  Dwg_AECCImpGraphProfile_unknown_50 *unknown_50;
  BITCODE_BL unknown_bl7;
  BITCODE_BL unknown_bl8;
  BITCODE_BL num_unknown_68;
  Dwg_AECCImpGraphProfile_unknown_68 *unknown_68;
  BITCODE_BL num_unknown_80;
  Dwg_AECCImpGraphProfile_unknown_80 *unknown_80;
  BITCODE_BL num_unknown_98;
  Dwg_AECCImpGraphProfile_unknown_98 *unknown_98;
  BITCODE_H unknown_b0;
  BITCODE_H unknown_b8;
  BITCODE_BL unknown_c0;
  BITCODE_H unknown_c8;
} Dwg_AECCImpGraphProfile_label_infos;

typedef struct _dwg_AECCImpGraphProfile_split_data
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_H unknown_10;
} Dwg_AECCImpGraphProfile_split_data;

typedef struct _dwg_AECCImpGraphProfile_tables
{
  BITCODE_BL unknown_0;
  BITCODE_H unknown_8;
  BITCODE_BD unknown_10;
} Dwg_AECCImpGraphProfile_tables;

typedef struct _dwg_AECCImpGraphProfile_attached_collections
{
  BITCODE_BL unknown_0;
  BITCODE_BL num_tables;
  Dwg_AECCImpGraphProfile_tables *tables;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
} Dwg_AECCImpGraphProfile_attached_collections;

typedef struct _dwg_AECCImpGraphProfile_view_labels
{
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_bl;
} Dwg_AECCImpGraphProfile_view_labels;

typedef struct _dwg_AECCImpGraphProfile_boundaries
{
  BITCODE_H unknown_0;
  BITCODE_BS unknown_8;
} Dwg_AECCImpGraphProfile_boundaries;

typedef struct _dwg_AECCImpGraphProfile_hatch_areas
{
  BITCODE_T unknown_0;
  BITCODE_H unknown_8;
  BITCODE_BL num_boundaries;
  Dwg_AECCImpGraphProfile_boundaries *boundaries;
} Dwg_AECCImpGraphProfile_hatch_areas;

/* AeccImpGraphProfile (AeccLand.tx) */
typedef struct _dwg_AECCImpGraphProfile
{
  Dwg_AECCImpGeo base;
  BITCODE_H graph_style;
  BITCODE_H base_alignment;
  BITCODE_BL num_graph_lines;
  Dwg_AECCImpGraphProfile_graph_lines *graph_lines;
  BITCODE_BL num_bands;
  Dwg_AECCImpGraphProfile_bands *bands;
  BITCODE_B is_match_increment_to_grid_intervals;
  Dwg_AECCGraphGridComp_rd2007 part_r1;
  Dwg_AECCGraphComp main_part;
  BITCODE_BL num_parts;
  Dwg_AECCImpGraphProfile_parts *parts;
  BITCODE_BL num_label_infos;
  Dwg_AECCImpGraphProfile_label_infos *label_infos;
  BITCODE_B is_splitted;
  BITCODE_BL unknown_23c;
  BITCODE_BL num_split_data;
  Dwg_AECCImpGraphProfile_split_data *split_data;
  BITCODE_H unknown_258;
  BITCODE_H unknown_260;
  BITCODE_H unknown_268;
  BITCODE_BD unknown_270;
  BITCODE_BL num_attached_collections;
  Dwg_AECCImpGraphProfile_attached_collections *attached_collections;
  BITCODE_B unknown_2b8;
  BITCODE_BD drafting_buffer_offset_left;
  BITCODE_BD drafting_buffer_offset_right;
  BITCODE_BD drafting_buffer_offset_above;
  BITCODE_BD drafting_buffer_offset_below;
  BITCODE_BL num_unknown_2e0;
  BITCODE_H *unknown_2e0;
  BITCODE_H unknown_300;
  BITCODE_H unknown_308;
  BITCODE_H unknown_310;
  BITCODE_BL unknown_318;
  BITCODE_BL num_view_labels;
  Dwg_AECCImpGraphProfile_view_labels *view_labels;
  BITCODE_BL num_network_parts;
  BITCODE_H *network_parts;
  BITCODE_BL num_unknown_350;
  BITCODE_H *unknown_350;
  BITCODE_BL num_unknown_368;
  BITCODE_H *unknown_368;
  BITCODE_BL unknown_380;
  BITCODE_BL num_unknown_388;
  BITCODE_H *unknown_388;
  BITCODE_BL unknown_3a0;
  BITCODE_BL num_unknown_3a8;
  BITCODE_H *unknown_3a8;
  BITCODE_BL unknown_3c0;
  BITCODE_BL num_unknown_3c8;
  BITCODE_H *unknown_3c8;
  BITCODE_BL unknown_3e0;
  BITCODE_BL unknown_3e4;
  BITCODE_BL unknown_3e8;
  BITCODE_BL num_unknown_3f0;
  BITCODE_H *unknown_3f0;
  BITCODE_BL num_hatch_areas;
  Dwg_AECCImpGraphProfile_hatch_areas *hatch_areas;
} Dwg_AECCImpGraphProfile;

typedef struct _dwg_AECCImpGraphProfileNetworkPart_StructureLabels_obsolete_labels
{
  BITCODE_3BD location;
  BITCODE_BD unknown_18;
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_38;
} Dwg_AECCImpGraphProfileNetworkPart_StructureLabels_obsolete_labels;

/* AECCImpGraphProfileNetworkPart_StructureLabels (AecBase.tx) */
typedef struct _dwg_AECCImpGraphProfileNetworkPart_StructureLabels
{
  BITCODE_H graph;
  BITCODE_BL num_obsolete_labels;
  Dwg_AECCImpGraphProfileNetworkPart_StructureLabels_obsolete_labels *obsolete_labels;
} Dwg_AECCImpGraphProfileNetworkPart_StructureLabels;

typedef struct _dwg_AECCImpGraphProfileNetworkPart_PipeLabels_obsolete_labels
{
  BITCODE_BD ratio;
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_20;
} Dwg_AECCImpGraphProfileNetworkPart_PipeLabels_obsolete_labels;

/* AECCImpGraphProfileNetworkPart_PipeLabels (AecBase.tx) */
typedef struct _dwg_AECCImpGraphProfileNetworkPart_PipeLabels
{
  BITCODE_H graph;
  BITCODE_BL num_obsolete_labels;
  Dwg_AECCImpGraphProfileNetworkPart_PipeLabels_obsolete_labels *obsolete_labels;
} Dwg_AECCImpGraphProfileNetworkPart_PipeLabels;

typedef struct _dwg_AECCImpGraphProfileNetworkPart_structure_graphs
{
  Dwg_AECCImpGraphProfileNetworkPart_StructureLabels labels;
} Dwg_AECCImpGraphProfileNetworkPart_structure_graphs;

typedef struct _dwg_AECCImpGraphProfileNetworkPart_pipe_graphs
{
  Dwg_AECCImpGraphProfileNetworkPart_PipeLabels labels;
} Dwg_AECCImpGraphProfileNetworkPart_pipe_graphs;

/* AeccImpGraphProfileNetworkPart (AeccNetwork.tx) */
typedef struct _dwg_AECCImpGraphProfileNetworkPart
{
  Dwg_AECCImpEnt base;
  BITCODE_H part;
  BITCODE_BL num_structure_graphs;
  Dwg_AECCImpGraphProfileNetworkPart_structure_graphs *structure_graphs;
  BITCODE_BL num_pipe_graphs;
  Dwg_AECCImpGraphProfileNetworkPart_pipe_graphs *pipe_graphs;
} Dwg_AECCImpGraphProfileNetworkPart;

/* AeccImpGraphProfilePressurePart (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpGraphProfilePressurePart
{
  Dwg_AECCImpEnt base;
  BITCODE_H part;
} Dwg_AECCImpGraphProfilePressurePart;

/* AeccImpHorizontalGeometryBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpHorizontalGeometryBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpHorizontalGeometryBandLabeling;

/* AeccImpInterference (AeccNetwork.tx) */
typedef struct _dwg_AECCImpInterference
{
  Dwg_AECCImpGeo base;
  BITCODE_H interference_style;
  BITCODE_T unknown_1a8;
  BITCODE_3BD unknown_1b0;
  BITCODE_H first_part;
  BITCODE_H second_part;
} Dwg_AECCImpInterference;

/* AeccImpInterferenceCheck (AeccNetwork.tx) */
typedef struct _dwg_AECCImpInterferenceCheck
{
  Dwg_AECCImpGeo base;
  BITCODE_BL num_vec_1a0;
  BITCODE_H *vec_1a0;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
  BITCODE_B unknown_1c8;
} Dwg_AECCImpInterferenceCheck;

/* AeccImpInternalPointGroup (AeccLand.tx) */
typedef struct _dwg_AECCImpInternalPointGroup
{
  Dwg_AECCImpPointGroup base;
} Dwg_AECCImpInternalPointGroup;

/* AeccImpObj (AeccvBase.tx) */
typedef struct _dwg_AECCImpObj
{
  Dwg_AECImpObj base;
  BITCODE_BS c3d_version;
} Dwg_AECCImpObj;

/* AeccImpInternalPointsAPI (AeccLand.dbx) */
typedef struct _dwg_AECCImpInternalPointsAPI
{
  Dwg_AECCImpObj base;
  BITCODE_H unused;
} Dwg_AECCImpInternalPointsAPI;

/* AeccImpIntersectionBase (AeccRoadway.tx) */
typedef struct _dwg_AECCImpIntersectionBase
{
  Dwg_AECCImpEnt base;
} Dwg_AECCImpIntersectionBase;

/* AECCIntersectingAlignmentInfo (AeccRoadway.tx) */
typedef struct _dwg_AECCIntersectingAlignmentInfo
{
  BITCODE_H alignment_id;
  BITCODE_BL alignment_number;
  BITCODE_BD alignment_station;
  BITCODE_H profile_id;
  BITCODE_BL unknown_38;
  BITCODE_H unknown_40;
  BITCODE_BL unknown_48;
  BITCODE_H unknown_50;
  BITCODE_BL unknown_58;
  BITCODE_H unknown_60;
  BITCODE_BL unknown_68;
  BITCODE_H unknown_70;
} Dwg_AECCIntersectingAlignmentInfo;

typedef struct _dwg_AECCImpIntersection_alignments
{
  Dwg_AECCIntersectingAlignmentInfo alignment;
} Dwg_AECCImpIntersection_alignments;

typedef struct _dwg_AECCImpIntersection_quadrants
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_T unknown_8;
  BITCODE_H unknown_10;
  BITCODE_H unknown_18;
  BITCODE_H unknown_20;
  BITCODE_H unknown_28;
  BITCODE_BD unknown_30;
  BITCODE_B unknown_38;
  BITCODE_B unknown_39;
} Dwg_AECCImpIntersection_quadrants;

typedef struct _dwg_AECCImpIntersection_items
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_TF unknown_8;
  BITCODE_BL num_unknown_10;
  BITCODE_BD *unknown_10;
} Dwg_AECCImpIntersection_items;

typedef struct _dwg_AECCImpIntersection_unknown_180
{
  BITCODE_BL unknown_0;
  BITCODE_H unknown_8;
  BITCODE_TF unknown_10;
  BITCODE_BL num_items;
  Dwg_AECCImpIntersection_items *items;
} Dwg_AECCImpIntersection_unknown_180;

typedef struct _dwg_AECCImpIntersection_unknown_188_items
{
  BITCODE_H unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_T unknown_10;
} Dwg_AECCImpIntersection_unknown_188_items;

typedef struct _dwg_AECCImpIntersection_unknown_188
{
  BITCODE_BL unknown_0;
  BITCODE_H unknown_8;
  BITCODE_BL num_items;
  Dwg_AECCImpIntersection_unknown_188_items *items;
} Dwg_AECCImpIntersection_unknown_188;

/* AeccImpIntersection (AeccRoadway.tx) */
typedef struct _dwg_AECCImpIntersection
{
  Dwg_AECCImpIntersectionBase base;
  BITCODE_H style;
  BITCODE_BL unknown_138;
  BITCODE_BL unknown_13c;
  BITCODE_BL num_alignments;
  Dwg_AECCImpIntersection_alignments *alignments;
  BITCODE_BL num_quadrants;
  Dwg_AECCImpIntersection_quadrants *quadrants;
  BITCODE_B unknown_140;
  BITCODE_BD unknown_148;
  BITCODE_BD unknown_150;
  BITCODE_BL unknown_158;
  BITCODE_BD unknown_160;
  BITCODE_T unknown_168;
  BITCODE_T unknown_170;
  BITCODE_H unknown_178;
  BITCODE_BL num_unknown_180;
  Dwg_AECCImpIntersection_unknown_180 *unknown_180;
  BITCODE_BL num_unknown_188;
  Dwg_AECCImpIntersection_unknown_188 *unknown_188;
  BITCODE_B unknown_1a0;
  BITCODE_B unknown_1a1;
  BITCODE_BL unknown_1a4;
} Dwg_AECCImpIntersection;

/* AeccImpIntersectionLocationLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpIntersectionLocationLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpIntersectionLocationLabel;

/* AeccImpLegendScheduleTable (AeccLand.tx) */
typedef struct _dwg_AECCImpLegendScheduleTable
{
  Dwg_AECCImpScheduleTable base;
  BITCODE_H legend_object;
  BITCODE_BL unknown_2d8;
  BITCODE_BL legend_type;
  BITCODE_BL unknown_2e0;
  BITCODE_BL unknown_2e4;
} Dwg_AECCImpLegendScheduleTable;

/* AeccImpLotLine (AeccLand.tx) */
typedef struct _dwg_AECCImpLotLine
{
  Dwg_AECCImpFeature base;
  BITCODE_H unknown_160;
  BITCODE_BL unknown_168;
  BITCODE_BD unknown_170;
} Dwg_AECCImpLotLine;

/* AeccImpLotLineScheduleTable (AeccLand.tx) */
typedef struct _dwg_AECCImpLotLineScheduleTable
{
  Dwg_AECCImpScheduleTable base;
} Dwg_AECCImpLotLineScheduleTable;

typedef struct _dwg_AECCImpMarkerStyleBlockMap_nodes
{
  BITCODE_BL unknown_0;
  BITCODE_H block;
} Dwg_AECCImpMarkerStyleBlockMap_nodes;

/* AeccImpMarkerStyleBlockMap (AeccLand.tx) */
typedef struct _dwg_AECCImpMarkerStyleBlockMap
{
  Dwg_AECCImpObj base;
  BITCODE_BL num_nodes;
  Dwg_AECCImpMarkerStyleBlockMap_nodes *nodes;
} Dwg_AECCImpMarkerStyleBlockMap;

typedef struct _dwg_AECCImpMassHaulLine_LineDesc_unknown_18
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
} Dwg_AECCImpMassHaulLine_LineDesc_unknown_18;

/* AECCImpMassHaulLine_LineDesc (AecBase.tx) */
typedef struct _dwg_AECCImpMassHaulLine_LineDesc
{
  BITCODE_BL num_points;
  BITCODE_3BD *points;
  BITCODE_BL num_unknown_18;
  Dwg_AECCImpMassHaulLine_LineDesc_unknown_18 *unknown_18;
} Dwg_AECCImpMassHaulLine_LineDesc;

/* AECCImpMassHaulLine_AreaDesc (AecBase.tx) */
typedef struct _dwg_AECCImpMassHaulLine_AreaDesc
{
  BITCODE_BL num_unknown_0;
  BITCODE_BL *unknown_0;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
} Dwg_AECCImpMassHaulLine_AreaDesc;

typedef struct _dwg_AECCImpMassHaulLine_balances
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BL unknown_10;
} Dwg_AECCImpMassHaulLine_balances;

typedef struct _dwg_AECCImpMassHaulLine_unknown_218
{
  Dwg_AECCImpMassHaulLine_AreaDesc area;
} Dwg_AECCImpMassHaulLine_unknown_218;

typedef struct _dwg_AECCImpMassHaulLine_unknown_260
{
  Dwg_AECCImpMassHaulLine_AreaDesc area;
} Dwg_AECCImpMassHaulLine_unknown_260;

typedef struct _dwg_AECCImpMassHaulLine_unknown_2a8
{
  Dwg_AECCImpMassHaulLine_AreaDesc area;
} Dwg_AECCImpMassHaulLine_unknown_2a8;

typedef struct _dwg_AECCImpMassHaulLine_unknown_2f0
{
  Dwg_AECCImpMassHaulLine_AreaDesc area;
} Dwg_AECCImpMassHaulLine_unknown_2f0;

typedef struct _dwg_AECCImpMassHaulLine_unknown_308
{
  Dwg_AECCImpMassHaulLine_LineDesc line;
} Dwg_AECCImpMassHaulLine_unknown_308;

typedef struct _dwg_AECCImpMassHaulLine_unknown_320
{
  Dwg_AECCImpMassHaulLine_LineDesc line;
} Dwg_AECCImpMassHaulLine_unknown_320;

/* AeccImpMassHaulLine (AeccLand.tx) */
typedef struct _dwg_AECCImpMassHaulLine
{
  Dwg_AECCImpEnt base;
  BITCODE_H sample_line_group;
  BITCODE_TF unknown_130;
  BITCODE_H mass_haul_line_style;
  BITCODE_B unknown_148;
  BITCODE_TF unknown_149;
  BITCODE_BD unknown_160;
  BITCODE_BL unknown_168;
  BITCODE_BL num_balances;
  Dwg_AECCImpMassHaulLine_balances *balances;
  Dwg_AECCImpMassHaulLine_LineDesc unknown_188;
  Dwg_AECCImpMassHaulLine_LineDesc unknown_1b8;
  Dwg_AECCImpMassHaulLine_LineDesc unknown_1e8;
  BITCODE_BL num_unknown_218;
  Dwg_AECCImpMassHaulLine_unknown_218 *unknown_218;
  Dwg_AECCImpMassHaulLine_LineDesc unknown_230;
  BITCODE_BL num_unknown_260;
  Dwg_AECCImpMassHaulLine_unknown_260 *unknown_260;
  Dwg_AECCImpMassHaulLine_LineDesc unknown_278;
  BITCODE_BL num_unknown_2a8;
  Dwg_AECCImpMassHaulLine_unknown_2a8 *unknown_2a8;
  Dwg_AECCImpMassHaulLine_LineDesc unknown_2c0;
  BITCODE_BL num_unknown_2f0;
  Dwg_AECCImpMassHaulLine_unknown_2f0 *unknown_2f0;
  BITCODE_BL num_unknown_308;
  Dwg_AECCImpMassHaulLine_unknown_308 *unknown_308;
  BITCODE_BL num_unknown_320;
  Dwg_AECCImpMassHaulLine_unknown_320 *unknown_320;
  BITCODE_BD unknown_338;
  BITCODE_BD unknown_340;
} Dwg_AECCImpMassHaulLine;

/* AeccImpMatchLine (AeccPlanProd.tx) */
typedef struct _dwg_AECCImpMatchLine
{
  Dwg_AECCImpGeo base;
  BITCODE_BL unknown_1a0;
  BITCODE_BD start_point;
  BITCODE_BD unknown_1b0;
  BITCODE_BD end_point;
  BITCODE_BD unknown_1c0;
  BITCODE_H match_line_style;
  BITCODE_BD station;
  BITCODE_B unknown_1d8;
} Dwg_AECCImpMatchLine;

/* AeccImpMatchLineLabeling (AeccPlanProd.tx) */
typedef struct _dwg_AECCImpMatchLineLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
  BITCODE_BL location;
} Dwg_AECCImpMatchLineLabeling;

typedef struct _dwg_AECCImpSection_points
{
  BITCODE_RC unknown_0;
  BITCODE_3BD point;
} Dwg_AECCImpSection_points;

typedef struct _dwg_AECCImpSection_segments
{
  BITCODE_RC unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
} Dwg_AECCImpSection_segments;

typedef struct _dwg_AECCImpSection_profiles
{
  BITCODE_BL num_unknown_0;
  BITCODE_BL *unknown_0;
  BITCODE_B unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_30;
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_38;
} Dwg_AECCImpSection_profiles;

/* AeccImpSection (AeccLand.tx) */
typedef struct _dwg_AECCImpSection
{
  Dwg_AECCImpGeo base;
  BITCODE_H section_style;
  BITCODE_H source_object_r1;
  BITCODE_B unknown_r1;
  BITCODE_T unknown_r1_t;
  BITCODE_H sample_line;
  BITCODE_BL num_points;
  Dwg_AECCImpSection_points *points;
  BITCODE_BL num_segments;
  Dwg_AECCImpSection_segments *segments;
  BITCODE_BL unknown_r1_bl;
  BITCODE_BL update_mode;
  BITCODE_BL num_profiles;
  Dwg_AECCImpSection_profiles *profiles;
  BITCODE_BL unknown_200;
  BITCODE_H source_object;
  BITCODE_TF unknown_210;
  BITCODE_BL section_type;
  BITCODE_B unknown_224;
  Dwg_AECCXRefHeader unknown_228;
} Dwg_AECCImpSection;

/* AeccImpMaterialSection (AeccLand.tx) */
typedef struct _dwg_AECCImpMaterialSection
{
  Dwg_AECCImpSection base;
  BITCODE_TF materail_list_id;
  BITCODE_TF materail_id;
} Dwg_AECCImpMaterialSection;

/* AeccImpNetworkBase (AeccNetwork.tx) */
typedef struct _dwg_AECCImpNetworkBase
{
  Dwg_AECCImpGeo base;
  BITCODE_B unknown_1a0;
  BITCODE_B unknown_1a1;
} Dwg_AECCImpNetworkBase;

/* AeccImpNetwork (AeccNetwork.tx) */
typedef struct _dwg_AECCImpNetwork
{
  Dwg_AECCImpNetworkBase base;
  BITCODE_BL num_vec_1b0;
  BITCODE_H *vec_1b0;
  BITCODE_BL num_vec_1c8;
  BITCODE_H *vec_1c8;
} Dwg_AECCImpNetwork;

/* AeccImpNetworkPart (AeccNetwork.tx) */
typedef struct _dwg_AECCImpNetworkPart
{
  Dwg_AECCImpGeo base;
  BITCODE_H part_definition;
  BITCODE_H part_style;
  Dwg_AEC_ImpObj part_record;
  BITCODE_BL num_connectors;
  BITCODE_H *connectors;
  BITCODE_BL unknown_1d0;
  BITCODE_H network;
  BITCODE_T part_name;
  BITCODE_BL num_graphs;
  BITCODE_H *graphs;
  BITCODE_H graph_part;
  BITCODE_BL unknown_208;
  BITCODE_H unknown_210;
  BITCODE_H unknown_218;
  BITCODE_TF guid;
  BITCODE_BL num_unknown_230;
  BITCODE_H *unknown_230;
  Dwg_AECCScriptPropertyCollection unknown_248;
  Dwg_AECCScriptPropertyCollection unknown_250;
  BITCODE_BL unknown_258;
  BITCODE_B unknown_25c;
  BITCODE_T unknown_260;
  BITCODE_T unknown_268;
} Dwg_AECCImpNetworkPart;

/* AeccImpNetworkPartConnector (AeccNetwork.tx) */
typedef struct _dwg_AECCImpNetworkPartConnector
{
  Dwg_AECCImpGeo base;
  BITCODE_H pair_connector;
  BITCODE_H connected_part;
  BITCODE_BL unknown_1b0;
} Dwg_AECCImpNetworkPartConnector;

typedef struct _dwg_AECCImpNetworkPartDef_unknown_e8
{
  BITCODE_3BD unknown_0;
  BITCODE_BL unknown_18;
  BITCODE_B unknown_1c;
} Dwg_AECCImpNetworkPartDef_unknown_e8;

typedef struct _dwg_AECCImpNetworkPartDef_block_tables
{
  BITCODE_BL unknown_0;
  BITCODE_H block;
} Dwg_AECCImpNetworkPartDef_block_tables;

/* AeccImpNetworkPartDef (AeccNetwork.tx) */
typedef struct _dwg_AECCImpNetworkPartDef
{
  Dwg_AECCImpDictRecord base;
  Dwg_AECImpArray data_fields;
  BITCODE_BS type;
  BITCODE_T unknown_a8;
  BITCODE_T unknown_b0;
  BITCODE_T unknown_b8;
  BITCODE_H structure_model_block;
  BITCODE_T unknown_c8;
  BITCODE_H structure_bounding_shape_block;
  Dwg_AECGeProfile part_profile;
  Dwg_AECGeProfile pressure_part_profile;
  BITCODE_BL num_unknown_e8;
  Dwg_AECCImpNetworkPartDef_unknown_e8 *unknown_e8;
  BITCODE_T unknown_178;
  BITCODE_BL num_block_tables;
  Dwg_AECCImpNetworkPartDef_block_tables *block_tables;
  BITCODE_3BD unknown_100;
  BITCODE_3BD unknown_118;
  BITCODE_3BD unknown_130;
  BITCODE_3BD unknown_148;
  BITCODE_3BD unknown_160;
} Dwg_AECCImpNetworkPartDef;

/* AeccImpNetworkState (AeccvBase.tx) */
typedef struct _dwg_AECCImpNetworkState
{
  Dwg_AECCImpEnt base;
} Dwg_AECCImpNetworkState;

/* AeccImpNoteLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpNoteLabel
{
  Dwg_AECCImpLabel base;
} Dwg_AECCImpNoteLabel;

/* AeccImpOffsetElevLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpOffsetElevLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpOffsetElevLabel;

/* AeccImpParcelFaceLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpParcelFaceLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpParcelFaceLabel;

/* AeccImpParcelSegmentLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpParcelSegmentLabel
{
  Dwg_AECCImpGeneralLabel base;
} Dwg_AECCImpParcelSegmentLabel;

typedef struct _dwg_AECCImpParcelSegmentTable_segments
{
  Dwg_AECCSmartReference segment;
  BITCODE_BL unknown_28;
} Dwg_AECCImpParcelSegmentTable_segments;

/* AeccImpParcelSegmentTable (AeccLand.tx) */
typedef struct _dwg_AECCImpParcelSegmentTable
{
  Dwg_AECCImpScheduleTable base;
  BITCODE_BL type;
  BITCODE_BL num_segments;
  Dwg_AECCImpParcelSegmentTable_segments *segments;
} Dwg_AECCImpParcelSegmentTable;

/* AeccImpPartSectionLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPartSectionLabel
{
  Dwg_AECCImpFeatureLabel base;
  BITCODE_H graph;
  BITCODE_H network_part;
  Dwg_AECCXRefHeader graph_xref;
  Dwg_AECCXRefHeader network_part_xref;
  BITCODE_BL part_index;
} Dwg_AECCImpPartSectionLabel;

typedef struct _dwg_AECCImpPipe_obsolete_labels
{
  BITCODE_BD ratio;
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_20;
} Dwg_AECCImpPipe_obsolete_labels;

/* AeccImpPipe (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPipe
{
  Dwg_AECCImpNetworkPart base;
  BITCODE_3BD start_point;
  BITCODE_3BD end_point;
  BITCODE_BD plan_bulge;
  BITCODE_T unknown_2b0;
  BITCODE_BL unknown_2b8;
  BITCODE_H unknown_2c0;
  BITCODE_B unknown_2c8;
  BITCODE_BL num_obsolete_labels;
  Dwg_AECCImpPipe_obsolete_labels *obsolete_labels;
  BITCODE_BL flow_direction_method;
  BITCODE_BD unknown_2d0;
  BITCODE_BD unknown_2d8;
  BITCODE_BL hold_on_resize_type;
  BITCODE_TF hydraulic_data;
} Dwg_AECCImpPipe;

/* AeccImpPipeAndStructureTable (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPipeAndStructureTable
{
  Dwg_AECCImpScheduleTable base;
  BITCODE_BL type;
} Dwg_AECCImpPipeAndStructureTable;

/* AeccImpPipeLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPipeLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpPipeLabel;

/* AeccImpPipeNetworkBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpPipeNetworkBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpPipeNetworkBandLabeling;

/* AeccImpPipeProfileLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPipeProfileLabel
{
  Dwg_AECCImpPipeProfileLabelBase base;
} Dwg_AECCImpPipeProfileLabel;

/* AeccImpPipeSectionLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpPipeSectionLabel
{
  Dwg_AECCImpPartSectionLabel base;
} Dwg_AECCImpPipeSectionLabel;

/* AeccImpPointScheduleTable (AeccLand.tx) */
typedef struct _dwg_AECCImpPointScheduleTable
{
  Dwg_AECCImpScheduleTable base;
} Dwg_AECCImpPointScheduleTable;

/* AeccImpPressureNetworkBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpPressureNetworkBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpPressureNetworkBandLabeling;

/* AeccImpPressurePartSectionLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePartSectionLabel
{
  Dwg_AECCImpFeatureLabel base;
  Dwg_AECCXRefHeader graph_cross_section_xref;
  Dwg_AECCXRefHeader pressure_pipe_xref;
} Dwg_AECCImpPressurePartSectionLabel;

/* AeccImpPressurePartTable (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePartTable
{
  Dwg_AECCImpScheduleTable base;
  BITCODE_BL type;
} Dwg_AECCImpPressurePartTable;

typedef struct _dwg_AECCImpPressurePipe_vertical_parts
{
  BITCODE_BL unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
} Dwg_AECCImpPressurePipe_vertical_parts;

/* AeccImpPressurePipe (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePipe
{
  Dwg_AECCImpPressurePart base;
  BITCODE_3BD start_point;
  BITCODE_3BD end_point;
  BITCODE_BD plan_bulge;
  BITCODE_BL unknown_2b0;
  BITCODE_BL num_vertical_parts;
  Dwg_AECCImpPressurePipe_vertical_parts *vertical_parts;
  BITCODE_B unknown_2d0;
} Dwg_AECCImpPressurePipe;

/* AeccImpPressurePipeLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePipeLabel
{
  Dwg_AECCImpPressurePartLabel base;
} Dwg_AECCImpPressurePipeLabel;

typedef struct _dwg_AECCImpPressurePipeNetwork_unknown_1f8
{
  BITCODE_H id;
} Dwg_AECCImpPressurePipeNetwork_unknown_1f8;

/* AeccImpPressurePipeNetwork (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePipeNetwork
{
  Dwg_AECCImpGeo base;
  BITCODE_BL num_pressure_pipes;
  BITCODE_H *pressure_pipes;
  BITCODE_BL num_fittings;
  BITCODE_H *fittings;
  BITCODE_BL num_appurtenances;
  BITCODE_H *appurtenances;
  BITCODE_BL num_unknown_1f8;
  Dwg_AECCImpPressurePipeNetwork_unknown_1f8 *unknown_1f8;
  BITCODE_BL num_unknown_210;
  BITCODE_H *unknown_210;
  BITCODE_H current_part_list;
  BITCODE_B unknown_228;
} Dwg_AECCImpPressurePipeNetwork;

/* AeccImpPressurePipeProfileLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePipeProfileLabel
{
  Dwg_AECCImpPressurePipeProfileLabelBase base;
} Dwg_AECCImpPressurePipeProfileLabel;

/* AeccImpPressurePipeSectionLabel (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpPressurePipeSectionLabel
{
  Dwg_AECCImpPressurePartSectionLabel base;
  BITCODE_BL unknown_368;
} Dwg_AECCImpPressurePipeSectionLabel;

typedef struct _dwg_AECCImpProfileCrossing_projection_infos
{
  Dwg_AECCProjectionInfo info;
} Dwg_AECCImpProfileCrossing_projection_infos;

typedef struct _dwg_AECCImpProfileCrossing_crossing_infos
{
  BITCODE_H unknown_0;
  BITCODE_RC unknown_8;
  BITCODE_H unknown_10;
  BITCODE_H unknown_18;
  BITCODE_H unknown_20;
} Dwg_AECCImpProfileCrossing_crossing_infos;

/* AeccImpProfileCrossing (AeccLand.tx) */
typedef struct _dwg_AECCImpProfileCrossing
{
  Dwg_AECCImpEnt base;
  BITCODE_H projected_object_id;
  BITCODE_BL num_projection_infos;
  Dwg_AECCImpProfileCrossing_projection_infos *projection_infos;
  BITCODE_H style_id;
  Dwg_AECCImpProfileCrossing_crossing_infos *crossing_infos;
} Dwg_AECCImpProfileCrossing;

/* AeccImpProfileCrossingLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpProfileCrossingLabel
{
  Dwg_AECCImpFeatureLabel base;
  Dwg_AECCXRefHeader unknown_2d0;
} Dwg_AECCImpProfileCrossingLabel;

/* AeccImpProfileDataBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpProfileDataBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpProfileDataBandLabeling;

typedef struct _dwg_AECCImpProfileProjection_projection_infos
{
  Dwg_AECCProjectionInfo info;
} Dwg_AECCImpProfileProjection_projection_infos;

/* AeccImpProfileProjection (AeccLand.tx) */
typedef struct _dwg_AECCImpProfileProjection
{
  Dwg_AECCImpEnt base;
  BITCODE_H projected_object_id;
  BITCODE_BL num_projection_infos;
  Dwg_AECCImpProfileProjection_projection_infos *projection_infos;
  BITCODE_H style_id;
} Dwg_AECCImpProfileProjection;

/* AeccImpProfileProjectionLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpProfileProjectionLabel
{
  Dwg_AECCImpFeatureLabel base;
  Dwg_AECCXRefHeader unknown_2d0;
} Dwg_AECCImpProfileProjectionLabel;

/* AeccImpProfileViewDepthLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpProfileViewDepthLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpProfileViewDepthLabel;

/* AeccImpQuantityTakeoffAggregateTable (AeccLand.tx) */
typedef struct _dwg_AECCImpQuantityTakeoffAggregateTable
{
  Dwg_AECCImpScheduleTable base;
  BITCODE_H sub_entry_context;
  BITCODE_BL unknown_2d8;
  BITCODE_TF material_list_id;
  BITCODE_TF material_id;
} Dwg_AECCImpQuantityTakeoffAggregateTable;

/* AeccImpRegionPersistentReactor (AeccLand.tx) */
typedef struct _dwg_AECCImpRegionPersistentReactor
{
  Dwg_AECCImpObj base;
  BITCODE_T unknown_40;
  BITCODE_T unknown_48;
  BITCODE_H surface;
  BITCODE_H region_r1;
  BITCODE_BD mid_ordinate_distance_r1;
  BITCODE_B unknown_r1;
  BITCODE_H unknown_60_r1;
  BITCODE_BS mask_type_r1;
  BITCODE_BL priority_r1;
  BITCODE_BD mid_ordinate_distance;
  BITCODE_H unknown_60;
  BITCODE_BS mask_type;
  BITCODE_BL priority;
  BITCODE_B unknown_70;
  BITCODE_BL num_regions;
  BITCODE_H *regions;
  BITCODE_B is_render_only;
  BITCODE_TF unknown_91;
} Dwg_AECCImpRegionPersistentReactor;

/* AeccImpRuntimeState (AeccvBase.tx) */
typedef struct _dwg_AECCImpRuntimeState
{
  Dwg_AECCImpEnt base;
} Dwg_AECCImpRuntimeState;

/* AeccImpRoadwayState (AeccRoadway.tx) */
typedef struct _dwg_AECCImpRoadwayState
{
  Dwg_AECCImpRuntimeState base;
  BITCODE_BL unknown_130;
} Dwg_AECCImpRoadwayState;

typedef struct _dwg_AECCImpSampleLine_left_parts
{
  BITCODE_H unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
} Dwg_AECCImpSampleLine_left_parts;

typedef struct _dwg_AECCImpSampleLine_right_parts
{
  BITCODE_H unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
} Dwg_AECCImpSampleLine_right_parts;

/* AeccImpSampleLine (AeccLand.tx) */
typedef struct _dwg_AECCImpSampleLine
{
  Dwg_AECCImpGeo base;
  BITCODE_BD station;
  BITCODE_H unknown_1a8;
  BITCODE_BL num_left_parts;
  Dwg_AECCImpSampleLine_left_parts *left_parts;
  BITCODE_BL num_right_parts;
  Dwg_AECCImpSampleLine_right_parts *right_parts;
  BITCODE_H sample_line_style;
  BITCODE_H unknown_r1;
  BITCODE_H sample_line_group;
  BITCODE_BL num_sections;
  BITCODE_H *sections;
  BITCODE_BL num_graph_cross_sections;
  BITCODE_H *graph_cross_sections;
  BITCODE_B is_lock_to_station;
  BITCODE_BL unknown_22c;
  BITCODE_BL unknown_230;
  BITCODE_BD unknown_238;
  BITCODE_BL unknown_240;
  BITCODE_B unknown_r0;
  BITCODE_BL unknown_244;
  BITCODE_BL unknown_248;
} Dwg_AECCImpSampleLine;

/* AECCSamplingSource (AeccLand.tx) */
typedef struct _dwg_AECCSamplingSource
{
  BITCODE_H data_source_id_r1;
  BITCODE_B unknown_r1;
  BITCODE_T unknown_r1_t;
  BITCODE_H section_style;
  BITCODE_BL update_mode;
  BITCODE_T layer_base_name;
  BITCODE_BL layer_mod_type;
  BITCODE_T layer_mod_value;
  BITCODE_T unknown_40;
  BITCODE_H data_source_id;
  BITCODE_TF unknown_50;
  BITCODE_BL type;
  BITCODE_B unknown_65;
  Dwg_AECCXRefHeader unknown_68;
  BITCODE_B is_sample;
} Dwg_AECCSamplingSource;

/* AECCSectionViewGroup_Unk02 (AecBase.tx) */
typedef struct _dwg_AECCSectionViewGroup_Unk02
{
  BITCODE_H unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BL unknown_30;
  BITCODE_BD unknown_10;
  BITCODE_H unknown_40;
  BITCODE_BL unknown_3c;
  BITCODE_BD unknown_18;
  BITCODE_H unknown_48;
  BITCODE_TF unknown_58;
  BITCODE_BL unknown_34;
  BITCODE_B unknown_68;
  Dwg_AECCXRefHeader unknown_70;
  BITCODE_H unknown_50;
  BITCODE_TF unknown_60;
  BITCODE_BL unknown_38;
  BITCODE_B unknown_69;
  Dwg_AECCXRefHeader unknown_b8;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
} Dwg_AECCSectionViewGroup_Unk02;

typedef struct _dwg_AECCSectionViewGroup_volume_tables
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL unknown_8;
  BITCODE_H unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_BL unknown_30;
  BITCODE_BL unknown_34;
  BITCODE_BL unknown_38;
} Dwg_AECCSectionViewGroup_volume_tables;

typedef struct _dwg_AECCSectionViewGroup_unknown_1a8
{
  Dwg_AECCSectionViewGroup_Unk02 item;
} Dwg_AECCSectionViewGroup_unknown_1a8;

/* AECCSectionViewGroup (AeccLand.tx) */
typedef struct _dwg_AECCSectionViewGroup
{
  BITCODE_BL section_view_group_number;
  BITCODE_3BD unknown_20;
  BITCODE_3BD unknown_38;
  BITCODE_3BD unknown_50;
  BITCODE_BL num_sheets;
  BITCODE_H *sheets;
  BITCODE_H sample_line_group_style_id;
  BITCODE_BL num_volume_tables;
  Dwg_AECCSectionViewGroup_volume_tables *volume_tables;
  BITCODE_B unknown_94;
  BITCODE_BD unknown_e8;
  BITCODE_BD unknown_f0;
  BITCODE_B unknown_95;
  BITCODE_BD unknown_f8;
  BITCODE_BL unknown_154;
  BITCODE_H unknown_180;
  BITCODE_TF unknown_160;
  BITCODE_BL unknown_158;
  BITCODE_B unknown_96;
  Dwg_AECCXRefHeader unknown_98;
  BITCODE_BL num_unknown_1a8;
  Dwg_AECCSectionViewGroup_unknown_1a8 *unknown_1a8;
  BITCODE_BL unknown_150;
  BITCODE_T unknown_168;
  BITCODE_T unknown_170;
  BITCODE_T unknown_178;
  BITCODE_H unknown_188;
  BITCODE_BD paper_vertical_size;
  BITCODE_BD paper_horizontal_size;
  BITCODE_BL plot_rotation;
  BITCODE_BL paper_units;
  BITCODE_BD scale_factor;
  BITCODE_BD print_area_vertical_size;
  BITCODE_BD print_area_horizontal_size;
  BITCODE_3BD unknown_190;
  BITCODE_BD print_area_vertical_offset;
  BITCODE_BD print_area_horizontal_offset;
  BITCODE_BD border_right_upper_corner_horizontal_offset;
  BITCODE_BD border_right_upper_corner_vertical_offset;
  BITCODE_B unknown_e0;
} Dwg_AECCSectionViewGroup;

/* AECCMaterialNode_Node (AecBase.tx) */
typedef struct _dwg_AECCMaterialNode_Node
{
  BITCODE_TF guid_r1;
  BITCODE_H unknown_10_r1;
  BITCODE_BL unknown_18_r1;
  BITCODE_H unknown_10;
  BITCODE_TF guid;
  BITCODE_BL unknown_20;
  BITCODE_B unknown_1c;
  Dwg_AECCXRefHeader unknown_28;
  BITCODE_BL unknown_18;
} Dwg_AECCMaterialNode_Node;

typedef struct _dwg_AECCMaterialNode_items_r1
{
  Dwg_AECCMaterialNode_Node item;
} Dwg_AECCMaterialNode_items_r1;

typedef struct _dwg_AECCMaterialNode_items
{
  Dwg_AECCMaterialNode_Node item;
} Dwg_AECCMaterialNode_items;

typedef struct _dwg_AECCMaterialNode_corridor_shapes
{
  BITCODE_T name;
  Dwg_AECCMaterialNode_Node node;
} Dwg_AECCMaterialNode_corridor_shapes;

/* AECCMaterialNode (AeccLand.tx) */
typedef struct _dwg_AECCMaterialNode
{
  BITCODE_TF guid;
  BITCODE_T name;
  BITCODE_BL quantity_type;
  BITCODE_BL unknown_34;
  BITCODE_BD cut_factor;
  BITCODE_BD fill_factor;
  BITCODE_BD refill_factor;
  BITCODE_BL num_items_r1;
  Dwg_AECCMaterialNode_items_r1 *items_r1;
  BITCODE_BL unknown_ac;
  BITCODE_T unknown_b0;
  BITCODE_BL num_items;
  Dwg_AECCMaterialNode_items *items;
  BITCODE_BL num_corridor_shapes;
  Dwg_AECCMaterialNode_corridor_shapes *corridor_shapes;
  BITCODE_H shape_style;
  BITCODE_BL unknown_a8;
} Dwg_AECCMaterialNode;

typedef struct _dwg_AECCMaterialListNode_VolumeData_items
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BD unknown_28;
  BITCODE_BD unknown_30;
  BITCODE_BD unknown_38;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_H unknown_58;
} Dwg_AECCMaterialListNode_VolumeData_items;

/* AECCMaterialListNode_VolumeData (AecBase.tx) */
typedef struct _dwg_AECCMaterialListNode_VolumeData
{
  BITCODE_BL unknown_0;
  BITCODE_H unknown_8;
  BITCODE_TF unknown_10;
  BITCODE_TF unknown_20;
  BITCODE_BL num_items;
  Dwg_AECCMaterialListNode_VolumeData_items *items;
} Dwg_AECCMaterialListNode_VolumeData;

typedef struct _dwg_AECCMaterialListNode_materials
{
  Dwg_AECCMaterialNode material;
} Dwg_AECCMaterialListNode_materials;

typedef struct _dwg_AECCMaterialListNode_volume_data
{
  Dwg_AECCMaterialListNode_VolumeData data;
} Dwg_AECCMaterialListNode_volume_data;

/* AECCMaterialListNode (AeccLand.tx) */
typedef struct _dwg_AECCMaterialListNode
{
  BITCODE_TF guid;
  Dwg_AECCBinaryData unknown_28;
  BITCODE_BL num_materials;
  Dwg_AECCMaterialListNode_materials *materials;
  BITCODE_B is_curve_tolerance_enabled;
  BITCODE_BD curve_tolerance;
  BITCODE_BL volume_unknown_0;
  BITCODE_H volume_unknown_8;
  BITCODE_H volume_unknown_10;
  BITCODE_TF volume_unknown_18;
  Dwg_AECCMaterialListNode_VolumeData volume_unknown_28;
  BITCODE_BL num_volume_data;
  Dwg_AECCMaterialListNode_volume_data *volume_data;
} Dwg_AECCMaterialListNode;

typedef struct _dwg_AECCImpSampleLineGroup_sample_sources
{
  Dwg_AECCSamplingSource source;
} Dwg_AECCImpSampleLineGroup_sample_sources;

typedef struct _dwg_AECCImpSampleLineGroup_section_view_groups
{
  Dwg_AECCSectionViewGroup group;
} Dwg_AECCImpSampleLineGroup_section_view_groups;

typedef struct _dwg_AECCImpSampleLineGroup_material_lists
{
  Dwg_AECCMaterialListNode list;
} Dwg_AECCImpSampleLineGroup_material_lists;

/* AeccImpSampleLineGroup (AeccLand.tx) */
typedef struct _dwg_AECCImpSampleLineGroup
{
  Dwg_AECCImpGeo base;
  BITCODE_H alignment;
  BITCODE_H unknown_1a8;
  BITCODE_BL num_sample_lines;
  BITCODE_H *sample_lines;
  BITCODE_BL num_sample_sources;
  Dwg_AECCImpSampleLineGroup_sample_sources *sample_sources;
  BITCODE_BL unknown_1e0;
  BITCODE_BL num_section_view_groups;
  Dwg_AECCImpSampleLineGroup_section_view_groups *section_view_groups;
  BITCODE_T name_template;
  BITCODE_B is_from_start;
  BITCODE_B is_to_end;
  BITCODE_BD start_station;
  BITCODE_BD end_station;
  BITCODE_B is_use_sampling_inc;
  BITCODE_BD inc_along_tangents;
  BITCODE_BD inc_along_curves;
  BITCODE_BD inc_along_spirals;
  BITCODE_H left_snap_to_alignment;
  BITCODE_H right_snap_to_alignment;
  BITCODE_BD left_swath_width;
  BITCODE_BD right_swath_width;
  BITCODE_B is_at_range_start;
  BITCODE_B is_at_range_end;
  BITCODE_B is_at_hor_geom_point;
  BITCODE_B is_at_super_elev_critic_station;
  BITCODE_B unknown_254;
  BITCODE_RC unknown_255;
  BITCODE_H unknown_258;
  BITCODE_T unknown_260;
  BITCODE_T unknown_268;
  BITCODE_B unknown_270;
  BITCODE_B unknown_271;
  BITCODE_B unknown_272;
  BITCODE_H def_sample_line_style;
  BITCODE_H def_ls_collector;
  BITCODE_T unknown_288;
  BITCODE_T layer_base_name;
  BITCODE_BL layer_modifier_type;
  BITCODE_T layer_modifier_value;
  BITCODE_BL num_material_lists;
  Dwg_AECCImpSampleLineGroup_material_lists *material_lists;
  BITCODE_BL num_mass_haul_lines;
  BITCODE_H *mass_haul_lines;
  BITCODE_BL num_mass_haul_views;
  BITCODE_H *mass_haul_views;
  BITCODE_BL unknown_274;
} Dwg_AECCImpSampleLineGroup;

/* AeccImpSampleLineLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSampleLineLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
} Dwg_AECCImpSampleLineLabeling;

/* AeccImpSectionBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionBandLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
  BITCODE_BL band_number;
} Dwg_AECCImpSectionBandLabeling;

typedef struct _dwg_AECCImpSectionCorridor_parts
{
  Dwg_AECCCorridorPart part;
} Dwg_AECCImpSectionCorridor_parts;

/* AeccImpSectionCorridor (AeccRoadway.tx) */
typedef struct _dwg_AECCImpSectionCorridor
{
  Dwg_AECCImpSection base;
  BITCODE_BL num_parts;
  Dwg_AECCImpSectionCorridor_parts *parts;
  BITCODE_B unknown_278;
  BITCODE_BD unknown_280;
  BITCODE_BD unknown_288;
  BITCODE_BL unknown_290;
  BITCODE_BL unknown_294;
  BITCODE_BL unknown_298;
} Dwg_AECCImpSectionCorridor;

/* AeccImpSectionLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
  BITCODE_H graph_cross_section_r1;
  Dwg_AECCXRefHeader graph_cross_section;
} Dwg_AECCImpSectionLabeling;

/* AeccImpSectionCorridorPointLabeling (AeccRoadway.dbx) */
typedef struct _dwg_AECCImpSectionCorridorPointLabeling
{
  Dwg_AECCImpSectionLabeling base;
} Dwg_AECCImpSectionCorridorPointLabeling;

/* AeccImpSectionCrossingLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionCrossingLabel
{
  Dwg_AECCImpFeatureLabel base;
  Dwg_AECCXRefHeader unknown_2d0;
} Dwg_AECCImpSectionCrossingLabel;

/* AeccImpSectionDataBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionDataBandLabeling
{
  Dwg_AECCImpSectionBandLabeling base;
} Dwg_AECCImpSectionDataBandLabeling;

/* AeccImpSectionGradeBreakLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionGradeBreakLabeling
{
  Dwg_AECCImpSectionLabeling base;
} Dwg_AECCImpSectionGradeBreakLabeling;

/* AeccImpSectionOffsetLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionOffsetLabeling
{
  Dwg_AECCImpSectionLabeling base;
  BITCODE_BD increment;
} Dwg_AECCImpSectionOffsetLabeling;

/* AeccImpSectionMinorOffsetLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionMinorOffsetLabeling
{
  Dwg_AECCImpSectionOffsetLabeling base;
  BITCODE_H major_labeling;
} Dwg_AECCImpSectionMinorOffsetLabeling;

typedef struct _dwg_AECCSectionNetworkPart_items
{
  BITCODE_B unknown_0;
  BITCODE_3BD location;
  BITCODE_BD station;
  BITCODE_3BD cut_direction;
} Dwg_AECCSectionNetworkPart_items;

/* AECCSectionNetworkPart (AeccNetwork.tx) */
typedef struct _dwg_AECCSectionNetworkPart
{
  BITCODE_H network_part;
  BITCODE_B unknown_20;
  BITCODE_BL type;
  BITCODE_BD section_offset;
  BITCODE_BD structure_offset;
  BITCODE_BL num_items;
  Dwg_AECCSectionNetworkPart_items *items;
} Dwg_AECCSectionNetworkPart;

typedef struct _dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_data
{
  BITCODE_3BD unknown_0;
  BITCODE_BD unknown_18;
  BITCODE_B has_properties;
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_38;
} Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_data;

typedef struct _dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_labels
{
  BITCODE_H unknown_0;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
  BITCODE_BL num_data;
  Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_data *data;
} Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_labels;

/* AECCImpSectionPipeNetwork_ObsoleteLblData (AecBase.tx) */
typedef struct _dwg_AECCImpSectionPipeNetwork_ObsoleteLblData
{
  BITCODE_H unknown_0;
  BITCODE_BL num_labels;
  Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData_labels *labels;
} Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData;

typedef struct _dwg_AECCImpSectionPipeNetwork_parts
{
  Dwg_AECCSectionNetworkPart part;
} Dwg_AECCImpSectionPipeNetwork_parts;

typedef struct _dwg_AECCImpSectionPipeNetwork_obsolete_labels_290
{
  Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData label_data;
} Dwg_AECCImpSectionPipeNetwork_obsolete_labels_290;

typedef struct _dwg_AECCImpSectionPipeNetwork_obsolete_labels_2a8
{
  Dwg_AECCImpSectionPipeNetwork_ObsoleteLblData label_data;
} Dwg_AECCImpSectionPipeNetwork_obsolete_labels_2a8;

/* AeccImpSectionPipeNetwork (AeccNetwork.tx) */
typedef struct _dwg_AECCImpSectionPipeNetwork
{
  Dwg_AECCImpSection base;
  BITCODE_BL num_parts;
  Dwg_AECCImpSectionPipeNetwork_parts *parts;
  BITCODE_BL num_obsolete_labels_290;
  Dwg_AECCImpSectionPipeNetwork_obsolete_labels_290 *obsolete_labels_290;
  BITCODE_BL num_obsolete_labels_2a8;
  Dwg_AECCImpSectionPipeNetwork_obsolete_labels_2a8 *obsolete_labels_2a8;
} Dwg_AECCImpSectionPipeNetwork;

/* AECCSectionPressurePart (AeccPressurePipes.tx) */
typedef struct _dwg_AECCSectionPressurePart
{
  BITCODE_H part_id;
  BITCODE_3BD unknown_20;
  BITCODE_BD unknown_90;
  BITCODE_3BD unknown_38;
  BITCODE_B unknown_98;
  BITCODE_BL num_unknown_50;
  BITCODE_H *unknown_50;
  BITCODE_BL num_unknown_68;
  BITCODE_H *unknown_68;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
} Dwg_AECCSectionPressurePart;

/* AECCSectionPressurePipe (AeccPressurePipes.tx) */
typedef struct _dwg_AECCSectionPressurePipe
{
  BITCODE_H part_id;
  BITCODE_BL unknown_90;
  BITCODE_BL unknown_94;
  BITCODE_3BD unknown_20;
  BITCODE_BD unknown_98;
  BITCODE_3BD unknown_38;
  BITCODE_BL unknown_a0;
  BITCODE_BL num_unknown_50;
  BITCODE_H *unknown_50;
  BITCODE_BL num_unknown_68;
  BITCODE_H *unknown_68;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
} Dwg_AECCSectionPressurePipe;

typedef struct _dwg_AECCImpSectionPressurePipeNetwork_parts_data
{
  Dwg_AECCSectionPressurePart part;
} Dwg_AECCImpSectionPressurePipeNetwork_parts_data;

typedef struct _dwg_AECCImpSectionPressurePipeNetwork_pipes_data
{
  Dwg_AECCSectionPressurePipe pipe;
} Dwg_AECCImpSectionPressurePipeNetwork_pipes_data;

/* AeccImpSectionPressurePipeNetwork (AeccPressurePipes.tx) */
typedef struct _dwg_AECCImpSectionPressurePipeNetwork
{
  Dwg_AECCImpSection base;
  BITCODE_H unknown_278;
  BITCODE_BL num_parts_data;
  Dwg_AECCImpSectionPressurePipeNetwork_parts_data *parts_data;
  BITCODE_BL num_pipes_data;
  Dwg_AECCImpSectionPressurePipeNetwork_pipes_data *pipes_data;
} Dwg_AECCImpSectionPressurePipeNetwork;

typedef struct _dwg_AECCImpSectionProjection_projection_infos
{
  Dwg_AECCProjectionInfo info;
} Dwg_AECCImpSectionProjection_projection_infos;

/* AeccImpSectionProjection (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionProjection
{
  Dwg_AECCImpSection base;
  BITCODE_BL num_projection_infos;
  Dwg_AECCImpSectionProjection_projection_infos *projection_infos;
} Dwg_AECCImpSectionProjection;

/* AeccImpSectionProjectionLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionProjectionLabel
{
  Dwg_AECCImpFeatureLabel base;
  Dwg_AECCXRefHeader unknown_2d0;
} Dwg_AECCImpSectionProjectionLabel;

/* AeccImpSectionSegmentBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionSegmentBandLabeling
{
  Dwg_AECCImpSectionBandLabeling base;
} Dwg_AECCImpSectionSegmentBandLabeling;

/* AeccImpSectionSegmentLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionSegmentLabeling
{
  Dwg_AECCImpSectionLabeling base;
} Dwg_AECCImpSectionSegmentLabeling;

/* AeccImpSectionViewDepthLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionViewDepthLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpSectionViewDepthLabel;

typedef struct _dwg_AECCImpSectionViewQuantityTakeoffTable_materials
{
  BITCODE_TF material_list_id;
  BITCODE_TF material_id;
} Dwg_AECCImpSectionViewQuantityTakeoffTable_materials;

/* AeccImpSectionViewQuantityTakeoffTable (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionViewQuantityTakeoffTable
{
  Dwg_AECCImpScheduleTable base;
  BITCODE_H unknown_2d0;
  BITCODE_BL unknown_2d8;
  BITCODE_BL num_materials;
  Dwg_AECCImpSectionViewQuantityTakeoffTable_materials *materials;
  BITCODE_H unknown_2f8;
} Dwg_AECCImpSectionViewQuantityTakeoffTable;

/* AeccImpSectionalDataBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSectionalDataBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpSectionalDataBandLabeling;

/* AeccImpSheet (AeccLand.tx) */
typedef struct _dwg_AECCImpSheet
{
  Dwg_AECCImpGeo base;
  BITCODE_H sample_line_group;
  BITCODE_H sheet_style;
  BITCODE_BL sheet_number;
  BITCODE_BL section_view_group_number;
} Dwg_AECCImpSheet;

typedef struct _dwg_AECCSmartReferenceArray_references
{
  Dwg_AECCSmartReference reference;
} Dwg_AECCSmartReferenceArray_references;

/* AECCSmartReferenceArray (AecBase.tx) */
typedef struct _dwg_AECCSmartReferenceArray
{
  BITCODE_BL num_references;
  Dwg_AECCSmartReferenceArray_references *references;
} Dwg_AECCSmartReferenceArray;

/* AeccImpSpanningPipeLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpSpanningPipeLabel
{
  Dwg_AECCImpFeatureLabel base;
  Dwg_AECCSmartReferenceArray spanning_pipes;
  Dwg_AECCSmartReferenceArray spanning_structures;
  BITCODE_B is_show_spanning_parts;
} Dwg_AECCImpSpanningPipeLabel;

/* AeccImpSpanningPipeProfileLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpSpanningPipeProfileLabel
{
  Dwg_AECCImpFeatureLabel base;
  BITCODE_H graph;
  Dwg_AECCXRefHeader graph_xref;
  Dwg_AECCSmartReferenceArray item_contexts;
  Dwg_AECCSmartReferenceArray unknown_330;
  BITCODE_B unknown_348;
} Dwg_AECCImpSpanningPipeProfileLabel;

/* AeccImpSpeedBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSpeedBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpSpeedBandLabeling;

/* AeccImpStaElevLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpStaElevLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpStaElevLabel;

/* AeccImpStaOffsetLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpStaOffsetLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpStaOffsetLabel;

typedef struct _dwg_AECCImpStructure_obsolete_labels
{
  BITCODE_3BD location;
  BITCODE_BD unknown_18;
  Dwg_AECCVariantArray properties;
  BITCODE_BL unknown_38;
} Dwg_AECCImpStructure_obsolete_labels;

/* AeccImpStructure (AeccNetwork.tx) */
typedef struct _dwg_AECCImpStructure
{
  Dwg_AECCImpNetworkPart base;
  BITCODE_BL num_obsolete_labels;
  Dwg_AECCImpStructure_obsolete_labels *obsolete_labels;
  Dwg_AEC_ImpObj unknown_278;
  Dwg_AEC_ImpObj unknown_280;
  BITCODE_BD surface_adjustment;
  BITCODE_BD sump_depth;
  BITCODE_BD unknown_298;
  BITCODE_B is_automatic_surface_adjustment;
  BITCODE_BL control_sump_mode;
  BITCODE_H unknown_2a8;
  BITCODE_BD hydraulic_grade_line;
  BITCODE_BD energy_grade_line;
  BITCODE_BD known_capacity;
} Dwg_AECCImpStructure;

/* AeccImpStructureLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpStructureLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpStructureLabel;

/* AeccImpStructureProfileLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpStructureProfileLabel
{
  Dwg_AECCImpPartProfileLabel base;
} Dwg_AECCImpStructureProfileLabel;

/* AeccImpStructureSectionLabel (AeccNetwork.tx) */
typedef struct _dwg_AECCImpStructureSectionLabel
{
  Dwg_AECCImpPartSectionLabel base;
} Dwg_AECCImpStructureSectionLabel;

/* AECCSubassemblyLabelTraits (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyLabelTraits
{
  BITCODE_BL ent_index;
  BITCODE_T unknown_20;
  Dwg_AECCVariantArray properties;
  BITCODE_B unknown_40;
  BITCODE_BL unknown_44;
} Dwg_AECCSubassemblyLabelTraits;

/* AECCSubassemblyLinkLabelTraits (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyLinkLabelTraits
{
  BITCODE_BL ent_index;
  BITCODE_BL unknown_1c;
  BITCODE_T unknown_20;
  Dwg_AECCVariantArray properties;
  BITCODE_B unknown_40;
  BITCODE_BL unknown_44;
} Dwg_AECCSubassemblyLinkLabelTraits;

typedef struct _dwg_AECCImpSubassembly_point_overrides
{
  Dwg_AECCSubassemblyLabelTraits traits;
} Dwg_AECCImpSubassembly_point_overrides;

typedef struct _dwg_AECCImpSubassembly_link_overrides
{
  Dwg_AECCSubassemblyLinkLabelTraits traits;
} Dwg_AECCImpSubassembly_link_overrides;

typedef struct _dwg_AECCImpSubassembly_shape_overrides
{
  Dwg_AECCSubassemblyLabelTraits traits;
} Dwg_AECCImpSubassembly_shape_overrides;

/* AeccImpSubassembly (AeccRoadway.tx) */
typedef struct _dwg_AECCImpSubassembly
{
  Dwg_AECCImpGeo base;
  BITCODE_T unknown_1a0;
  BITCODE_T unknown_1a8;
  BITCODE_T unknown_1b0;
  BITCODE_T unknown_1b8;
  BITCODE_T unknown_1c0;
  BITCODE_T unknown_1c8;
  BITCODE_T unknown_1d0;
  BITCODE_T unknown_1d8;
  BITCODE_H assembly;
  BITCODE_H subassembly_style;
  Dwg_AECCSubassemblyData data;
  BITCODE_H roadway_style_set;
  BITCODE_BL unknown_200;
  BITCODE_BL unknown_204;
  BITCODE_BL unknown_208;
  BITCODE_B unknown_r1;
  BITCODE_BL unknown_20c;
  BITCODE_TF unknown_210;
  BITCODE_B unknown_218;
  BITCODE_BD default_loop_offset_in_layout_mode;
  BITCODE_B unknown_228;
  BITCODE_BL num_point_overrides;
  Dwg_AECCImpSubassembly_point_overrides *point_overrides;
  BITCODE_BL num_link_overrides;
  Dwg_AECCImpSubassembly_link_overrides *link_overrides;
  BITCODE_BL num_shape_overrides;
  Dwg_AECCImpSubassembly_shape_overrides *shape_overrides;
  BITCODE_T unknown_278;
  BITCODE_B unknown_280;
  BITCODE_B unknown_281;
} Dwg_AECCImpSubassembly;

/* AeccImpSuperElevationBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSuperElevationBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpSuperElevationBandLabeling;

typedef struct _dwg_AECCImpSuperelevationDiagram_invisible_components
{
  Dwg_AECCAlignmentCrossSlope component;
} Dwg_AECCImpSuperelevationDiagram_invisible_components;

typedef struct _dwg_AECCImpSuperelevationDiagram_lanes
{
  Dwg_AECCAlignmentCrossSlope cross_slope;
  BITCODE_CMC color;
} Dwg_AECCImpSuperelevationDiagram_lanes;

/* AeccImpSuperelevationDiagram (AeccLand.tx) */
typedef struct _dwg_AECCImpSuperelevationDiagram
{
  Dwg_AECCImpEnt base;
  BITCODE_H alignment;
  BITCODE_H graph_superelevation_style;
  BITCODE_3BD unknown_138;
  BITCODE_BL num_invisible_components;
  Dwg_AECCImpSuperelevationDiagram_invisible_components *invisible_components;
  BITCODE_BL unknown_150;
  BITCODE_BD start_station;
  BITCODE_BD end_station;
  BITCODE_BL num_lanes;
  Dwg_AECCImpSuperelevationDiagram_lanes *lanes;
} Dwg_AECCImpSuperelevationDiagram;

/* AECCSurfaceDef (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDef
{
  BITCODE_BL is_active;
  BITCODE_BL num_guid_bytes;
  BITCODE_TF guid;
  BITCODE_BL unknown_34;
} Dwg_AECCSurfaceDef;

/* AECCSurfaceDefReference (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefReference
{
  Dwg_AECCSurfaceDef base;
  BITCODE_H ref;
  BITCODE_T unknown_40;
} Dwg_AECCSurfaceDefReference;

/* AECCSurfaceDefPointGroup (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefPointGroup
{
  Dwg_AECCSurfaceDefReference base;
} Dwg_AECCSurfaceDefPointGroup;

/* AECCSurfaceDefAddPoint (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefAddPoint
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD location;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
} Dwg_AECCSurfaceDefAddPoint;

/* AECCSurfaceDefDeletePoint (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefDeletePoint
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD location;
  BITCODE_BD unknown_40;
} Dwg_AECCSurfaceDefDeletePoint;

/* AECCSurfaceDefVolume (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefVolume
{
  Dwg_AECCSurfaceDef base;
  BITCODE_H base_surface;
  BITCODE_H comp_surface;
  BITCODE_T unknown_48;
  BITCODE_T unknown_50;
  BITCODE_BD cut_factor;
  BITCODE_BD fill_factor;
} Dwg_AECCSurfaceDefVolume;

/* AECCSurfaceDefVolumeGrid (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefVolumeGrid
{
  Dwg_AECCSurfaceDefVolume base;
  BITCODE_BD unknown_68;
  BITCODE_BD unknown_70;
  BITCODE_BD unknown_78;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
} Dwg_AECCSurfaceDefVolumeGrid;

/* AECCSurfaceDefFile (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefFile
{
  Dwg_AECCSurfaceDef base;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_BL unknown_44;
} Dwg_AECCSurfaceDefFile;

/* AECCSurfaceDefLegacyTinFile (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefLegacyTinFile
{
  Dwg_AECCSurfaceDefFile base;
} Dwg_AECCSurfaceDefLegacyTinFile;

/* AECCSurfaceDefVolumeTin (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefVolumeTin
{
  Dwg_AECCSurfaceDefVolume base;
} Dwg_AECCSurfaceDefVolumeTin;

/* AECCSurfaceDefGridPointFile (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefGridPointFile
{
  Dwg_AECCSurfaceDefFile base;
  BITCODE_B unknown_48;
  BITCODE_BD unknown_50;
} Dwg_AECCSurfaceDefGridPointFile;

/* AECCSurfaceDefMovePoint (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefMovePoint
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD from;
  BITCODE_BD unknown_40;
  BITCODE_BD to;
  BITCODE_BD unknown_50;
} Dwg_AECCSurfaceDefMovePoint;

/* AECCSurfaceDefSwapEdge (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefSwapEdge
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD location;
  BITCODE_BD unknown_40;
} Dwg_AECCSurfaceDefSwapEdge;

/* AECCSurfaceDefSmooth (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefSmooth
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD unknown_38;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BL unknown_50;
  BITCODE_BL num_vec_58;
  BITCODE_3BD *vec_58;
  BITCODE_BL num_points;
  BITCODE_3BD *points;
} Dwg_AECCSurfaceDefSmooth;

/* AECCSurfaceDefPaste (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefPaste
{
  Dwg_AECCSurfaceDefReference base;
} Dwg_AECCSurfaceDefPaste;

typedef struct _dwg_AECCSurfaceDefBreakLine_lines
{
  BITCODE_BL num_points;
  BITCODE_3BD *points;
} Dwg_AECCSurfaceDefBreakLine_lines;

/* AECCSurfaceDefBreakLine (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefBreakLine
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL num_unknown_38;
  BITCODE_H *unknown_38;
  BITCODE_BD min_ordinate_distance;
  BITCODE_T unknown_58;
  BITCODE_BL num_lines;
  Dwg_AECCSurfaceDefBreakLine_lines *lines;
  BITCODE_BL num_unknown_78;
  BITCODE_BL *unknown_78;
  BITCODE_BD supplementing_distance;
  BITCODE_BD weeding_distance;
  BITCODE_BD weeding_angle;
} Dwg_AECCSurfaceDefBreakLine;

/* AECCSurfaceDefBoundary (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefBoundary
{
  Dwg_AECCSurfaceDefBreakLine base;
  BITCODE_BL operation;
  BITCODE_BL is_non_destructive;
} Dwg_AECCSurfaceDefBoundary;

/* AECCSurfaceDefWall (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefWall
{
  Dwg_AECCSurfaceDefBreakLine base;
  BITCODE_BL unknown_a8;
  BITCODE_BL unknown_ac;
  BITCODE_BL unknown_b0;
  BITCODE_BL num_vec_b8;
  BITCODE_BD *vec_b8;
} Dwg_AECCSurfaceDefWall;

/* AECCSurfaceDefRiseLower (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefRiseLower
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD offset;
} Dwg_AECCSurfaceDefRiseLower;

/* AECCSurfaceDefAddGridPoint (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefAddGridPoint
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL x_coordinate;
  BITCODE_BL y_coordinate;
  BITCODE_BD elevation;
} Dwg_AECCSurfaceDefAddGridPoint;

/* AECCSurfaceDefDeleteGridPoint (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefDeleteGridPoint
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL x_coordinate;
  BITCODE_BL y_coordinate;
} Dwg_AECCSurfaceDefDeleteGridPoint;

/* AECCSurfaceDefModifyPoint (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefModifyPoint
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD location;
  BITCODE_BD unknown_40;
  BITCODE_BD elevation;
} Dwg_AECCSurfaceDefModifyPoint;

/* AECCSurfaceDefModifyGridPoint (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefModifyGridPoint
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL x_coordinate;
  BITCODE_BL y_coordinate;
  BITCODE_BD elevation;
} Dwg_AECCSurfaceDefModifyGridPoint;

/* AECCSurfaceDefAddLine (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefAddLine
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD start_point;
  BITCODE_BD unknown_40;
  BITCODE_BD end_point;
  BITCODE_BD unknown_50;
} Dwg_AECCSurfaceDefAddLine;

/* AECCSurfaceDefDeleteLine (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefDeleteLine
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BD location;
  BITCODE_BD unknown_40;
} Dwg_AECCSurfaceDefDeleteLine;

/* AECCSurfaceDefBreakLineNonDestructive (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefBreakLineNonDestructive
{
  Dwg_AECCSurfaceDefBreakLine base;
} Dwg_AECCSurfaceDefBreakLineNonDestructive;

/* AECCSurfaceDefMinimizeFlatAreas (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefMinimizeFlatAreas
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL unknown_38;
  BITCODE_BL unknown_3c;
  BITCODE_BL is_add_points_to_flat_edges;
} Dwg_AECCSurfaceDefMinimizeFlatAreas;

/* AECCSurfaceDefContour (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefContour
{
  Dwg_AECCSurfaceDefBreakLine base;
  BITCODE_BD weeding_distance_r1;
  BITCODE_BD weeding_angle_r1;
  BITCODE_BD supplementing_distance_r1;
  BITCODE_BL unknown_a8;
} Dwg_AECCSurfaceDefContour;

/* AECCSurfaceDefGridPointFile2012 (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefGridPointFile2012
{
  Dwg_AECCSurfaceDefFile base;
  BITCODE_T unknown_58;
  BITCODE_B unknown_48;
  BITCODE_BD unknown_50;
} Dwg_AECCSurfaceDefGridPointFile2012;

/* AECCSurfaceDefGradingGroup (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefGradingGroup
{
  Dwg_AECCSurfaceDefReference base;
} Dwg_AECCSurfaceDefGradingGroup;

/* AECCSurfaceDefPointFile (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefPointFile
{
  Dwg_AECCSurfaceDefFile base;
  BITCODE_H points;
  BITCODE_B unknown_50;
  BITCODE_B unknown_51;
  BITCODE_B unknown_52;
} Dwg_AECCSurfaceDefPointFile;

/* AECCSurfaceDefDrawingObject (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefDrawingObject
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL object_type;
  BITCODE_BL is_maintain_edges;
  BITCODE_T unknown_40;
  BITCODE_BL num_points;
  BITCODE_3BD *points;
} Dwg_AECCSurfaceDefDrawingObject;

/* AECCSurfaceDefXMLFile (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefXMLFile
{
  Dwg_AECCSurfaceDefFile base;
  BITCODE_T unknown_48;
  BITCODE_BL unknown_50;
} Dwg_AECCSurfaceDefXMLFile;

/* AECCSurfaceDefTransform (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefTransform
{
  Dwg_AECCSurfaceDef base;
  Dwg_AECCMatrix3dBinary transform;
  BITCODE_BL transform_type;
} Dwg_AECCSurfaceDefTransform;

/* AECCSurfaceDefDeleteMultipleLines (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefDeleteMultipleLines
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL num_vec_38;
  BITCODE_2RD *vec_38;
} Dwg_AECCSurfaceDefDeleteMultipleLines;

/* AECCSurfaceDefDeleteMultiplePoints (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefDeleteMultiplePoints
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL num_vec_38;
  BITCODE_2RD *vec_38;
} Dwg_AECCSurfaceDefDeleteMultiplePoints;

/* AECCSurfaceDefModifyMultiplePoints (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefModifyMultiplePoints
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL num_vec_38;
  BITCODE_2RD *vec_38;
  BITCODE_BD elevation;
} Dwg_AECCSurfaceDefModifyMultiplePoints;

/* AECCSurfaceDefCreateSnapshot (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefCreateSnapshot
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL unknown_38;
} Dwg_AECCSurfaceDefCreateSnapshot;

/* AECCSurfaceDefFromCorridor (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefFromCorridor
{
  Dwg_AECCSurfaceDefReference base;
  BITCODE_TF unknown_48;
} Dwg_AECCSurfaceDefFromCorridor;

/* AECCSurfaceDefUnknownDrawingObject (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefUnknownDrawingObject
{
  Dwg_AECCSurfaceDefDrawingObject base;
  BITCODE_BL num_unknown_60;
  BITCODE_BL *unknown_60;
} Dwg_AECCSurfaceDefUnknownDrawingObject;

/* AECCSurfaceDefSimplifySurface (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefSimplifySurface
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL unknown_38;
  BITCODE_BL unknown_3c;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BL num_vec_50;
  BITCODE_3BD *vec_50;
  BITCODE_BL unknown_68;
} Dwg_AECCSurfaceDefSimplifySurface;

/* AECCSurfaceDefCreateCropped (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefCreateCropped
{
  Dwg_AECCSurfaceDef base;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_BL unknown_44;
  BITCODE_BL unknown_48;
  BITCODE_BL unknown_4c;
  BITCODE_BL num_vec_50;
  BITCODE_3BD *vec_50;
} Dwg_AECCSurfaceDefCreateCropped;

/* AECCSurfaceDefCreateCroppedByObject (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefCreateCroppedByObject
{
  Dwg_AECCSurfaceDef base;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_BL unknown_44;
  BITCODE_BL unknown_48;
  BITCODE_BL unknown_4c;
  BITCODE_BL unknown_50;
  BITCODE_BL unknown_54;
  BITCODE_BL unknown_58;
  BITCODE_BL unknown_5c;
  BITCODE_2RD unknown_60;
} Dwg_AECCSurfaceDefCreateCroppedByObject;

/* AECCSurfaceDefUnknownSurface (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefUnknownSurface
{
  Dwg_AECCSurfaceDef base;
  BITCODE_H unknown_38;
  BITCODE_T unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_H unknown_50;
  BITCODE_BL unknown_58;
} Dwg_AECCSurfaceDefUnknownSurface;

/* AECCSurfaceDefAddMultiplePoints (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefAddMultiplePoints
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL num_points;
  BITCODE_3BD *points;
} Dwg_AECCSurfaceDefAddMultiplePoints;

/* AECCSurfaceDefAddFromIMXFile (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefAddFromIMXFile
{
  Dwg_AECCSurfaceDefFile base;
  BITCODE_T unknown_48;
  BITCODE_T unknown_50;
  BITCODE_T unknown_58;
  BITCODE_BL unknown_60;
} Dwg_AECCSurfaceDefAddFromIMXFile;

/* AECCSurfaceDefExtrapolate (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceDefExtrapolate
{
  Dwg_AECCSurfaceDef base;
  BITCODE_BL num_vec_38;
  BITCODE_3BD *vec_38;
  BITCODE_BD offset;
} Dwg_AECCSurfaceDefExtrapolate;

/* AECCImpSurface_Def (AecBase.tx) */
typedef struct _dwg_AECCImpSurface_Def
{
  BITCODE_BL type;
  Dwg_AECCSurfaceDefPointGroup point_group;
  Dwg_AECCSurfaceDefAddPoint add_point;
  Dwg_AECCSurfaceDefDeletePoint delete_point;
  Dwg_AECCSurfaceDefVolumeGrid volume_grid;
  Dwg_AECCSurfaceDefLegacyTinFile legacy_tin_file;
  Dwg_AECCSurfaceDefVolumeTin volume_tin;
  Dwg_AECCSurfaceDefGridPointFile grid_point_file;
  Dwg_AECCSurfaceDefMovePoint move_point;
  Dwg_AECCSurfaceDefSwapEdge swap_edge;
  Dwg_AECCSurfaceDefSmooth smooth;
  Dwg_AECCSurfaceDefPaste paste;
  Dwg_AECCSurfaceDefBoundary boundary;
  Dwg_AECCSurfaceDefBreakLine break_line;
  Dwg_AECCSurfaceDefWall wall;
  Dwg_AECCSurfaceDefRiseLower rise_lower;
  Dwg_AECCSurfaceDefAddGridPoint add_grid_point;
  Dwg_AECCSurfaceDefDeleteGridPoint delete_grid_point;
  Dwg_AECCSurfaceDefModifyPoint modify_point;
  Dwg_AECCSurfaceDefModifyGridPoint modify_grid_point;
  Dwg_AECCSurfaceDefAddLine add_line;
  Dwg_AECCSurfaceDefDeleteLine delete_line;
  Dwg_AECCSurfaceDefBreakLineNonDestructive break_line_non_destructive;
  Dwg_AECCSurfaceDefMinimizeFlatAreas minimize_flat_areas;
  Dwg_AECCSurfaceDefContour contour;
  Dwg_AECCSurfaceDefGridPointFile2012 grid_point_file_2012;
  Dwg_AECCSurfaceDefGradingGroup grading_group;
  Dwg_AECCSurfaceDefPointFile point_file;
  Dwg_AECCSurfaceDefDrawingObject drawing_object;
  Dwg_AECCSurfaceDefXMLFile xml_file;
  Dwg_AECCSurfaceDefTransform transform;
  Dwg_AECCSurfaceDefDeleteMultipleLines delete_multiple_lines;
  Dwg_AECCSurfaceDefDeleteMultiplePoints delete_multiple_points;
  Dwg_AECCSurfaceDefModifyMultiplePoints modify_multiple_points;
  Dwg_AECCSurfaceDefCreateSnapshot create_snapshot;
  Dwg_AECCSurfaceDefFromCorridor from_corridor;
  Dwg_AECCSurfaceDefUnknownDrawingObject unknown_drawing_object;
  Dwg_AECCSurfaceDefSimplifySurface simplify_surface;
  Dwg_AECCSurfaceDefCreateCropped create_cropped;
  Dwg_AECCSurfaceDefCreateCroppedByObject create_cropped_by_object;
  Dwg_AECCSurfaceDefUnknownSurface unknown_surface;
  Dwg_AECCSurfaceDefAddMultiplePoints add_multiple_points;
  Dwg_AECCSurfaceDefAddFromIMXFile add_from_imx_file;
  Dwg_AECCSurfaceDefExtrapolate extrapolate;
} Dwg_AECCImpSurface_Def;

/* AECCSurfaceAnalysisNode (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceAnalysisNode
{
  BITCODE_CMC major_color;
  BITCODE_BD min_value;
  BITCODE_BD max_value;
  BITCODE_BD min_aux_value;
  BITCODE_BD max_aux_value;
  BITCODE_2RD min_point;
  BITCODE_2RD max_point;
  BITCODE_BL unknown_78;
  BITCODE_BL unknown_7c;
  BITCODE_BD unknown_80;
  BITCODE_H minor_linetype;
  BITCODE_H major_linetype;
  BITCODE_CMC minor_color;
  BITCODE_CMC unknown_b8;
  BITCODE_T unknown_d8;
  BITCODE_BS unknown_e0;
  BITCODE_BS minor_line_weight;
  BITCODE_BS major_line_weight;
  BITCODE_BL unknown_ec;
  BITCODE_T unknown_f0;
  BITCODE_BL num_unknown_f8;
  BITCODE_BL *unknown_f8;
} Dwg_AECCSurfaceAnalysisNode;

/* AECCWatershedOffset (AeccLand.tx) */
typedef struct _dwg_AECCWatershedOffset
{
  BITCODE_BL unknown_18;
  BITCODE_3BD unknown_20;
  BITCODE_3BD unknown_38;
} Dwg_AECCWatershedOffset;

/* AECCWatershed (AeccLand.tx) */
typedef struct _dwg_AECCWatershed
{
  BITCODE_BL id;
  BITCODE_BL num_boundary;
  BITCODE_3BD *boundary;
  BITCODE_3BD unknown_38;
  BITCODE_3BD unknown_50;
} Dwg_AECCWatershed;

/* AECCWatershedBPoint (AeccLand.tx) */
typedef struct _dwg_AECCWatershedBPoint
{
  Dwg_AECCWatershed base;
  BITCODE_BL num_vec_68;
  BITCODE_3BD *vec_68;
  BITCODE_BL num_target_points;
  BITCODE_3BD *target_points;
} Dwg_AECCWatershedBPoint;

/* AECCWatershedBSegment (AeccLand.tx) */
typedef struct _dwg_AECCWatershedBSegment
{
  Dwg_AECCWatershed base;
  BITCODE_BL num_target_segment;
  BITCODE_3BD *target_segment;
  BITCODE_BL unknown_80;
} Dwg_AECCWatershedBSegment;

/* AECCWatershedDepression (AeccLand.tx) */
typedef struct _dwg_AECCWatershedDepression
{
  Dwg_AECCWatershed base;
  BITCODE_BL num_unknown_68;
  BITCODE_3BD *unknown_68;
  BITCODE_BL num_unknown_c0;
  BITCODE_BL *unknown_c0;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
  BITCODE_BL num_unknown_90;
  BITCODE_3BD *unknown_90;
  BITCODE_BL num_target_points;
  BITCODE_3BD *target_points;
} Dwg_AECCWatershedDepression;

/* AECCWatershedFlatArea (AeccLand.tx) */
typedef struct _dwg_AECCWatershedFlatArea
{
  Dwg_AECCWatershed base;
  BITCODE_BL num_vec_68;
  BITCODE_BL *vec_68;
  BITCODE_BL unknown_80;
  BITCODE_BL unknown_84;
} Dwg_AECCWatershedFlatArea;

/* AECCWatershedMultiDrain (AeccLand.tx) */
typedef struct _dwg_AECCWatershedMultiDrain
{
  Dwg_AECCWatershed base;
  BITCODE_BL num_vec_68;
  BITCODE_BL *vec_68;
  BITCODE_BL unknown_80;
  BITCODE_BL num_target_points;
  BITCODE_3BD *target_points;
} Dwg_AECCWatershedMultiDrain;

/* AECCWatershedMultiDrainNotch (AeccLand.tx) */
typedef struct _dwg_AECCWatershedMultiDrainNotch
{
  Dwg_AECCWatershed base;
  BITCODE_BL num_vec_68;
  BITCODE_BL *vec_68;
  BITCODE_BL unknown_80;
  BITCODE_BL num_target_segment;
  BITCODE_3BD *target_segment;
} Dwg_AECCWatershedMultiDrainNotch;

/* AECCImpSurface_Watershed (AecBase.tx) */
typedef struct _dwg_AECCImpSurface_Watershed
{
  BITCODE_BL type;
  Dwg_AECCWatershedBPoint boundary_point;
  Dwg_AECCWatershedBSegment boundary_segment;
  Dwg_AECCWatershedDepression depression;
  Dwg_AECCWatershedFlatArea flat_area;
  Dwg_AECCWatershedMultiDrain multi_drain;
  Dwg_AECCWatershedMultiDrainNotch multi_drain_notch;
} Dwg_AECCImpSurface_Watershed;

typedef struct _dwg_AECCImpSurface_definitions
{
  Dwg_AECCImpSurface_Def definition;
} Dwg_AECCImpSurface_definitions;

typedef struct _dwg_AECCImpSurface_elevation_analysis
{
  Dwg_AECCSurfaceAnalysisNode node;
} Dwg_AECCImpSurface_elevation_analysis;

typedef struct _dwg_AECCImpSurface_slope_analysis
{
  Dwg_AECCSurfaceAnalysisNode node;
} Dwg_AECCImpSurface_slope_analysis;

typedef struct _dwg_AECCImpSurface_direction_analysis
{
  Dwg_AECCSurfaceAnalysisNode node;
} Dwg_AECCImpSurface_direction_analysis;

typedef struct _dwg_AECCImpSurface_slope_arrow_analysis
{
  Dwg_AECCSurfaceAnalysisNode node;
} Dwg_AECCImpSurface_slope_arrow_analysis;

typedef struct _dwg_AECCImpSurface_contour_analysis
{
  Dwg_AECCSurfaceAnalysisNode node;
} Dwg_AECCImpSurface_contour_analysis;

typedef struct _dwg_AECCImpSurface_user_contour_analysis
{
  Dwg_AECCSurfaceAnalysisNode node;
} Dwg_AECCImpSurface_user_contour_analysis;

typedef struct _dwg_AECCImpSurface_watershed_analysis
{
  Dwg_AECCSurfaceAnalysisNode node;
} Dwg_AECCImpSurface_watershed_analysis;

typedef struct _dwg_AECCImpSurface_unknown_448
{
  BITCODE_H unknown_0;
  BITCODE_H unknown_8;
  BITCODE_H unknown_10;
  BITCODE_H unknown_18;
} Dwg_AECCImpSurface_unknown_448;

typedef struct _dwg_AECCImpSurface_obsolete_labels
{
  BITCODE_BL unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BL unknown_10;
  BITCODE_B unknown_14;
  BITCODE_RC unknown_15;
  BITCODE_H unknown_18;
  BITCODE_3BD unknown_20;
  BITCODE_3BD unknown_38;
  BITCODE_BL unknown_50;
  BITCODE_3BD unknown_58;
  BITCODE_3BD unknown_70;
} Dwg_AECCImpSurface_obsolete_labels;

typedef struct _dwg_AECCImpSurface_watershed_offsets
{
  Dwg_AECCWatershedOffset offset;
} Dwg_AECCImpSurface_watershed_offsets;

typedef struct _dwg_AECCImpSurface_watersheds
{
  Dwg_AECCImpSurface_Watershed watershed;
} Dwg_AECCImpSurface_watersheds;

/* AeccImpSurface (AeccLand.tx) */
typedef struct _dwg_AECCImpSurface
{
  Dwg_AECCImpGeo base;
  BITCODE_BL unknown_1a0;
  BITCODE_BL num_definitions;
  BITCODE_BL unknown_1a4;
  BITCODE_BL unknown_1a8;
  BITCODE_BL unknown_1ac;
  BITCODE_BL unknown_1b0;
  BITCODE_BL unknown_1b4;
  BITCODE_BL unknown_1b8;
  Dwg_AECCImpSurface_definitions *definitions;
  BITCODE_RC num_elevation_analysis;
  Dwg_AECCImpSurface_elevation_analysis *elevation_analysis;
  BITCODE_RC num_slope_analysis;
  Dwg_AECCImpSurface_slope_analysis *slope_analysis;
  BITCODE_RC num_direction_analysis;
  Dwg_AECCImpSurface_direction_analysis *direction_analysis;
  BITCODE_RC num_slope_arrow_analysis;
  Dwg_AECCImpSurface_slope_arrow_analysis *slope_arrow_analysis;
  BITCODE_RC num_contour_analysis;
  Dwg_AECCImpSurface_contour_analysis *contour_analysis;
  BITCODE_RC num_user_contour_analysis;
  Dwg_AECCImpSurface_user_contour_analysis *user_contour_analysis;
  BITCODE_BL num_watershed_analysis;
  Dwg_AECCImpSurface_watershed_analysis *watershed_analysis;
  BITCODE_BD unknown_280;
  BITCODE_B unknown_288;
  BITCODE_B unknown_289;
  BITCODE_B is_copy_deleted_dependencies;
  BITCODE_BL num_unknown_448;
  Dwg_AECCImpSurface_unknown_448 *unknown_448;
  BITCODE_BL unknown_290_r1;
  BITCODE_BL num_obsolete_labels;
  Dwg_AECCImpSurface_obsolete_labels *obsolete_labels;
  BITCODE_BL unknown_28c;
  BITCODE_BL unknown_290;
  BITCODE_B unknown_294;
  BITCODE_H unknown_298;
  BITCODE_BL unknown_2a0;
  BITCODE_BL num_watershed_offsets;
  Dwg_AECCImpSurface_watershed_offsets *watershed_offsets;
  BITCODE_B unknown_2c0;
  BITCODE_BL num_watersheds;
  Dwg_AECCImpSurface_watersheds *watersheds;
  BITCODE_B is_auto_rebuild;
  BITCODE_BL filter;
  BITCODE_BL num_mask_reactors;
  BITCODE_H *mask_reactors;
  BITCODE_H unknown_r1;
  BITCODE_BL num_unknown_460;
  BITCODE_H *unknown_460;
  BITCODE_B is_draped;
  BITCODE_BD drape_size;
  BITCODE_BD unknown_488;
  BITCODE_BD drape_location;
  BITCODE_BD unknown_498;
} Dwg_AECCImpSurface;

/* AeccImpSurfaceContourLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpSurfaceContourLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
  BITCODE_BL num_vec_290;
  BITCODE_3BD *vec_290;
  BITCODE_B is_display_label_line;
  BITCODE_B is_display_major_labels;
  BITCODE_B is_display_minor_labels;
  BITCODE_B is_display_user_labels;
  BITCODE_H major_label_style;
  BITCODE_H minor_label_style;
  BITCODE_H user_label_style;
} Dwg_AECCImpSurfaceContourLabeling;

/* AeccImpSurfaceElevLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpSurfaceElevLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpSurfaceElevLabel;

typedef struct _dwg_AECCImpSurfaceGrid_GridData_x_base_positions
{
  BITCODE_RL value;
} Dwg_AECCImpSurfaceGrid_GridData_x_base_positions;

typedef struct _dwg_AECCImpSurfaceGrid_GridData_x_base_offsets
{
  BITCODE_RL value;
} Dwg_AECCImpSurfaceGrid_GridData_x_base_offsets;

typedef struct _dwg_AECCImpSurfaceGrid_GridData_points
{
  BITCODE_RD unknown_0;
  BITCODE_RL unknown_8;
  BITCODE_RL unknown_c;
} Dwg_AECCImpSurfaceGrid_GridData_points;

/* AECCImpSurfaceGrid_GridData (AecBase.tx) */
typedef struct _dwg_AECCImpSurfaceGrid_GridData
{
  BITCODE_TF unknown_28;
  BITCODE_BD unknown_30;
  BITCODE_BD unknown_38;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_BL unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_BD unknown_68;
  BITCODE_BL x_dim;
  BITCODE_BL x_base;
  BITCODE_BL y_dim;
  BITCODE_BL y_base;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
  BITCODE_BL point_count;
  BITCODE_BL cell_count;
  Dwg_AECCImpSurfaceGrid_GridData_x_base_positions *x_base_positions;
  Dwg_AECCImpSurfaceGrid_GridData_x_base_offsets *x_base_offsets;
  BITCODE_RL num_points;
  Dwg_AECCImpSurfaceGrid_GridData_points *points;
  BITCODE_BL unknown_e0;
  BITCODE_BL unknown_e4;
} Dwg_AECCImpSurfaceGrid_GridData;

typedef struct _dwg_AECCImpSurfaceGrid_Data_sub_grids
{
  BITCODE_BD origin_x;
  BITCODE_BD origin_y;
  BITCODE_BD cell_x;
  BITCODE_BD cell_y;
  BITCODE_BD rotation;
  Dwg_AECCImpSurfaceGrid_GridData data;
} Dwg_AECCImpSurfaceGrid_Data_sub_grids;

/* AECCImpSurfaceGrid_Data (AecBase.tx) */
typedef struct _dwg_AECCImpSurfaceGrid_Data
{
  Dwg_AECCImpSurfaceGrid_GridData data;
  BITCODE_BL num_sub_grids;
  Dwg_AECCImpSurfaceGrid_Data_sub_grids *sub_grids;
} Dwg_AECCImpSurfaceGrid_Data;

/* AeccImpSurfaceGrid (AeccLand.tx) */
typedef struct _dwg_AECCImpSurfaceGrid
{
  Dwg_AECCImpSurface base;
  BITCODE_T name;
  BITCODE_T description;
  BITCODE_H style;
  BITCODE_T external_file;
  BITCODE_BD origin_x;
  BITCODE_BD origin_y;
  BITCODE_BD cell_x;
  BITCODE_BD cell_y;
  BITCODE_BD rotation;
  BITCODE_B has_external_file; /* external_file is not empty */
  Dwg_AECCImpSurfaceGrid_Data grid_data;
  Dwg_AECCImpSurfaceGrid_Data grid_data_r1;
} Dwg_AECCImpSurfaceGrid;

/* AeccImpSurfaceSlopeLabel (AeccLand.tx) */
typedef struct _dwg_AECCImpSurfaceSlopeLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpSurfaceSlopeLabel;

typedef struct _dwg_AECCTinTriangulator_points_r1_a
{
  BITCODE_RL flags;
  BITCODE_RL unknown_4;
  BITCODE_RD x;
  BITCODE_RD y;
  BITCODE_RD z;
} Dwg_AECCTinTriangulator_points_r1_a;

typedef struct _dwg_AECCTinTriangulator_points_r1
{
  BITCODE_RL flags;
  BITCODE_RL unknown_4;
  BITCODE_RD x;
  BITCODE_RD y;
  BITCODE_RD z;
} Dwg_AECCTinTriangulator_points_r1;

typedef struct _dwg_AECCTinTriangulator_points_r1_b
{
  BITCODE_RL flags;
  BITCODE_RL unknown_4;
  BITCODE_RD x;
  BITCODE_RD y;
  BITCODE_RD z;
} Dwg_AECCTinTriangulator_points_r1_b;

typedef struct _dwg_AECCTinTriangulator_points_r1_c
{
  BITCODE_RL flags;
  BITCODE_RL unknown_4;
  BITCODE_RD x;
  BITCODE_RD y;
  BITCODE_RD z;
} Dwg_AECCTinTriangulator_points_r1_c;

typedef struct _dwg_AECCTinTriangulator_values
{
  BITCODE_RL value;
} Dwg_AECCTinTriangulator_values;

typedef struct _dwg_AECCTinTriangulator_triangles_r1
{
  Dwg_AECCTinTriangulator_values *values;
} Dwg_AECCTinTriangulator_triangles_r1;

typedef struct _dwg_AECCTinTriangulator_unknown_30
{
  BITCODE_BL value;
} Dwg_AECCTinTriangulator_unknown_30;

typedef struct _dwg_AECCTinTriangulator_points
{
  BITCODE_RL flags;
  BITCODE_RL unknown_4;
  BITCODE_RD x;
  BITCODE_RD y;
  BITCODE_RD z;
} Dwg_AECCTinTriangulator_points;

typedef struct _dwg_AECCTinTriangulator_triangles
{
  Dwg_AECCTinTriangulator_values *values;
} Dwg_AECCTinTriangulator_triangles;

typedef struct _dwg_AECCTinTriangulator_triangles_2
{
  Dwg_AECCTinTriangulator_values *values;
} Dwg_AECCTinTriangulator_triangles_2;

/* AECCTinTriangulator (AecBase.tx) */
typedef struct _dwg_AECCTinTriangulator
{
  BITCODE_BL unknown_r1_a;
  BITCODE_BL unknown_r1_b;
  BITCODE_BL num_points_r1_a;
  Dwg_AECCTinTriangulator_points_r1_a *points_r1_a;
  BITCODE_BL unknown_r1_c;
  BITCODE_BL num_points_r1;
  Dwg_AECCTinTriangulator_points_r1 *points_r1;
  BITCODE_BL unknown_r1_d;
  BITCODE_BL num_points_r1_b;
  Dwg_AECCTinTriangulator_points_r1_b *points_r1_b;
  BITCODE_BL unknown_r1_e;
  BITCODE_BL num_points_r1_c;
  Dwg_AECCTinTriangulator_points_r1_c *points_r1_c;
  BITCODE_BL num_triangles_r1;
  Dwg_AECCTinTriangulator_triangles_r1 *triangles_r1;
  BITCODE_TF unknown_0;
  BITCODE_BL num_points;
  Dwg_AECCTinTriangulator_unknown_30 *unknown_30;
  Dwg_AECCTinTriangulator_points *points;
  BITCODE_BL num_triangles;
  Dwg_AECCTinTriangulator_triangles *triangles;
  BITCODE_BL num_triangles_2;
  Dwg_AECCTinTriangulator_triangles_2 *triangles_2;
} Dwg_AECCTinTriangulator;

/* AECCImpSurfaceTin_Data (AecBase.tx) */
typedef struct _dwg_AECCImpSurfaceTin_Data
{
  Dwg_AECCTinTriangulator triangulator;
  BITCODE_BL unknown_588;
  Dwg_AECCTinTriangulator triangulator_2;
} Dwg_AECCImpSurfaceTin_Data;

/* AeccImpSurfaceTin (AeccLand.tx) */
typedef struct _dwg_AECCImpSurfaceTin
{
  Dwg_AECCImpSurface base;
  BITCODE_T name;
  BITCODE_T description;
  BITCODE_H style;
  BITCODE_BL unknown_4b0;
  BITCODE_B is_convert_proximity_breaklines_to_standard;
  BITCODE_BL is_use_max_elevation_limit;
  BITCODE_BD max_triangle_length;
  BITCODE_BD min_elevation;
  BITCODE_BD max_elevation;
  BITCODE_T external_file;
  BITCODE_B has_external_file; /* external_file is not empty */
  Dwg_AECCImpSurfaceTin_Data tin_data;
  Dwg_AECCImpSurfaceTin_Data tin_data_r1;
  BITCODE_BL unknown_640;
} Dwg_AECCImpSurfaceTin;

/* AeccImpSvFigure (AeccSurvey.tx) */
typedef struct _dwg_AECCImpSvFigure
{
  Dwg_AECCImpFeatureLine base;
  BITCODE_TF unknown_1b0;
  BITCODE_BL unknown_1c0;
  BITCODE_BL unknown_1c4;
  BITCODE_B is_lot_line;
  BITCODE_B is_break_line;
  BITCODE_H lot_line;
  BITCODE_H face;
  BITCODE_B unknown_1e0;
  BITCODE_T unknown_1e8;
  BITCODE_BL unknown_1f0;
  BITCODE_TF unknown_1f4;
  BITCODE_BL num_unknown_208;
  BITCODE_3BD *unknown_208;
} Dwg_AECCImpSvFigure;

/* AeccImpSvFigureLabel (AeccSurvey.tx) */
typedef struct _dwg_AECCImpSvFigureLabel
{
  Dwg_AECCImpFeatureLabel base;
} Dwg_AECCImpSvFigureLabel;

/* AeccImpSvFigureSegmentLabel (AeccSurvey.tx) */
typedef struct _dwg_AECCImpSvFigureSegmentLabel
{
  Dwg_AECCImpGeneralLabel base;
} Dwg_AECCImpSvFigureSegmentLabel;

/* AECCSurveyPoint (AeccSurvey.tx) */
typedef struct _dwg_AECCSurveyPoint
{
  BITCODE_BL parent_setup_index;
  BITCODE_BL number;
  BITCODE_BL type;
  BITCODE_3BD unknown_28;
} Dwg_AECCSurveyPoint;

/* AECCSvNetworkSetup (AeccSurvey.tx) */
typedef struct _dwg_AECCSvNetworkSetup
{
  BITCODE_BL number;
  BITCODE_BL unknown_40;
  BITCODE_BL first_point_index;
  BITCODE_BL second_point_index;
  BITCODE_BL num_sideshot_point_indices;
  BITCODE_BL *sideshot_point_indices;
} Dwg_AECCSvNetworkSetup;

typedef struct _dwg_AECCImpSvNetwork_survey_points
{
  Dwg_AECCSurveyPoint point;
  BITCODE_BL index;
} Dwg_AECCImpSvNetwork_survey_points;

typedef struct _dwg_AECCImpSvNetwork_descriptions
{
  BITCODE_BL key;
  BITCODE_BL unknown_28;
  BITCODE_T unknown_30;
  BITCODE_T unknown_38;
} Dwg_AECCImpSvNetwork_descriptions;

typedef struct _dwg_AECCImpSvNetwork_setups
{
  Dwg_AECCSvNetworkSetup setup;
} Dwg_AECCImpSvNetwork_setups;

typedef struct _dwg_AECCImpSvNetwork_unknown_270
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL unknown_8;
  BITCODE_BL unknown_c;
  BITCODE_3BD unknown_10;
} Dwg_AECCImpSvNetwork_unknown_270;

typedef struct _dwg_AECCImpSvNetwork_directions
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_c;
  BITCODE_BL unknown_4;
  BITCODE_BL unknown_8;
} Dwg_AECCImpSvNetwork_directions;

typedef struct _dwg_AECCImpSvNetwork_unknown_240
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL unknown_8;
} Dwg_AECCImpSvNetwork_unknown_240;

typedef struct _dwg_AECCImpSvNetwork_unknown_258
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL unknown_8;
} Dwg_AECCImpSvNetwork_unknown_258;

typedef struct _dwg_AECCImpSvNetwork_points
{
  BITCODE_BL unknown_0;
  BITCODE_3BD location;
  BITCODE_BL unknown_20;
  BITCODE_BL unknown_24;
  BITCODE_T unknown_28;
  BITCODE_BD unknown_30;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_B unknown_44;
  BITCODE_B unknown_45;
  BITCODE_B unknown_46;
  BITCODE_BL unknown_48;
} Dwg_AECCImpSvNetwork_points;

typedef struct _dwg_AECCImpSvNetwork_sideshot_points
{
  BITCODE_BL unknown_0;
  BITCODE_3BD location;
  BITCODE_BL unknown_20;
  BITCODE_BL unknown_24;
  BITCODE_T unknown_28;
  BITCODE_BD unknown_30;
  BITCODE_T unknown_38;
  BITCODE_BL unknown_40;
  BITCODE_B unknown_44;
  BITCODE_B unknown_45;
  BITCODE_B unknown_46;
  BITCODE_BL unknown_48;
} Dwg_AECCImpSvNetwork_sideshot_points;

typedef struct _dwg_AECCImpSvNetwork_old_setups
{
  Dwg_AECCImpSvNetwork_points *points;
  BITCODE_BL num_sideshot_points;
  Dwg_AECCImpSvNetwork_sideshot_points *sideshot_points;
} Dwg_AECCImpSvNetwork_old_setups;

typedef struct _dwg_AECCImpSvNetwork_old_lines
{
  BITCODE_3BD start;
  BITCODE_3BD end;
} Dwg_AECCImpSvNetwork_old_lines;

/* AeccImpSvNetwork (AeccSurvey.tx) */
typedef struct _dwg_AECCImpSvNetwork
{
  Dwg_AECCImpEnt base;
  BITCODE_H sv_network_style;
  BITCODE_TF guid;
  BITCODE_BL unknown_140;
  BITCODE_BL unknown_144;
  BITCODE_BL unknown_148;
  BITCODE_BL num_survey_points;
  Dwg_AECCImpSvNetwork_survey_points *survey_points;
  BITCODE_BL num_descriptions;
  Dwg_AECCImpSvNetwork_descriptions *descriptions;
  BITCODE_BL num_control_point_indices;
  BITCODE_BL *control_point_indices;
  BITCODE_BL num_unk_control_points;
  BITCODE_BL *unk_control_points;
  BITCODE_BL num_non_control_point_indices;
  BITCODE_BL *non_control_point_indices;
  BITCODE_BL num_sideshot_point_indices;
  BITCODE_BL *sideshot_point_indices;
  BITCODE_BL num_setups;
  Dwg_AECCImpSvNetwork_setups *setups;
  BITCODE_BL num_unknown_270;
  Dwg_AECCImpSvNetwork_unknown_270 *unknown_270;
  BITCODE_BL num_directions;
  Dwg_AECCImpSvNetwork_directions *directions;
  BITCODE_BL num_unknown_240;
  Dwg_AECCImpSvNetwork_unknown_240 *unknown_240;
  BITCODE_BL num_unknown_258;
  Dwg_AECCImpSvNetwork_unknown_258 *unknown_258;
  BITCODE_BL unknown_288;
  BITCODE_BL unknown_28c;
  BITCODE_BL num_old_setups;
  Dwg_AECCImpSvNetwork_old_setups *old_setups;
  BITCODE_TF guid_r1;
  BITCODE_BL unknown_140_r1;
  BITCODE_BL unknown_144_r1;
  BITCODE_BL unknown_148_r1;
  BITCODE_BL num_old_lines;
  Dwg_AECCImpSvNetwork_old_lines *old_lines;
  BITCODE_BL unknown_14c;
} Dwg_AECCImpSvNetwork;

/* AECCVATangent2PtImp (AecBase.tx) */
typedef struct _dwg_AECCVATangent2PtImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_2RD start_point;
  BITCODE_2RD end_point;
} Dwg_AECCVATangent2PtImp;

/* AECCVATangentThrPtImp (AecBase.tx) */
typedef struct _dwg_AECCVATangentThrPtImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_2RD unknown_58;
} Dwg_AECCVATangentThrPtImp;

/* AECCVACircularCurveImp (AecBase.tx) */
typedef struct _dwg_AECCVACircularCurveImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_BD unknown_90;
} Dwg_AECCVACircularCurveImp;

/* AECCVAArcPointImp (AecBase.tx) */
typedef struct _dwg_AECCVAArcPointImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_2RD unknown_58;
} Dwg_AECCVAArcPointImp;

/* AECCVAArcRadiusImp (AecBase.tx) */
typedef struct _dwg_AECCVAArcRadiusImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_BD unknown_58;
} Dwg_AECCVAArcRadiusImp;

/* AECCVACircularCurve3ThroughPtImp (AecBase.tx) */
typedef struct _dwg_AECCVACircularCurve3ThroughPtImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_2RD unknown_58;
  BITCODE_2RD unknown_68;
  BITCODE_2RD unknown_78;
} Dwg_AECCVACircularCurve3ThroughPtImp;

/* AECCVACurveImp_Curve2009Data (AecBase.tx) */
typedef struct _dwg_AECCVACurveImp_Curve2009Data
{
  BITCODE_B unknown_0;
  BITCODE_T unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
} Dwg_AECCVACurveImp_Curve2009Data;

/* AECCVACurveFreeBaseImp (AecBase.tx) */
typedef struct _dwg_AECCVACurveFreeBaseImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_BD unknown_90;
  BITCODE_BL is_crest;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  Dwg_AECCVACurveImp_Curve2009Data unknown_68;
} Dwg_AECCVACurveFreeBaseImp;

/* AECCVACurveFreePointImp (AecBase.tx) */
typedef struct _dwg_AECCVACurveFreePointImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_2RD unknown_90;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  Dwg_AECCVACurveImp_Curve2009Data unknown_68;
} Dwg_AECCVACurveFreePointImp;

/* AECCVACurve3PtImp (AecBase.tx) */
typedef struct _dwg_AECCVACurve3PtImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_2RD start_point;
  BITCODE_2RD unknown_a0;
  BITCODE_2RD end_point;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  Dwg_AECCVACurveImp_Curve2009Data unknown_68;
} Dwg_AECCVACurve3PtImp;

/* AECCVACurve2PtGradeImp (AecBase.tx) */
typedef struct _dwg_AECCVACurve2PtGradeImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_2RD start_point;
  BITCODE_2RD end_point;
  BITCODE_BL unknown_b0;
  BITCODE_BD unknown_b8;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  Dwg_AECCVACurveImp_Curve2009Data unknown_68;
} Dwg_AECCVACurve2PtGradeImp;

/* AECCVACurve2PtParImp (AecBase.tx) */
typedef struct _dwg_AECCVACurve2PtParImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_2RD start_point;
  BITCODE_2RD end_point;
  BITCODE_BL is_crest;
  BITCODE_BL unknown_b4;
  BITCODE_BD unknown_b8;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  Dwg_AECCVACurveImp_Curve2009Data unknown_68;
} Dwg_AECCVACurve2PtParImp;

/* AECCVACurveFromEntParamImp (AecBase.tx) */
typedef struct _dwg_AECCVACurveFromEntParamImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_2RD unknown_90;
  BITCODE_BL unknown_a0;
  BITCODE_BL unknown_a4;
  BITCODE_BD unknown_a8;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  Dwg_AECCVACurveImp_Curve2009Data unknown_68;
} Dwg_AECCVACurveFromEntParamImp;

/* AECCVACurveFromEntPointGradeImp (AecBase.tx) */
typedef struct _dwg_AECCVACurveFromEntPointGradeImp
{
  Dwg_AECCVACurveImp base;
  BITCODE_2RD unknown_90;
  BITCODE_BL unknown_a0;
  BITCODE_BD unknown_a8;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  Dwg_AECCVACurveImp_Curve2009Data unknown_68;
} Dwg_AECCVACurveFromEntPointGradeImp;

/* AECCVAAsymmetricParabolaImp (AecBase.tx) */
typedef struct _dwg_AECCVAAsymmetricParabolaImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
} Dwg_AECCVAAsymmetricParabolaImp;

/* AECCVAUnkEntityImp (AecBase.tx) */
typedef struct _dwg_AECCVAUnkEntityImp
{
  Dwg_AECCVAEntityImp base;
  BITCODE_2RD start_point;
  BITCODE_2RD end_point;
} Dwg_AECCVAUnkEntityImp;

/* AECCImpVAlignment_Entity (AecBase.tx) */
typedef struct _dwg_AECCImpVAlignment_Entity
{
  BITCODE_BL type;
  BITCODE_BL sub_type;
  Dwg_AECCVATangent2PtImp tangent_2pt;
  Dwg_AECCVATangentThrPtImp tangent_thr_pt;
  Dwg_AECCVAEntityImp tangent_free;
  Dwg_AECCVACircularCurveImp circular_curve;
  Dwg_AECCVAArcPointImp arc_point;
  Dwg_AECCVAArcRadiusImp arc_radius;
  Dwg_AECCVACircularCurve3ThroughPtImp circular_curve_3_through_pt;
  Dwg_AECCVAHighLowPointArcImp high_low_point_arc;
  Dwg_AECCVACurveFreeBaseImp curve_free_length;
  Dwg_AECCVACurveFreeBaseImp curve_free_k_value;
  Dwg_AECCVACurveFreePointImp curve_free_point;
  Dwg_AECCVACurveFreeBaseImp curve_free_radius;
  Dwg_AECCVACurve3PtImp curve_3pt;
  Dwg_AECCVACurve2PtGradeImp curve_2pt_grade;
  Dwg_AECCVACurve2PtParImp curve_2pt_par;
  Dwg_AECCVAHighLowPointParabolaImp high_low_point_parabola;
  Dwg_AECCVACurveFromEntParamImp curve_from_ent_param;
  Dwg_AECCVACurveFromEntPointGradeImp curve_from_ent_point_grade;
  Dwg_AECCBFVAlignFixedParabolaImp bf_fixed_parabola;
  Dwg_AECCBFVAlignFloatParabolaImp bf_float_parabola;
  Dwg_AECCVAAsymmetricParabolaImp asymmetric_parabola;
  Dwg_AECCVAUnkEntityImp unk_entity;
} Dwg_AECCImpVAlignment_Entity;

/* AECCImpVAlignment_UnknownStruct4 (AecBase.tx) */
typedef struct _dwg_AECCImpVAlignment_UnknownStruct4
{
  BITCODE_BL type;
  BITCODE_BL unknown_4;
  BITCODE_H unknown_10;
  BITCODE_BD unknown_8;
} Dwg_AECCImpVAlignment_UnknownStruct4;

typedef struct _dwg_AECCImpVAlignment_entities
{
  Dwg_AECCImpVAlignment_Entity entity;
} Dwg_AECCImpVAlignment_entities;

typedef struct _dwg_AECCImpVAlignment_entities_1b0
{
  Dwg_AECCImpVAlignment_Entity entity;
} Dwg_AECCImpVAlignment_entities_1b0;

typedef struct _dwg_AECCImpVAlignment_entities_1f8
{
  Dwg_AECCImpVAlignment_Entity entity;
} Dwg_AECCImpVAlignment_entities_1f8;

typedef struct _dwg_AECCImpVAlignment_entities_240
{
  Dwg_AECCImpVAlignment_Entity entity;
} Dwg_AECCImpVAlignment_entities_240;

typedef struct _dwg_AECCImpVAlignment_unknown_368
{
  BITCODE_BL num_values;
  BITCODE_BD *values;
} Dwg_AECCImpVAlignment_unknown_368;

typedef struct _dwg_AECCImpVAlignment_unknown_4e0
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BD unknown_18;
  BITCODE_BD unknown_20;
  BITCODE_BL unknown_28;
  BITCODE_BL unknown_2c;
  BITCODE_BL unknown_30;
} Dwg_AECCImpVAlignment_unknown_4e0;

typedef struct _dwg_AECCImpVAlignment_unknown_4f8
{
  BITCODE_BL unknown_0;
  BITCODE_BL unknown_4;
  BITCODE_BL num_unknown_8;
  BITCODE_BL *unknown_8;
} Dwg_AECCImpVAlignment_unknown_4f8;

typedef struct _dwg_AECCImpVAlignment_unknown_528
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_BD unknown_10;
  BITCODE_BL unknown_18;
  BITCODE_BL unknown_1c;
  BITCODE_BL unknown_20;
  BITCODE_2RD unknown_28;
  BITCODE_2RD unknown_38;
} Dwg_AECCImpVAlignment_unknown_528;

typedef struct _dwg_AECCImpVAlignment_unknown_510
{
  BITCODE_BD unknown_0;
  BITCODE_TF unknown_8;
} Dwg_AECCImpVAlignment_unknown_510;

typedef struct _dwg_AECCImpVAlignment_unknown_578
{
  BITCODE_BD unknown_0;
  BITCODE_BD unknown_8;
  BITCODE_T unknown_10;
} Dwg_AECCImpVAlignment_unknown_578;

/* AeccImpVAlignment (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignment
{
  Dwg_AECCImpFeature base;
  BITCODE_H v_alignment_style;
  BITCODE_BL profile_type;
  BITCODE_T v_alignment_name;
  BITCODE_H base_alignment;
  BITCODE_T unknown_2f8;
  BITCODE_BD start_offset;
  BITCODE_BD end_offset;
  BITCODE_BD unknown_310;
  BITCODE_BD sample_offset;
  BITCODE_BD unknown_320;
  BITCODE_BD unknown_548;
  BITCODE_B unknown_328;
  BITCODE_H base_surface;
  BITCODE_BL start_entity_id;
  BITCODE_B unknown_380;
  BITCODE_T unknown_388;
  BITCODE_T unknown_390;
  BITCODE_B use_design_criteria_file;
  BITCODE_T unknown_3a0;
  BITCODE_B unknown_3a8;
  BITCODE_H unknown_3b0;
  BITCODE_BL num_entities;
  Dwg_AECCImpVAlignment_entities *entities;
  BITCODE_BL num_entities_1b0;
  Dwg_AECCImpVAlignment_entities_1b0 *entities_1b0;
  BITCODE_BL num_entities_1f8;
  Dwg_AECCImpVAlignment_entities_1f8 *entities_1f8;
  BITCODE_BL num_entities_240;
  Dwg_AECCImpVAlignment_entities_240 *entities_240;
  BITCODE_BL num_unknown_338;
  BITCODE_H *unknown_338;
  BITCODE_H unknown_350;
  BITCODE_BD unknown_358;
  BITCODE_BD unknown_360;
  BITCODE_BL num_unknown_368;
  Dwg_AECCImpVAlignment_unknown_368 *unknown_368;
  BITCODE_T v_alignment_name_ref;
  BITCODE_H base_alignment_ref;
  BITCODE_BD unknown_438;
  BITCODE_BD unknown_440;
  BITCODE_BD unknown_448;
  BITCODE_BL unknown_450;
  BITCODE_BL unknown_454;
  BITCODE_BL unknown_458;
  BITCODE_2RD unknown_460;
  BITCODE_2RD unknown_470;
  BITCODE_TF unknown_430;
  BITCODE_H unknown_480;
  BITCODE_BL unknown_550;
  BITCODE_BL unknown_554;
  BITCODE_BD unknown_558;
  BITCODE_BD unknown_490;
  BITCODE_B unknown_498;
  BITCODE_B unknown_499;
  BITCODE_BL unknown_4d8;
  BITCODE_BL unknown_4dc;
  BITCODE_BL num_unknown_4e0;
  Dwg_AECCImpVAlignment_unknown_4e0 *unknown_4e0;
  BITCODE_BL unknown_540;
  BITCODE_BL num_unknown_4f8;
  Dwg_AECCImpVAlignment_unknown_4f8 *unknown_4f8;
  BITCODE_BL num_unknown_528;
  Dwg_AECCImpVAlignment_unknown_528 *unknown_528;
  BITCODE_BL num_unknown_510;
  Dwg_AECCImpVAlignment_unknown_510 *unknown_510;
  BITCODE_RCd unknown_560;
  BITCODE_BL num_unknown_578;
  Dwg_AECCImpVAlignment_unknown_578 *unknown_578;
  BITCODE_B unknown_49a;
  Dwg_AECCImpVAlignment_UnknownStruct4 unknown_4a0;
  BITCODE_B unknown_4b8;
  Dwg_AECCImpVAlignment_UnknownStruct4 unknown_4c0;
  BITCODE_H unknown_488;
  BITCODE_BL unknown_544;
  BITCODE_BD unknown_568;
  BITCODE_BL unknown_570;
} Dwg_AECCImpVAlignment;

/* AeccImpVAlignmentLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
  BITCODE_H graph_profile_r1;
  Dwg_AECCXRefHeader graph_profile;
} Dwg_AECCImpVAlignmentLabeling;

/* AeccImpVAlignmentCrestCurveLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentCrestCurveLabeling
{
  Dwg_AECCImpVAlignmentLabeling base;
} Dwg_AECCImpVAlignmentCrestCurveLabeling;

/* AeccImpVAlignmentHAGeomPointLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentHAGeomPointLabeling
{
  Dwg_AECCImpVAlignmentLabeling base;
  BITCODE_BL num_unknown_2e0;
  BITCODE_BL *unknown_2e0;
} Dwg_AECCImpVAlignmentHAGeomPointLabeling;

/* AeccImpVAlignmentLineLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentLineLabeling
{
  Dwg_AECCImpVAlignmentLabeling base;
} Dwg_AECCImpVAlignmentLineLabeling;

/* AeccImpVAlignmentStationLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentStationLabeling
{
  Dwg_AECCImpVAlignmentLabeling base;
  BITCODE_BD increment;
} Dwg_AECCImpVAlignmentStationLabeling;

/* AeccImpVAlignmentMinorStationLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentMinorStationLabeling
{
  Dwg_AECCImpVAlignmentStationLabeling base;
  BITCODE_H major_labeling;
} Dwg_AECCImpVAlignmentMinorStationLabeling;

/* AeccImpVAlignmentPVILabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentPVILabeling
{
  Dwg_AECCImpVAlignmentLabeling base;
} Dwg_AECCImpVAlignmentPVILabeling;

/* AeccImpVAlignmentSagCurveLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVAlignmentSagCurveLabeling
{
  Dwg_AECCImpVAlignmentLabeling base;
} Dwg_AECCImpVAlignmentSagCurveLabeling;

/* AeccImpVerticalGeometryBandLabeling (AeccLand.tx) */
typedef struct _dwg_AECCImpVerticalGeometryBandLabeling
{
  Dwg_AECCImpProfileBandLabeling base;
} Dwg_AECCImpVerticalGeometryBandLabeling;

/* AeccImpViewFrame (AeccPlanProd.tx) */
typedef struct _dwg_AECCImpViewFrame
{
  Dwg_AECCImpGeo base;
  BITCODE_H view_frame_style;
  BITCODE_H unknown_1a8;
  BITCODE_H view_frame_group;
  BITCODE_B unknown_1b8;
  BITCODE_3BD unknown_1c0;
  BITCODE_2RD orientation;
  BITCODE_BD start_station;
  BITCODE_BD end_station;
  BITCODE_H unknown_1f8;
  BITCODE_H unknown_200;
  BITCODE_T unknown_208;
  BITCODE_T unknown_210;
  BITCODE_T unknown_218;
  BITCODE_T unknown_220;
  BITCODE_B unknown_228;
  BITCODE_T unknown_230;
  BITCODE_T unknown_238;
  BITCODE_T unknown_240;
} Dwg_AECCImpViewFrame;

/* AeccImpViewFrameGroup (AeccPlanProd.tx) */
typedef struct _dwg_AECCImpViewFrameGroup
{
  Dwg_AECCImpGeo base;
  BITCODE_BL num_view_frames;
  BITCODE_H *view_frames;
  BITCODE_BL num_match_lines;
  BITCODE_H *match_lines;
  BITCODE_BD unknown_1d0;
  BITCODE_BD unknown_1d8;
  BITCODE_H alignment;
  BITCODE_H unknown_1e8;
  BITCODE_H unknown_1f0;
  BITCODE_H unknown_1f8;
  BITCODE_T unknown_200;
  BITCODE_H unknown_208;
  BITCODE_H unknown_210;
  BITCODE_T unknown_218;
  BITCODE_BL unknown_220;
  BITCODE_BL unknown_224;
  BITCODE_T unknown_228;
  BITCODE_T unknown_230;
  BITCODE_BD unknown_238;
  BITCODE_BD template_scale;
  BITCODE_BD unknown_248;
  BITCODE_BD unknown_250;
  BITCODE_BD unknown_258;
  BITCODE_BD unknown_260;
  BITCODE_B unknown_268;
  BITCODE_BL unknown_26c;
  BITCODE_B unknown_270;
  BITCODE_BD unknown_278;
  BITCODE_H unknown_280;
  BITCODE_H unknown_288;
  BITCODE_T unknown_290;
  BITCODE_BL unknown_298;
  BITCODE_BL unknown_29c;
  BITCODE_BL unknown_2a0;
  BITCODE_T unknown_2a8;
  BITCODE_T unknown_2b0;
  BITCODE_T unknown_2b8;
  BITCODE_T unknown_2c0;
  BITCODE_T unknown_2c8;
} Dwg_AECCImpViewFrameGroup;

/* AeccImpViewFrameLabeling (AeccPlanProd.tx) */
typedef struct _dwg_AECCImpViewFrameLabeling
{
  Dwg_AECCImpAutoFeatureLabeling base;
} Dwg_AECCImpViewFrameLabeling;

/* LabelGroupsInLabelSetExtensionObject, AECC_ALIGNMENT_LABEL_SET_EXT (AeccLand.tx) */
typedef struct _dwg_AECCLabelGroupsInLabelSetExtensionObject
{
  Dwg_AECCDbAlignStnLabelsDlgTemplate base;
} Dwg_AECCLabelGroupsInLabelSetExtensionObject;

/* AECCLabelTraits (AeccLand.tx) */
typedef struct _dwg_AECCLabelTraits
{
  BITCODE_B unused;
} Dwg_AECCLabelTraits;

/* AeccNetworkPartDataField (AeccNetwork.tx) */
typedef struct _dwg_AECCNetworkPartDataField
{
  Dwg_AECCImpObj base;
  Dwg_AECCNetworkPartDataFieldData data;
} Dwg_AECCNetworkPartDataField;

/* AeccNetworkPartRecord (AeccNetwork.tx) */
typedef struct _dwg_AECCNetworkPartRecord
{
  Dwg_AECCImpObj base;
  Dwg_AECImpArray data_fields;
} Dwg_AECCNetworkPartRecord;

/* AECCPVI, AECCPVI (AeccLand.tx) */
typedef struct _dwg_AECCPVI
{
  BITCODE_B unused;
} Dwg_AECCPVI;

/* AECCSectionPressurePartBase (AeccPressurePipes.tx) */
typedef struct _dwg_AECCSectionPressurePartBase
{
  BITCODE_B unused;
} Dwg_AECCSectionPressurePartBase;

/* AECCSubassemblyEntTraits (AeccRoadway.tx) */
typedef struct _dwg_AECCSubassemblyEntTraits
{
  BITCODE_BL unknown_18;
  BITCODE_T unknown_20;
  BITCODE_T unknown_28;
  BITCODE_H style;
  BITCODE_H label_style;
  BITCODE_H feature_line_style;
  BITCODE_BL unknown_48;
  BITCODE_H area_fill_style;
  BITCODE_H render_material;
  BITCODE_BL num_unknown_60;
  BITCODE_T *unknown_60;
  BITCODE_T unknown_78;
} Dwg_AECCSubassemblyEntTraits;

typedef struct _dwg_AECCSurfaceOpExtrapolateObject_ops
{
  BITCODE_BL unknown_type;
  Dwg_AECCSurfaceDefExtrapolate definition;
  BITCODE_BL unknown_8;
} Dwg_AECCSurfaceOpExtrapolateObject_ops;

/* AeccSurfaceOpExtrapolateObject, AECC_EXTRAPOLATE_SURFACE_OP_OBJECT (AeccLand.tx) */
typedef struct _dwg_AECCSurfaceOpExtrapolateObject
{
  BITCODE_BS c3d_version;
  BITCODE_BL num_ops;
  Dwg_AECCSurfaceOpExtrapolateObject_ops *ops;
} Dwg_AECCSurfaceOpExtrapolateObject;

/* AECCUColEquationLinear (AecBase.tx) */
typedef struct _dwg_AECCUColEquationLinear
{
  BITCODE_BL num_unknown_28;
  BITCODE_BD *unknown_28;
  BITCODE_BL num_unknown_40;
  BITCODE_H *unknown_40;
  BITCODE_BD unknown_20;
} Dwg_AECCUColEquationLinear;

typedef struct _dwg_AECCUColEquationNonlinear_terms
{
  BITCODE_BS type;
  BITCODE_H object;
} Dwg_AECCUColEquationNonlinear_terms;

/* AECCUColEquationNonlinear (AecBase.tx) */
typedef struct _dwg_AECCUColEquationNonlinear
{
  BITCODE_BS num_terms;
  Dwg_AECCUColEquationNonlinear_terms *terms;
} Dwg_AECCUColEquationNonlinear;

/* AeccuDbColObject (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColObject
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColObject;

/* AeccuDbColBlock, AECCU_COL_BLOCK (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColBlock
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColBlock;

/* AeccuDbColGeometry (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColGeometry
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColGeometry;

/* AeccuDbColCircArc2d, AECCU_COL_GEOMETRY_CIRCARC2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColCircArc2d
{
  Dwg_AECCUDbColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColCircArc2d;

/* AeccuDbColWorkPlaneLimit (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColWorkPlaneLimit
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColWorkPlaneLimit;

/* AeccuDbColConstraint (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConstraint
{
  Dwg_AECCUDbColWorkPlaneLimit base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConstraint;

/* AeccuDbColConCoincident, AECCU_COL_CON_COINCIDENT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConCoincident
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConCoincident;

/* AeccuDbColConConcentric, AECCU_COL_CON_CONCENTRIC (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConConcentric
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConConcentric;

/* AeccuDbColConEqualDistance, AECCU_COL_CON_EQUAL_DISTANCE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConEqualDistance
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConEqualDistance;

/* AeccuDbColConEqualRadius, AECCU_COL_CON_EQUAL_RADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConEqualRadius
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConEqualRadius;

/* AeccuDbColConMidpoint, AECCU_COL_CON_MIDPOINT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConMidpoint
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConMidpoint;

/* AeccuDbColConNormal, AECCU_COL_CON_NORMAL (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConNormal
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConNormal;

/* AeccuDbColConParallel, AECCU_COL_CON_PARALLEL (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConParallel
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConParallel;

/* AeccuDbColConPerpendicular, AECCU_COL_CON_PERPENDICULAR (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConPerpendicular
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConPerpendicular;

/* AeccuDbColConSymmetric, AECCU_COL_CON_SYMMETRIC (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConSymmetric
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConSymmetric;

/* AeccuDbColConTangent, AECCU_COL_CON_TANGENT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConTangent
{
  Dwg_AECCUDbColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConTangent;

/* AeccuDbColConnector, AECCU_COL_CONNECTOR (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColConnector
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColConnector;

/* AeccuDbColDimension (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimension
{
  Dwg_AECCUDbColWorkPlaneLimit base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimension;

/* AeccuDbColDimAngle, AECCU_COL_DIM_ANGLE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimAngle
{
  Dwg_AECCUDbColDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimAngle;

/* AeccuDbColDimRadius, AECCU_COL_DIM_RADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimRadius
{
  Dwg_AECCUDbColDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimRadius;

/* AeccuDbColDimDiameter, AECCU_COL_DIM_DIAMETER (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimDiameter
{
  Dwg_AECCUDbColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimDiameter;

/* AeccuDbColDimDistance, AECCU_COL_DIM_DISTANCE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimDistance
{
  Dwg_AECCUDbColDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimDistance;

/* AeccuDbColModelLimit (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModelLimit
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModelLimit;

/* AeccuDbColModelDimension (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModelDimension
{
  Dwg_AECCUDbColModelLimit base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModelDimension;

/* AeccuDbColDimLength, AECCU_COL_DIM_LENGTH (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimLength
{
  Dwg_AECCUDbColModelDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimLength;

/* AeccuDbColDimMajorRadius, AECCU_COL_DIM_MAJOR_RADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimMajorRadius
{
  Dwg_AECCUDbColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimMajorRadius;

/* AeccuDbColDimMinorRadius, AECCU_COL_DIM_MINOR_RADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColDimMinorRadius
{
  Dwg_AECCUDbColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColDimMinorRadius;

/* AeccuDbColEllipArc2d, AECCU_COL_GEOMETRY_ELLIPARC2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColEllipArc2d
{
  Dwg_AECCUDbColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColEllipArc2d;

/* AeccuDbColLayoutData, AECCU_COL_LAYOUTDATA (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColLayoutData
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColLayoutData;

/* AeccuDbColLine2d, AECCU_COL_GEOMETRY_LINE2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColLine2d
{
  Dwg_AECCUDbColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColLine2d;

/* AeccuDbColModifier (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModifier
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModifier;

/* AeccuDbColModAdd, AECCU_COL_MODIFIER_ADD (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModAdd
{
  Dwg_AECCUDbColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModAdd;

/* AeccuDbColModCutPlane, AECCU_COL_MODIFIER_CUTPLANE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModCutPlane
{
  Dwg_AECCUDbColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModCutPlane;

/* AeccuDbColModExtrusion, AECCU_COL_MODIFIER_EXTRUSION (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModExtrusion
{
  Dwg_AECCUDbColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModExtrusion;

/* AeccuDbColModGroup, AECCU_COL_MODIFIER_GROUP (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModGroup
{
  Dwg_AECCUDbColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModGroup;

/* AeccuDbColModPath, AECCU_COL_MODIFIER_PATH (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModPath
{
  Dwg_AECCUDbColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModPath;

/* AeccuDbColModSubtract, AECCU_COL_MODIFIER_SUBTRACT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModSubtract
{
  Dwg_AECCUDbColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModSubtract;

/* AeccuDbColModTransition, AECCU_COL_MODIFIER_TRANSITION (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColModTransition
{
  Dwg_AECCUDbColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColModTransition;

/* AeccuDbColParameter, AECCU_COL_PROFILE_REL (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColParameter
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColParameter;

/* AeccuDbColPoint2d, AECCU_COL_GEOMETRY_POINT2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColPoint2d
{
  Dwg_AECCUDbColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColPoint2d;

/* AeccuDbColProfile, AECCU_COL_PROFILE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColProfile
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColProfile;

/* AeccuDbColWorkPlane, AECCU_COL_WORKPLANE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColWorkPlane
{
  Dwg_AECCUDbColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColWorkPlane;

/* AeccuDbColWorkPlaneRef, AECCU_COL_WORKPLANE_REF (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbColWorkPlaneRef
{
  Dwg_AECCUDbColWorkPlane base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbColWorkPlaneRef;

/* AeccuDbDispRepColBlock, AEC_DISP_REP_COL_BLOCK (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColBlock
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColBlock;

/* AeccuDbDispRepColCircArc2d, AEC_DISP_REP_COL_CIRCARC2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColCircArc2d
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColCircArc2d;

/* AeccuDbDispRepColConCoincident, AEC_DISP_REP_COL_CONCOINCIDENT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConCoincident
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConCoincident;

/* AeccuDbDispRepColConConcentric, AEC_DISP_REP_COL_CONCONCENTRIC (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConConcentric
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConConcentric;

/* AeccuDbDispRepColConEqualDistance, AEC_DISP_REP_COL_CONEQUALDISTANCE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConEqualDistance
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConEqualDistance;

/* AeccuDbDispRepColConEqualRadius, AEC_DISP_REP_COL_CONEQUALRADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConEqualRadius
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConEqualRadius;

/* AeccuDbDispRepColConMidpoint, AEC_DISP_REP_COL_CONMIDPOINT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConMidpoint
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConMidpoint;

/* AeccuDbDispRepColConNormal, AEC_DISP_REP_COL_CONNORMAL (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConNormal
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConNormal;

/* AeccuDbDispRepColConParallel, AEC_DISP_REP_COL_CONPARALLEL (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConParallel
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConParallel;

/* AeccuDbDispRepColConPerpendicular, AEC_DISP_REP_COL_CONPERPENDICULAR (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConPerpendicular
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConPerpendicular;

/* AeccuDbDispRepColConSymmetric, AEC_DISP_REP_COL_CONSYMMETRIC (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConSymmetric
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConSymmetric;

/* AeccuDbDispRepColConTangent, AEC_DISP_REP_COL_CONTANGENT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConTangent
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConTangent;

/* AeccuDbDispRepColConnector, AEC_DISP_REP_COL_CONNECTOR (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColConnector
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColConnector;

/* AeccuDbDispRepColDimAngle, AEC_DISP_REP_COL_DIMANGLE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColDimAngle
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColDimAngle;

/* AeccuDbDispRepColDimRadius, AEC_DISP_REP_DCM_DIMRADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColDimRadius
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColDimRadius;

/* AeccuDbDispRepColDimDiameter, AEC_DISP_REP_COL_DIMDIAMETER (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColDimDiameter
{
  Dwg_AECCUDbDispRepColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColDimDiameter;

/* AeccuDbDispRepColDimDistance, AEC_DISP_REP_COL_DIMDISTANCE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColDimDistance
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColDimDistance;

/* AeccuDbDispRepColDimLength, AEC_DISP_REP_COL_DIMLENGTH (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColDimLength
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColDimLength;

/* AeccuDbDispRepColDimMajorRadius, AEC_DISP_REP_COL_DIMMAJORRADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColDimMajorRadius
{
  Dwg_AECCUDbDispRepColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColDimMajorRadius;

/* AeccuDbDispRepColDimMinorRadius, AEC_DISP_REP_COL_DIMMINORRADIUS (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColDimMinorRadius
{
  Dwg_AECCUDbDispRepColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColDimMinorRadius;

/* AeccuDbDispRepColEllipArc2d, AEC_DISP_REP_COL_ELLIPARC2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColEllipArc2d
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColEllipArc2d;

/* AeccuDbDispRepColLayoutData, AEC_DISP_REP_COL_LAYOUTDATA (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColLayoutData
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColLayoutData;

/* AeccuDbDispRepColLine2d, AEC_DISP_REP_COL_LINE2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColLine2d
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColLine2d;

/* AeccuDbDispRepColModAdd, AEC_DISP_REP_COL_MODIFIER_ADD (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModAdd
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModAdd;

/* AeccuDbDispRepColModCutPlane, AEC_DISP_REP_COL_MODIFIER_CUTPLANE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModCutPlane
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModCutPlane;

/* AeccuDbDispRepColModExtrusion, AEC_DISP_REP_COL_MODIFIER_EXTRUSION (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModExtrusion
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModExtrusion;

/* AeccuDbDispRepColModGroup, AEC_DISP_REP_COL_MODIFIER_GROUP (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModGroup
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModGroup;

/* AeccuDbDispRepColModPath, AEC_DISP_REP_COL_MODIFIER_PATH (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModPath
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModPath;

/* AeccuDbDispRepColModSubtract, AEC_DISP_REP_COL_MODIFIER_SUBTRACT (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModSubtract
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModSubtract;

/* AeccuDbDispRepColModTransition, AEC_DISP_REP_COL_MODIFIER_TRANSITION (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModTransition
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModTransition;

/* AeccuDbDispRepColModifier, AEC_DISP_REP_COL_MODIFIER (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColModifier
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColModifier;

/* AeccuDbDispRepColPoint2d, AEC_DISP_REP_COL_POINT2D (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColPoint2d
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColPoint2d;

/* AeccuDbDispRepColProfile, AEC_DISP_REP_COL_PROFILE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColProfile
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColProfile;

/* AeccuDbDispRepColWorkPlane, AEC_DISP_REP_COL_WORKPLANE (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColWorkPlane
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColWorkPlane;

/* AeccuDbDispRepColWorkPlaneRef, AEC_DISP_REP_COL_WORKPLANE_REF (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbDispRepColWorkPlaneRef
{
  Dwg_AECCUDbDispRepColWorkPlane base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUDbDispRepColWorkPlaneRef;

typedef struct _dwg_AECCUDbVarsAeccuCol_items
{
  BITCODE_H key;
  BITCODE_BL num_objects;
  BITCODE_H *objects;
} Dwg_AECCUDbVarsAeccuCol_items;

/* AeccuDbVarsAeccuCol, AEC_VARS_AECBCOL (AeccParamPart.dbx) */
typedef struct _dwg_AECCUDbVarsAeccuCol
{
  Dwg_AECDbVars base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BL num_items;
  Dwg_AECCUDbVarsAeccuCol_items *items;
} Dwg_AECCUDbVarsAeccuCol;

/* AeccuImpColObject (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColObject
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BS unknown_198;
  BITCODE_BS unknown_19c;
  BITCODE_T unknown_1a0;
} Dwg_AECCUImpColObject;

/* AeccuImpColBlock (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColBlock
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1a8;
  BITCODE_H unknown_1b0;
  BITCODE_BS unknown_1c0;
  BITCODE_B unknown_1c4;
} Dwg_AECCUImpColBlock;

/* AeccuImpColGeometry (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColGeometry
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BS unknown_1a8;
  BITCODE_H unknown_1b0;
  BITCODE_H unknown_1b8;
  BITCODE_BS unknown_1c0;
  BITCODE_B unknown_1c2;
  BITCODE_B unknown_1c3;
} Dwg_AECCUImpColGeometry;

/* AeccuImpColCircArc2d (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColCircArc2d
{
  Dwg_AECCUImpColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_B is_circle;
  BITCODE_B unknown_1e9;
  BITCODE_2RD start_point;
  BITCODE_2RD arc_point;
  BITCODE_2RD end_point;
  BITCODE_BD radius;
  BITCODE_2RD center;
  BITCODE_H unknown_1d8;
  BITCODE_H unknown_1e0;
} Dwg_AECCUImpColCircArc2d;

/* AeccuImpColWorkPlaneLimit (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColWorkPlaneLimit
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BS unknown_1a8;
  BITCODE_H unknown_1b0;
} Dwg_AECCUImpColWorkPlaneLimit;

/* AeccuImpColConstraint (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConstraint
{
  Dwg_AECCUImpColWorkPlaneLimit base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUImpColConstraint;

/* AeccuImpColConCoincident (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConCoincident
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
} Dwg_AECCUImpColConCoincident;

/* AeccuImpColConConcentric (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConConcentric
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
} Dwg_AECCUImpColConConcentric;

/* AeccuImpColConEqualDistance (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConEqualDistance
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
  BITCODE_H unknown_1c8;
  BITCODE_H unknown_1d0;
} Dwg_AECCUImpColConEqualDistance;

/* AeccuImpColConEqualRadius (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConEqualRadius
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
} Dwg_AECCUImpColConEqualRadius;

/* AeccuImpColConMidpoint (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConMidpoint
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
  BITCODE_H unknown_1c8;
} Dwg_AECCUImpColConMidpoint;

/* AeccuImpColConNormal (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConNormal
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
} Dwg_AECCUImpColConNormal;

/* AeccuImpColConParallel (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConParallel
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
} Dwg_AECCUImpColConParallel;

/* AeccuImpColConPerpendicular (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConPerpendicular
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
} Dwg_AECCUImpColConPerpendicular;

/* AeccuImpColConSymmetric (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConSymmetric
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
  BITCODE_H unknown_1c8;
} Dwg_AECCUImpColConSymmetric;

/* AeccuImpColConTangent (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConTangent
{
  Dwg_AECCUImpColConstraint base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
  BITCODE_B unknown_1c8;
  BITCODE_2RD unknown_1d0;
  BITCODE_2RD unknown_1e0;
} Dwg_AECCUImpColConTangent;

/* AeccuImpColConnector (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColConnector
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1a8;
  BITCODE_BS unknown_1b0;
  BITCODE_BS unknown_1b4;
  BITCODE_BS unknown_1b8;
  BITCODE_BS unknown_1bc;
  BITCODE_BS unknown_1c0;
  BITCODE_3BD unknown_1c8;
  BITCODE_BL num_unknown_1e0;
  BITCODE_H *unknown_1e0;
} Dwg_AECCUImpColConnector;

/* AeccuImpColDimension (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimension
{
  Dwg_AECCUImpColWorkPlaneLimit base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BD unknown_1b8;
  BITCODE_2RD unknown_1c0;
  BITCODE_H unknown_1d0;
} Dwg_AECCUImpColDimension;

/* AeccuImpColDimAngle (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimAngle
{
  Dwg_AECCUImpColDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1d8;
  BITCODE_H unknown_1e0;
  BITCODE_BS unknown_1e8;
  BITCODE_BS unknown_1ec;
} Dwg_AECCUImpColDimAngle;

/* AeccuImpColDimRadius (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimRadius
{
  Dwg_AECCUImpColDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1d8;
} Dwg_AECCUImpColDimRadius;

/* AeccuImpColDimDiameter (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimDiameter
{
  Dwg_AECCUImpColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUImpColDimDiameter;

/* AeccuImpColDimDistance (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimDistance
{
  Dwg_AECCUImpColDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1d8;
  BITCODE_H unknown_1e0;
  BITCODE_H unknown_1e8;
  BITCODE_BS unknown_1f0;
  BITCODE_2RD unknown_1f8;
  BITCODE_B unknown_208;
  BITCODE_2RD unknown_210;
  BITCODE_2RD unknown_220;
} Dwg_AECCUImpColDimDistance;

/* AeccuImpColModelLimit (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModelLimit
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUImpColModelLimit;

/* AeccuImpColModelDimension (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModelDimension
{
  Dwg_AECCUImpColModelLimit base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BD unknown_1a8;
  BITCODE_H unknown_1b0;
} Dwg_AECCUImpColModelDimension;

/* AeccuImpColDimLength (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimLength
{
  Dwg_AECCUImpColModelDimension base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1b8;
} Dwg_AECCUImpColDimLength;

/* AeccuImpColDimMajorRadius (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimMajorRadius
{
  Dwg_AECCUImpColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUImpColDimMajorRadius;

/* AeccuImpColDimMinorRadius (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColDimMinorRadius
{
  Dwg_AECCUImpColDimRadius base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUImpColDimMinorRadius;

/* AeccuImpColEllipArc2d (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColEllipArc2d
{
  Dwg_AECCUImpColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_2RD center;
  BITCODE_2RD major_axis;
  BITCODE_2RD minor_axis;
  BITCODE_BD major_radius;
  BITCODE_BD minor_radius;
  BITCODE_BD start_angle;
  BITCODE_BD end_angle;
} Dwg_AECCUImpColEllipArc2d;

/* AeccuImpColLayoutData (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColLayoutData
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1a8;
  BITCODE_H unknown_1b0;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1c0;
  BITCODE_H unknown_1c8;
  BITCODE_H unknown_1d0;
  BITCODE_H unknown_1d8;
  BITCODE_H unknown_1e0;
  BITCODE_H unknown_1e8;
  BITCODE_BS unknown_1f0;
  BITCODE_BS unknown_1f4;
  BITCODE_BS unknown_1f8;
  BITCODE_BS unknown_1fc;
  BITCODE_BS unknown_200;
  BITCODE_BS unknown_204;
  BITCODE_BS unknown_208;
  BITCODE_BS unknown_20c;
  BITCODE_BS unknown_210;
  BITCODE_3BD unknown_218;
} Dwg_AECCUImpColLayoutData;

/* AeccuImpColLine2d (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColLine2d
{
  Dwg_AECCUImpColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_2RD start_point;
  BITCODE_2RD end_point;
  BITCODE_H unknown_1d8;
  BITCODE_H unknown_1e0;
  BITCODE_B unknown_1e8;
} Dwg_AECCUImpColLine2d;

/* AeccuImpColModifier (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModifier
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
} Dwg_AECCUImpColModifier;

/* AeccuImpColModAdd (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModAdd
{
  Dwg_AECCUImpColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BL num_unknown_1a8;
  BITCODE_H *unknown_1a8;
} Dwg_AECCUImpColModAdd;

/* AeccuImpColModCutPlane (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModCutPlane
{
  Dwg_AECCUImpColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_3BD unknown_1a8;
  BITCODE_3BD unknown_1c0;
  BITCODE_H unknown_1d8;
  BITCODE_BS unknown_1e0;
} Dwg_AECCUImpColModCutPlane;

/* AeccuImpColModExtrusion (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModExtrusion
{
  Dwg_AECCUImpColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1a8;
  BITCODE_H unknown_1b0;
  BITCODE_H unknown_1b8;
  BITCODE_BD unknown_1c0;
  BITCODE_BS unknown_1d0;
  BITCODE_B unknown_1d4;
  BITCODE_B unknown_1d5;
  BITCODE_BD unknown_1c8;
} Dwg_AECCUImpColModExtrusion;

/* AeccuImpColModGroup (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModGroup
{
  Dwg_AECCUImpColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BL num_unknown_1a8;
  BITCODE_H *unknown_1a8;
  BITCODE_BL num_unused;
  BITCODE_BS *unused;
} Dwg_AECCUImpColModGroup;

/* AeccuImpColModPath (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModPath
{
  Dwg_AECCUImpColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BS unknown_1c0;
  BITCODE_H unknown_1b0;
  BITCODE_H unknown_1b8;
  BITCODE_H unknown_1a8;
} Dwg_AECCUImpColModPath;

/* AeccuImpColModSubtract (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModSubtract
{
  Dwg_AECCUImpColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1a8;
  BITCODE_BL num_unknown_1b0;
  BITCODE_H *unknown_1b0;
} Dwg_AECCUImpColModSubtract;

/* AeccuImpColModTransition (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColModTransition
{
  Dwg_AECCUImpColModifier base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1a8;
  BITCODE_H unknown_1b0;
} Dwg_AECCUImpColModTransition;

/* AeccuImpColParameter (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColParameter
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_B unknown_70;
  BITCODE_B unknown_71;
  BITCODE_BS unknown_74;
  BITCODE_BS unknown_78;
  BITCODE_T unknown_58;
  BITCODE_T expression;
  BITCODE_T unknown_68;
  BITCODE_B has_unknown_88;
  Dwg_AECCUColEquationLinear unknown_88;
  BITCODE_B has_unknown_80;
  BITCODE_BS equation_type;
  Dwg_AECCUColEquationLinear unknown_80;
  Dwg_AECCUColEquationNonlinear unknown_80_nonlinear;
} Dwg_AECCUImpColParameter;

/* AeccuImpColPoint2d (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColPoint2d
{
  Dwg_AECCUImpColGeometry base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_2RD point;
} Dwg_AECCUImpColPoint2d;

/* AeccuImpColProfile (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColProfile
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1a8;
  BITCODE_BL num_unknown_1b0;
  BITCODE_H *unknown_1b0;
} Dwg_AECCUImpColProfile;

/* AeccuImpColWorkPlane (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColWorkPlane
{
  Dwg_AECCUImpColObject base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_BL num_unknown_1a8;
  BITCODE_3BD *unknown_1a8;
  BITCODE_BL num_unknown_1c0;
  BITCODE_H *unknown_1c0;
  BITCODE_3BD origin;
  BITCODE_3BD u_axis;
  BITCODE_3BD v_axis;
  BITCODE_B unknown_1f0;
} Dwg_AECCUImpColWorkPlane;

/* AeccuImpColWorkPlaneRef (AeccParamPart.dbx) */
typedef struct _dwg_AECCUImpColWorkPlaneRef
{
  Dwg_AECCUImpColWorkPlane base;
  BITCODE_BS version;
  BITCODE_B unknown_legacy;
  BITCODE_H unknown_1f8;
  BITCODE_H unknown_200;
  BITCODE_H unknown_208;
  BITCODE_BD unknown_210;
  BITCODE_B unknown_218;
} Dwg_AECCUImpColWorkPlaneRef;

/* AECCVAArcPoint (AeccLand.tx) */
typedef struct _dwg_AECCVAArcPoint
{
  Dwg_AECCVAArcPointImp imp;
} Dwg_AECCVAArcPoint;

/* AECCVAArcRadius (AeccLand.tx) */
typedef struct _dwg_AECCVAArcRadius
{
  Dwg_AECCVAArcRadiusImp imp;
} Dwg_AECCVAArcRadius;

/* AECCVAAsymmetricParabola (AeccLand.tx) */
typedef struct _dwg_AECCVAAsymmetricParabola
{
  Dwg_AECCVAAsymmetricParabolaImp imp;
} Dwg_AECCVAAsymmetricParabola;

/* AECCVABaseCurve (AeccLand.tx) */
typedef struct _dwg_AECCVABaseCurve
{
  Dwg_AECCVAEntityImp imp;
} Dwg_AECCVABaseCurve;

/* AECCVACircularCurve (AeccLand.tx) */
typedef struct _dwg_AECCVACircularCurve
{
  Dwg_AECCVACircularCurveImp imp;
} Dwg_AECCVACircularCurve;

/* AECCVACircularCurve3ThroughPt (AeccLand.tx) */
typedef struct _dwg_AECCVACircularCurve3ThroughPt
{
  Dwg_AECCVACircularCurve3ThroughPtImp imp;
} Dwg_AECCVACircularCurve3ThroughPt;

/* AECCVACurve (AeccLand.tx) */
typedef struct _dwg_AECCVACurve
{
  Dwg_AECCVACurveImp imp;
} Dwg_AECCVACurve;

/* AECCVACurve2PtGrade (AeccLand.tx) */
typedef struct _dwg_AECCVACurve2PtGrade
{
  Dwg_AECCVACurve2PtGradeImp imp;
} Dwg_AECCVACurve2PtGrade;

/* AECCVACurve2PtPar (AeccLand.tx) */
typedef struct _dwg_AECCVACurve2PtPar
{
  Dwg_AECCVACurve2PtParImp imp;
} Dwg_AECCVACurve2PtPar;

/* AECCVACurve3Pt (AeccLand.tx) */
typedef struct _dwg_AECCVACurve3Pt
{
  Dwg_AECCVACurve3PtImp imp;
} Dwg_AECCVACurve3Pt;

/* AECCVACurveFreeBase (AeccLand.tx) */
typedef struct _dwg_AECCVACurveFreeBase
{
  Dwg_AECCVACurveImp imp;
} Dwg_AECCVACurveFreeBase;

/* AECCVACurveFreeKValue (AeccLand.tx) */
typedef struct _dwg_AECCVACurveFreeKValue
{
  Dwg_AECCVACurveFreeBaseImp imp;
} Dwg_AECCVACurveFreeKValue;

/* AECCVACurveFreeLength (AeccLand.tx) */
typedef struct _dwg_AECCVACurveFreeLength
{
  Dwg_AECCVACurveFreeBaseImp imp;
} Dwg_AECCVACurveFreeLength;

/* AECCVACurveFreePoint (AeccLand.tx) */
typedef struct _dwg_AECCVACurveFreePoint
{
  Dwg_AECCVACurveFreePointImp imp;
} Dwg_AECCVACurveFreePoint;

/* AECCVACurveFreeRadius (AeccLand.tx) */
typedef struct _dwg_AECCVACurveFreeRadius
{
  Dwg_AECCVACurveFreeBaseImp imp;
} Dwg_AECCVACurveFreeRadius;

/* AECCVACurveFromEntParam (AeccLand.tx) */
typedef struct _dwg_AECCVACurveFromEntParam
{
  Dwg_AECCVACurveFromEntParamImp imp;
} Dwg_AECCVACurveFromEntParam;

/* AECCVACurveFromEntPointGrade (AeccLand.tx) */
typedef struct _dwg_AECCVACurveFromEntPointGrade
{
  Dwg_AECCVACurveFromEntPointGradeImp imp;
} Dwg_AECCVACurveFromEntPointGrade;

/* AECCVAEntity (AeccLand.tx) */
typedef struct _dwg_AECCVAEntity
{
  Dwg_AECCVAEntityImp imp;
} Dwg_AECCVAEntity;

/* AECCVATangent (AeccLand.tx) */
typedef struct _dwg_AECCVATangent
{
  Dwg_AECCVAEntityImp imp;
} Dwg_AECCVATangent;

/* AECCVATangent2Pt (AeccLand.tx) */
typedef struct _dwg_AECCVATangent2Pt
{
  Dwg_AECCVATangent2PtImp imp;
} Dwg_AECCVATangent2Pt;

/* AECCVATangentFree (AeccLand.tx) */
typedef struct _dwg_AECCVATangentFree
{
  Dwg_AECCVAEntityImp imp;
} Dwg_AECCVATangentFree;

/* AECCVATangentThrPt (AeccLand.tx) */
typedef struct _dwg_AECCVATangentThrPt
{
  Dwg_AECCVATangentThrPtImp imp;
} Dwg_AECCVATangentThrPt;

/* AECCVAUnkEntity (AeccLand.tx) */
typedef struct _dwg_AECCVAUnkEntity
{
  Dwg_AECCVAUnkEntityImp imp;
} Dwg_AECCVAUnkEntity;

/* AeccuDbColBlock */
typedef struct _dwg_entity_AECCU_COL_BLOCK
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColBlock aec;
} Dwg_Entity_AECCU_COL_BLOCK;

/* AeccuDbColConnector */
typedef struct _dwg_entity_AECCU_COL_CONNECTOR
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConnector aec;
} Dwg_Entity_AECCU_COL_CONNECTOR;

/* AeccuDbColConCoincident */
typedef struct _dwg_entity_AECCU_COL_CON_COINCIDENT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConCoincident aec;
} Dwg_Entity_AECCU_COL_CON_COINCIDENT;

/* AeccuDbColConConcentric */
typedef struct _dwg_entity_AECCU_COL_CON_CONCENTRIC
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConConcentric aec;
} Dwg_Entity_AECCU_COL_CON_CONCENTRIC;

/* AeccuDbColConEqualDistance */
typedef struct _dwg_entity_AECCU_COL_CON_EQUAL_DISTANCE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConEqualDistance aec;
} Dwg_Entity_AECCU_COL_CON_EQUAL_DISTANCE;

/* AeccuDbColConEqualRadius */
typedef struct _dwg_entity_AECCU_COL_CON_EQUAL_RADIUS
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConEqualRadius aec;
} Dwg_Entity_AECCU_COL_CON_EQUAL_RADIUS;

/* AeccuDbColConMidpoint */
typedef struct _dwg_entity_AECCU_COL_CON_MIDPOINT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConMidpoint aec;
} Dwg_Entity_AECCU_COL_CON_MIDPOINT;

/* AeccuDbColConNormal */
typedef struct _dwg_entity_AECCU_COL_CON_NORMAL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConNormal aec;
} Dwg_Entity_AECCU_COL_CON_NORMAL;

/* AeccuDbColConParallel */
typedef struct _dwg_entity_AECCU_COL_CON_PARALLEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConParallel aec;
} Dwg_Entity_AECCU_COL_CON_PARALLEL;

/* AeccuDbColConPerpendicular */
typedef struct _dwg_entity_AECCU_COL_CON_PERPENDICULAR
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConPerpendicular aec;
} Dwg_Entity_AECCU_COL_CON_PERPENDICULAR;

/* AeccuDbColConSymmetric */
typedef struct _dwg_entity_AECCU_COL_CON_SYMMETRIC
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConSymmetric aec;
} Dwg_Entity_AECCU_COL_CON_SYMMETRIC;

/* AeccuDbColConTangent */
typedef struct _dwg_entity_AECCU_COL_CON_TANGENT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColConTangent aec;
} Dwg_Entity_AECCU_COL_CON_TANGENT;

/* AeccuDbColDimAngle */
typedef struct _dwg_entity_AECCU_COL_DIM_ANGLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColDimAngle aec;
} Dwg_Entity_AECCU_COL_DIM_ANGLE;

/* AeccuDbColDimDiameter */
typedef struct _dwg_entity_AECCU_COL_DIM_DIAMETER
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColDimDiameter aec;
} Dwg_Entity_AECCU_COL_DIM_DIAMETER;

/* AeccuDbColDimDistance */
typedef struct _dwg_entity_AECCU_COL_DIM_DISTANCE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColDimDistance aec;
} Dwg_Entity_AECCU_COL_DIM_DISTANCE;

/* AeccuDbColDimLength */
typedef struct _dwg_entity_AECCU_COL_DIM_LENGTH
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColDimLength aec;
} Dwg_Entity_AECCU_COL_DIM_LENGTH;

/* AeccuDbColDimMajorRadius */
typedef struct _dwg_entity_AECCU_COL_DIM_MAJOR_RADIUS
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColDimMajorRadius aec;
} Dwg_Entity_AECCU_COL_DIM_MAJOR_RADIUS;

/* AeccuDbColDimMinorRadius */
typedef struct _dwg_entity_AECCU_COL_DIM_MINOR_RADIUS
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColDimMinorRadius aec;
} Dwg_Entity_AECCU_COL_DIM_MINOR_RADIUS;

/* AeccuDbColDimRadius */
typedef struct _dwg_entity_AECCU_COL_DIM_RADIUS
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColDimRadius aec;
} Dwg_Entity_AECCU_COL_DIM_RADIUS;

/* AeccuDbColCircArc2d */
typedef struct _dwg_entity_AECCU_COL_GEOMETRY_CIRCARC2D
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColCircArc2d aec;
} Dwg_Entity_AECCU_COL_GEOMETRY_CIRCARC2D;

/* AeccuDbColEllipArc2d */
typedef struct _dwg_entity_AECCU_COL_GEOMETRY_ELLIPARC2D
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColEllipArc2d aec;
} Dwg_Entity_AECCU_COL_GEOMETRY_ELLIPARC2D;

/* AeccuDbColLine2d */
typedef struct _dwg_entity_AECCU_COL_GEOMETRY_LINE2D
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColLine2d aec;
} Dwg_Entity_AECCU_COL_GEOMETRY_LINE2D;

/* AeccuDbColPoint2d */
typedef struct _dwg_entity_AECCU_COL_GEOMETRY_POINT2D
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColPoint2d aec;
} Dwg_Entity_AECCU_COL_GEOMETRY_POINT2D;

/* AeccuDbColLayoutData */
typedef struct _dwg_entity_AECCU_COL_LAYOUTDATA
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColLayoutData aec;
} Dwg_Entity_AECCU_COL_LAYOUTDATA;

/* AeccuDbColModAdd */
typedef struct _dwg_entity_AECCU_COL_MODIFIER_ADD
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColModAdd aec;
} Dwg_Entity_AECCU_COL_MODIFIER_ADD;

/* AeccuDbColModCutPlane */
typedef struct _dwg_entity_AECCU_COL_MODIFIER_CUTPLANE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColModCutPlane aec;
} Dwg_Entity_AECCU_COL_MODIFIER_CUTPLANE;

/* AeccuDbColModExtrusion */
typedef struct _dwg_entity_AECCU_COL_MODIFIER_EXTRUSION
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColModExtrusion aec;
} Dwg_Entity_AECCU_COL_MODIFIER_EXTRUSION;

/* AeccuDbColModGroup */
typedef struct _dwg_entity_AECCU_COL_MODIFIER_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColModGroup aec;
} Dwg_Entity_AECCU_COL_MODIFIER_GROUP;

/* AeccuDbColModPath */
typedef struct _dwg_entity_AECCU_COL_MODIFIER_PATH
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColModPath aec;
} Dwg_Entity_AECCU_COL_MODIFIER_PATH;

/* AeccuDbColModSubtract */
typedef struct _dwg_entity_AECCU_COL_MODIFIER_SUBTRACT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColModSubtract aec;
} Dwg_Entity_AECCU_COL_MODIFIER_SUBTRACT;

/* AeccuDbColModTransition */
typedef struct _dwg_entity_AECCU_COL_MODIFIER_TRANSITION
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColModTransition aec;
} Dwg_Entity_AECCU_COL_MODIFIER_TRANSITION;

/* AeccuDbColProfile */
typedef struct _dwg_entity_AECCU_COL_PROFILE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColProfile aec;
} Dwg_Entity_AECCU_COL_PROFILE;

/* AeccuDbColParameter */
typedef struct _dwg_object_AECCU_COL_PROFILE_REL
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbColParameter aec;
} Dwg_Object_AECCU_COL_PROFILE_REL;

/* AeccuDbColWorkPlane */
typedef struct _dwg_entity_AECCU_COL_WORKPLANE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColWorkPlane aec;
} Dwg_Entity_AECCU_COL_WORKPLANE;

/* AeccuDbColWorkPlaneRef */
typedef struct _dwg_entity_AECCU_COL_WORKPLANE_REF
{
  struct _dwg_object_entity *parent;
  Dwg_AECCUDbColWorkPlaneRef aec;
} Dwg_Entity_AECCU_COL_WORKPLANE_REF;

/* AeccDbAlignment */
typedef struct _dwg_entity_AECC_ALIGNMENT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignment aec;
} Dwg_Entity_AECC_ALIGNMENT;

/* AeccDbAlignmentCantLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_CANT_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentCantLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_CANT_LABEL_GROUP;

/* AeccDbAlignmentCurveLabel */
typedef struct _dwg_entity_AECC_ALIGNMENT_CURVE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentCurveLabel aec;
} Dwg_Entity_AECC_ALIGNMENT_CURVE_LABEL;

/* AeccDbAlignmentDesignSpeedLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_DESIGNSPEED_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentDesignSpeedLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_DESIGNSPEED_LABELING;

/* AeccDbAlignmentDesignCheckSet */
typedef struct _dwg_object_AECC_ALIGNMENT_DESIGN_CHECK_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbAlignmentDesignCheckSet aec;
} Dwg_Object_AECC_ALIGNMENT_DESIGN_CHECK_SET;

/* AeccDbAlignmentGeomPointLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_GEOMPOINT_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentGeomPointLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_GEOMPOINT_LABELING;

/* AeccDbAlignmentIndexedPILabel */
typedef struct _dwg_entity_AECC_ALIGNMENT_INDEXED_PI_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentIndexedPILabel aec;
} Dwg_Entity_AECC_ALIGNMENT_INDEXED_PI_LABEL;

/* AeccDbAlignmentLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_LABELING;

/* AeccDbAlignStnLabelsDlgTemplate */
typedef struct _dwg_object_AECC_ALIGNMENT_LABEL_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbAlignStnLabelsDlgTemplate aec;
} Dwg_Object_AECC_ALIGNMENT_LABEL_SET;

/* LabelGroupsInLabelSetExtensionObject */
typedef struct _dwg_object_AECC_ALIGNMENT_LABEL_SET_EXT
{
  struct _dwg_object_object *parent;
  Dwg_AECCLabelGroupsInLabelSetExtensionObject aec;
} Dwg_Object_AECC_ALIGNMENT_LABEL_SET_EXT;

/* AeccDbAlignmentMinorStationLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_MINOR_STATION_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentMinorStationLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_MINOR_STATION_LABELING;

/* AeccDbAlignmentParcelNode */
typedef struct _dwg_object_AECC_ALIGNMENT_PARCEL_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbAlignmentParcelNode aec;
} Dwg_Object_AECC_ALIGNMENT_PARCEL_NODE;

/* AeccDbAlignmentPILabel */
typedef struct _dwg_entity_AECC_ALIGNMENT_PI_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentPILabel aec;
} Dwg_Entity_AECC_ALIGNMENT_PI_LABEL;

/* AeccDbAlignmentPILabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_PI_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentPILabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_PI_LABELING;

/* AeccDbAlignmentSpiralLabel */
typedef struct _dwg_entity_AECC_ALIGNMENT_SPIRAL_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentSpiralLabel aec;
} Dwg_Entity_AECC_ALIGNMENT_SPIRAL_LABEL;

/* AeccDbAlignmentStaEquLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_STAEQU_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentStaEquLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_STAEQU_LABELING;

/* AeccDbAlignmentStationLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_STATION_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentStationLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_STATION_LABELING;

/* AeccDbAlignmentStyle */
typedef struct _dwg_object_AECC_ALIGNMENT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbAlignmentStyle aec;
} Dwg_Object_AECC_ALIGNMENT_STYLE;

/* AeccDbAlignmentSuperelevationLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentSuperelevationLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP;

/* AeccDbAlignmentTable */
typedef struct _dwg_entity_AECC_ALIGNMENT_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentTable aec;
} Dwg_Entity_AECC_ALIGNMENT_TABLE;

/* AeccDbAlignmentTangentLabel */
typedef struct _dwg_entity_AECC_ALIGNMENT_TANGENT_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentTangentLabel aec;
} Dwg_Entity_AECC_ALIGNMENT_TANGENT_LABEL;

/* AeccDbAlignmentVAGeomPointLabeling */
typedef struct _dwg_entity_AECC_ALIGNMENT_VAGEOMPOINT_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAlignmentVAGeomPointLabeling aec;
} Dwg_Entity_AECC_ALIGNMENT_VAGEOMPOINT_LABELING;

/* AeccDbAnnotation */
typedef struct _dwg_object_AECC_ANNOTATION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbAnnotation aec;
} Dwg_Object_AECC_ANNOTATION;

/* AeccDbAppurtenance */
typedef struct _dwg_entity_AECC_APPURTENANCE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAppurtenance aec;
} Dwg_Entity_AECC_APPURTENANCE;

/* AeccDbAppurtenanceLabel */
typedef struct _dwg_entity_AECC_APPURTENANCE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAppurtenanceLabel aec;
} Dwg_Entity_AECC_APPURTENANCE_LABEL;

/* AeccDbAppurtenanceProfileLabel */
typedef struct _dwg_entity_AECC_APPURTENANCE_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAppurtenanceProfileLabel aec;
} Dwg_Entity_AECC_APPURTENANCE_PROFILE_LABEL;

/* AeccDbAppurtenanceStyle */
typedef struct _dwg_object_AECC_APPURTENANCE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbAppurtenanceStyle aec;
} Dwg_Object_AECC_APPURTENANCE_STYLE;

/* AeccDbAssembly */
typedef struct _dwg_entity_AECC_ASSEMBLY
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAssembly aec;
} Dwg_Entity_AECC_ASSEMBLY;

/* AeccDbAssemblyStyle */
typedef struct _dwg_object_AECC_ASSEMBLY_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbAssemblyStyle aec;
} Dwg_Object_AECC_ASSEMBLY_STYLE;

/* AeccDbAutoCorridorFeatureLine */
typedef struct _dwg_entity_AECC_AUTO_CORRIDOR_FEATURE_LINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAutoCorridorFeatureLine aec;
} Dwg_Entity_AECC_AUTO_CORRIDOR_FEATURE_LINE;

/* AeccDbAutoFeatureLabeling */
typedef struct _dwg_entity_AECC_AUTO_FEATURE_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAutoFeatureLabeling aec;
} Dwg_Entity_AECC_AUTO_FEATURE_LABELING;

/* AeccDbAutoFeatureLine */
typedef struct _dwg_entity_AECC_AUTO_FEATURE_LINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbAutoFeatureLine aec;
} Dwg_Entity_AECC_AUTO_FEATURE_LINE;

/* AeccDbGraphStyleBands */
typedef struct _dwg_object_AECC_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleBands aec;
} Dwg_Object_AECC_BAND_STYLE;

/* AeccDbGraphBandStyleSet */
typedef struct _dwg_object_AECC_BAND_STYLE_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphBandStyleSet aec;
} Dwg_Object_AECC_BAND_STYLE_SET;

/* AeccDbBuildingElementCol */
typedef struct _dwg_object_AECC_BUILDINGELEMENTCOL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbBuildingElementCol aec;
} Dwg_Object_AECC_BUILDINGELEMENTCOL;

/* AeccDbBuildingSite */
typedef struct _dwg_entity_AECC_BUILDINGSITE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbBuildingSite aec;
} Dwg_Entity_AECC_BUILDINGSITE;

/* AeccDbBuildingSiteStyle */
typedef struct _dwg_object_AECC_BUILDING_SITE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbBuildingSiteStyle aec;
} Dwg_Object_AECC_BUILDING_SITE_STYLE;

/* AeccDbCantBandLabeling */
typedef struct _dwg_entity_AECC_CANT_BAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCantBandLabeling aec;
} Dwg_Entity_AECC_CANT_BAND_LABELGROUP;

/* AeccDbCantDiagram */
typedef struct _dwg_entity_AECC_CANT_DIAGRAM_VIEW
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCantDiagram aec;
} Dwg_Entity_AECC_CANT_DIAGRAM_VIEW;

/* AeccDbGraphStyleCant */
typedef struct _dwg_object_AECC_CANT_DIAGRAM_VIEW_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleCant aec;
} Dwg_Object_AECC_CANT_DIAGRAM_VIEW_STYLE;

/* AeccDbCatchmentArea */
typedef struct _dwg_entity_AECC_CATCHMENT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCatchmentArea aec;
} Dwg_Entity_AECC_CATCHMENT;

/* AeccDbCatchmentAreaLabel */
typedef struct _dwg_entity_AECC_CATCHMENTAREA_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCatchmentAreaLabel aec;
} Dwg_Entity_AECC_CATCHMENTAREA_LABEL;

/* AeccDbCatchmentAreaStyle */
typedef struct _dwg_object_AECC_CATCHMENT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCatchmentAreaStyle aec;
} Dwg_Object_AECC_CATCHMENT_STYLE;

/* AeccDbNetworkState */
typedef struct _dwg_entity_AECC_CIVILBASESTATE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbNetworkState aec;
} Dwg_Entity_AECC_CIVILBASESTATE;

/* AeccDbCivilViewportConfig */
typedef struct _dwg_object_AECC_CIVIL_VIEWPORT_CONFIG
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCivilViewportConfig aec;
} Dwg_Object_AECC_CIVIL_VIEWPORT_CONFIG;

/* AeccDbClassFolderNode */
typedef struct _dwg_object_AECC_CLASS_FOLDER_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbClassFolderNode aec;
} Dwg_Object_AECC_CLASS_FOLDER_NODE;

/* AeccDbClassNode */
typedef struct _dwg_object_AECC_CLASS_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbClassNode aec;
} Dwg_Object_AECC_CLASS_NODE;

/* AeccDbCogoBandLabeling */
typedef struct _dwg_entity_AECC_COGO_BAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCogoBandLabeling aec;
} Dwg_Entity_AECC_COGO_BAND_LABELGROUP;

/* AeccDbCogoPoint */
typedef struct _dwg_entity_AECC_COGO_POINT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCogoPoint aec;
} Dwg_Entity_AECC_COGO_POINT;

/* AeccDbCorridor */
typedef struct _dwg_entity_AECC_CORRIDOR
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCorridor aec;
} Dwg_Entity_AECC_CORRIDOR;

/* AeccDbCorridorStyle */
typedef struct _dwg_object_AECC_CORRIDOR_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCorridorStyle aec;
} Dwg_Object_AECC_CORRIDOR_STYLE;

/* AeccDbCrossingPressurePipeProfileLabel */
typedef struct _dwg_entity_AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCrossingPressurePipeProfileLabel aec;
} Dwg_Entity_AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL;

/* AeccDbCrossingPipeProfileLabel */
typedef struct _dwg_entity_AECC_CROSSING__PIPE_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCrossingPipeProfileLabel aec;
} Dwg_Entity_AECC_CROSSING__PIPE_PROFILE_LABEL;

/* AeccDbCSVGrid */
typedef struct _dwg_entity_AECC_CSVGRID
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCSVGrid aec;
} Dwg_Entity_AECC_CSVGRID;

/* AeccDbCSVViewportConfig */
typedef struct _dwg_object_AECC_CSV_VIEWPORT_CONFIG
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCSVViewportConfig aec;
} Dwg_Object_AECC_CSV_VIEWPORT_CONFIG;

/* AeccDbCurveScheduleTable */
typedef struct _dwg_entity_AECC_CURVE_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbCurveScheduleTable aec;
} Dwg_Entity_AECC_CURVE_TABLE;

/* AeccDbMarkerStyleBlockMap */
typedef struct _dwg_object_AECC_DBMARKER_STYLE_BLOCK_MAP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbMarkerStyleBlockMap aec;
} Dwg_Object_AECC_DBMARKER_STYLE_BLOCK_MAP;

/* AeccDbCFDBData */
typedef struct _dwg_object_AECC_DB_CFDBDATA
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCFDBData aec;
} Dwg_Object_AECC_DB_CFDBDATA;

/* AeccDbCFDBBoundedVolume */
typedef struct _dwg_object_AECC_DB_CFDB_BOUNDED_VOL_SURFACE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCFDBBoundedVolume aec;
} Dwg_Object_AECC_DB_CFDB_BOUNDED_VOL_SURFACE;

/* AeccDbCFDBVolumeSet */
typedef struct _dwg_object_AECC_DB_CFDB_VOLUME_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCFDBVolumeSet aec;
} Dwg_Object_AECC_DB_CFDB_VOLUME_SET;

/* AeccDbCFDBVolumeSurface */
typedef struct _dwg_object_AECC_DB_CFDB_VOLUME_SURFACE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCFDBVolumeSurface aec;
} Dwg_Object_AECC_DB_CFDB_VOLUME_SURFACE;

/* AeccDbVAlignFixedArcHLPtInfos */
typedef struct _dwg_object_AECC_DB_FIXED_ARC_HLPT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignFixedArcHLPtInfos aec;
} Dwg_Object_AECC_DB_FIXED_ARC_HLPT;

/* AeccDbVAlignFixedParabolaHLPtInfos */
typedef struct _dwg_object_AECC_DB_FIXED_PARABOLA_HLPT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignFixedParabolaHLPtInfos aec;
} Dwg_Object_AECC_DB_FIXED_PARABOLA_HLPT;

/* AeccDbVAlignFixedParabolaHLPtPatsPeakInfos */
typedef struct _dwg_object_AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignFixedParabolaHLPtPatsPeakInfos aec;
} Dwg_Object_AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK;

/* AeccDbVAlignFloatTangentGradeLenInfos */
typedef struct _dwg_object_AECC_DB_FLOAT_TANGENT_GRADELEN
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignFloatTangentGradeLenInfos aec;
} Dwg_Object_AECC_DB_FLOAT_TANGENT_GRADELEN;

/* AeccDbDictRecord */
typedef struct _dwg_object_AECC_DICT_RECORD
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDictRecord aec;
} Dwg_Object_AECC_DICT_RECORD;

/* AeccDbDispRep */
typedef struct _dwg_object_AECC_DISP_REP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRep aec;
} Dwg_Object_AECC_DISP_REP;

/* AeccDbViewAlignment */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignment aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT;

/* AeccDbViewAlignmentCantLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentCantLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP;

/* AeccDbViewAlignmentCSV */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentCSV aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_CSV;

/* AeccDbViewAlignmentCurveLabel */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_CURVE_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentCurveLabel aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_CURVE_LABEL;

/* AeccDbViewAlignmentDesignSpeedLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentDesignSpeedLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP;

/* AeccDbViewAlignmentGeomPointLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentGeomPointLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP;

/* AeccDbViewAlignmentIndexedPILabel */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentIndexedPILabel aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL;

/* AeccDbViewAlignmentMinorStationLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentMinorStationLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP;

/* AeccDbViewAlignmentPILabel */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_PI_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentPILabel aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_PI_LABEL;

/* AeccDbViewAlignmentPILabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_PI_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentPILabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_PI_LABELING;

/* AeccDbViewAlignmentSpiralLabel */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentSpiralLabel aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL;

/* AeccDbViewAlignmentStaEquLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentStaEquLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP;

/* AeccDbViewAlignmentStationLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentStationLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP;

/* AeccDbViewStaOffsetLabel */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewStaOffsetLabel aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL;

/* AeccDbViewAlignmentSuperelevationLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentSuperelevationLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP;

/* AeccDbViewAlignmentTable */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentTable aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_TABLE;

/* AeccDbViewAlignmentTangentLabel */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentTangentLabel aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL;

/* AeccDbViewAlignmentVAGeomPointLabeling */
typedef struct _dwg_object_AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAlignmentVAGeomPointLabeling aec;
} Dwg_Object_AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING;

/* AeccDbDispRepAppurtenance */
typedef struct _dwg_object_AECC_DISP_REP_APPURTENANCE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAppurtenance aec;
} Dwg_Object_AECC_DISP_REP_APPURTENANCE;

/* AeccDbDispRepAppurtenanceCSV */
typedef struct _dwg_object_AECC_DISP_REP_APPURTENANCE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAppurtenanceCSV aec;
} Dwg_Object_AECC_DISP_REP_APPURTENANCE_CSV;

/* AeccDbViewAppurtenanceLabel */
typedef struct _dwg_object_AECC_DISP_REP_APPURTENANCE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAppurtenanceLabel aec;
} Dwg_Object_AECC_DISP_REP_APPURTENANCE_LABELING;

/* AeccDbViewAppurtenanceProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAppurtenanceProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING;

/* AeccDbViewAssembly */
typedef struct _dwg_object_AECC_DISP_REP_ASSEMBLY
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewAssembly aec;
} Dwg_Object_AECC_DISP_REP_ASSEMBLY;

/* AeccDbDispRepAutoCorridorFeatureLine */
typedef struct _dwg_object_AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAutoCorridorFeatureLine aec;
} Dwg_Object_AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE;

/* AeccDbDispRepAutoCorridorFeatureLineProfile */
typedef struct _dwg_object_AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAutoCorridorFeatureLineProfile aec;
} Dwg_Object_AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE;

/* AeccDbDispRepAutoCorridorFeatureLineSection */
typedef struct _dwg_object_AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAutoCorridorFeatureLineSection aec;
} Dwg_Object_AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION;

/* AeccDbDispRepAutoFeatureLine */
typedef struct _dwg_object_AECC_DISP_REP_AUTO_FEATURE_LINE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAutoFeatureLine aec;
} Dwg_Object_AECC_DISP_REP_AUTO_FEATURE_LINE;

/* AeccDbDispRepAutoFeatureLineCSV */
typedef struct _dwg_object_AECC_DISP_REP_AUTO_FEATURE_LINE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAutoFeatureLineCSV aec;
} Dwg_Object_AECC_DISP_REP_AUTO_FEATURE_LINE_CSV;

/* AeccDbDispRepAutoFeatureLineProfile */
typedef struct _dwg_object_AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAutoFeatureLineProfile aec;
} Dwg_Object_AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE;

/* AeccDbDispRepAutoFeatureLineSection */
typedef struct _dwg_object_AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepAutoFeatureLineSection aec;
} Dwg_Object_AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION;

/* AeccDbDispRepBuildingSite */
typedef struct _dwg_object_AECC_DISP_REP_BUILDINGSITE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepBuildingSite aec;
} Dwg_Object_AECC_DISP_REP_BUILDINGSITE;

/* AeccDbDispRepBSUtilConnector */
typedef struct _dwg_object_AECC_DISP_REP_BUILDINGUTIL_CONNECTOR
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepBSUtilConnector aec;
} Dwg_Object_AECC_DISP_REP_BUILDINGUTIL_CONNECTOR;

/* AeccDbDispRepCantDiagram */
typedef struct _dwg_object_AECC_DISP_REP_CANT_DIAGRAM_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepCantDiagram aec;
} Dwg_Object_AECC_DISP_REP_CANT_DIAGRAM_VIEW;

/* AeccDbDispRepCatchmentArea */
typedef struct _dwg_object_AECC_DISP_REP_CATCHMENT_AREA
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepCatchmentArea aec;
} Dwg_Object_AECC_DISP_REP_CATCHMENT_AREA;

/* AeccDbViewCatchmentAreaLabel */
typedef struct _dwg_object_AECC_DISP_REP_CATCHMENT_AREA_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewCatchmentAreaLabel aec;
} Dwg_Object_AECC_DISP_REP_CATCHMENT_AREA_LABEL;

/* AeccDbViewCorridor */
typedef struct _dwg_object_AECC_DISP_REP_CORRIDOR
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewCorridor aec;
} Dwg_Object_AECC_DISP_REP_CORRIDOR;

/* AeccDbViewCrossingPipeProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewCrossingPipeProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING;

/* AeccDbViewCrossingPressurePipeProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewCrossingPressurePipeProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING;

/* AeccDbDispRepCSVStationSlider */
typedef struct _dwg_object_AECC_DISP_REP_CSVSTATIONSLIDER
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepCSVStationSlider aec;
} Dwg_Object_AECC_DISP_REP_CSVSTATIONSLIDER;

/* AeccDbViewCurveScheduleTable */
typedef struct _dwg_object_AECC_DISP_REP_CURVE_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewCurveScheduleTable aec;
} Dwg_Object_AECC_DISP_REP_CURVE_TABLE;

/* AeccDbViewFace */
typedef struct _dwg_object_AECC_DISP_REP_FACE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFace aec;
} Dwg_Object_AECC_DISP_REP_FACE;

/* AeccDbViewFeature */
typedef struct _dwg_object_AECC_DISP_REP_FEATURE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFeature aec;
} Dwg_Object_AECC_DISP_REP_FEATURE;

/* AeccDbViewFeatureLabel */
typedef struct _dwg_object_AECC_DISP_REP_FEATURE_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFeatureLabel aec;
} Dwg_Object_AECC_DISP_REP_FEATURE_LABEL;

/* AeccDbDispRepFeatureLine */
typedef struct _dwg_object_AECC_DISP_REP_FEATURE_LINE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepFeatureLine aec;
} Dwg_Object_AECC_DISP_REP_FEATURE_LINE;

/* AeccDbDispRepFeatureLineCSV */
typedef struct _dwg_object_AECC_DISP_REP_FEATURE_LINE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepFeatureLineCSV aec;
} Dwg_Object_AECC_DISP_REP_FEATURE_LINE_CSV;

/* AeccDbDispRepFeatureLineProfile */
typedef struct _dwg_object_AECC_DISP_REP_FEATURE_LINE_PROFILE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepFeatureLineProfile aec;
} Dwg_Object_AECC_DISP_REP_FEATURE_LINE_PROFILE;

/* AeccDbDispRepFeatureLineSection */
typedef struct _dwg_object_AECC_DISP_REP_FEATURE_LINE_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepFeatureLineSection aec;
} Dwg_Object_AECC_DISP_REP_FEATURE_LINE_SECTION;

/* AeccDbDispRepFitting */
typedef struct _dwg_object_AECC_DISP_REP_FITTING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepFitting aec;
} Dwg_Object_AECC_DISP_REP_FITTING;

/* AeccDbDispRepFittingCSV */
typedef struct _dwg_object_AECC_DISP_REP_FITTING_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepFittingCSV aec;
} Dwg_Object_AECC_DISP_REP_FITTING_CSV;

/* AeccDbViewFittingLabel */
typedef struct _dwg_object_AECC_DISP_REP_FITTING_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFittingLabel aec;
} Dwg_Object_AECC_DISP_REP_FITTING_LABELING;

/* AeccDbViewFittingProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_FITTING_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFittingProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_FITTING_PROFILE_LABELING;

/* AeccDbViewFlowSegmentLabel */
typedef struct _dwg_object_AECC_DISP_REP_FLOW_SEGMENT_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFlowSegmentLabel aec;
} Dwg_Object_AECC_DISP_REP_FLOW_SEGMENT_LABEL;

/* AeccDbViewGeneralLabel */
typedef struct _dwg_object_AECC_DISP_REP_GENERAL_SEGMENT_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewGeneralLabel aec;
} Dwg_Object_AECC_DISP_REP_GENERAL_SEGMENT_LABEL;

/* AeccDbDispRepGrading */
typedef struct _dwg_object_AECC_DISP_REP_GRADING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepGrading aec;
} Dwg_Object_AECC_DISP_REP_GRADING;

/* AeccDbDispRepGraph */
typedef struct _dwg_object_AECC_DISP_REP_GRAPH
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepGraph aec;
} Dwg_Object_AECC_DISP_REP_GRAPH;

/* AeccDbDispRepGraphProfileNetworkPart */
typedef struct _dwg_object_AECC_DISP_REP_GRAPHPROFILE_NETWORKPART
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepGraphProfileNetworkPart aec;
} Dwg_Object_AECC_DISP_REP_GRAPHPROFILE_NETWORKPART;

/* AeccDbDispRepGraphProfilePressurePart */
typedef struct _dwg_object_AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepGraphProfilePressurePart aec;
} Dwg_Object_AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART;

/* AeccDbDispRepSurfaceGrid */
typedef struct _dwg_object_AECC_DISP_REP_GRID_SURFACE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSurfaceGrid aec;
} Dwg_Object_AECC_DISP_REP_GRID_SURFACE;

/* AeccDbDispRepSurfaceGridCSV */
typedef struct _dwg_object_AECC_DISP_REP_GRID_SURFACE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSurfaceGridCSV aec;
} Dwg_Object_AECC_DISP_REP_GRID_SURFACE_CSV;

/* AeccDbViewHorizontalGeometryBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewHorizontalGeometryBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP;

/* AeccDbDispRepHydroRegion */
typedef struct _dwg_object_AECC_DISP_REP_HYDRO_REGION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepHydroRegion aec;
} Dwg_Object_AECC_DISP_REP_HYDRO_REGION;

/* AeccDbDispRepInterferenceCheck */
typedef struct _dwg_object_AECC_DISP_REP_INTERFERENCE_CHECK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepInterferenceCheck aec;
} Dwg_Object_AECC_DISP_REP_INTERFERENCE_CHECK;

/* AeccDbDispRepInterference */
typedef struct _dwg_object_AECC_DISP_REP_INTERFERENCE_PART
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepInterference aec;
} Dwg_Object_AECC_DISP_REP_INTERFERENCE_PART;

/* AeccDbDispRepInterferenceCSV */
typedef struct _dwg_object_AECC_DISP_REP_INTERFERENCE_PART_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepInterferenceCSV aec;
} Dwg_Object_AECC_DISP_REP_INTERFERENCE_PART_SECTION;

/* AeccDbDispRepIntersection */
typedef struct _dwg_object_AECC_DISP_REP_INTERSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepIntersection aec;
} Dwg_Object_AECC_DISP_REP_INTERSECTION;

/* AeccDbViewIntersectionLocationLabel */
typedef struct _dwg_object_AECC_DISP_REP_INTERSECTION_LOCATION_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewIntersectionLocationLabel aec;
} Dwg_Object_AECC_DISP_REP_INTERSECTION_LOCATION_LABELING;

/* AeccDbViewLabeling */
typedef struct _dwg_object_AECC_DISP_REP_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewLabeling aec;
} Dwg_Object_AECC_DISP_REP_LABELING;

/* AeccDbViewLegendScheduleTable */
typedef struct _dwg_object_AECC_DISP_REP_LEGEND_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewLegendScheduleTable aec;
} Dwg_Object_AECC_DISP_REP_LEGEND_TABLE;

/* AeccDbViewLineBetweenPointsLabel */
typedef struct _dwg_object_AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewLineBetweenPointsLabel aec;
} Dwg_Object_AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL;

/* AeccDbViewLotLineScheduleTable */
typedef struct _dwg_object_AECC_DISP_REP_LINE_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewLotLineScheduleTable aec;
} Dwg_Object_AECC_DISP_REP_LINE_TABLE;

/* AeccDbViewLotLineCSV */
typedef struct _dwg_object_AECC_DISP_REP_LOTLINE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewLotLineCSV aec;
} Dwg_Object_AECC_DISP_REP_LOTLINE_CSV;

/* AeccDbDispRepMassHaulLine */
typedef struct _dwg_object_AECC_DISP_REP_MASSHAULLINE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepMassHaulLine aec;
} Dwg_Object_AECC_DISP_REP_MASSHAULLINE;

/* AeccDbDispRepGraphMassHaulView */
typedef struct _dwg_object_AECC_DISP_REP_MASS_HAUL_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepGraphMassHaulView aec;
} Dwg_Object_AECC_DISP_REP_MASS_HAUL_VIEW;

/* AeccDbViewMatchLineLabeling */
typedef struct _dwg_object_AECC_DISP_REP_MATCHLINE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewMatchLineLabeling aec;
} Dwg_Object_AECC_DISP_REP_MATCHLINE_LABELING;

/* AeccDbDispRepMatchLine */
typedef struct _dwg_object_AECC_DISP_REP_MATCH_LINE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepMatchLine aec;
} Dwg_Object_AECC_DISP_REP_MATCH_LINE;

/* AeccDbDispRepMaterialSection */
typedef struct _dwg_object_AECC_DISP_REP_MATERIAL_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepMaterialSection aec;
} Dwg_Object_AECC_DISP_REP_MATERIAL_SECTION;

/* AeccDbDispRepNetwork */
typedef struct _dwg_object_AECC_DISP_REP_NETWORK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepNetwork aec;
} Dwg_Object_AECC_DISP_REP_NETWORK;

/* AeccDbViewNoteLabel */
typedef struct _dwg_object_AECC_DISP_REP_NOTE_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewNoteLabel aec;
} Dwg_Object_AECC_DISP_REP_NOTE_LABEL;

/* AeccDbViewOffsetElevLabel */
typedef struct _dwg_object_AECC_DISP_REP_OFFSET_ELEV_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewOffsetElevLabel aec;
} Dwg_Object_AECC_DISP_REP_OFFSET_ELEV_LABEL;

/* AeccDbViewParcelBoundary */
typedef struct _dwg_object_AECC_DISP_REP_PARCEL_BOUNDARY
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewParcelBoundary aec;
} Dwg_Object_AECC_DISP_REP_PARCEL_BOUNDARY;

/* AeccDbViewParcelFaceLabel */
typedef struct _dwg_object_AECC_DISP_REP_PARCEL_FACE_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewParcelFaceLabel aec;
} Dwg_Object_AECC_DISP_REP_PARCEL_FACE_LABEL;

/* AeccDbViewLotLine */
typedef struct _dwg_object_AECC_DISP_REP_PARCEL_SEGMENT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewLotLine aec;
} Dwg_Object_AECC_DISP_REP_PARCEL_SEGMENT;

/* AeccDbViewParcelSegmentLabel */
typedef struct _dwg_object_AECC_DISP_REP_PARCEL_SEGMENT_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewParcelSegmentLabel aec;
} Dwg_Object_AECC_DISP_REP_PARCEL_SEGMENT_LABEL;

/* AeccDbViewParcelSegmentTable */
typedef struct _dwg_object_AECC_DISP_REP_PARCEL_SEGMENT_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewParcelSegmentTable aec;
} Dwg_Object_AECC_DISP_REP_PARCEL_SEGMENT_TABLE;

/* AeccDbViewFaceScheduleTable */
typedef struct _dwg_object_AECC_DISP_REP_PARCEL_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFaceScheduleTable aec;
} Dwg_Object_AECC_DISP_REP_PARCEL_TABLE;

/* AeccDbDispRepPipe */
typedef struct _dwg_object_AECC_DISP_REP_PIPE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepPipe aec;
} Dwg_Object_AECC_DISP_REP_PIPE;

/* AeccDbViewPipeNetworkBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPipeNetworkBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP;

/* AeccDbDispRepPipeCSV */
typedef struct _dwg_object_AECC_DISP_REP_PIPE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepPipeCSV aec;
} Dwg_Object_AECC_DISP_REP_PIPE_CSV;

/* AeccDbViewPipeLabel */
typedef struct _dwg_object_AECC_DISP_REP_PIPE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPipeLabel aec;
} Dwg_Object_AECC_DISP_REP_PIPE_LABELING;

/* AeccDbViewPipeProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_PIPE_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPipeProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_PIPE_PROFILE_LABELING;

/* AeccDbViewPipeSectionLabel */
typedef struct _dwg_object_AECC_DISP_REP_PIPE_SECTION_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPipeSectionLabel aec;
} Dwg_Object_AECC_DISP_REP_PIPE_SECTION_LABELING;

/* AeccDbViewPipeAndStructureTable */
typedef struct _dwg_object_AECC_DISP_REP_PIPE_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPipeAndStructureTable aec;
} Dwg_Object_AECC_DISP_REP_PIPE_TABLE;

/* AeccDbViewPointEnt */
typedef struct _dwg_object_AECC_DISP_REP_POINT_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPointEnt aec;
} Dwg_Object_AECC_DISP_REP_POINT_ENT;

/* AeccDbViewPointGroup */
typedef struct _dwg_object_AECC_DISP_REP_POINT_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPointGroup aec;
} Dwg_Object_AECC_DISP_REP_POINT_GROUP;

/* AeccDbViewPointScheduleTable */
typedef struct _dwg_object_AECC_DISP_REP_POINT_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPointScheduleTable aec;
} Dwg_Object_AECC_DISP_REP_POINT_TABLE;

/* AeccDbDispRepPressurePipeNetwork */
typedef struct _dwg_object_AECC_DISP_REP_PRESSUREPIPENETWORK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepPressurePipeNetwork aec;
} Dwg_Object_AECC_DISP_REP_PRESSUREPIPENETWORK;

/* AeccDbDispRepPressurePartCSV */
typedef struct _dwg_object_AECC_DISP_REP_PRESSURE_PART_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepPressurePartCSV aec;
} Dwg_Object_AECC_DISP_REP_PRESSURE_PART_CSV;

/* AeccDbViewPressurePartTable */
typedef struct _dwg_object_AECC_DISP_REP_PRESSURE_PART_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPressurePartTable aec;
} Dwg_Object_AECC_DISP_REP_PRESSURE_PART_TABLE;

/* AeccDbDispRepPressurePipe */
typedef struct _dwg_object_AECC_DISP_REP_PRESSURE_PIPE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepPressurePipe aec;
} Dwg_Object_AECC_DISP_REP_PRESSURE_PIPE;

/* AeccDbDispRepPressurePipeCSV */
typedef struct _dwg_object_AECC_DISP_REP_PRESSURE_PIPE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepPressurePipeCSV aec;
} Dwg_Object_AECC_DISP_REP_PRESSURE_PIPE_CSV;

/* AeccDbViewPressurePipeLabel */
typedef struct _dwg_object_AECC_DISP_REP_PRESSURE_PIPE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPressurePipeLabel aec;
} Dwg_Object_AECC_DISP_REP_PRESSURE_PIPE_LABELING;

/* AeccDbViewPressurePipeProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPressurePipeProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING;

/* AeccDbViewPressurePipeSectionLabel */
typedef struct _dwg_object_AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPressurePipeSectionLabel aec;
} Dwg_Object_AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING;

/* AeccDbDispRepVAlignment */
typedef struct _dwg_object_AECC_DISP_REP_PROFILE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepVAlignment aec;
} Dwg_Object_AECC_DISP_REP_PROFILE;

/* AeccDbViewProfileDataBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewProfileDataBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP;

/* AeccDbDispRepProfileCrossing */
typedef struct _dwg_object_AECC_DISP_REP_PROFILE_CROSSING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepProfileCrossing aec;
} Dwg_Object_AECC_DISP_REP_PROFILE_CROSSING;

/* AeccDbViewProfileCrossingLabeling */
typedef struct _dwg_object_AECC_DISP_REP_PROFILE_CROSSING_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewProfileCrossingLabeling aec;
} Dwg_Object_AECC_DISP_REP_PROFILE_CROSSING_LABEL;

/* AeccDbDispRepProfileProjection */
typedef struct _dwg_object_AECC_DISP_REP_PROFILE_PROJECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepProfileProjection aec;
} Dwg_Object_AECC_DISP_REP_PROFILE_PROJECTION;

/* AeccDbViewProfileProjectionLabeling */
typedef struct _dwg_object_AECC_DISP_REP_PROFILE_PROJECTION_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewProfileProjectionLabeling aec;
} Dwg_Object_AECC_DISP_REP_PROFILE_PROJECTION_LABEL;

/* AeccDbDispRepGraphProfile */
typedef struct _dwg_object_AECC_DISP_REP_PROFILE_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepGraphProfile aec;
} Dwg_Object_AECC_DISP_REP_PROFILE_VIEW;

/* AeccDbViewProfileViewDepthLabel */
typedef struct _dwg_object_AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewProfileViewDepthLabel aec;
} Dwg_Object_AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL;

/* AeccDbDispRepQuantityTakeoffAggregateTable */
typedef struct _dwg_object_AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepQuantityTakeoffAggregateTable aec;
} Dwg_Object_AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE;

/* AeccDbViewRehabNoteLabel */
typedef struct _dwg_object_AECC_DISP_REP_REHAB_NOTE_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewRehabNoteLabel aec;
} Dwg_Object_AECC_DISP_REP_REHAB_NOTE_LABEL;

/* AeccDbDispRepRehabWarningMarker */
typedef struct _dwg_object_AECC_DISP_REP_REHAB_WARNING_MARKER
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepRehabWarningMarker aec;
} Dwg_Object_AECC_DISP_REP_REHAB_WARNING_MARKER;

/* AeccDbViewRightofWay */
typedef struct _dwg_object_AECC_DISP_REP_RIGHT_OF_WAY
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewRightofWay aec;
} Dwg_Object_AECC_DISP_REP_RIGHT_OF_WAY;

/* AeccDbViewSampleLineLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SAMPLELINE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSampleLineLabeling aec;
} Dwg_Object_AECC_DISP_REP_SAMPLELINE_LABELING;

/* AeccDbDispRepSampleLine */
typedef struct _dwg_object_AECC_DISP_REP_SAMPLE_LINE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSampleLine aec;
} Dwg_Object_AECC_DISP_REP_SAMPLE_LINE;

/* AeccDbDispRepSampleLineGroup */
typedef struct _dwg_object_AECC_DISP_REP_SAMPLE_LINE_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSampleLineGroup aec;
} Dwg_Object_AECC_DISP_REP_SAMPLE_LINE_GROUP;

/* AeccDbDispRepSection */
typedef struct _dwg_object_AECC_DISP_REP_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSection aec;
} Dwg_Object_AECC_DISP_REP_SECTION;

/* AeccDbViewSectionalDataBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionalDataBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP;

/* AeccDbViewSectionDataBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionDataBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP;

/* AeccDbViewSectionSegmentBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionSegmentBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP;

/* AeccDbDispRepSectionCorridor */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_CORRIDOR
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSectionCorridor aec;
} Dwg_Object_AECC_DISP_REP_SECTION_CORRIDOR;

/* AeccDbViewSectionCorridorPointLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionCorridorPointLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP;

/* AeccDbViewSectionCrossingLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_CROSSING_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionCrossingLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTION_CROSSING_LABEL;

/* AeccDbViewSectionGradeBreakLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionGradeBreakLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP;

/* AeccDbViewSectionMinorOffsetLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionMinorOffsetLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP;

/* AeccDbViewSectionOffsetLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionOffsetLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP;

/* AeccDbDispRepSectionPipeNetwork */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_PIPENETWORK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSectionPipeNetwork aec;
} Dwg_Object_AECC_DISP_REP_SECTION_PIPENETWORK;

/* AeccDbDispRepSectionPressurePipeNetwork */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSectionPressurePipeNetwork aec;
} Dwg_Object_AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK;

/* AeccDbDispRepSectionProjection */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_PROJECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSectionProjection aec;
} Dwg_Object_AECC_DISP_REP_SECTION_PROJECTION;

/* AeccDbViewSectionProjectionLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_PROJECTION_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionProjectionLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTION_PROJECTION_LABEL;

/* AeccDbViewSectionSegmentLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionSegmentLabeling aec;
} Dwg_Object_AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP;

/* AeccDbDispRepGraphCrossSection */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepGraphCrossSection aec;
} Dwg_Object_AECC_DISP_REP_SECTION_VIEW;

/* AeccDbViewSectionViewDepthLabel */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSectionViewDepthLabel aec;
} Dwg_Object_AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL;

/* AeccDbDispRepSectionViewQuantityTakeoffTable */
typedef struct _dwg_object_AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSectionViewQuantityTakeoffTable aec;
} Dwg_Object_AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE;

/* AeccDbDispRepSheet */
typedef struct _dwg_object_AECC_DISP_REP_SHEET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSheet aec;
} Dwg_Object_AECC_DISP_REP_SHEET;

/* AeccDbViewSpanningPipeLabel */
typedef struct _dwg_object_AECC_DISP_REP_SPANNING_PIPE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSpanningPipeLabel aec;
} Dwg_Object_AECC_DISP_REP_SPANNING_PIPE_LABELING;

/* AeccDbViewSpanningPipeProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSpanningPipeProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING;

/* AeccDbViewStaElevLabel */
typedef struct _dwg_object_AECC_DISP_REP_STATION_ELEV_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewStaElevLabel aec;
} Dwg_Object_AECC_DISP_REP_STATION_ELEV_LABEL;

/* AeccDbDispRepStructure */
typedef struct _dwg_object_AECC_DISP_REP_STRUCTURE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepStructure aec;
} Dwg_Object_AECC_DISP_REP_STRUCTURE;

/* AeccDbDispRepStructureCSV */
typedef struct _dwg_object_AECC_DISP_REP_STRUCTURE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepStructureCSV aec;
} Dwg_Object_AECC_DISP_REP_STRUCTURE_CSV;

/* AeccDbViewStructureLabel */
typedef struct _dwg_object_AECC_DISP_REP_STRUCTURE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewStructureLabel aec;
} Dwg_Object_AECC_DISP_REP_STRUCTURE_LABELING;

/* AeccDbViewStructureProfileLabel */
typedef struct _dwg_object_AECC_DISP_REP_STRUCTURE_PROFILE_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewStructureProfileLabel aec;
} Dwg_Object_AECC_DISP_REP_STRUCTURE_PROFILE_LABELING;

/* AeccDbViewStructureSectionLabel */
typedef struct _dwg_object_AECC_DISP_REP_STRUCTURE_SECTION_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewStructureSectionLabel aec;
} Dwg_Object_AECC_DISP_REP_STRUCTURE_SECTION_LABELING;

/* AeccDbViewSubassembly */
typedef struct _dwg_object_AECC_DISP_REP_SUBASSEMBLY
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSubassembly aec;
} Dwg_Object_AECC_DISP_REP_SUBASSEMBLY;

/* AeccDbViewSuperElevationBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSuperElevationBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP;

/* AeccDbDispRepSuperelevationDiagram */
typedef struct _dwg_object_AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSuperelevationDiagram aec;
} Dwg_Object_AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW;

/* AeccDbDispRepSurface */
typedef struct _dwg_object_AECC_DISP_REP_SURFACE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSurface aec;
} Dwg_Object_AECC_DISP_REP_SURFACE;

/* AeccDbViewSurfaceContourLabeling */
typedef struct _dwg_object_AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSurfaceContourLabeling aec;
} Dwg_Object_AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP;

/* AeccDbViewSurfaceElevLabel */
typedef struct _dwg_object_AECC_DISP_REP_SURFACE_ELEVATION_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSurfaceElevLabel aec;
} Dwg_Object_AECC_DISP_REP_SURFACE_ELEVATION_LABEL;

/* AeccDbViewSurfaceSlopeLabel */
typedef struct _dwg_object_AECC_DISP_REP_SURFACE_SLOPE_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSurfaceSlopeLabel aec;
} Dwg_Object_AECC_DISP_REP_SURFACE_SLOPE_LABEL;

/* AeccDbViewSvFigureLabel */
typedef struct _dwg_object_AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSvFigureLabel aec;
} Dwg_Object_AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP;

/* AeccDbViewSvFigure */
typedef struct _dwg_object_AECC_DISP_REP_SVFIGURE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSvFigure aec;
} Dwg_Object_AECC_DISP_REP_SVFIGURE;

/* AeccDbViewSvFigureCSV */
typedef struct _dwg_object_AECC_DISP_REP_SVFIGURE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSvFigureCSV aec;
} Dwg_Object_AECC_DISP_REP_SVFIGURE_CSV;

/* AeccDbViewSvFigureProfile */
typedef struct _dwg_object_AECC_DISP_REP_SVFIGURE_PROFILE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSvFigureProfile aec;
} Dwg_Object_AECC_DISP_REP_SVFIGURE_PROFILE;

/* AeccDbViewSvFigureSection */
typedef struct _dwg_object_AECC_DISP_REP_SVFIGURE_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSvFigureSection aec;
} Dwg_Object_AECC_DISP_REP_SVFIGURE_SECTION;

/* AeccDbViewSvFigureSegmentLabel */
typedef struct _dwg_object_AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSvFigureSegmentLabel aec;
} Dwg_Object_AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL;

/* AeccDbViewSvNetwork */
typedef struct _dwg_object_AECC_DISP_REP_SVNETWORK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewSvNetwork aec;
} Dwg_Object_AECC_DISP_REP_SVNETWORK;

/* AeccDbViewTangentIntersectionTable */
typedef struct _dwg_object_AECC_DISP_REP_TANGENT_INTERSECTION_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewTangentIntersectionTable aec;
} Dwg_Object_AECC_DISP_REP_TANGENT_INTERSECTION_TABLE;

/* AeccDbDispRepSurfaceTin */
typedef struct _dwg_object_AECC_DISP_REP_TIN_SURFACE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSurfaceTin aec;
} Dwg_Object_AECC_DISP_REP_TIN_SURFACE;

/* AeccDbDispRepSurfaceTinCSV */
typedef struct _dwg_object_AECC_DISP_REP_TIN_SURFACE_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepSurfaceTinCSV aec;
} Dwg_Object_AECC_DISP_REP_TIN_SURFACE_CSV;

/* AeccDbViewVAlignmentCrestCurveLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVAlignmentCrestCurveLabeling aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP;

/* AeccDbDispRepVAlignmentCSV */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_CSV
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepVAlignmentCSV aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_CSV;

/* AeccDbViewVAlignmentHAGeomPointLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVAlignmentHAGeomPointLabeling aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP;

/* AeccDbViewVAlignmentLineLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVAlignmentLineLabeling aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP;

/* AeccDbViewVAlignmentMinorStationLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVAlignmentMinorStationLabeling aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP;

/* AeccDbViewVAlignmentPVILabeling */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVAlignmentPVILabeling aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP;

/* AeccDbViewVAlignmentSagCurveLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVAlignmentSagCurveLabeling aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP;

/* AeccDbViewVAlignmentStationLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVAlignmentStationLabeling aec;
} Dwg_Object_AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP;

/* AeccDbViewVerticalGeometryBandLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewVerticalGeometryBandLabeling aec;
} Dwg_Object_AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP;

/* AeccDbViewViewFrameLabeling */
typedef struct _dwg_object_AECC_DISP_REP_VIEWFRAME_LABELING
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewViewFrameLabeling aec;
} Dwg_Object_AECC_DISP_REP_VIEWFRAME_LABELING;

/* AeccDbDispRepViewFrame */
typedef struct _dwg_object_AECC_DISP_REP_VIEW_FRAME
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbDispRepViewFrame aec;
} Dwg_Object_AECC_DISP_REP_VIEW_FRAME;

/* AeccDbDistanceBandLabeling */
typedef struct _dwg_entity_AECC_DISTANCE_BAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbDistanceBandLabeling aec;
} Dwg_Entity_AECC_DISTANCE_BAND_LABELGROUP;

/* AeccDbEntity */
typedef struct _dwg_entity_AECC_ENTITY
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbEntity aec;
} Dwg_Entity_AECC_ENTITY;

/* AeccDbVAlignFreeCircleInfos */
typedef struct _dwg_object_AECC_ENTITYCIRCLEINFOS
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignFreeCircleInfos aec;
} Dwg_Object_AECC_ENTITYCIRCLEINFOS;

/* AeccDbVAlignFreeParabolaPassPtInfos */
typedef struct _dwg_object_AECC_ENTITYEXTENDPARAM
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignFreeParabolaPassPtInfos aec;
} Dwg_Object_AECC_ENTITYEXTENDPARAM;

/* AeccDbExternalDataReference */
typedef struct _dwg_object_AECC_EXTERNAL_REFERENCE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbExternalDataReference aec;
} Dwg_Object_AECC_EXTERNAL_REFERENCE;

/* AeccDbExternalDataReferencesNode */
typedef struct _dwg_object_AECC_EXTERNAL_REFERENCE_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbExternalDataReferencesNode aec;
} Dwg_Object_AECC_EXTERNAL_REFERENCE_NODE;

/* AeccSurfaceOpExtrapolateObject */
typedef struct _dwg_object_AECC_EXTRAPOLATE_SURFACE_OP_OBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AECCSurfaceOpExtrapolateObject aec;
} Dwg_Object_AECC_EXTRAPOLATE_SURFACE_OP_OBJECT;

/* AeccDbVAlignFreeCurveConstraintLockInfos */
typedef struct _dwg_object_AECC_FCCL_INFOS
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignFreeCurveConstraintLockInfos aec;
} Dwg_Object_AECC_FCCL_INFOS;

/* AeccDbFeature */
typedef struct _dwg_entity_AECC_FEATURE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFeature aec;
} Dwg_Entity_AECC_FEATURE;

/* AeccDbFeatureLineStyle */
typedef struct _dwg_object_AECC_FEATURELINE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbFeatureLineStyle aec;
} Dwg_Object_AECC_FEATURELINE_STYLE;

/* AeccDbFeatureLabel */
typedef struct _dwg_entity_AECC_FEATURE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFeatureLabel aec;
} Dwg_Entity_AECC_FEATURE_LABEL;

/* AeccDbFeatureLine */
typedef struct _dwg_entity_AECC_FEATURE_LINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFeatureLine aec;
} Dwg_Entity_AECC_FEATURE_LINE;

/* AeccDbFeatureStyle */
typedef struct _dwg_object_AECC_FEATURE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbFeatureStyle aec;
} Dwg_Object_AECC_FEATURE_STYLE;

/* AeccDbFitting */
typedef struct _dwg_entity_AECC_FITTING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFitting aec;
} Dwg_Entity_AECC_FITTING;

/* AeccDbFittingLabel */
typedef struct _dwg_entity_AECC_FITTING_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFittingLabel aec;
} Dwg_Entity_AECC_FITTING_LABEL;

/* AeccDbFittingProfileLabel */
typedef struct _dwg_entity_AECC_FITTING_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFittingProfileLabel aec;
} Dwg_Entity_AECC_FITTING_PROFILE_LABEL;

/* AeccDbFittingStyle */
typedef struct _dwg_object_AECC_FITTING_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbFittingStyle aec;
} Dwg_Object_AECC_FITTING_STYLE;

/* AeccDbFlowSegmentLabel */
typedef struct _dwg_entity_AECC_FLOWPATH_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFlowSegmentLabel aec;
} Dwg_Entity_AECC_FLOWPATH_LABEL;

/* AeccDbFormatManagerObject */
typedef struct _dwg_object_AECC_FORMAT_MANAGER_OBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbFormatManagerObject aec;
} Dwg_Object_AECC_FORMAT_MANAGER_OBJECT;

/* AeccDbNoteLabel */
typedef struct _dwg_entity_AECC_GENERAL_NOTE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbNoteLabel aec;
} Dwg_Entity_AECC_GENERAL_NOTE_LABEL;

/* AeccDbGeneralLabel */
typedef struct _dwg_entity_AECC_GENERAL_SEGMENT_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGeneralLabel aec;
} Dwg_Entity_AECC_GENERAL_SEGMENT_LABEL;

/* AeccDbGeo */
typedef struct _dwg_entity_AECC_GEO
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGeo aec;
} Dwg_Entity_AECC_GEO;

/* AeccDbGeo_aec */
typedef struct _dwg_entity_AECC_GEO_AEC
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGeo_aec aec;
} Dwg_Entity_AECC_GEO_AEC;

/* AeccDbGrading */
typedef struct _dwg_entity_AECC_GRADING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGrading aec;
} Dwg_Entity_AECC_GRADING;

/* AeccDbGradingCriteria */
typedef struct _dwg_object_AECC_GRADING_CRITERIA
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGradingCriteria aec;
} Dwg_Object_AECC_GRADING_CRITERIA;

/* AeccDbGradingCriteriaSet */
typedef struct _dwg_object_AECC_GRADING_CRITERIA_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGradingCriteriaSet aec;
} Dwg_Object_AECC_GRADING_CRITERIA_SET;

/* AeccDbGradingGroup */
typedef struct _dwg_object_AECC_GRADING_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGradingGroup aec;
} Dwg_Object_AECC_GRADING_GROUP;

/* AeccDbGradingStyle */
typedef struct _dwg_object_AECC_GRADING_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGradingStyle aec;
} Dwg_Object_AECC_GRADING_STYLE;

/* AeccDbGraph */
typedef struct _dwg_entity_AECC_GRAPH
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGraph aec;
} Dwg_Entity_AECC_GRAPH;

/* AeccDbGraphProfileNetworkPart */
typedef struct _dwg_entity_AECC_GRAPH_PROFILE_NETWORK_PART
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGraphProfileNetworkPart aec;
} Dwg_Entity_AECC_GRAPH_PROFILE_NETWORK_PART;

/* AeccDbGraphProfilePressurePart */
typedef struct _dwg_entity_AECC_GRAPH_PROFILE_PRESSURE_PART
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGraphProfilePressurePart aec;
} Dwg_Entity_AECC_GRAPH_PROFILE_PRESSURE_PART;

/* AeccDbGraphCrossSection */
typedef struct _dwg_entity_AECC_GRAPH_SECTION_VIEW
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGraphCrossSection aec;
} Dwg_Entity_AECC_GRAPH_SECTION_VIEW;

/* AeccDbGraphStyle */
typedef struct _dwg_object_AECC_GRAPH_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyle aec;
} Dwg_Object_AECC_GRAPH_STYLE;

/* AeccDbSurfaceGrid */
typedef struct _dwg_entity_AECC_GRID_SURFACE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSurfaceGrid aec;
} Dwg_Entity_AECC_GRID_SURFACE;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_HORIZONTALGEOMETRYBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbHorizontalGeometryBandLabeling aec;
} Dwg_Entity_AECC_HORIZONTALGEOMETRYBAND_LABELGROUP;

/* AeccDbImportStormSewerDefaults */
typedef struct _dwg_object_AECC_IMPORT_STORM_SEWER_DEFAULTS
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbImportStormSewerDefaults aec;
} Dwg_Object_AECC_IMPORT_STORM_SEWER_DEFAULTS;

/* AeccDbInterference */
typedef struct _dwg_entity_AECC_INTERFERENCE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbInterference aec;
} Dwg_Entity_AECC_INTERFERENCE;

/* AeccDbInterferenceCheck */
typedef struct _dwg_entity_AECC_INTERFERENCE_CHECK
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbInterferenceCheck aec;
} Dwg_Entity_AECC_INTERFERENCE_CHECK;

/* AeccDbInterferenceStyle */
typedef struct _dwg_object_AECC_INTERFERENCE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbInterferenceStyle aec;
} Dwg_Object_AECC_INTERFERENCE_STYLE;

/* AeccDbInternalPointsAPI */
typedef struct _dwg_object_AECC_INTERNAL_POINTS_API
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbInternalPointsAPI aec;
} Dwg_Object_AECC_INTERNAL_POINTS_API;

/* AeccDbIntersection */
typedef struct _dwg_entity_AECC_INTERSECTION
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbIntersection aec;
} Dwg_Entity_AECC_INTERSECTION;

/* AeccDbIntersectionBase */
typedef struct _dwg_entity_AECC_INTERSECTION_BASE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbIntersectionBase aec;
} Dwg_Entity_AECC_INTERSECTION_BASE;

/* AeccDbIntersectionLocationLabel */
typedef struct _dwg_entity_AECC_INTERSECTION_LOCATION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbIntersectionLocationLabel aec;
} Dwg_Entity_AECC_INTERSECTION_LOCATION_LABEL;

/* AeccDbIntersectionBaseStyle */
typedef struct _dwg_object_AECC_INTERSECTION_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbIntersectionBaseStyle aec;
} Dwg_Object_AECC_INTERSECTION_STYLE;

/* AeccDbLabel */
typedef struct _dwg_entity_AECC_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbLabel aec;
} Dwg_Entity_AECC_LABEL;

/* AeccDbLabeling */
typedef struct _dwg_entity_AECC_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbLabeling aec;
} Dwg_Entity_AECC_LABELING;

/* AeccDbLabelStyleBlock */
typedef struct _dwg_object_AECC_LABEL_BLOCK_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleBlock aec;
} Dwg_Object_AECC_LABEL_BLOCK_STYLE;

/* AeccDbLabelStyleCollector */
typedef struct _dwg_object_AECC_LABEL_COLLECTOR_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleCollector aec;
} Dwg_Object_AECC_LABEL_COLLECTOR_STYLE;

/* AeccDbLabelNode */
typedef struct _dwg_object_AECC_LABEL_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelNode aec;
} Dwg_Object_AECC_LABEL_NODE;

/* AeccDbLabelStyleRadialLine */
typedef struct _dwg_object_AECC_LABEL_RADIAL_LINE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleRadialLine aec;
} Dwg_Object_AECC_LABEL_RADIAL_LINE_STYLE;

/* AeccDbLabelStyle */
typedef struct _dwg_object_AECC_LABEL_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyle aec;
} Dwg_Object_AECC_LABEL_STYLE;

/* AeccDbLabelStyleTextIteratorCurveOrSpiral */
typedef struct _dwg_object_AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleTextIteratorCurveOrSpiral aec;
} Dwg_Object_AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE;

/* AeccDbLabelStyleTextIterator */
typedef struct _dwg_object_AECC_LABEL_TEXT_ITERATOR_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleTextIterator aec;
} Dwg_Object_AECC_LABEL_TEXT_ITERATOR_STYLE;

/* AeccDbLabelStyleTextPropFieldObject */
typedef struct _dwg_object_AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleTextPropFieldObject aec;
} Dwg_Object_AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE;

/* AeccDbLabelStyleText */
typedef struct _dwg_object_AECC_LABEL_TEXT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleText aec;
} Dwg_Object_AECC_LABEL_TEXT_STYLE;

/* AeccDbLabelStyleTick */
typedef struct _dwg_object_AECC_LABEL_TICK_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleTick aec;
} Dwg_Object_AECC_LABEL_TICK_STYLE;

/* AeccDbLabelStyleVectorArrow */
typedef struct _dwg_object_AECC_LABEL_VECTOR_ARROW_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLabelStyleVectorArrow aec;
} Dwg_Object_AECC_LABEL_VECTOR_ARROW_STYLE;

/* AeccDbLegendScheduleTable */
typedef struct _dwg_entity_AECC_LEGEND_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbLegendScheduleTable aec;
} Dwg_Entity_AECC_LEGEND_TABLE;

/* AeccDbLegendScheduleTableStyle */
typedef struct _dwg_object_AECC_LEGEND_TABLE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLegendScheduleTableStyle aec;
} Dwg_Object_AECC_LEGEND_TABLE_STYLE;

/* AeccDbLotLineScheduleTable */
typedef struct _dwg_entity_AECC_LINE_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbLotLineScheduleTable aec;
} Dwg_Entity_AECC_LINE_TABLE;

/* AeccDbLocalCoordSys */
typedef struct _dwg_object_AECC_LOCAL_COORDINATE_SYSTEM
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbLocalCoordSys aec;
} Dwg_Object_AECC_LOCAL_COORDINATE_SYSTEM;

/* AeccDbMapcheck */
typedef struct _dwg_object_AECC_MAPCHECK
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbMapcheck aec;
} Dwg_Object_AECC_MAPCHECK;

/* AeccDbMarkerStyle */
typedef struct _dwg_object_AECC_MARKER_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbMarkerStyle aec;
} Dwg_Object_AECC_MARKER_STYLE;

/* AeccDbMassHaulLine */
typedef struct _dwg_entity_AECC_MASSHAULLINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbMassHaulLine aec;
} Dwg_Entity_AECC_MASSHAULLINE;

/* AeccDbMassHaulLineStyle */
typedef struct _dwg_object_AECC_MASS_HAUL_LINE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbMassHaulLineStyle aec;
} Dwg_Object_AECC_MASS_HAUL_LINE_STYLE;

/* AeccDbGraphMassHaulView */
typedef struct _dwg_entity_AECC_MASS_HAUL_VIEW
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGraphMassHaulView aec;
} Dwg_Entity_AECC_MASS_HAUL_VIEW;

/* AeccDbGraphStyleMassHaulView */
typedef struct _dwg_object_AECC_MASS_HAUL_VIEW_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleMassHaulView aec;
} Dwg_Object_AECC_MASS_HAUL_VIEW_STYLE;

/* AeccDbMatchLine */
typedef struct _dwg_entity_AECC_MATCHLINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbMatchLine aec;
} Dwg_Entity_AECC_MATCHLINE;

/* AeccDbMatchLineLabeling */
typedef struct _dwg_entity_AECC_MATCHLINE_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbMatchLineLabeling aec;
} Dwg_Entity_AECC_MATCHLINE_LABEL_GROUP;

/* AeccDbMatchLineStyle */
typedef struct _dwg_object_AECC_MATCHLINE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbMatchLineStyle aec;
} Dwg_Object_AECC_MATCHLINE_STYLE;

/* AeccDbMaterialStyle */
typedef struct _dwg_object_AECC_MATERIAL_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbMaterialStyle aec;
} Dwg_Object_AECC_MATERIAL_STYLE;

/* AeccDbNameTemplatesNode */
typedef struct _dwg_object_AECC_NAME_TEMPLATES_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbNameTemplatesNode aec;
} Dwg_Object_AECC_NAME_TEMPLATES_NODE;

/* AeccDbNameTemplatesRoot */
typedef struct _dwg_object_AECC_NAME_TEMPLATES_ROOT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbNameTemplatesRoot aec;
} Dwg_Object_AECC_NAME_TEMPLATES_ROOT;

/* AeccDbNetwork */
typedef struct _dwg_entity_AECC_NETWORK
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbNetwork aec;
} Dwg_Entity_AECC_NETWORK;

/* AeccDbNetworkBase */
typedef struct _dwg_entity_AECC_NETWORK_BASE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbNetworkBase aec;
} Dwg_Entity_AECC_NETWORK_BASE;

/* AeccDbNetworkPart */
typedef struct _dwg_entity_AECC_NETWORK_PART
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbNetworkPart aec;
} Dwg_Entity_AECC_NETWORK_PART;

/* AeccDbNetworkCatalogDef */
typedef struct _dwg_object_AECC_NETWORK_PART_CATALOG_DEF_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbNetworkCatalogDef aec;
} Dwg_Object_AECC_NETWORK_PART_CATALOG_DEF_NODE;

/* AeccDbNetworkPartConnector */
typedef struct _dwg_entity_AECC_NETWORK_PART_CONNECTOR
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbNetworkPartConnector aec;
} Dwg_Entity_AECC_NETWORK_PART_CONNECTOR;

/* AeccDbNetworkPartDef */
typedef struct _dwg_object_AECC_NETWORK_PART_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbNetworkPartDef aec;
} Dwg_Object_AECC_NETWORK_PART_DEF;

/* AeccDbPartFamilyItem */
typedef struct _dwg_object_AECC_NETWORK_PART_FAMILY_ITEM
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPartFamilyItem aec;
} Dwg_Object_AECC_NETWORK_PART_FAMILY_ITEM;

/* AeccDbPartList */
typedef struct _dwg_object_AECC_NETWORK_PART_LIST
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPartList aec;
} Dwg_Object_AECC_NETWORK_PART_LIST;

/* AeccDbNetworkPartRules */
typedef struct _dwg_object_AECC_NETWORK_PART_RULES
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbNetworkPartRules aec;
} Dwg_Object_AECC_NETWORK_PART_RULES;

/* AeccDbNetworkPipeRunsDataObject */
typedef struct _dwg_object_AECC_NETWORK_PIPE_RUNS
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbNetworkPipeRunsDataObject aec;
} Dwg_Object_AECC_NETWORK_PIPE_RUNS;

/* AeccDbNetworkRule */
typedef struct _dwg_object_AECC_NETWORK_RULE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbNetworkRule aec;
} Dwg_Object_AECC_NETWORK_RULE;

/* AeccDbTrueSectionPipeNetwork */
typedef struct _dwg_object_AECC_NETWORK_TRUESECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbTrueSectionPipeNetwork aec;
} Dwg_Object_AECC_NETWORK_TRUESECTION;

/* AeccDbVAlignNotificationInfos */
typedef struct _dwg_object_AECC_NOTIFICATIONINFOS
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignNotificationInfos aec;
} Dwg_Object_AECC_NOTIFICATIONINFOS;

/* AeccDbObject */
typedef struct _dwg_object_AECC_OBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbObject aec;
} Dwg_Object_AECC_OBJECT;

/* AeccDbOffsetElevLabel */
typedef struct _dwg_entity_AECC_OFFSET_ELEVATION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbOffsetElevLabel aec;
} Dwg_Entity_AECC_OFFSET_ELEVATION_LABEL;

/* AeccDbFace */
typedef struct _dwg_entity_AECC_PARCEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFace aec;
} Dwg_Entity_AECC_PARCEL;

/* AeccDbParcelFaceLabel */
typedef struct _dwg_entity_AECC_PARCEL_FACE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbParcelFaceLabel aec;
} Dwg_Entity_AECC_PARCEL_FACE_LABEL;

/* AeccDbParcelNode */
typedef struct _dwg_object_AECC_PARCEL_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbParcelNode aec;
} Dwg_Object_AECC_PARCEL_NODE;

/* AeccDbLotLine */
typedef struct _dwg_entity_AECC_PARCEL_SEGMENT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbLotLine aec;
} Dwg_Entity_AECC_PARCEL_SEGMENT;

/* AeccDbParcelSegmentLabel */
typedef struct _dwg_entity_AECC_PARCEL_SEGMENT_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbParcelSegmentLabel aec;
} Dwg_Entity_AECC_PARCEL_SEGMENT_LABEL;

/* AeccDbParcelSegmentTable */
typedef struct _dwg_entity_AECC_PARCEL_SEGMENT_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbParcelSegmentTable aec;
} Dwg_Entity_AECC_PARCEL_SEGMENT_TABLE;

/* AeccDbParcelStyle */
typedef struct _dwg_object_AECC_PARCEL_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbParcelStyle aec;
} Dwg_Object_AECC_PARCEL_STYLE;

/* AeccDbFaceScheduleTable */
typedef struct _dwg_entity_AECC_PARCEL_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbFaceScheduleTable aec;
} Dwg_Entity_AECC_PARCEL_TABLE;

/* AeccDbPartProfileLabel */
typedef struct _dwg_entity_AECC_PART_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPartProfileLabel aec;
} Dwg_Entity_AECC_PART_PROFILE_LABEL;

/* AeccDbPartPropertyMappings */
typedef struct _dwg_object_AECC_PART_PROPERTY_MAPPINGS
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPartPropertyMappings aec;
} Dwg_Object_AECC_PART_PROPERTY_MAPPINGS;

/* AeccDbPartSectionLabel */
typedef struct _dwg_entity_AECC_PART_SECTION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPartSectionLabel aec;
} Dwg_Entity_AECC_PART_SECTION_LABEL;

/* AeccDbPartSizeFilter */
typedef struct _dwg_object_AECC_PART_SIZE_FILTER
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPartSizeFilter aec;
} Dwg_Object_AECC_PART_SIZE_FILTER;

/* AeccDbPipe */
typedef struct _dwg_entity_AECC_PIPE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPipe aec;
} Dwg_Entity_AECC_PIPE;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_PIPENETWORKBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPipeNetworkBandLabeling aec;
} Dwg_Entity_AECC_PIPENETWORKBAND_LABELGROUP;

/* AeccDbPipeLabel */
typedef struct _dwg_entity_AECC_PIPE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPipeLabel aec;
} Dwg_Entity_AECC_PIPE_LABEL;

/* AeccDbPipeProfileLabel */
typedef struct _dwg_entity_AECC_PIPE_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPipeProfileLabel aec;
} Dwg_Entity_AECC_PIPE_PROFILE_LABEL;

/* AeccDbPipeRules */
typedef struct _dwg_object_AECC_PIPE_RULES
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPipeRules aec;
} Dwg_Object_AECC_PIPE_RULES;

/* AeccDbPipeSectionLabel */
typedef struct _dwg_entity_AECC_PIPE_SECTION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPipeSectionLabel aec;
} Dwg_Entity_AECC_PIPE_SECTION_LABEL;

/* AeccDbPipeAndStructureTable */
typedef struct _dwg_entity_AECC_PIPE_STRUCTURE_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPipeAndStructureTable aec;
} Dwg_Entity_AECC_PIPE_STRUCTURE_TABLE;

/* AeccDbPipeStyle */
typedef struct _dwg_object_AECC_PIPE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPipeStyle aec;
} Dwg_Object_AECC_PIPE_STYLE;

/* AeccDbPipeStyleBase */
typedef struct _dwg_object_AECC_PIPE_STYLE_BASE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPipeStyleBase aec;
} Dwg_Object_AECC_PIPE_STYLE_BASE;

/* AeccDbPipeStyleExtension */
typedef struct _dwg_object_AECC_PIPE_STYLE_EXTENSION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPipeStyleExtension aec;
} Dwg_Object_AECC_PIPE_STYLE_EXTENSION;

/* AeccDbViewFrameGroup */
typedef struct _dwg_entity_AECC_PLANPROD
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbViewFrameGroup aec;
} Dwg_Entity_AECC_PLANPROD;

/* AeccDbPointCloudData */
typedef struct _dwg_object_AECC_POINTCLOUD_DATA
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointCloudData aec;
} Dwg_Object_AECC_POINTCLOUD_DATA;

/* AeccDbPointCloudDataImpl */
typedef struct _dwg_object_AECC_POINTCLOUD_DATA_IMPL
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointCloudDataImpl aec;
} Dwg_Object_AECC_POINTCLOUD_DATA_IMPL;

/* AeccDbPointCloudStyle */
typedef struct _dwg_object_AECC_POINTCLOUD_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointCloudStyle aec;
} Dwg_Object_AECC_POINTCLOUD_STYLE;

/* AeccDbPointDescKey2 */
typedef struct _dwg_object_AECC_POINT_DESCRIPTION_KEY2
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointDescKey2 aec;
} Dwg_Object_AECC_POINT_DESCRIPTION_KEY2;

/* AeccDbPointDescKeySet */
typedef struct _dwg_object_AECC_POINT_DESCRIPTION_KEY_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointDescKeySet aec;
} Dwg_Object_AECC_POINT_DESCRIPTION_KEY_SET;

/* AeccDbPointDescKeySetsNode */
typedef struct _dwg_object_AECC_POINT_DESCRIPTION_KEY_SET_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointDescKeySetsNode aec;
} Dwg_Object_AECC_POINT_DESCRIPTION_KEY_SET_NODE;

/* AeccDbPointGroup */
typedef struct _dwg_entity_AECC_POINT_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPointGroup aec;
} Dwg_Entity_AECC_POINT_GROUP;

/* AeccDbPointGroupsNode */
typedef struct _dwg_object_AECC_POINT_GROUP_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointGroupsNode aec;
} Dwg_Object_AECC_POINT_GROUP_NODE;

/* AeccDbPointsNode */
typedef struct _dwg_object_AECC_POINT_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointsNode aec;
} Dwg_Object_AECC_POINT_NODE;

/* AeccDbPG */
typedef struct _dwg_object_AECC_POINT_PG
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPG aec;
} Dwg_Object_AECC_POINT_PG;

/* AeccDbPointStyle */
typedef struct _dwg_object_AECC_POINT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPointStyle aec;
} Dwg_Object_AECC_POINT_STYLE;

/* AeccDbPointScheduleTable */
typedef struct _dwg_entity_AECC_POINT_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPointScheduleTable aec;
} Dwg_Entity_AECC_POINT_TABLE;

/* AeccDbPressureNetworkBandLabeling */
typedef struct _dwg_entity_AECC_PPRESSURENETWORKBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressureNetworkBandLabeling aec;
} Dwg_Entity_AECC_PPRESSURENETWORKBAND_LABELGROUP;

/* AeccDbPressurePartLabel */
typedef struct _dwg_entity_AECC_PRESSUREPART_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePartLabel aec;
} Dwg_Entity_AECC_PRESSUREPART_LABEL;

/* AeccDbPressurePipe */
typedef struct _dwg_entity_AECC_PRESSUREPIPE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePipe aec;
} Dwg_Entity_AECC_PRESSUREPIPE;

/* AeccDbPressurePipeNetwork */
typedef struct _dwg_entity_AECC_PRESSUREPIPES_NETWORK
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePipeNetwork aec;
} Dwg_Entity_AECC_PRESSUREPIPES_NETWORK;

/* AeccDbPressurePipeLabel */
typedef struct _dwg_entity_AECC_PRESSUREPIPE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePipeLabel aec;
} Dwg_Entity_AECC_PRESSUREPIPE_LABEL;

/* AeccDbPressurePart */
typedef struct _dwg_entity_AECC_PRESSURE_PART
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePart aec;
} Dwg_Entity_AECC_PRESSURE_PART;

/* AeccDbPressurePartList */
typedef struct _dwg_object_AECC_PRESSURE_PART_LIST
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPressurePartList aec;
} Dwg_Object_AECC_PRESSURE_PART_LIST;

/* AeccDbPressurePartSectionLabel */
typedef struct _dwg_entity_AECC_PRESSURE_PART_SECTION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePartSectionLabel aec;
} Dwg_Entity_AECC_PRESSURE_PART_SECTION_LABEL;

/* AeccDbPressurePartTable */
typedef struct _dwg_entity_AECC_PRESSURE_PART_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePartTable aec;
} Dwg_Entity_AECC_PRESSURE_PART_TABLE;

/* AeccDbPressurePipeProfileLabel */
typedef struct _dwg_entity_AECC_PRESSURE_PIPE_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePipeProfileLabel aec;
} Dwg_Entity_AECC_PRESSURE_PIPE_PROFILE_LABEL;

/* AeccDbPressurePipeSectionLabel */
typedef struct _dwg_entity_AECC_PRESSURE_PIPE_SECTION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPressurePipeSectionLabel aec;
} Dwg_Entity_AECC_PRESSURE_PIPE_SECTION_LABEL;

/* AeccDbPressurePipeStyle */
typedef struct _dwg_object_AECC_PRESSURE_PIPE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbPressurePipeStyle aec;
} Dwg_Object_AECC_PRESSURE_PIPE_STYLE;

/* AeccDbVAlignment */
typedef struct _dwg_entity_AECC_PROFILE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignment aec;
} Dwg_Entity_AECC_PROFILE;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_PROFILEBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbProfileBandLabeling aec;
} Dwg_Entity_AECC_PROFILEBAND_LABELGROUP;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_PROFILEDATABAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbProfileDataBandLabeling aec;
} Dwg_Entity_AECC_PROFILEDATABAND_LABELGROUP;

/* AeccDbProfileProjectionLabel */
typedef struct _dwg_entity_AECC_PROFILEPROJECTION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbProfileProjectionLabel aec;
} Dwg_Entity_AECC_PROFILEPROJECTION_LABEL;

/* AeccDbProfileSectionEntityStyle */
typedef struct _dwg_object_AECC_PROFILESECTIONENTITY_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbProfileSectionEntityStyle aec;
} Dwg_Object_AECC_PROFILESECTIONENTITY_STYLE;

/* AeccDbProfileCrossing */
typedef struct _dwg_entity_AECC_PROFILE_CROSSING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbProfileCrossing aec;
} Dwg_Entity_AECC_PROFILE_CROSSING;

/* AeccDbProfileCrossingLabel */
typedef struct _dwg_entity_AECC_PROFILE_CROSSING_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbProfileCrossingLabel aec;
} Dwg_Entity_AECC_PROFILE_CROSSING_LABEL;

/* AeccDbVAlignmentDesignCheckSet */
typedef struct _dwg_object_AECC_PROFILE_DESIGN_CHECK_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignmentDesignCheckSet aec;
} Dwg_Object_AECC_PROFILE_DESIGN_CHECK_SET;

/* AeccDbVAlignStnLabelsDlgTemplate */
typedef struct _dwg_object_AECC_PROFILE_LABEL_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignStnLabelsDlgTemplate aec;
} Dwg_Object_AECC_PROFILE_LABEL_SET;

/* AeccDbProfileProjection */
typedef struct _dwg_entity_AECC_PROFILE_PROJECTION
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbProfileProjection aec;
} Dwg_Entity_AECC_PROFILE_PROJECTION;

/* AeccDbVAlignmentStyle */
typedef struct _dwg_object_AECC_PROFILE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignmentStyle aec;
} Dwg_Object_AECC_PROFILE_STYLE;

/* AeccDbGraphProfile */
typedef struct _dwg_entity_AECC_PROFILE_VIEW
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbGraphProfile aec;
} Dwg_Entity_AECC_PROFILE_VIEW;

/* AeccDbGraphStyleProfileBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleProfileBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_BAND_STYLE;

/* AeccDbGraphProfileBandStyleSet */
typedef struct _dwg_object_AECC_PROFILE_VIEW_BAND_STYLE_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphProfileBandStyleSet aec;
} Dwg_Object_AECC_PROFILE_VIEW_BAND_STYLE_SET;

/* AeccDbGraphStyleCantBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_CANT_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleCantBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_CANT_BAND_STYLE;

/* AeccDbGraphStyleCogoBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_COGO_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleCogoBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_COGO_BAND_STYLE;

/* AeccDbGraphStyleProfileDataBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_DATA_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleProfileDataBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_DATA_BAND_STYLE;

/* AeccDbProfileViewDepthLabel */
typedef struct _dwg_entity_AECC_PROFILE_VIEW_DEPTH_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbProfileViewDepthLabel aec;
} Dwg_Entity_AECC_PROFILE_VIEW_DEPTH_LABEL;

/* AeccDbGraphStyleTwoAlignsDistanceBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleTwoAlignsDistanceBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE;

/* AeccDbGraphStyleHorGeometryBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleHorGeometryBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE;

/* AeccDbGraphProfileStylePipeNetworkBand */
typedef struct _dwg_object_AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphProfileStylePipeNetworkBand aec;
} Dwg_Object_AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE;

/* AeccDbGraphProfileStylePressureNetworkBand */
typedef struct _dwg_object_AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphProfileStylePressureNetworkBand aec;
} Dwg_Object_AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE;

/* AeccDbGraphStyleRoadDesignBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleRoadDesignBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE;

/* AeccDbGraphStyleSectionalDataBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleSectionalDataBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE;

/* AeccDbGraphStyleSpeedBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_SPEED_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleSpeedBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_SPEED_BAND_STYLE;

/* AeccDbGraphStyleProfile */
typedef struct _dwg_object_AECC_PROFILE_VIEW_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleProfile aec;
} Dwg_Object_AECC_PROFILE_VIEW_STYLE;

/* AeccDbGraphStyleSuperElevationBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleSuperElevationBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE;

/* AeccDbGraphStyleVertGeometryBands */
typedef struct _dwg_object_AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleVertGeometryBands aec;
} Dwg_Object_AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE;

/* AeccDbQuantityTakeoffAggregateTable */
typedef struct _dwg_entity_AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbQuantityTakeoffAggregateTable aec;
} Dwg_Entity_AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE;

/* AeccDbQuantityTakeoffCriteria */
typedef struct _dwg_object_AECC_QUANTITY_TAKEOFF_CRITERIA
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbQuantityTakeoffCriteria aec;
} Dwg_Object_AECC_QUANTITY_TAKEOFF_CRITERIA;

/* AeccDbMaterialSection */
typedef struct _dwg_entity_AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbMaterialSection aec;
} Dwg_Entity_AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION;

/* AeccDbQueryStatement */
typedef struct _dwg_object_AECC_QUERY_STATEMENT
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbQueryStatement aec;
} Dwg_Object_AECC_QUERY_STATEMENT;

/* AeccDbReferencedItemHost */
typedef struct _dwg_object_AECC_REFERENCED_ITEM_HOST
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbReferencedItemHost aec;
} Dwg_Object_AECC_REFERENCED_ITEM_HOST;

/* AeccDbReferencedStyleCache */
typedef struct _dwg_object_AECC_REFERENCED_STYLE_CACHE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbReferencedStyleCache aec;
} Dwg_Object_AECC_REFERENCED_STYLE_CACHE;

/* AeccDbReferencedStyleInfoHost */
typedef struct _dwg_object_AECC_REFERENCED_STYLE_INFO_HOST
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbReferencedStyleInfoHost aec;
} Dwg_Object_AECC_REFERENCED_STYLE_INFO_HOST;

/* AeccDbReferencedStyleInfoIndex */
typedef struct _dwg_object_AECC_REFERENCED_STYLE_INFO_INDEX
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbReferencedStyleInfoIndex aec;
} Dwg_Object_AECC_REFERENCED_STYLE_INFO_INDEX;

/* AeccDbReferencedTemplateHost */
typedef struct _dwg_object_AECC_REFERENCED_TEMPLATE_HOST
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbReferencedTemplateHost aec;
} Dwg_Object_AECC_REFERENCED_TEMPLATE_HOST;

/* AeccDbReferencedTemplateRecordList */
typedef struct _dwg_object_AECC_REFERENCED_TEMPLATE_RECORD_LIST
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbReferencedTemplateRecordList aec;
} Dwg_Object_AECC_REFERENCED_TEMPLATE_RECORD_LIST;

/* AeccDbRegionPersistentReactor */
typedef struct _dwg_object_AECC_REGION_PERSISTENT_REACTOR
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbRegionPersistentReactor aec;
} Dwg_Object_AECC_REGION_PERSISTENT_REACTOR;

/* AeccDbRoadwayLinkStyle */
typedef struct _dwg_object_AECC_ROADWAYLINK_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbRoadwayLinkStyle aec;
} Dwg_Object_AECC_ROADWAYLINK_STYLE;

/* AeccDbRoadwayMarkerStyle */
typedef struct _dwg_object_AECC_ROADWAYMARKER_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbRoadwayMarkerStyle aec;
} Dwg_Object_AECC_ROADWAYMARKER_STYLE;

/* AeccDbRoadwayShapeStyle */
typedef struct _dwg_object_AECC_ROADWAYSHAPE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbRoadwayShapeStyle aec;
} Dwg_Object_AECC_ROADWAYSHAPE_STYLE;

/* AeccDbRoadwayState */
typedef struct _dwg_entity_AECC_ROADWAYSTATE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbRoadwayState aec;
} Dwg_Entity_AECC_ROADWAYSTATE;

/* AeccDbRoadwayStyleSet */
typedef struct _dwg_object_AECC_ROADWAY_STYLE_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbRoadwayStyleSet aec;
} Dwg_Object_AECC_ROADWAY_STYLE_SET;

/* AeccDbRootSettingsNode */
typedef struct _dwg_object_AECC_ROOT_SETTINGS_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbRootSettingsNode aec;
} Dwg_Object_AECC_ROOT_SETTINGS_NODE;

/* AeccDbRuntimeState */
typedef struct _dwg_entity_AECC_RUNTIMESTATE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbRuntimeState aec;
} Dwg_Entity_AECC_RUNTIMESTATE;

/* AeccDbSampleLineLabeling */
typedef struct _dwg_entity_AECC_SAMPLELINE_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSampleLineLabeling aec;
} Dwg_Entity_AECC_SAMPLELINE_LABELING;

/* AeccDbSampleLine */
typedef struct _dwg_entity_AECC_SAMPLE_LINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSampleLine aec;
} Dwg_Entity_AECC_SAMPLE_LINE;

/* AeccDbSampleLineGroup */
typedef struct _dwg_entity_AECC_SAMPLE_LINE_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSampleLineGroup aec;
} Dwg_Entity_AECC_SAMPLE_LINE_GROUP;

/* AeccDbSampleLineGroupStyle */
typedef struct _dwg_object_AECC_SAMPLE_LINE_GROUP_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSampleLineGroupStyle aec;
} Dwg_Object_AECC_SAMPLE_LINE_GROUP_STYLE;

/* AeccDbSampleLineStyle */
typedef struct _dwg_object_AECC_SAMPLE_LINE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSampleLineStyle aec;
} Dwg_Object_AECC_SAMPLE_LINE_STYLE;

/* AeccDbSection */
typedef struct _dwg_entity_AECC_SECTION
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSection aec;
} Dwg_Entity_AECC_SECTION;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_SECTIONALDTABAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionalDataBandLabeling aec;
} Dwg_Entity_AECC_SECTIONALDTABAND_LABELGROUP;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_SECTIONBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionBandLabeling aec;
} Dwg_Entity_AECC_SECTIONBAND_LABELGROUP;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_SECTIONDATABAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionDataBandLabeling aec;
} Dwg_Entity_AECC_SECTIONDATABAND_LABELGROUP;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_SECTIONSEGMENTBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionSegmentBandLabeling aec;
} Dwg_Entity_AECC_SECTIONSEGMENTBAND_LABELGROUP;

/* AeccDbSectionCorridor */
typedef struct _dwg_entity_AECC_SECTION_CORRIDOR
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionCorridor aec;
} Dwg_Entity_AECC_SECTION_CORRIDOR;

/* AeccDbSectionCorridorPointLabeling */
typedef struct _dwg_entity_AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionCorridorPointLabeling aec;
} Dwg_Entity_AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP;

/* AeccDbSectionCrossingLabel */
typedef struct _dwg_entity_AECC_SECTION_CROSSING_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionCrossingLabel aec;
} Dwg_Entity_AECC_SECTION_CROSSING_LABEL;

/* AeccDbSectionGradeBreakLabeling */
typedef struct _dwg_entity_AECC_SECTION_GRADEBREAK_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionGradeBreakLabeling aec;
} Dwg_Entity_AECC_SECTION_GRADEBREAK_LABEL_GROUP;

/* AeccDbSectionLabeling */
typedef struct _dwg_entity_AECC_SECTION_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionLabeling aec;
} Dwg_Entity_AECC_SECTION_LABEL_GROUP;

/* AeccDbSectionLabelsDlgTemplate */
typedef struct _dwg_object_AECC_SECTION_LABEL_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSectionLabelsDlgTemplate aec;
} Dwg_Object_AECC_SECTION_LABEL_SET;

/* AeccDbSectionMinorOffsetLabeling */
typedef struct _dwg_entity_AECC_SECTION_MINOR_OFFSET_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionMinorOffsetLabeling aec;
} Dwg_Entity_AECC_SECTION_MINOR_OFFSET_LABEL_GROUP;

/* AeccDbSectionOffsetLabeling */
typedef struct _dwg_entity_AECC_SECTION_OFFSET_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionOffsetLabeling aec;
} Dwg_Entity_AECC_SECTION_OFFSET_LABEL_GROUP;

/* AeccDbSectionPipeNetwork */
typedef struct _dwg_entity_AECC_SECTION_PIPE_NETWORK
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionPipeNetwork aec;
} Dwg_Entity_AECC_SECTION_PIPE_NETWORK;

/* AeccDbSectionPressurePipeNetwork */
typedef struct _dwg_entity_AECC_SECTION_PRESSUREPIPE_NETWORK
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionPressurePipeNetwork aec;
} Dwg_Entity_AECC_SECTION_PRESSUREPIPE_NETWORK;

/* AeccDbSectionProjection */
typedef struct _dwg_entity_AECC_SECTION_PROJECTION
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionProjection aec;
} Dwg_Entity_AECC_SECTION_PROJECTION;

/* AeccDbSectionProjectionLabel */
typedef struct _dwg_entity_AECC_SECTION_PROJECTION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionProjectionLabel aec;
} Dwg_Entity_AECC_SECTION_PROJECTION_LABEL;

/* AeccDbSectionSegmentLabeling */
typedef struct _dwg_entity_AECC_SECTION_SEGMENT_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionSegmentLabeling aec;
} Dwg_Entity_AECC_SECTION_SEGMENT_LABEL_GROUP;

/* AeccDbSectionStyle */
typedef struct _dwg_object_AECC_SECTION_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSectionStyle aec;
} Dwg_Object_AECC_SECTION_STYLE;

/* AeccDbGraphStyleSectionBands */
typedef struct _dwg_object_AECC_SECTION_VIEW_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleSectionBands aec;
} Dwg_Object_AECC_SECTION_VIEW_BAND_STYLE;

/* AeccDbGraphSectionBandStyleSet */
typedef struct _dwg_object_AECC_SECTION_VIEW_BAND_STYLE_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphSectionBandStyleSet aec;
} Dwg_Object_AECC_SECTION_VIEW_BAND_STYLE_SET;

/* AeccDbGraphStyleSectionDataBands */
typedef struct _dwg_object_AECC_SECTION_VIEW_DATA_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleSectionDataBands aec;
} Dwg_Object_AECC_SECTION_VIEW_DATA_BAND_STYLE;

/* AeccDbSectionViewDepthLabel */
typedef struct _dwg_entity_AECC_SECTION_VIEW_DEPTH_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionViewDepthLabel aec;
} Dwg_Entity_AECC_SECTION_VIEW_DEPTH_LABEL;

/* AeccDbSectionViewQuantityTakeoffTable */
typedef struct _dwg_entity_AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSectionViewQuantityTakeoffTable aec;
} Dwg_Entity_AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE;

/* AeccDbGraphStyleSectionRoadSurfaceBands */
typedef struct _dwg_object_AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleSectionRoadSurfaceBands aec;
} Dwg_Object_AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE;

/* AeccDbGraphStyleCrossSection */
typedef struct _dwg_object_AECC_SECTION_VIEW_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleCrossSection aec;
} Dwg_Object_AECC_SECTION_VIEW_STYLE;

/* AeccDbSettingsNode */
typedef struct _dwg_object_AECC_SETTINGS_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSettingsNode aec;
} Dwg_Object_AECC_SETTINGS_NODE;

/* AeccDbSheet */
typedef struct _dwg_entity_AECC_SHEET
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSheet aec;
} Dwg_Entity_AECC_SHEET;

/* AeccDbSheetStyle */
typedef struct _dwg_object_AECC_SHEET_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSheetStyle aec;
} Dwg_Object_AECC_SHEET_STYLE;

/* AeccDbSlopePatternStyle */
typedef struct _dwg_object_AECC_SLOPE_PATTERN_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSlopePatternStyle aec;
} Dwg_Object_AECC_SLOPE_PATTERN_STYLE;

/* AeccDbSpanningPipeLabel */
typedef struct _dwg_entity_AECC_SPANNING_PIPE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSpanningPipeLabel aec;
} Dwg_Entity_AECC_SPANNING_PIPE_LABEL;

/* AeccDbSpanningPipeProfileLabel */
typedef struct _dwg_entity_AECC_SPANNING_PIPE_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSpanningPipeProfileLabel aec;
} Dwg_Entity_AECC_SPANNING_PIPE_PROFILE_LABEL;

/* AeccDbSpeedBandLabeling */
typedef struct _dwg_entity_AECC_SPEED_BAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSpeedBandLabeling aec;
} Dwg_Entity_AECC_SPEED_BAND_LABELGROUP;

/* AeccDbStaElevLabel */
typedef struct _dwg_entity_AECC_STATION_ELEVATION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbStaElevLabel aec;
} Dwg_Entity_AECC_STATION_ELEVATION_LABEL;

/* AeccDbStationFormatStyle */
typedef struct _dwg_object_AECC_STATION_FORMAT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbStationFormatStyle aec;
} Dwg_Object_AECC_STATION_FORMAT_STYLE;

/* AeccDbStaOffsetLabel */
typedef struct _dwg_entity_AECC_STATION_OFFSET_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbStaOffsetLabel aec;
} Dwg_Entity_AECC_STATION_OFFSET_LABEL;

/* AeccDbStructure */
typedef struct _dwg_entity_AECC_STRUCTURE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbStructure aec;
} Dwg_Entity_AECC_STRUCTURE;

/* AeccDbStructureLabel */
typedef struct _dwg_entity_AECC_STRUCTURE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbStructureLabel aec;
} Dwg_Entity_AECC_STRUCTURE_LABEL;

/* AeccDbStructureProfileLabel */
typedef struct _dwg_entity_AECC_STRUCTURE_PROFILE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbStructureProfileLabel aec;
} Dwg_Entity_AECC_STRUCTURE_PROFILE_LABEL;

/* AeccDbStructureRules */
typedef struct _dwg_object_AECC_STRUCTURE_RULES
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbStructureRules aec;
} Dwg_Object_AECC_STRUCTURE_RULES;

/* AeccDbStructureSectionLabel */
typedef struct _dwg_entity_AECC_STRUCTURE_SECTION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbStructureSectionLabel aec;
} Dwg_Entity_AECC_STRUCTURE_SECTION_LABEL;

/* AeccDbCatchmentAreaGroup */
typedef struct _dwg_object_AECC_STR_CATCHMENT_AREA_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCatchmentAreaGroup aec;
} Dwg_Object_AECC_STR_CATCHMENT_AREA_GROUP;

/* AeccDbCatchmentAreaGroups */
typedef struct _dwg_object_AECC_STR_CATCHMENT_AREA_GROUPS
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbCatchmentAreaGroups aec;
} Dwg_Object_AECC_STR_CATCHMENT_AREA_GROUPS;

/* AeccDbStructureStyle */
typedef struct _dwg_object_AECC_STUCTURE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbStructureStyle aec;
} Dwg_Object_AECC_STUCTURE_STYLE;

/* AeccDbStyle */
typedef struct _dwg_object_AECC_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbStyle aec;
} Dwg_Object_AECC_STYLE;

/* AeccDbSubassembly */
typedef struct _dwg_entity_AECC_SUBASSEMBLY
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSubassembly aec;
} Dwg_Entity_AECC_SUBASSEMBLY;

/* AeccDbSubAssemblyStyle */
typedef struct _dwg_object_AECC_SUBASSEMBLY_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSubAssemblyStyle aec;
} Dwg_Object_AECC_SUBASSEMBLY_STYLE;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_SUPERELEVATIONBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSuperElevationBandLabeling aec;
} Dwg_Entity_AECC_SUPERELEVATIONBAND_LABELGROUP;

/* AeccDbSuperelevationDiagram */
typedef struct _dwg_entity_AECC_SUPERELEVATION_DIAGRAM_VIEW
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSuperelevationDiagram aec;
} Dwg_Entity_AECC_SUPERELEVATION_DIAGRAM_VIEW;

/* AeccDbGraphStyleSuperelevation */
typedef struct _dwg_object_AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbGraphStyleSuperelevation aec;
} Dwg_Object_AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE;

/* AeccDbSurface */
typedef struct _dwg_entity_AECC_SURFACE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSurface aec;
} Dwg_Entity_AECC_SURFACE;

/* AeccDbSurfaceContourLabeling */
typedef struct _dwg_entity_AECC_SURFACE_CONTOUR_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSurfaceContourLabeling aec;
} Dwg_Entity_AECC_SURFACE_CONTOUR_LABELING;

/* AeccDbSurfaceElevLabel */
typedef struct _dwg_entity_AECC_SURFACE_ELEVATION_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSurfaceElevLabel aec;
} Dwg_Entity_AECC_SURFACE_ELEVATION_LABEL;

/* AeccDbSurfaceSlopeLabel */
typedef struct _dwg_entity_AECC_SURFACE_SLOPE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSurfaceSlopeLabel aec;
} Dwg_Entity_AECC_SURFACE_SLOPE_LABEL;

/* AeccDbSurfaceStyle */
typedef struct _dwg_object_AECC_SURFACE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSurfaceStyle aec;
} Dwg_Object_AECC_SURFACE_STYLE;

/* AeccDbSvFigureLabel */
typedef struct _dwg_entity_AECC_SURVERY_FIGURE_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSvFigureLabel aec;
} Dwg_Entity_AECC_SURVERY_FIGURE_LABEL;

/* AeccDbSvFigure */
typedef struct _dwg_entity_AECC_SVFIGURE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSvFigure aec;
} Dwg_Entity_AECC_SVFIGURE;

/* AeccDbSvFigureSegmentLabel */
typedef struct _dwg_entity_AECC_SVFIGURE_SEGMENT_LABEL
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSvFigureSegmentLabel aec;
} Dwg_Entity_AECC_SVFIGURE_SEGMENT_LABEL;

/* AeccDbSvFigureStyle */
typedef struct _dwg_object_AECC_SVFIGURE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSvFigureStyle aec;
} Dwg_Object_AECC_SVFIGURE_STYLE;

/* AeccDbSvNetwork */
typedef struct _dwg_entity_AECC_SVNETWORK
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSvNetwork aec;
} Dwg_Entity_AECC_SVNETWORK;

/* AeccDbSvNetworkStyle */
typedef struct _dwg_object_AECC_SVNETWORK_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbSvNetworkStyle aec;
} Dwg_Object_AECC_SVNETWORK_STYLE;

/* AeccDbScheduleTable */
typedef struct _dwg_entity_AECC_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbScheduleTable aec;
} Dwg_Entity_AECC_TABLE;

/* AeccDbScheduleTableStyle */
typedef struct _dwg_object_AECC_TABLE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbScheduleTableStyle aec;
} Dwg_Object_AECC_TABLE_STYLE;

/* AeccDbTagManager */
typedef struct _dwg_object_AECC_TAG_MANAGER
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbTagManager aec;
} Dwg_Object_AECC_TAG_MANAGER;

/* AeccDbSurfaceTin */
typedef struct _dwg_entity_AECC_TIN_SURFACE
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbSurfaceTin aec;
} Dwg_Entity_AECC_TIN_SURFACE;

/* AeccDbTreeNode */
typedef struct _dwg_object_AECC_TREE_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbTreeNode aec;
} Dwg_Object_AECC_TREE_NODE;

/* AeccDbTreeNodeCloneHelper */
typedef struct _dwg_object_AECC_TREE_NODE_CLONE_HELPER
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbTreeNodeCloneHelper aec;
} Dwg_Object_AECC_TREE_NODE_CLONE_HELPER;

/* AeccDbUsedPropertySetPathHost */
typedef struct _dwg_object_AECC_USED_PROPERTYSET_PATH_HOST
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbUsedPropertySetPathHost aec;
} Dwg_Object_AECC_USED_PROPERTYSET_PATH_HOST;

/* AeccDbUserDefinedAttribute */
typedef struct _dwg_object_AECC_USER_DEFINED_ATTRIBUTE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbUserDefinedAttribute aec;
} Dwg_Object_AECC_USER_DEFINED_ATTRIBUTE;

/* AeccDbUserDefinedAttributeClassification */
typedef struct _dwg_object_AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbUserDefinedAttributeClassification aec;
} Dwg_Object_AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION;

/* AeccDbVAlignmentCrestCurveLabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentCrestCurveLabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP;

/* AeccDbVAlignmentHAGeomPointLabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentHAGeomPointLabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_LABELGROUP;

/* AeccDbVAlignmentLabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_LABELING
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentLabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_LABELING;

/* AeccDbVAlignmentLineLabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_LINE_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentLineLabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_LINE_LABEL_GROUP;

/* AeccDbVAlignmentMinorStationLabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_MINOR_STATION_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentMinorStationLabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_MINOR_STATION_LABELGROUP;

/* AeccDbVAlignmentPVILabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_PVI_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentPVILabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_PVI_LABEL_GROUP;

/* AeccDbVAlignmentSagCurveLabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentSagCurveLabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP;

/* AeccDbVAlignmentStationLabeling */
typedef struct _dwg_entity_AECC_VALIGNMENT_STATION_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVAlignmentStationLabeling aec;
} Dwg_Entity_AECC_VALIGNMENT_STATION_LABEL_GROUP;

/* AeccDbVAlignmentStyleExtension */
typedef struct _dwg_object_AECC_VALIGNMENT_STYLE_EXTENSION
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbVAlignmentStyleExtension aec;
} Dwg_Object_AECC_VALIGNMENT_STYLE_EXTENSION;

/* AECCLand100 */
typedef struct _dwg_entity_AECC_VERTICALGEOMETRYBAND_LABELGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbVerticalGeometryBandLabeling aec;
} Dwg_Entity_AECC_VERTICALGEOMETRYBAND_LABELGROUP;

/* AeccDbViewFrame */
typedef struct _dwg_entity_AECC_VIEWFRAME
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbViewFrame aec;
} Dwg_Entity_AECC_VIEWFRAME;

/* AeccDbViewFrameLabeling */
typedef struct _dwg_entity_AECC_VIEWFRAME_LABEL_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbViewFrameLabeling aec;
} Dwg_Entity_AECC_VIEWFRAME_LABEL_GROUP;

/* AeccDbViewportConfig */
typedef struct _dwg_object_AECC_VIEWPORT_CONFIG
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewportConfig aec;
} Dwg_Object_AECC_VIEWPORT_CONFIG;

/* AeccDbViewPortNode */
typedef struct _dwg_object_AECC_VIEWPORT_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPortNode aec;
} Dwg_Object_AECC_VIEWPORT_NODE;

/* AeccDbViewFrameStyle */
typedef struct _dwg_object_AECC_VIEW_FRAME_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewFrameStyle aec;
} Dwg_Object_AECC_VIEW_FRAME_STYLE;

/* AeccDbXTreeNode */
typedef struct _dwg_object_AECC_XTREE_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbXTreeNode aec;
} Dwg_Object_AECC_XTREE_NODE;

/* AeccuDbDispRepColBlock */
typedef struct _dwg_object_AEC_DISP_REP_COL_BLOCK
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColBlock aec;
} Dwg_Object_AEC_DISP_REP_COL_BLOCK;

/* AeccuDbDispRepColCircArc2d */
typedef struct _dwg_object_AEC_DISP_REP_COL_CIRCARC2D
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColCircArc2d aec;
} Dwg_Object_AEC_DISP_REP_COL_CIRCARC2D;

/* AeccuDbDispRepColConCoincident */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONCOINCIDENT
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConCoincident aec;
} Dwg_Object_AEC_DISP_REP_COL_CONCOINCIDENT;

/* AeccuDbDispRepColConConcentric */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONCONCENTRIC
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConConcentric aec;
} Dwg_Object_AEC_DISP_REP_COL_CONCONCENTRIC;

/* AeccuDbDispRepColConEqualDistance */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONEQUALDISTANCE
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConEqualDistance aec;
} Dwg_Object_AEC_DISP_REP_COL_CONEQUALDISTANCE;

/* AeccuDbDispRepColConEqualRadius */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONEQUALRADIUS
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConEqualRadius aec;
} Dwg_Object_AEC_DISP_REP_COL_CONEQUALRADIUS;

/* AeccuDbDispRepColConMidpoint */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONMIDPOINT
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConMidpoint aec;
} Dwg_Object_AEC_DISP_REP_COL_CONMIDPOINT;

/* AeccuDbDispRepColConnector */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONNECTOR
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConnector aec;
} Dwg_Object_AEC_DISP_REP_COL_CONNECTOR;

/* AeccuDbDispRepColConNormal */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONNORMAL
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConNormal aec;
} Dwg_Object_AEC_DISP_REP_COL_CONNORMAL;

/* AeccuDbDispRepColConParallel */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONPARALLEL
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConParallel aec;
} Dwg_Object_AEC_DISP_REP_COL_CONPARALLEL;

/* AeccuDbDispRepColConPerpendicular */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONPERPENDICULAR
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConPerpendicular aec;
} Dwg_Object_AEC_DISP_REP_COL_CONPERPENDICULAR;

/* AeccuDbDispRepColConSymmetric */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONSYMMETRIC
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConSymmetric aec;
} Dwg_Object_AEC_DISP_REP_COL_CONSYMMETRIC;

/* AeccuDbDispRepColConTangent */
typedef struct _dwg_object_AEC_DISP_REP_COL_CONTANGENT
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColConTangent aec;
} Dwg_Object_AEC_DISP_REP_COL_CONTANGENT;

/* AeccuDbDispRepColDimAngle */
typedef struct _dwg_object_AEC_DISP_REP_COL_DIMANGLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColDimAngle aec;
} Dwg_Object_AEC_DISP_REP_COL_DIMANGLE;

/* AeccuDbDispRepColDimDiameter */
typedef struct _dwg_object_AEC_DISP_REP_COL_DIMDIAMETER
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColDimDiameter aec;
} Dwg_Object_AEC_DISP_REP_COL_DIMDIAMETER;

/* AeccuDbDispRepColDimDistance */
typedef struct _dwg_object_AEC_DISP_REP_COL_DIMDISTANCE
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColDimDistance aec;
} Dwg_Object_AEC_DISP_REP_COL_DIMDISTANCE;

/* AeccuDbDispRepColDimLength */
typedef struct _dwg_object_AEC_DISP_REP_COL_DIMLENGTH
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColDimLength aec;
} Dwg_Object_AEC_DISP_REP_COL_DIMLENGTH;

/* AeccuDbDispRepColDimMajorRadius */
typedef struct _dwg_object_AEC_DISP_REP_COL_DIMMAJORRADIUS
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColDimMajorRadius aec;
} Dwg_Object_AEC_DISP_REP_COL_DIMMAJORRADIUS;

/* AeccuDbDispRepColDimMinorRadius */
typedef struct _dwg_object_AEC_DISP_REP_COL_DIMMINORRADIUS
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColDimMinorRadius aec;
} Dwg_Object_AEC_DISP_REP_COL_DIMMINORRADIUS;

/* AeccuDbDispRepColEllipArc2d */
typedef struct _dwg_object_AEC_DISP_REP_COL_ELLIPARC2D
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColEllipArc2d aec;
} Dwg_Object_AEC_DISP_REP_COL_ELLIPARC2D;

/* AeccuDbDispRepColLayoutData */
typedef struct _dwg_object_AEC_DISP_REP_COL_LAYOUTDATA
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColLayoutData aec;
} Dwg_Object_AEC_DISP_REP_COL_LAYOUTDATA;

/* AeccuDbDispRepColLine2d */
typedef struct _dwg_object_AEC_DISP_REP_COL_LINE2D
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColLine2d aec;
} Dwg_Object_AEC_DISP_REP_COL_LINE2D;

/* AeccuDbDispRepColModifier */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModifier aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER;

/* AeccuDbDispRepColModAdd */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER_ADD
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModAdd aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER_ADD;

/* AeccuDbDispRepColModCutPlane */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER_CUTPLANE
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModCutPlane aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER_CUTPLANE;

/* AeccuDbDispRepColModExtrusion */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER_EXTRUSION
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModExtrusion aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER_EXTRUSION;

/* AeccuDbDispRepColModGroup */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModGroup aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER_GROUP;

/* AeccuDbDispRepColModPath */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER_PATH
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModPath aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER_PATH;

/* AeccuDbDispRepColModSubtract */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER_SUBTRACT
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModSubtract aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER_SUBTRACT;

/* AeccuDbDispRepColModTransition */
typedef struct _dwg_object_AEC_DISP_REP_COL_MODIFIER_TRANSITION
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColModTransition aec;
} Dwg_Object_AEC_DISP_REP_COL_MODIFIER_TRANSITION;

/* AeccuDbDispRepColPoint2d */
typedef struct _dwg_object_AEC_DISP_REP_COL_POINT2D
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColPoint2d aec;
} Dwg_Object_AEC_DISP_REP_COL_POINT2D;

/* AeccuDbDispRepColProfile */
typedef struct _dwg_object_AEC_DISP_REP_COL_PROFILE
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColProfile aec;
} Dwg_Object_AEC_DISP_REP_COL_PROFILE;

/* AeccuDbDispRepColWorkPlane */
typedef struct _dwg_object_AEC_DISP_REP_COL_WORKPLANE
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColWorkPlane aec;
} Dwg_Object_AEC_DISP_REP_COL_WORKPLANE;

/* AeccuDbDispRepColWorkPlaneRef */
typedef struct _dwg_object_AEC_DISP_REP_COL_WORKPLANE_REF
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColWorkPlaneRef aec;
} Dwg_Object_AEC_DISP_REP_COL_WORKPLANE_REF;

/* AeccuDbDispRepColDimRadius */
typedef struct _dwg_object_AEC_DISP_REP_DCM_DIMRADIUS
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbDispRepColDimRadius aec;
} Dwg_Object_AEC_DISP_REP_DCM_DIMRADIUS;

/* AeccuDbVarsAeccuCol */
typedef struct _dwg_object_AEC_VARS_AECBCOL
{
  struct _dwg_object_object *parent;
  Dwg_AECCUDbVarsAeccuCol aec;
} Dwg_Object_AEC_VARS_AECBCOL;
/* End of the AECC classes */

#endif /* DWG_AECC_H */
