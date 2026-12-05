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
 * dwg-aec.h: the structs of the AEC classes, Architecture (ADT, ACA).
 * A part of dwg.h, which includes it.
 * written by Reini Urban
 */

#ifndef DWG_H
#  include "dwg.h"
#elif !defined DWG_AEC_H
#  define DWG_AEC_H

/* Start of the AEC classes */
/* AEC: Architecture (ADT, ACA), with the ODA Architecture names.
   Every AecDb object or entity owns an implementation object (AecImp...)
   with the data, and every class level has its own version.
   Generated from the Aec*.tx modules. */

typedef enum DWG_AEC_TYPE
{
  DWG_AEC_TYPE_NONE = 0,

  DWG_AEC_TYPE_ACAECBinRecord,
  DWG_AEC_TYPE_AEC2dSectionHatchRegion,
  DWG_AEC_TYPE_AEC2dSectionSegmentGroup,
  DWG_AEC_TYPE_AECAbstractTreeNode,
  DWG_AEC_TYPE_AECAbstractTreeNodeSpace,
  DWG_AEC_TYPE_AECAnchorToCurveX,
  DWG_AEC_TYPE_AECAnchorToCurveY,
  DWG_AEC_TYPE_AECAnchorToCurveZ,
  DWG_AEC_TYPE_AECAreaGroupDefNode,
  DWG_AEC_TYPE_AECAttribute,
  DWG_AEC_TYPE_AECAttributeAecId,
  DWG_AEC_TYPE_AECAttributeUnknown1,
  DWG_AEC_TYPE_AECBaluster,
  DWG_AEC_TYPE_AECBrepFacets,
  DWG_AEC_TYPE_AECCDbContour,
  DWG_AEC_TYPE_AECCDbContourStyle,
  DWG_AEC_TYPE_AECCDbPoint,
  DWG_AEC_TYPE_AECCDbViewContour,
  DWG_AEC_TYPE_AECCDbViewPoint,
  DWG_AEC_TYPE_AECCImpContour,
  DWG_AEC_TYPE_AECCImpContourStyle,
  DWG_AEC_TYPE_AECCImpPoint,
  DWG_AEC_TYPE_AECCViewGrade,
  DWG_AEC_TYPE_AECClassificationArray,
  DWG_AEC_TYPE_AECClassificationTree,
  DWG_AEC_TYPE_AECContentBlock,
  DWG_AEC_TYPE_AECCustomDoorBlock,
  DWG_AEC_TYPE_AECCustomGridNode,
  DWG_AEC_TYPE_AECCustomMemberBlock,
  DWG_AEC_TYPE_AECCustomOpenFillerBlock,
  DWG_AEC_TYPE_AECCustomOpeningBlock,
  DWG_AEC_TYPE_AECCustomRailingBlock,
  DWG_AEC_TYPE_AECCustomRailingProfile,
  DWG_AEC_TYPE_AECCustomRailingRepresentation,
  DWG_AEC_TYPE_AECCustomWindowBlock,
  DWG_AEC_TYPE_AECDb2dSection,
  DWG_AEC_TYPE_AECDb2dSectionStyle,
  DWG_AEC_TYPE_AECDbAnchor,
  DWG_AEC_TYPE_AECDbAnchorBubToColumnGrid,
  DWG_AEC_TYPE_AECDbAnchorEntToCurve,
  DWG_AEC_TYPE_AECDbAnchorEntToEnt,
  DWG_AEC_TYPE_AECDbAnchorEntToGridAssembly,
  DWG_AEC_TYPE_AECDbAnchorEntToLayoutCell,
  DWG_AEC_TYPE_AECDbAnchorEntToLayoutNode,
  DWG_AEC_TYPE_AECDbAnchorEntToLayoutVolume,
  DWG_AEC_TYPE_AECDbAnchorEntToStairLanding,
  DWG_AEC_TYPE_AECDbAnchorEntToWall,
  DWG_AEC_TYPE_AECDbAnchorExtendedTagToEnt,
  DWG_AEC_TYPE_AECDbAnchorFreeRailingToStair,
  DWG_AEC_TYPE_AECDbAnchorLeadEntToNode,
  DWG_AEC_TYPE_AECDbAnchorMVBToUCS,
  DWG_AEC_TYPE_AECDbAnchorOpeningBaseToWall,
  DWG_AEC_TYPE_AECDbAnchorPointToEnt,
  DWG_AEC_TYPE_AECDbAnchorRailing,
  DWG_AEC_TYPE_AECDbAnchorRailingToObjects,
  DWG_AEC_TYPE_AECDbAnchorRailingToStair,
  DWG_AEC_TYPE_AECDbAnchorTagToEnt,
  DWG_AEC_TYPE_AECDbAnchorToNRef,
  DWG_AEC_TYPE_AECDbAnchorToRef,
  DWG_AEC_TYPE_AECDbAnchorToRefFreeTrans,
  DWG_AEC_TYPE_AECDbAnchorToRefFreeTransOpening,
  DWG_AEC_TYPE_AECDbAnchorToSpaceBoundary,
  DWG_AEC_TYPE_AECDbAnchorWinAssemblyToWall,
  DWG_AEC_TYPE_AECDbArea,
  DWG_AEC_TYPE_AECDbAreaGroup,
  DWG_AEC_TYPE_AECDbAreaGroupDef,
  DWG_AEC_TYPE_AECDbAreaGroupStyle,
  DWG_AEC_TYPE_AECDbAreaModifier,
  DWG_AEC_TYPE_AECDbAreaProposalNames,
  DWG_AEC_TYPE_AECDbAreaStyle,
  DWG_AEC_TYPE_AECDbBdgElevLine,
  DWG_AEC_TYPE_AECDbBdgSection,
  DWG_AEC_TYPE_AECDbBdgSectionLine,
  DWG_AEC_TYPE_AECDbBlockRef,
  DWG_AEC_TYPE_AECDbBlockRefPath,
  DWG_AEC_TYPE_AECDbBlockRefPathDictRec,
  DWG_AEC_TYPE_AECDbCamera,
  DWG_AEC_TYPE_AECDbCeilingGrid,
  DWG_AEC_TYPE_AECDbCellLayoutTool,
  DWG_AEC_TYPE_AECDbClassificationDef,
  DWG_AEC_TYPE_AECDbClassificationSystemDef,
  DWG_AEC_TYPE_AECDbCleanupGroupDef,
  DWG_AEC_TYPE_AECDbClipVol,
  DWG_AEC_TYPE_AECDbClipVolRes,
  DWG_AEC_TYPE_AECDbColumnGrid,
  DWG_AEC_TYPE_AECDbContour,
  DWG_AEC_TYPE_AECDbCurtainWallLayout,
  DWG_AEC_TYPE_AECDbCurtainWallLayoutStyle,
  DWG_AEC_TYPE_AECDbCurtainWallUnit,
  DWG_AEC_TYPE_AECDbCurtainWallUnitStyle,
  DWG_AEC_TYPE_AECDbDcContent,
  DWG_AEC_TYPE_AECDbDictRecord,
  DWG_AEC_TYPE_AECDbDimensionGroup,
  DWG_AEC_TYPE_AECDbDimensionGroupOverride,
  DWG_AEC_TYPE_AECDbDimensionStyle,
  DWG_AEC_TYPE_AECDbDispProps,
  DWG_AEC_TYPE_AECDbDispProps2dSection,
  DWG_AEC_TYPE_AECDbDispPropsArea,
  DWG_AEC_TYPE_AECDbDispPropsAreaDecomposed,
  DWG_AEC_TYPE_AECDbDispPropsAreaGroup,
  DWG_AEC_TYPE_AECDbDispPropsCamera,
  DWG_AEC_TYPE_AECDbDispPropsClipVol,
  DWG_AEC_TYPE_AECDbDispPropsClipVolResSubDiv,
  DWG_AEC_TYPE_AECDbDispPropsDimGroup,
  DWG_AEC_TYPE_AECDbDispPropsDisplayTheme,
  DWG_AEC_TYPE_AECDbDispPropsDoor,
  DWG_AEC_TYPE_AECDbDispPropsDoorNominal,
  DWG_AEC_TYPE_AECDbDispPropsDoorPlan100,
  DWG_AEC_TYPE_AECDbDispPropsDoorPlan50,
  DWG_AEC_TYPE_AECDbDispPropsDoorPlanGer,
  DWG_AEC_TYPE_AECDbDispPropsDoorThresholdPlan,
  DWG_AEC_TYPE_AECDbDispPropsDoorThresholdSymbolPlan,
  DWG_AEC_TYPE_AECDbDispPropsEditInPlaceProfile,
  DWG_AEC_TYPE_AECDbDispPropsEnt,
  DWG_AEC_TYPE_AECDbDispPropsEntRef,
  DWG_AEC_TYPE_AECDbDispPropsGridAssemblyModel,
  DWG_AEC_TYPE_AECDbDispPropsGridAssemblyPlan,
  DWG_AEC_TYPE_AECDbDispPropsLayoutCurve,
  DWG_AEC_TYPE_AECDbDispPropsLayoutGrid2d,
  DWG_AEC_TYPE_AECDbDispPropsLayoutGrid3d,
  DWG_AEC_TYPE_AECDbDispPropsMaskBlock,
  DWG_AEC_TYPE_AECDbDispPropsMassElem,
  DWG_AEC_TYPE_AECDbDispPropsMassElemPlanCommon,
  DWG_AEC_TYPE_AECDbDispPropsMassGroup,
  DWG_AEC_TYPE_AECDbDispPropsMassGroupPlanCommon,
  DWG_AEC_TYPE_AECDbDispPropsMaterial,
  DWG_AEC_TYPE_AECDbDispPropsOpening,
  DWG_AEC_TYPE_AECDbDispPropsOpeningBase,
  DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommon,
  DWG_AEC_TYPE_AECDbDispPropsOpeningPlanCommonHatched,
  DWG_AEC_TYPE_AECDbDispPropsOpeningSillPlan,
  DWG_AEC_TYPE_AECDbDispPropsPolygonModel,
  DWG_AEC_TYPE_AECDbDispPropsPolygonTrueColour,
  DWG_AEC_TYPE_AECDbDispPropsProfileBased,
  DWG_AEC_TYPE_AECDbDispPropsRailingModel,
  DWG_AEC_TYPE_AECDbDispPropsRailingPlan,
  DWG_AEC_TYPE_AECDbDispPropsRailingPlan100,
  DWG_AEC_TYPE_AECDbDispPropsRailingPlan50,
  DWG_AEC_TYPE_AECDbDispPropsRailingPlanCommon,
  DWG_AEC_TYPE_AECDbDispPropsRoof,
  DWG_AEC_TYPE_AECDbDispPropsRoofSlab,
  DWG_AEC_TYPE_AECDbDispPropsRoofSlabPlan,
  DWG_AEC_TYPE_AECDbDispPropsScheduleTable,
  DWG_AEC_TYPE_AECDbDispPropsSlab,
  DWG_AEC_TYPE_AECDbDispPropsSlabPlan,
  DWG_AEC_TYPE_AECDbDispPropsSlice,
  DWG_AEC_TYPE_AECDbDispPropsSpaceBoundary,
  DWG_AEC_TYPE_AECDbDispPropsSpaceDecomposed,
  DWG_AEC_TYPE_AECDbDispPropsSpaceModel,
  DWG_AEC_TYPE_AECDbDispPropsSpacePlan,
  DWG_AEC_TYPE_AECDbDispPropsStairModel,
  DWG_AEC_TYPE_AECDbDispPropsStairPlan,
  DWG_AEC_TYPE_AECDbDispPropsStairPlan100,
  DWG_AEC_TYPE_AECDbDispPropsStairPlan50,
  DWG_AEC_TYPE_AECDbDispPropsStairPlanCommon,
  DWG_AEC_TYPE_AECDbDispPropsStairPlanOverlapping,
  DWG_AEC_TYPE_AECDbDispPropsWall,
  DWG_AEC_TYPE_AECDbDispPropsWallGraph,
  DWG_AEC_TYPE_AECDbDispPropsWallModel,
  DWG_AEC_TYPE_AECDbDispPropsWallPlan,
  DWG_AEC_TYPE_AECDbDispPropsWallSchem,
  DWG_AEC_TYPE_AECDbDispPropsWallXSection,
  DWG_AEC_TYPE_AECDbDispPropsWindow,
  DWG_AEC_TYPE_AECDbDispPropsWindowAssemblySillPlan,
  DWG_AEC_TYPE_AECDbDispPropsWindowNominal,
  DWG_AEC_TYPE_AECDbDispPropsWindowPlan100,
  DWG_AEC_TYPE_AECDbDispPropsWindowPlan50,
  DWG_AEC_TYPE_AECDbDispPropsWindowSillPlan,
  DWG_AEC_TYPE_AECDbDispPropsXSectionCmn,
  DWG_AEC_TYPE_AECDbDispPropsZone,
  DWG_AEC_TYPE_AECDbDispRep,
  DWG_AEC_TYPE_AECDbDispRep2dSection,
  DWG_AEC_TYPE_AECDbDispRepAnchor,
  DWG_AEC_TYPE_AECDbDispRepAnchorBubToGrid,
  DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridMdl,
  DWG_AEC_TYPE_AECDbDispRepAnchorBubToGridRcp,
  DWG_AEC_TYPE_AECDbDispRepAnchorEntToNode,
  DWG_AEC_TYPE_AECDbDispRepAnchorExtendedTagToEnt,
  DWG_AEC_TYPE_AECDbDispRepAnchorTagToEnt,
  DWG_AEC_TYPE_AECDbDispRepArea,
  DWG_AEC_TYPE_AECDbDispRepArea100,
  DWG_AEC_TYPE_AECDbDispRepArea50,
  DWG_AEC_TYPE_AECDbDispRepAreaDecomposed,
  DWG_AEC_TYPE_AECDbDispRepAreaGroup,
  DWG_AEC_TYPE_AECDbDispRepAreaGroup100,
  DWG_AEC_TYPE_AECDbDispRepAreaGroup50,
  DWG_AEC_TYPE_AECDbDispRepBdgElevLineModel,
  DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan,
  DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan100,
  DWG_AEC_TYPE_AECDbDispRepBdgElevLinePlan50,
  DWG_AEC_TYPE_AECDbDispRepBdgElevLineRcp,
  DWG_AEC_TYPE_AECDbDispRepBdgSectionLineModel,
  DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan,
  DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan100,
  DWG_AEC_TYPE_AECDbDispRepBdgSectionLinePlan50,
  DWG_AEC_TYPE_AECDbDispRepBdgSectionLineRcp,
  DWG_AEC_TYPE_AECDbDispRepBdgSectionModel,
  DWG_AEC_TYPE_AECDbDispRepBdgSectionSubDiv,
  DWG_AEC_TYPE_AECDbDispRepCamera,
  DWG_AEC_TYPE_AECDbDispRepCeilingGrid,
  DWG_AEC_TYPE_AECDbDispRepCeilingGridModel,
  DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan100,
  DWG_AEC_TYPE_AECDbDispRepCeilingGridPlan50,
  DWG_AEC_TYPE_AECDbDispRepCeilingGridRcp,
  DWG_AEC_TYPE_AECDbDispRepClipVol,
  DWG_AEC_TYPE_AECDbDispRepClipVolModel,
  DWG_AEC_TYPE_AECDbDispRepClipVolPlan,
  DWG_AEC_TYPE_AECDbDispRepClipVolResSubDiv,
  DWG_AEC_TYPE_AECDbDispRepClipVolResult,
  DWG_AEC_TYPE_AECDbDispRepColumnGrid,
  DWG_AEC_TYPE_AECDbDispRepColumnGridModel,
  DWG_AEC_TYPE_AECDbDispRepColumnGridPlan100,
  DWG_AEC_TYPE_AECDbDispRepColumnGridPlan50,
  DWG_AEC_TYPE_AECDbDispRepColumnGridRcp,
  DWG_AEC_TYPE_AECDbDispRepConfig,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallLayout,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutModel,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan100,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutPlan50,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallLayoutXSection,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallUnit,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitModel,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan100,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitPlan50,
  DWG_AEC_TYPE_AECDbDispRepCurtainWallUnitXSection,
  DWG_AEC_TYPE_AECDbDispRepDimGroup,
  DWG_AEC_TYPE_AECDbDispRepDimGroupPlan,
  DWG_AEC_TYPE_AECDbDispRepDimGroupPlan100,
  DWG_AEC_TYPE_AECDbDispRepDimGroupPlan50,
  DWG_AEC_TYPE_AECDbDispRepDisplayTheme,
  DWG_AEC_TYPE_AECDbDispRepDoor,
  DWG_AEC_TYPE_AECDbDispRepDoorElev,
  DWG_AEC_TYPE_AECDbDispRepDoorModel,
  DWG_AEC_TYPE_AECDbDispRepDoorNominal,
  DWG_AEC_TYPE_AECDbDispRepDoorPlan,
  DWG_AEC_TYPE_AECDbDispRepDoorPlan50,
  DWG_AEC_TYPE_AECDbDispRepDoorPlanHekto,
  DWG_AEC_TYPE_AECDbDispRepDoorRcp,
  DWG_AEC_TYPE_AECDbDispRepDoorThresholdPlan,
  DWG_AEC_TYPE_AECDbDispRepDoorThresholdSymbolPlan,
  DWG_AEC_TYPE_AECDbDispRepDoorXSection,
  DWG_AEC_TYPE_AECDbDispRepEditInPlaceProfile,
  DWG_AEC_TYPE_AECDbDispRepEntRef,
  DWG_AEC_TYPE_AECDbDispRepGridAssembly,
  DWG_AEC_TYPE_AECDbDispRepLayoutCurve,
  DWG_AEC_TYPE_AECDbDispRepLayoutGrid2d,
  DWG_AEC_TYPE_AECDbDispRepLayoutGrid3d,
  DWG_AEC_TYPE_AECDbDispRepMaskBlockRef,
  DWG_AEC_TYPE_AECDbDispRepMaskBlockRefRcp,
  DWG_AEC_TYPE_AECDbDispRepMassElem,
  DWG_AEC_TYPE_AECDbDispRepMassElemModel,
  DWG_AEC_TYPE_AECDbDispRepMassElemPlan100,
  DWG_AEC_TYPE_AECDbDispRepMassElemPlan50,
  DWG_AEC_TYPE_AECDbDispRepMassElemPlanCommon,
  DWG_AEC_TYPE_AECDbDispRepMassElemRcp,
  DWG_AEC_TYPE_AECDbDispRepMassElemSchem,
  DWG_AEC_TYPE_AECDbDispRepMassElemXSection,
  DWG_AEC_TYPE_AECDbDispRepMassGroup,
  DWG_AEC_TYPE_AECDbDispRepMassGroupModel,
  DWG_AEC_TYPE_AECDbDispRepMassGroupPlan,
  DWG_AEC_TYPE_AECDbDispRepMassGroupPlan100,
  DWG_AEC_TYPE_AECDbDispRepMassGroupPlan50,
  DWG_AEC_TYPE_AECDbDispRepMassGroupPlanRcp,
  DWG_AEC_TYPE_AECDbDispRepMassGroupRcp,
  DWG_AEC_TYPE_AECDbDispRepMassGroupXSection,
  DWG_AEC_TYPE_AECDbDispRepMaterial,
  DWG_AEC_TYPE_AECDbDispRepMemberXSection,
  DWG_AEC_TYPE_AECDbDispRepMvBlockRef,
  DWG_AEC_TYPE_AECDbDispRepMvBlockRefModel,
  DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan100,
  DWG_AEC_TYPE_AECDbDispRepMvBlockRefPlan50,
  DWG_AEC_TYPE_AECDbDispRepMvBlockRefRcp,
  DWG_AEC_TYPE_AECDbDispRepOpening,
  DWG_AEC_TYPE_AECDbDispRepOpeningBase,
  DWG_AEC_TYPE_AECDbDispRepOpeningModel,
  DWG_AEC_TYPE_AECDbDispRepOpeningPlan100,
  DWG_AEC_TYPE_AECDbDispRepOpeningPlan50,
  DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommon,
  DWG_AEC_TYPE_AECDbDispRepOpeningPlanCommonHatched,
  DWG_AEC_TYPE_AECDbDispRepOpeningPlanReflected,
  DWG_AEC_TYPE_AECDbDispRepOpeningSillPlan,
  DWG_AEC_TYPE_AECDbDispRepPolygon,
  DWG_AEC_TYPE_AECDbDispRepPolygonModel,
  DWG_AEC_TYPE_AECDbDispRepPolygonTrueColour,
  DWG_AEC_TYPE_AECDbDispRepProfileBased,
  DWG_AEC_TYPE_AECDbDispRepRailing,
  DWG_AEC_TYPE_AECDbDispRepRailingModel,
  DWG_AEC_TYPE_AECDbDispRepRailingPlan,
  DWG_AEC_TYPE_AECDbDispRepRailingPlan100,
  DWG_AEC_TYPE_AECDbDispRepRailingPlan50,
  DWG_AEC_TYPE_AECDbDispRepRailingPlanCommon,
  DWG_AEC_TYPE_AECDbDispRepRailingXSection,
  DWG_AEC_TYPE_AECDbDispRepRoof,
  DWG_AEC_TYPE_AECDbDispRepRoofModel,
  DWG_AEC_TYPE_AECDbDispRepRoofPlan,
  DWG_AEC_TYPE_AECDbDispRepRoofPlan100,
  DWG_AEC_TYPE_AECDbDispRepRoofPlan50,
  DWG_AEC_TYPE_AECDbDispRepRoofPlanRcp,
  DWG_AEC_TYPE_AECDbDispRepRoofRcp,
  DWG_AEC_TYPE_AECDbDispRepRoofSlab,
  DWG_AEC_TYPE_AECDbDispRepRoofSlabModel,
  DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan,
  DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan100,
  DWG_AEC_TYPE_AECDbDispRepRoofSlabPlan50,
  DWG_AEC_TYPE_AECDbDispRepRoofSlabXSection,
  DWG_AEC_TYPE_AECDbDispRepRoofXSection,
  DWG_AEC_TYPE_AECDbDispRepScheduleTable,
  DWG_AEC_TYPE_AECDbDispRepSet,
  DWG_AEC_TYPE_AECDbDispRepSlab,
  DWG_AEC_TYPE_AECDbDispRepSlabModel,
  DWG_AEC_TYPE_AECDbDispRepSlabPlan,
  DWG_AEC_TYPE_AECDbDispRepSlabPlan100,
  DWG_AEC_TYPE_AECDbDispRepSlabPlan50,
  DWG_AEC_TYPE_AECDbDispRepSlabXSection,
  DWG_AEC_TYPE_AECDbDispRepSlice,
  DWG_AEC_TYPE_AECDbDispRepSpace,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundary,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryDgrm,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryModel,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan100,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryPlan50,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundarySketch,
  DWG_AEC_TYPE_AECDbDispRepSpaceBoundaryXSection,
  DWG_AEC_TYPE_AECDbDispRepSpaceDecomposed,
  DWG_AEC_TYPE_AECDbDispRepSpaceModel,
  DWG_AEC_TYPE_AECDbDispRepSpacePlan,
  DWG_AEC_TYPE_AECDbDispRepSpacePlan100,
  DWG_AEC_TYPE_AECDbDispRepSpacePlan50,
  DWG_AEC_TYPE_AECDbDispRepSpaceRcp,
  DWG_AEC_TYPE_AECDbDispRepSpaceVolume,
  DWG_AEC_TYPE_AECDbDispRepSpaceXSection,
  DWG_AEC_TYPE_AECDbDispRepStair,
  DWG_AEC_TYPE_AECDbDispRepStairModel,
  DWG_AEC_TYPE_AECDbDispRepStairPlan,
  DWG_AEC_TYPE_AECDbDispRepStairPlan100,
  DWG_AEC_TYPE_AECDbDispRepStairPlan50,
  DWG_AEC_TYPE_AECDbDispRepStairPlanCommon,
  DWG_AEC_TYPE_AECDbDispRepStairPlanOverlapping,
  DWG_AEC_TYPE_AECDbDispRepStairRcp,
  DWG_AEC_TYPE_AECDbDispRepStairXSection,
  DWG_AEC_TYPE_AECDbDispRepWall,
  DWG_AEC_TYPE_AECDbDispRepWallGraph,
  DWG_AEC_TYPE_AECDbDispRepWallModel,
  DWG_AEC_TYPE_AECDbDispRepWallPlan,
  DWG_AEC_TYPE_AECDbDispRepWallPlan100,
  DWG_AEC_TYPE_AECDbDispRepWallPlan50,
  DWG_AEC_TYPE_AECDbDispRepWallRcp,
  DWG_AEC_TYPE_AECDbDispRepWallSchem,
  DWG_AEC_TYPE_AECDbDispRepWallXSection,
  DWG_AEC_TYPE_AECDbDispRepWindow,
  DWG_AEC_TYPE_AECDbDispRepWindowAssembly,
  DWG_AEC_TYPE_AECDbDispRepWindowAssemblyModel,
  DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan,
  DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan100,
  DWG_AEC_TYPE_AECDbDispRepWindowAssemblyPlan50,
  DWG_AEC_TYPE_AECDbDispRepWindowAssemblySillPlan,
  DWG_AEC_TYPE_AECDbDispRepWindowAssemblyXSection,
  DWG_AEC_TYPE_AECDbDispRepWindowElev,
  DWG_AEC_TYPE_AECDbDispRepWindowModel,
  DWG_AEC_TYPE_AECDbDispRepWindowNominal,
  DWG_AEC_TYPE_AECDbDispRepWindowPlan,
  DWG_AEC_TYPE_AECDbDispRepWindowPlan100,
  DWG_AEC_TYPE_AECDbDispRepWindowPlan50,
  DWG_AEC_TYPE_AECDbDispRepWindowRcp,
  DWG_AEC_TYPE_AECDbDispRepWindowSillPlan,
  DWG_AEC_TYPE_AECDbDispRepWindowXSection,
  DWG_AEC_TYPE_AECDbDispRepZone,
  DWG_AEC_TYPE_AECDbDispRepZonePlan100,
  DWG_AEC_TYPE_AECDbDispRepZonePlan50,
  DWG_AEC_TYPE_AECDbDisplayTheme,
  DWG_AEC_TYPE_AECDbDisplayThemeStyle,
  DWG_AEC_TYPE_AECDbDoor,
  DWG_AEC_TYPE_AECDbDoorStyle,
  DWG_AEC_TYPE_AECDbEndcapStyle,
  DWG_AEC_TYPE_AECDbEntRef,
  DWG_AEC_TYPE_AECDbEntity,
  DWG_AEC_TYPE_AECDbGeo,
  DWG_AEC_TYPE_AECDbGridAssembly,
  DWG_AEC_TYPE_AECDbGridAssemblyStyle,
  DWG_AEC_TYPE_AECDbLayerKeyStyle,
  DWG_AEC_TYPE_AECDbLayoutCurve,
  DWG_AEC_TYPE_AECDbLayoutGrid2d,
  DWG_AEC_TYPE_AECDbLayoutGrid3d,
  DWG_AEC_TYPE_AECDbLayoutTool,
  DWG_AEC_TYPE_AECDbListDefinition,
  DWG_AEC_TYPE_AECDbListItem,
  DWG_AEC_TYPE_AECDbMaskBlockDef,
  DWG_AEC_TYPE_AECDbMaskBlockRef,
  DWG_AEC_TYPE_AECDbMassElem,
  DWG_AEC_TYPE_AECDbMassElemStyle,
  DWG_AEC_TYPE_AECDbMassGroup,
  DWG_AEC_TYPE_AECDbMaterialDef,
  DWG_AEC_TYPE_AECDbMvBlockDef,
  DWG_AEC_TYPE_AECDbMvBlockRef,
  DWG_AEC_TYPE_AECDbMvBlockRefAnnoScaleContextData,
  DWG_AEC_TYPE_AECDbObject,
  DWG_AEC_TYPE_AECDbObjectGeometryVersionContainer,
  DWG_AEC_TYPE_AECDbObjectIdNotificationData,
  DWG_AEC_TYPE_AECDbOpenFiller,
  DWG_AEC_TYPE_AECDbOpening,
  DWG_AEC_TYPE_AECDbOpeningBase,
  DWG_AEC_TYPE_AECDbOpeningEndcapStyle,
  DWG_AEC_TYPE_AECDbPoint,
  DWG_AEC_TYPE_AECDbPolygon,
  DWG_AEC_TYPE_AECDbPolygonStyle,
  DWG_AEC_TYPE_AECDbProfileDef,
  DWG_AEC_TYPE_AECDbPropSetOverrideContainer,
  DWG_AEC_TYPE_AECDbPropertySet,
  DWG_AEC_TYPE_AECDbPropertySetDef,
  DWG_AEC_TYPE_AECDbRailing,
  DWG_AEC_TYPE_AECDbRailingStyle,
  DWG_AEC_TYPE_AECDbRefDoc,
  DWG_AEC_TYPE_AECDbRoof,
  DWG_AEC_TYPE_AECDbRoofSlab,
  DWG_AEC_TYPE_AECDbRoofSlabEdgeStyle,
  DWG_AEC_TYPE_AECDbRoofSlabStyle,
  DWG_AEC_TYPE_AECDbScheduleDataFormat,
  DWG_AEC_TYPE_AECDbScheduleTable,
  DWG_AEC_TYPE_AECDbScheduleTableStyle,
  DWG_AEC_TYPE_AECDbSlab,
  DWG_AEC_TYPE_AECDbSlabBase,
  DWG_AEC_TYPE_AECDbSlabEdgeStyle,
  DWG_AEC_TYPE_AECDbSlabStyle,
  DWG_AEC_TYPE_AECDbSlice,
  DWG_AEC_TYPE_AECDbSpace,
  DWG_AEC_TYPE_AECDbSpaceBoundary,
  DWG_AEC_TYPE_AECDbSpaceModifier,
  DWG_AEC_TYPE_AECDbSpaceStyle,
  DWG_AEC_TYPE_AECDbStair,
  DWG_AEC_TYPE_AECDbStairStyle,
  DWG_AEC_TYPE_AECDbStairWinderStyle,
  DWG_AEC_TYPE_AECDbStairWinderType,
  DWG_AEC_TYPE_AECDbStairWinderTypeBalanced,
  DWG_AEC_TYPE_AECDbStairWinderTypeManual,
  DWG_AEC_TYPE_AECDbStairWinderTypeSinglePoint,
  DWG_AEC_TYPE_AECDbStdSizeOpeningList,
  DWG_AEC_TYPE_AECDbTextNote,
  DWG_AEC_TYPE_AECDbVars,
  DWG_AEC_TYPE_AECDbVarsArchBase,
  DWG_AEC_TYPE_AECDbVarsDwgSetup,
  DWG_AEC_TYPE_AECDbVarsMunich,
  DWG_AEC_TYPE_AECDbVolumeLayoutTool,
  DWG_AEC_TYPE_AECDbWall,
  DWG_AEC_TYPE_AECDbWallModStyle,
  DWG_AEC_TYPE_AECDbWallStyle,
  DWG_AEC_TYPE_AECDbWindow,
  DWG_AEC_TYPE_AECDbWindowAssembly,
  DWG_AEC_TYPE_AECDbWindowAssemblyStyle,
  DWG_AEC_TYPE_AECDbWindowStyle,
  DWG_AEC_TYPE_AECDbZone,
  DWG_AEC_TYPE_AECDbZoneDef,
  DWG_AEC_TYPE_AECDbZoneStyle,
  DWG_AEC_TYPE_AECDimensionOverride,
  DWG_AEC_TYPE_AECDimensionOverrideData,
  DWG_AEC_TYPE_AECDimensionOverrideDataOffset,
  DWG_AEC_TYPE_AECDimensionOverrideDataTargetExtLinePositions,
  DWG_AEC_TYPE_AECDimensionOverrideDataText,
  DWG_AEC_TYPE_AECDimensionOverrideDataVisibility,
  DWG_AEC_TYPE_AECDimensionOverrideDimTarget,
  DWG_AEC_TYPE_AECDimensionOverrideExtLine,
  DWG_AEC_TYPE_AECDimensionOverrideKeyDimTarget,
  DWG_AEC_TYPE_AECDimensionOverrideKeyDimTargetComponents,
  DWG_AEC_TYPE_AECDimensionOverrideKeyExtensionLine,
  DWG_AEC_TYPE_AECDimensionOverrideKeyLogical,
  DWG_AEC_TYPE_AECDimensionOverrideKeySegment,
  DWG_AEC_TYPE_AECDimensionOverrideKeySegmentAtIndex,
  DWG_AEC_TYPE_AECDimensionOverrideSegment,
  DWG_AEC_TYPE_AECDispComp,
  DWG_AEC_TYPE_AECDispComp2dSection,
  DWG_AEC_TYPE_AECDispCompEnt,
  DWG_AEC_TYPE_AECDispCompGaCustom,
  DWG_AEC_TYPE_AECDispCompHatch,
  DWG_AEC_TYPE_AECDisplayThemeCellFormat,
  DWG_AEC_TYPE_AECDisplayThemeComponentBase,
  DWG_AEC_TYPE_AECDisplayThemeRuleBase,
  DWG_AEC_TYPE_AECDisplayThemeScheduleDataRule,
  DWG_AEC_TYPE_AECDoorMuntinsBlock,
  DWG_AEC_TYPE_AECEdgeJointConnection,
  DWG_AEC_TYPE_AECFormulaData,
  DWG_AEC_TYPE_AECFormulaDataProp,
  DWG_AEC_TYPE_AECFormulaDataQuantity,
  DWG_AEC_TYPE_AECFreeformSpaceSurface,
  DWG_AEC_TYPE_AECFreeformSpaceSurfaceComponent,
  DWG_AEC_TYPE_AECFreeformSpaceSurfaceCurved,
  DWG_AEC_TYPE_AECFreeformSpaceSurfaceCylinder,
  DWG_AEC_TYPE_AECFreeformSpaceSurfacePlane,
  DWG_AEC_TYPE_AECGaCleanup,
  DWG_AEC_TYPE_AECGaCleanupButt,
  DWG_AEC_TYPE_AECGaCleanupMitreDouble,
  DWG_AEC_TYPE_AECGaCleanupMitreSingle,
  DWG_AEC_TYPE_AECGaComponentSet,
  DWG_AEC_TYPE_AECGaCustomBlock,
  DWG_AEC_TYPE_AECGaInterference,
  DWG_AEC_TYPE_AECGeCompCurve2d,
  DWG_AEC_TYPE_AECGeCompSegment,
  DWG_AEC_TYPE_AECGeCustomAssemblyDef,
  DWG_AEC_TYPE_AECGeCustomGrid,
  DWG_AEC_TYPE_AECGeCustomGridSegment,
  DWG_AEC_TYPE_AECGeGridAssemblyDef,
  DWG_AEC_TYPE_AECGeGridUV,
  DWG_AEC_TYPE_AECGeGridUVRadial,
  DWG_AEC_TYPE_AECGeGridUVRect,
  DWG_AEC_TYPE_AECGeGridUVW,
  DWG_AEC_TYPE_AECGeGridUVWRect,
  DWG_AEC_TYPE_AECGeNestedGridDef,
  DWG_AEC_TYPE_AECGeNestedGridDivision,
  DWG_AEC_TYPE_AECGeNestedGridDivisionByBaseHeights,
  DWG_AEC_TYPE_AECGeNestedGridDivisionByRise,
  DWG_AEC_TYPE_AECGeNestedGridDivisionDivideBy,
  DWG_AEC_TYPE_AECGeNestedGridDivisionManual,
  DWG_AEC_TYPE_AECGeNestedGridDivisionManualEdgeDef,
  DWG_AEC_TYPE_AECGeNestedGridDivisionPline,
  DWG_AEC_TYPE_AECGeNestedGridDivisionRepeat,
  DWG_AEC_TYPE_AECGeNestedGridEdgeDef,
  DWG_AEC_TYPE_AECGeNestedGridInfillArch,
  DWG_AEC_TYPE_AECGeNestedGridInfillDef,
  DWG_AEC_TYPE_AECGeNestedGridSegment,
  DWG_AEC_TYPE_AECGeNgCellAssignment,
  DWG_AEC_TYPE_AECGeNgCellMergeData,
  DWG_AEC_TYPE_AECGeNgCellOverride,
  DWG_AEC_TYPE_AECGeNgDivisionOverride,
  DWG_AEC_TYPE_AECGeNgEdgeAssignment,
  DWG_AEC_TYPE_AECGeNgEdgeOverride,
  DWG_AEC_TYPE_AECGeNgEdgeProfileOverride,
  DWG_AEC_TYPE_AECGePolyline2d,
  DWG_AEC_TYPE_AECGeProfile,
  DWG_AEC_TYPE_AECGeRing,
  DWG_AEC_TYPE_AECGeRoofBody,
  DWG_AEC_TYPE_AECGeRoofFace,
  DWG_AEC_TYPE_AECGeRoofLine,
  DWG_AEC_TYPE_AECGeRoofProfile,
  DWG_AEC_TYPE_AECGeRoofSegment,
  DWG_AEC_TYPE_AECGeRoofSolution,
  DWG_AEC_TYPE_AECGeSegment2d,
  DWG_AEC_TYPE_AECGeSlabEdge,
  DWG_AEC_TYPE_AECGeSlabFace,
  DWG_AEC_TYPE_AECGeSlabLoop,
  DWG_AEC_TYPE_AECGeometryVersionContainer,
  DWG_AEC_TYPE_AECGraphicsStorage,
  DWG_AEC_TYPE_AECGridAssemblyCell,
  DWG_AEC_TYPE_AECGridAssemblyEdge,
  DWG_AEC_TYPE_AECImp2dSection,
  DWG_AEC_TYPE_AECImp2dSectionStyle,
  DWG_AEC_TYPE_AECImp2dSectionUnkSubObj,
  DWG_AEC_TYPE_AECImpAnchor,
  DWG_AEC_TYPE_AECImpAnchorBubToColumnGrid,
  DWG_AEC_TYPE_AECImpAnchorEntToCurve,
  DWG_AEC_TYPE_AECImpAnchorEntToEnt,
  DWG_AEC_TYPE_AECImpAnchorEntToGridAssembly,
  DWG_AEC_TYPE_AECImpAnchorEntToLayoutCell,
  DWG_AEC_TYPE_AECImpAnchorEntToLayoutNode,
  DWG_AEC_TYPE_AECImpAnchorEntToLayoutVolume,
  DWG_AEC_TYPE_AECImpAnchorEntToSpaceBoundary,
  DWG_AEC_TYPE_AECImpAnchorEntToStairLanding,
  DWG_AEC_TYPE_AECImpAnchorEntToWall,
  DWG_AEC_TYPE_AECImpAnchorExtendedTagToEnt,
  DWG_AEC_TYPE_AECImpAnchorFreeRailingToStair,
  DWG_AEC_TYPE_AECImpAnchorLeadEntToNode,
  DWG_AEC_TYPE_AECImpAnchorMVBToUCS,
  DWG_AEC_TYPE_AECImpAnchorOpeningBaseToWall,
  DWG_AEC_TYPE_AECImpAnchorPointToEnt,
  DWG_AEC_TYPE_AECImpAnchorRailing,
  DWG_AEC_TYPE_AECImpAnchorRailingToObjects,
  DWG_AEC_TYPE_AECImpAnchorRailingToStair,
  DWG_AEC_TYPE_AECImpAnchorTagToEnt,
  DWG_AEC_TYPE_AECImpAnchorToNRef,
  DWG_AEC_TYPE_AECImpAnchorToRef,
  DWG_AEC_TYPE_AECImpAnchorWinAssemblyToWall,
  DWG_AEC_TYPE_AECImpArea,
  DWG_AEC_TYPE_AECImpAreaGroup,
  DWG_AEC_TYPE_AECImpAreaGroupDef,
  DWG_AEC_TYPE_AECImpAreaGroupDefNode,
  DWG_AEC_TYPE_AECImpAreaGroupStyle,
  DWG_AEC_TYPE_AECImpAreaModifier,
  DWG_AEC_TYPE_AECImpAreaProposalNames,
  DWG_AEC_TYPE_AECImpAreaStyle,
  DWG_AEC_TYPE_AECImpArray,
  DWG_AEC_TYPE_AECImpAssociativeDimensionChain,
  DWG_AEC_TYPE_AECImpBlockRef,
  DWG_AEC_TYPE_AECImpBlockRefPathDictRec,
  DWG_AEC_TYPE_AECImpBody,
  DWG_AEC_TYPE_AECImpCamera,
  DWG_AEC_TYPE_AECImpCellLayoutTool,
  DWG_AEC_TYPE_AECImpClassificationDef,
  DWG_AEC_TYPE_AECImpClassificationSystemDef,
  DWG_AEC_TYPE_AECImpCleanupGroupDef,
  DWG_AEC_TYPE_AECImpClipVol,
  DWG_AEC_TYPE_AECImpClipVolRes,
  DWG_AEC_TYPE_AECImpCurtainWallLayout,
  DWG_AEC_TYPE_AECImpCurtainWallLayoutStyle,
  DWG_AEC_TYPE_AECImpCurtainWallUnit,
  DWG_AEC_TYPE_AECImpCurtainWallUnitStyle,
  DWG_AEC_TYPE_AECImpDcContent,
  DWG_AEC_TYPE_AECImpDictRecord,
  DWG_AEC_TYPE_AECImpDimensionChain,
  DWG_AEC_TYPE_AECImpDimensionGroup,
  DWG_AEC_TYPE_AECImpDimensionStyle,
  DWG_AEC_TYPE_AECImpDispRepConfig,
  DWG_AEC_TYPE_AECImpDispRepSet,
  DWG_AEC_TYPE_AECImpDisplayTheme,
  DWG_AEC_TYPE_AECImpDisplayThemeStyle,
  DWG_AEC_TYPE_AECImpDoor,
  DWG_AEC_TYPE_AECImpDoorStyle,
  DWG_AEC_TYPE_AECImpEndcapStyle,
  DWG_AEC_TYPE_AECImpEnt,
  DWG_AEC_TYPE_AECImpEntRef,
  DWG_AEC_TYPE_AECImpGeo,
  DWG_AEC_TYPE_AECImpGridAssembly,
  DWG_AEC_TYPE_AECImpGridAssemblyStyle,
  DWG_AEC_TYPE_AECImpLayerKeyStyle,
  DWG_AEC_TYPE_AECImpLayoutCurve,
  DWG_AEC_TYPE_AECImpLayoutGrid2d,
  DWG_AEC_TYPE_AECImpLayoutGrid3d,
  DWG_AEC_TYPE_AECImpLayoutTool,
  DWG_AEC_TYPE_AECImpListDefinition,
  DWG_AEC_TYPE_AECImpMaskBlockDef,
  DWG_AEC_TYPE_AECImpMaskBlockRef,
  DWG_AEC_TYPE_AECImpMassElem,
  DWG_AEC_TYPE_AECImpMassElemArch,
  DWG_AEC_TYPE_AECImpMassElemBRep,
  DWG_AEC_TYPE_AECImpMassElemBarrelVault,
  DWG_AEC_TYPE_AECImpMassElemBox,
  DWG_AEC_TYPE_AECImpMassElemCone,
  DWG_AEC_TYPE_AECImpMassElemCylinder,
  DWG_AEC_TYPE_AECImpMassElemDome,
  DWG_AEC_TYPE_AECImpMassElemDoric,
  DWG_AEC_TYPE_AECImpMassElemExtrusion,
  DWG_AEC_TYPE_AECImpMassElemGable,
  DWG_AEC_TYPE_AECImpMassElemIsoc,
  DWG_AEC_TYPE_AECImpMassElemPyramid,
  DWG_AEC_TYPE_AECImpMassElemRevolution,
  DWG_AEC_TYPE_AECImpMassElemRightTriangle,
  DWG_AEC_TYPE_AECImpMassElemSphere,
  DWG_AEC_TYPE_AECImpMassElemStyle,
  DWG_AEC_TYPE_AECImpMassGroup,
  DWG_AEC_TYPE_AECImpMaterialDef,
  DWG_AEC_TYPE_AECImpMvBlockDef,
  DWG_AEC_TYPE_AECImpMvBlockRef,
  DWG_AEC_TYPE_AECImpObj,
  DWG_AEC_TYPE_AECImpOpenFiller,
  DWG_AEC_TYPE_AECImpOpening,
  DWG_AEC_TYPE_AECImpOpeningBase,
  DWG_AEC_TYPE_AECImpOpeningEndcapStyle,
  DWG_AEC_TYPE_AECImpPoint,
  DWG_AEC_TYPE_AECImpPolygon,
  DWG_AEC_TYPE_AECImpPolygonStyle,
  DWG_AEC_TYPE_AECImpProfileDef,
  DWG_AEC_TYPE_AECImpPropSetOverrideContainer,
  DWG_AEC_TYPE_AECImpPropertySet,
  DWG_AEC_TYPE_AECImpPropertySetDef,
  DWG_AEC_TYPE_AECImpRail,
  DWG_AEC_TYPE_AECImpRailing,
  DWG_AEC_TYPE_AECImpRailingPostDef,
  DWG_AEC_TYPE_AECImpRailingStyle,
  DWG_AEC_TYPE_AECImpRailingVerticalCompMassing,
  DWG_AEC_TYPE_AECImpRailingVerticalComponent,
  DWG_AEC_TYPE_AECImpRoof,
  DWG_AEC_TYPE_AECImpScheduleDataFormat,
  DWG_AEC_TYPE_AECImpScheduleTable,
  DWG_AEC_TYPE_AECImpScheduleTableStyle,
  DWG_AEC_TYPE_AECImpSlab,
  DWG_AEC_TYPE_AECImpSlabEdgeStyle,
  DWG_AEC_TYPE_AECImpSlabStyle,
  DWG_AEC_TYPE_AECImpSlice,
  DWG_AEC_TYPE_AECImpSpace,
  DWG_AEC_TYPE_AECImpSpace2d,
  DWG_AEC_TYPE_AECImpSpaceBoundary,
  DWG_AEC_TYPE_AECImpSpaceExtrusion,
  DWG_AEC_TYPE_AECImpSpaceFreeform,
  DWG_AEC_TYPE_AECImpSpaceModifier,
  DWG_AEC_TYPE_AECImpSpaceProfileBased,
  DWG_AEC_TYPE_AECImpSpaceStyle,
  DWG_AEC_TYPE_AECImpStair,
  DWG_AEC_TYPE_AECImpStairCalculatorData,
  DWG_AEC_TYPE_AECImpStairCalculatorLimits,
  DWG_AEC_TYPE_AECImpStairComponent,
  DWG_AEC_TYPE_AECImpStairCustomComponent,
  DWG_AEC_TYPE_AECImpStairFlight,
  DWG_AEC_TYPE_AECImpStairFlightArc,
  DWG_AEC_TYPE_AECImpStairFlightLinear,
  DWG_AEC_TYPE_AECImpStairStyle,
  DWG_AEC_TYPE_AECImpStairTurn,
  DWG_AEC_TYPE_AECImpStdSizeOpeningList,
  DWG_AEC_TYPE_AECImpTree,
  DWG_AEC_TYPE_AECImpVolumeLayoutTool,
  DWG_AEC_TYPE_AECImpWall,
  DWG_AEC_TYPE_AECImpWallArc,
  DWG_AEC_TYPE_AECImpWallLinear,
  DWG_AEC_TYPE_AECImpWallModStyle,
  DWG_AEC_TYPE_AECImpWallStyle,
  DWG_AEC_TYPE_AECImpWindow,
  DWG_AEC_TYPE_AECImpWindowAssembly,
  DWG_AEC_TYPE_AECImpWindowAssemblyStyle,
  DWG_AEC_TYPE_AECImpWindowStyle,
  DWG_AEC_TYPE_AECImpZone,
  DWG_AEC_TYPE_AECImpZoneDef,
  DWG_AEC_TYPE_AECImpZoneDefNode,
  DWG_AEC_TYPE_AECImpZoneStyle,
  DWG_AEC_TYPE_AECIndexSpecifier,
  DWG_AEC_TYPE_AECIndexSpecifierBoundaryEdge,
  DWG_AEC_TYPE_AECIndexSpecifierExplicit,
  DWG_AEC_TYPE_AECIndexSpecifierLocation,
  DWG_AEC_TYPE_AECInstanceBasedValue,
  DWG_AEC_TYPE_AECInterferenceEntityData,
  DWG_AEC_TYPE_AECInterferenceEntityProfileData,
  DWG_AEC_TYPE_AECLayerKeyDefinition,
  DWG_AEC_TYPE_AECLayoutCell,
  DWG_AEC_TYPE_AECLayoutCurveNode,
  DWG_AEC_TYPE_AECLayoutGrid2dCell,
  DWG_AEC_TYPE_AECLayoutGrid2dNode,
  DWG_AEC_TYPE_AECLayoutGrid3dCell,
  DWG_AEC_TYPE_AECLayoutGrid3dNode,
  DWG_AEC_TYPE_AECLayoutGrid3dVolume,
  DWG_AEC_TYPE_AECLayoutNode,
  DWG_AEC_TYPE_AECLayoutVolume,
  DWG_AEC_TYPE_AECLineWorkComponent,
  DWG_AEC_TYPE_AECLineWorkRule,
  DWG_AEC_TYPE_AECMuntinsBlock,
  DWG_AEC_TYPE_AECMvBlockAttribute,
  DWG_AEC_TYPE_AECMvBlockDispRepDef,
  DWG_AEC_TYPE_AECMvBlockViewDefinition,
  DWG_AEC_TYPE_AECMvBlockViewInstance,
  DWG_AEC_TYPE_AECOverride,
  DWG_AEC_TYPE_AECOverrideCalculationModifier,
  DWG_AEC_TYPE_AECOverrideCanBoundSpaces,
  DWG_AEC_TYPE_AECOverrideDispProps,
  DWG_AEC_TYPE_AECOverrideHatchAlignment,
  DWG_AEC_TYPE_AECOverrideMask,
  DWG_AEC_TYPE_AECOverrideMaterialAssignment,
  DWG_AEC_TYPE_AECOverrideScheduleDataLocation,
  DWG_AEC_TYPE_AECProperty,
  DWG_AEC_TYPE_AECPropertyDef,
  DWG_AEC_TYPE_AECPropertyDefAnchor,
  DWG_AEC_TYPE_AECPropertyDefClassification,
  DWG_AEC_TYPE_AECPropertyDefFormula,
  DWG_AEC_TYPE_AECPropertyDefGraphic,
  DWG_AEC_TYPE_AECPropertyDefLocation,
  DWG_AEC_TYPE_AECPropertyDefMaterial,
  DWG_AEC_TYPE_AECPropertyDefProject,
  DWG_AEC_TYPE_AECRailing,
  DWG_AEC_TYPE_AECRailingHeightInfo,
  DWG_AEC_TYPE_AECRailingLowerProfile,
  DWG_AEC_TYPE_AECRailingPost,
  DWG_AEC_TYPE_AECRailingVerticalComponent,
  DWG_AEC_TYPE_AECRoofComp,
  DWG_AEC_TYPE_AECSDbDispPropsMember,
  DWG_AEC_TYPE_AECSDbDispPropsMemberLogical,
  DWG_AEC_TYPE_AECSDbDispPropsMemberPlan,
  DWG_AEC_TYPE_AECSDbDispPropsMemberPlanSketch,
  DWG_AEC_TYPE_AECSDbDispPropsMemberProjected,
  DWG_AEC_TYPE_AECSDbDispRepMember,
  DWG_AEC_TYPE_AECSDbDispRepMemberElevationDesign,
  DWG_AEC_TYPE_AECSDbDispRepMemberElevationDetail,
  DWG_AEC_TYPE_AECSDbDispRepMemberLogical,
  DWG_AEC_TYPE_AECSDbDispRepMemberModel,
  DWG_AEC_TYPE_AECSDbDispRepMemberModelDesign,
  DWG_AEC_TYPE_AECSDbDispRepMemberModelDetail,
  DWG_AEC_TYPE_AECSDbDispRepMemberPlan,
  DWG_AEC_TYPE_AECSDbDispRepMemberPlan100,
  DWG_AEC_TYPE_AECSDbDispRepMemberPlan50,
  DWG_AEC_TYPE_AECSDbDispRepMemberPlanDesign,
  DWG_AEC_TYPE_AECSDbDispRepMemberPlanDetail,
  DWG_AEC_TYPE_AECSDbDispRepMemberPlanSketch,
  DWG_AEC_TYPE_AECSDbDispRepMemberProjected,
  DWG_AEC_TYPE_AECSDbMember,
  DWG_AEC_TYPE_AECSDbMemberNodeShape,
  DWG_AEC_TYPE_AECSDbMemberStyle,
  DWG_AEC_TYPE_AECSDbVarsStructureBase,
  DWG_AEC_TYPE_AECSImpMember,
  DWG_AEC_TYPE_AECSImpMemberNodeShape,
  DWG_AEC_TYPE_AECSImpMemberStyle,
  DWG_AEC_TYPE_AECSMemberBodyModifier,
  DWG_AEC_TYPE_AECSMemberComponent,
  DWG_AEC_TYPE_AECSMemberInterference,
  DWG_AEC_TYPE_AECSMemberNodeComponent,
  DWG_AEC_TYPE_AECSMemberNodeId,
  DWG_AEC_TYPE_AECSMemberNodeShapeDef,
  DWG_AEC_TYPE_AECSTrimPlane,
  DWG_AEC_TYPE_AECScheduleTableCellFormat,
  DWG_AEC_TYPE_AECScheduleTableCellFormatOverride,
  DWG_AEC_TYPE_AECScheduleTableSorting,
  DWG_AEC_TYPE_AECScheduleTableStyleColumn,
  DWG_AEC_TYPE_AECScheduleTableStyleHeaderNode,
  DWG_AEC_TYPE_AECScheduleTableStyleHeaderTree,
  DWG_AEC_TYPE_AECScheduleTableStyleHeaderTreeNode,
  DWG_AEC_TYPE_AECSectionSegment,
  DWG_AEC_TYPE_AECSectionVertex,
  DWG_AEC_TYPE_AECSlabCustomGeometry,
  DWG_AEC_TYPE_AECSlabCustomGeometryBody,
  DWG_AEC_TYPE_AECSlabInterference,
  DWG_AEC_TYPE_AECSlabStyleComp,
  DWG_AEC_TYPE_AECSlabStyleCompInstanceBasedValue,
  DWG_AEC_TYPE_AECSlabStyleCompPos,
  DWG_AEC_TYPE_AECSpaceEdge,
  DWG_AEC_TYPE_AECSpaceGraph,
  DWG_AEC_TYPE_AECSpaceJoint,
  DWG_AEC_TYPE_AECSpaceObject,
  DWG_AEC_TYPE_AECSpaceOverrideCalculationModifier,
  DWG_AEC_TYPE_AECSpaceSurface,
  DWG_AEC_TYPE_AECSpaceSurfaceComponent,
  DWG_AEC_TYPE_AECSpaceSurfaceData,
  DWG_AEC_TYPE_AECStairBodyModifier,
  DWG_AEC_TYPE_AECStairCalculatorData,
  DWG_AEC_TYPE_AECStairCalculatorLimits,
  DWG_AEC_TYPE_AECStairCompDef,
  DWG_AEC_TYPE_AECStairComponent,
  DWG_AEC_TYPE_AECStairCreator,
  DWG_AEC_TYPE_AECStairCreatorCustom,
  DWG_AEC_TYPE_AECStairCreatorMultiLanding,
  DWG_AEC_TYPE_AECStairCreatorSpiral,
  DWG_AEC_TYPE_AECStairCreatorUShaped,
  DWG_AEC_TYPE_AECStairCustomComponent,
  DWG_AEC_TYPE_AECStairCustomTreadDef,
  DWG_AEC_TYPE_AECStairFlight,
  DWG_AEC_TYPE_AECStairFlightSpan,
  DWG_AEC_TYPE_AECStairInterference,
  DWG_AEC_TYPE_AECStairStringerCompDef,
  DWG_AEC_TYPE_AECStairTurn,
  DWG_AEC_TYPE_AECStdSizeOpening,
  DWG_AEC_TYPE_AECStorageArc,
  DWG_AEC_TYPE_AECStorageFace,
  DWG_AEC_TYPE_AECStorageHatch,
  DWG_AEC_TYPE_AECStoragePline,
  DWG_AEC_TYPE_AECStoragePoint,
  DWG_AEC_TYPE_AECStorageShell,
  DWG_AEC_TYPE_AECSubObj,
  DWG_AEC_TYPE_AECUnitType,
  DWG_AEC_TYPE_AECUnitVar,
  DWG_AEC_TYPE_AECViewRelatedOverride,
  DWG_AEC_TYPE_AECWallCleanupRadiusOverride,
  DWG_AEC_TYPE_AECWallCompOverride,
  DWG_AEC_TYPE_AECWallCustomGeometry,
  DWG_AEC_TYPE_AECWallCustomGeometryBody,
  DWG_AEC_TYPE_AECWallCustomGeometrySweep,
  DWG_AEC_TYPE_AECWallCutLine,
  DWG_AEC_TYPE_AECWallCutLineAnchor,
  DWG_AEC_TYPE_AECWallElev,
  DWG_AEC_TYPE_AECWallInterference,
  DWG_AEC_TYPE_AECWallMergeInfo,
  DWG_AEC_TYPE_AECWallModifier,
  DWG_AEC_TYPE_AECWallStyleComp,
  DWG_AEC_TYPE_AECWallStyleCompPos,
  DWG_AEC_TYPE_AECWallStyleEndcapOverride,
  DWG_AEC_TYPE_AECWallStyleOverride,
  DWG_AEC_TYPE_AECWallStylePriorityOverride,
  DWG_AEC_TYPE_AECWindowMuntinsBlock,
  DWG_AEC_TYPE_AECZoneDefNode,
  DWG_AEC_TYPE_AECZoneInterferenceData,
  DWG_AEC_TYPE_AEC_OdGeCurve2d,
  DWG_AEC_TYPE_AEC_OdGeCurve3d,
  DWG_AEC_TYPE_AecCvViewSection,
  DWG_AEC_TYPE_MAX
} Dwg_AEC_Type;

/* An owned implementation object of any registered AEC class.
   With has_classid the class is the registered classid, else the classname.
   Members of a fixed class have neither. */
typedef struct _dwg_AEC_ImpObj
{
  BITCODE_B is_set;
  BITCODE_B has_classid;
  BITCODE_BS classid;
  BITCODE_T classname;
  Dwg_AEC_Type type;
  void *obj; /* Dwg_AEC... by type */
} Dwg_AEC_ImpObj;

/* AECECS or OdGeMatrix3d */
typedef struct _dwg_AEC_ECS
{
  BITCODE_3BD origin;
  BITCODE_3BD xdir;
  BITCODE_3BD ydir;
  BITCODE_3BD zdir;
} Dwg_AEC_ECS;

/* OdGePlane */
typedef struct _dwg_AEC_Plane
{
  BITCODE_B flag;
  BITCODE_3BD origin;
  BITCODE_3BD uaxis;
  BITCODE_3BD vaxis;
} Dwg_AEC_Plane;

/* AECQueryInfo */
typedef struct _dwg_AEC_QueryInfo
{
  BITCODE_T classname;
  BITCODE_T queryname;
  BITCODE_BL index;
  BITCODE_T propertyname;
} Dwg_AEC_QueryInfo;

/* AcAecBinRecord, BINRECORD (AecBase.tx) */
typedef struct _dwg_ACAECBinRecord
{
  BITCODE_BL unknown_20;
  BITCODE_BL num_bytes;
  BITCODE_BS unknown_28;
  BITCODE_TF data;
} Dwg_ACAECBinRecord;

/* AecImpObj, imp class 88 (AecBase.tx) */
typedef struct _dwg_AECImpObj
{
  BITCODE_BS version;
  BITCODE_T name;
} Dwg_AECImpObj;

/* Aec2dSectionHatchRegion, imp class 148 (AecBase.tx) */
typedef struct _dwg_AEC2dSectionHatchRegion
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL index;
  BITCODE_BL apply_to;
  Dwg_AEC_ImpObj boundary; /* AECGeProfile */
  BITCODE_BL num_materials;
  BITCODE_H *materials;
} Dwg_AEC2dSectionHatchRegion;

/* AecImpArray, imp class 45 (AecBase.tx) */
typedef struct _dwg_AECImpArray
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_items;
  Dwg_AEC_ImpObj *items;
} Dwg_AECImpArray;

/* Aec2dSectionSegmentGroup, imp class 149 (AecBase.tx) */
typedef struct _dwg_AEC2dSectionSegmentGroup
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H material;
  Dwg_AECImpArray array_40;
  Dwg_AECImpArray array_80;
  Dwg_AECImpArray array_c0;
} Dwg_AEC2dSectionSegmentGroup;

/* AecAbstractTreeNode (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECAbstractTreeNode
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECImpArray children;
} Dwg_AECAbstractTreeNode;

/* AecAbstractTreeNodeSpace (AecArchBase.tx) */
typedef struct _dwg_AECAbstractTreeNodeSpace
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECImpArray array_38;
} Dwg_AECAbstractTreeNodeSpace;

/* AecAnchorToCurveX, imp class 0 (AecBase.tx) */
typedef struct _dwg_AECAnchorToCurveX
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD offset;
  BITCODE_BS from;
  BITCODE_BS to;
} Dwg_AECAnchorToCurveX;

/* AecAnchorToCurveY, imp class 1 (AecBase.tx) */
typedef struct _dwg_AECAnchorToCurveY
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD offset;
  BITCODE_BS from;
  BITCODE_BS to;
} Dwg_AECAnchorToCurveY;

/* AecAnchorToCurveZ, imp class 2 (AecBase.tx) */
typedef struct _dwg_AECAnchorToCurveZ
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD offset;
  BITCODE_BS to;
  BITCODE_BS from;
} Dwg_AECAnchorToCurveZ;

/* AecImpAreaGroupDefNode (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpAreaGroupDefNode
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_T description;
  BITCODE_BS unknown_48;
  BITCODE_BS may_include_area_groups;
  BITCODE_H proposal_names;
  BITCODE_H area_group_style;
  BITCODE_BL num_algorithms;
  BITCODE_T *algorithms;
  BITCODE_BL num_modifiers;
  BITCODE_H *modifiers;
} Dwg_AECImpAreaGroupDefNode;

/* AecAreaGroupDefNode, imp class 5508 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECAreaGroupDefNode
{
  Dwg_AECAbstractTreeNode base;
  BITCODE_BS version;
  Dwg_AECImpAreaGroupDefNode unknown_80;
} Dwg_AECAreaGroupDefNode;

/* AecAttribute (AecBase.tx) */
typedef struct _dwg_AECAttribute
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECAttribute;

/* AecAttributeAecId, imp class 183 (AecBase.tx) */
typedef struct _dwg_AECAttributeAecId
{
  Dwg_AECAttribute base;
  BITCODE_BS version;
  BITCODE_RC object_ref_type;
  BITCODE_H object_ref_target;
  BITCODE_H object_ref_target_h4;
  BITCODE_T object_ref_handle;
  BITCODE_H object_ref_target_h5;
  BITCODE_H object_ref_path;
  BITCODE_H object_ref_target_h4x;
  BITCODE_RC object_ref_flags;
  BITCODE_T object_ref_handle_x;
  BITCODE_H object_ref_path_x;
} Dwg_AECAttributeAecId;

/* AECAttributeUnknown1, imp class 197 (AecBase.tx) */
typedef struct _dwg_AECAttributeUnknown1
{
  Dwg_AECAttribute base;
  BITCODE_BS version;
  BITCODE_BL unknown_40;
} Dwg_AECAttributeUnknown1;

/* AecRailingVerticalComponent (AecArchBase.tx) */
typedef struct _dwg_AECRailingVerticalComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
} Dwg_AECRailingVerticalComponent;

/* AecBaluster, imp class 585 (AecArchBase.tx) */
typedef struct _dwg_AECBaluster
{
  Dwg_AECRailingVerticalComponent base;
  BITCODE_BS version;
} Dwg_AECBaluster;

typedef struct _dwg_AECBrepFacets_unknown_70s
{
  BITCODE_RC unknown_70;
} Dwg_AECBrepFacets_unknown_70s;

/* AecBrepFacets, imp class 3 (AecBase.tx) */
typedef struct _dwg_AECBrepFacets
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_vertices;
  BITCODE_3BD *vertices;
  BITCODE_BL num_face_data;
  BITCODE_BS *face_data;
  BITCODE_B unknown_68;
  BITCODE_BS num_unknown_70;
  Dwg_AECBrepFacets_unknown_70s *unknown_70s;
} Dwg_AECBrepFacets;

/* AecDbEntity, AEC_ENTITY (AecBase.tx) */
typedef struct _dwg_AECDbEntity
{
  BITCODE_BS version;
  Dwg_AEC_ImpObj imp;
  Dwg_AEC_ImpObj ext;
} Dwg_AECDbEntity;

/* AecDbGeo, AEC_GEO (AecBase.tx) */
typedef struct _dwg_AECDbGeo
{
  Dwg_AECDbEntity base;
  BITCODE_BS version;
} Dwg_AECDbGeo;

/* AecCivilBase, AECC_CONTOUR (AecCivilBase.tx) */
typedef struct _dwg_AECCDbContour
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECCDbContour;

/* AecDbObject, AEC_OBJECT (AecBase.tx) */
typedef struct _dwg_AECDbObject
{
  BITCODE_BS version;
  Dwg_AEC_ImpObj imp;
  Dwg_AEC_ImpObj ext;
} Dwg_AECDbObject;

/* AecDbDictRecord, AEC_DICT_RECORD (AecBase.tx) */
typedef struct _dwg_AECDbDictRecord
{
  Dwg_AECDbObject base;
  BITCODE_BS version;
} Dwg_AECDbDictRecord;

/* AecCivilBase, AECC_CONTOUR_STYLE (AecCivilBase.tx) */
typedef struct _dwg_AECCDbContourStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECCDbContourStyle;

/* AecCivilBase, AECC_POINT (AecCivilBase.tx) */
typedef struct _dwg_AECCDbPoint
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECCDbPoint;

/* AecDbDispRep, AEC_DISP_REP (AecBase.tx) */
typedef struct _dwg_AECDbDispRep
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
  BITCODE_B b70;
  BITCODE_H disp_props;
  BITCODE_T extended_name;
  BITCODE_B is_background;
} Dwg_AECDbDispRep;

/* AecCivilBase, AECC_CONTOURVIEW (AecCivilBase.tx) */
typedef struct _dwg_AECCDbViewContour
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECCDbViewContour;

/* AecCivilBase, AECC_POINTVIEW (AecCivilBase.tx) */
typedef struct _dwg_AECCDbViewPoint
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECCDbViewPoint;

typedef struct _dwg_AECGeometryVersionContainer_items
{
  BITCODE_RC reference_unknown_18;
  BITCODE_H reference_id;
  BITCODE_T reference_geometry_version;
} Dwg_AECGeometryVersionContainer_items;

/* AecGeometryVersionContainer, imp class 198 (AecBase.tx) */
typedef struct _dwg_AECGeometryVersionContainer
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_items;
  Dwg_AECGeometryVersionContainer_items *items;
} Dwg_AECGeometryVersionContainer;

/* AecImpEnt (AecBase.tx) */
typedef struct _dwg_AECImpEnt
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS unknown_38;
  BITCODE_RC flags;
  BITCODE_B unknown_3a;
  Dwg_AEC_ECS scaling_extents;
  Dwg_AEC_ImpObj unknown_48; /* AECClassificationArray */
  Dwg_AECGeometryVersionContainer geometry_version_container;
} Dwg_AECImpEnt;

/* AecImpGeo (AecBase.tx) */
typedef struct _dwg_AECImpGeo
{
  Dwg_AECImpEnt base;
  BITCODE_BS version;
  Dwg_AEC_ECS ecs;
  BITCODE_T unknown_d8;
  BITCODE_H h360;
} Dwg_AECImpGeo;

/* AeccImpContour (AecCivilBase.tx) */
typedef struct _dwg_AECCImpContour
{
  Dwg_AECImpGeo base;
  BITCODE_BS contour_version;
  BITCODE_B unknown_r20;
  BITCODE_BL is_closed;
  BITCODE_BD elevation;
  BITCODE_BL num_vertices;
  BITCODE_2RD *vertices;
  BITCODE_BL num_label_locations;
  BITCODE_3BD *label_locations;
  BITCODE_2RD unknown_118;
  BITCODE_2RD unknown_128;
  BITCODE_H contour_style;
  Dwg_AEC_ECS unknown_150;
} Dwg_AECCImpContour;

/* AecImpDictRecord, imp class 52 (AecBase.tx) */
typedef struct _dwg_AECImpDictRecord
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T description;
  Dwg_AEC_ImpObj classifications; /* AECClassificationArray */
  BITCODE_RC flags;
  BITCODE_BL num_classification_defs;
  BITCODE_H *classification_defs;
  BITCODE_BL num_classification_ids;
  BITCODE_H *classification_ids;
} Dwg_AECImpDictRecord;

/* AeccImpContourStyle (AecCivilBase.tx) */
typedef struct _dwg_AECCImpContourStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_T unknown_58;
  BITCODE_T unknown_60;
  BITCODE_T unknown_68;
  BITCODE_BD label_offset;
  BITCODE_BD line_width;
  BITCODE_BD text_height;
  BITCODE_BD unknown_88;
  BITCODE_BS text_color;
  BITCODE_BS unknown_92;
  BITCODE_BS unknown_94;
  BITCODE_BS contour_display;
  BITCODE_BS unknown_98;
  BITCODE_BS unknown_9a;
  BITCODE_BS is_break_contour_for_label;
  BITCODE_BL label_orientation;
  BITCODE_BL border_type;
  BITCODE_BL precision;
  BITCODE_BL smoothing_val;
  BITCODE_BL readability;
  BITCODE_BL unknown_b4;
} Dwg_AECCImpContourStyle;

/* AeccImpPoint (AecCivilBase.tx) */
typedef struct _dwg_AECCImpPoint
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_BL number;
  BITCODE_3BD unknown_f0;
  BITCODE_T unknown_108;
  BITCODE_T unknown_110;
  BITCODE_T unknown_118;
  BITCODE_B is_raw_description;
  BITCODE_T unknown_128;
  BITCODE_T unknown_130;
  BITCODE_T unknown_138;
  BITCODE_3BD unknown_140;
  BITCODE_B is_point_marker;
  BITCODE_B unknown_159;
  BITCODE_BS marker;
  BITCODE_BD marker_size;
  BITCODE_T unknown_168;
  BITCODE_BD text_size;
  BITCODE_B is_number_visible;
  BITCODE_B is_elevation_visible;
  BITCODE_B is_description_visible;
  BITCODE_BS number_color;
  BITCODE_BS elevation_color;
  BITCODE_BS descr_color;
  BITCODE_B is_auto_leader;
  BITCODE_BD text_rotation;
  BITCODE_B is_align_marker_with_text;
} Dwg_AECCImpPoint;

/* AecCivilBase, AECC_GRADEVIEW (AecCivilBase.tx) */
typedef struct _dwg_AECCViewGrade
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECCViewGrade;

/* AecClassificationArray (AecBase.tx) */
typedef struct _dwg_AECClassificationArray
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_vec_38;
  BITCODE_H *vec_38;
  BITCODE_BL num_vec_50;
  BITCODE_H *vec_50;
} Dwg_AECClassificationArray;

/* AecImpTree (AecBase.tx) */
typedef struct _dwg_AECImpTree
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_RC unknown_38;
  Dwg_AECImpArray array_40;
} Dwg_AECImpTree;

/* AecClassificationTree, imp class 187 (AecBase.tx) */
typedef struct _dwg_AECClassificationTree
{
  Dwg_AECImpTree base;
  BITCODE_BS version;
  BITCODE_H item;
  BITCODE_RC unknown_90;
} Dwg_AECClassificationTree;

/* AecContentBlock, imp class 505 (AecArchBase.tx) */
typedef struct _dwg_AECContentBlock
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T t2;
  BITCODE_BL bl90;
} Dwg_AECContentBlock;

/* AecDispComp (AecBase.tx) */
typedef struct _dwg_AECDispComp
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_B b70;
  BITCODE_B b71;
} Dwg_AECDispComp;

/* AecDispCompEnt, imp class 9 (AecBase.tx) */
typedef struct _dwg_AECDispCompEnt
{
  Dwg_AECDispComp base;
  BITCODE_BS version;
  BITCODE_B is_visible;
  BITCODE_H layer;
  BITCODE_CMC color;
  BITCODE_BS color_index;
  BITCODE_H linetype;
  BITCODE_BS line_weight;
  BITCODE_BD lt_scale;
  BITCODE_BS plot_style_name_type;
  BITCODE_H plot_style;
  BITCODE_BS unknown_a8;
  BITCODE_BL material_flags;
  BITCODE_T unknown_b0;
  BITCODE_BL layer_key_id;
} Dwg_AECDispCompEnt;

/* AecCustomOpeningBlock, imp class 500 (AecArchBase.tx) */
typedef struct _dwg_AECCustomOpeningBlock
{
  Dwg_AECDispCompEnt base;
  BITCODE_BS version;
  BITCODE_H block;
  BITCODE_BS x_position;
  BITCODE_3BD insertion_offset;
  BITCODE_RC display_option;
} Dwg_AECCustomOpeningBlock;

/* AecCustomDoorBlock, imp class 502 (AecArchBase.tx) */
typedef struct _dwg_AECCustomDoorBlock
{
  Dwg_AECCustomOpeningBlock base;
  BITCODE_BS version;
  BITCODE_RCd block_position;
  BITCODE_RCd single_index;
} Dwg_AECCustomDoorBlock;

/* AecLayoutNode (AecBase.tx) */
typedef struct _dwg_AECLayoutNode
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL bl90;
} Dwg_AECLayoutNode;

typedef struct _dwg_AECCustomGridNode_segments
{
  BITCODE_BL segment;
} Dwg_AECCustomGridNode_segments;

/* AecCustomGridNode, imp class 7 (AecBase.tx) */
typedef struct _dwg_AECCustomGridNode
{
  Dwg_AECLayoutNode base;
  BITCODE_BS version;
  BITCODE_BS type;
  BITCODE_BS num_segments;
  Dwg_AECCustomGridNode_segments *segments;
  BITCODE_BL num_params;
  BITCODE_BD *params;
  BITCODE_BL single_segment;
} Dwg_AECCustomGridNode;

typedef struct _dwg_AECCustomMemberBlock_unknown_110
{
  BITCODE_BL unknown_110_item;
} Dwg_AECCustomMemberBlock_unknown_110;

/* AecCustomMemberBlock, imp class 20003 (AecStructureBase.tx) */
typedef struct _dwg_AECCustomMemberBlock
{
  Dwg_AECDispCompEnt base;
  BITCODE_BS version;
  BITCODE_H block;
  BITCODE_BS position_flags;
  BITCODE_3BD insertion_offset;
  BITCODE_BD start_offset_x;
  BITCODE_BD end_offset_x;
  BITCODE_BD space_between;
  BITCODE_RC display_condition;
  BITCODE_RC operation_type;
  BITCODE_BS num_unknown_110;
  Dwg_AECCustomMemberBlock_unknown_110 *unknown_110;
} Dwg_AECCustomMemberBlock;

/* AecCustomOpenFillerBlock, imp class 501 (AecArchBase.tx) */
typedef struct _dwg_AECCustomOpenFillerBlock
{
  Dwg_AECCustomOpeningBlock base;
  BITCODE_BS version;
  BITCODE_RC block_position;
} Dwg_AECCustomOpenFillerBlock;

/* AecCustomRailingRepresentation (AecArchBase.tx) */
typedef struct _dwg_AECCustomRailingRepresentation
{
  Dwg_AECDispCompEnt base;
  BITCODE_BS version;
  BITCODE_BL x_position;
  BITCODE_BS is_baluster_component;
  BITCODE_RC attach_to;
  BITCODE_BS selection_start;
  BITCODE_BS selection_end;
  BITCODE_BD z_rotation;
} Dwg_AECCustomRailingRepresentation;

/* AecCustomRailingBlock, imp class 574 (AecArchBase.tx) */
typedef struct _dwg_AECCustomRailingBlock
{
  Dwg_AECCustomRailingRepresentation base;
  BITCODE_BS version;
  BITCODE_H block;
  BITCODE_3BD insertion_point;
} Dwg_AECCustomRailingBlock;

/* AecCustomRailingProfile, imp class 575 (AecArchBase.tx) */
typedef struct _dwg_AECCustomRailingProfile
{
  Dwg_AECCustomRailingRepresentation base;
  BITCODE_BS version;
  BITCODE_H profile;
  BITCODE_2RD insertion_point;
} Dwg_AECCustomRailingProfile;

/* AecCustomWindowBlock, imp class 503 (AecArchBase.tx) */
typedef struct _dwg_AECCustomWindowBlock
{
  Dwg_AECCustomOpeningBlock base;
  BITCODE_BS version;
  BITCODE_RCd block_position;
  BITCODE_RCd single_index;
} Dwg_AECCustomWindowBlock;

/* AecDb2dSection, AEC_2D_SECTION (AecBase.tx) */
typedef struct _dwg_AECDb2dSection
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDb2dSection;

/* AecDb2dSectionStyle, AEC_2DSECTION_STYLE (AecBase.tx) */
typedef struct _dwg_AECDb2dSectionStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDb2dSectionStyle;

/* AecDbAnchor, AEC_ANCHOR (AecBase.tx) */
typedef struct _dwg_AECDbAnchor
{
  Dwg_AECDbObject base;
  BITCODE_BS version;
} Dwg_AECDbAnchor;

/* AecDbAnchorToRef, AEC_ANCHOR_TO_REF (AecBase.tx) */
typedef struct _dwg_AECDbAnchorToRef
{
  Dwg_AECDbAnchor base;
  BITCODE_BS version;
} Dwg_AECDbAnchorToRef;

/* AecDbAnchorEntToLayoutNode, AEC_ANCHOR_ENT_TO_LAYOUT_NODE (AecBase.tx) */
typedef struct _dwg_AECDbAnchorEntToLayoutNode
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToLayoutNode;

/* AecDbAnchorLeadEntToNode, AEC_ANCHOR_LEAD_ENT_TO_NODE (AecBase.tx) */
typedef struct _dwg_AECDbAnchorLeadEntToNode
{
  Dwg_AECDbAnchorEntToLayoutNode base;
  BITCODE_BS version;
} Dwg_AECDbAnchorLeadEntToNode;

/* AecDbAnchorBubToColumnGrid, AEC_ANCHOR_BUB_TO_COLGRID (AecStructureBase.tx) */
typedef struct _dwg_AECDbAnchorBubToColumnGrid
{
  Dwg_AECDbAnchorLeadEntToNode base;
  BITCODE_BS version;
} Dwg_AECDbAnchorBubToColumnGrid;

/* AecDbAnchorEntToCurve, AEC_ANCHOR_ENT_TO_CURVE (AecBase.tx) */
typedef struct _dwg_AECDbAnchorEntToCurve
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToCurve;

/* AecDbAnchorEntToEnt, AEC_ANCHOR_ENT_TO_ENT (AecBase.tx) */
typedef struct _dwg_AECDbAnchorEntToEnt
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToEnt;

/* AecDbAnchorEntToGridAssembly, AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY (AecBase.tx) */
typedef struct _dwg_AECDbAnchorEntToGridAssembly
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToGridAssembly;

/* AecDbAnchorEntToLayoutCell, AEC_ANCHOR_ENT_TO_LAYOUT_CELL (AecBase.tx) */
typedef struct _dwg_AECDbAnchorEntToLayoutCell
{
  Dwg_AECDbAnchorEntToLayoutNode base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToLayoutCell;

/* AecDbAnchorEntToLayoutVolume, AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME (AecBase.tx) */
typedef struct _dwg_AECDbAnchorEntToLayoutVolume
{
  Dwg_AECDbAnchorEntToLayoutCell base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToLayoutVolume;

/* AecDbAnchorEntToStairLanding, AEC_ANCHOR_ENT_TO_STAIR_LANDING (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorEntToStairLanding
{
  Dwg_AECDbAnchorEntToCurve base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToStairLanding;

/* AecDbAnchorEntToWall, AEC_ANCHOR_ENT_TO_WALL (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorEntToWall
{
  Dwg_AECDbAnchorEntToCurve base;
  BITCODE_BS version;
} Dwg_AECDbAnchorEntToWall;

/* AecDbAnchorTagToEnt, AEC_ANCHOR_TAG_TO_ENT (AecScheduleData.tx) */
typedef struct _dwg_AECDbAnchorTagToEnt
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECDbAnchorTagToEnt;

/* AecDbAnchorExtendedTagToEnt, AEC_ANCHOR_EXTENDED_TAG_TO_ENT (AecScheduleData.tx) */
typedef struct _dwg_AECDbAnchorExtendedTagToEnt
{
  Dwg_AECDbAnchorTagToEnt base;
  BITCODE_BS version;
} Dwg_AECDbAnchorExtendedTagToEnt;

/* AecDbAnchorRailing, AEC_ANCHOR_RAILING (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorRailing
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECDbAnchorRailing;

/* AecDbAnchorFreeRailingToStair, AEC_ANCHOR_FREE_RAILING_TO_STAIR (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorFreeRailingToStair
{
  Dwg_AECDbAnchorRailing base;
  BITCODE_BS version;
} Dwg_AECDbAnchorFreeRailingToStair;

/* AecDbAnchorMVBToUCS, AEC_ANCHOR_MVB_TO_UCS (AecBase.tx) */
typedef struct _dwg_AECDbAnchorMVBToUCS
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
  BITCODE_B unknown_48;
  BITCODE_BD unknown_50;
} Dwg_AECDbAnchorMVBToUCS;

/* AecDbAnchorOpeningBaseToWall, AEC_ANCHOR_OPENINGBASE_TO_WALL (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorOpeningBaseToWall
{
  Dwg_AECDbAnchorEntToWall base;
  BITCODE_BS version;
} Dwg_AECDbAnchorOpeningBaseToWall;

/* AecDbAnchorPointToEnt, AEC_ANCHOR_POINT_TO_ENT (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbAnchorPointToEnt
{
  Dwg_AECDbAnchorEntToEnt base;
  BITCODE_BS version;
} Dwg_AECDbAnchorPointToEnt;

/* AecDbAnchorRailingToObjects, AEC_ANCHOR_FREE_RAILING_TO_STAIR (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorRailingToObjects
{
  Dwg_AECDbAnchorRailing base;
  BITCODE_BS version;
} Dwg_AECDbAnchorRailingToObjects;

/* AecDbAnchorRailingToStair, AEC_ANCHOR_RAILING_TO_STAIR (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorRailingToStair
{
  Dwg_AECDbAnchorRailing base;
  BITCODE_BS version;
} Dwg_AECDbAnchorRailingToStair;

/* AecDbAnchorToNRef, AEC_ANCHOR_TO_N_REF (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbAnchorToNRef
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECDbAnchorToNRef;

/* AecDbAnchorToRefFreeTrans, AEC_ANCHORTOREFFREETRANS (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbAnchorToRefFreeTrans
{
  Dwg_AECDbAnchorToRef base;
  BITCODE_BS version;
  Dwg_AEC_ECS unknown_48;
  Dwg_AEC_ECS unknown_a8;
  BITCODE_H unknown_108;
  BITCODE_B b280;
  BITCODE_B b280_2;
} Dwg_AECDbAnchorToRefFreeTrans;

/* AecDbAnchorToRefFreeTransOpening, AEC_ANCHORTOREFFREETRANSOPENING (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbAnchorToRefFreeTransOpening
{
  Dwg_AECDbAnchorToRefFreeTrans base;
  BITCODE_BS version;
  BITCODE_B b280;
  BITCODE_B b281;
  BITCODE_B b282;
  BITCODE_H h340;
  BITCODE_B b283;
} Dwg_AECDbAnchorToRefFreeTransOpening;

/* AecDbAnchorToSpaceBoundary, AEC_ANCHOR_ENT_TO_SPACEBOUNDARY (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorToSpaceBoundary
{
  Dwg_AECDbAnchorEntToCurve base;
  BITCODE_BS version;
} Dwg_AECDbAnchorToSpaceBoundary;

/* AecDbAnchorWinAssemblyToWall, AEC_ANCHOR_WINASSEMBLY_TO_WALL (AecArchBase.tx) */
typedef struct _dwg_AECDbAnchorWinAssemblyToWall
{
  Dwg_AECDbAnchorOpeningBaseToWall base;
  BITCODE_BS version;
} Dwg_AECDbAnchorWinAssemblyToWall;

/* AecDbArea, AEC_AREA (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbArea
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbArea;

/* AecDbAreaGroup, AEC_AREAGROUP (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbAreaGroup
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbAreaGroup;

/* AecDbAreaGroupDef, AEC_AECDBAREAGROUPDEF (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbAreaGroupDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbAreaGroupDef;

/* AecDbAreaGroupStyle, AEC_AECDBAREAGROUPSTYLE (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbAreaGroupStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbAreaGroupStyle;

/* AecDbAreaModifier, AEC_AECDBAREAMODIFIER (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbAreaModifier
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbAreaModifier;

/* AecDbAreaProposalNames, AEC_AECDBAREAPROPOSALNAMES (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbAreaProposalNames
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbAreaProposalNames;

/* AecDbAreaStyle, AEC_AECDBAREASTYLE (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbAreaStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbAreaStyle;

/* AecDbLayoutTool, AEC_LAYOUT_TOOL (AecBase.tx) */
typedef struct _dwg_AECDbLayoutTool
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbLayoutTool;

/* AecDbClipVol, AEC_CLIP_VOLUME (AecBase.tx) */
typedef struct _dwg_AECDbClipVol
{
  Dwg_AECDbLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbClipVol;

/* AecDbBdgElevLine, AEC_BDG_ELEVLINE (AecArchBase.tx) */
typedef struct _dwg_AECDbBdgElevLine
{
  Dwg_AECDbClipVol base;
  BITCODE_BS version;
} Dwg_AECDbBdgElevLine;

/* AecDbClipVolRes, AEC_CLIP_VOLUME_RESULT (AecBase.tx) */
typedef struct _dwg_AECDbClipVolRes
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbClipVolRes;

/* AecDbBdgSection, AEC_BDG_SECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbBdgSection
{
  Dwg_AECDbClipVolRes base;
  BITCODE_BS version;
} Dwg_AECDbBdgSection;

/* AecDbBdgSectionLine, AEC_BDG_SECTIONLINE (AecArchBase.tx) */
typedef struct _dwg_AECDbBdgSectionLine
{
  Dwg_AECDbClipVol base;
  BITCODE_BS version;
} Dwg_AECDbBdgSectionLine;

/* AecDbBlockRef, AEC_BLOCK_REF (AecBase.tx) */
typedef struct _dwg_AECDbBlockRef
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbBlockRef;

typedef struct _dwg_AECDbBlockRefPath_path
{
  BITCODE_RC reference_type;
  BITCODE_H reference_target;
  BITCODE_H reference_target_h4;
  BITCODE_T reference_handle;
  BITCODE_H reference_target_h5;
  BITCODE_H reference_path;
  BITCODE_H reference_target_h4x;
  BITCODE_RC reference_flags;
  BITCODE_T reference_handle_x;
  BITCODE_H reference_path_x;
} Dwg_AECDbBlockRefPath_path;

/* AecDbBlockRefPath, AEC_BLOCK_REF_PATH (AecBase.tx) */
typedef struct _dwg_AECDbBlockRefPath
{
  Dwg_AECDbObject base;
  BITCODE_BS version;
  BITCODE_BL num_path;
  Dwg_AECDbBlockRefPath_path *path;
} Dwg_AECDbBlockRefPath;

/* AecDbBlockRefPathDictRec, AEC_BLOCK_REF_PATH_DICT_REC (AecBase.tx) */
typedef struct _dwg_AECDbBlockRefPathDictRec
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbBlockRefPathDictRec;

/* AecDbCamera, AEC_CAMERA (AecBase.tx) */
typedef struct _dwg_AECDbCamera
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbCamera;

/* AecDbCellLayoutTool, AEC_CELL_LAYOUT_TOOL (AecBase.tx) */
typedef struct _dwg_AECDbCellLayoutTool
{
  Dwg_AECDbLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbCellLayoutTool;

/* AecDbLayoutGrid2d, AEC_LAYOUT_GRID2D (AecBase.tx) */
typedef struct _dwg_AECDbLayoutGrid2d
{
  Dwg_AECDbCellLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbLayoutGrid2d;

/* AecDbCeilingGrid, AEC_CEILING_GRID (AecArchBase.tx) */
typedef struct _dwg_AECDbCeilingGrid
{
  Dwg_AECDbLayoutGrid2d base;
  BITCODE_BS version;
} Dwg_AECDbCeilingGrid;

/* AecDbClassificationDef, AEC_CLASSIFICATION_DEF (AecBase.tx) */
typedef struct _dwg_AECDbClassificationDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbClassificationDef;

/* AecDbClassificationSystemDef, AEC_CLASSIFICATION_SYSTEM_DEF (AecBase.tx) */
typedef struct _dwg_AECDbClassificationSystemDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbClassificationSystemDef;

/* AecDbCleanupGroupDef, AEC_CLEANUP_GROUP_DEF (AecArchBase.tx) */
typedef struct _dwg_AECDbCleanupGroupDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbCleanupGroupDef;

/* AecDbColumnGrid, AEC_COLUMN_GRID (AecStructureBase.tx) */
typedef struct _dwg_AECDbColumnGrid
{
  Dwg_AECDbLayoutGrid2d base;
  BITCODE_BS version;
  BITCODE_B unknown_70;
  BITCODE_BS unknown_c4;
  BITCODE_B unknown_71;
  BITCODE_B unknown_72;
  BITCODE_B unknown_73;
  BITCODE_B unknown_74;
  BITCODE_B unknown_75;
  BITCODE_B unknown_76;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
  BITCODE_BD unknown_90;
  BITCODE_T unknown_98;
  BITCODE_B unknown_77;
  BITCODE_T unknown_a0;
  BITCODE_BS unknown_c0;
  BITCODE_BS unknown_c2;
  BITCODE_T unknown_a8;
  BITCODE_T unknown_b0;
  BITCODE_T unknown_b8;
  BITCODE_B unknown_78;
} Dwg_AECDbColumnGrid;

/* AecDbContour, LAN_AECCBASE (AecCivilBase.tx) */
typedef struct _dwg_AECDbContour
{
  BITCODE_BS unknown_20;
  BITCODE_BS unknown_22;
  BITCODE_BS unknown_24;
  BITCODE_H unknown_28;
  BITCODE_BL unknown_30;
  BITCODE_BL data_size;
  BITCODE_TF data;
} Dwg_AECDbContour;

/* AecDbGridAssembly, AEC_GRID_ASSEMBLY (AecBase.tx) */
typedef struct _dwg_AECDbGridAssembly
{
  Dwg_AECDbCellLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbGridAssembly;

/* AecDbCurtainWallLayout, AEC_CURTAIN_WALL_LAYOUT (AecArchBase.tx) */
typedef struct _dwg_AECDbCurtainWallLayout
{
  Dwg_AECDbGridAssembly base;
  BITCODE_BS version;
} Dwg_AECDbCurtainWallLayout;

/* AecDbGridAssemblyStyle, AEC_GRID_ASSEMBLY_STYLE (AecBase.tx) */
typedef struct _dwg_AECDbGridAssemblyStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbGridAssemblyStyle;

/* AecDbCurtainWallLayoutStyle, AEC_CURTAIN_WALL_LAYOUT_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbCurtainWallLayoutStyle
{
  Dwg_AECDbGridAssemblyStyle base;
  BITCODE_BS version;
} Dwg_AECDbCurtainWallLayoutStyle;

/* AecDbCurtainWallUnit, AEC_CURTAIN_WALL_UNIT (AecArchBase.tx) */
typedef struct _dwg_AECDbCurtainWallUnit
{
  Dwg_AECDbGridAssembly base;
  BITCODE_BS version;
} Dwg_AECDbCurtainWallUnit;

/* AecDbCurtainWallUnitStyle, AEC_CURTAIN_WALL_UNIT_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbCurtainWallUnitStyle
{
  Dwg_AECDbGridAssemblyStyle base;
  BITCODE_BS version;
} Dwg_AECDbCurtainWallUnitStyle;

/* AecDbDcContent, AEC_DC_CONTENT (AecArchBase.tx) */
typedef struct _dwg_AECDbDcContent
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbDcContent;

/* AecDbDimensionGroup, AEC_DIMENSION_GROUP (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDimensionGroup
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbDimensionGroup;

typedef struct _dwg_AECDbDimensionGroupOverride_overrides
{
  Dwg_AEC_ImpObj override_key;
  Dwg_AEC_ImpObj override_value;
} Dwg_AECDbDimensionGroupOverride_overrides;

typedef struct _dwg_AECDbDimensionGroupOverride_chains
{
  BITCODE_BS chain_index;
  BITCODE_BL num_overrides;
  Dwg_AECDbDimensionGroupOverride_overrides *overrides;
} Dwg_AECDbDimensionGroupOverride_chains;

/* AecDbDimensionGroupOverride, AEC_DIMGROUP_OVERRIDE_CONTAINER (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDimensionGroupOverride
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
  BITCODE_BL num_chains;
  Dwg_AECDbDimensionGroupOverride_chains *chains;
} Dwg_AECDbDimensionGroupOverride;

/* AecDbDimensionStyle, AEC_DIM_STYLE (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDimensionStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbDimensionStyle;

/* AecDbDispProps, AEC_DISP_PROPS (AecBase.tx) */
typedef struct _dwg_AECDbDispProps
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbDispProps;

/* AecDbDispProps2dSection, AEC_DISP_PROPS_2D_SECTION (AecBase.tx) */
typedef struct _dwg_AECDbDispProps2dSection
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray array_88;
  Dwg_AECImpArray array_c8;
  BITCODE_BS is_use3d_body_component_for_by_material_linework;
} Dwg_AECDbDispProps2dSection;

/* AecDbDispPropsProfileBased, AEC_DISP_PROPS_PROFILEBASED (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispPropsProfileBased
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_BD bd40;
  Dwg_AECImpArray array_50;
} Dwg_AECDbDispPropsProfileBased;

/* AecDbDispPropsArea, AEC_DISP_PROPS_AREA (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispPropsArea
{
  Dwg_AECDbDispPropsProfileBased base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsArea;

/* AecDbDispPropsAreaDecomposed, AEC_DISP_PROPS_AREA_DECOMPOSED (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispPropsAreaDecomposed
{
  Dwg_AECDbDispPropsProfileBased base;
  BITCODE_BS version;
  BITCODE_T t1;
  BITCODE_T tag_prefix;
  BITCODE_B explode_result;
  BITCODE_H tag_text_style;
  BITCODE_H dimension_text_style;
  BITCODE_BD tag_height;
  BITCODE_BD dimension_height;
} Dwg_AECDbDispPropsAreaDecomposed;

/* AecDbDispPropsAreaGroup, AEC_DISP_PROPS_AREAGROUP (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispPropsAreaGroup
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray components;
  BITCODE_3BD width_3bd;
  BITCODE_B use_display_scale;
  BITCODE_BD width;
  BITCODE_BD height;
  BITCODE_H text_style;
  BITCODE_BD text_height;
  BITCODE_B draw_all_areas;
  BITCODE_B use_display_scale_r30;
} Dwg_AECDbDispPropsAreaGroup;

/* AecDbDispPropsCamera, AEC_DISP_PROPS_CAMERA (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsCamera
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_BD marker_size_minimized;
  Dwg_AECImpArray array_50;
} Dwg_AECDbDispPropsCamera;

/* AecDbDispPropsClipVol, AEC_DISP_PROPS_CLIP_VOLUME (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsClipVol
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsClipVol;

/* AecDbDispPropsClipVolResSubDiv, AEC_DISP_PROPS_CLIP_VOLUME_RESULT (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsClipVolResSubDiv
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray array_88;
} Dwg_AECDbDispPropsClipVolResSubDiv;

typedef struct _dwg_AECDbDispPropsDimGroup_chain_settings
{
  BITCODE_BL num_chain_setting_flags;
  BITCODE_T *chain_setting_flags;
} Dwg_AECDbDispPropsDimGroup_chain_settings;

typedef struct _dwg_AECDbDispPropsDimGroup_removed_points
{
  BITCODE_3BD removed_point_location;
  BITCODE_BL removed_point_type;
  BITCODE_BL removed_point_category;
  BITCODE_BL removed_point_index;
  BITCODE_T removed_point_group;
  BITCODE_H removed_point_primary_object;
  BITCODE_H removed_point_secondary_object;
  BITCODE_BS removed_point_tag;
} Dwg_AECDbDispPropsDimGroup_removed_points;

typedef struct _dwg_AECDbDispPropsDimGroup_removed_chains
{
  BITCODE_BL num_removed_points;
  Dwg_AECDbDispPropsDimGroup_removed_points *removed_points;
} Dwg_AECDbDispPropsDimGroup_removed_chains;

typedef struct _dwg_AECDbDispPropsDimGroup_moved_points
{
  BITCODE_3BD moved_point_location;
  BITCODE_BL moved_point_type;
  BITCODE_BL moved_point_category;
  BITCODE_BL moved_point_index;
  BITCODE_T moved_point_group;
  BITCODE_H moved_point_primary_object;
  BITCODE_H moved_point_secondary_object;
  BITCODE_BS moved_point_tag;
} Dwg_AECDbDispPropsDimGroup_moved_points;

typedef struct _dwg_AECDbDispPropsDimGroup_moved_chains
{
  BITCODE_BL num_moved_points;
  Dwg_AECDbDispPropsDimGroup_moved_points *moved_points;
} Dwg_AECDbDispPropsDimGroup_moved_chains;

typedef struct _dwg_AECDbDispPropsDimGroup_moved_index_chains
{
  BITCODE_BL num_moved_point_indices;
  BITCODE_BL *moved_point_indices;
} Dwg_AECDbDispPropsDimGroup_moved_index_chains;

typedef struct _dwg_AECDbDispPropsDimGroup_offset_chains
{
  BITCODE_BL num_ext_line_offsets;
  BITCODE_3BD *ext_line_offsets;
} Dwg_AECDbDispPropsDimGroup_offset_chains;

/* AecDbDispPropsDimGroup, AEC_DISP_PROPS_DIM (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDispPropsDimGroup
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray display_components;
  BITCODE_H dim_style;
  BITCODE_B is_fixed_distance_between_chains;
  BITCODE_BL num_chain_offsets;
  BITCODE_BD *chain_offsets;
  BITCODE_BD extension_line_length;
  BITCODE_B is_show_height_of_openings;
  BITCODE_BL num_chain_settings;
  Dwg_AECDbDispPropsDimGroup_chain_settings *chain_settings;
  BITCODE_BL num_removed_chains;
  Dwg_AECDbDispPropsDimGroup_removed_chains *removed_chains;
  BITCODE_BL num_moved_chains;
  Dwg_AECDbDispPropsDimGroup_moved_chains *moved_chains;
  BITCODE_BL num_moved_index_chains;
  Dwg_AECDbDispPropsDimGroup_moved_index_chains *moved_index_chains;
  BITCODE_BL num_offset_chains;
  Dwg_AECDbDispPropsDimGroup_offset_chains *offset_chains;
  BITCODE_B is_use_fixed_length_extension_lines;
} Dwg_AECDbDispPropsDimGroup;

/* AecDbDispPropsDisplayTheme, AEC_DISP_PROPS_DISPLAYTHEME (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsDisplayTheme
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsDisplayTheme;

/* AecDbDispPropsOpeningBase, AEC_DISP_PROPS_OPENINGBASE (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsOpeningBase
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  BITCODE_RC is_container_cut_plane_used;
} Dwg_AECDbDispPropsOpeningBase;

/* AecDbDispPropsDoor, AEC_DISP_PROPS_DOOR (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsDoor
{
  Dwg_AECDbDispPropsOpeningBase base;
  BITCODE_BS version;
  Dwg_AECImpArray unknown_98;
  BITCODE_RC flags;
  BITCODE_BD open_percent;
  BITCODE_RC open_percent_rc;
  Dwg_AECImpArray muntins_blocks;
  Dwg_AECImpArray unknown_128;
  Dwg_AECImpArray unknown_168;
  BITCODE_BD arrow_head_size;
  BITCODE_BD arrow_offset;
} Dwg_AECDbDispPropsDoor;

/* AecDbDispPropsDoorNominal, AEC_DISP_PROPS_DOOR_NOMINAL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsDoorNominal
{
  Dwg_AECDbDispPropsOpeningBase base;
  BITCODE_BS version;
  Dwg_AECImpArray array_98;
  Dwg_AECImpArray array_d8;
  Dwg_AECImpArray array_118;
  BITCODE_RC flags;
  BITCODE_BD open_percent;
  BITCODE_RC open_percent_rc;
  BITCODE_BD arrow_head_size;
  BITCODE_BD arrow_offset;
} Dwg_AECDbDispPropsDoorNominal;

/* AecDbDispPropsDoorPlanGer, AEC_DISP_PROPS_DOOR_PLAN_GER (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsDoorPlanGer
{
  Dwg_AECDbDispPropsDoor base;
  BITCODE_BS version;
  BITCODE_RC num_bifold_chains;
  BITCODE_RC num_double_bifold_chains;
} Dwg_AECDbDispPropsDoorPlanGer;

/* AECDbDispPropsDoorPlan100, AEC_DISP_PROPS_DOOR_PLAN_100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsDoorPlan100
{
  Dwg_AECDbDispPropsDoorPlanGer base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsDoorPlan100;

/* AECDbDispPropsDoorPlan50, AEC_DISP_PROPS_DOOR_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsDoorPlan50
{
  Dwg_AECDbDispPropsDoorPlanGer base;
  BITCODE_BS version;
  BITCODE_RC frame_display_type;
  BITCODE_BD a_extenstion;
  BITCODE_BD b_extenstion;
  BITCODE_B is_draw_panel_as_single_line;
  BITCODE_BD width_extension;
} Dwg_AECDbDispPropsDoorPlan50;

/* AecDbDispPropsDoorThresholdPlan, AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsDoorThresholdPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
  Dwg_AEC_ImpObj obj_50;
  BITCODE_BD swing_extension;
  BITCODE_BD other_extension;
  BITCODE_BD swing_depth;
  BITCODE_BD other_depth;
  Dwg_AECImpArray array_78;
  Dwg_AECImpArray array_b8;
  BITCODE_RC is_container_cut_plane_used;
} Dwg_AECDbDispPropsDoorThresholdPlan;

/* AecDbDispPropsDoorThresholdSymbolPlan, AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsDoorThresholdSymbolPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
  BITCODE_RC threshold_symbol;
  BITCODE_BD symbol_constant_x;
  BITCODE_BD symbol_constant_y;
} Dwg_AECDbDispPropsDoorThresholdSymbolPlan;

/* AecDbDispPropsEditInPlaceProfile, AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsEditInPlaceProfile
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsEditInPlaceProfile;

/* AecDbDispPropsEnt, AEC_DISP_PROPS_ENT (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsEnt
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
} Dwg_AECDbDispPropsEnt;

/* AecDbDispPropsEntRef, AEC_DISP_PROPS_ENT_REF (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsEntRef
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_BD bd40;
  Dwg_AECImpArray array_50;
} Dwg_AECDbDispPropsEntRef;

/* AecDbDispPropsGridAssemblyModel, AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsGridAssemblyModel
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_BS is_mitres_at_frame_corners_shown;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray array_88;
  BITCODE_BD cell_marker_size;
} Dwg_AECDbDispPropsGridAssemblyModel;

/* AecDbDispPropsGridAssemblyPlan, AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsGridAssemblyPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_BS flags;
  Dwg_AECImpArray display_components;
  Dwg_AECImpArray custom_display_components;
  Dwg_AECImpArray hatch_components;
  BITCODE_BL num_cut_plane_heights;
  BITCODE_BD *cut_plane_heights;
} Dwg_AECDbDispPropsGridAssemblyPlan;

/* AecDbDispPropsLayoutCurve, AEC_DISP_PROPS_LAYOUT_CURVE (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsLayoutCurve
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  BITCODE_BD bd40;
} Dwg_AECDbDispPropsLayoutCurve;

/* AecDbDispPropsLayoutGrid2d, AEC_DISP_PROPS_LAYOUT_GRID2D (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsLayoutGrid2d
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  BITCODE_BD node_radius;
} Dwg_AECDbDispPropsLayoutGrid2d;

/* AecDbDispPropsLayoutGrid3d, AEC_DISP_PROPS_LAYOUT_GRID3D (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsLayoutGrid3d
{
  Dwg_AECDbDispPropsLayoutGrid2d base;
  BITCODE_BS version;
  Dwg_AECImpArray array_98;
} Dwg_AECDbDispPropsLayoutGrid3d;

/* AecDbDispPropsMaskBlock, AEC_DISP_PROPS_MASKBLOCK (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsMaskBlock
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsMaskBlock;

/* AecDbDispPropsMassElem, AEC_DISP_PROPS_MASS_ELEM_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsMassElem
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsMassElem;

/* AecDbDispPropsMassElemPlanCommon, AEC_DISPROPSMASSELEMPLANCOMMON (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsMassElemPlanCommon
{
  Dwg_AECDbDispPropsMassElem base;
  BITCODE_BS version;
  Dwg_AECImpArray array_90;
  BITCODE_BD cut_height;
  BITCODE_RC unknown_d8;
} Dwg_AECDbDispPropsMassElemPlanCommon;

/* AecDbDispPropsMassGroup, AEC_DISP_PROPS_MASS_GROUP (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsMassGroup
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_BD marker_size;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsMassGroup;

/* AecDbDispPropsMassGroupPlanCommon, AEC_DISPROPSMASSGROUPPLANCOMMON (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsMassGroupPlanCommon
{
  Dwg_AECDbDispPropsMassGroup base;
  BITCODE_BS version;
  Dwg_AECImpArray array_98;
  BITCODE_BD cut_height;
  BITCODE_RC unknown_e0;
} Dwg_AECDbDispPropsMassGroupPlanCommon;

/* AecDbDispPropsMaterial, AEC_DISP_PROPS_MATERIAL (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsMaterial
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray array_88;
  BITCODE_BL shp_flags;
  BITCODE_H render_material;
  BITCODE_H cut_surface_material;
  BITCODE_H sectioned_body_material;
} Dwg_AECDbDispPropsMaterial;

/* AecDbDispPropsOpening, AEC_DISP_PROPS_OPENING (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsOpening
{
  Dwg_AECDbDispPropsOpeningBase base;
  BITCODE_BS version;
  Dwg_AECImpArray array_98;
  BITCODE_RC plan_components_status;
  Dwg_AECImpArray array_e0;
  BITCODE_RC fill_type;
} Dwg_AECDbDispPropsOpening;

/* AecDbDispPropsOpeningPlanCommon, AEC_DISPROPSOPENINGPLANCOMMON (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsOpeningPlanCommon
{
  Dwg_AECDbDispPropsOpening base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsOpeningPlanCommon;

/* AecDbDispPropsOpeningPlanCommonHatched, AEC_DISPROPSOPENINGPLANCOMMONHATCHED (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsOpeningPlanCommonHatched
{
  Dwg_AECDbDispPropsOpeningPlanCommon base;
  BITCODE_BS version;
  BITCODE_RC rc71;
} Dwg_AECDbDispPropsOpeningPlanCommonHatched;

/* AecDbDispPropsOpeningSillPlan, AEC_DISPROPSOPENINGSILLPLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsOpeningSillPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
  Dwg_AEC_ImpObj obj_50;
  BITCODE_BD sill_a_extension;
  BITCODE_BD sill_b_extension;
  BITCODE_BD sill_a_depth;
  BITCODE_BD sill_b_depth;
} Dwg_AECDbDispPropsOpeningSillPlan;

/* AecDbDispPropsPolygonModel, AEC_DISP_PROPS_POLYGON_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsPolygonModel
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsPolygonModel;

/* AecDbDispPropsPolygonTrueColour, AEC_DISP_PROPS_POLYGON_TRUECOLOUR (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsPolygonTrueColour
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_RC exterior_fill_color_red;
  BITCODE_RC exterior_fill_color_green;
  BITCODE_RC exterior_fill_color_blue;
  BITCODE_RC interior_fill_color_red;
  BITCODE_RC interior_fill_color_green;
  BITCODE_RC interior_fill_color_blue;
  BITCODE_BS exterior_fill_type;
  BITCODE_BS interior_fill_type;
} Dwg_AECDbDispPropsPolygonTrueColour;

/* AecDbDispPropsRailingModel, AEC_DISP_PROPS_RAILING_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRailingModel
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray custom_blocks;
  BITCODE_RC flags;
} Dwg_AECDbDispPropsRailingModel;

/* AecDbDispPropsRailingPlan, AEC_DISP_PROPS_RAILING_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRailingPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray array_88;
  BITCODE_BD elevation;
  BITCODE_BD distance;
  BITCODE_BD angle;
  Dwg_AECImpArray profiles;
  BITCODE_RC is_disable_custom_profiles;
  Dwg_AECImpArray array_c8;
} Dwg_AECDbDispPropsRailingPlan;

/* AecDbDispPropsRailingPlanCommon, AEC_DISP_ROPS_RAILING_PLAN_COMMON (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRailingPlanCommon
{
  Dwg_AECDbDispPropsRailingPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsRailingPlanCommon;

/* AECDbDispPropsRailingPlan100, AEC_DISP_ROPS_RAILING_PLAN_100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRailingPlan100
{
  Dwg_AECDbDispPropsRailingPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsRailingPlan100;

/* AECDbDispPropsRailingPlan50, AEC_DISP_ROPS_RAILING_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRailingPlan50
{
  Dwg_AECDbDispPropsRailingPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsRailingPlan50;

/* AecDbDispPropsRoof, AEC_DISP_PROPS_ROOF (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRoof
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsRoof;

/* AecDbDispPropsSlab, AEC_DISP_PROPS_SLAB (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsSlab
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
  Dwg_AEC_ImpObj obj_50;
  Dwg_AECImpArray array_58;
  Dwg_AECImpArray array_98;
  Dwg_AECImpArray array_d8;
  Dwg_AEC_ImpObj obj_118;
} Dwg_AECDbDispPropsSlab;

/* AecDbDispPropsRoofSlab, AEC_DISP_PROPS_ROOFSLAB (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRoofSlab
{
  Dwg_AECDbDispPropsSlab base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsRoofSlab;

/* AecDbDispPropsSlabPlan, AEC_DISP_PROPS_SLAB_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsSlabPlan
{
  Dwg_AECDbDispPropsSlab base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_128;
  Dwg_AEC_ImpObj obj_130;
  Dwg_AEC_ImpObj obj_138;
  Dwg_AEC_ImpObj obj_140;
  Dwg_AEC_ImpObj obj_148;
  Dwg_AECImpArray hatches;
  BITCODE_BD cut_plane;
  BITCODE_RC is_override_cut_plane;
} Dwg_AECDbDispPropsSlabPlan;

/* AecDbDispPropsRoofSlabPlan, AEC_DISP_PROPS_ROOFSLAB_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsRoofSlabPlan
{
  Dwg_AECDbDispPropsSlabPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsRoofSlabPlan;

/* AecDbDispPropsScheduleTable, AEC_DISP_PROPS_SCHEDULE_TABLE (AecSchedule.tx) */
typedef struct _dwg_AECDbDispPropsScheduleTable
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsScheduleTable;

/* AecDbDispPropsSlice, AEC_DISP_PROPS_SLICE (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsSlice
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsSlice;

/* AecDbDispPropsSpaceBoundary, AEC_DISP_PROPS_SPACE_BOUNDARY (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsSpaceBoundary
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsSpaceBoundary;

/* AecDbDispPropsSpaceDecomposed, AEC_DISP_PROPS_SPACE_DECOMPOSED (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsSpaceDecomposed
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  BITCODE_T t1;
  BITCODE_T tag_prefix;
  BITCODE_B explode_result;
  BITCODE_H tag_text_style;
  BITCODE_H dimension_text_style;
  BITCODE_BD tag_height;
  BITCODE_BD dimension_height;
  Dwg_AECImpArray array_80;
} Dwg_AECDbDispPropsSpaceDecomposed;

/* AecDbDispPropsSpaceModel, AEC_DISP_PROPS_SPACE_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsSpaceModel
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsSpaceModel;

/* AecDbDispPropsSpacePlan, AEC_DISP_PROPS_SPACE_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsSpacePlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  BITCODE_BD cut_plane;
  BITCODE_RC is_override_cut_plane;
  BITCODE_BD unknown_98;
} Dwg_AECDbDispPropsSpacePlan;

/* AecDbDispPropsStairModel, AEC_DISP_PROPS_STAIR_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsStairModel
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsStairModel;

/* AecDbDispPropsStairPlan, AEC_DISP_PROPS_STAIR_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsStairPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray array_88;
  BITCODE_BD cutplane_elevation;
  BITCODE_BD cutplane_distance;
  BITCODE_BD cutplane_angle;
  BITCODE_BD arrow_size;
  BITCODE_H arrow_dim_style;
  BITCODE_BD arrow_offset;
  BITCODE_BS break_mark_type;
  BITCODE_H break_mark_block;
  BITCODE_B is_stair_line_for_each_filight;
  BITCODE_BS path_shape;
  BITCODE_BS path_applied_to;
  BITCODE_B standart_arrow;
  BITCODE_H text_style;
  BITCODE_BD text_height;
  BITCODE_2RD text_offset;
  BITCODE_BS first_riser_number;
  BITCODE_BS text_alignment;
  BITCODE_BS text_justification;
  BITCODE_BS text_orientation;
  BITCODE_BS flags;
  Dwg_AECImpArray array_148;
  Dwg_AECImpArray array_188;
  BITCODE_BD cut_line_extension;
  BITCODE_B cut_line_extension_b;
} Dwg_AECDbDispPropsStairPlan;

/* AecDbDispPropsStairPlanCommon, AEC_DISP_ROPS_STAIR_PLAN_COMMON (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsStairPlanCommon
{
  Dwg_AECDbDispPropsStairPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsStairPlanCommon;

/* AECDbDispPropsStairPlan100, AEC_DISP_ROPS_STAIR_PLAN_100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsStairPlan100
{
  Dwg_AECDbDispPropsStairPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsStairPlan100;

/* AECDbDispPropsStairPlan50, AEC_DISP_ROPS_STAIR_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsStairPlan50
{
  Dwg_AECDbDispPropsStairPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsStairPlan50;

/* AecDbDispPropsStairPlanOverlapping, AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsStairPlanOverlapping
{
  Dwg_AECDbDispPropsStairPlan base;
  BITCODE_BS version;
  Dwg_AECImpArray array_1e0;
  Dwg_AECImpArray array_220;
  Dwg_AECImpArray array_260;
  Dwg_AECImpArray array_2a0;
  Dwg_AECImpArray array_2e0;
  Dwg_AECImpArray array_320;
} Dwg_AECDbDispPropsStairPlanOverlapping;

/* AecDbDispPropsWall, AEC_DISP_PROPS_WALL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWall
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsWall;

/* AecDbDispPropsWallGraph, AEC_DISP_PROPS_WALL_GRAPH (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWallGraph
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsWallGraph;

/* AecDbDispPropsWallModel, AEC_DISP_PROPS_WALL_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWallModel
{
  Dwg_AECDbDispPropsWall base;
  BITCODE_BS version;
  BITCODE_B is_display_opening_endcaps;
} Dwg_AECDbDispPropsWallModel;

typedef struct _dwg_AECDbDispPropsWallPlan_miter_draw_for_comp
{
  BITCODE_BL miter_draw_for_comp;
} Dwg_AECDbDispPropsWallPlan_miter_draw_for_comp;

/* AecDbDispPropsWallPlan, AEC_DISP_PROPS_WALL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWallPlan
{
  Dwg_AECDbDispPropsWall base;
  BITCODE_BS version;
  Dwg_AECImpArray array_90;
  Dwg_AECImpArray array_d0;
  BITCODE_BD cut_plane;
  BITCODE_BL num_miter_draw_for_comp;
  BITCODE_BL num_miter_draw_for_comp_2;
  BITCODE_BL miter_draw_for_comp_size;
  Dwg_AECDbDispPropsWallPlan_miter_draw_for_comp *miter_draw_for_comp;
  BITCODE_BS flags;
  BITCODE_BL num_plane_heights;
  BITCODE_BD *plane_heights;
} Dwg_AECDbDispPropsWallPlan;

/* AecDbDispPropsWallSchem, AEC_DISP_PROPS_WALL_SCHEM (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWallSchem
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
} Dwg_AECDbDispPropsWallSchem;

/* AecDbDispPropsXSectionCmn, AEC_DISPROPSXSECTIONCOMMON (AecBase.tx) */
typedef struct _dwg_AECDbDispPropsXSectionCmn
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  Dwg_AECImpArray array_88;
  Dwg_AECImpArray array_c8;
  Dwg_AECImpArray array_108;
  Dwg_AECImpArray array_148;
  Dwg_AECImpArray array_188;
} Dwg_AECDbDispPropsXSectionCmn;

/* AecDbDispPropsWallXSection, AEC_DISPROPSXSECTIONWALL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWallXSection
{
  Dwg_AECDbDispPropsXSectionCmn base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsWallXSection;

/* AecDbDispPropsWindow, AEC_DISP_PROPS_WINDOW (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWindow
{
  Dwg_AECDbDispPropsOpeningBase base;
  BITCODE_BS version;
  Dwg_AECImpArray array_98;
  BITCODE_RC flags;
  BITCODE_BD open_percent;
  BITCODE_RC open_percent_rc;
  Dwg_AECImpArray muntins_blocks;
  Dwg_AECImpArray array_128;
  Dwg_AECImpArray array_168;
} Dwg_AECDbDispPropsWindow;

/* AecDbDispPropsWindowAssemblySillPlan, AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWindowAssemblySillPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
  Dwg_AEC_ImpObj obj_50;
  BITCODE_BD sill_a_extension;
  BITCODE_BD sill_b_extension;
  BITCODE_BD sill_a_depth;
  BITCODE_BD sill_b_depth;
  Dwg_AECImpArray array_78;
  Dwg_AECImpArray array_b8;
  BITCODE_RC is_container_cut_plane_used;
} Dwg_AECDbDispPropsWindowAssemblySillPlan;

/* AecDbDispPropsWindowNominal, AEC_DISP_PROPS_WINDOW_NOMINAL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWindowNominal
{
  Dwg_AECDbDispPropsOpeningBase base;
  BITCODE_BS version;
  Dwg_AECImpArray array_98;
  Dwg_AECImpArray array_d8;
  Dwg_AECImpArray array_118;
  BITCODE_RC unknown_88;
  BITCODE_BD open_percent;
  BITCODE_RC open_percent_rc;
} Dwg_AECDbDispPropsWindowNominal;

/* AECDbDispPropsWindowPlan100, AEC_DISP_PROPS_WINDOW_PLAN_100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWindowPlan100
{
  Dwg_AECDbDispPropsWindow base;
  BITCODE_BS version;
} Dwg_AECDbDispPropsWindowPlan100;

/* AECDbDispPropsWindowPlan50, AEC_DISP_PROPS_WINDOW_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWindowPlan50
{
  Dwg_AECDbDispPropsWindow base;
  BITCODE_BS version;
  BITCODE_RC frame_display_type;
  BITCODE_BD frame_offset;
} Dwg_AECDbDispPropsWindowPlan50;

/* AecDbDispPropsWindowSillPlan, AEC_DISP_PROPS_WINDOW_SILL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsWindowSillPlan
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
  Dwg_AEC_ImpObj obj_50;
  BITCODE_BD sill_a_extension;
  BITCODE_BD sill_b_extension;
  BITCODE_BD sill_a_depth;
  BITCODE_BD sill_b_depth;
  Dwg_AECImpArray array_78;
  Dwg_AECImpArray array_b8;
  BITCODE_RC is_container_cut_plane_used;
} Dwg_AECDbDispPropsWindowSillPlan;

/* AecDbDispPropsZone, AEC_DISP_PROPS_ZONE (AecArchBase.tx) */
typedef struct _dwg_AECDbDispPropsZone
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray array_48;
  BITCODE_3BD width;
  BITCODE_B is_user_defined_scaling;
  BITCODE_H name_text_style;
  BITCODE_BD name_text_height;
  BITCODE_B is_draw_all_zones;
  BITCODE_BD arrow_size;
  BITCODE_BD unknown_c8;
} Dwg_AECDbDispPropsZone;

/* AecDbDispRep2dSection, AEC_DISP_REP_2D_SECTION (AecBase.tx) */
typedef struct _dwg_AECDbDispRep2dSection
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRep2dSection;

/* AecDbDispRepAnchor, AEC_DISP_REP_ANCHOR (AecBase.tx) */
typedef struct _dwg_AECDbDispRepAnchor
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAnchor;

/* AecDbDispRepAnchorEntToNode, AEC_DISP_REP_ANCHOR_ENT_TO_NODE (AecBase.tx) */
typedef struct _dwg_AECDbDispRepAnchorEntToNode
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAnchorEntToNode;

/* AecDbDispRepAnchorBubToGrid, AEC_DISP_REP_ANCHOR_BUB_TO_GRID (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepAnchorBubToGrid
{
  Dwg_AECDbDispRepAnchorEntToNode base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAnchorBubToGrid;

/* AecDbDispRepAnchorBubToGridMdl, AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepAnchorBubToGridMdl
{
  Dwg_AECDbDispRepAnchorBubToGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAnchorBubToGridMdl;

/* AecDbDispRepAnchorBubToGridRcp, AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepAnchorBubToGridRcp
{
  Dwg_AECDbDispRepAnchorBubToGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAnchorBubToGridRcp;

/* AecDbDispRepAnchorTagToEnt, AEC_DISP_REP_ANCHOR_TAG_TO_ENT (AecScheduleData.tx) */
typedef struct _dwg_AECDbDispRepAnchorTagToEnt
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAnchorTagToEnt;

/* AecDbDispRepAnchorExtendedTagToEnt, AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT (AecScheduleData.tx) */
typedef struct _dwg_AECDbDispRepAnchorExtendedTagToEnt
{
  Dwg_AECDbDispRepAnchorTagToEnt base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAnchorExtendedTagToEnt;

/* AecDbDispRepProfileBased, AEC_DISP_REP_PROFILEBASED (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepProfileBased
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepProfileBased;

/* AecDbDispRepArea, AEC_DISP_REP_AREA (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepArea
{
  Dwg_AECDbDispRepProfileBased base;
  BITCODE_BS version;
} Dwg_AECDbDispRepArea;

/* AECDbDispRepArea100, AEC_AECDBDISPREPAREA100 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepArea100
{
  Dwg_AECDbDispRepArea base;
  BITCODE_BS version;
} Dwg_AECDbDispRepArea100;

/* AECDbDispRepArea50, AEC_AECDBDISPREPAREA50 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepArea50
{
  Dwg_AECDbDispRepArea base;
  BITCODE_BS version;
} Dwg_AECDbDispRepArea50;

/* AecDbDispRepAreaDecomposed, AEC_DISP_REP_AREA_DECOMPOSED (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepAreaDecomposed
{
  Dwg_AECDbDispRepProfileBased base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAreaDecomposed;

/* AecDbDispRepAreaGroup, AEC_DISP_REP_AREAGROUP (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepAreaGroup
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAreaGroup;

/* AECDbDispRepAreaGroup100, AEC_AECDBDISPREPAREAGROUP100 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepAreaGroup100
{
  Dwg_AECDbDispRepAreaGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAreaGroup100;

/* AECDbDispRepAreaGroup50, AEC_AECDBDISPREPAREAGROUP50 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECDbDispRepAreaGroup50
{
  Dwg_AECDbDispRepAreaGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepAreaGroup50;

/* AecDbDispRepClipVol, AEC_DISP_REP_CLIP_VOLUME (AecBase.tx) */
typedef struct _dwg_AECDbDispRepClipVol
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepClipVol;

/* AecDbDispRepClipVolModel, AEC_DISP_REP_CLIP_VOLUME_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispRepClipVolModel
{
  Dwg_AECDbDispRepClipVol base;
  BITCODE_BS version;
} Dwg_AECDbDispRepClipVolModel;

/* AecDbDispRepBdgElevLineModel, AEC_DISP_REP_BDG_ELEVLINE_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgElevLineModel
{
  Dwg_AECDbDispRepClipVolModel base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgElevLineModel;

/* AecDbDispRepBdgElevLinePlan, AEC_DISP_REP_BDG_ELEVLINE_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgElevLinePlan
{
  Dwg_AECDbDispRepClipVol base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgElevLinePlan;

/* AECDbDispRepBdgElevLinePlan100, AEC_AECDBDISPREPBDGELEVLINEPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgElevLinePlan100
{
  Dwg_AECDbDispRepBdgElevLinePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgElevLinePlan100;

/* AECDbDispRepBdgElevLinePlan50, AEC_AECDBDISPREPBDGELEVLINEPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgElevLinePlan50
{
  Dwg_AECDbDispRepBdgElevLinePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgElevLinePlan50;

/* AecDbDispRepBdgElevLineRcp, AEC_DISP_REP_BDG_ELEVLINE_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgElevLineRcp
{
  Dwg_AECDbDispRepBdgElevLinePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgElevLineRcp;

/* AecDbDispRepBdgSectionLineModel, AEC_DISP_REP_BDG_SECTIONLINE_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgSectionLineModel
{
  Dwg_AECDbDispRepClipVolModel base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgSectionLineModel;

/* AecDbDispRepBdgSectionLinePlan, AEC_DISP_REP_BDG_SECTIONLINE_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgSectionLinePlan
{
  Dwg_AECDbDispRepClipVol base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgSectionLinePlan;

/* AECDbDispRepBdgSectionLinePlan100, AEC_AECDBDISPREPBDGSECTIONLINEPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgSectionLinePlan100
{
  Dwg_AECDbDispRepBdgSectionLinePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgSectionLinePlan100;

/* AECDbDispRepBdgSectionLinePlan50, AEC_AECDBDISPREPBDGSECTIONLINEPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgSectionLinePlan50
{
  Dwg_AECDbDispRepBdgSectionLinePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgSectionLinePlan50;

/* AecDbDispRepBdgSectionLineRcp, AEC_DISP_REP_BDG_SECTIONLINE_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgSectionLineRcp
{
  Dwg_AECDbDispRepBdgSectionLinePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgSectionLineRcp;

/* AecDbDispRepClipVolResult, AEC_DISP_REP_CLIP_VOLUME_RESULT (AecBase.tx) */
typedef struct _dwg_AECDbDispRepClipVolResult
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepClipVolResult;

/* AecDbDispRepBdgSectionModel, AEC_DISP_REP_BDG_SECTION_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgSectionModel
{
  Dwg_AECDbDispRepClipVolResult base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgSectionModel;

/* AecDbDispRepClipVolResSubDiv, AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV (AecBase.tx) */
typedef struct _dwg_AECDbDispRepClipVolResSubDiv
{
  Dwg_AECDbDispRepClipVolResult base;
  BITCODE_BS version;
} Dwg_AECDbDispRepClipVolResSubDiv;

/* AecDbDispRepBdgSectionSubDiv, AEC_DISP_REP_BDG_SECTION_SUBDIV (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepBdgSectionSubDiv
{
  Dwg_AECDbDispRepClipVolResSubDiv base;
  BITCODE_BS version;
} Dwg_AECDbDispRepBdgSectionSubDiv;

/* AecDbDispRepCamera, AEC_DISP_REP_CAMERA (AecBase.tx) */
typedef struct _dwg_AECDbDispRepCamera
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCamera;

/* AecDbDispRepLayoutGrid2d, AEC_DISP_REP_LAYOUT_GRID2D (AecBase.tx) */
typedef struct _dwg_AECDbDispRepLayoutGrid2d
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepLayoutGrid2d;

/* AecDbDispRepCeilingGrid, AEC_DISP_REP_CEILING_GRID (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCeilingGrid
{
  Dwg_AECDbDispRepLayoutGrid2d base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCeilingGrid;

/* AecDbDispRepCeilingGridModel, AEC_DISP_REP_CEILING_GRID_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCeilingGridModel
{
  Dwg_AECDbDispRepCeilingGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCeilingGridModel;

/* AECDbDispRepCeilingGridPlan100, AEC_AECDBDISPREPCEILINGGRIDPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCeilingGridPlan100
{
  Dwg_AECDbDispRepCeilingGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCeilingGridPlan100;

/* AECDbDispRepCeilingGridPlan50, AEC_AECDBDISPREPCEILINGGRIDPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCeilingGridPlan50
{
  Dwg_AECDbDispRepCeilingGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCeilingGridPlan50;

/* AecDbDispRepCeilingGridRcp, AEC_DISP_REP_CEILING_GRID_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCeilingGridRcp
{
  Dwg_AECDbDispRepCeilingGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCeilingGridRcp;

/* AecDbDispRepClipVolPlan, AEC_DISP_REP_CLIP_VOLUME_PLAN (AecBase.tx) */
typedef struct _dwg_AECDbDispRepClipVolPlan
{
  Dwg_AECDbDispRepClipVol base;
  BITCODE_BS version;
} Dwg_AECDbDispRepClipVolPlan;

/* AecDbDispRepColumnGrid, AEC_DISP_REP_COLUMN_GRID (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepColumnGrid
{
  Dwg_AECDbDispRepLayoutGrid2d base;
  BITCODE_BS version;
} Dwg_AECDbDispRepColumnGrid;

/* AecDbDispRepColumnGridModel, AEC_DISP_REP_COLUMN_GRID_MODEL (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepColumnGridModel
{
  Dwg_AECDbDispRepColumnGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepColumnGridModel;

/* AECDbDispRepColumnGridPlan100, AEC_AECDBDISPREPCOLUMNGRIDPLAN100 (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepColumnGridPlan100
{
  Dwg_AECDbDispRepColumnGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepColumnGridPlan100;

/* AECDbDispRepColumnGridPlan50, AEC_AECDBDISPREPCOLUMNGRIDPLAN50 (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepColumnGridPlan50
{
  Dwg_AECDbDispRepColumnGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepColumnGridPlan50;

/* AecDbDispRepColumnGridRcp, AEC_DISP_REP_COLUMN_GRID_RCP (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepColumnGridRcp
{
  Dwg_AECDbDispRepColumnGrid base;
  BITCODE_BS version;
} Dwg_AECDbDispRepColumnGridRcp;

/* AecDbDispRepConfig, AEC_DISP_REP_CONFIG (AecBase.tx) */
typedef struct _dwg_AECDbDispRepConfig
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbDispRepConfig;

/* AecDbDispRepGridAssembly, AEC_DISP_REP_GRID_ASSEMBLY (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepGridAssembly
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepGridAssembly;

/* AecDbDispRepCurtainWallLayout, AEC_DISP_REP_CURTAIN_WALL_LAYOUT (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallLayout
{
  Dwg_AECDbDispRepGridAssembly base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallLayout;

/* AecDbDispRepCurtainWallLayoutModel, AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallLayoutModel
{
  Dwg_AECDbDispRepCurtainWallLayout base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallLayoutModel;

/* AecDbDispRepCurtainWallLayoutPlan, AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallLayoutPlan
{
  Dwg_AECDbDispRepCurtainWallLayout base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallLayoutPlan;

/* AECDbDispRepCurtainWallLayoutPlan100, AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallLayoutPlan100
{
  Dwg_AECDbDispRepCurtainWallLayoutPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallLayoutPlan100;

/* AECDbDispRepCurtainWallLayoutPlan50, AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallLayoutPlan50
{
  Dwg_AECDbDispRepCurtainWallLayoutPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallLayoutPlan50;

/* AecDbDispRepCurtainWallLayoutXSection, AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallLayoutXSection
{
  Dwg_AECDbDispRepCurtainWallLayout base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallLayoutXSection;

/* AecDbDispRepCurtainWallUnit, AEC_DISP_REP_CURTAIN_WALL_UNIT (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallUnit
{
  Dwg_AECDbDispRepGridAssembly base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallUnit;

/* AecDbDispRepCurtainWallUnitModel, AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallUnitModel
{
  Dwg_AECDbDispRepCurtainWallUnit base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallUnitModel;

/* AecDbDispRepCurtainWallUnitPlan, AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallUnitPlan
{
  Dwg_AECDbDispRepCurtainWallUnit base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallUnitPlan;

/* AECDbDispRepCurtainWallUnitPlan100, AEC_AECDBDISPREPCURTAINWALLUNITPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallUnitPlan100
{
  Dwg_AECDbDispRepCurtainWallUnitPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallUnitPlan100;

/* AECDbDispRepCurtainWallUnitPlan50, AEC_AECDBDISPREPCURTAINWALLUNITPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallUnitPlan50
{
  Dwg_AECDbDispRepCurtainWallUnitPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallUnitPlan50;

/* AecDbDispRepCurtainWallUnitXSection, AEC_AECDBDISPREPCURTAINWALLUNITXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepCurtainWallUnitXSection
{
  Dwg_AECDbDispRepCurtainWallUnit base;
  BITCODE_BS version;
} Dwg_AECDbDispRepCurtainWallUnitXSection;

/* AecDbDispRepDimGroup, AECMX_DB_DISP_REP_DIM_GROUP (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDispRepDimGroup
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDimGroup;

/* AecDbDispRepDimGroupPlan, AEC_DB_DISP_REP_DIM_GROUP_PLAN (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDispRepDimGroupPlan
{
  Dwg_AECDbDispRepDimGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDimGroupPlan;

/* AECDbDispRepDimGroupPlan100, AEC_DB_DISP_REP_DIM_GROUP_PLAN100 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDispRepDimGroupPlan100
{
  Dwg_AECDbDispRepDimGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDimGroupPlan100;

/* AECDbDispRepDimGroupPlan50, AEC_DB_DISP_REP_DIM_GROUP_PLAN50 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbDispRepDimGroupPlan50
{
  Dwg_AECDbDispRepDimGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDimGroupPlan50;

/* AecDbDispRepDisplayTheme, AEC_DISP_REP_DISPLAYTHEME (AecBase.tx) */
typedef struct _dwg_AECDbDispRepDisplayTheme
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDisplayTheme;

/* AecDbDispRepOpeningBase, AEC_DISP_REP_OPENINGBASE (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningBase
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningBase;

/* AecDbDispRepDoor, AEC_DISP_REP_DOOR (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoor
{
  Dwg_AECDbDispRepOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoor;

/* AecDbDispRepDoorModel, AEC_DISP_REP_DOOR_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorModel
{
  Dwg_AECDbDispRepDoor base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorModel;

/* AecDbDispRepDoorElev, AEC_DISP_REP_DOOR_ELEV (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorElev
{
  Dwg_AECDbDispRepDoorModel base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorElev;

/* AecDbDispRepDoorPlan, AEC_DISP_REP_DOOR_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorPlan
{
  Dwg_AECDbDispRepDoor base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorPlan;

/* AecDbDispRepDoorNominal, AEC_DISP_REP_DOOR_NOMINAL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorNominal
{
  Dwg_AECDbDispRepDoorPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorNominal;

/* AECDbDispRepDoorPlan50, AEC_DISP_REP_DOOR_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorPlan50
{
  Dwg_AECDbDispRepDoorPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorPlan50;

/* AecDbDispRepDoorPlanHekto, AEC_DISP_REP_DOOR_PLAN_HEKTO (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorPlanHekto
{
  Dwg_AECDbDispRepDoorPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorPlanHekto;

/* AecDbDispRepDoorRcp, AEC_DISP_REP_DOOR_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorRcp
{
  Dwg_AECDbDispRepDoorPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorRcp;

/* AecDbDispRepDoorThresholdPlan, AEC_DISP_REP_DOOR_THRESHOLD_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorThresholdPlan
{
  Dwg_AECDbDispRepOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorThresholdPlan;

/* AecDbDispRepDoorThresholdSymbolPlan, AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorThresholdSymbolPlan
{
  Dwg_AECDbDispRepOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorThresholdSymbolPlan;

/* AecDbDispRepDoorXSection, AEC_AECDBDISPREPDOORXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepDoorXSection
{
  Dwg_AECDbDispRepDoor base;
  BITCODE_BS version;
} Dwg_AECDbDispRepDoorXSection;

/* AecDbDispRepEditInPlaceProfile, AEC_DISP_REP_EDITINPLACEPROFILE (AecBase.tx) */
typedef struct _dwg_AECDbDispRepEditInPlaceProfile
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepEditInPlaceProfile;

/* AecDbDispRepEntRef, AEC_DISP_REP_ENT_REF (AecBase.tx) */
typedef struct _dwg_AECDbDispRepEntRef
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepEntRef;

/* AecDbDispRepLayoutCurve, AEC_DISP_REP_LAYOUT_CURVE (AecBase.tx) */
typedef struct _dwg_AECDbDispRepLayoutCurve
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepLayoutCurve;

/* AecDbDispRepLayoutGrid3d, AEC_DISP_REP_LAYOUT_GRID3D (AecBase.tx) */
typedef struct _dwg_AECDbDispRepLayoutGrid3d
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepLayoutGrid3d;

/* AecDbDispRepMaskBlockRef, AEC_DISP_REP_MASKBLOCK_REF (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMaskBlockRef
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMaskBlockRef;

/* AecDbDispRepMaskBlockRefRcp, AEC_DISP_REP_MASKBLOCK_REF_RCP (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMaskBlockRefRcp
{
  Dwg_AECDbDispRepMaskBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMaskBlockRefRcp;

/* AecDbDispRepMassElem, AEC_DISP_REP_MASS_ELEM (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElem
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElem;

/* AecDbDispRepMassElemModel, AEC_DISP_REP_MASS_ELEM_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElemModel
{
  Dwg_AECDbDispRepMassElem base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElemModel;

/* AecDbDispRepMassElemPlanCommon, AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElemPlanCommon
{
  Dwg_AECDbDispRepMassElem base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElemPlanCommon;

/* AECDbDispRepMassElemPlan100, AEC_DISPREPAECDBDISPREPMASSELEMPLAN100 (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElemPlan100
{
  Dwg_AECDbDispRepMassElemPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElemPlan100;

/* AECDbDispRepMassElemPlan50, AEC_DISPREPAECDBDISPREPMASSELEMPLAN50 (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElemPlan50
{
  Dwg_AECDbDispRepMassElemPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElemPlan50;

/* AecDbDispRepMassElemSchem, AEC_DISP_REP_MASS_ELEM_SCHEM (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElemSchem
{
  Dwg_AECDbDispRepMassElem base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElemSchem;

/* AecDbDispRepMassElemRcp, AEC_DISP_REP_MASS_ELEM_RCP (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElemRcp
{
  Dwg_AECDbDispRepMassElemSchem base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElemRcp;

/* AecDbDispRepMassElemXSection, AEC_AECDBDISPREPMASSELEMXSECTION (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassElemXSection
{
  Dwg_AECDbDispRepMassElem base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassElemXSection;

/* AecDbDispRepMassGroup, AEC_DISP_REP_MASS_GROUP (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroup
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroup;

/* AecDbDispRepMassGroupModel, AEC_DISP_REP_MASS_GROUP_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroupModel
{
  Dwg_AECDbDispRepMassGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroupModel;

/* AecDbDispRepMassGroupPlan, AEC_DISP_REP_MASS_GROUP_PLAN (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroupPlan
{
  Dwg_AECDbDispRepMassGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroupPlan;

/* AECDbDispRepMassGroupPlan100, AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100 (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroupPlan100
{
  Dwg_AECDbDispRepMassGroupPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroupPlan100;

/* AECDbDispRepMassGroupPlan50, AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50 (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroupPlan50
{
  Dwg_AECDbDispRepMassGroupPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroupPlan50;

/* AecDbDispRepMassGroupPlanRcp, AEC_DISP_REP_MASS_GROUP_RCP (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroupPlanRcp
{
  Dwg_AECDbDispRepMassGroupPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroupPlanRcp;

/* AecDbDispRepMassGroupRcp, AEC_DISP_REP_MASS_GROUP_RCP (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroupRcp
{
  Dwg_AECDbDispRepMassGroupPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroupRcp;

/* AecDbDispRepMassGroupXSection, AEC_DISPREPMASSGROUPXSECTION (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMassGroupXSection
{
  Dwg_AECDbDispRepMassGroup base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMassGroupXSection;

/* AecDbDispRepMaterial, AEC_DISP_REP_MATERIAL (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMaterial
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMaterial;

/* AecsDbDispRepMember, AECS_DISP_REP_MEMBER (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMember
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMember;

/* AecDbDispRepMemberXSection, AEC_AECDBDISPREPMEMBERXSECTION (AecStructureBase.tx) */
typedef struct _dwg_AECDbDispRepMemberXSection
{
  Dwg_AECSDbDispRepMember base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMemberXSection;

/* AecDbDispRepMvBlockRef, AEC_DISP_REP_MVBLOCK_REF (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMvBlockRef
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMvBlockRef;

/* AecDbDispRepMvBlockRefModel, AEC_DISP_REP_MVBLOCK_REF_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMvBlockRefModel
{
  Dwg_AECDbDispRepMvBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMvBlockRefModel;

/* AECDbDispRepMvBlockRefPlan100, AEC_AECDBDISPREPMVBLOCKREFPLAN100 (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMvBlockRefPlan100
{
  Dwg_AECDbDispRepMvBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMvBlockRefPlan100;

/* AECDbDispRepMvBlockRefPlan50, AEC_AECDBDISPREPMVBLOCKREFPLAN50 (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMvBlockRefPlan50
{
  Dwg_AECDbDispRepMvBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMvBlockRefPlan50;

/* AecDbDispRepMvBlockRefRcp, AEC_DISP_REP_MVBLOCK_REF_RCP (AecBase.tx) */
typedef struct _dwg_AECDbDispRepMvBlockRefRcp
{
  Dwg_AECDbDispRepMvBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbDispRepMvBlockRefRcp;

/* AecDbDispRepOpening, AEC_DISP_REP_OPENING (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpening
{
  Dwg_AECDbDispRepOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpening;

/* AecDbDispRepOpeningModel, AEC_DISP_REP_OPENING_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningModel
{
  Dwg_AECDbDispRepOpening base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningModel;

/* AecDbDispRepOpeningPlanCommon, AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningPlanCommon
{
  Dwg_AECDbDispRepOpening base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningPlanCommon;

/* AecDbDispRepOpeningPlanCommonHatched, AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningPlanCommonHatched
{
  Dwg_AECDbDispRepOpeningPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningPlanCommonHatched;

/* AECDbDispRepOpeningPlan100, AEC_DISPREPAECDBDISPREPOPENINGPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningPlan100
{
  Dwg_AECDbDispRepOpeningPlanCommonHatched base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningPlan100;

/* AECDbDispRepOpeningPlan50, AEC_DISPREPAECDBDISPREPOPENINGPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningPlan50
{
  Dwg_AECDbDispRepOpeningPlanCommonHatched base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningPlan50;

/* AecDbDispRepOpeningPlanReflected, AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningPlanReflected
{
  Dwg_AECDbDispRepOpeningPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningPlanReflected;

/* AecDbDispRepOpeningSillPlan, AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepOpeningSillPlan
{
  Dwg_AECDbDispRepOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbDispRepOpeningSillPlan;

/* AecDbDispRepPolygon, AEC_DISP_REP_POLYGON (AecBase.tx) */
typedef struct _dwg_AECDbDispRepPolygon
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepPolygon;

/* AecDbDispRepPolygonModel, AEC_DISP_REP_POLYGON_MODEL (AecBase.tx) */
typedef struct _dwg_AECDbDispRepPolygonModel
{
  Dwg_AECDbDispRepPolygon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepPolygonModel;

/* AecDbDispRepPolygonTrueColour, AEC_DISP_REP_POLYGON_TRUECOLOUR (AecBase.tx) */
typedef struct _dwg_AECDbDispRepPolygonTrueColour
{
  Dwg_AECDbDispRepPolygon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepPolygonTrueColour;

/* AecDbDispRepRailing, AEC_DISP_REP_RAILING (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRailing
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRailing;

/* AecDbDispRepRailingModel, AEC_DISP_REP_RAILING_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRailingModel
{
  Dwg_AECDbDispRepRailing base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRailingModel;

/* AecDbDispRepRailingPlan, AEC_DISP_REP_RAILING_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRailingPlan
{
  Dwg_AECDbDispRepRailing base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRailingPlan;

/* AecDbDispRepRailingPlanCommon, AEC_DISP_REP_RAILING_PLAN_COMMON (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRailingPlanCommon
{
  Dwg_AECDbDispRepRailingPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRailingPlanCommon;

/* AECDbDispRepRailingPlan100, AEC_DISP_REP_RAILING_PLAN_100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRailingPlan100
{
  Dwg_AECDbDispRepRailingPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRailingPlan100;

/* AECDbDispRepRailingPlan50, AEC_DISP_REP_RAILING_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRailingPlan50
{
  Dwg_AECDbDispRepRailingPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRailingPlan50;

/* AecDbDispRepRailingXSection, AEC_DISPREPRAILINGXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRailingXSection
{
  Dwg_AECDbDispRepRailing base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRailingXSection;

/* AecDbDispRepRoof, AEC_DISP_REP_ROOF (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoof
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoof;

/* AecDbDispRepRoofModel, AEC_DISP_REP_ROOF_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofModel
{
  Dwg_AECDbDispRepRoof base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofModel;

/* AecDbDispRepRoofPlan, AEC_DISP_REP_ROOF_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofPlan
{
  Dwg_AECDbDispRepRoof base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofPlan;

/* AECDbDispRepRoofPlan100, AEC_AECDBDISPREPROOFPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofPlan100
{
  Dwg_AECDbDispRepRoofPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofPlan100;

/* AECDbDispRepRoofPlan50, AEC_AECDBDISPREPROOFPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofPlan50
{
  Dwg_AECDbDispRepRoofPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofPlan50;

/* AecDbDispRepRoofPlanRcp, AEC_DISP_REP_ROOF_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofPlanRcp
{
  Dwg_AECDbDispRepRoofPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofPlanRcp;

/* AecDbDispRepRoofRcp, AEC_DISP_REP_ROOF_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofRcp
{
  Dwg_AECDbDispRepRoofPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofRcp;

/* AecDbDispRepSlab, AEC_DISP_REP_SLAB (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSlab
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSlab;

/* AecDbDispRepRoofSlab, AEC_DISP_REP_ROOFSLAB (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofSlab
{
  Dwg_AECDbDispRepSlab base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofSlab;

/* AecDbDispRepSlabModel, AEC_DISP_REP_SLAB_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSlabModel
{
  Dwg_AECDbDispRepSlab base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSlabModel;

/* AecDbDispRepRoofSlabModel, AEC_DISP_REP_ROOFSLAB_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofSlabModel
{
  Dwg_AECDbDispRepSlabModel base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofSlabModel;

/* AecDbDispRepSlabPlan, AEC_DISP_REP_SLAB_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSlabPlan
{
  Dwg_AECDbDispRepSlab base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSlabPlan;

/* AecDbDispRepRoofSlabPlan, AEC_DISP_REP_ROOFSLAB_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofSlabPlan
{
  Dwg_AECDbDispRepSlabPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofSlabPlan;

/* AECDbDispRepRoofSlabPlan100, AEC_AECDBDISPREPROOFSLABPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofSlabPlan100
{
  Dwg_AECDbDispRepRoofSlabPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofSlabPlan100;

/* AECDbDispRepRoofSlabPlan50, AEC_AECDBDISPREPROOFSLABPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofSlabPlan50
{
  Dwg_AECDbDispRepRoofSlabPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofSlabPlan50;

/* AecDbDispRepRoofSlabXSection, AEC_AECDBDISPREPROOFSLABXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofSlabXSection
{
  Dwg_AECDbDispRepRoofSlab base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofSlabXSection;

/* AecDbDispRepRoofXSection, AEC_AECDBDISPREPROOFXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepRoofXSection
{
  Dwg_AECDbDispRepRoof base;
  BITCODE_BS version;
} Dwg_AECDbDispRepRoofXSection;

/* AecDbDispRepScheduleTable, AEC_DISP_REP_SCHEDULE_TABLE (AecSchedule.tx) */
typedef struct _dwg_AECDbDispRepScheduleTable
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepScheduleTable;

/* AecDbDispRepSet, AEC_DISP_REP_SET (AecBase.tx) */
typedef struct _dwg_AECDbDispRepSet
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSet;

/* AECDbDispRepSlabPlan100, AEC_AECDBDISPREPSLABPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSlabPlan100
{
  Dwg_AECDbDispRepSlabPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSlabPlan100;

/* AECDbDispRepSlabPlan50, AEC_AECDBDISPREPSLABPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSlabPlan50
{
  Dwg_AECDbDispRepSlabPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSlabPlan50;

/* AecDbDispRepSlabXSection, AEC_AECDBDISPREPSLABXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSlabXSection
{
  Dwg_AECDbDispRepSlab base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSlabXSection;

/* AecDbDispRepSlice, AEC_DISP_REP_SLICE (AecBase.tx) */
typedef struct _dwg_AECDbDispRepSlice
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSlice;

/* AecDbDispRepSpace, AEC_DISP_REP_SPACE (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpace
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpace;

/* AecDbDispRepSpaceBoundary, AEC_DISP_REP_SPACE_BOUNDARY (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundary
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundary;

/* AecDbDispRepSpaceBoundaryDgrm, AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundaryDgrm
{
  Dwg_AECDbDispRepSpaceBoundary base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundaryDgrm;

/* AecDbDispRepSpaceBoundaryModel, AEC_DISP_REP_SPACE_BOUNDARY_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundaryModel
{
  Dwg_AECDbDispRepSpaceBoundary base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundaryModel;

/* AecDbDispRepSpaceBoundaryPlan, AEC_DISP_REP_SPACE_BOUNDARY_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundaryPlan
{
  Dwg_AECDbDispRepSpaceBoundary base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundaryPlan;

/* AECDbDispRepSpaceBoundaryPlan100, AEC_AECDBDISPREPSPACEBOUNDARYPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundaryPlan100
{
  Dwg_AECDbDispRepSpaceBoundaryPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundaryPlan100;

/* AECDbDispRepSpaceBoundaryPlan50, AEC_AECDBDISPREPSPACEBOUNDARYPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundaryPlan50
{
  Dwg_AECDbDispRepSpaceBoundaryPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundaryPlan50;

/* AecDbDispRepSpaceBoundarySketch, AEC_DISP_REP_SPACE_BOUNDARY_SCHEM (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundarySketch
{
  Dwg_AECDbDispRepSpaceBoundary base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundarySketch;

/* AecDbDispRepSpaceBoundaryXSection, AEC_AECDBDISPREPSPACEBOUNDARYXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceBoundaryXSection
{
  Dwg_AECDbDispRepSpaceBoundary base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceBoundaryXSection;

/* AecDbDispRepSpaceDecomposed, AEC_DISP_REP_SPACE_DECOMPOSED (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceDecomposed
{
  Dwg_AECDbDispRepSpace base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceDecomposed;

/* AecDbDispRepSpaceModel, AEC_DISP_REP_SPACE_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceModel
{
  Dwg_AECDbDispRepSpace base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceModel;

/* AecDbDispRepSpacePlan, AEC_DISP_REP_SPACE_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpacePlan
{
  Dwg_AECDbDispRepSpace base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpacePlan;

/* AECDbDispRepSpacePlan100, AEC_AECDBDISPREPSPACEPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpacePlan100
{
  Dwg_AECDbDispRepSpacePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpacePlan100;

/* AECDbDispRepSpacePlan50, AEC_AECDBDISPREPSPACEPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpacePlan50
{
  Dwg_AECDbDispRepSpacePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpacePlan50;

/* AecDbDispRepSpaceRcp, AEC_DISP_REP_SPACE_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceRcp
{
  Dwg_AECDbDispRepSpacePlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceRcp;

/* AecDbDispRepSpaceVolume, AEC_DISP_REP_SPACE_VOLUME (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceVolume
{
  Dwg_AECDbDispRepSpace base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceVolume;

/* AecDbDispRepSpaceXSection, AEC_AECDBDISPREPSPACEXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepSpaceXSection
{
  Dwg_AECDbDispRepSpace base;
  BITCODE_BS version;
} Dwg_AECDbDispRepSpaceXSection;

/* AecDbDispRepStair, AEC_DISP_REP_STAIR (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStair
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStair;

/* AecDbDispRepStairModel, AEC_DISP_REP_STAIR_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairModel
{
  Dwg_AECDbDispRepStair base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairModel;

/* AecDbDispRepStairPlan, AEC_DISP_REP_STAIR_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairPlan
{
  Dwg_AECDbDispRepStair base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairPlan;

/* AecDbDispRepStairPlanCommon, AEC_DISP_REP_STAIR_PLAN_COMMON (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairPlanCommon
{
  Dwg_AECDbDispRepStairPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairPlanCommon;

/* AECDbDispRepStairPlan100, AEC_DISP_REP_STAIR_PLAN_100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairPlan100
{
  Dwg_AECDbDispRepStairPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairPlan100;

/* AECDbDispRepStairPlan50, AEC_DISP_REP_STAIR_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairPlan50
{
  Dwg_AECDbDispRepStairPlanCommon base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairPlan50;

/* AecDbDispRepStairPlanOverlapping, AEC_DISP_REP_STAIR_PLAN_OVERLAPPING (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairPlanOverlapping
{
  Dwg_AECDbDispRepStairPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairPlanOverlapping;

/* AecDbDispRepStairRcp, AEC_DISP_REP_STAIR_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairRcp
{
  Dwg_AECDbDispRepStairPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairRcp;

/* AecDbDispRepStairXSection, AEC_DISPREPSTAIRXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepStairXSection
{
  Dwg_AECDbDispRepStair base;
  BITCODE_BS version;
} Dwg_AECDbDispRepStairXSection;

/* AecDbDispRepWall, AEC_DISP_REP_WALL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWall
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWall;

/* AecDbDispRepWallGraph, AEC_DISP_REP_WALL_GRAPH (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallGraph
{
  Dwg_AECDbDispRepWall base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallGraph;

/* AecDbDispRepWallModel, AEC_DISP_REP_WALL_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallModel
{
  Dwg_AECDbDispRepWall base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallModel;

/* AecDbDispRepWallPlan, AEC_DISP_REP_WALL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallPlan
{
  Dwg_AECDbDispRepWall base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallPlan;

/* AECDbDispRepWallPlan100, AEC_AECDBDISPREPWALLPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallPlan100
{
  Dwg_AECDbDispRepWallPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallPlan100;

/* AECDbDispRepWallPlan50, AEC_AECDBDISPREPWALLPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallPlan50
{
  Dwg_AECDbDispRepWallPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallPlan50;

/* AecDbDispRepWallRcp, AEC_DISP_REP_WALL_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallRcp
{
  Dwg_AECDbDispRepWallPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallRcp;

/* AecDbDispRepWallSchem, AEC_DISP_REP_WALL_SCHEM (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallSchem
{
  Dwg_AECDbDispRepWall base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallSchem;

/* AecDbDispRepWallXSection, AEC_DISPREPWALLXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWallXSection
{
  Dwg_AECDbDispRepWall base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWallXSection;

/* AecDbDispRepWindow, AEC_DISP_REP_WINDOW (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindow
{
  Dwg_AECDbDispRepOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindow;

/* AecDbDispRepWindowAssembly, AEC_DISP_REP_WINDOW_ASSEMBLY (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowAssembly
{
  Dwg_AECDbDispRepGridAssembly base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowAssembly;

/* AecDbDispRepWindowAssemblyModel, AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowAssemblyModel
{
  Dwg_AECDbDispRepWindowAssembly base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowAssemblyModel;

/* AecDbDispRepWindowAssemblyPlan, AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowAssemblyPlan
{
  Dwg_AECDbDispRepWindowAssembly base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowAssemblyPlan;

/* AECDbDispRepWindowAssemblyPlan100, AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowAssemblyPlan100
{
  Dwg_AECDbDispRepWindowAssemblyPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowAssemblyPlan100;

/* AECDbDispRepWindowAssemblyPlan50, AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowAssemblyPlan50
{
  Dwg_AECDbDispRepWindowAssemblyPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowAssemblyPlan50;

/* AecDbDispRepWindowAssemblySillPlan, AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowAssemblySillPlan
{
  Dwg_AECDbDispRepWindowAssembly base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowAssemblySillPlan;

/* AecDbDispRepWindowAssemblyXSection, AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowAssemblyXSection
{
  Dwg_AECDbDispRepWindowAssembly base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowAssemblyXSection;

/* AecDbDispRepWindowModel, AEC_DISP_REP_WINDOW_MODEL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowModel
{
  Dwg_AECDbDispRepWindow base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowModel;

/* AecDbDispRepWindowElev, AEC_DISP_REP_WINDOW_ELEV (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowElev
{
  Dwg_AECDbDispRepWindowModel base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowElev;

/* AecDbDispRepWindowPlan, AEC_DISP_REP_WINDOW_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowPlan
{
  Dwg_AECDbDispRepWindow base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowPlan;

/* AecDbDispRepWindowNominal, AEC_DISP_REP_WINDOW_NOMINAL (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowNominal
{
  Dwg_AECDbDispRepWindowPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowNominal;

/* AECDbDispRepWindowPlan100, AEC_DISP_REP_WINDOW_PLAN_100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowPlan100
{
  Dwg_AECDbDispRepWindowPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowPlan100;

/* AECDbDispRepWindowPlan50, AEC_DISP_REP_WINDOW_PLAN_50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowPlan50
{
  Dwg_AECDbDispRepWindowPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowPlan50;

/* AecDbDispRepWindowRcp, AEC_DISP_REP_WINDOW_RCP (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowRcp
{
  Dwg_AECDbDispRepWindowPlan base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowRcp;

/* AecDbDispRepWindowSillPlan, AEC_DISP_REP_WINDOW_SILL_PLAN (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowSillPlan
{
  Dwg_AECDbDispRepOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowSillPlan;

/* AecDbDispRepWindowXSection, AEC_AECDBDISPREPWINDOWXSECTION (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepWindowXSection
{
  Dwg_AECDbDispRepWindow base;
  BITCODE_BS version;
} Dwg_AECDbDispRepWindowXSection;

/* AecDbDispRepZone, AEC_DISP_REP_ZONE (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepZone
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AECDbDispRepZone;

/* AECDbDispRepZonePlan100, AEC_AECDBDISPREPZONE100 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepZonePlan100
{
  Dwg_AECDbDispRepZone base;
  BITCODE_BS version;
} Dwg_AECDbDispRepZonePlan100;

/* AECDbDispRepZonePlan50, AEC_AECDBDISPREPZONE50 (AecArchBase.tx) */
typedef struct _dwg_AECDbDispRepZonePlan50
{
  Dwg_AECDbDispRepZone base;
  BITCODE_BS version;
} Dwg_AECDbDispRepZonePlan50;

/* AecDbDisplayTheme, AEC_DISPLAYTHEME (AecBase.tx) */
typedef struct _dwg_AECDbDisplayTheme
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbDisplayTheme;

/* AecDbDisplayThemeStyle, AEC_DISPLAYTHEME_STYLE (AecBase.tx) */
typedef struct _dwg_AECDbDisplayThemeStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbDisplayThemeStyle;

/* AecDbOpeningBase, AEC_OPENINGBASE (AecArchBase.tx) */
typedef struct _dwg_AECDbOpeningBase
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbOpeningBase;

/* AecDbOpenFiller, AEC_OPENFILLER (AecArchBase.tx) */
typedef struct _dwg_AECDbOpenFiller
{
  Dwg_AECDbOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbOpenFiller;

/* AecDbDoor, AEC_DOOR (AecArchBase.tx) */
typedef struct _dwg_AECDbDoor
{
  Dwg_AECDbOpenFiller base;
  BITCODE_BS version;
} Dwg_AECDbDoor;

/* AecDbDoorStyle, AEC_DOOR_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbDoorStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbDoorStyle;

/* AecDbEndcapStyle, AEC_ENDCAP_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbEndcapStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbEndcapStyle;

/* AecDbEntRef, AEC_ENT_REF (AecBase.tx) */
typedef struct _dwg_AECDbEntRef
{
  Dwg_AECDbBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbEntRef;

/* AecDbLayerKeyStyle, AEC_LAYERKEY_STYLE (AecBase.tx) */
typedef struct _dwg_AECDbLayerKeyStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbLayerKeyStyle;

/* AecDbLayoutCurve, AEC_LAYOUT_CURVE (AecBase.tx) */
typedef struct _dwg_AECDbLayoutCurve
{
  Dwg_AECDbLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbLayoutCurve;

/* AecDbVolumeLayoutTool, AEC_VOLUME_LAYOUT_TOOL (AecBase.tx) */
typedef struct _dwg_AECDbVolumeLayoutTool
{
  Dwg_AECDbCellLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbVolumeLayoutTool;

/* AecDbLayoutGrid3d, AEC_LAYOUT_GRID3D (AecBase.tx) */
typedef struct _dwg_AECDbLayoutGrid3d
{
  Dwg_AECDbVolumeLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbLayoutGrid3d;

/* AecDbListDefinition, AEC_LIST_DEF (AecBase.tx) */
typedef struct _dwg_AECDbListDefinition
{
  Dwg_AECDbClassificationSystemDef base;
  BITCODE_BS version;
} Dwg_AECDbListDefinition;

/* AecDbListItem, AEC_LIST_DEF (AecBase.tx) */
typedef struct _dwg_AECDbListItem
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbListItem;

/* AecDbMaskBlockDef, AEC_MASKBLOCK_DEF (AecBase.tx) */
typedef struct _dwg_AECDbMaskBlockDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbMaskBlockDef;

/* AecDbMaskBlockRef, AEC_MASKBLOCK_REF (AecBase.tx) */
typedef struct _dwg_AECDbMaskBlockRef
{
  Dwg_AECDbBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbMaskBlockRef;

/* AecDbMassElem, AEC_MASS_ELEM (AecBase.tx) */
typedef struct _dwg_AECDbMassElem
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbMassElem;

/* AecDbMassElemStyle, AEC_MASS_ELEM_STYLE (AecBase.tx) */
typedef struct _dwg_AECDbMassElemStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbMassElemStyle;

/* AecDbMassGroup, AEC_MASS_GROUP (AecBase.tx) */
typedef struct _dwg_AECDbMassGroup
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbMassGroup;

/* AecDbMaterialDef, AEC_MATERIAL_DEF (AecBase.tx) */
typedef struct _dwg_AECDbMaterialDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbMaterialDef;

/* AecDbMvBlockDef, AEC_MVBLOCK_DEF (AecBase.tx) */
typedef struct _dwg_AECDbMvBlockDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbMvBlockDef;

/* AecDbMvBlockRef, AEC_MVBLOCK_REF (AecBase.tx) */
typedef struct _dwg_AECDbMvBlockRef
{
  Dwg_AECDbBlockRef base;
  BITCODE_BS version;
} Dwg_AECDbMvBlockRef;

/* AecDbMvBlockRefAnnoScaleContextData, AEC_MVBLOCKREFCONTEXTDATA (AecBase.tx) */
typedef struct _dwg_AECDbMvBlockRefAnnoScaleContextData
{
  BITCODE_B unused;
} Dwg_AECDbMvBlockRefAnnoScaleContextData;

/* AecDbObjectGeometryVersionContainer, AEC_OBJECT_GEOMETRY_VERSION_CONTAINER (AecBase.tx) */
typedef struct _dwg_AECDbObjectGeometryVersionContainer
{
  Dwg_AECDbObject base;
  BITCODE_BS version;
} Dwg_AECDbObjectGeometryVersionContainer;

/* AecDbObjectIdNotificationData, imp class 189 (AecBase.tx) */
typedef struct _dwg_AECDbObjectIdNotificationData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_RC object_ref_type;
  BITCODE_H object_ref_target;
  BITCODE_H object_ref_target_h4;
  BITCODE_T object_ref_handle;
  BITCODE_H object_ref_target_h5;
  BITCODE_H object_ref_path;
  BITCODE_H object_ref_target_h4x;
  BITCODE_RC object_ref_flags;
  BITCODE_T object_ref_handle_x;
  BITCODE_H object_ref_path_x;
  BITCODE_RC flags;
  BITCODE_T object_version_guid;
} Dwg_AECDbObjectIdNotificationData;

/* AecDbOpening, AEC_OPENING (AecArchBase.tx) */
typedef struct _dwg_AECDbOpening
{
  Dwg_AECDbOpeningBase base;
  BITCODE_BS version;
} Dwg_AECDbOpening;

/* AecDbOpeningEndcapStyle, AEC_FRAME_DEF (AecArchBase.tx) */
typedef struct _dwg_AECDbOpeningEndcapStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbOpeningEndcapStyle;

/* AecDbPoint, AEC_POINT (AecBase.tx) */
typedef struct _dwg_AECDbPoint
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbPoint;

/* AecDbPolygon, AEC_POLYGON (AecBase.tx) */
typedef struct _dwg_AECDbPolygon
{
  Dwg_AECDbCellLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbPolygon;

/* AecDbPolygonStyle, AEC_POLYGON_STYLE (AecBase.tx) */
typedef struct _dwg_AECDbPolygonStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbPolygonStyle;

/* AecDbProfileDef, AEC_PROFILE_DEF (AecBase.tx) */
typedef struct _dwg_AECDbProfileDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbProfileDef;

/* AecDbPropSetOverrideContainer, AEC_PROP_SET_OVERRIDE_CONTAINER (AecScheduleData.tx) */
typedef struct _dwg_AECDbPropSetOverrideContainer
{
  Dwg_AECDbObject base;
  BITCODE_BS version;
} Dwg_AECDbPropSetOverrideContainer;

/* AecDbPropertySet (AecScheduleData.tx) */
typedef struct _dwg_AECDbPropertySet
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbPropertySet;

/* AecDbPropertySetDef, AEC_PROPERTY_SET_DEF (AecScheduleData.tx) */
typedef struct _dwg_AECDbPropertySetDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbPropertySetDef;

/* AecDbRailing, AEC_RAILING (AecArchBase.tx) */
typedef struct _dwg_AECDbRailing
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbRailing;

/* AecDbRailingStyle, AEC_RAILING_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbRailingStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbRailingStyle;

/* AecDbRefDoc, AEC_REF_DOC (AecBase.tx) */
typedef struct _dwg_AECDbRefDoc
{
  Dwg_AECDbObject base;
  BITCODE_BS version;
  BITCODE_T reference;
} Dwg_AECDbRefDoc;

/* AecDbRoof, AEC_ROOF (AecArchBase.tx) */
typedef struct _dwg_AECDbRoof
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbRoof;

/* AecDbSlabBase, AEC_SLABBASE (AecArchBase.tx) */
typedef struct _dwg_AECDbSlabBase
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbSlabBase;

/* AecDbRoofSlab, AEC_ROOFSLAB (AecArchBase.tx) */
typedef struct _dwg_AECDbRoofSlab
{
  Dwg_AECDbSlabBase base;
  BITCODE_BS version;
} Dwg_AECDbRoofSlab;

/* AecDbSlabEdgeStyle, AEC_SLABEDGE_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbSlabEdgeStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbSlabEdgeStyle;

/* AecDbRoofSlabEdgeStyle, AEC_ROOFSLABEDGE_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbRoofSlabEdgeStyle
{
  Dwg_AECDbSlabEdgeStyle base;
  BITCODE_BS version;
} Dwg_AECDbRoofSlabEdgeStyle;

/* AecDbSlabStyle, AEC_SLAB_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbSlabStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbSlabStyle;

/* AecDbRoofSlabStyle, AEC_ROOFSLAB_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbRoofSlabStyle
{
  Dwg_AECDbSlabStyle base;
  BITCODE_BS version;
} Dwg_AECDbRoofSlabStyle;

/* AecDbScheduleDataFormat, AEC_SCHEDULE_DATA_FORMAT (AecScheduleData.tx) */
typedef struct _dwg_AECDbScheduleDataFormat
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbScheduleDataFormat;

/* AecDbScheduleTable, AEC_SCHEDULE_TABLE (AecSchedule.tx) */
typedef struct _dwg_AECDbScheduleTable
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbScheduleTable;

/* AecDbScheduleTableStyle, AEC_SCHEDULE_TABLE_STYLE (AecSchedule.tx) */
typedef struct _dwg_AECDbScheduleTableStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbScheduleTableStyle;

/* AecDbSlab, AEC_SLAB (AecArchBase.tx) */
typedef struct _dwg_AECDbSlab
{
  Dwg_AECDbSlabBase base;
  BITCODE_BS version;
} Dwg_AECDbSlab;

/* AecDbSlice, AEC_SLICE (AecBase.tx) */
typedef struct _dwg_AECDbSlice
{
  Dwg_AECDbLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbSlice;

/* AecDbSpace, AEC_SPACE (AecArchBase.tx) */
typedef struct _dwg_AECDbSpace
{
  Dwg_AECDbCellLayoutTool base;
  BITCODE_BS version;
} Dwg_AECDbSpace;

/* AecDbSpaceBoundary, AEC_SPACE_BOUNDARY (AecArchBase.tx) */
typedef struct _dwg_AECDbSpaceBoundary
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbSpaceBoundary;

/* AEC_AECDbSPACEMODIFIER (AecArchBase.tx) */
typedef struct _dwg_AECDbSpaceModifier
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbSpaceModifier;

/* AecDbSpaceStyle, AEC_SPACE_STYLES (AecArchBase.tx) */
typedef struct _dwg_AECDbSpaceStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbSpaceStyle;

/* AecDbStair, AEC_STAIR (AecArchBase.tx) */
typedef struct _dwg_AECDbStair
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbStair;

/* AecDbStairStyle, AEC_STAIR_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbStairStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbStairStyle;

/* AecDbStairWinderStyle, AEC_STAIR_WINDER_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbStairWinderStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
  BITCODE_BS flags;
  BITCODE_H type;
  BITCODE_BS tread_in_turn;
  BITCODE_2RD initial_turn_point_offset;
} Dwg_AECDbStairWinderStyle;

/* AecDbStairWinderType, AEC_STAIR_WINDER_TYPE (AecArchBase.tx) */
typedef struct _dwg_AECDbStairWinderType
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
  BITCODE_BS bs70;
} Dwg_AECDbStairWinderType;

/* AecDbStairWinderTypeBalanced, AEC_STAIR_WINDER_TYPE_BALANCED (AecArchBase.tx) */
typedef struct _dwg_AECDbStairWinderTypeBalanced
{
  Dwg_AECDbStairWinderType base;
  BITCODE_BS version;
} Dwg_AECDbStairWinderTypeBalanced;

/* AecDbStairWinderTypeManual, AEC_STAIR_WINDER_TYPE_MANUAL (AecArchBase.tx) */
typedef struct _dwg_AECDbStairWinderTypeManual
{
  Dwg_AECDbStairWinderType base;
  BITCODE_BS version;
} Dwg_AECDbStairWinderTypeManual;

/* AecDbStairWinderTypeSinglePoint, AEC_STAIR_WINDER_TYPE_SINGLE_POINT (AecArchBase.tx) */
typedef struct _dwg_AECDbStairWinderTypeSinglePoint
{
  Dwg_AECDbStairWinderType base;
  BITCODE_BS version;
} Dwg_AECDbStairWinderTypeSinglePoint;

/* AecDbStdSizeOpeningList, AEC_STDSIZE_OPENINGS (AecArchBase.tx) */
typedef struct _dwg_AECDbStdSizeOpeningList
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbStdSizeOpeningList;

/* AecDbTextNote, AEC_TEXT_NOTE (AecBase.tx) */
typedef struct _dwg_AECDbTextNote
{
  Dwg_AECDbObject base;
  BITCODE_BS version;
  BITCODE_T note;
} Dwg_AECDbTextNote;

/* AecDbVars, AEC_VARS (AecBase.tx) */
typedef struct _dwg_AECDbVars
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbVars;

/* AecDbVarsArchBase, AEC_VARS_ARCHBASE (AecArchBase.tx) */
typedef struct _dwg_AECDbVarsArchBase
{
  Dwg_AECDbVars base;
  BITCODE_BS version;
  BITCODE_BS wall_dimension_mode;
  BITCODE_B default_door_measure_to;
  BITCODE_B default_window_measure_to;
  BITCODE_B wall_display_flags_a8;
  BITCODE_B wall_display_flags_a9;
  BITCODE_B wall_display_flags_aa;
  BITCODE_B wall_display_flags_ab;
  BITCODE_B wall_display_flags_ac;
  BITCODE_B wall_display_flags_ad;
  BITCODE_BD default_roof_thickness;
  BITCODE_BD default_space_height_above_ceiling;
  BITCODE_BD default_floor_boundary_thickness;
  BITCODE_BD default_ceiling_boundary_thickness;
  BITCODE_BD railing_handrail_height;
  BITCODE_BD railing_guardrail_height;
  BITCODE_BD railing_bottomrail_height;
  BITCODE_BD max_slope_riser_height;
  BITCODE_BD min_slope_riser_height;
  BITCODE_BD min_slope_tread_depth;
  BITCODE_BD max_slope_tread_depth;
  BITCODE_BD default_cleanup_radius;
  BITCODE_BD opt_slope_tread_depth;
  BITCODE_BD opt_slope_riser_height;
  BITCODE_B is_stair_presentation_format;
  BITCODE_BS stair_node_osnap;
  BITCODE_BS stair_min_flight_limit_type;
  BITCODE_BS stair_min_treads_per_flight;
  BITCODE_BD stair_min_height_per_flight;
  BITCODE_BS u_shape_stair_alignment;
  BITCODE_BD u_shape_stair_offset;
  BITCODE_BS stair_spiral_arc_constraint;
  BITCODE_BD stair_spiral_arc_total;
  BITCODE_BD stair_spiral_arc_per_tread;
  BITCODE_BD stair_spiral_radius;
  BITCODE_BD headroom_height;
  BITCODE_BD side_clearance;
  BITCODE_B stair_height_measure;
  BITCODE_BD autosnap_radius;
  BITCODE_B is_use_center_line_as_graph_line;
  BITCODE_B is_autosnap_wall_baselines;
  BITCODE_B is_autosnap_grid_edited_baselines;
  BITCODE_BS stair_max_flight_limit_type;
  BITCODE_BS stair_max_treads_per_flight;
  BITCODE_BD stair_max_height_per_flight;
  BITCODE_B unknown_138;
  BITCODE_RCd unknown_148;
  BITCODE_B auto_detect_adjacencies;
  BITCODE_B display_attach_changes_warnings;
  BITCODE_BD max_auto_adjacency_dist;
  BITCODE_T space_offset_standard;
  BITCODE_T unknown_160;
  BITCODE_BD space_maximum_gap_size;
} Dwg_AECDbVarsArchBase;

/* AecDbVarsDwgSetup, AEC_VARS_DWG_SETUP (AecBase.tx) */
typedef struct _dwg_AECDbVarsDwgSetup
{
  Dwg_AECDbVars base;
  BITCODE_BS version;
  BITCODE_B is_scale_on_insert_enabled;
  BITCODE_BS linear_unit;
  BITCODE_BS linear_disp_format;
  BITCODE_BS linear_precision;
  BITCODE_BS angular_disp_format;
  BITCODE_BS angular_azimuth_old;
  BITCODE_BS angular_precision;
  BITCODE_BS angular_azimuth;
  BITCODE_BS elevation_precision;
  BITCODE_BS coordinate_precision;
  BITCODE_3BD dwg_base_pt;
  BITCODE_3BD base_pt_ne;
  BITCODE_BD north_rotation_degrees;
  BITCODE_BD drawing_scale;
  BITCODE_BD vertical_scale;
  BITCODE_BD text_height;
  BITCODE_BS area_display_unit;
  BITCODE_BS area_precision;
  BITCODE_T area_suffix;
  BITCODE_BS volume_display_unit;
  BITCODE_BS volume_precision;
  BITCODE_T volume_suffix;
  BITCODE_BL civil_state_flag1;
  BITCODE_BL civil_state_flag2;
  BITCODE_BL civil_state_flag3;
  BITCODE_BS civil_dimaltd;
  BITCODE_T civil_text_style;
  BITCODE_T civil_dimpost;
  BITCODE_T civil_dimapost;
  BITCODE_BD civil_dimexo;
  BITCODE_BD civil_dimscale;
  BITCODE_BD civil_dimaltf;
  BITCODE_T layer_standard;
  BITCODE_T unknown_110;
  BITCODE_H unknown_120;
  BITCODE_BD facet_deviation;
  BITCODE_T layer_file;
  BITCODE_B is_superscript_mm_used;
  BITCODE_B is_trailing_zeroes_for_superscript_suppressed;
  BITCODE_B elevation_label_plus;
  BITCODE_B elevation_label_plus_minus;
  BITCODE_BS current_dim_unit;
  BITCODE_B create_dim_override;
  BITCODE_B non_x_ref_configurations;
  BITCODE_BS max_facets_on_circle;
  BITCODE_B always_import_layer_key_style;
  BITCODE_BL last_layer_style_update_time_low;
  BITCODE_BL last_layer_style_update_time_high;
  BITCODE_RCd version_history_flags_rc;
  BITCODE_BL version_history_flags;
  BITCODE_BS unknown_16e;
  BITCODE_BS unknown_170;
  BITCODE_BS unknown_172;
  BITCODE_BS unknown_174;
  BITCODE_T unknown_178;
  BITCODE_B is_geometry_sharing_enabled;
} Dwg_AECDbVarsDwgSetup;

/* AecDbVarsMunich, AEC_VARS_MUNICH (AecArchDACHBase.tx) */
typedef struct _dwg_AECDbVarsMunich
{
  Dwg_AECDbVars base;
  BITCODE_BS version;
  BITCODE_B unknown_178;
  BITCODE_T width_opening;
  BITCODE_T height_opening;
  BITCODE_T sill_height_opening;
  BITCODE_T head_height_opening;
  BITCODE_T width_window;
  BITCODE_T height_window;
  BITCODE_T sill_height_window;
  BITCODE_T head_height_window;
  BITCODE_T rough_width_opening;
  BITCODE_T rough_height_opening;
  BITCODE_T width_door;
  BITCODE_T height_door;
  BITCODE_T sill_height_door;
  BITCODE_T head_height_door;
  BITCODE_T rough_width_door;
  BITCODE_T rough_height_door;
  BITCODE_T stair_prefix;
  BITCODE_B is_update_points_immediately;
  BITCODE_BL num_scaled_dim_styles;
  BITCODE_H *scaled_dim_styles;
  BITCODE_BS underline_override;
  BITCODE_BS is_display_door_label_in_cent;
  BITCODE_BS is_display_window_label_in_cent;
  BITCODE_BS is_display_opening_label_in_cent;
  BITCODE_BS is_display_stair_label_in_cent;
  BITCODE_B unknown_184;
} Dwg_AECDbVarsMunich;

/* AecDbWall, AEC_WALL (AecArchBase.tx) */
typedef struct _dwg_AECDbWall
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbWall;

/* AecDbWallModStyle, AEC_WALLMOD_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbWallModStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbWallModStyle;

/* AecDbWallStyle, AEC_WALL_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbWallStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbWallStyle;

/* AecDbWindow, AEC_WINDOW (AecArchBase.tx) */
typedef struct _dwg_AECDbWindow
{
  Dwg_AECDbOpenFiller base;
  BITCODE_BS version;
} Dwg_AECDbWindow;

/* AecDbWindowAssembly, AEC_WINDOW_ASSEMBLY (AecArchBase.tx) */
typedef struct _dwg_AECDbWindowAssembly
{
  Dwg_AECDbGridAssembly base;
  BITCODE_BS version;
} Dwg_AECDbWindowAssembly;

/* AecDbWindowAssemblyStyle, AEC_WINDOW_ASSEMBLY_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbWindowAssemblyStyle
{
  Dwg_AECDbGridAssemblyStyle base;
  BITCODE_BS version;
} Dwg_AECDbWindowAssemblyStyle;

/* AecDbWindowStyle, AEC_WINDOW_STYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbWindowStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbWindowStyle;

/* AecDbZone, AEC_ZONE (AecArchBase.tx) */
typedef struct _dwg_AECDbZone
{
  Dwg_AECDbGeo base;
  BITCODE_BS version;
} Dwg_AECDbZone;

/* AecDbZoneDef, AEC_AECDBZONEDEF (AecArchBase.tx) */
typedef struct _dwg_AECDbZoneDef
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbZoneDef;

/* AecDbZoneStyle, AEC_AECDBZONESTYLE (AecArchBase.tx) */
typedef struct _dwg_AECDbZoneStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECDbZoneStyle;

/* AecDimensionOverride (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
} Dwg_AECDimensionOverride;

/* AecDimensionOverrideData (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECDimensionOverrideData;

/* AecDimensionOverrideDataOffset, imp class 5008 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideDataOffset
{
  Dwg_AECDimensionOverrideData base;
  BITCODE_BS version;
  BITCODE_3BD offset;
} Dwg_AECDimensionOverrideDataOffset;

typedef struct _dwg_AECDimensionOverrideDataTargetExtLinePositions_components
{
  BITCODE_BS component_id;
  BITCODE_BS component_mode_1;
  BITCODE_BS component_mode_2;
  BITCODE_BS component_mode_4;
} Dwg_AECDimensionOverrideDataTargetExtLinePositions_components;

/* AecDimensionOverrideDataTargetExtLinePositions, imp class 5015 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideDataTargetExtLinePositions
{
  Dwg_AECDimensionOverrideData base;
  BITCODE_BS version;
  BITCODE_BS target_mode_1;
  BITCODE_BS target_mode_2;
  BITCODE_BS target_mode_4;
  BITCODE_BS facing_side;
  BITCODE_BL num_components;
  Dwg_AECDimensionOverrideDataTargetExtLinePositions_components *components;
} Dwg_AECDimensionOverrideDataTargetExtLinePositions;

/* AecDimensionOverrideDataText, imp class 5009 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideDataText
{
  Dwg_AECDimensionOverrideData base;
  BITCODE_BS version;
  BITCODE_B unknown_40;
  BITCODE_B unknown_41;
  BITCODE_B is_use_text_measurement;
  BITCODE_BD measurement_d;
  BITCODE_B is_visible;
  BITCODE_T measurement_s;
  BITCODE_B is_underline;
  BITCODE_T prefix;
  BITCODE_T suffix;
} Dwg_AECDimensionOverrideDataText;

/* AecDimensionOverrideDataVisibility, imp class 5010 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideDataVisibility
{
  Dwg_AECDimensionOverrideData base;
  BITCODE_BS version;
  BITCODE_B is_visible;
} Dwg_AECDimensionOverrideDataVisibility;

/* AECDimensionOverrideDimTarget, imp class 5014 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideDimTarget
{
  Dwg_AECDimensionOverride base;
  BITCODE_BS version;
} Dwg_AECDimensionOverrideDimTarget;

/* AecDimensionOverrideExtLine, imp class 5006 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideExtLine
{
  Dwg_AECDimensionOverride base;
  BITCODE_BS version;
} Dwg_AECDimensionOverrideExtLine;

/* AecDimensionOverrideKeyLogical (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideKeyLogical
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECDimensionOverrideKeyLogical;

/* AECDimensionOverrideKeyDimTarget (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideKeyDimTarget
{
  Dwg_AECDimensionOverrideKeyLogical base;
  BITCODE_BS version;
  BITCODE_RC target_type;
  BITCODE_H target_soft_target;
  BITCODE_H target_target;
  BITCODE_RC target_flag;
  BITCODE_T target_handle;
  BITCODE_H target_path;
} Dwg_AECDimensionOverrideKeyDimTarget;

/* AECDimensionOverrideKeyDimTargetComponents, imp class 5017 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideKeyDimTargetComponents
{
  Dwg_AECDimensionOverrideKeyDimTarget base;
  BITCODE_BS version;
  BITCODE_RC target_style_type;
  BITCODE_H target_style_soft_target;
  BITCODE_H target_style_target;
  BITCODE_RC target_style_flag;
  BITCODE_T target_style_handle;
  BITCODE_H target_style_path;
  BITCODE_BS dimension_rule;
} Dwg_AECDimensionOverrideKeyDimTargetComponents;

typedef struct _dwg_AECDimensionOverrideKeyExtensionLine_points
{
  BITCODE_3BD point_location;
  BITCODE_BS point_type;
  BITCODE_BS point_category;
  BITCODE_BS point_index;
  BITCODE_BL point_type_bl;
  BITCODE_BL point_category_bl;
  BITCODE_BL point_index_bl;
  BITCODE_T point_group;
  BITCODE_RC point_primary_object_type;
  BITCODE_H point_primary_object_soft_target;
  BITCODE_H point_primary_object_target;
  BITCODE_RC point_primary_object_flag;
  BITCODE_T point_primary_object_handle;
  BITCODE_H point_primary_object_path;
  BITCODE_RC point_secondary_object_type;
  BITCODE_H point_secondary_object_soft_target;
  BITCODE_H point_secondary_object_target;
  BITCODE_RC point_secondary_object_flag;
  BITCODE_T point_secondary_object_handle;
  BITCODE_H point_secondary_object_path;
  BITCODE_BS point_tag;
} Dwg_AECDimensionOverrideKeyExtensionLine_points;

/* AecDimensionOverrideKeyExtensionLine, imp class 5011 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideKeyExtensionLine
{
  Dwg_AECDimensionOverrideKeyLogical base;
  BITCODE_BS version;
  BITCODE_BL num_points;
  Dwg_AECDimensionOverrideKeyExtensionLine_points *points;
} Dwg_AECDimensionOverrideKeyExtensionLine;

typedef struct _dwg_AECDimensionOverrideKeySegment_start_points
{
  BITCODE_3BD start_point_location;
  BITCODE_BS start_point_type;
  BITCODE_BS start_point_category;
  BITCODE_BS start_point_index;
  BITCODE_BL start_point_type_bl;
  BITCODE_BL start_point_category_bl;
  BITCODE_BL start_point_index_bl;
  BITCODE_T start_point_group;
  BITCODE_RC start_point_primary_object_type;
  BITCODE_H start_point_primary_object_soft_target;
  BITCODE_H start_point_primary_object_target;
  BITCODE_RC start_point_primary_object_flag;
  BITCODE_T start_point_primary_object_handle;
  BITCODE_H start_point_primary_object_path;
  BITCODE_RC start_point_secondary_object_type;
  BITCODE_H start_point_secondary_object_soft_target;
  BITCODE_H start_point_secondary_object_target;
  BITCODE_RC start_point_secondary_object_flag;
  BITCODE_T start_point_secondary_object_handle;
  BITCODE_H start_point_secondary_object_path;
  BITCODE_BS start_point_tag;
} Dwg_AECDimensionOverrideKeySegment_start_points;

typedef struct _dwg_AECDimensionOverrideKeySegment_end_points
{
  BITCODE_3BD end_point_location;
  BITCODE_BS end_point_type;
  BITCODE_BS end_point_category;
  BITCODE_BS end_point_index;
  BITCODE_BL end_point_type_bl;
  BITCODE_BL end_point_category_bl;
  BITCODE_BL end_point_index_bl;
  BITCODE_T end_point_group;
  BITCODE_RC end_point_primary_object_type;
  BITCODE_H end_point_primary_object_soft_target;
  BITCODE_H end_point_primary_object_target;
  BITCODE_RC end_point_primary_object_flag;
  BITCODE_T end_point_primary_object_handle;
  BITCODE_H end_point_primary_object_path;
  BITCODE_RC end_point_secondary_object_type;
  BITCODE_H end_point_secondary_object_soft_target;
  BITCODE_H end_point_secondary_object_target;
  BITCODE_RC end_point_secondary_object_flag;
  BITCODE_T end_point_secondary_object_handle;
  BITCODE_H end_point_secondary_object_path;
  BITCODE_BS end_point_tag;
} Dwg_AECDimensionOverrideKeySegment_end_points;

/* AecDimensionOverrideKeySegment, imp class 5012 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideKeySegment
{
  Dwg_AECDimensionOverrideKeyLogical base;
  BITCODE_BS version;
  BITCODE_BL num_start_points;
  Dwg_AECDimensionOverrideKeySegment_start_points *start_points;
  BITCODE_BL num_end_points;
  Dwg_AECDimensionOverrideKeySegment_end_points *end_points;
} Dwg_AECDimensionOverrideKeySegment;

/* AecDimensionOverrideKeySegmentAtIndex, imp class 5013 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideKeySegmentAtIndex
{
  Dwg_AECDimensionOverrideKeySegment base;
  BITCODE_BS version;
  BITCODE_BL index;
} Dwg_AECDimensionOverrideKeySegmentAtIndex;

/* AecDimensionOverrideSegment, imp class 5007 (AecArchDACHBase.tx) */
typedef struct _dwg_AECDimensionOverrideSegment
{
  Dwg_AECDimensionOverride base;
  BITCODE_BS version;
} Dwg_AECDimensionOverrideSegment;

/* AecDispComp2dSection, imp class 125 (AecBase.tx) */
typedef struct _dwg_AECDispComp2dSection
{
  Dwg_AECDispCompEnt base;
  BITCODE_BS version;
  BITCODE_T component_name;
} Dwg_AECDispComp2dSection;

/* AecDispCompGaCustom, imp class 660 (AecBase.tx) */
typedef struct _dwg_AECDispCompGaCustom
{
  Dwg_AECDispCompEnt base;
  BITCODE_BS version;
  BITCODE_BS component_type;
  BITCODE_T name;
  Dwg_AEC_ImpObj obj_d8;
} Dwg_AECDispCompGaCustom;

/* AecDispCompHatch, imp class 10 (AecBase.tx) */
typedef struct _dwg_AECDispCompHatch
{
  Dwg_AECDispCompEnt base;
  BITCODE_BS version;
  BITCODE_BS hatch_type;
  BITCODE_T name;
  BITCODE_BD custom_spacing;
  BITCODE_BD angle;
  BITCODE_B orientation;
  BITCODE_BD user_defined_spacing;
  BITCODE_B is_double;
  BITCODE_BD offset_x;
  BITCODE_BD offset_y;
  BITCODE_B unknown_110;
  BITCODE_BD unknown_118;
  BITCODE_BD unknown_120;
} Dwg_AECDispCompHatch;

/* AecDisplayThemeCellFormat, imp class 190 (AecBase.tx) */
typedef struct _dwg_AECDisplayThemeCellFormat
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H text_style;
  BITCODE_BD height;
  BITCODE_BD gap;
  BITCODE_BS rotation;
  BITCODE_BS symbol;
  BITCODE_RC unknown_54;
  BITCODE_T title;
} Dwg_AECDisplayThemeCellFormat;

/* AecDisplayThemeComponentBase, imp class 191 (AecBase.tx) */
typedef struct _dwg_AECDisplayThemeComponentBase
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  Dwg_AEC_ImpObj obj_40;
  BITCODE_RC unknown_48;
  Dwg_AEC_ImpObj obj_50;
} Dwg_AECDisplayThemeComponentBase;

typedef struct _dwg_AECDisplayThemeRuleBase_value_items
{
  BITCODE_BS value_item_type;
  BITCODE_BL value_item_long;
  BITCODE_BD value_item_real;
  BITCODE_T value_item_text;
  BITCODE_B value_item_bool;
} Dwg_AECDisplayThemeRuleBase_value_items;

/* AecDisplayThemeRuleBase (AecBase.tx) */
typedef struct _dwg_AECDisplayThemeRuleBase
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_RC unknown_38;
  Dwg_AECImpArray sub_rules;
  BITCODE_BS type;
  BITCODE_BS condition;
  BITCODE_BS operator_;
  BITCODE_BS value_type;
  BITCODE_BL value_long;
  BITCODE_BD value_real;
  BITCODE_T value_text;
  BITCODE_B value_bool;
  BITCODE_BL num_value_items;
  Dwg_AECDisplayThemeRuleBase_value_items *value_items;
} Dwg_AECDisplayThemeRuleBase;

/* AecDisplayThemeScheduleDataRule, imp class 1018 (AecScheduleData.tx) */
typedef struct _dwg_AECDisplayThemeScheduleDataRule
{
  Dwg_AECDisplayThemeRuleBase base;
  BITCODE_BS version;
  BITCODE_H property_set_def;
  BITCODE_BL property_def_index;
} Dwg_AECDisplayThemeScheduleDataRule;

/* AecMuntinsBlock (AecArchBase.tx) */
typedef struct _dwg_AECMuntinsBlock
{
  Dwg_AECDispCompEnt base;
} Dwg_AECMuntinsBlock;

/* AecDoorMuntinsBlock, imp class 664 (AecArchBase.tx) */
typedef struct _dwg_AECDoorMuntinsBlock
{
  Dwg_AECMuntinsBlock base;
  BITCODE_BS version;
  BITCODE_T t2;
  BITCODE_BD bd40;
  BITCODE_BD bd41;
  BITCODE_BD bd42;
  BITCODE_B b70;
  BITCODE_B b71;
  BITCODE_BS bs280;
  BITCODE_RCd rc281;
  BITCODE_RCd rc282;
  BITCODE_RCd rc283;
  BITCODE_RCd rc284;
  BITCODE_RCd rc285;
  BITCODE_RCd rc286;
  BITCODE_RCd rc288;
  BITCODE_RCd rc287;
  BITCODE_BD unknown_108;
  BITCODE_BD unknown_110;
} Dwg_AECDoorMuntinsBlock;

/* AecEdgeJointConnection, imp class 506 (AecArchBase.tx) */
typedef struct _dwg_AECEdgeJointConnection
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_2RD direction;
  BITCODE_BS bs70;
} Dwg_AECEdgeJointConnection;

/* AecFormulaData (AecScheduleData.tx) */
typedef struct _dwg_AECFormulaData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECFormulaData;

/* AecFormulaDataProp, imp class 1015 (AecScheduleData.tx) */
typedef struct _dwg_AECFormulaDataProp
{
  Dwg_AECFormulaData base;
  BITCODE_BS version;
  BITCODE_H data_format;
  BITCODE_H property_set_def;
  BITCODE_BL property_def_index;
  BITCODE_B is_local;
} Dwg_AECFormulaDataProp;

/* AecFormulaDataQuantity, imp class 1016 (AecScheduleData.tx) */
typedef struct _dwg_AECFormulaDataQuantity
{
  Dwg_AECFormulaData base;
  BITCODE_BS version;
} Dwg_AECFormulaDataQuantity;

/* AECImpObj (AecArchBase.tx) */
typedef struct _dwg_AECSpaceSurfaceData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_BL surface_type;
  BITCODE_H style;
  BITCODE_H properties;
  BITCODE_BD thickness;
  Dwg_AECImpArray array_60;
} Dwg_AECSpaceSurfaceData;

/* AecGeProfile, imp class 31 (AecBase.tx) */
typedef struct _dwg_AECGeProfile
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECImpArray rings;
  BITCODE_BS unknown_78;
  Dwg_AEC_ImpObj attribute;
} Dwg_AECGeProfile;

/* AecFreeformSpaceSurface (AecArchBase.tx) */
typedef struct _dwg_AECFreeformSpaceSurface
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL face_id;
  BITCODE_3BD ecs_origin;
  BITCODE_3BD ecs_x_axis;
  BITCODE_3BD ecs_y_axis;
  BITCODE_3BD ecs_z_axis;
  Dwg_AECSpaceSurfaceData unknown_a0;
  Dwg_AECGeProfile unknown_140;
} Dwg_AECFreeformSpaceSurface;

/* AecSpaceSurfaceComponent, imp class 704 (AecArchBase.tx) */
typedef struct _dwg_AECSpaceSurfaceComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD height;
  BITCODE_BD width;
  BITCODE_BD unknown_50;
  BITCODE_BD location;
  BITCODE_T name;
  BITCODE_BL type;
  BITCODE_H style;
  BITCODE_B const_1;
  BITCODE_RC unknown_70;
  BITCODE_H properties;
} Dwg_AECSpaceSurfaceComponent;

/* AecFreeformSpaceSurfaceComponent (AecArchBase.tx) */
typedef struct _dwg_AECFreeformSpaceSurfaceComponent
{
  Dwg_AECSpaceSurfaceComponent base;
  BITCODE_BS version;
  Dwg_AECGeProfile profile;
  Dwg_AECSpaceSurfaceComponent unknown_component;
} Dwg_AECFreeformSpaceSurfaceComponent;

/* AecFreeformSpaceSurfaceCurved (AecArchBase.tx) */
typedef struct _dwg_AECFreeformSpaceSurfaceCurved
{
  Dwg_AECFreeformSpaceSurface base;
  BITCODE_BS version;
  BITCODE_BD deviation;
  Dwg_AECImpArray array_158;
} Dwg_AECFreeformSpaceSurfaceCurved;

/* AecFreeformSpaceSurfaceCylinder (AecArchBase.tx) */
typedef struct _dwg_AECFreeformSpaceSurfaceCylinder
{
  Dwg_AECFreeformSpaceSurfaceCurved base;
  BITCODE_BS version;
  BITCODE_BD radius;
  BITCODE_RC is_ccw;
} Dwg_AECFreeformSpaceSurfaceCylinder;

/* AecFreeformSpaceSurfacePlane (AecArchBase.tx) */
typedef struct _dwg_AECFreeformSpaceSurfacePlane
{
  Dwg_AECFreeformSpaceSurface base;
  BITCODE_BS version;
} Dwg_AECFreeformSpaceSurfacePlane;

/* AecGaCleanup (AecBase.tx) */
typedef struct _dwg_AECGaCleanup
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECGaCleanup;

/* AecGaCleanupButt, imp class 127 (AecBase.tx) */
typedef struct _dwg_AECGaCleanupButt
{
  Dwg_AECGaCleanup base;
  BITCODE_BS version;
  BITCODE_BD cut_offset;
} Dwg_AECGaCleanupButt;

/* AecGaCleanupMitreDouble, imp class 128 (AecBase.tx) */
typedef struct _dwg_AECGaCleanupMitreDouble
{
  Dwg_AECGaCleanup base;
  BITCODE_BS version;
  BITCODE_BD top_cut_offset;
  BITCODE_BD bottom_cut_offset;
  BITCODE_2RD middle_point_offset;
} Dwg_AECGaCleanupMitreDouble;

/* AecGaCleanupMitreSingle, imp class 129 (AecBase.tx) */
typedef struct _dwg_AECGaCleanupMitreSingle
{
  Dwg_AECGaCleanup base;
  BITCODE_BS version;
  BITCODE_BD top_cut_offset;
  BITCODE_BD bottom_cut_offset;
} Dwg_AECGaCleanupMitreSingle;

/* AecGaComponentSet, imp class 130 (AecBase.tx) */
typedef struct _dwg_AECGaComponentSet
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS next_index;
  Dwg_AECImpArray array_40;
  Dwg_AECImpArray array_80;
  Dwg_AECImpArray array_c0;
  Dwg_AECImpArray array_100;
} Dwg_AECGaComponentSet;

/* AecGaCustomBlock, imp class 661 (AecBase.tx) */
typedef struct _dwg_AECGaCustomBlock
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS x_position;
  BITCODE_H block;
  BITCODE_3BD insertion_offset;
} Dwg_AECGaCustomBlock;

/* AecGaInterference, imp class 131 (AecBase.tx) */
typedef struct _dwg_AECGaInterference
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H interference_object;
  BITCODE_BS bs70;
} Dwg_AECGaInterference;

typedef struct _dwg_AECGeCompCurve2d_vertices
{
  BITCODE_B vertex_is_line;
  BITCODE_BD vertex_x;
  BITCODE_BD vertex_y;
  BITCODE_BD vertex_bulge;
} Dwg_AECGeCompCurve2d_vertices;

/* AecGeCompCurve2d, imp class 11 (AecBase.tx) */
typedef struct _dwg_AECGeCompCurve2d
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS segments_obj_version;
  BITCODE_T segments_name;
  BITCODE_BS segments_version;
  BITCODE_BL num_segments;
  Dwg_AEC_ImpObj *segments;
  BITCODE_BS unknown_78;
  BITCODE_B is_closed;
  Dwg_AECGeCompCurve2d_vertices *vertices;
  BITCODE_BD end_point_x;
  BITCODE_BD end_point_y;
  Dwg_AEC_ImpObj attribute;
} Dwg_AECGeCompCurve2d;

/* AecGeSegment2d, imp class 33 (AecBase.tx) */
typedef struct _dwg_AECGeSegment2d
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS flags;
  BITCODE_RC position;
  Dwg_AEC_ImpObj attribute;
} Dwg_AECGeSegment2d;

/* AecGeCompSegment, imp class 522 (AecBase.tx) */
typedef struct _dwg_AECGeCompSegment
{
  Dwg_AECGeSegment2d base;
  BITCODE_BS version;
  BITCODE_BS gs_marker;
} Dwg_AECGeCompSegment;

/* AecGeGridAssemblyDef (AecBase.tx) */
typedef struct _dwg_AECGeGridAssemblyDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECImpArray array_38;
  Dwg_AECImpArray array_78;
  Dwg_AECImpArray array_b8;
  Dwg_AEC_ImpObj obj_f8;
  Dwg_AEC_ImpObj obj_100;
  Dwg_AEC_ImpObj obj_108;
  BITCODE_T name;
} Dwg_AECGeGridAssemblyDef;

/* AecGeCustomAssemblyDef, imp class 132 (AecBase.tx) */
typedef struct _dwg_AECGeCustomAssemblyDef
{
  Dwg_AECGeGridAssemblyDef base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_120;
} Dwg_AECGeCustomAssemblyDef;

/* AecGeCustomGrid, imp class 12 (AecBase.tx) */
typedef struct _dwg_AECGeCustomGrid
{
  Dwg_AECGeGridAssemblyDef base;
  BITCODE_BS version;
  BITCODE_BL next_segment_index;
  BITCODE_BL next_node_index;
  BITCODE_BL bl92;
  BITCODE_BL bl93;
  Dwg_AECImpArray segments;
  Dwg_AECImpArray nodes;
  Dwg_AECImpArray array_1b0;
} Dwg_AECGeCustomGrid;

/* AecGeCustomGridSegment, imp class 13 (AecBase.tx) */
typedef struct _dwg_AECGeCustomGridSegment
{
  Dwg_AECGeSegment2d base;
  BITCODE_BS version;
  BITCODE_BL bl90;
} Dwg_AECGeCustomGridSegment;

/* AecGeGridUV (AecBase.tx) */
typedef struct _dwg_AECGeGridUV
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD x_dimension;
  BITCODE_BD y_dimension;
  BITCODE_BD x_bay_size;
  BITCODE_BD y_bay_size;
  BITCODE_BD x_start_offset;
  BITCODE_BD x_end_offset;
  BITCODE_BD y_start_offset;
  BITCODE_BD y_end_offset;
  BITCODE_BS x_spacing_type;
  BITCODE_BS y_spacing_type;
  BITCODE_BL next_index;
  Dwg_AECImpArray array_88;
  Dwg_AECImpArray array_c8;
} Dwg_AECGeGridUV;

/* AecGeGridUVRadial, imp class 16 (AecBase.tx) */
typedef struct _dwg_AECGeGridUVRadial
{
  Dwg_AECGeGridUV base;
  BITCODE_BS version;
} Dwg_AECGeGridUVRadial;

/* AecGeGridUVRect, imp class 17 (AecBase.tx) */
typedef struct _dwg_AECGeGridUVRect
{
  Dwg_AECGeGridUV base;
  BITCODE_BS version;
} Dwg_AECGeGridUVRect;

/* AecGeGridUVW (AecBase.tx) */
typedef struct _dwg_AECGeGridUVW
{
  Dwg_AECGeGridUV base;
  BITCODE_BS version;
  BITCODE_BD z_dimension;
  BITCODE_BD z_bay_size;
  BITCODE_BD z_start_offset;
  BITCODE_BD z_end_offset;
  BITCODE_BS z_spacing_type;
  Dwg_AECImpArray array_138;
} Dwg_AECGeGridUVW;

/* AecGeGridUVWRect, imp class 19 (AecBase.tx) */
typedef struct _dwg_AECGeGridUVWRect
{
  Dwg_AECGeGridUVW base;
  BITCODE_BS version;
} Dwg_AECGeGridUVWRect;

/* AecGeNestedGridDef, imp class 21 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDef
{
  Dwg_AECGeGridAssemblyDef base;
  BITCODE_BS version;
  BITCODE_BS division_index;
} Dwg_AECGeNestedGridDef;

/* AecGeNestedGridDivision (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivision
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS orientation;
  BITCODE_BS bs71;
  BITCODE_BD start_offset;
  BITCODE_BD end_offset;
  BITCODE_T name;
} Dwg_AECGeNestedGridDivision;

/* AecGeNestedGridDivisionByBaseHeights, imp class 516 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivisionByBaseHeights
{
  Dwg_AECGeNestedGridDivision base;
  BITCODE_BS version;
  BITCODE_BD baseline_offset;
  BITCODE_BD base_height_offset;
  BITCODE_RC division_type;
} Dwg_AECGeNestedGridDivisionByBaseHeights;

/* AecGeNestedGridDivisionByRise, imp class 515 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivisionByRise
{
  Dwg_AECGeNestedGridDivision base;
  BITCODE_BS version;
  BITCODE_BD rise_offset;
} Dwg_AECGeNestedGridDivisionByRise;

/* AecGeNestedGridDivisionDivideBy, imp class 23 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivisionDivideBy
{
  Dwg_AECGeNestedGridDivision base;
  BITCODE_BS version;
  BITCODE_BS cell_count;
} Dwg_AECGeNestedGridDivisionDivideBy;

/* AecGeNestedGridDivisionManual, imp class 24 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivisionManual
{
  Dwg_AECGeNestedGridDivision base;
  BITCODE_BS version;
  Dwg_AECImpArray array_68;
} Dwg_AECGeNestedGridDivisionManual;

/* AecGeNestedGridDivisionManualEdgeDef, imp class 25 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivisionManualEdgeDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS offset_origin;
  BITCODE_BD offset;
} Dwg_AECGeNestedGridDivisionManualEdgeDef;

/* AecGeNestedGridDivisionPline, imp class 662 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivisionPline
{
  Dwg_AECGeNestedGridDivision base;
  BITCODE_BS version;
  BITCODE_RC rc280;
} Dwg_AECGeNestedGridDivisionPline;

/* AecGeNestedGridDivisionRepeat, imp class 26 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridDivisionRepeat
{
  Dwg_AECGeNestedGridDivision base;
  BITCODE_BS version;
  BITCODE_BD cell_dimension;
  BITCODE_BS adjustment_type;
} Dwg_AECGeNestedGridDivisionRepeat;

/* AecGeNestedGridEdgeDef, imp class 27 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridEdgeDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_BS bs70;
  BITCODE_BS is_auto_adjust_depth;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD y_offset;
  BITCODE_BD x_offset;
  BITCODE_BD start_offset;
  BITCODE_BD end_offset;
  BITCODE_H profile_definition;
  BITCODE_BD profile_rotation;
  BITCODE_H material;
} Dwg_AECGeNestedGridEdgeDef;

/* AecGeNestedGridInfillDef (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridInfillDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_BS bs70;
  BITCODE_BD offset;
  BITCODE_BS alignment;
  BITCODE_H material;
} Dwg_AECGeNestedGridInfillDef;

/* AecGeNestedGridInfillArch, imp class 514 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridInfillArch
{
  Dwg_AECGeNestedGridInfillDef base;
  BITCODE_BS version;
  BITCODE_H infill_style;
  BITCODE_BD panel_thickness;
  BITCODE_BS bs70;
} Dwg_AECGeNestedGridInfillArch;

/* AecGeNestedGridSegment, imp class 28 (AecBase.tx) */
typedef struct _dwg_AECGeNestedGridSegment
{
  Dwg_AECGeSegment2d base;
  BITCODE_BS version;
  BITCODE_RC rc280;
} Dwg_AECGeNestedGridSegment;

/* AecGeNgCellAssignment, imp class 20 (AecBase.tx) */
typedef struct _dwg_AECGeNgCellAssignment
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
  Dwg_AEC_ImpObj obj_40;
  BITCODE_BS bs71;
  BITCODE_BS infill_index;
  BITCODE_T name;
} Dwg_AECGeNgCellAssignment;

/* AecGeNgCellMergeData, imp class 29 (AecBase.tx) */
typedef struct _dwg_AECGeNgCellMergeData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_vec_38;
  BITCODE_BS *vec_38;
  BITCODE_BL num_vec_50;
  BITCODE_BS *vec_50;
  BITCODE_RC rc280;
} Dwg_AECGeNgCellMergeData;

/* AecGeNgCellOverride, imp class 134 (AecBase.tx) */
typedef struct _dwg_AECGeNgCellOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_vec_38;
  BITCODE_BS *vec_38;
  BITCODE_BS infill_index;
  BITCODE_RC frame_removal_location_flags;
} Dwg_AECGeNgCellOverride;

/* AecGeNgDivisionOverride, imp class 150 (AecBase.tx) */
typedef struct _dwg_AECGeNgDivisionOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS cell_as_index;
  BITCODE_BS division_index;
  BITCODE_RC rc280;
} Dwg_AECGeNgDivisionOverride;

/* AecGeNgEdgeAssignment, imp class 135 (AecBase.tx) */
typedef struct _dwg_AECGeNgEdgeAssignment
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
  BITCODE_BS bs70;
  BITCODE_BS edge_definition_index;
  BITCODE_BS bs72;
  BITCODE_T name;
} Dwg_AECGeNgEdgeAssignment;

/* AecGeNgEdgeOverride, imp class 136 (AecBase.tx) */
typedef struct _dwg_AECGeNgEdgeOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_vec_38;
  BITCODE_BS *vec_38;
  BITCODE_BS edge_definition_index;
  BITCODE_RC rc280;
} Dwg_AECGeNgEdgeOverride;

/* AecGeNgEdgeProfileOverride, imp class 137 (AecBase.tx) */
typedef struct _dwg_AECGeNgEdgeProfileOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_vec_38;
  BITCODE_BS *vec_38;
  BITCODE_H profile_definition;
  BITCODE_RC rc280;
} Dwg_AECGeNgEdgeProfileOverride;

/* AecGePolyline2d, imp class 30 (AecBase.tx) */
typedef struct _dwg_AECGePolyline2d
{
  Dwg_AECGeCompCurve2d base;
  BITCODE_BS version;
} Dwg_AECGePolyline2d;

/* AecGeRing, imp class 32 (AecBase.tx) */
typedef struct _dwg_AECGeRing
{
  Dwg_AECGeCompCurve2d base;
  BITCODE_BS version;
} Dwg_AECGeRing;

/* AecGeRoofBody, imp class 518 (AecArchBase.tx) */
typedef struct _dwg_AECGeRoofBody
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD thickness;
  BITCODE_BS normal_type;
  Dwg_AEC_ImpObj obj_48;
  Dwg_AEC_ImpObj obj_50;
} Dwg_AECGeRoofBody;

/* AecGeRoofFace, imp class 519 (AecArchBase.tx) */
typedef struct _dwg_AECGeRoofFace
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_unknown_38;
  BITCODE_3BD *unknown_38;
  BITCODE_BS unknown_40;
  BITCODE_B unknown_42;
  BITCODE_BL num_unknown_48;
  BITCODE_BL *unknown_48;
  BITCODE_BS unknown_50;
  BITCODE_BL unknown_54;
} Dwg_AECGeRoofFace;

/* AecGeRoofLine, imp class 520 (AecArchBase.tx) */
typedef struct _dwg_AECGeRoofLine
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_3BD start_point;
  BITCODE_3BD end_point;
  BITCODE_BS face_type;
} Dwg_AECGeRoofLine;

/* AecGeRoofProfile, imp class 517 (AecArchBase.tx) */
typedef struct _dwg_AECGeRoofProfile
{
  Dwg_AECGeProfile base;
  BITCODE_BS version;
} Dwg_AECGeRoofProfile;

typedef struct _dwg_AECGeRoofSegment_face_heights
{
  BITCODE_BD face_height;
} Dwg_AECGeRoofSegment_face_heights;

typedef struct _dwg_AECGeRoofSegment_face_slopes
{
  BITCODE_BD face_slope;
} Dwg_AECGeRoofSegment_face_slopes;

/* AecGeRoofSegment, imp class 523 (AecArchBase.tx) */
typedef struct _dwg_AECGeRoofSegment
{
  Dwg_AECGeSegment2d base;
  BITCODE_BS version;
  BITCODE_BL segment_count;
  BITCODE_BD overhang;
  BITCODE_BL num_face_heights;
  BITCODE_BL face_heights_physical_length;
  BITCODE_BL face_heights_grow_length;
  Dwg_AECGeRoofSegment_face_heights *face_heights;
  BITCODE_BL num_face_slopes;
  BITCODE_BL face_slopes_physical_length;
  BITCODE_BL face_slopes_grow_length;
  Dwg_AECGeRoofSegment_face_slopes *face_slopes;
  BITCODE_BD base_height;
} Dwg_AECGeRoofSegment;

/* AecGeRoofSolution (AecArchBase.tx) */
typedef struct _dwg_AECGeRoofSolution
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS measured_normal_to;
  BITCODE_BL num_thickness;
  BITCODE_BD *thickness;
} Dwg_AECGeRoofSolution;

/* AecGeSlabEdge, imp class 524 (AecArchBase.tx) */
typedef struct _dwg_AECGeSlabEdge
{
  Dwg_AECGeSegment2d base;
  BITCODE_BS version;
  BITCODE_BS index;
  BITCODE_H slab_edge_style;
  BITCODE_BD angle;
  BITCODE_BD overhang;
  BITCODE_RC orientation;
} Dwg_AECGeSlabEdge;

/* AecGeSlabFace, imp class 525 (AecArchBase.tx) */
typedef struct _dwg_AECGeSlabFace
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
  BITCODE_BS id;
  BITCODE_BS bs71;
  BITCODE_RC is_update_needed;
} Dwg_AECGeSlabFace;

/* AecGeSlabLoop, imp class 513 (AecArchBase.tx) */
typedef struct _dwg_AECGeSlabLoop
{
  Dwg_AECGeRing base;
  BITCODE_BS version;
  BITCODE_BS bs70;
  BITCODE_BS bs71;
} Dwg_AECGeSlabLoop;

/* AecGraphicsStorage (AecBase.tx) */
typedef struct _dwg_AECGraphicsStorage
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL subdivision;
  BITCODE_CMC color;
  BITCODE_BS color_index;
  BITCODE_H layer;
  BITCODE_H linetype;
  BITCODE_BS line_weight;
  BITCODE_BD lt_scale;
  BITCODE_H unknown_68;
  BITCODE_H unknown_70;
  BITCODE_BS unknown_78;
} Dwg_AECGraphicsStorage;

/* AecLayoutCell (AecBase.tx) */
typedef struct _dwg_AECLayoutCell
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL index;
} Dwg_AECLayoutCell;

/* AecGridAssemblyCell, imp class 35 (AecBase.tx) */
typedef struct _dwg_AECGridAssemblyCell
{
  Dwg_AECLayoutCell base;
  BITCODE_BS version;
  BITCODE_BS flags;
  BITCODE_BS cell_assignment_index;
  BITCODE_H infill_style;
  BITCODE_BD interior_min_x;
  BITCODE_BD interior_min_y;
  BITCODE_BD interior_max_x;
  BITCODE_BD interior_max_y;
  Dwg_AEC_ImpObj interior_profile;
  BITCODE_BD min_x;
  BITCODE_BD min_y;
  BITCODE_BD max_x;
  BITCODE_BD max_y;
  BITCODE_BS infill_index;
  BITCODE_BL num_cell_path;
  BITCODE_BS *cell_path;
} Dwg_AECGridAssemblyCell;

/* AEC_OdGeCurve2d (AecBase.tx) */
typedef struct _dwg_AEC_OdGeCurve2d
{
  BITCODE_RCd type;
  BITCODE_2RD unknown_10;
  BITCODE_2RD unknown_28;
  BITCODE_BD unknown_40;
  BITCODE_BD unknown_48;
  BITCODE_BD unknown_50;
  BITCODE_B is_clockwise;
  BITCODE_BD unknown_60;
} Dwg_AEC_OdGeCurve2d;

/* AecGridAssemblyEdge, imp class 36 (AecBase.tx) */
typedef struct _dwg_AECGridAssemblyEdge
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS flags;
  BITCODE_BS edge_assignment_index;
  BITCODE_BL index;
  Dwg_AEC_OdGeCurve2d curve;
  BITCODE_BL num_edge_path;
  BITCODE_BS *edge_path;
  Dwg_AEC_ImpObj start_cleanup;
  Dwg_AEC_ImpObj end_cleanup;
  BITCODE_BS edge_definition_index;
  BITCODE_H profile_definition;
} Dwg_AECGridAssemblyEdge;

/* AecImp2dSection, imp class 138 (AecBase.tx) */
typedef struct _dwg_AECImp2dSection
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  BITCODE_H elevation_line;
  BITCODE_BS unknown_f8;
  Dwg_AECImpArray segment_groups;
  Dwg_AEC_ImpObj unknown_180; /* AECGeProfile */
  Dwg_AEC_ImpObj unknown_188; /* AEC2dSectionSegmentGroup */
  Dwg_AECImpArray boundaries;
  BITCODE_T unknown_198;
  Dwg_AEC_ImpObj saved_traits_comp_array;
  Dwg_AECImpArray r18_segments;
  Dwg_AECImpArray r18_boundaries;
} Dwg_AECImp2dSection;

/* AecImp2dSectionStyle, imp class 139 (AecBase.tx) */
typedef struct _dwg_AECImp2dSectionStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECImpArray components;
  Dwg_AECImpArray design_rules;
  BITCODE_RC is_keep_hidden_linework_set;
} Dwg_AECImp2dSectionStyle;

/* AECImp2dSectionUnkSubObj, imp class 184 (AecBase.tx) */
typedef struct _dwg_AECImp2dSectionUnkSubObj
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECImpArray array_38;
} Dwg_AECImp2dSectionUnkSubObj;

/* AecImpAnchor, imp class 37 (AecBase.tx) */
typedef struct _dwg_AECImpAnchor
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECImpAnchor;

typedef struct _dwg_AECImpAnchorToRef_refs
{
  BITCODE_RC ref_type;
  BITCODE_H target_id;
  BITCODE_H target_id_hard;
  BITCODE_RC unknown_18;
  BITCODE_T target_handle;
  BITCODE_H path_id;
  BITCODE_BS unknown_28;
} Dwg_AECImpAnchorToRef_refs;

/* AecImpAnchorToRef, imp class 44 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorToRef
{
  Dwg_AECImpAnchor base;
  BITCODE_BS version;
  BITCODE_BL num_refs;
  BITCODE_H unknown_null_id;
  Dwg_AECImpAnchorToRef_refs *refs;
} Dwg_AECImpAnchorToRef;

/* AecImpAnchorEntToLayoutNode, imp class 41 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorEntToLayoutNode
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
  BITCODE_BL index;
  BITCODE_BD x_rotation;
  BITCODE_BD y_rotation;
  BITCODE_BD z_rotation;
  BITCODE_3BD insertion_offset;
  BITCODE_3BD normal;
  BITCODE_BS is_centered_to_node;
} Dwg_AECImpAnchorEntToLayoutNode;

/* AecImpAnchorLeadEntToNode, imp class 43 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorLeadEntToNode
{
  Dwg_AECImpAnchorEntToLayoutNode base;
  BITCODE_BS version;
  BITCODE_BD first_extension;
  BITCODE_BD second_extension;
  BITCODE_BD angle_from_node;
  BITCODE_BL num_vec_d8;
  BITCODE_2RD *vec_d8;
} Dwg_AECImpAnchorLeadEntToNode;

/* AecImpAnchorBubToColumnGrid, imp class 530 (AecStructureBase.tx) */
typedef struct _dwg_AECImpAnchorBubToColumnGrid
{
  Dwg_AECImpAnchorLeadEntToNode base;
  BITCODE_BS version;
} Dwg_AECImpAnchorBubToColumnGrid;

/* AecImpAnchorEntToCurve, imp class 38 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorEntToCurve
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
  Dwg_AECAnchorToCurveX x_params;
  Dwg_AECAnchorToCurveY y_params;
  Dwg_AECAnchorToCurveZ z_params;
  BITCODE_BS flip_flags;
  BITCODE_BD z_rotation;
  BITCODE_BD x_rotation;
} Dwg_AECImpAnchorEntToCurve;

/* AecImpAnchorEntToEnt, imp class 179 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorEntToEnt
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
  Dwg_AEC_ECS unknown_60;
} Dwg_AECImpAnchorEntToEnt;

/* AecImpAnchorEntToGridAssembly, imp class 39 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorEntToGridAssembly
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
  BITCODE_BL cell_index;
  BITCODE_BS alignment;
  BITCODE_BD offset;
  BITCODE_BD left_adjustment;
  BITCODE_BD right_adjustment;
  BITCODE_BD bottom_adjustment;
  BITCODE_BD top_adjustment;
} Dwg_AECImpAnchorEntToGridAssembly;

/* AecImpAnchorEntToLayoutCell, imp class 40 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorEntToLayoutCell
{
  Dwg_AECImpAnchorEntToLayoutNode base;
  BITCODE_BS version;
  BITCODE_BD size_offset;
} Dwg_AECImpAnchorEntToLayoutCell;

/* AecImpAnchorEntToLayoutVolume, imp class 42 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorEntToLayoutVolume
{
  Dwg_AECImpAnchorEntToLayoutCell base;
  BITCODE_BS version;
} Dwg_AECImpAnchorEntToLayoutVolume;

/* AecImpAnchorEntToSpaceBoundary, imp class 526 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorEntToSpaceBoundary
{
  Dwg_AECImpAnchorEntToCurve base;
  BITCODE_BS version;
  BITCODE_BL edge_index;
} Dwg_AECImpAnchorEntToSpaceBoundary;

/* AecImpAnchorEntToStairLanding, imp class 670 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorEntToStairLanding
{
  Dwg_AECImpAnchorEntToCurve base;
  BITCODE_BS version;
  BITCODE_BS bs70;
  BITCODE_BS bs71;
} Dwg_AECImpAnchorEntToStairLanding;

/* AecImpAnchorEntToWall, imp class 527 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorEntToWall
{
  Dwg_AECImpAnchorEntToCurve base;
  BITCODE_BS version;
} Dwg_AECImpAnchorEntToWall;

/* AecImpAnchorTagToEnt, imp class 1000 (AecScheduleData.tx) */
typedef struct _dwg_AECImpAnchorTagToEnt
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECImpAnchorTagToEnt;

/* AecImpAnchorExtendedTagToEnt, imp class 1019 (AecScheduleData.tx) */
typedef struct _dwg_AECImpAnchorExtendedTagToEnt
{
  Dwg_AECImpAnchorTagToEnt base;
  BITCODE_BS version;
  Dwg_AEC_ECS unknown_68;
  BITCODE_RC unknown_c8;
} Dwg_AECImpAnchorExtendedTagToEnt;

/* AecImpAnchorRailing (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorRailing
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
  BITCODE_BS is_automatic_cleanup;
} Dwg_AECImpAnchorRailing;

/* AecImpAnchorFreeRailingToStair, imp class 534 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorFreeRailingToStair
{
  Dwg_AECImpAnchorRailing base;
  BITCODE_BS version;
} Dwg_AECImpAnchorFreeRailingToStair;

/* AecImpAnchorMVBToUCS, imp class 124 (AecBase.tx) */
typedef struct _dwg_AECImpAnchorMVBToUCS
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECImpAnchorMVBToUCS;

/* AecImpAnchorOpeningBaseToWall, imp class 528 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorOpeningBaseToWall
{
  Dwg_AECImpAnchorEntToWall base;
  BITCODE_BS version;
} Dwg_AECImpAnchorOpeningBaseToWall;

/* AecImpAnchorPointToEnt, imp class 5021 (AecArchDACHBase.tx) */
typedef struct _dwg_AECImpAnchorPointToEnt
{
  Dwg_AECImpAnchorEntToEnt base;
} Dwg_AECImpAnchorPointToEnt;

/* AecImpAnchorRailingToObjects, imp class 671 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorRailingToObjects
{
  Dwg_AECImpAnchorRailing base;
  BITCODE_BS version;
  BITCODE_BS calculation_type;
  BITCODE_BD transform;
  BITCODE_BD bd50;
  BITCODE_BD bd50_2;
  BITCODE_BD bd50_3;
  BITCODE_BD bd50_4;
  BITCODE_BD bd50_5;
  BITCODE_BD bd50_6;
  BITCODE_BD bd50_7;
  BITCODE_BD bd50_8;
  BITCODE_BD bd50_9;
  BITCODE_BD bd50_10;
  BITCODE_BD bd50_11;
  BITCODE_BD bd50_12;
  BITCODE_BD bd50_13;
  BITCODE_BD bd50_14;
  BITCODE_BD bd50_15;
} Dwg_AECImpAnchorRailingToObjects;

/* AecImpAnchorRailingToStair, imp class 533 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorRailingToStair
{
  Dwg_AECImpAnchorRailing base;
  BITCODE_BS version;
  BITCODE_BS justification;
  BITCODE_BD side_offset;
  BITCODE_BD start_offset;
  BITCODE_BD end_offset;
  BITCODE_BS component_index;
  BITCODE_RC is_automatic_placement;
} Dwg_AECImpAnchorRailingToStair;

/* AecImpAnchorToNRef, imp class 5004 (AecArchDACHBase.tx) */
typedef struct _dwg_AECImpAnchorToNRef
{
  Dwg_AECImpAnchorToRef base;
  BITCODE_BS version;
} Dwg_AECImpAnchorToNRef;

/* AecImpAnchorWinAssemblyToWall, imp class 529 (AecArchBase.tx) */
typedef struct _dwg_AECImpAnchorWinAssemblyToWall
{
  Dwg_AECImpAnchorOpeningBaseToWall base;
  BITCODE_BS version;
} Dwg_AECImpAnchorWinAssemblyToWall;

/* AecImpArea, imp class 5501 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpArea
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  Dwg_AEC_ImpObj obj_f0;
  BITCODE_T name;
} Dwg_AECImpArea;

/* AecImpAreaGroup, imp class 5506 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpAreaGroup
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  BITCODE_T name;
  BITCODE_BL num_areas;
  BITCODE_H *areas;
  BITCODE_BL num_area_groups;
  BITCODE_H *area_groups;
  BITCODE_T name_r30;
  BITCODE_BS unknown_128;
  BITCODE_BS may_include_area_groups;
  BITCODE_H proposal_names;
  BITCODE_BL num_unknown_138;
  BITCODE_T *unknown_138;
} Dwg_AECImpAreaGroup;

/* AecImpAreaGroupDef, imp class 5500 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpAreaGroupDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECAreaGroupDefNode area_group_def_node_58;
} Dwg_AECImpAreaGroupDef;

/* AecImpAreaGroupStyle, imp class 5505 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpAreaGroupStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
} Dwg_AECImpAreaGroupStyle;

typedef struct _dwg_AECImpAreaModifier_params
{
  BITCODE_T param_name;
  BITCODE_BD param_value;
} Dwg_AECImpAreaModifier_params;

/* AecImpAreaModifier, imp class 5504 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpAreaModifier
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_T formula;
  BITCODE_BL num_params;
  Dwg_AECImpAreaModifier_params *params;
  BITCODE_BL num_algorithms;
  BITCODE_T *algorithms;
} Dwg_AECImpAreaModifier;

/* AecImpAreaProposalNames, imp class 5503 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpAreaProposalNames
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BL num_proposal_names;
  BITCODE_T *proposal_names;
} Dwg_AECImpAreaProposalNames;

/* AecImpAreaStyle, imp class 5502 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECImpAreaStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
} Dwg_AECImpAreaStyle;

typedef struct _dwg_AECImpDimensionChain_non_associative_points
{
  BITCODE_3BD non_associative_point_location;
  BITCODE_BS non_associative_point_type;
  BITCODE_BS non_associative_point_category;
  BITCODE_BS non_associative_point_index;
  BITCODE_BL non_associative_point_type_bl;
  BITCODE_BL non_associative_point_category_bl;
  BITCODE_BL non_associative_point_index_bl;
  BITCODE_T non_associative_point_group;
  BITCODE_RC non_associative_point_primary_object_type;
  BITCODE_H non_associative_point_primary_object_soft_target;
  BITCODE_H non_associative_point_primary_object_target;
  BITCODE_RC non_associative_point_primary_object_flag;
  BITCODE_T non_associative_point_primary_object_handle;
  BITCODE_H non_associative_point_primary_object_path;
  BITCODE_RC non_associative_point_secondary_object_type;
  BITCODE_H non_associative_point_secondary_object_soft_target;
  BITCODE_H non_associative_point_secondary_object_target;
  BITCODE_RC non_associative_point_secondary_object_flag;
  BITCODE_T non_associative_point_secondary_object_handle;
  BITCODE_H non_associative_point_secondary_object_path;
  BITCODE_BS non_associative_point_tag;
} Dwg_AECImpDimensionChain_non_associative_points;

/* AecImpDimensionChain (AecArchDACHBase.tx) */
typedef struct _dwg_AECImpDimensionChain
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_BL num_non_associative_points;
  Dwg_AECImpDimensionChain_non_associative_points *non_associative_points;
} Dwg_AECImpDimensionChain;

typedef struct _dwg_AECImpAssociativeDimensionChain_references
{
  BITCODE_RC reference_type;
  BITCODE_H reference_soft_target;
  BITCODE_H reference_target;
  BITCODE_RC reference_flag;
  BITCODE_T reference_handle;
  BITCODE_H reference_path;
} Dwg_AECImpAssociativeDimensionChain_references;

typedef struct _dwg_AECImpAssociativeDimensionChain_reference_ids
{
  BITCODE_H reference_id;
} Dwg_AECImpAssociativeDimensionChain_reference_ids;

/* AecImpAssociativeDimensionChain, imp class 5003 (AecArchDACHBase.tx) */
typedef struct _dwg_AECImpAssociativeDimensionChain
{
  Dwg_AECImpDimensionChain base;
  BITCODE_BS version;
  BITCODE_BS num_references;
  Dwg_AECImpAssociativeDimensionChain_references *references;
  Dwg_AECImpAssociativeDimensionChain_reference_ids *reference_ids;
} Dwg_AECImpAssociativeDimensionChain;

/* AecImpBlockRef (AecBase.tx) */
typedef struct _dwg_AECImpBlockRef
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H h341;
  BITCODE_BD scale;
  BITCODE_BD unknown_f8;
  BITCODE_BD unknown_100;
} Dwg_AECImpBlockRef;

/* AecImpBlockRefPathDictRec, imp class 147 (AecBase.tx) */
typedef struct _dwg_AECImpBlockRefPathDictRec
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BL num_vec_58;
  BITCODE_H *vec_58;
} Dwg_AECImpBlockRefPathDictRec;

/* AecImpBody (AecBase.tx) */
typedef struct _dwg_AECImpBody
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_T t4;
  BITCODE_BD bd140;
} Dwg_AECImpBody;

/* AecImpCamera, imp class 48 (AecBase.tx) */
typedef struct _dwg_AECImpCamera
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_BD zoom_length;
  BITCODE_BD focal_length;
  BITCODE_H view;
  BITCODE_BS bs71;
  BITCODE_BS is_corner_deceleration;
  BITCODE_H camera_path;
  BITCODE_H target_path;
  BITCODE_3BD camera_point;
  BITCODE_3BD target_point;
  BITCODE_BS video_regen_type;
  BITCODE_BS frame_count;
  BITCODE_BS frame_rate;
} Dwg_AECImpCamera;

/* AecImpLayoutTool (AecBase.tx) */
typedef struct _dwg_AECImpLayoutTool
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
} Dwg_AECImpLayoutTool;

/* AecImpCellLayoutTool (AecBase.tx) */
typedef struct _dwg_AECImpCellLayoutTool
{
  Dwg_AECImpLayoutTool base;
  BITCODE_BS version;
} Dwg_AECImpCellLayoutTool;

/* AecImpClassificationDef, imp class 155 (AecBase.tx) */
typedef struct _dwg_AECImpClassificationDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
} Dwg_AECImpClassificationDef;

typedef struct _dwg_AECImpClassificationSystemDef_unknown_f0s
{
  BITCODE_T unknown_f0;
} Dwg_AECImpClassificationSystemDef_unknown_f0s;

/* AecImpClassificationSystemDef, imp class 156 (AecBase.tx) */
typedef struct _dwg_AECImpClassificationSystemDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECClassificationTree unknown_58;
  BITCODE_BL num_unknown_58_items;
  BITCODE_H *unknown_58_items;
  BITCODE_BS num_unknown_f0;
  Dwg_AECImpClassificationSystemDef_unknown_f0s *unknown_f0s;
  BITCODE_RC unknown_108;
  BITCODE_BS unknown_10a;
} Dwg_AECImpClassificationSystemDef;

/* AecImpCleanupGroupDef, imp class 536 (AecArchBase.tx) */
typedef struct _dwg_AECImpCleanupGroupDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BS is_cross_group_migration_allowed;
} Dwg_AECImpCleanupGroupDef;

/* AecImpClipVol, imp class 50 (AecBase.tx) */
typedef struct _dwg_AECImpClipVol
{
  Dwg_AECImpLayoutTool base;
  BITCODE_BS version;
  BITCODE_BL num_vertices;
  BITCODE_2RD *vertices;
  BITCODE_BL num_entities;
  BITCODE_H *entities;
  BITCODE_BL num_subdivisions;
  BITCODE_BD *subdivisions;
  BITCODE_BD start_angle;
  BITCODE_BD end_angle;
  BITCODE_BD start_height;
  BITCODE_BD end_height;
  BITCODE_BD height;
  BITCODE_BD lower_extension;
  BITCODE_BS is_use_model_extents_for_height;
  BITCODE_H display_set;
  BITCODE_T name;
} Dwg_AECImpClipVol;

/* AecImpClipVolRes, imp class 51 (AecBase.tx) */
typedef struct _dwg_AECImpClipVolRes
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  Dwg_AECImpArray graphics_stores;
  BITCODE_H section_line;
} Dwg_AECImpClipVolRes;

/* AecImpGridAssembly (AecBase.tx) */
typedef struct _dwg_AECImpGridAssembly
{
  Dwg_AECImpCellLayoutTool base;
  BITCODE_BS version;
  BITCODE_BS flags;
  BITCODE_H style;
  BITCODE_BL next_cell_index;
  BITCODE_BL next_edge_index;
  BITCODE_BS markers_depth;
  Dwg_AECImpArray cells;
  Dwg_AECImpArray edges;
  Dwg_AECImpArray interferences;
  Dwg_AECImpArray merge_data;
  Dwg_AECImpArray cell_overrides;
  Dwg_AECImpArray edge_overrides;
  Dwg_AECImpArray edge_profile_overrides;
  BITCODE_BS next_cell_assignment_index;
  BITCODE_BS next_edge_assignment_index;
  Dwg_AEC_ImpObj unknown_310;
  Dwg_AEC_ImpObj unknown_318;
  BITCODE_BD start_miter_angle;
  BITCODE_BD end_miter_angle;
  BITCODE_BD unknown_2e8;
  BITCODE_BD unknown_2f0;
  BITCODE_BD unknown_2f8;
  BITCODE_BD unknown_300;
  Dwg_AEC_ImpObj custom_profile;
  Dwg_AEC_ImpObj unknown_328;
  Dwg_AECImpArray division_overrides;
} Dwg_AECImpGridAssembly;

/* AecImpCurtainWallLayout, imp class 552 (AecArchBase.tx) */
typedef struct _dwg_AECImpCurtainWallLayout
{
  Dwg_AECImpGridAssembly base;
  BITCODE_BS version;
  BITCODE_BD height;
  BITCODE_BS unknown_398;
  BITCODE_H referenced_curve;
  BITCODE_B is_simple_curve;
  Dwg_AEC_OdGeCurve2d base_curve;
  Dwg_AEC_ImpObj top_cut_line;
  Dwg_AEC_ImpObj bottom_cut_line;
} Dwg_AECImpCurtainWallLayout;

/* AecImpGridAssemblyStyle, imp class 60 (AecBase.tx) */
typedef struct _dwg_AECImpGridAssemblyStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_58;
  Dwg_AEC_ImpObj obj_60;
  BITCODE_BS next_cell_assignment_index;
  BITCODE_BS next_edge_assignment_index;
  Dwg_AECImpArray merge_datas;
  Dwg_AECImpArray cell_overrides;
  Dwg_AECImpArray edge_overrides;
  Dwg_AECImpArray edge_profile_overrides;
  Dwg_AECImpArray division_overrides;
} Dwg_AECImpGridAssemblyStyle;

/* AecImpCurtainWallLayoutStyle, imp class 539 (AecArchBase.tx) */
typedef struct _dwg_AECImpCurtainWallLayoutStyle
{
  Dwg_AECImpGridAssemblyStyle base;
  BITCODE_BS version;
  BITCODE_BD bd42;
  BITCODE_BD bd43;
  BITCODE_BD bd44;
  BITCODE_BS bs70;
} Dwg_AECImpCurtainWallLayoutStyle;

/* AecImpCurtainWallUnit, imp class 553 (AecArchBase.tx) */
typedef struct _dwg_AECImpCurtainWallUnit
{
  Dwg_AECImpGridAssembly base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD height;
} Dwg_AECImpCurtainWallUnit;

/* AecImpCurtainWallUnitStyle, imp class 540 (AecArchBase.tx) */
typedef struct _dwg_AECImpCurtainWallUnitStyle
{
  Dwg_AECImpGridAssemblyStyle base;
  BITCODE_BS version;
} Dwg_AECImpCurtainWallUnitStyle;

/* AecImpDcContent, imp class 549 (AecArchBase.tx) */
typedef struct _dwg_AECImpDcContent
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BL bl90;
  BITCODE_T t2;
  BITCODE_T t3;
  BITCODE_BD bd40;
  BITCODE_BD bd41;
  BITCODE_BD bd42;
  BITCODE_BL bl91;
  BITCODE_B b70;
  BITCODE_BD bd43;
  BITCODE_B b71;
  BITCODE_BL bl92;
  BITCODE_BL bl93;
  BITCODE_BL bl94;
  BITCODE_BL num_vec_a8;
  BITCODE_BS *vec_a8;
  BITCODE_T t7;
  BITCODE_T t9;
  Dwg_AECImpArray array_d0;
} Dwg_AECImpDcContent;

/* AecImpDimensionGroup, imp class 5000 (AecArchDACHBase.tx) */
typedef struct _dwg_AECImpDimensionGroup
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  Dwg_AECImpArray dimension_chains;
  BITCODE_B unknown_130;
  BITCODE_B unknown_131;
  BITCODE_3BD unknown_138;
  BITCODE_BD unknown_150;
  BITCODE_BD unknown_158;
  BITCODE_BD unknown_160;
  BITCODE_RC unknown_169;
} Dwg_AECImpDimensionGroup;

/* AecImpDimensionStyle, imp class 5002 (AecArchDACHBase.tx) */
typedef struct _dwg_AECImpDimensionStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BL bl91;
} Dwg_AECImpDimensionStyle;

typedef struct _dwg_AECImpDispRepConfig_display_sets
{
  BITCODE_H display_set;
} Dwg_AECImpDispRepConfig_display_sets;

typedef struct _dwg_AECImpDispRepConfig_view_directions
{
  BITCODE_3BD view_direction;
} Dwg_AECImpDispRepConfig_view_directions;

/* AecImpDispRepConfig, imp class 53 (AecBase.tx) */
typedef struct _dwg_AECImpDispRepConfig
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_B is_viewport_dependent;
  BITCODE_H default_display_set;
  BITCODE_BL display_set_count;
  Dwg_AECImpDispRepConfig_display_sets *display_sets;
  BITCODE_BL num_view_directions;
  BITCODE_BL num_view_directions2;
  BITCODE_BL view_directions_grow;
  Dwg_AECImpDispRepConfig_view_directions *view_directions;
  BITCODE_H fixed_display_set;
  BITCODE_B is_use_fixed_view_direction;
  BITCODE_3BD fixed_view_direction;
  BITCODE_RC unknown_a0;
  BITCODE_BD cut_plane;
  BITCODE_BD above_range;
  BITCODE_BD below_range;
} Dwg_AECImpDispRepConfig;

/* AecImpDispRepSet, imp class 54 (AecBase.tx) */
typedef struct _dwg_AECImpDispRepSet
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BL num_disp_reps;
  BITCODE_H *disp_reps;
  BITCODE_RC unknown_70;
  BITCODE_BL num_live_sections;
  BITCODE_H *live_sections;
  Dwg_AEC_ImpObj unknown_90; /* AECClassificationArray */
  BITCODE_BL num_classification_defs;
  BITCODE_H *classification_defs;
  BITCODE_BL num_classification_ids;
  BITCODE_H *classification_ids;
  BITCODE_BS unknown_98;
} Dwg_AECImpDispRepSet;

/* AecImpDisplayTheme, imp class 193 (AecBase.tx) */
typedef struct _dwg_AECImpDisplayTheme
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  BITCODE_BD scale;
  BITCODE_RC unknown_f8;
} Dwg_AECImpDisplayTheme;

/* AecImpDisplayThemeStyle, imp class 194 (AecBase.tx) */
typedef struct _dwg_AECImpDisplayThemeStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECImpArray components;
  BITCODE_RC unknown_98;
  Dwg_AEC_ImpObj obj_a0;
} Dwg_AECImpDisplayThemeStyle;

/* AecImpOpeningBase (AecArchBase.tx) */
typedef struct _dwg_AECImpOpeningBase
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD height;
  BITCODE_BD rise;
} Dwg_AECImpOpeningBase;

/* AecImpOpenFiller (AecArchBase.tx) */
typedef struct _dwg_AECImpOpenFiller
{
  Dwg_AECImpOpeningBase base;
  BITCODE_BS version;
  BITCODE_BS open_percent_bs;
  BITCODE_BD open_percent;
  BITCODE_BD leaf;
  BITCODE_BS measure_to;
} Dwg_AECImpOpenFiller;

/* AecImpDoor, imp class 558 (AecArchBase.tx) */
typedef struct _dwg_AECImpDoor
{
  Dwg_AECImpOpenFiller base;
  BITCODE_BS version;
  BITCODE_H style;
} Dwg_AECImpDoor;

/* AecImpDoorStyle, imp class 537 (AecArchBase.tx) */
typedef struct _dwg_AECImpDoorStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_B auto_adjust_to_width_of_wall;
  BITCODE_BD frame_width;
  BITCODE_BD frame_depth;
  BITCODE_BD stop_width;
  BITCODE_BD stop_depth;
  BITCODE_BD door_thickness;
  BITCODE_BS door_type;
  BITCODE_BS door_shape;
  BITCODE_H profile;
  BITCODE_H frame_material;
  BITCODE_H stop_material;
  BITCODE_H panel_material;
  BITCODE_H glass_material;
  BITCODE_H muntins_material;
  BITCODE_BD glass_thickness;
} Dwg_AECImpDoorStyle;

typedef struct _dwg_AECImpEndcapStyle_components
{
  BITCODE_BL component;
} Dwg_AECImpEndcapStyle_components;

/* AecImpEndcapStyle, imp class 538 (AecArchBase.tx) */
typedef struct _dwg_AECImpEndcapStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BD return_offset;
  Dwg_AECImpArray polylines;
  BITCODE_BL num_components;
  BITCODE_BL components_physical_length;
  BITCODE_BL components_grow_length;
  Dwg_AECImpEndcapStyle_components *components;
} Dwg_AECImpEndcapStyle;

/* AecImpEntRef, imp class 56 (AecBase.tx) */
typedef struct _dwg_AECImpEntRef
{
  Dwg_AECImpBlockRef base;
  BITCODE_BS version;
  BITCODE_B b73;
  BITCODE_3BD offset;
} Dwg_AECImpEntRef;

typedef struct _dwg_AECImpLayerKeyStyle_overrides
{
  BITCODE_T override_by_index;
  BITCODE_T new_name_by_index;
} Dwg_AECImpLayerKeyStyle_overrides;

/* AecImpLayerKeyStyle, imp class 61 (AecBase.tx) */
typedef struct _dwg_AECImpLayerKeyStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_B unknown_60;
  Dwg_AECImpArray definitions;
  BITCODE_BL num_overrides;
  Dwg_AECImpLayerKeyStyle_overrides *overrides;
} Dwg_AECImpLayerKeyStyle;

/* AecImpLayoutCurve, imp class 62 (AecBase.tx) */
typedef struct _dwg_AECImpLayoutCurve
{
  Dwg_AECImpLayoutTool base;
  BITCODE_BS version;
  BITCODE_H curve;
  BITCODE_BD start_offset;
  BITCODE_BD end_offset;
  BITCODE_BD spacing;
  BITCODE_BL next_node_index;
  BITCODE_BS spacing_type;
  Dwg_AECImpArray nodes;
} Dwg_AECImpLayoutCurve;

/* AecImpLayoutGrid2d, imp class 63 (AecBase.tx) */
typedef struct _dwg_AECImpLayoutGrid2d
{
  Dwg_AECImpCellLayoutTool base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_f8;
  BITCODE_H clip;
  BITCODE_BL num_vec_108;
  BITCODE_H *vec_108;
} Dwg_AECImpLayoutGrid2d;

/* AecImpVolumeLayoutTool (AecBase.tx) */
typedef struct _dwg_AECImpVolumeLayoutTool
{
  Dwg_AECImpCellLayoutTool base;
  BITCODE_BS version;
} Dwg_AECImpVolumeLayoutTool;

/* AecImpLayoutGrid3d, imp class 64 (AecBase.tx) */
typedef struct _dwg_AECImpLayoutGrid3d
{
  Dwg_AECImpVolumeLayoutTool base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_100;
} Dwg_AECImpLayoutGrid3d;

/* AecImpListDefinition, imp class 188 (AecBase.tx) */
typedef struct _dwg_AECImpListDefinition
{
  Dwg_AECImpClassificationSystemDef base;
  BITCODE_BS version;
  BITCODE_RC unknown_108;
} Dwg_AECImpListDefinition;

/* AecImpMaskBlockDef, imp class 66 (AecBase.tx) */
typedef struct _dwg_AECImpMaskBlockDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_58;
  BITCODE_H additional_graphics;
} Dwg_AECImpMaskBlockDef;

/* AecImpMaskBlockRef, imp class 67 (AecBase.tx) */
typedef struct _dwg_AECImpMaskBlockRef
{
  Dwg_AECImpBlockRef base;
  BITCODE_BS version;
} Dwg_AECImpMaskBlockRef;

/* AecImpMassElem (AecBase.tx) */
typedef struct _dwg_AECImpMassElem
{
  Dwg_AECImpBody base;
  BITCODE_BS version;
  BITCODE_H style;
} Dwg_AECImpMassElem;

/* AecImpMassElemArch, imp class 70 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemArch
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD radius;
  BITCODE_BD height;
} Dwg_AECImpMassElemArch;

/* AecImpMassElemBRep, imp class 73 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemBRep
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_RC unknown_1b8;
  BITCODE_B unknown_1b9;
  Dwg_AEC_ImpObj unknown_brep_facets;
} Dwg_AECImpMassElemBRep;

/* AecImpMassElemBarrelVault, imp class 71 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemBarrelVault
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD depth;
  BITCODE_BD width;
} Dwg_AECImpMassElemBarrelVault;

/* AecImpMassElemBox, imp class 72 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemBox
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD height;
} Dwg_AECImpMassElemBox;

/* AecImpMassElemCone, imp class 74 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemCone
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD radius;
  BITCODE_BD bd44;
  BITCODE_BD height;
} Dwg_AECImpMassElemCone;

/* AecImpMassElemCylinder, imp class 75 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemCylinder
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD depth;
  BITCODE_BD height;
} Dwg_AECImpMassElemCylinder;

/* AecImpMassElemDome, imp class 76 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemDome
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD radius;
} Dwg_AECImpMassElemDome;

/* AecImpMassElemDoric, imp class 77 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemDoric
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD radius;
  BITCODE_BD height;
} Dwg_AECImpMassElemDoric;

/* AecImpMassElemExtrusion, imp class 78 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemExtrusion
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_H profile;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD height;
  Dwg_AEC_ImpObj embedded_profile;
} Dwg_AECImpMassElemExtrusion;

/* AecImpMassElemGable, imp class 79 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemGable
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD height;
  BITCODE_BD rise;
} Dwg_AECImpMassElemGable;

/* AecImpMassElemIsoc, imp class 80 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemIsoc
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD height;
} Dwg_AECImpMassElemIsoc;

/* AecImpMassElemPyramid, imp class 81 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemPyramid
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD height;
} Dwg_AECImpMassElemPyramid;

/* AecImpMassElemRevolution, imp class 82 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemRevolution
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_H profile;
  BITCODE_BD radius;
  BITCODE_BD height;
  Dwg_AEC_ImpObj unknown_138;
} Dwg_AECImpMassElemRevolution;

/* AecImpMassElemRightTriangle, imp class 83 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemRightTriangle
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BD height;
} Dwg_AECImpMassElemRightTriangle;

/* AecImpMassElemSphere, imp class 84 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemSphere
{
  Dwg_AECImpMassElem base;
  BITCODE_BS version;
  BITCODE_BD radius;
} Dwg_AECImpMassElemSphere;

/* AecImpMassElemStyle, imp class 163 (AecBase.tx) */
typedef struct _dwg_AECImpMassElemStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_H material;
} Dwg_AECImpMassElemStyle;

typedef struct _dwg_AECImpMassGroup_bodies
{
  BITCODE_BS unknown_100;
  BITCODE_H unknown_118;
} Dwg_AECImpMassGroup_bodies;

/* AecImpMassGroup, imp class 85 (AecBase.tx) */
typedef struct _dwg_AECImpMassGroup
{
  Dwg_AECImpBody base;
  BITCODE_BS version;
  BITCODE_BL num_bodies;
  Dwg_AECImpMassGroup_bodies *bodies;
  BITCODE_B unknown_138;
  BITCODE_H material;
} Dwg_AECImpMassGroup;

/* AecImpMaterialDef, imp class 164 (AecBase.tx) */
typedef struct _dwg_AECImpMaterialDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BL unknown_58;
} Dwg_AECImpMaterialDef;

/* AecImpMvBlockDef, imp class 86 (AecBase.tx) */
typedef struct _dwg_AECImpMvBlockDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECImpArray disp_rep_definitions;
  BITCODE_B unknown_98;
  BITCODE_H unknown_a0;
} Dwg_AECImpMvBlockDef;

/* AecImpMvBlockRef, imp class 87 (AecBase.tx) */
typedef struct _dwg_AECImpMvBlockRef
{
  Dwg_AECImpBlockRef base;
  BITCODE_BS version;
  Dwg_AECImpArray view_instances;
  BITCODE_BD unused_1;
  BITCODE_BD unused_2;
} Dwg_AECImpMvBlockRef;

/* AecImpOpening, imp class 560 (AecArchBase.tx) */
typedef struct _dwg_AECImpOpening
{
  Dwg_AECImpOpeningBase base;
  BITCODE_BS version;
  BITCODE_BS shape_type;
  BITCODE_H profile;
} Dwg_AECImpOpening;

/* AecImpOpeningEndcapStyle, imp class 674 (AecArchBase.tx) */
typedef struct _dwg_AECImpOpeningEndcapStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_H start_jamb_endcap;
  BITCODE_H end_jamb_endcap;
  BITCODE_H sill_endcap;
  BITCODE_H head_endcap;
} Dwg_AECImpOpeningEndcapStyle;

/* AecImpPoint, imp class 181 (AecBase.tx) */
typedef struct _dwg_AECImpPoint
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
} Dwg_AECImpPoint;

/* AecImpPolygon, imp class 89 (AecBase.tx) */
typedef struct _dwg_AECImpPolygon
{
  Dwg_AECImpCellLayoutTool base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_f8; /* AECGeProfile */
  BITCODE_H style;
} Dwg_AECImpPolygon;

/* AecImpPolygonStyle, imp class 90 (AecBase.tx) */
typedef struct _dwg_AECImpPolygonStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BD edge_width;
  BITCODE_RC justification;
  BITCODE_B unknown_64;
} Dwg_AECImpPolygonStyle;

/* AecImpProfileDef, imp class 91 (AecBase.tx) */
typedef struct _dwg_AECImpProfileDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_58;
  BITCODE_2RD insertion_point;
  BITCODE_RC extrusion_direction;
} Dwg_AECImpProfileDef;

typedef struct _dwg_AECImpPropSetOverrideContainer_override_property_sets
{
  BITCODE_H override_property_set;
} Dwg_AECImpPropSetOverrideContainer_override_property_sets;

typedef struct _dwg_AECImpPropSetOverrideContainer_override_objects
{
  BITCODE_RC override_object_type;
  BITCODE_H override_object_soft_target;
  BITCODE_H override_object_target;
  BITCODE_RC override_object_flag;
  BITCODE_T override_object_handle;
  BITCODE_H override_object_path;
} Dwg_AECImpPropSetOverrideContainer_override_objects;

/* AecImpPropSetOverrideContainer, imp class 1008 (AecScheduleData.tx) */
typedef struct _dwg_AECImpPropSetOverrideContainer
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_overrides;
  Dwg_AECImpPropSetOverrideContainer_override_property_sets *override_property_sets;
  Dwg_AECImpPropSetOverrideContainer_override_objects *override_objects;
} Dwg_AECImpPropSetOverrideContainer;

/* AecImpPropertySet, imp class 1001 (AecScheduleData.tx) */
typedef struct _dwg_AECImpPropertySet
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_H object_ref;
  BITCODE_H property_set_def;
  Dwg_AECImpArray array_68;
} Dwg_AECImpPropertySet;

typedef struct _dwg_AECImpPropertySetDef_applies_tos
{
  BITCODE_T applies_to;
} Dwg_AECImpPropertySetDef_applies_tos;

/* AecImpPropertySetDef, imp class 1002 (AecScheduleData.tx) */
typedef struct _dwg_AECImpPropertySetDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BL last_property_index;
  Dwg_AECImpArray property_defs;
  BITCODE_BS num_applies_to;
  Dwg_AECImpPropertySetDef_applies_tos *applies_tos;
  BITCODE_BS unknown_b8;
  BITCODE_B is_applied_to_objects;
  Dwg_AEC_ImpObj unknown_c0; /* AECClassificationArray */
  BITCODE_RC unknown_48;
  BITCODE_BL num_unknown_c0_defs;
  BITCODE_H *unknown_c0_defs;
  BITCODE_BL num_unknown_c0_ids;
  BITCODE_H *unknown_c0_ids;
} Dwg_AECImpPropertySetDef;

/* AecImpRail, imp class 570 (AecArchBase.tx) */
typedef struct _dwg_AECImpRail
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H profile;
  BITCODE_BL unknown_40;
  BITCODE_BS profile_type;
  BITCODE_BD width;
  BITCODE_BD depth;
  BITCODE_BS justification;
  BITCODE_BS profile_scaling;
  BITCODE_H material;
} Dwg_AECImpRail;

/* AecImpRailing, imp class 561 (AecArchBase.tx) */
typedef struct _dwg_AECImpRailing
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_BD handrail_horizontal_height;
  BITCODE_BD guardrail_horizontal_height;
  BITCODE_BD bottomrail_horizontal_height;
  BITCODE_BD unknown_150;
  BITCODE_BD handrail_offset_from_post;
  Dwg_AEC_ImpObj lower_profile;
  Dwg_AEC_ImpObj handrail;
  Dwg_AEC_ImpObj guardrail;
  Dwg_AEC_ImpObj bottomrail;
  BITCODE_BD balusters_max_distance;
  Dwg_AEC_ImpObj baluster;
  BITCODE_BD unknown_198;
  BITCODE_BD dynamic_posts_max_distance;
  Dwg_AEC_ImpObj fixed_post;
  Dwg_AEC_ImpObj dynamic_post;
  BITCODE_BS handrail_offset_side;
  BITCODE_BL flags;
  Dwg_AECImpArray posts;
  BITCODE_H style;
  BITCODE_BD guardrail_sloping_height;
  BITCODE_BD handrail_sloping_height;
  BITCODE_BD bottomrail_sloping_height;
  BITCODE_BD bottomrail_spacing;
  BITCODE_BS bottomrail_count;
  BITCODE_BS balusters_per_tread;
  BITCODE_BD guardrail_offset_from_post;
  BITCODE_BS guardrail_offset_side;
  Dwg_AEC_ImpObj baluster_profile;
  BITCODE_BD guardrail_entire_top_extension;
  BITCODE_BD guardrail_entire_bottom_extension;
  BITCODE_BD guardrail_flight_top_extension;
  BITCODE_BD guardrail_flight_bottom_extension;
  BITCODE_BD handrail_entire_top_extension;
  BITCODE_BD handrail_entire_bottom_extension;
  BITCODE_BD handrail_flight_top_extension;
  BITCODE_BD handrail_flight_bottom_extension;
  BITCODE_B is_add_to_guardrail_entire_top_extension;
  BITCODE_B is_add_to_guardrail_entire_bottom_extension;
  BITCODE_B is_add_to_guardrail_flight_top_extension;
  BITCODE_B is_add_to_guardrail_flight_bottom_extension;
  BITCODE_B is_add_to_handrail_entire_top_extension;
  BITCODE_B is_add_to_handrail_entire_bottom_extension;
  BITCODE_B is_add_to_handrail_flight_top_extension;
  BITCODE_B is_add_to_handrail_flight_bottom_extension;
  BITCODE_B is_use_stair_landing_extensions_at_floors;
  BITCODE_B is_use_stair_landing_extensions_at_flights;
  BITCODE_BD bottomrail_offset_from_post;
  BITCODE_BS bottomrail_offset_side;
  Dwg_AEC_ImpObj first_fixed_post;
  Dwg_AEC_ImpObj last_fixed_post;
} Dwg_AECImpRailing;

/* AecImpRailingPostDef, imp class 587 (AecArchBase.tx) */
typedef struct _dwg_AECImpRailingPostDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD linear_offset;
  BITCODE_BS is_hidden;
  BITCODE_BS bs71;
} Dwg_AECImpRailingPostDef;

/* AecImpRailingStyle, imp class 544 (AecArchBase.tx) */
typedef struct _dwg_AECImpRailingStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BS flags;
  BITCODE_BD guardrail_horizontal_height;
  BITCODE_BD guardrail_sloping_height;
  BITCODE_BD guardrail_offset_from_post;
  BITCODE_BS guardrail_offset_side;
  BITCODE_BD handrail_horizontal_height;
  BITCODE_BD handrail_sloping_height;
  BITCODE_BD handrail_offset_from_post;
  BITCODE_BS handrail_offset_side;
  BITCODE_BD bottomrail_horizontal_height;
  BITCODE_BD bottomrail_sloping_height;
  BITCODE_BD bottomrail_spacing;
  BITCODE_BS bottomrail_count;
  BITCODE_BD dynamic_posts_max_distance;
  BITCODE_BD balusters_max_distance;
  BITCODE_BS balusters_per_tread;
  Dwg_AEC_ImpObj handrail;
  Dwg_AEC_ImpObj guardrail;
  Dwg_AEC_ImpObj bottomrail;
  Dwg_AEC_ImpObj baluster;
  Dwg_AEC_ImpObj fixed_post;
  Dwg_AEC_ImpObj dynamic_post;
  BITCODE_BD guardrail_entire_top_extension;
  BITCODE_BD guardrail_entire_bottom_extension;
  BITCODE_BD guardrail_flight_top_extension;
  BITCODE_BD guardrail_flight_bottom_extension;
  BITCODE_BD handrail_entire_top_extension;
  BITCODE_BD handrail_entire_bottom_extension;
  BITCODE_BD handrail_flight_top_extension;
  BITCODE_BD handrail_flight_bottom_extension;
  BITCODE_B is_add_to_guardrail_entire_top_extension;
  BITCODE_B is_add_to_guardrail_entire_bottom_extension;
  BITCODE_B is_add_to_guardrail_flight_top_extension;
  BITCODE_B is_add_to_guardrail_flight_bottom_extension;
  BITCODE_B is_add_to_handrail_entire_top_extension;
  BITCODE_B is_add_to_handrail_entire_bottom_extension;
  BITCODE_B is_add_to_handrail_flight_top_extension;
  BITCODE_B is_add_to_handrail_flight_bottom_extension;
  BITCODE_B is_use_stair_landing_extensions_at_floors;
  BITCODE_B is_use_stair_landing_extensions_at_flights;
  BITCODE_BD bottomrail_offset_from_post;
  BITCODE_BS bottomrail_offset_side;
  Dwg_AEC_ImpObj first_fixed_post;
  Dwg_AEC_ImpObj last_fixed_post;
} Dwg_AECImpRailingStyle;

/* AecImpRailingVerticalComponent (AecArchBase.tx) */
typedef struct _dwg_AECImpRailingVerticalComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD rotation;
  BITCODE_BD top_extension;
  BITCODE_BS justification;
  BITCODE_BS profile_scaling;
  BITCODE_BD bottom_extension;
  BITCODE_H material;
} Dwg_AECImpRailingVerticalComponent;

/* AecImpRailingVerticalCompMassing, imp class 572 (AecArchBase.tx) */
typedef struct _dwg_AECImpRailingVerticalCompMassing
{
  Dwg_AECImpRailingVerticalComponent base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_68;
} Dwg_AECImpRailingVerticalCompMassing;

/* AecImpRoof, imp class 562 (AecArchBase.tx) */
typedef struct _dwg_AECImpRoof
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_e8;
  BITCODE_H material;
} Dwg_AECImpRoof;

typedef struct _dwg_AECUnitType_factors
{
  BITCODE_BL factor_unit;
  BITCODE_BL factor_exponent;
} Dwg_AECUnitType_factors;

/* AecUnitType (AecBase.tx) */
typedef struct _dwg_AECUnitType
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_factors;
  Dwg_AECUnitType_factors *factors;
  BITCODE_BS status;
} Dwg_AECUnitType;

/* AecImpScheduleDataFormat, imp class 1003 (AecScheduleData.tx) */
typedef struct _dwg_AECImpScheduleDataFormat
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_T prefix;
  BITCODE_T suffix;
  BITCODE_BS case_;
  BITCODE_BS unit_format;
  BITCODE_BS precision;
  BITCODE_BS decimal_separator;
  BITCODE_BS fraction_format;
  BITCODE_B is_suppress_leading_zeros;
  BITCODE_B is_suppress_trailing_zeros;
  BITCODE_B is_suppress0_feet;
  BITCODE_B is_suppress0_inches;
  BITCODE_BD round_off;
  BITCODE_BS zero_padding;
  BITCODE_T undefined_symbol;
  BITCODE_T false_text;
  BITCODE_T true_text;
  BITCODE_BS whole_number_separator;
  BITCODE_BS round_off_type;
  BITCODE_BD scale;
  BITCODE_T not_applicable;
  Dwg_AECUnitType unit_type;
  BITCODE_T unknown_130;
  BITCODE_BL unknown_138;
} Dwg_AECImpScheduleDataFormat;

typedef struct _dwg_AECImpScheduleTable_cell_items
{
  BITCODE_BS cell_item_type;
  BITCODE_BL cell_item_bl;
  BITCODE_BD cell_item_bd;
  BITCODE_T cell_item_t;
  BITCODE_B cell_item_b;
} Dwg_AECImpScheduleTable_cell_items;

typedef struct _dwg_AECImpScheduleTable_cells
{
  BITCODE_BS cell_type;
  BITCODE_BL cell_bl;
  BITCODE_BD cell_bd;
  BITCODE_T cell_t;
  BITCODE_B cell_b;
  BITCODE_BL cell_num_items;
  Dwg_AECImpScheduleTable_cell_items *cell_items;
} Dwg_AECImpScheduleTable_cells;

typedef struct _dwg_AECImpScheduleTable_rows
{
  Dwg_AECImpScheduleTable_cells *cells;
} Dwg_AECImpScheduleTable_rows;

/* AecImpScheduleTable, imp class 1500 (AecSchedule.tx) */
typedef struct _dwg_AECImpScheduleTable
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  BITCODE_BL num_entries;
  BITCODE_H *entries;
  BITCODE_B is_automatic_update;
  BITCODE_B is_add_new_objects_automatically;
  BITCODE_B is_scan_block_references;
  BITCODE_B is_scan_scan_x_refs;
  BITCODE_T layer_wildcard;
  BITCODE_BD scale;
  BITCODE_B is_down_direction;
  BITCODE_B is_repeat_title;
  BITCODE_B is_repeat_headers;
  BITCODE_B is_manual_heights;
  BITCODE_BD spacing;
  BITCODE_BD maximum_height;
  BITCODE_BL num_manual_heights;
  BITCODE_BD *manual_heights;
  BITCODE_B is_schedule_external_drawing;
  BITCODE_T reference_path;
  BITCODE_B unknown_160;
  BITCODE_BL unknown_164;
  BITCODE_BL unknown_168;
  Dwg_AECImpScheduleTable_rows *rows;
  BITCODE_RC unknown_178;
  BITCODE_T title;
  BITCODE_B unknown_188;
} Dwg_AECImpScheduleTable;

typedef struct _dwg_AECImpScheduleTableStyle_applies_tos
{
  BITCODE_T applies_to;
} Dwg_AECImpScheduleTableStyle_applies_tos;

/* AecImpScheduleTableStyle, imp class 1501 (AecSchedule.tx) */
typedef struct _dwg_AECImpScheduleTableStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_T title;
  BITCODE_B is_include_quantity_column;
  BITCODE_T unknown_68;
  BITCODE_H quantity_column_data_format;
  BITCODE_B obsolete_73;
  BITCODE_T obsolete_301;
  BITCODE_H obsolete_341;
  BITCODE_H obsolete_342;
  BITCODE_BL obsolete_92;
  Dwg_AEC_ImpObj title_override;
  Dwg_AEC_ImpObj column_override;
  Dwg_AEC_ImpObj matrix_override;
  Dwg_AEC_ImpObj unknown_90;
  Dwg_AEC_ImpObj unknown_98;
  Dwg_AEC_ImpObj header_tree;
  Dwg_AEC_ImpObj default_format;
  Dwg_AECImpArray sortings;
  BITCODE_BS num_applies_to;
  Dwg_AECImpScheduleTableStyle_applies_tos *applies_tos;
  BITCODE_B is_repeat_first_column;
  Dwg_AEC_ImpObj unknown_110; /* AECClassificationArray */
  BITCODE_BL num_unknown_110_defs;
  BITCODE_H *unknown_110_defs;
  BITCODE_BL num_unknown_110_ids;
  BITCODE_H *unknown_110_ids;
  BITCODE_RC unknown_118;
  BITCODE_B unknown_119;
} Dwg_AECImpScheduleTableStyle;

/* AecImpSlab, imp class 563 (AecArchBase.tx) */
typedef struct _dwg_AECImpSlab
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj slab_face;
  BITCODE_H style;
  BITCODE_BD horizontal_offset;
  BITCODE_BD vertical_offset;
  BITCODE_BD thickness;
  BITCODE_3BD pivot_point;
  BITCODE_RC unknown_128;
  Dwg_AECImpArray interferences;
  Dwg_AECImpArray custom_geometries;
} Dwg_AECImpSlab;

/* AecImpSlabEdgeStyle, imp class 551 (AecArchBase.tx) */
typedef struct _dwg_AECImpSlabEdgeStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_H fascia;
  BITCODE_H soffit;
  BITCODE_RC orientation;
  BITCODE_BD angle;
  BITCODE_BD soffit_angle;
  BITCODE_BD overhang;
  BITCODE_BD soffit_offset;
  BITCODE_BD bd44;
  BITCODE_BD horizontal_offset_from_slab_baseline;
  BITCODE_H fascia_material;
  BITCODE_H soffit_material;
} Dwg_AECImpSlabEdgeStyle;

/* AecImpSlabStyle, imp class 550 (AecArchBase.tx) */
typedef struct _dwg_AECImpSlabStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECImpArray components;
  BITCODE_H material_v40;
  BITCODE_H internal_edge_style;
  BITCODE_H perimeter_edge_style;
  BITCODE_BD slope_angle;
  BITCODE_BD vertical_offset;
  BITCODE_BD horizontal_offset;
  BITCODE_BD thickness;
  BITCODE_RC flags;
  BITCODE_H material;
} Dwg_AECImpSlabStyle;

/* AecImpSlice, imp class 92 (AecBase.tx) */
typedef struct _dwg_AECImpSlice
{
  Dwg_AECImpLayoutTool base;
  BITCODE_BS version;
  BITCODE_BL num_entities;
  BITCODE_H *entities;
  BITCODE_BD width;
  BITCODE_BD height;
} Dwg_AECImpSlice;

/* AecImpSpace, imp class 555 (AecArchBase.tx) */
typedef struct _dwg_AECImpSpace
{
  Dwg_AECImpCellLayoutTool base;
  BITCODE_BS version;
  BITCODE_H owner_boundary;
  BITCODE_H style;
  Dwg_AEC_ImpObj base_profile; /* AECGeProfile */
  BITCODE_BD base_height;
  BITCODE_BD ceiling_boundary_thickness;
  BITCODE_BD floor_boundary_thickness;
  BITCODE_BD height_of_space_above_ceiling_boundary;
  BITCODE_BL num_interference_ids;
  BITCODE_H *interference_ids;
  BITCODE_RC edit_boundary_flags;
  Dwg_AEC_ImpObj usable_profile; /* AECGeProfile */
  Dwg_AEC_ImpObj gross_profile; /* AECGeProfile */
  Dwg_AEC_ImpObj net_profile; /* AECGeProfile */
  BITCODE_BS geometry_type;
  BITCODE_BD height_below_floor;
  BITCODE_BD calculation_plane1;
  BITCODE_BD calculation_plane2;
  BITCODE_BS justification;
  BITCODE_RC assoc_flags;
  BITCODE_BS offset_boundaries;
  BITCODE_T name;
  BITCODE_H name_item;
  BITCODE_B unknown_188_b;
  BITCODE_RC unknown_188_rc;
  BITCODE_B has_body_188;
  BITCODE_BL unknown_218;
  BITCODE_BL unknown_21c;
  BITCODE_B unknown_220_b;
  BITCODE_RC unknown_220_rc;
  BITCODE_B has_body_220;
  BITCODE_B unknown_2b0_b;
  BITCODE_RC unknown_2b0_rc;
  BITCODE_B has_body_2b0;
  BITCODE_B unknown_340_b;
  BITCODE_RC unknown_340_rc;
  BITCODE_B has_body_340;
  Dwg_AECImpArray interferences;
  BITCODE_BL unknown_tail_type;
  BITCODE_BS unknown_tail_bs;
  BITCODE_BL unknown_tail_bl1;
  BITCODE_BL unknown_tail_bl2;
  Dwg_AEC_ImpObj floor_surface; /* AECSpaceSurface */
  Dwg_AEC_ImpObj ceiling_surface; /* AECSpaceSurface */
} Dwg_AECImpSpace;

/* AecImpSpaceProfileBased (AecArchBase.tx) */
typedef struct _dwg_AECImpSpaceProfileBased
{
  Dwg_AECImpSpace base;
  BITCODE_BS version;
} Dwg_AECImpSpaceProfileBased;

/* AecImpSpace2d, imp class 723 (AecArchBase.tx) */
typedef struct _dwg_AECImpSpace2d
{
  Dwg_AECImpSpaceProfileBased base;
  BITCODE_BS version;
} Dwg_AECImpSpace2d;

typedef struct _dwg_AECSpaceGraph_edge_rels
{
  BITCODE_BL boundary_rel;
} Dwg_AECSpaceGraph_edge_rels;

typedef struct _dwg_AECSpaceGraph_boundary_rels
{
  Dwg_AECSpaceGraph_edge_rels *edge_rels;
} Dwg_AECSpaceGraph_boundary_rels;

/* AecSpaceGraph (AecArchBase.tx) */
typedef struct _dwg_AECSpaceGraph
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL last_edge_index;
  BITCODE_BS edges_obj_version;
  BITCODE_T edges_name;
  BITCODE_BS edges_version;
  BITCODE_BL num_edges;
  Dwg_AEC_ImpObj *edges;
  Dwg_AECImpArray joints;
  Dwg_AECImpArray spaces;
  Dwg_AECSpaceGraph_boundary_rels *boundary_rels;
} Dwg_AECSpaceGraph;

/* AecImpSpaceBoundary, imp class 565 (AecArchBase.tx) */
typedef struct _dwg_AECImpSpaceBoundary
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  Dwg_AECSpaceGraph space_graph;
  BITCODE_BS is_manage_contained_spaces;
  BITCODE_H interior_material;
  BITCODE_H exterior_material;
} Dwg_AECImpSpaceBoundary;

/* AecImpSpaceExtrusion, imp class 722 (AecArchBase.tx) */
typedef struct _dwg_AECImpSpaceExtrusion
{
  Dwg_AECImpSpaceProfileBased base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj floor_surface; /* AECSpaceSurface */
  Dwg_AEC_ImpObj ceiling_surface; /* AECSpaceSurface */
} Dwg_AECImpSpaceExtrusion;

/* AecImpSpaceFreeform, imp class 720 (AecArchBase.tx) */
typedef struct _dwg_AECImpSpaceFreeform
{
  Dwg_AECImpCellLayoutTool base;
  BITCODE_BS space_version;
  BITCODE_H owner_boundary;
  BITCODE_H style;
  Dwg_AEC_ImpObj base_profile; /* AECGeProfile */
  BITCODE_BD base_height;
  BITCODE_BD ceiling_boundary_thickness;
  BITCODE_BD floor_boundary_thickness;
  BITCODE_BD height_of_space_above_ceiling_boundary;
  BITCODE_BL num_interference_ids;
  BITCODE_H *interference_ids;
  BITCODE_RC edit_boundary_flags;
  Dwg_AEC_ImpObj usable_profile; /* AECGeProfile */
  Dwg_AEC_ImpObj gross_profile; /* AECGeProfile */
  Dwg_AEC_ImpObj net_profile; /* AECGeProfile */
  BITCODE_BS geometry_type;
  BITCODE_BD height_below_floor;
  BITCODE_BD calculation_plane1;
  BITCODE_BD calculation_plane2;
  BITCODE_BS justification;
  BITCODE_RC assoc_flags;
  BITCODE_BS offset_boundaries;
  BITCODE_T name;
  BITCODE_H name_item;
  BITCODE_B unknown_188_b;
  BITCODE_RC unknown_188_rc;
  BITCODE_B has_body_188;
  BITCODE_BL unknown_218;
  BITCODE_BL unknown_21c;
  BITCODE_B unknown_220_b;
  BITCODE_RC unknown_220_rc;
  BITCODE_B has_body_220;
  BITCODE_B unknown_2b0_b;
  BITCODE_RC unknown_2b0_rc;
  BITCODE_B has_body_2b0;
  BITCODE_B unknown_340_b;
  BITCODE_RC unknown_340_rc;
  BITCODE_B has_body_340;
  Dwg_AECImpArray interferences;
  BITCODE_BL unknown_tail_type;
  BITCODE_BS unknown_tail_bs;
  BITCODE_BL unknown_tail_bl1;
  BITCODE_BL unknown_tail_bl2;
  Dwg_AEC_ImpObj floor_surface; /* AECSpaceSurface */
  Dwg_AEC_ImpObj ceiling_surface; /* AECSpaceSurface */
  BITCODE_BS version;
  BITCODE_BL unknown_468;
  BITCODE_BL unknown_46c;
  BITCODE_BL unknown_470;
  BITCODE_RCd unknown_474;
  BITCODE_H unknown_478;
  Dwg_AECImpArray unknown_428;
} Dwg_AECImpSpaceFreeform;

typedef struct _dwg_AECImpSpaceModifier_params
{
  BITCODE_T param_name;
  BITCODE_BD param_value;
} Dwg_AECImpSpaceModifier_params;

/* AecImpSpaceModifier, imp class 707 (AecArchBase.tx) */
typedef struct _dwg_AECImpSpaceModifier
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_T formula;
  BITCODE_BL num_params;
  Dwg_AECImpSpaceModifier_params *params;
  BITCODE_BL num_algorithms;
  BITCODE_T *algorithms;
} Dwg_AECImpSpaceModifier;

/* AecImpSpaceStyle, imp class 542 (AecArchBase.tx) */
typedef struct _dwg_AECImpSpaceStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_T unknown_58;
  BITCODE_BL unknown_60;
  BITCODE_BL unknown_64;
  BITCODE_BD unknown_68;
  BITCODE_BD target_area;
  BITCODE_BD min_area;
  BITCODE_BD max_area;
  BITCODE_BD target_length;
  BITCODE_BD min_length;
  BITCODE_BD max_length;
  BITCODE_BD target_width;
  BITCODE_BD min_width;
  BITCODE_BD max_width;
  BITCODE_BD gross_offset;
  BITCODE_H floor_material;
  BITCODE_H ceiling_material;
  BITCODE_BD usable_offset;
  BITCODE_H name_definition;
  BITCODE_BD net_offset;
} Dwg_AECImpSpaceStyle;

/* AecImpStair, imp class 566 (AecArchBase.tx) */
typedef struct _dwg_AECImpStair
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj calculator_data;
  Dwg_AEC_ImpObj stair_creator;
  BITCODE_H style;
  BITCODE_BD distance_to_first_tread_bottom;
  BITCODE_BD distance_to_first_tread_top;
  BITCODE_B is_add_tread_depth_bottom;
  BITCODE_B is_add_tread_depth_top;
  BITCODE_BS justification;
  BITCODE_BL flags;
  Dwg_AECImpArray components;
  BITCODE_BS terminate_with;
  BITCODE_BS min_flight_limit_type;
  BITCODE_BS min_flight_limit;
  BITCODE_BD min_flight_height;
  BITCODE_BS is_sloping_risers;
  BITCODE_BD unknown_180;
  BITCODE_BD additional_width;
  BITCODE_BD nosing_length;
  BITCODE_H winder_style;
  BITCODE_BL num_tread_angles;
  BITCODE_BD *tread_angles;
  BITCODE_BS max_flight_limit_type;
  BITCODE_BS max_flight_limit;
  BITCODE_BD max_flight_height;
  Dwg_AECImpArray spans;
  BITCODE_BD graphics_path_offset;
  Dwg_AECImpArray body_modifiers;
  Dwg_AECImpArray interferences;
  Dwg_AEC_ImpObj unknown_290;
  Dwg_AEC_ImpObj unknown_298;
  Dwg_AEC_ImpObj unknown_2a0;
} Dwg_AECImpStair;

/* AecImpStairCalculatorData, imp class 576 (AecArchBase.tx) */
typedef struct _dwg_AECImpStairCalculatorData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD unknown_38;
  BITCODE_BD height;
  BITCODE_BD length;
  BITCODE_BD riser;
  BITCODE_BD tread;
  BITCODE_BD calc_value;
  BITCODE_BD tread_thickness;
  BITCODE_BD floor_top_offset;
  BITCODE_BD unknown_78;
  BITCODE_BD floor_top_depth;
  BITCODE_BD floor_bottom_offset;
  BITCODE_BD unknown_90;
  BITCODE_BD floor_bottom_depth;
  BITCODE_BD headroom_height;
  BITCODE_BD unknown_a8;
  BITCODE_BD nosing_length;
  BITCODE_BD riser_thickness;
  BITCODE_BD unknown_c0;
  BITCODE_BD unknown_c8;
  BITCODE_BL riser_count;
  BITCODE_BL type;
  Dwg_AEC_ImpObj unknown_d8;
  BITCODE_B is_display_risers;
  BITCODE_B is_display_treads;
  BITCODE_BD landing_thickness;
  BITCODE_BD side_clearance;
  BITCODE_BD unknown_f8;
  BITCODE_BD unknown_100;
} Dwg_AECImpStairCalculatorData;

/* AecImpStairCalculatorLimits, imp class 577 (AecArchBase.tx) */
typedef struct _dwg_AECImpStairCalculatorLimits
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD bd40;
  BITCODE_BD unknown_40;
  BITCODE_BD bd41;
  BITCODE_BD bd42;
  BITCODE_BD unknown_58;
  BITCODE_BD bd43;
  BITCODE_BD unknown_68;
  BITCODE_BD unknown_70;
  BITCODE_BD unknown_78;
  BITCODE_BD unknown_80;
  BITCODE_BD unknown_88;
  BITCODE_BD unknown_90;
  BITCODE_BD unknown_98;
  BITCODE_BD unknown_a0;
  BITCODE_BD unknown_a8;
  BITCODE_BD unknown_b0;
  BITCODE_BD unknown_b8;
  BITCODE_BD unknown_c0;
} Dwg_AECImpStairCalculatorLimits;

/* AecImpStairComponent (AecArchBase.tx) */
typedef struct _dwg_AECImpStairComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj left_side;
  Dwg_AEC_ImpObj right_side;
  Dwg_AEC_ImpObj unknown_48;
  Dwg_AEC_ImpObj unknown_50;
} Dwg_AECImpStairComponent;

/* AecImpStairCustomComponent, imp class 697 (AecArchBase.tx) */
typedef struct _dwg_AECImpStairCustomComponent
{
  Dwg_AECImpStairComponent base;
  BITCODE_BS version;
  BITCODE_BS unknown_60;
  Dwg_AEC_ImpObj obj_68;
} Dwg_AECImpStairCustomComponent;

/* AecImpStairFlight (AecArchBase.tx) */
typedef struct _dwg_AECImpStairFlight
{
  Dwg_AECImpStairComponent base;
  BITCODE_BS version;
  BITCODE_BD start_left_offset;
  BITCODE_BD start_right_offset;
  BITCODE_BD end_left_offset;
  BITCODE_BD end_right_offset;
  BITCODE_BD bd44;
  BITCODE_BD bd45;
} Dwg_AECImpStairFlight;

/* AecImpStairFlightArc, imp class 640 (AecArchBase.tx) */
typedef struct _dwg_AECImpStairFlightArc
{
  Dwg_AECImpStairFlight base;
  BITCODE_BS version;
  Dwg_AEC_OdGeCurve2d _od_ge_curve2d_98;
} Dwg_AECImpStairFlightArc;

/* AecImpStairFlightLinear, imp class 639 (AecArchBase.tx) */
typedef struct _dwg_AECImpStairFlightLinear
{
  Dwg_AECImpStairFlight base;
  BITCODE_BS version;
  BITCODE_2RD start_point;
  BITCODE_2RD end_point;
} Dwg_AECImpStairFlightLinear;

/* AecImpStairStyle, imp class 543 (AecArchBase.tx) */
typedef struct _dwg_AECImpStairStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_BD nosing_length;
  Dwg_AECImpArray components;
  BITCODE_BL is_allow_vary_components;
  BITCODE_BD tread_thickness;
  BITCODE_BD riser_thickness;
  BITCODE_BD landing_thickness;
  BITCODE_BD additional_width;
  BITCODE_BD distance_to_first_tread_top;
  BITCODE_BD distance_to_first_tread_bottom;
  BITCODE_B is_use_rule_based_calculator;
  BITCODE_BD rule_min_limit;
  BITCODE_BD rule_max_limit;
  BITCODE_BD riser_height_mult;
  BITCODE_BD tread_depth_mult;
  BITCODE_BD min_slope_riser_height;
  BITCODE_BD opt_slope_riser_height;
  BITCODE_BD max_slope_riser_height;
  BITCODE_BD max_slope_tread_depth;
  BITCODE_BD opt_slope_tread_depth;
  BITCODE_BD min_slope_tread_depth;
  BITCODE_BD landing_length;
  BITCODE_BS landing_location;
  BITCODE_H tread_material;
  BITCODE_H riser_material;
  BITCODE_H landing_material;
} Dwg_AECImpStairStyle;

/* AecImpStairTurn, imp class 641 (AecArchBase.tx) */
typedef struct _dwg_AECImpStairTurn
{
  Dwg_AECImpStairComponent base;
  BITCODE_BS version;
  BITCODE_BS type;
  BITCODE_BD left_offset;
  BITCODE_BD right_offset;
  BITCODE_BL num_points;
  BITCODE_2RD *points;
  BITCODE_2RD center_point;
  BITCODE_BD unknown_90;
  BITCODE_BD unknown_98;
} Dwg_AECImpStairTurn;

/* AecImpStdSizeOpeningList, imp class 545 (AecArchBase.tx) */
typedef struct _dwg_AECImpStdSizeOpeningList
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECImpArray std_size_openings;
} Dwg_AECImpStdSizeOpeningList;

/* AecImpWall (AecArchBase.tx) */
typedef struct _dwg_AECImpWall
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  BITCODE_H cleanup_group_def;
  BITCODE_BD height;
  BITCODE_BD justification;
  BITCODE_BD width;
  BITCODE_BD cleanup_radius;
  Dwg_AEC_ImpObj top_cut_line;
  Dwg_AEC_ImpObj bottom_cut_line;
  Dwg_AECImpArray modifiers;
  Dwg_AECImpArray style_overrides;
  Dwg_AECImpArray interferences;
  Dwg_AECImpArray merge_infos;
  Dwg_AECImpArray custom_geometries;
  BITCODE_BS graph_line_position;
  Dwg_AECImpArray wall_comp_overrides;
} Dwg_AECImpWall;

/* AecImpWallArc, imp class 568 (AecArchBase.tx) */
typedef struct _dwg_AECImpWallArc
{
  Dwg_AECImpWall base;
  BITCODE_BS version;
  BITCODE_BD arc_center;
  BITCODE_BD delta_angle;
  BITCODE_B is_clockwise;
} Dwg_AECImpWallArc;

/* AecImpWallLinear, imp class 569 (AecArchBase.tx) */
typedef struct _dwg_AECImpWallLinear
{
  Dwg_AECImpWall base;
  BITCODE_BS version;
  BITCODE_BD length;
} Dwg_AECImpWallLinear;

/* AecImpWallModStyle, imp class 546 (AecArchBase.tx) */
typedef struct _dwg_AECImpWallModStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_58;
} Dwg_AECImpWallModStyle;

/* AecImpWallStyle, imp class 547 (AecArchBase.tx) */
typedef struct _dwg_AECImpWallStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_H endcap_style;
  BITCODE_H opening_endcap_style;
  BITCODE_H window_endcap_style;
  BITCODE_H door_endcap_style;
  BITCODE_H window_assembly_endcap_style;
  BITCODE_H shrinkwrap_material;
  Dwg_AECImpArray components;
  BITCODE_BS flags;
  BITCODE_BD wall_width;
  BITCODE_BD base_height;
  BITCODE_BD roof_line_offset;
  BITCODE_BD floor_line_offset;
  BITCODE_BD cleanup_radius;
  BITCODE_B automatic_cleanups;
  BITCODE_H cleanup_group_def;
  BITCODE_RCd justification;
  BITCODE_B is_left_side_exterior;
  BITCODE_B is_right_side_exterior;
} Dwg_AECImpWallStyle;

/* AecImpWindow, imp class 559 (AecArchBase.tx) */
typedef struct _dwg_AECImpWindow
{
  Dwg_AECImpOpenFiller base;
  BITCODE_BS version;
  BITCODE_H style;
  BITCODE_B unknown_130;
  BITCODE_BS unknown_134;
  BITCODE_BD unknown_138;
  BITCODE_BD unknown_140;
  BITCODE_BD unknown_148;
  BITCODE_B unknown_150;
} Dwg_AECImpWindow;

/* AecImpWindowAssembly, imp class 554 (AecArchBase.tx) */
typedef struct _dwg_AECImpWindowAssembly
{
  Dwg_AECImpGridAssembly base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD height;
  BITCODE_BD rise;
} Dwg_AECImpWindowAssembly;

/* AecImpWindowAssemblyStyle, imp class 541 (AecArchBase.tx) */
typedef struct _dwg_AECImpWindowAssemblyStyle
{
  Dwg_AECImpGridAssemblyStyle base;
  BITCODE_BS version;
  BITCODE_BD bd43;
  BITCODE_BD bd42;
  BITCODE_BD bd44;
  BITCODE_BS bs70;
  BITCODE_BS shape_type;
  BITCODE_H profile;
} Dwg_AECImpWindowAssemblyStyle;

/* AecImpWindowStyle, imp class 548 (AecArchBase.tx) */
typedef struct _dwg_AECImpWindowStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_B auto_adjust_to_width_of_wall;
  BITCODE_BD frame_width;
  BITCODE_BD frame_depth;
  BITCODE_BD sash_width;
  BITCODE_BD sash_depth;
  BITCODE_BD glass_thickness;
  BITCODE_BS window_type;
  BITCODE_BS window_shape;
  BITCODE_H profile;
  BITCODE_H frame_material;
  BITCODE_H sash_material;
  BITCODE_H glass_material;
  BITCODE_H muntins_material;
  BITCODE_B unknown_b8;
  BITCODE_B is_butt_glazing_at_corner;
  BITCODE_BD corner_frame_width;
} Dwg_AECImpWindowStyle;

/* AecImpZone, imp class 708 (AecArchBase.tx) */
typedef struct _dwg_AECImpZone
{
  Dwg_AECImpGeo base;
  BITCODE_BS version;
  BITCODE_H style;
  BITCODE_T name;
  BITCODE_H name_definition;
  BITCODE_BD boundary_offset;
  BITCODE_RC unknown_108;
  Dwg_AECImpArray spaces;
  Dwg_AECImpArray zones;
  BITCODE_B may_include_areas;
  BITCODE_B may_include_area_groups;
  BITCODE_BL num_calculation_types;
  BITCODE_T *calculation_types;
  BITCODE_B has_unknown_198;
  Dwg_AECGeProfile unknown_198;
} Dwg_AECImpZone;

/* AecImpZoneDefNode (AecArchBase.tx) */
typedef struct _dwg_AECImpZoneDefNode
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_T node_description;
  BITCODE_BS can_include_flags;
  BITCODE_H zone_style;
  BITCODE_BL num_calculation_types;
  BITCODE_T *calculation_types;
  BITCODE_BL num_modifiers;
  BITCODE_H *modifiers;
} Dwg_AECImpZoneDefNode;

/* AecZoneDefNode, imp class 713 (AecArchBase.tx) */
typedef struct _dwg_AECZoneDefNode
{
  Dwg_AECAbstractTreeNodeSpace base;
  BITCODE_BS version;
  Dwg_AECImpZoneDefNode imp;
} Dwg_AECZoneDefNode;

/* AecImpZoneDef, imp class 709 (AecArchBase.tx) */
typedef struct _dwg_AECImpZoneDef
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECZoneDefNode zone_def_node_58;
} Dwg_AECImpZoneDef;

/* AecImpZoneStyle, imp class 711 (AecArchBase.tx) */
typedef struct _dwg_AECImpZoneStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  BITCODE_B is_space_exclusive;
  BITCODE_B is_zone_exclusive;
  BITCODE_H name_definition;
} Dwg_AECImpZoneStyle;

/* AecIndexSpecifier (AecBase.tx) */
typedef struct _dwg_AECIndexSpecifier
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECIndexSpecifier;

/* AecIndexSpecifierBoundaryEdge, imp class 96 (AecBase.tx) */
typedef struct _dwg_AECIndexSpecifierBoundaryEdge
{
  Dwg_AECIndexSpecifier base;
  BITCODE_BS version;
  BITCODE_BS is_bottom;
} Dwg_AECIndexSpecifierBoundaryEdge;

/* AecIndexSpecifierExplicit, imp class 97 (AecBase.tx) */
typedef struct _dwg_AECIndexSpecifierExplicit
{
  Dwg_AECIndexSpecifier base;
  BITCODE_BS version;
  BITCODE_BL num_vec_40;
  BITCODE_BS *vec_40;
} Dwg_AECIndexSpecifierExplicit;

/* AecIndexSpecifierLocation, imp class 98 (AecBase.tx) */
typedef struct _dwg_AECIndexSpecifierLocation
{
  Dwg_AECIndexSpecifier base;
  BITCODE_BS version;
  BITCODE_BS is_end;
} Dwg_AECIndexSpecifierLocation;

/* AecInstanceBasedValue (AecArchBase.tx) */
typedef struct _dwg_AECInstanceBasedValue
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD base_value;
  BITCODE_BD operand;
  BITCODE_BS operator_;
  BITCODE_B use_base_value;
} Dwg_AECInstanceBasedValue;

/* AecInterferenceEntityData, imp class 180 (AecBase.tx) */
typedef struct _dwg_AECInterferenceEntityData
{
  Dwg_AECDbObjectIdNotificationData base;
  BITCODE_BS version;
} Dwg_AECInterferenceEntityData;

/* AecInterferenceEntityProfileData (AecArchBase.tx) */
typedef struct _dwg_AECInterferenceEntityProfileData
{
  Dwg_AECDbObjectIdNotificationData base;
  BITCODE_BS version;
  BITCODE_RC save_profile_flags;
  Dwg_AECGeProfile ge_profile_78;
} Dwg_AECInterferenceEntityProfileData;

typedef struct _dwg_AECLayerKeyDefinition_overrides
{
  BITCODE_T override_by_index;
} Dwg_AECLayerKeyDefinition_overrides;

/* AecLayerKeyDefinition, imp class 99 (AecBase.tx) */
typedef struct _dwg_AECLayerKeyDefinition
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T key;
  BITCODE_T layer_name;
  BITCODE_T lk_description;
  BITCODE_T line_type;
  BITCODE_T plot_style;
  BITCODE_CMC color;
  BITCODE_BS color_index;
  BITCODE_BL line_weight;
  BITCODE_B is_plotted;
  BITCODE_BL num_overrides;
  Dwg_AECLayerKeyDefinition_overrides *overrides;
  BITCODE_BL unknown_a0;
} Dwg_AECLayerKeyDefinition;

/* AecLayoutCurveNode, imp class 101 (AecBase.tx) */
typedef struct _dwg_AECLayoutCurveNode
{
  Dwg_AECLayoutNode base;
  BITCODE_BS version;
  BITCODE_BD offset_x;
} Dwg_AECLayoutCurveNode;

/* AecLayoutGrid2dCell, imp class 102 (AecBase.tx) */
typedef struct _dwg_AECLayoutGrid2dCell
{
  Dwg_AECLayoutCell base;
  BITCODE_BS version;
  BITCODE_BL cell_number_along_x;
  BITCODE_BL cell_number_along_y;
} Dwg_AECLayoutGrid2dCell;

/* AecLayoutGrid2dNode, imp class 103 (AecBase.tx) */
typedef struct _dwg_AECLayoutGrid2dNode
{
  Dwg_AECLayoutCurveNode base;
  BITCODE_BS version;
  BITCODE_BD offset_y;
} Dwg_AECLayoutGrid2dNode;

/* AecLayoutGrid3dCell, imp class 104 (AecBase.tx) */
typedef struct _dwg_AECLayoutGrid3dCell
{
  Dwg_AECLayoutGrid2dCell base;
  BITCODE_BS version;
  BITCODE_BL cell_number_along_z;
  BITCODE_BL cell_plane;
} Dwg_AECLayoutGrid3dCell;

/* AecLayoutGrid3dNode, imp class 105 (AecBase.tx) */
typedef struct _dwg_AECLayoutGrid3dNode
{
  Dwg_AECLayoutGrid2dNode base;
  BITCODE_BS version;
  BITCODE_BD offset_z;
} Dwg_AECLayoutGrid3dNode;

/* AecLayoutVolume (AecBase.tx) */
typedef struct _dwg_AECLayoutVolume
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL index;
} Dwg_AECLayoutVolume;

/* AecLayoutGrid3dVolume, imp class 106 (AecBase.tx) */
typedef struct _dwg_AECLayoutGrid3dVolume
{
  Dwg_AECLayoutVolume base;
  BITCODE_BS version;
  BITCODE_BL x_position;
  BITCODE_BL y_position;
  BITCODE_BL z_position;
} Dwg_AECLayoutGrid3dVolume;

/* AecLineWorkComponent, imp class 140 (AecBase.tx) */
typedef struct _dwg_AECLineWorkComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS index;
  BITCODE_T name;
  BITCODE_T lw_comp_description;
} Dwg_AECLineWorkComponent;

/* AecLineWorkRule, imp class 141 (AecBase.tx) */
typedef struct _dwg_AECLineWorkRule
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component_index;
  BITCODE_BL unknown_60;
  BITCODE_CMC color;
  BITCODE_BS color_index;
  BITCODE_T lw_rule_description;
} Dwg_AECLineWorkRule;

/* AecMvBlockAttribute, imp class 109 (AecBase.tx) */
typedef struct _dwg_AECMvBlockAttribute
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T prompt;
  BITCODE_H layer;
  BITCODE_CMC color;
  BITCODE_BS color_index;
  BITCODE_H linetype;
  BITCODE_RC text_horz_alignment;
  BITCODE_RC text_vert_alignment;
  BITCODE_3BD position;
  BITCODE_3BD alignment_point;
  BITCODE_3BD normal;
  BITCODE_BD thickness;
  BITCODE_BD oblique;
  BITCODE_BD rotation;
  BITCODE_BD height;
  BITCODE_BD width_factor;
  BITCODE_T value;
  BITCODE_H text_style;
  BITCODE_B is_backward;
  BITCODE_B is_upside_down;
  BITCODE_T tag;
  BITCODE_B is_invisible;
  BITCODE_BS unknown_10a;
  BITCODE_BS line_weight;
  BITCODE_BD linetype_scale;
  BITCODE_BS unknown_118;
  BITCODE_H unknown_120;
} Dwg_AECMvBlockAttribute;

/* AecMvBlockDispRepDef, imp class 110 (AecBase.tx) */
typedef struct _dwg_AECMvBlockDispRepDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H display_representation;
  Dwg_AECImpArray array_40;
} Dwg_AECMvBlockDispRepDef;

/* AecMvBlockViewDefinition, imp class 111 (AecBase.tx) */
typedef struct _dwg_AECMvBlockViewDefinition
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H block;
  BITCODE_BS bs90;
} Dwg_AECMvBlockViewDefinition;

/* AecMvBlockViewInstance, imp class 112 (AecBase.tx) */
typedef struct _dwg_AECMvBlockViewInstance
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H block;
  BITCODE_3BD offset;
  Dwg_AECImpArray array_58;
} Dwg_AECMvBlockViewInstance;

/* AecOverride (AecBase.tx) */
typedef struct _dwg_AECOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECOverride;

/* AecOverrideCalculationModifier, imp class 5510 (AecAreaCalculationBase.tx) */
typedef struct _dwg_AECOverrideCalculationModifier
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_BL num_modifiers;
  BITCODE_H *modifiers;
} Dwg_AECOverrideCalculationModifier;

/* AecOverrideCanBoundSpaces, imp class 196 (AecBase.tx) */
typedef struct _dwg_AECOverrideCanBoundSpaces
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_BS bound_spaces;
} Dwg_AECOverrideCanBoundSpaces;

/* AecOverrideDispProps, imp class 114 (AecBase.tx) */
typedef struct _dwg_AECOverrideDispProps
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_H disp_rep;
  BITCODE_H disp_props;
} Dwg_AECOverrideDispProps;

/* AecOverrideHatchAlignment, imp class 171 (AecBase.tx) */
typedef struct _dwg_AECOverrideHatchAlignment
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_H disp_rep;
  BITCODE_H material;
  BITCODE_BS unknown_50;
  BITCODE_BS is_apply_by_orientation;
  BITCODE_BD offset_x;
  BITCODE_BD offset_y;
  BITCODE_BD rotation;
  BITCODE_3BD plane_origin;
  BITCODE_3BD plane_normal;
} Dwg_AECOverrideHatchAlignment;

/* AecOverrideMask, imp class 115 (AecBase.tx) */
typedef struct _dwg_AECOverrideMask
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_H display_representation;
  BITCODE_H mask_block;
} Dwg_AECOverrideMask;

/* AecOverrideMaterialAssignment, imp class 172 (AecBase.tx) */
typedef struct _dwg_AECOverrideMaterialAssignment
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_H material;
  BITCODE_BS component_id;
  BITCODE_BL location_id;
} Dwg_AECOverrideMaterialAssignment;

/* AecOverrideScheduleDataLocation, imp class 1009 (AecScheduleData.tx) */
typedef struct _dwg_AECOverrideScheduleDataLocation
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_3BD location;
} Dwg_AECOverrideScheduleDataLocation;

typedef struct _dwg_AECProperty_value_items
{
  BITCODE_BS value_item_type;
  BITCODE_BL value_item_bl;
  BITCODE_BD value_item_bd;
  BITCODE_T value_item_t;
  BITCODE_B value_item_b;
} Dwg_AECProperty_value_items;

/* AecProperty, imp class 1006 (AecScheduleData.tx) */
typedef struct _dwg_AECProperty
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL property_def_index;
  BITCODE_BS type;
  BITCODE_BS value_type;
  BITCODE_BL value_bl;
  BITCODE_BD value_bd;
  BITCODE_T value_t;
  BITCODE_B value_b;
  BITCODE_BL value_num_items;
  Dwg_AECProperty_value_items *value_items;
  BITCODE_B is_unspecified;
  BITCODE_H list_item_hard_pointer_id;
  Dwg_AECUnitType unit_type;
} Dwg_AECProperty;

typedef struct _dwg_AECPropertyDef_default_value_items
{
  BITCODE_BS default_value_item_type;
  BITCODE_BL default_value_item_bl;
  BITCODE_BD default_value_item_bd;
  BITCODE_T default_value_item_t;
  BITCODE_B default_value_item_b;
} Dwg_AECPropertyDef_default_value_items;

/* AecPropertyDef, imp class 1007 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL index;
  BITCODE_T name;
  BITCODE_BS type;
  BITCODE_B is_automatic;
  BITCODE_BL num_query_infos;
  Dwg_AEC_QueryInfo *query_infos;
  BITCODE_H data_format;
  BITCODE_BS default_value_type;
  BITCODE_BL default_value_bl;
  BITCODE_BD default_value_bd;
  BITCODE_T default_value_t;
  BITCODE_B default_value_b;
  BITCODE_BL default_value_num_items;
  Dwg_AECPropertyDef_default_value_items *default_value_items;
  BITCODE_B is_default_unspecified;
  Dwg_AECUnitType unit_type;
  BITCODE_H list_hard_id;
  BITCODE_H list_item_hard_id;
  BITCODE_T global_name;
  BITCODE_RC is_locked;
  BITCODE_BL order;
} Dwg_AECPropertyDef;

/* AecPropertyDefAnchor, imp class 1020 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDefAnchor
{
  Dwg_AECPropertyDef base;
  BITCODE_BS version;
  BITCODE_H property_set_def;
  BITCODE_BL propery_def_index;
  BITCODE_RC unknown_120;
} Dwg_AECPropertyDefAnchor;

/* AecPropertyDefClassification, imp class 1010 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDefClassification
{
  Dwg_AECPropertyDef base;
  BITCODE_BS version;
  BITCODE_H classification_system;
  BITCODE_H property_set_def;
  BITCODE_BL property_def_index;
  BITCODE_RC unknown_120;
} Dwg_AECPropertyDefClassification;

typedef struct _dwg_AECPropertyDefFormula_variables
{
  BITCODE_BL variable_id;
  Dwg_AEC_ImpObj variable_data;
  BITCODE_H variable_property_set_def;
  BITCODE_BL variable_property_def_index;
  BITCODE_B variable_is_local;
} Dwg_AECPropertyDefFormula_variables;

/* AecPropertyDefFormula, imp class 1011 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDefFormula
{
  Dwg_AECPropertyDef base;
  BITCODE_BS version;
  BITCODE_T operators;
  BITCODE_RCd use_name_as_desctiption;
  BITCODE_BL num_variables;
  Dwg_AECPropertyDefFormula_variables *variables;
} Dwg_AECPropertyDefFormula;

/* AecPropertyDefGraphic, imp class 1021 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDefGraphic
{
  Dwg_AECPropertyDef base;
  BITCODE_BS version;
  BITCODE_BL type;
  BITCODE_T block_name;
  BITCODE_T path;
  BITCODE_BD rotation;
  BITCODE_T layer_key;
} Dwg_AECPropertyDefGraphic;

/* AecPropertyDefLocation, imp class 1012 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDefLocation
{
  Dwg_AECPropertyDef base;
  BITCODE_BS version;
  BITCODE_T aec_class_name;
  BITCODE_H property_set_def;
  BITCODE_BL propery_def_index;
  BITCODE_RC unknown_120;
} Dwg_AECPropertyDefLocation;

typedef struct _dwg_AECPropertyDefMaterial_classes
{
  BITCODE_T aec_class_name;
  BITCODE_BL material;
} Dwg_AECPropertyDefMaterial_classes;

typedef struct _dwg_AECPropertyDefMaterial_unknown_160s
{
  BITCODE_T unknown_160;
  BITCODE_BL unknown_178;
} Dwg_AECPropertyDefMaterial_unknown_160s;

/* AecPropertyDefMaterial, imp class 1013 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDefMaterial
{
  Dwg_AECPropertyDef base;
  BITCODE_BS version;
  BITCODE_BL num_classes;
  Dwg_AECPropertyDefMaterial_classes *classes;
  BITCODE_BL num_unknown_160;
  Dwg_AECPropertyDefMaterial_unknown_160s *unknown_160s;
  BITCODE_H property_set_def;
  BITCODE_BL property_def_index;
  BITCODE_RC use_name_as_desctiption;
} Dwg_AECPropertyDefMaterial;

/* AecPropertyDefProject, imp class 1014 (AecScheduleData.tx) */
typedef struct _dwg_AECPropertyDefProject
{
  Dwg_AECPropertyDef base;
  BITCODE_BS version;
  BITCODE_BL project_info_index;
  BITCODE_T project_name;
  BITCODE_T project_part;
  BITCODE_RC unknown_120;
} Dwg_AECPropertyDefProject;

/* AecRailing, imp class 582 (AecArchBase.tx) */
typedef struct _dwg_AECRailing
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
} Dwg_AECRailing;

/* AecRailingHeightInfo (AecArchBase.tx) */
typedef struct _dwg_AECRailingHeightInfo
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BL num_vec_38;
  BITCODE_BD *vec_38;
  BITCODE_BL num_vec_50;
  BITCODE_BD *vec_50;
  BITCODE_BL num_vec_68;
  BITCODE_BD *vec_68;
  BITCODE_BS bs71;
  Dwg_AEC_ImpObj obj_80;
} Dwg_AECRailingHeightInfo;

/* AecRailingLowerProfile, imp class 583 (AecArchBase.tx) */
typedef struct _dwg_AECRailingLowerProfile
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj polyline;
  BITCODE_BL num_node_offsets;
  BITCODE_BD *node_offsets;
  BITCODE_BL num_node_elevations;
  BITCODE_BD *node_elevations;
  BITCODE_BD unknown_70;
  BITCODE_BD base_elevation;
  BITCODE_BL num_node_slope_infos;
  BITCODE_BS *node_slope_infos;
  Dwg_AECRailingHeightInfo height_info;
} Dwg_AECRailingLowerProfile;

/* AecRailingPost, imp class 586 (AecArchBase.tx) */
typedef struct _dwg_AECRailingPost
{
  Dwg_AECRailingVerticalComponent base;
  BITCODE_BS version;
} Dwg_AECRailingPost;

/* AecRoofComp, imp class 588 (AecArchBase.tx) */
typedef struct _dwg_AECRoofComp
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
  Dwg_AECGeRoofSolution normal_type;
} Dwg_AECRoofComp;

/* AecsDbDispPropsMember, AECS_DISP_PROPS_MEMBER (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispPropsMember
{
  Dwg_AECDbDispProps base;
  BITCODE_BS version;
  Dwg_AECImpArray components;
  Dwg_AECImpArray custom_blocks;
  BITCODE_RC is_disable_cusom_blocks;
  BITCODE_RC unknown_c9;
} Dwg_AECSDbDispPropsMember;

/* AecsDbDispPropsMemberLogical, AECS_DISP_PROPS_MEMBER_LOGICAL (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispPropsMemberLogical
{
  Dwg_AECSDbDispPropsMember base;
  BITCODE_BS version;
  Dwg_AECImpArray array_d8;
} Dwg_AECSDbDispPropsMemberLogical;

/* AecsDbDispPropsMemberProjected, AECS_DISP_PROPS_MEMBER_PROJECTED (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispPropsMemberProjected
{
  Dwg_AECSDbDispPropsMember base;
  BITCODE_BS version;
  Dwg_AECImpArray array_d8;
  Dwg_AECImpArray array_118;
} Dwg_AECSDbDispPropsMemberProjected;

/* AecsDbDispPropsMemberPlan, AECS_DISP_PROPS_MEMBER_PLAN (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispPropsMemberPlan
{
  Dwg_AECSDbDispPropsMemberProjected base;
  BITCODE_BS version;
  Dwg_AECImpArray array_160;
  Dwg_AECImpArray array_1a0;
  BITCODE_BD cut_plane;
  BITCODE_RC rc72;
} Dwg_AECSDbDispPropsMemberPlan;

/* AecsDbDispPropsMemberPlanSketch, AECS_DISP_PROPS_MEMBER_PLAN_SKETCH (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispPropsMemberPlanSketch
{
  Dwg_AECSDbDispPropsMemberPlan base;
  BITCODE_BS version;
  Dwg_AECImpArray array_1f8;
  BITCODE_BD start_offset;
  BITCODE_BD end_offset;
  BITCODE_BD offset;
  BITCODE_RC rc73;
} Dwg_AECSDbDispPropsMemberPlanSketch;

/* AecsDbDispRepMemberProjected, AECS_DISP_REP_MEMBER_PROJECTED (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberProjected
{
  Dwg_AECSDbDispRepMember base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberProjected;

/* AecsDbDispRepMemberElevationDesign, AECS_DISP_REP_MEMBER_ELEVATION_DESIGN (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberElevationDesign
{
  Dwg_AECSDbDispRepMemberProjected base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberElevationDesign;

/* AecsDbDispRepMemberElevationDetail, AECS_DISP_REP_MEMBER_ELEVATION_DETAIL (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberElevationDetail
{
  Dwg_AECSDbDispRepMemberProjected base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberElevationDetail;

/* AecsDbDispRepMemberLogical, AECS_DISP_REP_MEMBER_LOGICAL (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberLogical
{
  Dwg_AECSDbDispRepMember base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberLogical;

/* AecsDbDispRepMemberModel, AECS_DISP_REP_MEMBER_MODEL (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberModel
{
  Dwg_AECSDbDispRepMember base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberModel;

/* AecsDbDispRepMemberModelDesign, AECS_DISP_REP_MEMBER_MODEL_DESIGN (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberModelDesign
{
  Dwg_AECSDbDispRepMemberModel base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberModelDesign;

/* AecsDbDispRepMemberModelDetail, AECS_DISP_REP_MEMBER_MODEL_DETAIL (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberModelDetail
{
  Dwg_AECSDbDispRepMemberModel base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberModelDetail;

/* AecsDbDispRepMemberPlan, AECS_DISP_REP_MEMBER_PLAN (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberPlan
{
  Dwg_AECSDbDispRepMemberProjected base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberPlan;

/* AECSDbDispRepMemberPlan100, AEC_AECSDBDISPREPMEMBERPLAN100 (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberPlan100
{
  Dwg_AECSDbDispRepMemberPlan base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberPlan100;

/* AECSDbDispRepMemberPlan50, AEC_AECSDBDISPREPMEMBERPLAN50 (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberPlan50
{
  Dwg_AECSDbDispRepMemberPlan base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberPlan50;

/* AecsDbDispRepMemberPlanDesign, AECS_DISP_REP_MEMBER_PLAN_DESIGN (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberPlanDesign
{
  Dwg_AECSDbDispRepMemberPlan base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberPlanDesign;

/* AecsDbDispRepMemberPlanDetail, AECS_DISP_REP_MEMBER_PLAN_DETAIL (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberPlanDetail
{
  Dwg_AECSDbDispRepMemberPlan base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberPlanDetail;

/* AecsDbDispRepMemberPlanSketch, AECS_DISP_REP_MEMBER_PLAN_SKETCH (AecStructureBase.tx) */
typedef struct _dwg_AECSDbDispRepMemberPlanSketch
{
  Dwg_AECSDbDispRepMemberPlan base;
  BITCODE_BS version;
} Dwg_AECSDbDispRepMemberPlanSketch;

/* AecsDbMember, AECS_MEMBER (AecStructureBase.tx) */
typedef struct _dwg_AECSDbMember
{
  Dwg_AECDbLayoutTool base;
  BITCODE_BS version;
} Dwg_AECSDbMember;

/* AecsDbMemberNodeShape, AECS_MEMBER_NODE_SHAPE (AecStructureBase.tx) */
typedef struct _dwg_AECSDbMemberNodeShape
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECSDbMemberNodeShape;

/* AecsDbMemberStyle, AECS_MEMBER_STYLE (AecStructureBase.tx) */
typedef struct _dwg_AECSDbMemberStyle
{
  Dwg_AECDbDictRecord base;
  BITCODE_BS version;
} Dwg_AECSDbMemberStyle;

/* AecsDbVarsStructureBase, AEC_VARS_STRUCTUREBASE (AecStructureBase.tx) */
typedef struct _dwg_AECSDbVarsStructureBase
{
  Dwg_AECDbVars base;
  BITCODE_BS version;
  BITCODE_BD connection_marker_size;
} Dwg_AECSDbVarsStructureBase;

/* AecsImpMember, imp class 20015 (AecStructureBase.tx) */
typedef struct _dwg_AECSImpMember
{
  Dwg_AECImpLayoutTool base;
  BITCODE_BS version;
  BITCODE_H style;
  Dwg_AECGePolyline2d path;
  BITCODE_BS justification;
  BITCODE_BS member_type;
  BITCODE_BD start_offset;
  BITCODE_BD end_offset;
  BITCODE_BD unknown_118;
  BITCODE_BD unknown_120;
  Dwg_AECImpArray trim_planes;
  BITCODE_RC is_overall_extents;
  Dwg_AECImpArray body_modifiers;
  Dwg_AECImpArray interferences;
  BITCODE_BL unknown_1f0;
} Dwg_AECSImpMember;

/* AecsImpMemberNodeShape, imp class 20016 (AecStructureBase.tx) */
typedef struct _dwg_AECSImpMemberNodeShape
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECImpArray array_58;
} Dwg_AECSImpMemberNodeShape;

/* AecsImpMemberStyle, imp class 20017 (AecStructureBase.tx) */
typedef struct _dwg_AECSImpMemberStyle
{
  Dwg_AECImpDictRecord base;
  BITCODE_BS version;
  Dwg_AECImpArray components;
  BITCODE_BL next_component_index;
} Dwg_AECSImpMemberStyle;

/* AecsMemberBodyModifier, imp class 20027 (AecStructureBase.tx) */
typedef struct _dwg_AECSMemberBodyModifier
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component_index;
  BITCODE_RC operation;
  Dwg_AEC_ImpObj body;
} Dwg_AECSMemberBodyModifier;

/* AecsMemberComponent, imp class 20022 (AecStructureBase.tx) */
typedef struct _dwg_AECSMemberComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_20_20;
  Dwg_AEC_ImpObj obj_20_28;
  BITCODE_BL bl73;
  BITCODE_BS bs74;
  BITCODE_T t1;
  BITCODE_BD bd41;
  BITCODE_BD bd42;
  BITCODE_H material;
} Dwg_AECSMemberComponent;

/* AecsMemberInterference, imp class 20028 (AecStructureBase.tx) */
typedef struct _dwg_AECSMemberInterference
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
  BITCODE_BS unknown_40;
} Dwg_AECSMemberInterference;

/* AecsMemberNodeComponent, imp class 20023 (AecStructureBase.tx) */
typedef struct _dwg_AECSMemberNodeComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H node_shape;
  BITCODE_BD scale;
  BITCODE_BD rotation;
  BITCODE_2RD offset;
  BITCODE_B is_mirror;
  Dwg_AEC_ImpObj node_id;
} Dwg_AECSMemberNodeComponent;

/* AecsMemberNodeId, imp class 20024 (AecStructureBase.tx) */
typedef struct _dwg_AECSMemberNodeId
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS is_relative_to_start;
  BITCODE_BS node_index;
} Dwg_AECSMemberNodeId;

typedef struct _dwg_AECSMemberNodeShapeDef_curves
{
  Dwg_AEC_OdGeCurve2d curve;
} Dwg_AECSMemberNodeShapeDef_curves;

/* AecsMemberNodeShapeDef, imp class 20025 (AecStructureBase.tx) */
typedef struct _dwg_AECSMemberNodeShapeDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj profile;
  BITCODE_BL num_curves;
  Dwg_AECSMemberNodeShapeDef_curves *curves;
} Dwg_AECSMemberNodeShapeDef;

/* AecsTrimPlane, imp class 20026 (AecStructureBase.tx) */
typedef struct _dwg_AECSTrimPlane
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_Plane plane;
  BITCODE_BS origin;
} Dwg_AECSTrimPlane;

/* AecScheduleTableCellFormat, imp class 1502 (AecSchedule.tx) */
typedef struct _dwg_AECScheduleTableCellFormat
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H unknown_38;
  BITCODE_H text_style;
  BITCODE_BS justification;
  BITCODE_BD text_height;
  BITCODE_BD text_gap;
  BITCODE_BD fixed_cell_width;
  BITCODE_BS orientation;
  BITCODE_BS matrix_symbol;
  BITCODE_B is_use_matrix_symbol_for_true_false;
  BITCODE_B unknown_71;
} Dwg_AECScheduleTableCellFormat;

/* AecScheduleTableCellFormatOverride, imp class 1503 (AecSchedule.tx) */
typedef struct _dwg_AECScheduleTableCellFormatOverride
{
  Dwg_AECScheduleTableCellFormat base;
  BITCODE_BS version;
  BITCODE_BS is_override_fixed_cell_width;
} Dwg_AECScheduleTableCellFormatOverride;

/* AecScheduleTableSorting, imp class 1504 (AecSchedule.tx) */
typedef struct _dwg_AECScheduleTableSorting
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H property_set_def;
  BITCODE_BL property_def_index;
  BITCODE_B use_group_header;
  BITCODE_T group_header;
  BITCODE_B use_subtotal_header;
  BITCODE_T subtotal_header;
  BITCODE_BS order;
  BITCODE_RC formula_column;
  BITCODE_B group;
  BITCODE_B display_subtotals_for_group;
  BITCODE_BS unknown_64;
  BITCODE_B unknown_66;
  BITCODE_BD unknown_68;
  BITCODE_BS unknown_70;
  Dwg_AEC_ImpObj unknown_72;
  BITCODE_B unknown_73;
} Dwg_AECScheduleTableSorting;

/* AecScheduleTableStyleHeaderNode (AecSchedule.tx) */
typedef struct _dwg_AECScheduleTableStyleHeaderNode
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj header_format_override;
} Dwg_AECScheduleTableStyleHeaderNode;

typedef struct _dwg_AECScheduleTableStyleColumn_example_value_items
{
  BITCODE_BS example_value_item_type;
  BITCODE_BL example_value_item_bl;
  BITCODE_BD example_value_item_bd;
  BITCODE_T example_value_item_t;
  BITCODE_B example_value_item_b;
} Dwg_AECScheduleTableStyleColumn_example_value_items;

/* AecScheduleTableStyleColumn, imp class 1505 (AecSchedule.tx) */
typedef struct _dwg_AECScheduleTableStyleColumn
{
  Dwg_AECScheduleTableStyleHeaderNode base;
  BITCODE_BS version;
  BITCODE_H schedule_data_format;
  BITCODE_H property_set_def;
  BITCODE_BL property_def_index;
  BITCODE_T header;
  BITCODE_B is_matrix;
  BITCODE_BS max_columns;
  BITCODE_B is_total;
  BITCODE_BS type;
  Dwg_AEC_ImpObj format_override;
  BITCODE_BS example_value_type;
  BITCODE_BL example_value_bl;
  BITCODE_BD example_value_bd;
  BITCODE_T example_value_t;
  BITCODE_B example_value_b;
  BITCODE_BL example_value_num_items;
  Dwg_AECScheduleTableStyleColumn_example_value_items *example_value_items;
  BITCODE_RC is_hidden;
  Dwg_AEC_ImpObj unknown_98; /* AECPropertyDefFormula */
} Dwg_AECScheduleTableStyleColumn;

/* AecScheduleTableStyleHeaderTreeNode, imp class 1508 (AecSchedule.tx) */
typedef struct _dwg_AECScheduleTableStyleHeaderTreeNode
{
  Dwg_AECScheduleTableStyleHeaderNode base;
  BITCODE_BS version;
  BITCODE_T header;
  Dwg_AECImpArray child_nodes;
} Dwg_AECScheduleTableStyleHeaderTreeNode;

/* AecScheduleTableStyleHeaderTree, imp class 1507 (AecSchedule.tx) */
typedef struct _dwg_AECScheduleTableStyleHeaderTree
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECScheduleTableStyleHeaderTreeNode schedule_table_style_header_tree_node_38;
} Dwg_AECScheduleTableStyleHeaderTree;

/* AecSectionSegment, imp class 122 (AecBase.tx) */
typedef struct _dwg_AECSectionSegment
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component_index;
  BITCODE_2RD start_vertex;
  BITCODE_2RD end_vertex;
  BITCODE_BL unknown_20_24;
  BITCODE_BL unknown_20_28;
  BITCODE_BS linework_type;
  BITCODE_BL maintained_disp_comp_ent_id;
} Dwg_AECSectionSegment;

/* AecSectionVertex, imp class 123 (AecBase.tx) */
typedef struct _dwg_AECSectionVertex
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_2RD position;
} Dwg_AECSectionVertex;

/* AecSlabCustomGeometry (AecArchBase.tx) */
typedef struct _dwg_AECSlabCustomGeometry
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component_index;
  BITCODE_BS operation;
} Dwg_AECSlabCustomGeometry;

/* AecSlabCustomGeometryBody, imp class 702 (AecArchBase.tx) */
typedef struct _dwg_AECSlabCustomGeometryBody
{
  Dwg_AECSlabCustomGeometry base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_48;
} Dwg_AECSlabCustomGeometryBody;

/* AecSlabInterference, imp class 659 (AecArchBase.tx) */
typedef struct _dwg_AECSlabInterference
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj interference_object;
  BITCODE_H interference_object_id;
  BITCODE_RC operation_type;
} Dwg_AECSlabInterference;

/* AecSlabStyleComp, imp class 658 (AecArchBase.tx) */
typedef struct _dwg_AECSlabStyleComp
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  Dwg_AEC_ImpObj position;
  BITCODE_BS index;
  BITCODE_H material;
  BITCODE_BS unused_bs;
  BITCODE_BD thickness_offset;
  BITCODE_BD thickness;
} Dwg_AECSlabStyleComp;

/* AecSlabStyleCompInstanceBasedValue (AecArchBase.tx) */
typedef struct _dwg_AECSlabStyleCompInstanceBasedValue
{
  Dwg_AECInstanceBasedValue base;
  BITCODE_BS version;
} Dwg_AECSlabStyleCompInstanceBasedValue;

/* AecSlabStyleCompPos, imp class 699 (AecArchBase.tx) */
typedef struct _dwg_AECSlabStyleCompPos
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECSlabStyleCompInstanceBasedValue slab_style_comp_instance_based_value_38;
  Dwg_AECSlabStyleCompInstanceBasedValue slab_style_comp_instance_based_value_90;
} Dwg_AECSlabStyleCompPos;

/* AecSpaceEdge, imp class 589 (AecArchBase.tx) */
typedef struct _dwg_AECSpaceEdge
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_OdGeCurve2d segment;
  BITCODE_BS flags;
  BITCODE_BD width;
  BITCODE_BD base_height;
  BITCODE_BD lower_extension;
  BITCODE_BD upper_extension;
  BITCODE_BD justification;
  BITCODE_BL index;
} Dwg_AECSpaceEdge;

/* AecSpaceJoint, imp class 591 (AecArchBase.tx) */
typedef struct _dwg_AECSpaceJoint
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_2RD location;
  Dwg_AECImpArray array_48;
} Dwg_AECSpaceJoint;

/* AecSpaceObject, imp class 592 (AecArchBase.tx) */
typedef struct _dwg_AECSpaceObject
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS bs70;
  BITCODE_BD bd40;
  BITCODE_H space;
} Dwg_AECSpaceObject;

/* AecSpaceOverrideCalculationModifier, imp class 712 (AecArchBase.tx) */
typedef struct _dwg_AECSpaceOverrideCalculationModifier
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_BL num_modifiers;
  BITCODE_H *modifiers;
} Dwg_AECSpaceOverrideCalculationModifier;

/* AecSpaceSurface, imp class 703 (AecArchBase.tx) */
typedef struct _dwg_AECSpaceSurface
{
  Dwg_AECGeSegment2d base;
  BITCODE_BS version;
  BITCODE_BD height_override;
  Dwg_AECSpaceSurfaceData surface_data;
  BITCODE_RC is_override_height;
  Dwg_AECImpArray openings;
  BITCODE_T name;
  BITCODE_BL surface_type;
  BITCODE_H style;
  BITCODE_BD thickness;
  BITCODE_BD unused_bd;
  BITCODE_H properties;
} Dwg_AECSpaceSurface;

/* AecStairBodyModifier, imp class 2503 (AecArchBase.tx) */
typedef struct _dwg_AECStairBodyModifier
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component;
  BITCODE_RC operation;
  Dwg_AEC_ImpObj obj_40;
} Dwg_AECStairBodyModifier;

/* AecStairCalculatorData, imp class 593 (AecArchBase.tx) */
typedef struct _dwg_AECStairCalculatorData
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
} Dwg_AECStairCalculatorData;

/* AecStairCalculatorLimits, imp class 594 (AecArchBase.tx) */
typedef struct _dwg_AECStairCalculatorLimits
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
} Dwg_AECStairCalculatorLimits;

/* AecStairCompDef (AecArchBase.tx) */
typedef struct _dwg_AECStairCompDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS index;
} Dwg_AECStairCompDef;

/* AecStairComponent (AecArchBase.tx) */
typedef struct _dwg_AECStairComponent
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
} Dwg_AECStairComponent;

/* AecStairCreator (AecArchBase.tx) */
typedef struct _dwg_AECStairCreator
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS unknown_impl_20;
} Dwg_AECStairCreator;

/* AecStairCreatorCustom, imp class 696 (AecArchBase.tx) */
typedef struct _dwg_AECStairCreatorCustom
{
  Dwg_AECStairCreator base;
  BITCODE_BS version;
  Dwg_AECImpArray array_impl_30;
  Dwg_AEC_ImpObj obj_impl_70;
  Dwg_AEC_ImpObj obj_impl_78;
  Dwg_AEC_ImpObj obj_impl_80;
  Dwg_AEC_ImpObj obj_impl_88;
  Dwg_AEC_ImpObj obj_impl_90;
  BITCODE_B unknown_impl_98;
  BITCODE_B unknown_impl_99;
  BITCODE_B unknown_impl_9a;
} Dwg_AECStairCreatorCustom;

typedef struct _dwg_AECStairCreatorMultiLanding_vertices
{
  BITCODE_2RD vertex;
  BITCODE_BS vertex_type;
} Dwg_AECStairCreatorMultiLanding_vertices;

/* AecStairCreatorMultiLanding, imp class 598 (AecArchBase.tx) */
typedef struct _dwg_AECStairCreatorMultiLanding
{
  Dwg_AECStairCreator base;
  BITCODE_BS version;
  BITCODE_BL num_vertices;
  Dwg_AECStairCreatorMultiLanding_vertices *vertices;
  BITCODE_BD base_width;
} Dwg_AECStairCreatorMultiLanding;

/* AecStairCreatorSpiral, imp class 599 (AecArchBase.tx) */
typedef struct _dwg_AECStairCreatorSpiral
{
  Dwg_AECStairCreator base;
  BITCODE_BS version;
  BITCODE_2RD unknown_impl_30;
  BITCODE_2RD unknown_impl_40;
  BITCODE_BD unknown_impl_28;
  BITCODE_BD unknown_impl_50;
  BITCODE_B unknown_impl_58;
  BITCODE_BS unknown_impl_5c;
  BITCODE_BD unknown_impl_60;
  BITCODE_BD unknown_impl_68;
} Dwg_AECStairCreatorSpiral;

/* AecStairCreatorUShaped, imp class 600 (AecArchBase.tx) */
typedef struct _dwg_AECStairCreatorUShaped
{
  Dwg_AECStairCreator base;
  BITCODE_BS version;
  BITCODE_2RD start_point;
  BITCODE_2RD end_point;
  BITCODE_BL num_turn_types;
  BITCODE_BS *turn_types;
  BITCODE_BD base_width;
  BITCODE_BD unknown_impl_68;
  BITCODE_BS is_clockwise;
  BITCODE_BS alignment;
  BITCODE_BD alignment_offset;
} Dwg_AECStairCreatorUShaped;

/* AecStairCustomComponent, imp class 705 (AecArchBase.tx) */
typedef struct _dwg_AECStairCustomComponent
{
  Dwg_AECStairComponent base;
  BITCODE_BS version;
} Dwg_AECStairCustomComponent;

/* AecStairCustomTreadDef, imp class 698 (AecArchBase.tx) */
typedef struct _dwg_AECStairCustomTreadDef
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_38;
  BITCODE_BS is_landing;
  BITCODE_BD baseline_offset;
  BITCODE_BD rotation_angle;
  BITCODE_BD left_offset;
  BITCODE_BD right_offset;
} Dwg_AECStairCustomTreadDef;

/* AecStairFlight, imp class 635 (AecArchBase.tx) */
typedef struct _dwg_AECStairFlight
{
  Dwg_AECStairComponent base;
  BITCODE_BS version;
} Dwg_AECStairFlight;

/* AecStairFlightSpan, imp class 689 (AecArchBase.tx) */
typedef struct _dwg_AECStairFlightSpan
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD length;
  BITCODE_BS start_component;
  BITCODE_BS end_component;
  BITCODE_BL num_vec_20_30;
  BITCODE_BS *vec_20_30;
  BITCODE_BS flags;
  BITCODE_BS max_riser_count;
  BITCODE_BS min_riser_count;
  BITCODE_BS unknown_20_4e;
  BITCODE_BD landing_extension;
  BITCODE_BD tread;
  BITCODE_BS riser_count;
  BITCODE_BD start_extension;
} Dwg_AECStairFlightSpan;

/* AecStairInterference, imp class 2502 (AecArchBase.tx) */
typedef struct _dwg_AECStairInterference
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_impl_20;
  BITCODE_BS unknown_impl_b8;
} Dwg_AECStairInterference;

/* AecStairStringerCompDef, imp class 596 (AecArchBase.tx) */
typedef struct _dwg_AECStairStringerCompDef
{
  Dwg_AECStairCompDef base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_BL alignment_type;
  BITCODE_BD offset;
  BITCODE_BD width;
  BITCODE_BL stringer_type;
  BITCODE_BD flight_total;
  BITCODE_BD flight_waist;
  BITCODE_BD landing_total;
  BITCODE_BD landing_waist;
  BITCODE_H material;
  BITCODE_BS cleanup_type;
} Dwg_AECStairStringerCompDef;

/* AecStairTurn, imp class 636 (AecArchBase.tx) */
typedef struct _dwg_AECStairTurn
{
  Dwg_AECStairComponent base;
  BITCODE_BS version;
} Dwg_AECStairTurn;

/* AecStdSizeOpening, imp class 642 (AecArchBase.tx) */
typedef struct _dwg_AECStdSizeOpening
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD width;
  BITCODE_BD height;
  BITCODE_BD rise;
  BITCODE_BD leaf;
} Dwg_AECStdSizeOpening;

/* AEC_OdGeCurve3d (AecBase.tx) */
typedef struct _dwg_AEC_OdGeCurve3d
{
  BITCODE_RCd type;
  BITCODE_3BD unknown_10;
  BITCODE_3BD unknown_28;
  BITCODE_3BD unknown_40;
  BITCODE_BD unknown_58;
  BITCODE_BD unknown_60;
  BITCODE_BD unknown_68;
} Dwg_AEC_OdGeCurve3d;

/* AecStorageArc, imp class 116 (AecBase.tx) */
typedef struct _dwg_AECStorageArc
{
  Dwg_AECGraphicsStorage base;
  BITCODE_BS version;
  Dwg_AEC_OdGeCurve3d _od_ge_curve3d_20;
} Dwg_AECStorageArc;

/* AecStorageFace, imp class 117 (AecBase.tx) */
typedef struct _dwg_AECStorageFace
{
  Dwg_AECGraphicsStorage base;
  BITCODE_BS version;
  BITCODE_BL num_vertices;
  BITCODE_3BD *vertices;
  BITCODE_BL unknown_48;
} Dwg_AECStorageFace;

/* AecStorageHatch, imp class 174 (AecBase.tx) */
typedef struct _dwg_AECStorageHatch
{
  Dwg_AECGraphicsStorage base;
  BITCODE_BS version;
  BITCODE_BL num_vec_20_80;
  BITCODE_3BD *vec_20_80;
  BITCODE_BL num_vec_20_98;
  BITCODE_3BD *vec_20_98;
  BITCODE_BS unknown_20_b0;
} Dwg_AECStorageHatch;

/* AecStoragePline, imp class 118 (AecBase.tx) */
typedef struct _dwg_AECStoragePline
{
  Dwg_AECGraphicsStorage base;
  BITCODE_BS version;
  BITCODE_BL num_vec_20;
  BITCODE_3BD *vec_20;
} Dwg_AECStoragePline;

/* AecStoragePoint (AecBase.tx) */
typedef struct _dwg_AECStoragePoint
{
  Dwg_AECGraphicsStorage base;
  BITCODE_BS version;
  BITCODE_3BD unknown_40;
} Dwg_AECStoragePoint;

typedef struct _dwg_AECStorageShell_vertices
{
  BITCODE_3BD unknown_20_80;
} Dwg_AECStorageShell_vertices;

typedef struct _dwg_AECStorageShell_unknown_20_98s
{
  BITCODE_BL unknown_20_98;
} Dwg_AECStorageShell_unknown_20_98s;

/* AecStorageShell, imp class 119 (AecBase.tx) */
typedef struct _dwg_AECStorageShell
{
  Dwg_AECGraphicsStorage base;
  BITCODE_BS version;
  BITCODE_BL num_vertices;
  BITCODE_BL num_unknown_20_98;
  Dwg_AECStorageShell_vertices *vertices;
  Dwg_AECStorageShell_unknown_20_98s *unknown_20_98s;
  BITCODE_BL edge_flags;
} Dwg_AECStorageShell;

/* AECSubObj (AecBase.tx) */
typedef struct _dwg_AECSubObj
{
  BITCODE_B unused;
} Dwg_AECSubObj;

/* AecUnitVar (AecBase.tx) */
typedef struct _dwg_AECUnitVar
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD value;
  Dwg_AECUnitType unit_type;
  BITCODE_BS unknown_b0;
} Dwg_AECUnitVar;

/* AecViewRelatedOverride, imp class 5005 (AecArchDACHBase.tx) */
typedef struct _dwg_AECViewRelatedOverride
{
  Dwg_AECOverride base;
  BITCODE_BS version;
  BITCODE_H dimgroup_override;
  BITCODE_H disp_rep;
} Dwg_AECViewRelatedOverride;

/* AecWallStyleOverride (AecArchBase.tx) */
typedef struct _dwg_AECWallStyleOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
} Dwg_AECWallStyleOverride;

/* AecWallCleanupRadiusOverride, imp class 657 (AecArchBase.tx) */
typedef struct _dwg_AECWallCleanupRadiusOverride
{
  Dwg_AECWallStyleOverride base;
  BITCODE_BS version;
  BITCODE_BS bs72;
  BITCODE_BD radius;
} Dwg_AECWallCleanupRadiusOverride;

/* AecImpWallCompOverride, imp class 716 (AecArchBase.tx) */
typedef struct _dwg_AECWallCompOverride
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component_index;
  BITCODE_BS applied_to_faces;
  BITCODE_BS unknown_40;
  BITCODE_B unknown_42;
  BITCODE_B unknown_43;
  BITCODE_BL unknown_44;
  BITCODE_BL unknown_48;
  BITCODE_2RD unknown_50;
  BITCODE_BD ref_angle;
  BITCODE_B is_edit_at_start;
  BITCODE_B is_edit_at_end;
  BITCODE_B unknown_6a;
  BITCODE_B unknown_6b;
  BITCODE_BL unknown_6c;
  BITCODE_2RD ref_point;
  Dwg_AEC_ImpObj obj_80;
  Dwg_AEC_ImpObj obj_88;
  Dwg_AEC_ImpObj obj_90;
  Dwg_AEC_ImpObj obj_98;
  Dwg_AEC_ImpObj obj_a0;
  BITCODE_B unknown_a8;
  BITCODE_B unknown_a9;
} Dwg_AECWallCompOverride;

/* AecWallCustomGeometry (AecArchBase.tx) */
typedef struct _dwg_AECWallCustomGeometry
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component_index;
  BITCODE_BS bs71;
} Dwg_AECWallCustomGeometry;

/* AecWallCustomGeometryBody, imp class 644 (AecArchBase.tx) */
typedef struct _dwg_AECWallCustomGeometryBody
{
  Dwg_AECWallCustomGeometry base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj obj_40;
} Dwg_AECWallCustomGeometryBody;

/* AecWallCustomGeometrySweep, imp class 645 (AecArchBase.tx) */
typedef struct _dwg_AECWallCustomGeometrySweep
{
  Dwg_AECWallCustomGeometry base;
  BITCODE_BS version;
  BITCODE_H profile;
  BITCODE_BS use_profile_dimensions;
  BITCODE_BD start_miter;
  BITCODE_BD end_miter;
  BITCODE_BD offset_within;
  BITCODE_BD offset_vertical;
} Dwg_AECWallCustomGeometrySweep;

/* AecWallCutLine, imp class 646 (AecArchBase.tx) */
typedef struct _dwg_AECWallCutLine
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS side;
  Dwg_AECImpArray array_40;
} Dwg_AECWallCutLine;

/* AecWallCutLineAnchor, imp class 647 (AecArchBase.tx) */
typedef struct _dwg_AECWallCutLineAnchor
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD horizontal_offset;
  BITCODE_BD vertical_offset;
  BITCODE_BS horizontal_relation;
  BITCODE_BS vertical_relation;
} Dwg_AECWallCutLineAnchor;

/* AecWallElev, imp class 648 (AecArchBase.tx) */
typedef struct _dwg_AECWallElev
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BD elevation_offset;
  BITCODE_BS measure_from;
} Dwg_AECWallElev;

/* AecWallInterference, imp class 650 (AecArchBase.tx) */
typedef struct _dwg_AECWallInterference
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AEC_ImpObj interference_object;
  BITCODE_H interference_object_id;
  BITCODE_BS shrinkwrap_effect;
} Dwg_AECWallInterference;

/* AecWallMergeInfo, imp class 649 (AecArchBase.tx) */
typedef struct _dwg_AECWallMergeInfo
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_H merger_object;
} Dwg_AECWallMergeInfo;

/* AecWallModifier, imp class 651 (AecArchBase.tx) */
typedef struct _dwg_AECWallModifier
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_BS component_index;
  BITCODE_H h341;
  BITCODE_BD bd40;
  BITCODE_BD bd41;
  BITCODE_BS bs70;
  BITCODE_BS bs71;
  Dwg_AEC_ImpObj obj_20_50;
  Dwg_AEC_ImpObj obj_20_58;
  Dwg_AEC_ImpObj obj_20_60;
} Dwg_AECWallModifier;

/* AecWallStyleComp, imp class 652 (AecArchBase.tx) */
typedef struct _dwg_AECWallStyleComp
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  BITCODE_T name;
  BITCODE_BS priority;
  Dwg_AEC_ImpObj position;
  BITCODE_BS index;
  BITCODE_H material;
  BITCODE_BS function;
  BITCODE_RC dimension_flags;
} Dwg_AECWallStyleComp;

/* AecWallStyleCompPos, imp class 653 (AecArchBase.tx) */
typedef struct _dwg_AECWallStyleCompPos
{
  Dwg_AECImpObj base;
  BITCODE_BS version;
  Dwg_AECWallElev wall_elev_38;
  Dwg_AECWallElev wall_elev_80;
  Dwg_AECInstanceBasedValue instance_based_value_c8;
  Dwg_AECInstanceBasedValue instance_based_value_118;
} Dwg_AECWallStyleCompPos;

/* AecWallStyleEndcapOverride, imp class 655 (AecArchBase.tx) */
typedef struct _dwg_AECWallStyleEndcapOverride
{
  Dwg_AECWallStyleOverride base;
  BITCODE_BS version;
  BITCODE_BS bs72;
  BITCODE_H endcap_style;
} Dwg_AECWallStyleEndcapOverride;

/* AecWallStylePriorityOverride, imp class 656 (AecArchBase.tx) */
typedef struct _dwg_AECWallStylePriorityOverride
{
  Dwg_AECWallStyleOverride base;
  BITCODE_BS version;
  BITCODE_BS component_id;
  BITCODE_T component_name;
  BITCODE_BS position;
  BITCODE_BS priority;
} Dwg_AECWallStylePriorityOverride;

/* AecWindowMuntinsBlock, imp class 504 (AecArchBase.tx) */
typedef struct _dwg_AECWindowMuntinsBlock
{
  Dwg_AECDispCompEnt base;
  BITCODE_BS version;
  BITCODE_T t2;
  BITCODE_BD bd40;
  BITCODE_BD bd41;
  BITCODE_BD bd42;
  BITCODE_B b70;
  BITCODE_B b71;
  BITCODE_BS bs280;
  BITCODE_RCd rc281;
  BITCODE_RCd rc282;
  BITCODE_RCd rc283;
  BITCODE_RCd rc284;
  BITCODE_RCd rc285;
  BITCODE_RCd rc286;
  BITCODE_RCd rc287;
  BITCODE_BD unknown_108;
  BITCODE_BD unknown_110;
} Dwg_AECWindowMuntinsBlock;

/* AecZoneInterferenceData (AecArchBase.tx) */
typedef struct _dwg_AECZoneInterferenceData
{
  Dwg_AECInterferenceEntityProfileData base;
  BITCODE_BS version;
  BITCODE_BS unknown_120;
} Dwg_AECZoneInterferenceData;

/* AecCivilBase, AEC_CVSECTIONVIEW (AecCivilBase.tx) */
typedef struct _dwg_AecCvViewSection
{
  Dwg_AECDbDispRep base;
  BITCODE_BS version;
} Dwg_AecCvViewSection;

/* AecCivilBase */
typedef struct _dwg_entity_AECC_CONTOUR
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbContour aec;
} Dwg_Entity_AECC_CONTOUR;

/* AecCivilBase */
typedef struct _dwg_object_AECC_CONTOURVIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewContour aec;
} Dwg_Object_AECC_CONTOURVIEW;

/* AecCivilBase */
typedef struct _dwg_object_AECC_CONTOUR_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbContourStyle aec;
} Dwg_Object_AECC_CONTOUR_STYLE;

/* AecCivilBase */
typedef struct _dwg_object_AECC_GRADEVIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCViewGrade aec;
} Dwg_Object_AECC_GRADEVIEW;

/* AecCivilBase */
typedef struct _dwg_entity_AECC_POINT
{
  struct _dwg_object_entity *parent;
  Dwg_AECCDbPoint aec;
} Dwg_Entity_AECC_POINT;

/* AecCivilBase */
typedef struct _dwg_object_AECC_POINTVIEW
{
  struct _dwg_object_object *parent;
  Dwg_AECCDbViewPoint aec;
} Dwg_Object_AECC_POINTVIEW;

/* AecDbDispRepDimGroup */
typedef struct _dwg_object_AECMX_DB_DISP_REP_DIM_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDimGroup aec;
} Dwg_Object_AECMX_DB_DISP_REP_DIM_GROUP;

/* AecsDbDispPropsMember */
typedef struct _dwg_object_AECS_DISP_PROPS_MEMBER
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispPropsMember aec;
} Dwg_Object_AECS_DISP_PROPS_MEMBER;

/* AecsDbDispPropsMemberLogical */
typedef struct _dwg_object_AECS_DISP_PROPS_MEMBER_LOGICAL
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispPropsMemberLogical aec;
} Dwg_Object_AECS_DISP_PROPS_MEMBER_LOGICAL;

/* AecsDbDispPropsMemberPlan */
typedef struct _dwg_object_AECS_DISP_PROPS_MEMBER_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispPropsMemberPlan aec;
} Dwg_Object_AECS_DISP_PROPS_MEMBER_PLAN;

/* AecsDbDispPropsMemberPlanSketch */
typedef struct _dwg_object_AECS_DISP_PROPS_MEMBER_PLAN_SKETCH
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispPropsMemberPlanSketch aec;
} Dwg_Object_AECS_DISP_PROPS_MEMBER_PLAN_SKETCH;

/* AecsDbDispPropsMemberProjected */
typedef struct _dwg_object_AECS_DISP_PROPS_MEMBER_PROJECTED
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispPropsMemberProjected aec;
} Dwg_Object_AECS_DISP_PROPS_MEMBER_PROJECTED;

/* AecsDbDispRepMember */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMember aec;
} Dwg_Object_AECS_DISP_REP_MEMBER;

/* AecsDbDispRepMemberElevationDesign */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_ELEVATION_DESIGN
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberElevationDesign aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_ELEVATION_DESIGN;

/* AecsDbDispRepMemberElevationDetail */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_ELEVATION_DETAIL
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberElevationDetail aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_ELEVATION_DETAIL;

/* AecsDbDispRepMemberLogical */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_LOGICAL
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberLogical aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_LOGICAL;

/* AecsDbDispRepMemberModel */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberModel aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_MODEL;

/* AecsDbDispRepMemberModelDesign */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_MODEL_DESIGN
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberModelDesign aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_MODEL_DESIGN;

/* AecsDbDispRepMemberModelDetail */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_MODEL_DETAIL
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberModelDetail aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_MODEL_DETAIL;

/* AecsDbDispRepMemberPlan */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberPlan aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_PLAN;

/* AecsDbDispRepMemberPlanDesign */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_PLAN_DESIGN
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberPlanDesign aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_PLAN_DESIGN;

/* AecsDbDispRepMemberPlanDetail */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_PLAN_DETAIL
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberPlanDetail aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_PLAN_DETAIL;

/* AecsDbDispRepMemberPlanSketch */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_PLAN_SKETCH
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberPlanSketch aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_PLAN_SKETCH;

/* AecsDbDispRepMemberProjected */
typedef struct _dwg_object_AECS_DISP_REP_MEMBER_PROJECTED
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberProjected aec;
} Dwg_Object_AECS_DISP_REP_MEMBER_PROJECTED;

/* AecsDbMember */
typedef struct _dwg_entity_AECS_MEMBER
{
  struct _dwg_object_entity *parent;
  Dwg_AECSDbMember aec;
} Dwg_Entity_AECS_MEMBER;

/* AecsDbMemberNodeShape */
typedef struct _dwg_object_AECS_MEMBER_NODE_SHAPE
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbMemberNodeShape aec;
} Dwg_Object_AECS_MEMBER_NODE_SHAPE;

/* AecsDbMemberStyle */
typedef struct _dwg_object_AECS_MEMBER_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbMemberStyle aec;
} Dwg_Object_AECS_MEMBER_STYLE;

/* AecDb2dSectionStyle */
typedef struct _dwg_object_AEC_2DSECTION_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDb2dSectionStyle aec;
} Dwg_Object_AEC_2DSECTION_STYLE;

/* AecDb2dSection */
typedef struct _dwg_entity_AEC_2D_SECTION
{
  struct _dwg_object_entity *parent;
  Dwg_AECDb2dSection aec;
} Dwg_Entity_AEC_2D_SECTION;

/* AecDbAreaGroupDef */
typedef struct _dwg_object_AEC_AECDBAREAGROUPDEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAreaGroupDef aec;
} Dwg_Object_AEC_AECDBAREAGROUPDEF;

/* AecDbAreaGroupStyle */
typedef struct _dwg_object_AEC_AECDBAREAGROUPSTYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAreaGroupStyle aec;
} Dwg_Object_AEC_AECDBAREAGROUPSTYLE;

/* AecDbAreaModifier */
typedef struct _dwg_object_AEC_AECDBAREAMODIFIER
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAreaModifier aec;
} Dwg_Object_AEC_AECDBAREAMODIFIER;

/* AecDbAreaProposalNames */
typedef struct _dwg_object_AEC_AECDBAREAPROPOSALNAMES
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAreaProposalNames aec;
} Dwg_Object_AEC_AECDBAREAPROPOSALNAMES;

/* AecDbAreaStyle */
typedef struct _dwg_object_AEC_AECDBAREASTYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAreaStyle aec;
} Dwg_Object_AEC_AECDBAREASTYLE;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPAREA100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepArea100 aec;
} Dwg_Object_AEC_AECDBDISPREPAREA100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPAREA50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepArea50 aec;
} Dwg_Object_AEC_AECDBDISPREPAREA50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPAREAGROUP100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAreaGroup100 aec;
} Dwg_Object_AEC_AECDBDISPREPAREAGROUP100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPAREAGROUP50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAreaGroup50 aec;
} Dwg_Object_AEC_AECDBDISPREPAREAGROUP50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPBDGELEVLINEPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgElevLinePlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPBDGELEVLINEPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPBDGELEVLINEPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgElevLinePlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPBDGELEVLINEPLAN50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPBDGSECTIONLINEPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgSectionLinePlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPBDGSECTIONLINEPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPBDGSECTIONLINEPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgSectionLinePlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPBDGSECTIONLINEPLAN50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCEILINGGRIDPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCeilingGridPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPCEILINGGRIDPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCEILINGGRIDPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCeilingGridPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPCEILINGGRIDPLAN50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCOLUMNGRIDPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepColumnGridPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPCOLUMNGRIDPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCOLUMNGRIDPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepColumnGridPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPCOLUMNGRIDPLAN50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallLayoutPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallLayoutPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50;

/* AecDbDispRepCurtainWallLayoutXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallLayoutXSection aec;
} Dwg_Object_AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCURTAINWALLUNITPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallUnitPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPCURTAINWALLUNITPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPCURTAINWALLUNITPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallUnitPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPCURTAINWALLUNITPLAN50;

/* AecDbDispRepCurtainWallUnitXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPCURTAINWALLUNITXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallUnitXSection aec;
} Dwg_Object_AEC_AECDBDISPREPCURTAINWALLUNITXSECTION;

/* AecDbDispRepDoorXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPDOORXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorXSection aec;
} Dwg_Object_AEC_AECDBDISPREPDOORXSECTION;

/* AecDbDispRepMassElemXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPMASSELEMXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElemXSection aec;
} Dwg_Object_AEC_AECDBDISPREPMASSELEMXSECTION;

/* AecDbDispRepMemberXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPMEMBERXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMemberXSection aec;
} Dwg_Object_AEC_AECDBDISPREPMEMBERXSECTION;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPMVBLOCKREFPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMvBlockRefPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPMVBLOCKREFPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPMVBLOCKREFPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMvBlockRefPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPMVBLOCKREFPLAN50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPROOFPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPROOFPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPROOFPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPROOFPLAN50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPROOFSLABPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofSlabPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPROOFSLABPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPROOFSLABPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofSlabPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPROOFSLABPLAN50;

/* AecDbDispRepRoofSlabXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPROOFSLABXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofSlabXSection aec;
} Dwg_Object_AEC_AECDBDISPREPROOFSLABXSECTION;

/* AecDbDispRepRoofXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPROOFXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofXSection aec;
} Dwg_Object_AEC_AECDBDISPREPROOFXSECTION;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPSLABPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSlabPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPSLABPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPSLABPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSlabPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPSLABPLAN50;

/* AecDbDispRepSlabXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPSLABXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSlabXSection aec;
} Dwg_Object_AEC_AECDBDISPREPSLABXSECTION;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPSPACEBOUNDARYPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundaryPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPSPACEBOUNDARYPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPSPACEBOUNDARYPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundaryPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPSPACEBOUNDARYPLAN50;

/* AecDbDispRepSpaceBoundaryXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPSPACEBOUNDARYXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundaryXSection aec;
} Dwg_Object_AEC_AECDBDISPREPSPACEBOUNDARYXSECTION;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPSPACEPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpacePlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPSPACEPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPSPACEPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpacePlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPSPACEPLAN50;

/* AecDbDispRepSpaceXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPSPACEXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceXSection aec;
} Dwg_Object_AEC_AECDBDISPREPSPACEXSECTION;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPWALLPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPWALLPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPWALLPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPWALLPLAN50;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowAssemblyPlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowAssemblyPlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50;

/* AecDbDispRepWindowAssemblyXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowAssemblyXSection aec;
} Dwg_Object_AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION;

/* AecDbDispRepWindowXSection */
typedef struct _dwg_object_AEC_AECDBDISPREPWINDOWXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowXSection aec;
} Dwg_Object_AEC_AECDBDISPREPWINDOWXSECTION;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPZONE100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepZonePlan100 aec;
} Dwg_Object_AEC_AECDBDISPREPZONE100;

/* None */
typedef struct _dwg_object_AEC_AECDBDISPREPZONE50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepZonePlan50 aec;
} Dwg_Object_AEC_AECDBDISPREPZONE50;

/* AecDbZoneDef */
typedef struct _dwg_object_AEC_AECDBZONEDEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbZoneDef aec;
} Dwg_Object_AEC_AECDBZONEDEF;

/* AecDbZoneStyle */
typedef struct _dwg_object_AEC_AECDBZONESTYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbZoneStyle aec;
} Dwg_Object_AEC_AECDBZONESTYLE;

/* None */
typedef struct _dwg_object_AEC_AECSDBDISPREPMEMBERPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberPlan100 aec;
} Dwg_Object_AEC_AECSDBDISPREPMEMBERPLAN100;

/* None */
typedef struct _dwg_object_AEC_AECSDBDISPREPMEMBERPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbDispRepMemberPlan50 aec;
} Dwg_Object_AEC_AECSDBDISPREPMEMBERPLAN50;

/* AecDbAnchor */
typedef struct _dwg_object_AEC_ANCHOR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchor aec;
} Dwg_Object_AEC_ANCHOR;

/* AecDbAnchorToRefFreeTrans */
typedef struct _dwg_object_AEC_ANCHORTOREFFREETRANS
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorToRefFreeTrans aec;
} Dwg_Object_AEC_ANCHORTOREFFREETRANS;

/* AecDbAnchorToRefFreeTransOpening */
typedef struct _dwg_object_AEC_ANCHORTOREFFREETRANSOPENING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorToRefFreeTransOpening aec;
} Dwg_Object_AEC_ANCHORTOREFFREETRANSOPENING;

/* AecDbAnchorBubToColumnGrid */
typedef struct _dwg_object_AEC_ANCHOR_BUB_TO_COLGRID
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorBubToColumnGrid aec;
} Dwg_Object_AEC_ANCHOR_BUB_TO_COLGRID;

/* AecDbAnchorEntToCurve */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_CURVE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToCurve aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_CURVE;

/* AecDbAnchorEntToEnt */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToEnt aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_ENT;

/* AecDbAnchorEntToGridAssembly */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToGridAssembly aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY;

/* AecDbAnchorEntToLayoutCell */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_LAYOUT_CELL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToLayoutCell aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_LAYOUT_CELL;

/* AecDbAnchorEntToLayoutNode */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_LAYOUT_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToLayoutNode aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_LAYOUT_NODE;

/* AecDbAnchorEntToLayoutVolume */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToLayoutVolume aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME;

/* AecDbAnchorToSpaceBoundary */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_SPACEBOUNDARY
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorToSpaceBoundary aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_SPACEBOUNDARY;

/* AecDbAnchorEntToStairLanding */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_STAIR_LANDING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToStairLanding aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_STAIR_LANDING;

/* AecDbAnchorEntToWall */
typedef struct _dwg_object_AEC_ANCHOR_ENT_TO_WALL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorEntToWall aec;
} Dwg_Object_AEC_ANCHOR_ENT_TO_WALL;

/* AecDbAnchorExtendedTagToEnt */
typedef struct _dwg_object_AEC_ANCHOR_EXTENDED_TAG_TO_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorExtendedTagToEnt aec;
} Dwg_Object_AEC_ANCHOR_EXTENDED_TAG_TO_ENT;

/* AecDbAnchorFreeRailingToStair */
typedef struct _dwg_object_AEC_ANCHOR_FREE_RAILING_TO_STAIR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorFreeRailingToStair aec;
} Dwg_Object_AEC_ANCHOR_FREE_RAILING_TO_STAIR;

/* AecDbAnchorLeadEntToNode */
typedef struct _dwg_object_AEC_ANCHOR_LEAD_ENT_TO_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorLeadEntToNode aec;
} Dwg_Object_AEC_ANCHOR_LEAD_ENT_TO_NODE;

/* AecDbAnchorMVBToUCS */
typedef struct _dwg_object_AEC_ANCHOR_MVB_TO_UCS
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorMVBToUCS aec;
} Dwg_Object_AEC_ANCHOR_MVB_TO_UCS;

/* AecDbAnchorOpeningBaseToWall */
typedef struct _dwg_object_AEC_ANCHOR_OPENINGBASE_TO_WALL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorOpeningBaseToWall aec;
} Dwg_Object_AEC_ANCHOR_OPENINGBASE_TO_WALL;

/* AecDbAnchorPointToEnt */
typedef struct _dwg_object_AEC_ANCHOR_POINT_TO_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorPointToEnt aec;
} Dwg_Object_AEC_ANCHOR_POINT_TO_ENT;

/* AecDbAnchorRailing */
typedef struct _dwg_object_AEC_ANCHOR_RAILING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorRailing aec;
} Dwg_Object_AEC_ANCHOR_RAILING;

/* AecDbAnchorRailingToStair */
typedef struct _dwg_object_AEC_ANCHOR_RAILING_TO_STAIR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorRailingToStair aec;
} Dwg_Object_AEC_ANCHOR_RAILING_TO_STAIR;

/* AecDbAnchorTagToEnt */
typedef struct _dwg_object_AEC_ANCHOR_TAG_TO_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorTagToEnt aec;
} Dwg_Object_AEC_ANCHOR_TAG_TO_ENT;

/* AecDbAnchorToNRef */
typedef struct _dwg_object_AEC_ANCHOR_TO_N_REF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorToNRef aec;
} Dwg_Object_AEC_ANCHOR_TO_N_REF;

/* AecDbAnchorToRef */
typedef struct _dwg_object_AEC_ANCHOR_TO_REF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorToRef aec;
} Dwg_Object_AEC_ANCHOR_TO_REF;

/* AecDbAnchorWinAssemblyToWall */
typedef struct _dwg_object_AEC_ANCHOR_WINASSEMBLY_TO_WALL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbAnchorWinAssemblyToWall aec;
} Dwg_Object_AEC_ANCHOR_WINASSEMBLY_TO_WALL;

/* AecDbArea */
typedef struct _dwg_entity_AEC_AREA
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbArea aec;
} Dwg_Entity_AEC_AREA;

/* AecDbAreaGroup */
typedef struct _dwg_entity_AEC_AREAGROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbAreaGroup aec;
} Dwg_Entity_AEC_AREAGROUP;

/* AecDbBdgElevLine */
typedef struct _dwg_entity_AEC_BDG_ELEVLINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbBdgElevLine aec;
} Dwg_Entity_AEC_BDG_ELEVLINE;

/* AecDbBdgSection */
typedef struct _dwg_entity_AEC_BDG_SECTION
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbBdgSection aec;
} Dwg_Entity_AEC_BDG_SECTION;

/* AecDbBdgSectionLine */
typedef struct _dwg_entity_AEC_BDG_SECTIONLINE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbBdgSectionLine aec;
} Dwg_Entity_AEC_BDG_SECTIONLINE;

/* AecDbBlockRef */
typedef struct _dwg_entity_AEC_BLOCK_REF
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbBlockRef aec;
} Dwg_Entity_AEC_BLOCK_REF;

/* AecDbBlockRefPath */
typedef struct _dwg_object_AEC_BLOCK_REF_PATH
{
  struct _dwg_object_object *parent;
  Dwg_AECDbBlockRefPath aec;
} Dwg_Object_AEC_BLOCK_REF_PATH;

/* AecDbBlockRefPathDictRec */
typedef struct _dwg_object_AEC_BLOCK_REF_PATH_DICT_REC
{
  struct _dwg_object_object *parent;
  Dwg_AECDbBlockRefPathDictRec aec;
} Dwg_Object_AEC_BLOCK_REF_PATH_DICT_REC;

/* AecDbCamera */
typedef struct _dwg_entity_AEC_CAMERA
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbCamera aec;
} Dwg_Entity_AEC_CAMERA;

/* AecDbCeilingGrid */
typedef struct _dwg_entity_AEC_CEILING_GRID
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbCeilingGrid aec;
} Dwg_Entity_AEC_CEILING_GRID;

/* AecDbCellLayoutTool */
typedef struct _dwg_entity_AEC_CELL_LAYOUT_TOOL
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbCellLayoutTool aec;
} Dwg_Entity_AEC_CELL_LAYOUT_TOOL;

/* AecDbClassificationDef */
typedef struct _dwg_object_AEC_CLASSIFICATION_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbClassificationDef aec;
} Dwg_Object_AEC_CLASSIFICATION_DEF;

/* AecDbClassificationSystemDef */
typedef struct _dwg_object_AEC_CLASSIFICATION_SYSTEM_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbClassificationSystemDef aec;
} Dwg_Object_AEC_CLASSIFICATION_SYSTEM_DEF;

/* AecDbCleanupGroupDef */
typedef struct _dwg_object_AEC_CLEANUP_GROUP_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbCleanupGroupDef aec;
} Dwg_Object_AEC_CLEANUP_GROUP_DEF;

/* AecDbClipVol */
typedef struct _dwg_entity_AEC_CLIP_VOLUME
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbClipVol aec;
} Dwg_Entity_AEC_CLIP_VOLUME;

/* AecDbClipVolRes */
typedef struct _dwg_entity_AEC_CLIP_VOLUME_RESULT
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbClipVolRes aec;
} Dwg_Entity_AEC_CLIP_VOLUME_RESULT;

/* AecDbColumnGrid */
typedef struct _dwg_entity_AEC_COLUMN_GRID
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbColumnGrid aec;
} Dwg_Entity_AEC_COLUMN_GRID;

/* AecDbCurtainWallLayout */
typedef struct _dwg_entity_AEC_CURTAIN_WALL_LAYOUT
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbCurtainWallLayout aec;
} Dwg_Entity_AEC_CURTAIN_WALL_LAYOUT;

/* AecDbCurtainWallLayoutStyle */
typedef struct _dwg_object_AEC_CURTAIN_WALL_LAYOUT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbCurtainWallLayoutStyle aec;
} Dwg_Object_AEC_CURTAIN_WALL_LAYOUT_STYLE;

/* AecDbCurtainWallUnit */
typedef struct _dwg_entity_AEC_CURTAIN_WALL_UNIT
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbCurtainWallUnit aec;
} Dwg_Entity_AEC_CURTAIN_WALL_UNIT;

/* AecDbCurtainWallUnitStyle */
typedef struct _dwg_object_AEC_CURTAIN_WALL_UNIT_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbCurtainWallUnitStyle aec;
} Dwg_Object_AEC_CURTAIN_WALL_UNIT_STYLE;

/* AecCivilBase */
typedef struct _dwg_object_AEC_CVSECTIONVIEW
{
  struct _dwg_object_object *parent;
  Dwg_AecCvViewSection aec;
} Dwg_Object_AEC_CVSECTIONVIEW;

/* AecDbDispRepDimGroupPlan */
typedef struct _dwg_object_AEC_DB_DISP_REP_DIM_GROUP_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDimGroupPlan aec;
} Dwg_Object_AEC_DB_DISP_REP_DIM_GROUP_PLAN;

/* None */
typedef struct _dwg_object_AEC_DB_DISP_REP_DIM_GROUP_PLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDimGroupPlan100 aec;
} Dwg_Object_AEC_DB_DISP_REP_DIM_GROUP_PLAN100;

/* None */
typedef struct _dwg_object_AEC_DB_DISP_REP_DIM_GROUP_PLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDimGroupPlan50 aec;
} Dwg_Object_AEC_DB_DISP_REP_DIM_GROUP_PLAN50;

/* AecDbDcContent */
typedef struct _dwg_object_AEC_DC_CONTENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDcContent aec;
} Dwg_Object_AEC_DC_CONTENT;

/* AecDbDictRecord */
typedef struct _dwg_object_AEC_DICT_RECORD
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDictRecord aec;
} Dwg_Object_AEC_DICT_RECORD;

/* AecDbDimensionGroup */
typedef struct _dwg_entity_AEC_DIMENSION_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbDimensionGroup aec;
} Dwg_Entity_AEC_DIMENSION_GROUP;

/* AecDbDimensionGroupOverride */
typedef struct _dwg_object_AEC_DIMGROUP_OVERRIDE_CONTAINER
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDimensionGroupOverride aec;
} Dwg_Object_AEC_DIMGROUP_OVERRIDE_CONTAINER;

/* AecDbDimensionStyle */
typedef struct _dwg_object_AEC_DIM_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDimensionStyle aec;
} Dwg_Object_AEC_DIM_STYLE;

/* AecDbDisplayTheme */
typedef struct _dwg_entity_AEC_DISPLAYTHEME
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbDisplayTheme aec;
} Dwg_Entity_AEC_DISPLAYTHEME;

/* AecDbDisplayThemeStyle */
typedef struct _dwg_object_AEC_DISPLAYTHEME_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDisplayThemeStyle aec;
} Dwg_Object_AEC_DISPLAYTHEME_STYLE;

/* None */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPMASSELEMPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElemPlan100 aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPMASSELEMPLAN100;

/* None */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPMASSELEMPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElemPlan50 aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPMASSELEMPLAN50;

/* AecDbDispRepMassElemPlanCommon */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElemPlanCommon aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON;

/* None */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassGroupPlan100 aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100;

/* None */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassGroupPlan50 aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50;

/* None */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPOPENINGPLAN100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningPlan100 aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPOPENINGPLAN100;

/* None */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPOPENINGPLAN50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningPlan50 aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPOPENINGPLAN50;

/* AecDbDispRepOpeningPlanCommon */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningPlanCommon aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON;

/* AecDbDispRepOpeningPlanCommonHatched */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningPlanCommonHatched aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED;

/* AecDbDispRepOpeningPlanReflected */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningPlanReflected aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED;

/* AecDbDispRepOpeningSillPlan */
typedef struct _dwg_object_AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningSillPlan aec;
} Dwg_Object_AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN;

/* AecDbDispRepMassGroupXSection */
typedef struct _dwg_object_AEC_DISPREPMASSGROUPXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassGroupXSection aec;
} Dwg_Object_AEC_DISPREPMASSGROUPXSECTION;

/* AecDbDispRepRailingXSection */
typedef struct _dwg_object_AEC_DISPREPRAILINGXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRailingXSection aec;
} Dwg_Object_AEC_DISPREPRAILINGXSECTION;

/* AecDbDispRepStairXSection */
typedef struct _dwg_object_AEC_DISPREPSTAIRXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairXSection aec;
} Dwg_Object_AEC_DISPREPSTAIRXSECTION;

/* AecDbDispRepWallXSection */
typedef struct _dwg_object_AEC_DISPREPWALLXSECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallXSection aec;
} Dwg_Object_AEC_DISPREPWALLXSECTION;

/* AecDbDispPropsMassElemPlanCommon */
typedef struct _dwg_object_AEC_DISPROPSMASSELEMPLANCOMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsMassElemPlanCommon aec;
} Dwg_Object_AEC_DISPROPSMASSELEMPLANCOMMON;

/* AecDbDispPropsMassGroupPlanCommon */
typedef struct _dwg_object_AEC_DISPROPSMASSGROUPPLANCOMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsMassGroupPlanCommon aec;
} Dwg_Object_AEC_DISPROPSMASSGROUPPLANCOMMON;

/* AecDbDispPropsOpeningPlanCommon */
typedef struct _dwg_object_AEC_DISPROPSOPENINGPLANCOMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsOpeningPlanCommon aec;
} Dwg_Object_AEC_DISPROPSOPENINGPLANCOMMON;

/* AecDbDispPropsOpeningPlanCommonHatched */
typedef struct _dwg_object_AEC_DISPROPSOPENINGPLANCOMMONHATCHED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsOpeningPlanCommonHatched aec;
} Dwg_Object_AEC_DISPROPSOPENINGPLANCOMMONHATCHED;

/* AecDbDispPropsOpeningSillPlan */
typedef struct _dwg_object_AEC_DISPROPSOPENINGSILLPLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsOpeningSillPlan aec;
} Dwg_Object_AEC_DISPROPSOPENINGSILLPLAN;

/* AecDbDispPropsXSectionCmn */
typedef struct _dwg_object_AEC_DISPROPSXSECTIONCOMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsXSectionCmn aec;
} Dwg_Object_AEC_DISPROPSXSECTIONCOMMON;

/* AecDbDispPropsWallXSection */
typedef struct _dwg_object_AEC_DISPROPSXSECTIONWALL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWallXSection aec;
} Dwg_Object_AEC_DISPROPSXSECTIONWALL;

/* AecDbDispProps */
typedef struct _dwg_object_AEC_DISP_PROPS
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispProps aec;
} Dwg_Object_AEC_DISP_PROPS;

/* AecDbDispProps2dSection */
typedef struct _dwg_object_AEC_DISP_PROPS_2D_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispProps2dSection aec;
} Dwg_Object_AEC_DISP_PROPS_2D_SECTION;

/* AecDbDispPropsArea */
typedef struct _dwg_object_AEC_DISP_PROPS_AREA
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsArea aec;
} Dwg_Object_AEC_DISP_PROPS_AREA;

/* AecDbDispPropsAreaGroup */
typedef struct _dwg_object_AEC_DISP_PROPS_AREAGROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsAreaGroup aec;
} Dwg_Object_AEC_DISP_PROPS_AREAGROUP;

/* AecDbDispPropsAreaDecomposed */
typedef struct _dwg_object_AEC_DISP_PROPS_AREA_DECOMPOSED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsAreaDecomposed aec;
} Dwg_Object_AEC_DISP_PROPS_AREA_DECOMPOSED;

/* AecDbDispPropsCamera */
typedef struct _dwg_object_AEC_DISP_PROPS_CAMERA
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsCamera aec;
} Dwg_Object_AEC_DISP_PROPS_CAMERA;

/* AecDbDispPropsClipVol */
typedef struct _dwg_object_AEC_DISP_PROPS_CLIP_VOLUME
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsClipVol aec;
} Dwg_Object_AEC_DISP_PROPS_CLIP_VOLUME;

/* AecDbDispPropsClipVolResSubDiv */
typedef struct _dwg_object_AEC_DISP_PROPS_CLIP_VOLUME_RESULT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsClipVolResSubDiv aec;
} Dwg_Object_AEC_DISP_PROPS_CLIP_VOLUME_RESULT;

/* AecDbDispPropsDimGroup */
typedef struct _dwg_object_AEC_DISP_PROPS_DIM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDimGroup aec;
} Dwg_Object_AEC_DISP_PROPS_DIM;

/* AecDbDispPropsDisplayTheme */
typedef struct _dwg_object_AEC_DISP_PROPS_DISPLAYTHEME
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDisplayTheme aec;
} Dwg_Object_AEC_DISP_PROPS_DISPLAYTHEME;

/* AecDbDispPropsDoor */
typedef struct _dwg_object_AEC_DISP_PROPS_DOOR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDoor aec;
} Dwg_Object_AEC_DISP_PROPS_DOOR;

/* AecDbDispPropsDoorNominal */
typedef struct _dwg_object_AEC_DISP_PROPS_DOOR_NOMINAL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDoorNominal aec;
} Dwg_Object_AEC_DISP_PROPS_DOOR_NOMINAL;

/* None */
typedef struct _dwg_object_AEC_DISP_PROPS_DOOR_PLAN_100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDoorPlan100 aec;
} Dwg_Object_AEC_DISP_PROPS_DOOR_PLAN_100;

/* None */
typedef struct _dwg_object_AEC_DISP_PROPS_DOOR_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDoorPlan50 aec;
} Dwg_Object_AEC_DISP_PROPS_DOOR_PLAN_50;

/* AecDbDispPropsDoorPlanGer */
typedef struct _dwg_object_AEC_DISP_PROPS_DOOR_PLAN_GER
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDoorPlanGer aec;
} Dwg_Object_AEC_DISP_PROPS_DOOR_PLAN_GER;

/* AecDbDispPropsDoorThresholdPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDoorThresholdPlan aec;
} Dwg_Object_AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN;

/* AecDbDispPropsDoorThresholdSymbolPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsDoorThresholdSymbolPlan aec;
} Dwg_Object_AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN;

/* AecDbDispPropsEditInPlaceProfile */
typedef struct _dwg_object_AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsEditInPlaceProfile aec;
} Dwg_Object_AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL;

/* AecDbDispPropsEnt */
typedef struct _dwg_object_AEC_DISP_PROPS_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsEnt aec;
} Dwg_Object_AEC_DISP_PROPS_ENT;

/* AecDbDispPropsEntRef */
typedef struct _dwg_object_AEC_DISP_PROPS_ENT_REF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsEntRef aec;
} Dwg_Object_AEC_DISP_PROPS_ENT_REF;

/* AecDbDispPropsGridAssemblyModel */
typedef struct _dwg_object_AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsGridAssemblyModel aec;
} Dwg_Object_AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL;

/* AecDbDispPropsGridAssemblyPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsGridAssemblyPlan aec;
} Dwg_Object_AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN;

/* AecDbDispPropsLayoutCurve */
typedef struct _dwg_object_AEC_DISP_PROPS_LAYOUT_CURVE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsLayoutCurve aec;
} Dwg_Object_AEC_DISP_PROPS_LAYOUT_CURVE;

/* AecDbDispPropsLayoutGrid2d */
typedef struct _dwg_object_AEC_DISP_PROPS_LAYOUT_GRID2D
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsLayoutGrid2d aec;
} Dwg_Object_AEC_DISP_PROPS_LAYOUT_GRID2D;

/* AecDbDispPropsLayoutGrid3d */
typedef struct _dwg_object_AEC_DISP_PROPS_LAYOUT_GRID3D
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsLayoutGrid3d aec;
} Dwg_Object_AEC_DISP_PROPS_LAYOUT_GRID3D;

/* AecDbDispPropsMaskBlock */
typedef struct _dwg_object_AEC_DISP_PROPS_MASKBLOCK
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsMaskBlock aec;
} Dwg_Object_AEC_DISP_PROPS_MASKBLOCK;

/* AecDbDispPropsMassElem */
typedef struct _dwg_object_AEC_DISP_PROPS_MASS_ELEM_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsMassElem aec;
} Dwg_Object_AEC_DISP_PROPS_MASS_ELEM_MODEL;

/* AecDbDispPropsMassGroup */
typedef struct _dwg_object_AEC_DISP_PROPS_MASS_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsMassGroup aec;
} Dwg_Object_AEC_DISP_PROPS_MASS_GROUP;

/* AecDbDispPropsMaterial */
typedef struct _dwg_object_AEC_DISP_PROPS_MATERIAL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsMaterial aec;
} Dwg_Object_AEC_DISP_PROPS_MATERIAL;

/* AecDbDispPropsOpening */
typedef struct _dwg_object_AEC_DISP_PROPS_OPENING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsOpening aec;
} Dwg_Object_AEC_DISP_PROPS_OPENING;

/* AecDbDispPropsOpeningBase */
typedef struct _dwg_object_AEC_DISP_PROPS_OPENINGBASE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsOpeningBase aec;
} Dwg_Object_AEC_DISP_PROPS_OPENINGBASE;

/* AecDbDispPropsPolygonModel */
typedef struct _dwg_object_AEC_DISP_PROPS_POLYGON_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsPolygonModel aec;
} Dwg_Object_AEC_DISP_PROPS_POLYGON_MODEL;

/* AecDbDispPropsPolygonTrueColour */
typedef struct _dwg_object_AEC_DISP_PROPS_POLYGON_TRUECOLOUR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsPolygonTrueColour aec;
} Dwg_Object_AEC_DISP_PROPS_POLYGON_TRUECOLOUR;

/* AecDbDispPropsProfileBased */
typedef struct _dwg_object_AEC_DISP_PROPS_PROFILEBASED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsProfileBased aec;
} Dwg_Object_AEC_DISP_PROPS_PROFILEBASED;

/* AecDbDispPropsRailingModel */
typedef struct _dwg_object_AEC_DISP_PROPS_RAILING_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRailingModel aec;
} Dwg_Object_AEC_DISP_PROPS_RAILING_MODEL;

/* AecDbDispPropsRailingPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_RAILING_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRailingPlan aec;
} Dwg_Object_AEC_DISP_PROPS_RAILING_PLAN;

/* AecDbDispPropsRoof */
typedef struct _dwg_object_AEC_DISP_PROPS_ROOF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRoof aec;
} Dwg_Object_AEC_DISP_PROPS_ROOF;

/* AecDbDispPropsRoofSlab */
typedef struct _dwg_object_AEC_DISP_PROPS_ROOFSLAB
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRoofSlab aec;
} Dwg_Object_AEC_DISP_PROPS_ROOFSLAB;

/* AecDbDispPropsRoofSlabPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_ROOFSLAB_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRoofSlabPlan aec;
} Dwg_Object_AEC_DISP_PROPS_ROOFSLAB_PLAN;

/* AecDbDispPropsScheduleTable */
typedef struct _dwg_object_AEC_DISP_PROPS_SCHEDULE_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsScheduleTable aec;
} Dwg_Object_AEC_DISP_PROPS_SCHEDULE_TABLE;

/* AecDbDispPropsSlab */
typedef struct _dwg_object_AEC_DISP_PROPS_SLAB
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsSlab aec;
} Dwg_Object_AEC_DISP_PROPS_SLAB;

/* AecDbDispPropsSlabPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_SLAB_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsSlabPlan aec;
} Dwg_Object_AEC_DISP_PROPS_SLAB_PLAN;

/* AecDbDispPropsSlice */
typedef struct _dwg_object_AEC_DISP_PROPS_SLICE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsSlice aec;
} Dwg_Object_AEC_DISP_PROPS_SLICE;

/* AecDbDispPropsSpaceBoundary */
typedef struct _dwg_object_AEC_DISP_PROPS_SPACE_BOUNDARY
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsSpaceBoundary aec;
} Dwg_Object_AEC_DISP_PROPS_SPACE_BOUNDARY;

/* AecDbDispPropsSpaceDecomposed */
typedef struct _dwg_object_AEC_DISP_PROPS_SPACE_DECOMPOSED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsSpaceDecomposed aec;
} Dwg_Object_AEC_DISP_PROPS_SPACE_DECOMPOSED;

/* AecDbDispPropsSpaceModel */
typedef struct _dwg_object_AEC_DISP_PROPS_SPACE_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsSpaceModel aec;
} Dwg_Object_AEC_DISP_PROPS_SPACE_MODEL;

/* AecDbDispPropsSpacePlan */
typedef struct _dwg_object_AEC_DISP_PROPS_SPACE_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsSpacePlan aec;
} Dwg_Object_AEC_DISP_PROPS_SPACE_PLAN;

/* AecDbDispPropsStairModel */
typedef struct _dwg_object_AEC_DISP_PROPS_STAIR_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsStairModel aec;
} Dwg_Object_AEC_DISP_PROPS_STAIR_MODEL;

/* AecDbDispPropsStairPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_STAIR_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsStairPlan aec;
} Dwg_Object_AEC_DISP_PROPS_STAIR_PLAN;

/* AecDbDispPropsStairPlanOverlapping */
typedef struct _dwg_object_AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsStairPlanOverlapping aec;
} Dwg_Object_AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING;

/* AecDbDispPropsWall */
typedef struct _dwg_object_AEC_DISP_PROPS_WALL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWall aec;
} Dwg_Object_AEC_DISP_PROPS_WALL;

/* AecDbDispPropsWallGraph */
typedef struct _dwg_object_AEC_DISP_PROPS_WALL_GRAPH
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWallGraph aec;
} Dwg_Object_AEC_DISP_PROPS_WALL_GRAPH;

/* AecDbDispPropsWallModel */
typedef struct _dwg_object_AEC_DISP_PROPS_WALL_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWallModel aec;
} Dwg_Object_AEC_DISP_PROPS_WALL_MODEL;

/* AecDbDispPropsWallPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_WALL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWallPlan aec;
} Dwg_Object_AEC_DISP_PROPS_WALL_PLAN;

/* AecDbDispPropsWallSchem */
typedef struct _dwg_object_AEC_DISP_PROPS_WALL_SCHEM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWallSchem aec;
} Dwg_Object_AEC_DISP_PROPS_WALL_SCHEM;

/* AecDbDispPropsWindow */
typedef struct _dwg_object_AEC_DISP_PROPS_WINDOW
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWindow aec;
} Dwg_Object_AEC_DISP_PROPS_WINDOW;

/* AecDbDispPropsWindowAssemblySillPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWindowAssemblySillPlan aec;
} Dwg_Object_AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN;

/* AecDbDispPropsWindowNominal */
typedef struct _dwg_object_AEC_DISP_PROPS_WINDOW_NOMINAL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWindowNominal aec;
} Dwg_Object_AEC_DISP_PROPS_WINDOW_NOMINAL;

/* None */
typedef struct _dwg_object_AEC_DISP_PROPS_WINDOW_PLAN_100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWindowPlan100 aec;
} Dwg_Object_AEC_DISP_PROPS_WINDOW_PLAN_100;

/* None */
typedef struct _dwg_object_AEC_DISP_PROPS_WINDOW_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWindowPlan50 aec;
} Dwg_Object_AEC_DISP_PROPS_WINDOW_PLAN_50;

/* AecDbDispPropsWindowSillPlan */
typedef struct _dwg_object_AEC_DISP_PROPS_WINDOW_SILL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsWindowSillPlan aec;
} Dwg_Object_AEC_DISP_PROPS_WINDOW_SILL_PLAN;

/* AecDbDispPropsZone */
typedef struct _dwg_object_AEC_DISP_PROPS_ZONE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsZone aec;
} Dwg_Object_AEC_DISP_PROPS_ZONE;

/* AecDbDispRep */
typedef struct _dwg_object_AEC_DISP_REP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRep aec;
} Dwg_Object_AEC_DISP_REP;

/* AecDbDispRep2dSection */
typedef struct _dwg_object_AEC_DISP_REP_2D_SECTION
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRep2dSection aec;
} Dwg_Object_AEC_DISP_REP_2D_SECTION;

/* AecDbDispRepAnchor */
typedef struct _dwg_object_AEC_DISP_REP_ANCHOR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAnchor aec;
} Dwg_Object_AEC_DISP_REP_ANCHOR;

/* AecDbDispRepAnchorBubToGrid */
typedef struct _dwg_object_AEC_DISP_REP_ANCHOR_BUB_TO_GRID
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAnchorBubToGrid aec;
} Dwg_Object_AEC_DISP_REP_ANCHOR_BUB_TO_GRID;

/* AecDbDispRepAnchorBubToGridMdl */
typedef struct _dwg_object_AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAnchorBubToGridMdl aec;
} Dwg_Object_AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL;

/* AecDbDispRepAnchorBubToGridRcp */
typedef struct _dwg_object_AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAnchorBubToGridRcp aec;
} Dwg_Object_AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP;

/* AecDbDispRepAnchorEntToNode */
typedef struct _dwg_object_AEC_DISP_REP_ANCHOR_ENT_TO_NODE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAnchorEntToNode aec;
} Dwg_Object_AEC_DISP_REP_ANCHOR_ENT_TO_NODE;

/* AecDbDispRepAnchorExtendedTagToEnt */
typedef struct _dwg_object_AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAnchorExtendedTagToEnt aec;
} Dwg_Object_AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT;

/* AecDbDispRepAnchorTagToEnt */
typedef struct _dwg_object_AEC_DISP_REP_ANCHOR_TAG_TO_ENT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAnchorTagToEnt aec;
} Dwg_Object_AEC_DISP_REP_ANCHOR_TAG_TO_ENT;

/* AecDbDispRepArea */
typedef struct _dwg_object_AEC_DISP_REP_AREA
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepArea aec;
} Dwg_Object_AEC_DISP_REP_AREA;

/* AecDbDispRepAreaGroup */
typedef struct _dwg_object_AEC_DISP_REP_AREAGROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAreaGroup aec;
} Dwg_Object_AEC_DISP_REP_AREAGROUP;

/* AecDbDispRepAreaDecomposed */
typedef struct _dwg_object_AEC_DISP_REP_AREA_DECOMPOSED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepAreaDecomposed aec;
} Dwg_Object_AEC_DISP_REP_AREA_DECOMPOSED;

/* AecDbDispRepBdgElevLineModel */
typedef struct _dwg_object_AEC_DISP_REP_BDG_ELEVLINE_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgElevLineModel aec;
} Dwg_Object_AEC_DISP_REP_BDG_ELEVLINE_MODEL;

/* AecDbDispRepBdgElevLinePlan */
typedef struct _dwg_object_AEC_DISP_REP_BDG_ELEVLINE_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgElevLinePlan aec;
} Dwg_Object_AEC_DISP_REP_BDG_ELEVLINE_PLAN;

/* AecDbDispRepBdgElevLineRcp */
typedef struct _dwg_object_AEC_DISP_REP_BDG_ELEVLINE_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgElevLineRcp aec;
} Dwg_Object_AEC_DISP_REP_BDG_ELEVLINE_RCP;

/* AecDbDispRepBdgSectionLineModel */
typedef struct _dwg_object_AEC_DISP_REP_BDG_SECTIONLINE_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgSectionLineModel aec;
} Dwg_Object_AEC_DISP_REP_BDG_SECTIONLINE_MODEL;

/* AecDbDispRepBdgSectionLinePlan */
typedef struct _dwg_object_AEC_DISP_REP_BDG_SECTIONLINE_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgSectionLinePlan aec;
} Dwg_Object_AEC_DISP_REP_BDG_SECTIONLINE_PLAN;

/* AecDbDispRepBdgSectionLineRcp */
typedef struct _dwg_object_AEC_DISP_REP_BDG_SECTIONLINE_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgSectionLineRcp aec;
} Dwg_Object_AEC_DISP_REP_BDG_SECTIONLINE_RCP;

/* AecDbDispRepBdgSectionModel */
typedef struct _dwg_object_AEC_DISP_REP_BDG_SECTION_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgSectionModel aec;
} Dwg_Object_AEC_DISP_REP_BDG_SECTION_MODEL;

/* AecDbDispRepBdgSectionSubDiv */
typedef struct _dwg_object_AEC_DISP_REP_BDG_SECTION_SUBDIV
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepBdgSectionSubDiv aec;
} Dwg_Object_AEC_DISP_REP_BDG_SECTION_SUBDIV;

/* AecDbDispRepCamera */
typedef struct _dwg_object_AEC_DISP_REP_CAMERA
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCamera aec;
} Dwg_Object_AEC_DISP_REP_CAMERA;

/* AecDbDispRepCeilingGrid */
typedef struct _dwg_object_AEC_DISP_REP_CEILING_GRID
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCeilingGrid aec;
} Dwg_Object_AEC_DISP_REP_CEILING_GRID;

/* AecDbDispRepCeilingGridModel */
typedef struct _dwg_object_AEC_DISP_REP_CEILING_GRID_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCeilingGridModel aec;
} Dwg_Object_AEC_DISP_REP_CEILING_GRID_MODEL;

/* AecDbDispRepCeilingGridRcp */
typedef struct _dwg_object_AEC_DISP_REP_CEILING_GRID_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCeilingGridRcp aec;
} Dwg_Object_AEC_DISP_REP_CEILING_GRID_RCP;

/* AecDbDispRepClipVol */
typedef struct _dwg_object_AEC_DISP_REP_CLIP_VOLUME
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepClipVol aec;
} Dwg_Object_AEC_DISP_REP_CLIP_VOLUME;

/* AecDbDispRepClipVolModel */
typedef struct _dwg_object_AEC_DISP_REP_CLIP_VOLUME_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepClipVolModel aec;
} Dwg_Object_AEC_DISP_REP_CLIP_VOLUME_MODEL;

/* AecDbDispRepClipVolPlan */
typedef struct _dwg_object_AEC_DISP_REP_CLIP_VOLUME_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepClipVolPlan aec;
} Dwg_Object_AEC_DISP_REP_CLIP_VOLUME_PLAN;

/* AecDbDispRepClipVolResult */
typedef struct _dwg_object_AEC_DISP_REP_CLIP_VOLUME_RESULT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepClipVolResult aec;
} Dwg_Object_AEC_DISP_REP_CLIP_VOLUME_RESULT;

/* AecDbDispRepClipVolResSubDiv */
typedef struct _dwg_object_AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepClipVolResSubDiv aec;
} Dwg_Object_AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV;

/* AecDbDispRepColumnGrid */
typedef struct _dwg_object_AEC_DISP_REP_COLUMN_GRID
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepColumnGrid aec;
} Dwg_Object_AEC_DISP_REP_COLUMN_GRID;

/* AecDbDispRepColumnGridModel */
typedef struct _dwg_object_AEC_DISP_REP_COLUMN_GRID_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepColumnGridModel aec;
} Dwg_Object_AEC_DISP_REP_COLUMN_GRID_MODEL;

/* AecDbDispRepColumnGridRcp */
typedef struct _dwg_object_AEC_DISP_REP_COLUMN_GRID_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepColumnGridRcp aec;
} Dwg_Object_AEC_DISP_REP_COLUMN_GRID_RCP;

/* AecDbDispRepConfig */
typedef struct _dwg_object_AEC_DISP_REP_CONFIG
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepConfig aec;
} Dwg_Object_AEC_DISP_REP_CONFIG;

/* AecDbDispRepCurtainWallLayout */
typedef struct _dwg_object_AEC_DISP_REP_CURTAIN_WALL_LAYOUT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallLayout aec;
} Dwg_Object_AEC_DISP_REP_CURTAIN_WALL_LAYOUT;

/* AecDbDispRepCurtainWallLayoutModel */
typedef struct _dwg_object_AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallLayoutModel aec;
} Dwg_Object_AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL;

/* AecDbDispRepCurtainWallLayoutPlan */
typedef struct _dwg_object_AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallLayoutPlan aec;
} Dwg_Object_AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN;

/* AecDbDispRepCurtainWallUnit */
typedef struct _dwg_object_AEC_DISP_REP_CURTAIN_WALL_UNIT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallUnit aec;
} Dwg_Object_AEC_DISP_REP_CURTAIN_WALL_UNIT;

/* AecDbDispRepCurtainWallUnitModel */
typedef struct _dwg_object_AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallUnitModel aec;
} Dwg_Object_AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL;

/* AecDbDispRepCurtainWallUnitPlan */
typedef struct _dwg_object_AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepCurtainWallUnitPlan aec;
} Dwg_Object_AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN;

/* AecDbDispRepDisplayTheme */
typedef struct _dwg_object_AEC_DISP_REP_DISPLAYTHEME
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDisplayTheme aec;
} Dwg_Object_AEC_DISP_REP_DISPLAYTHEME;

/* AecDbDispRepDoor */
typedef struct _dwg_object_AEC_DISP_REP_DOOR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoor aec;
} Dwg_Object_AEC_DISP_REP_DOOR;

/* AecDbDispRepDoorElev */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_ELEV
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorElev aec;
} Dwg_Object_AEC_DISP_REP_DOOR_ELEV;

/* AecDbDispRepDoorModel */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorModel aec;
} Dwg_Object_AEC_DISP_REP_DOOR_MODEL;

/* AecDbDispRepDoorNominal */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_NOMINAL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorNominal aec;
} Dwg_Object_AEC_DISP_REP_DOOR_NOMINAL;

/* AecDbDispRepDoorPlan */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorPlan aec;
} Dwg_Object_AEC_DISP_REP_DOOR_PLAN;

/* None */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorPlan50 aec;
} Dwg_Object_AEC_DISP_REP_DOOR_PLAN_50;

/* AecDbDispRepDoorPlanHekto */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_PLAN_HEKTO
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorPlanHekto aec;
} Dwg_Object_AEC_DISP_REP_DOOR_PLAN_HEKTO;

/* AecDbDispRepDoorRcp */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorRcp aec;
} Dwg_Object_AEC_DISP_REP_DOOR_RCP;

/* AecDbDispRepDoorThresholdPlan */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_THRESHOLD_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorThresholdPlan aec;
} Dwg_Object_AEC_DISP_REP_DOOR_THRESHOLD_PLAN;

/* AecDbDispRepDoorThresholdSymbolPlan */
typedef struct _dwg_object_AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepDoorThresholdSymbolPlan aec;
} Dwg_Object_AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN;

/* AecDbDispRepEditInPlaceProfile */
typedef struct _dwg_object_AEC_DISP_REP_EDITINPLACEPROFILE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepEditInPlaceProfile aec;
} Dwg_Object_AEC_DISP_REP_EDITINPLACEPROFILE;

/* AecDbDispRepEntRef */
typedef struct _dwg_object_AEC_DISP_REP_ENT_REF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepEntRef aec;
} Dwg_Object_AEC_DISP_REP_ENT_REF;

/* AecDbDispRepGridAssembly */
typedef struct _dwg_object_AEC_DISP_REP_GRID_ASSEMBLY
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepGridAssembly aec;
} Dwg_Object_AEC_DISP_REP_GRID_ASSEMBLY;

/* AecDbDispRepLayoutCurve */
typedef struct _dwg_object_AEC_DISP_REP_LAYOUT_CURVE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepLayoutCurve aec;
} Dwg_Object_AEC_DISP_REP_LAYOUT_CURVE;

/* AecDbDispRepLayoutGrid2d */
typedef struct _dwg_object_AEC_DISP_REP_LAYOUT_GRID2D
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepLayoutGrid2d aec;
} Dwg_Object_AEC_DISP_REP_LAYOUT_GRID2D;

/* AecDbDispRepLayoutGrid3d */
typedef struct _dwg_object_AEC_DISP_REP_LAYOUT_GRID3D
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepLayoutGrid3d aec;
} Dwg_Object_AEC_DISP_REP_LAYOUT_GRID3D;

/* AecDbDispRepMaskBlockRef */
typedef struct _dwg_object_AEC_DISP_REP_MASKBLOCK_REF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMaskBlockRef aec;
} Dwg_Object_AEC_DISP_REP_MASKBLOCK_REF;

/* AecDbDispRepMaskBlockRefRcp */
typedef struct _dwg_object_AEC_DISP_REP_MASKBLOCK_REF_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMaskBlockRefRcp aec;
} Dwg_Object_AEC_DISP_REP_MASKBLOCK_REF_RCP;

/* AecDbDispRepMassElem */
typedef struct _dwg_object_AEC_DISP_REP_MASS_ELEM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElem aec;
} Dwg_Object_AEC_DISP_REP_MASS_ELEM;

/* AecDbDispRepMassElemModel */
typedef struct _dwg_object_AEC_DISP_REP_MASS_ELEM_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElemModel aec;
} Dwg_Object_AEC_DISP_REP_MASS_ELEM_MODEL;

/* AecDbDispRepMassElemRcp */
typedef struct _dwg_object_AEC_DISP_REP_MASS_ELEM_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElemRcp aec;
} Dwg_Object_AEC_DISP_REP_MASS_ELEM_RCP;

/* AecDbDispRepMassElemSchem */
typedef struct _dwg_object_AEC_DISP_REP_MASS_ELEM_SCHEM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassElemSchem aec;
} Dwg_Object_AEC_DISP_REP_MASS_ELEM_SCHEM;

/* AecDbDispRepMassGroup */
typedef struct _dwg_object_AEC_DISP_REP_MASS_GROUP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassGroup aec;
} Dwg_Object_AEC_DISP_REP_MASS_GROUP;

/* AecDbDispRepMassGroupModel */
typedef struct _dwg_object_AEC_DISP_REP_MASS_GROUP_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassGroupModel aec;
} Dwg_Object_AEC_DISP_REP_MASS_GROUP_MODEL;

/* AecDbDispRepMassGroupPlan */
typedef struct _dwg_object_AEC_DISP_REP_MASS_GROUP_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassGroupPlan aec;
} Dwg_Object_AEC_DISP_REP_MASS_GROUP_PLAN;

/* AecDbDispRepMassGroupPlanRcp */
typedef struct _dwg_object_AEC_DISP_REP_MASS_GROUP_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMassGroupPlanRcp aec;
} Dwg_Object_AEC_DISP_REP_MASS_GROUP_RCP;

/* AecDbDispRepMaterial */
typedef struct _dwg_object_AEC_DISP_REP_MATERIAL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMaterial aec;
} Dwg_Object_AEC_DISP_REP_MATERIAL;

/* AecDbDispRepMvBlockRef */
typedef struct _dwg_object_AEC_DISP_REP_MVBLOCK_REF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMvBlockRef aec;
} Dwg_Object_AEC_DISP_REP_MVBLOCK_REF;

/* AecDbDispRepMvBlockRefModel */
typedef struct _dwg_object_AEC_DISP_REP_MVBLOCK_REF_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMvBlockRefModel aec;
} Dwg_Object_AEC_DISP_REP_MVBLOCK_REF_MODEL;

/* AecDbDispRepMvBlockRefRcp */
typedef struct _dwg_object_AEC_DISP_REP_MVBLOCK_REF_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepMvBlockRefRcp aec;
} Dwg_Object_AEC_DISP_REP_MVBLOCK_REF_RCP;

/* AecDbDispRepOpening */
typedef struct _dwg_object_AEC_DISP_REP_OPENING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpening aec;
} Dwg_Object_AEC_DISP_REP_OPENING;

/* AecDbDispRepOpeningBase */
typedef struct _dwg_object_AEC_DISP_REP_OPENINGBASE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningBase aec;
} Dwg_Object_AEC_DISP_REP_OPENINGBASE;

/* AecDbDispRepOpeningModel */
typedef struct _dwg_object_AEC_DISP_REP_OPENING_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepOpeningModel aec;
} Dwg_Object_AEC_DISP_REP_OPENING_MODEL;

/* AecDbDispRepPolygon */
typedef struct _dwg_object_AEC_DISP_REP_POLYGON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepPolygon aec;
} Dwg_Object_AEC_DISP_REP_POLYGON;

/* AecDbDispRepPolygonModel */
typedef struct _dwg_object_AEC_DISP_REP_POLYGON_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepPolygonModel aec;
} Dwg_Object_AEC_DISP_REP_POLYGON_MODEL;

/* AecDbDispRepPolygonTrueColour */
typedef struct _dwg_object_AEC_DISP_REP_POLYGON_TRUECOLOUR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepPolygonTrueColour aec;
} Dwg_Object_AEC_DISP_REP_POLYGON_TRUECOLOUR;

/* AecDbDispRepProfileBased */
typedef struct _dwg_object_AEC_DISP_REP_PROFILEBASED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepProfileBased aec;
} Dwg_Object_AEC_DISP_REP_PROFILEBASED;

/* AecDbDispRepRailing */
typedef struct _dwg_object_AEC_DISP_REP_RAILING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRailing aec;
} Dwg_Object_AEC_DISP_REP_RAILING;

/* AecDbDispRepRailingModel */
typedef struct _dwg_object_AEC_DISP_REP_RAILING_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRailingModel aec;
} Dwg_Object_AEC_DISP_REP_RAILING_MODEL;

/* AecDbDispRepRailingPlan */
typedef struct _dwg_object_AEC_DISP_REP_RAILING_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRailingPlan aec;
} Dwg_Object_AEC_DISP_REP_RAILING_PLAN;

/* None */
typedef struct _dwg_object_AEC_DISP_REP_RAILING_PLAN_100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRailingPlan100 aec;
} Dwg_Object_AEC_DISP_REP_RAILING_PLAN_100;

/* None */
typedef struct _dwg_object_AEC_DISP_REP_RAILING_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRailingPlan50 aec;
} Dwg_Object_AEC_DISP_REP_RAILING_PLAN_50;

/* AecDbDispRepRailingPlanCommon */
typedef struct _dwg_object_AEC_DISP_REP_RAILING_PLAN_COMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRailingPlanCommon aec;
} Dwg_Object_AEC_DISP_REP_RAILING_PLAN_COMMON;

/* AecDbDispRepRoof */
typedef struct _dwg_object_AEC_DISP_REP_ROOF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoof aec;
} Dwg_Object_AEC_DISP_REP_ROOF;

/* AecDbDispRepRoofSlab */
typedef struct _dwg_object_AEC_DISP_REP_ROOFSLAB
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofSlab aec;
} Dwg_Object_AEC_DISP_REP_ROOFSLAB;

/* AecDbDispRepRoofSlabModel */
typedef struct _dwg_object_AEC_DISP_REP_ROOFSLAB_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofSlabModel aec;
} Dwg_Object_AEC_DISP_REP_ROOFSLAB_MODEL;

/* AecDbDispRepRoofSlabPlan */
typedef struct _dwg_object_AEC_DISP_REP_ROOFSLAB_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofSlabPlan aec;
} Dwg_Object_AEC_DISP_REP_ROOFSLAB_PLAN;

/* AecDbDispRepRoofModel */
typedef struct _dwg_object_AEC_DISP_REP_ROOF_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofModel aec;
} Dwg_Object_AEC_DISP_REP_ROOF_MODEL;

/* AecDbDispRepRoofPlan */
typedef struct _dwg_object_AEC_DISP_REP_ROOF_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofPlan aec;
} Dwg_Object_AEC_DISP_REP_ROOF_PLAN;

/* AecDbDispRepRoofPlanRcp */
typedef struct _dwg_object_AEC_DISP_REP_ROOF_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepRoofPlanRcp aec;
} Dwg_Object_AEC_DISP_REP_ROOF_RCP;

/* AecDbDispRepScheduleTable */
typedef struct _dwg_object_AEC_DISP_REP_SCHEDULE_TABLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepScheduleTable aec;
} Dwg_Object_AEC_DISP_REP_SCHEDULE_TABLE;

/* AecDbDispRepSet */
typedef struct _dwg_object_AEC_DISP_REP_SET
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSet aec;
} Dwg_Object_AEC_DISP_REP_SET;

/* AecDbDispRepSlab */
typedef struct _dwg_object_AEC_DISP_REP_SLAB
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSlab aec;
} Dwg_Object_AEC_DISP_REP_SLAB;

/* AecDbDispRepSlabModel */
typedef struct _dwg_object_AEC_DISP_REP_SLAB_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSlabModel aec;
} Dwg_Object_AEC_DISP_REP_SLAB_MODEL;

/* AecDbDispRepSlabPlan */
typedef struct _dwg_object_AEC_DISP_REP_SLAB_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSlabPlan aec;
} Dwg_Object_AEC_DISP_REP_SLAB_PLAN;

/* AecDbDispRepSlice */
typedef struct _dwg_object_AEC_DISP_REP_SLICE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSlice aec;
} Dwg_Object_AEC_DISP_REP_SLICE;

/* AecDbDispRepSpace */
typedef struct _dwg_object_AEC_DISP_REP_SPACE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpace aec;
} Dwg_Object_AEC_DISP_REP_SPACE;

/* AecDbDispRepSpaceBoundary */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_BOUNDARY
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundary aec;
} Dwg_Object_AEC_DISP_REP_SPACE_BOUNDARY;

/* AecDbDispRepSpaceBoundaryDgrm */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundaryDgrm aec;
} Dwg_Object_AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM;

/* AecDbDispRepSpaceBoundaryModel */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_BOUNDARY_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundaryModel aec;
} Dwg_Object_AEC_DISP_REP_SPACE_BOUNDARY_MODEL;

/* AecDbDispRepSpaceBoundaryPlan */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_BOUNDARY_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundaryPlan aec;
} Dwg_Object_AEC_DISP_REP_SPACE_BOUNDARY_PLAN;

/* AecDbDispRepSpaceBoundarySketch */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_BOUNDARY_SCHEM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceBoundarySketch aec;
} Dwg_Object_AEC_DISP_REP_SPACE_BOUNDARY_SCHEM;

/* AecDbDispRepSpaceDecomposed */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_DECOMPOSED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceDecomposed aec;
} Dwg_Object_AEC_DISP_REP_SPACE_DECOMPOSED;

/* AecDbDispRepSpaceModel */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceModel aec;
} Dwg_Object_AEC_DISP_REP_SPACE_MODEL;

/* AecDbDispRepSpacePlan */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpacePlan aec;
} Dwg_Object_AEC_DISP_REP_SPACE_PLAN;

/* AecDbDispRepSpaceRcp */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceRcp aec;
} Dwg_Object_AEC_DISP_REP_SPACE_RCP;

/* AecDbDispRepSpaceVolume */
typedef struct _dwg_object_AEC_DISP_REP_SPACE_VOLUME
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepSpaceVolume aec;
} Dwg_Object_AEC_DISP_REP_SPACE_VOLUME;

/* AecDbDispRepStair */
typedef struct _dwg_object_AEC_DISP_REP_STAIR
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStair aec;
} Dwg_Object_AEC_DISP_REP_STAIR;

/* AecDbDispRepStairModel */
typedef struct _dwg_object_AEC_DISP_REP_STAIR_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairModel aec;
} Dwg_Object_AEC_DISP_REP_STAIR_MODEL;

/* AecDbDispRepStairPlan */
typedef struct _dwg_object_AEC_DISP_REP_STAIR_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairPlan aec;
} Dwg_Object_AEC_DISP_REP_STAIR_PLAN;

/* None */
typedef struct _dwg_object_AEC_DISP_REP_STAIR_PLAN_100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairPlan100 aec;
} Dwg_Object_AEC_DISP_REP_STAIR_PLAN_100;

/* None */
typedef struct _dwg_object_AEC_DISP_REP_STAIR_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairPlan50 aec;
} Dwg_Object_AEC_DISP_REP_STAIR_PLAN_50;

/* AecDbDispRepStairPlanCommon */
typedef struct _dwg_object_AEC_DISP_REP_STAIR_PLAN_COMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairPlanCommon aec;
} Dwg_Object_AEC_DISP_REP_STAIR_PLAN_COMMON;

/* AecDbDispRepStairPlanOverlapping */
typedef struct _dwg_object_AEC_DISP_REP_STAIR_PLAN_OVERLAPPING
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairPlanOverlapping aec;
} Dwg_Object_AEC_DISP_REP_STAIR_PLAN_OVERLAPPING;

/* AecDbDispRepStairRcp */
typedef struct _dwg_object_AEC_DISP_REP_STAIR_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepStairRcp aec;
} Dwg_Object_AEC_DISP_REP_STAIR_RCP;

/* AecDbDispRepWall */
typedef struct _dwg_object_AEC_DISP_REP_WALL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWall aec;
} Dwg_Object_AEC_DISP_REP_WALL;

/* AecDbDispRepWallGraph */
typedef struct _dwg_object_AEC_DISP_REP_WALL_GRAPH
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallGraph aec;
} Dwg_Object_AEC_DISP_REP_WALL_GRAPH;

/* AecDbDispRepWallModel */
typedef struct _dwg_object_AEC_DISP_REP_WALL_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallModel aec;
} Dwg_Object_AEC_DISP_REP_WALL_MODEL;

/* AecDbDispRepWallPlan */
typedef struct _dwg_object_AEC_DISP_REP_WALL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallPlan aec;
} Dwg_Object_AEC_DISP_REP_WALL_PLAN;

/* AecDbDispRepWallRcp */
typedef struct _dwg_object_AEC_DISP_REP_WALL_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallRcp aec;
} Dwg_Object_AEC_DISP_REP_WALL_RCP;

/* AecDbDispRepWallSchem */
typedef struct _dwg_object_AEC_DISP_REP_WALL_SCHEM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWallSchem aec;
} Dwg_Object_AEC_DISP_REP_WALL_SCHEM;

/* AecDbDispRepWindow */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindow aec;
} Dwg_Object_AEC_DISP_REP_WINDOW;

/* AecDbDispRepWindowAssemblySillPlan */
typedef struct _dwg_object_AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowAssemblySillPlan aec;
} Dwg_Object_AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN;

/* AecDbDispRepWindowAssembly */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_ASSEMBLY
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowAssembly aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_ASSEMBLY;

/* AecDbDispRepWindowAssemblyModel */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowAssemblyModel aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL;

/* AecDbDispRepWindowAssemblyPlan */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowAssemblyPlan aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN;

/* AecDbDispRepWindowElev */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_ELEV
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowElev aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_ELEV;

/* AecDbDispRepWindowModel */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_MODEL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowModel aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_MODEL;

/* AecDbDispRepWindowNominal */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_NOMINAL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowNominal aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_NOMINAL;

/* AecDbDispRepWindowPlan */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowPlan aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_PLAN;

/* None */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_PLAN_100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowPlan100 aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_PLAN_100;

/* None */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowPlan50 aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_PLAN_50;

/* AecDbDispRepWindowRcp */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_RCP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowRcp aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_RCP;

/* AecDbDispRepWindowSillPlan */
typedef struct _dwg_object_AEC_DISP_REP_WINDOW_SILL_PLAN
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepWindowSillPlan aec;
} Dwg_Object_AEC_DISP_REP_WINDOW_SILL_PLAN;

/* AecDbDispRepZone */
typedef struct _dwg_object_AEC_DISP_REP_ZONE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispRepZone aec;
} Dwg_Object_AEC_DISP_REP_ZONE;

/* None */
typedef struct _dwg_object_AEC_DISP_ROPS_RAILING_PLAN_100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRailingPlan100 aec;
} Dwg_Object_AEC_DISP_ROPS_RAILING_PLAN_100;

/* None */
typedef struct _dwg_object_AEC_DISP_ROPS_RAILING_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRailingPlan50 aec;
} Dwg_Object_AEC_DISP_ROPS_RAILING_PLAN_50;

/* AecDbDispPropsRailingPlanCommon */
typedef struct _dwg_object_AEC_DISP_ROPS_RAILING_PLAN_COMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsRailingPlanCommon aec;
} Dwg_Object_AEC_DISP_ROPS_RAILING_PLAN_COMMON;

/* None */
typedef struct _dwg_object_AEC_DISP_ROPS_STAIR_PLAN_100
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsStairPlan100 aec;
} Dwg_Object_AEC_DISP_ROPS_STAIR_PLAN_100;

/* None */
typedef struct _dwg_object_AEC_DISP_ROPS_STAIR_PLAN_50
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsStairPlan50 aec;
} Dwg_Object_AEC_DISP_ROPS_STAIR_PLAN_50;

/* AecDbDispPropsStairPlanCommon */
typedef struct _dwg_object_AEC_DISP_ROPS_STAIR_PLAN_COMMON
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDispPropsStairPlanCommon aec;
} Dwg_Object_AEC_DISP_ROPS_STAIR_PLAN_COMMON;

/* AecDbDoor */
typedef struct _dwg_entity_AEC_DOOR
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbDoor aec;
} Dwg_Entity_AEC_DOOR;

/* AecDbDoorStyle */
typedef struct _dwg_object_AEC_DOOR_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbDoorStyle aec;
} Dwg_Object_AEC_DOOR_STYLE;

/* AecDbEndcapStyle */
typedef struct _dwg_object_AEC_ENDCAP_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbEndcapStyle aec;
} Dwg_Object_AEC_ENDCAP_STYLE;

/* AecDbEntity */
typedef struct _dwg_entity_AEC_ENTITY
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbEntity aec;
} Dwg_Entity_AEC_ENTITY;

/* AecDbEntRef */
typedef struct _dwg_entity_AEC_ENT_REF
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbEntRef aec;
} Dwg_Entity_AEC_ENT_REF;

/* AecDbOpeningEndcapStyle */
typedef struct _dwg_object_AEC_FRAME_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbOpeningEndcapStyle aec;
} Dwg_Object_AEC_FRAME_DEF;

/* AecDbGeo */
typedef struct _dwg_entity_AEC_GEO
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbGeo aec;
} Dwg_Entity_AEC_GEO;

/* AecDbGridAssembly */
typedef struct _dwg_entity_AEC_GRID_ASSEMBLY
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbGridAssembly aec;
} Dwg_Entity_AEC_GRID_ASSEMBLY;

/* AecDbGridAssemblyStyle */
typedef struct _dwg_object_AEC_GRID_ASSEMBLY_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbGridAssemblyStyle aec;
} Dwg_Object_AEC_GRID_ASSEMBLY_STYLE;

/* AecDbLayerKeyStyle */
typedef struct _dwg_object_AEC_LAYERKEY_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbLayerKeyStyle aec;
} Dwg_Object_AEC_LAYERKEY_STYLE;

/* AecDbLayoutCurve */
typedef struct _dwg_entity_AEC_LAYOUT_CURVE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbLayoutCurve aec;
} Dwg_Entity_AEC_LAYOUT_CURVE;

/* AecDbLayoutGrid2d */
typedef struct _dwg_entity_AEC_LAYOUT_GRID2D
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbLayoutGrid2d aec;
} Dwg_Entity_AEC_LAYOUT_GRID2D;

/* AecDbLayoutGrid3d */
typedef struct _dwg_entity_AEC_LAYOUT_GRID3D
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbLayoutGrid3d aec;
} Dwg_Entity_AEC_LAYOUT_GRID3D;

/* AecDbLayoutTool */
typedef struct _dwg_entity_AEC_LAYOUT_TOOL
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbLayoutTool aec;
} Dwg_Entity_AEC_LAYOUT_TOOL;

/* AecDbListDefinition */
typedef struct _dwg_object_AEC_LIST_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbListDefinition aec;
} Dwg_Object_AEC_LIST_DEF;

/* AecDbListItem */
typedef struct _dwg_object_AEC_LIST_ITEM
{
  struct _dwg_object_object *parent;
  Dwg_AECDbListItem aec;
} Dwg_Object_AEC_LIST_ITEM;

/* AecDbMaskBlockDef */
typedef struct _dwg_object_AEC_MASKBLOCK_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbMaskBlockDef aec;
} Dwg_Object_AEC_MASKBLOCK_DEF;

/* AecDbMaskBlockRef */
typedef struct _dwg_entity_AEC_MASKBLOCK_REF
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbMaskBlockRef aec;
} Dwg_Entity_AEC_MASKBLOCK_REF;

/* AecDbMassElem */
typedef struct _dwg_entity_AEC_MASS_ELEM
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbMassElem aec;
} Dwg_Entity_AEC_MASS_ELEM;

/* AecDbMassElemStyle */
typedef struct _dwg_object_AEC_MASS_ELEM_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbMassElemStyle aec;
} Dwg_Object_AEC_MASS_ELEM_STYLE;

/* AecDbMassGroup */
typedef struct _dwg_entity_AEC_MASS_GROUP
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbMassGroup aec;
} Dwg_Entity_AEC_MASS_GROUP;

/* AecDbMaterialDef */
typedef struct _dwg_object_AEC_MATERIAL_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbMaterialDef aec;
} Dwg_Object_AEC_MATERIAL_DEF;

/* AecDbMvBlockDef */
typedef struct _dwg_object_AEC_MVBLOCK_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbMvBlockDef aec;
} Dwg_Object_AEC_MVBLOCK_DEF;

/* AecDbMvBlockRef */
typedef struct _dwg_entity_AEC_MVBLOCK_REF
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbMvBlockRef aec;
} Dwg_Entity_AEC_MVBLOCK_REF;

/* AecDbObject */
typedef struct _dwg_object_AEC_OBJECT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbObject aec;
} Dwg_Object_AEC_OBJECT;

/* AecDbObjectGeometryVersionContainer */
typedef struct _dwg_object_AEC_OBJECT_GEOMETRY_VERSION_CONTAINER
{
  struct _dwg_object_object *parent;
  Dwg_AECDbObjectGeometryVersionContainer aec;
} Dwg_Object_AEC_OBJECT_GEOMETRY_VERSION_CONTAINER;

/* AecDbOpenFiller */
typedef struct _dwg_entity_AEC_OPENFILLER
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbOpenFiller aec;
} Dwg_Entity_AEC_OPENFILLER;

/* AecDbOpening */
typedef struct _dwg_entity_AEC_OPENING
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbOpening aec;
} Dwg_Entity_AEC_OPENING;

/* AecDbOpeningBase */
typedef struct _dwg_entity_AEC_OPENINGBASE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbOpeningBase aec;
} Dwg_Entity_AEC_OPENINGBASE;

/* AecDbPoint */
typedef struct _dwg_entity_AEC_POINT
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbPoint aec;
} Dwg_Entity_AEC_POINT;

/* AecDbPolygon */
typedef struct _dwg_entity_AEC_POLYGON
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbPolygon aec;
} Dwg_Entity_AEC_POLYGON;

/* AecDbPolygonStyle */
typedef struct _dwg_object_AEC_POLYGON_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbPolygonStyle aec;
} Dwg_Object_AEC_POLYGON_STYLE;

/* AecDbProfileDef */
typedef struct _dwg_object_AEC_PROFILE_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbProfileDef aec;
} Dwg_Object_AEC_PROFILE_DEF;

/* AecDbPropertySetDef */
typedef struct _dwg_object_AEC_PROPERTY_SET_DEF
{
  struct _dwg_object_object *parent;
  Dwg_AECDbPropertySetDef aec;
} Dwg_Object_AEC_PROPERTY_SET_DEF;

/* AecDbPropSetOverrideContainer */
typedef struct _dwg_object_AEC_PROP_SET_OVERRIDE_CONTAINER
{
  struct _dwg_object_object *parent;
  Dwg_AECDbPropSetOverrideContainer aec;
} Dwg_Object_AEC_PROP_SET_OVERRIDE_CONTAINER;

/* AecDbRailing */
typedef struct _dwg_entity_AEC_RAILING
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbRailing aec;
} Dwg_Entity_AEC_RAILING;

/* AecDbRailingStyle */
typedef struct _dwg_object_AEC_RAILING_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbRailingStyle aec;
} Dwg_Object_AEC_RAILING_STYLE;

/* AecDbRefDoc */
typedef struct _dwg_object_AEC_REF_DOC
{
  struct _dwg_object_object *parent;
  Dwg_AECDbRefDoc aec;
} Dwg_Object_AEC_REF_DOC;

/* AecDbRoof */
typedef struct _dwg_entity_AEC_ROOF
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbRoof aec;
} Dwg_Entity_AEC_ROOF;

/* AecDbRoofSlab */
typedef struct _dwg_entity_AEC_ROOFSLAB
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbRoofSlab aec;
} Dwg_Entity_AEC_ROOFSLAB;

/* AecDbRoofSlabEdgeStyle */
typedef struct _dwg_object_AEC_ROOFSLABEDGE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbRoofSlabEdgeStyle aec;
} Dwg_Object_AEC_ROOFSLABEDGE_STYLE;

/* AecDbRoofSlabStyle */
typedef struct _dwg_object_AEC_ROOFSLAB_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbRoofSlabStyle aec;
} Dwg_Object_AEC_ROOFSLAB_STYLE;

/* AecDbScheduleDataFormat */
typedef struct _dwg_object_AEC_SCHEDULE_DATA_FORMAT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbScheduleDataFormat aec;
} Dwg_Object_AEC_SCHEDULE_DATA_FORMAT;

/* AecDbScheduleTable */
typedef struct _dwg_entity_AEC_SCHEDULE_TABLE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbScheduleTable aec;
} Dwg_Entity_AEC_SCHEDULE_TABLE;

/* AecDbScheduleTableStyle */
typedef struct _dwg_object_AEC_SCHEDULE_TABLE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbScheduleTableStyle aec;
} Dwg_Object_AEC_SCHEDULE_TABLE_STYLE;

/* AecDbSlab */
typedef struct _dwg_entity_AEC_SLAB
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbSlab aec;
} Dwg_Entity_AEC_SLAB;

/* AecDbSlabBase */
typedef struct _dwg_entity_AEC_SLABBASE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbSlabBase aec;
} Dwg_Entity_AEC_SLABBASE;

/* AecDbSlabEdgeStyle */
typedef struct _dwg_object_AEC_SLABEDGE_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbSlabEdgeStyle aec;
} Dwg_Object_AEC_SLABEDGE_STYLE;

/* AecDbSlabStyle */
typedef struct _dwg_object_AEC_SLAB_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbSlabStyle aec;
} Dwg_Object_AEC_SLAB_STYLE;

/* AecDbSlice */
typedef struct _dwg_entity_AEC_SLICE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbSlice aec;
} Dwg_Entity_AEC_SLICE;

/* AecDbSpace */
typedef struct _dwg_entity_AEC_SPACE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbSpace aec;
} Dwg_Entity_AEC_SPACE;

/* AecDbSpaceBoundary */
typedef struct _dwg_entity_AEC_SPACE_BOUNDARY
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbSpaceBoundary aec;
} Dwg_Entity_AEC_SPACE_BOUNDARY;

/* AecDbSpaceStyle */
typedef struct _dwg_object_AEC_SPACE_STYLES
{
  struct _dwg_object_object *parent;
  Dwg_AECDbSpaceStyle aec;
} Dwg_Object_AEC_SPACE_STYLES;

/* AecDbStair */
typedef struct _dwg_entity_AEC_STAIR
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbStair aec;
} Dwg_Entity_AEC_STAIR;

/* AecDbStairStyle */
typedef struct _dwg_object_AEC_STAIR_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbStairStyle aec;
} Dwg_Object_AEC_STAIR_STYLE;

/* AecDbStairWinderStyle */
typedef struct _dwg_object_AEC_STAIR_WINDER_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbStairWinderStyle aec;
} Dwg_Object_AEC_STAIR_WINDER_STYLE;

/* AecDbStairWinderType */
typedef struct _dwg_object_AEC_STAIR_WINDER_TYPE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbStairWinderType aec;
} Dwg_Object_AEC_STAIR_WINDER_TYPE;

/* AecDbStairWinderTypeBalanced */
typedef struct _dwg_object_AEC_STAIR_WINDER_TYPE_BALANCED
{
  struct _dwg_object_object *parent;
  Dwg_AECDbStairWinderTypeBalanced aec;
} Dwg_Object_AEC_STAIR_WINDER_TYPE_BALANCED;

/* AecDbStairWinderTypeManual */
typedef struct _dwg_object_AEC_STAIR_WINDER_TYPE_MANUAL
{
  struct _dwg_object_object *parent;
  Dwg_AECDbStairWinderTypeManual aec;
} Dwg_Object_AEC_STAIR_WINDER_TYPE_MANUAL;

/* AecDbStairWinderTypeSinglePoint */
typedef struct _dwg_object_AEC_STAIR_WINDER_TYPE_SINGLE_POINT
{
  struct _dwg_object_object *parent;
  Dwg_AECDbStairWinderTypeSinglePoint aec;
} Dwg_Object_AEC_STAIR_WINDER_TYPE_SINGLE_POINT;

/* AecDbStdSizeOpeningList */
typedef struct _dwg_object_AEC_STDSIZE_OPENINGS
{
  struct _dwg_object_object *parent;
  Dwg_AECDbStdSizeOpeningList aec;
} Dwg_Object_AEC_STDSIZE_OPENINGS;

/* AecDbTextNote */
typedef struct _dwg_object_AEC_TEXT_NOTE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbTextNote aec;
} Dwg_Object_AEC_TEXT_NOTE;

/* AecDbVars */
typedef struct _dwg_object_AEC_VARS
{
  struct _dwg_object_object *parent;
  Dwg_AECDbVars aec;
} Dwg_Object_AEC_VARS;

/* AecDbVarsArchBase */
typedef struct _dwg_object_AEC_VARS_ARCHBASE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbVarsArchBase aec;
} Dwg_Object_AEC_VARS_ARCHBASE;

/* AecDbVarsDwgSetup */
typedef struct _dwg_object_AEC_VARS_DWG_SETUP
{
  struct _dwg_object_object *parent;
  Dwg_AECDbVarsDwgSetup aec;
} Dwg_Object_AEC_VARS_DWG_SETUP;

/* AecDbVarsMunich */
typedef struct _dwg_object_AEC_VARS_MUNICH
{
  struct _dwg_object_object *parent;
  Dwg_AECDbVarsMunich aec;
} Dwg_Object_AEC_VARS_MUNICH;

/* AecsDbVarsStructureBase */
typedef struct _dwg_object_AEC_VARS_STRUCTUREBASE
{
  struct _dwg_object_object *parent;
  Dwg_AECSDbVarsStructureBase aec;
} Dwg_Object_AEC_VARS_STRUCTUREBASE;

/* AecDbVolumeLayoutTool */
typedef struct _dwg_entity_AEC_VOLUME_LAYOUT_TOOL
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbVolumeLayoutTool aec;
} Dwg_Entity_AEC_VOLUME_LAYOUT_TOOL;

/* AecDbWall */
typedef struct _dwg_entity_AEC_WALL
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbWall aec;
} Dwg_Entity_AEC_WALL;

/* AecDbWallModStyle */
typedef struct _dwg_object_AEC_WALLMOD_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbWallModStyle aec;
} Dwg_Object_AEC_WALLMOD_STYLE;

/* AecDbWallStyle */
typedef struct _dwg_object_AEC_WALL_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbWallStyle aec;
} Dwg_Object_AEC_WALL_STYLE;

/* AecDbWindow */
typedef struct _dwg_entity_AEC_WINDOW
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbWindow aec;
} Dwg_Entity_AEC_WINDOW;

/* AecDbWindowAssembly */
typedef struct _dwg_entity_AEC_WINDOW_ASSEMBLY
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbWindowAssembly aec;
} Dwg_Entity_AEC_WINDOW_ASSEMBLY;

/* AecDbWindowAssemblyStyle */
typedef struct _dwg_object_AEC_WINDOW_ASSEMBLY_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbWindowAssemblyStyle aec;
} Dwg_Object_AEC_WINDOW_ASSEMBLY_STYLE;

/* AecDbWindowStyle */
typedef struct _dwg_object_AEC_WINDOW_STYLE
{
  struct _dwg_object_object *parent;
  Dwg_AECDbWindowStyle aec;
} Dwg_Object_AEC_WINDOW_STYLE;

/* AecDbZone */
typedef struct _dwg_entity_AEC_ZONE
{
  struct _dwg_object_entity *parent;
  Dwg_AECDbZone aec;
} Dwg_Entity_AEC_ZONE;
/* End of the AEC classes */

#endif /* DWG_AEC_H */
