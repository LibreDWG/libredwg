## Makefile.am
##
## Copyright (C) 2015-2026 Free Software Foundation, Inc.
##
## This file is part of LibreDWG.
##
## LibreDWG is free software: you can redistribute it and/or modify it
## under the terms of the GNU General Public License as published by
## the Free Software Foundation, either version 3 of the License, or
## (at your option) any later version.
##
## LibreDWG is distributed in the hope that it will be useful,
## but WITHOUT ANY WARRANTY; without even the implied warranty
## of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
## See the GNU General Public License for more details.
##
## You should have received a copy of the GNU General Public License
## along with this program.  If not, see <http://www.gnu.org/licenses/>.

WARN_CFLAGS = @WARN_CFLAGS@
AM_CFLAGS = -I$(top_srcdir)/include -I$(top_srcdir)/src $(WARN_CFLAGS)
if USE_AEC_PLUGIN
# The tests link the PIC objects of src, with the AEC classes in the aec
# plugin. So compile the included sources alike. See src/aec.c
AM_CPPFLAGS = -DPIC
endif
LDADD = $(top_builddir)/src/libredwg.la \
	$(top_builddir)/src/objects.lo \
	$(top_builddir)/src/classes.lo

add_test_LDADD = $(LDADD) \
	$(top_builddir)/src/codepages.lo \
	$(top_builddir)/src/bits.lo \
	$(top_builddir)/src/mman.lo
bits_test_LDADD = $(LDADD) \
	$(top_builddir)/src/codepages.lo \
	$(top_builddir)/src/bits.lo \
	$(top_builddir)/src/reedsolomon.lo \
	$(top_builddir)/src/mman.lo
common_test_LDADD = $(LDADD) \
	$(top_builddir)/src/codepages.lo
decode_test_LDADD = $(LDADD) \
	$(top_builddir)/src/acds.lo \
	$(top_builddir)/src/aec.lo \
	$(top_builddir)/src/bits.lo \
	$(top_builddir)/src/codepages.lo \
	$(top_builddir)/src/decode2.lo \
	$(top_builddir)/src/decode_r2007.lo \
	$(top_builddir)/src/dwg.lo \
	$(top_builddir)/src/hash.lo \
	$(top_builddir)/src/reedsolomon.lo \
	$(top_builddir)/src/mman.lo
encode_test_LDADD = $(LDADD) \
	$(top_builddir)/src/acds.lo \
	$(top_builddir)/src/aec.lo \
	$(top_builddir)/src/bits.lo \
	$(top_builddir)/src/codepages.lo \
	$(top_builddir)/src/decode.lo \
	$(top_builddir)/src/decode2.lo \
	$(top_builddir)/src/decode_r2007.lo \
	$(top_builddir)/src/downconvert.lo \
	$(top_builddir)/src/dwg.lo \
	$(top_builddir)/src/encode2.lo \
	$(top_builddir)/src/encode_acds.lo \
	$(top_builddir)/src/out_json.lo \
	$(top_builddir)/src/encode_r2007.lo \
	$(top_builddir)/src/hash.lo \
	$(top_builddir)/src/reedsolomon.lo \
	$(top_builddir)/src/mman.lo
encode_r2007_test_LDADD = $(LDADD) \
	$(top_builddir)/src/acds.lo \
	$(top_builddir)/src/bits.lo \
	$(top_builddir)/src/codepages.lo \
	$(top_builddir)/src/decode.lo \
	$(top_builddir)/src/decode2.lo \
	$(top_builddir)/src/dwg.lo \
	$(top_builddir)/src/hash.lo \
	$(top_builddir)/src/reedsolomon.lo \
	$(top_builddir)/src/mman.lo
hash_test_LDADD = $(LDADD) \
	$(top_builddir)/src/codepages.lo \
	$(top_builddir)/src/bits.lo \
	$(top_builddir)/src/hash.lo \
	$(top_builddir)/src/mman.lo
dynapi_test_LDADD = $(LDADD) \
	$(top_builddir)/src/codepages.lo \
	$(top_builddir)/src/bits.lo \
	$(top_builddir)/src/mman.lo
dxf_test_LDADD = $(LDADD) \
	$(top_builddir)/src/dynapi.lo

testobjects = \
	jump \
	load \
	3dline \
	repeat \
	endrep \
	3dface \
	3dsolid \
	acsh_boolean_class \
	acsh_box_class \
	acsh_brep_class \
	acsh_chamfer_class \
	acsh_cone_class \
	acsh_cylinder_class \
	acsh_fillet_class \
	acsh_history_class \
	acsh_pyramid_class \
	acsh_torus_class \
	acsh_wedge_class \
	acsh_sphere_class \
	appid \
	appid_control \
	arc \
	arc_dimension \
	aldimobjectcontextdata \
	blkrefobjectcontextdata \
	fcfobjectcontextdata \
	leaderobjectcontextdata \
	mtextobjectcontextdata \
	textobjectcontextdata \
	assocaction \
	assocnetwork \
	assocdependency \
	assocgeomdependency \
	assocvaluedependency \
	assocblendsurfaceactionbody \
	assocdimdependencybody \
	assocextendsurfaceactionbody \
	assocextrudedsurfaceactionbody \
	assocfilletsurfaceactionbody \
	assocloftedsurfaceactionbody \
	assocnetworksurfaceactionbody \
	assocoffsetsurfaceactionbody \
	assocpatchsurfaceactionbody \
	assocplanesurfaceactionbody \
	assocrevolvedsurfaceactionbody \
	assoctrimsurfaceactionbody \
	attdef \
	attrib \
	skylight_background \
	solid_background \
	ibl_background \
	image_background \
	gradient_background \
	ground_plane_background \
	block \
	block_control \
	block_header \
	blockgriplocationcomponent \
	blockalignmentgrip \
	blockalignmentparameter \
	blockbasepointparameter \
	blockflipaction \
	blockflipparameter \
	blockflipgrip \
	blocklinearparameter \
	blocklineargrip \
	blocklookupgrip \
	blockmoveaction \
	blockpolargrip \
	blockpolarparameter \
	blockrotationgrip \
	blockscaleaction \
	blockrotationparameter \
	blockvisibilitygrip \
	blockvisibilityparameter \
	blockxyparameter \
	body \
	camera \
	cellstylemap \
	circle \
	datalink \
	dbcolor \
	dictionary \
	dictionaryvar \
	dictionarywdflt \
	dimension_aligned \
	dimension_ang2ln \
	dimension_ang3pt \
	dimension_diameter \
	dimension_linear \
	dimension_ordinate \
	dimension_radius \
	dimstyle \
	dimstyle_control \
	dummy \
	dynamicblockpurgepreventer \
	blockrepresentation \
	ellipse \
	endblk \
	evaluation_graph \
	field \
	fieldlist \
	geodata \
	group \
	hatch \
	idbuffer \
	image \
	imagedef \
	imagedef_reactor \
	index \
	insert \
	acidblockreference \
	large_radial_dimension \
	layer \
	layer_control \
	layer_index \
	layer_filter \
	layout \
	layoutprintconfig \
	leader \
	light \
	lightlist \
	line \
	long_transaction \
	ltype \
	ltype_control \
	lwpolyline \
	material \
	mentalrayrendersettings \
	mesh \
	minsert \
	mleaderstyle \
	mline \
	mlinestyle \
	mtext \
	multileader \
	object_ptr \
	ole2frame \
	oleframe \
	placeholder \
	planesurface \
	plotsettings \
	point \
	polyline_2d \
	polyline_3d \
	polyline_mesh \
	polyline_pface \
	pointcloud \
	pointcloudex \
	pointclouddef \
	pointclouddefex \
	pointclouddef_reactor \
	pointclouddef_reactor_ex \
	pointcloudcolormap \
	proxy_entity \
	proxy_object \
	rapidrtrendersettings \
	rastervariables \
	ray \
	region \
	renderentry \
	renderenvironment \
	renderglobal \
	rendersettings \
	scale \
	section_manager \
	section_settings \
	sectionobject \
	detailviewstyle \
	sectionviewstyle \
	seqend \
	shape \
	solid \
	sortentstable \
	spatial_filter \
	spatial_index \
	spline \
	style \
	style_control \
	sun \
	tablegeometry \
	tablestyle \
	text \
	tolerance \
	trace \
	ucs \
	ucs_control \
	pdfunderlay \
	pdfdefinition \
	dgnunderlay \
	dgndefinition \
	dwfunderlay \
	dwfdefinition \
	unknown_ent \
	unknown_obj \
	vba_project \
	vertex_2d \
	vertex_3d \
	vertex_mesh \
	vertex_pface \
	vertex_pface_face \
	view \
	view_control \
	viewport \
	visualstyle \
	vport \
	vport_control \
	vx_control \
	vx_table_record \
	wipeout \
	wipeoutvariables \
	xline \
	xrecord \
	assoc2dconstraintgroup \
	assocvariable \
	assocarrayactionbody \
	assocactionparam \
	assocarraymodifyparameters \
	assocarraypathparameters \
	assocarraypolarparameters \
	assocarrayrectangularparameters \
	assocasmbodyactionparam \
	assoccompoundactionparam \
	assocfaceactionparam \
	assocobjectactionparam \
	assocpathactionparam \
	assocpointrefactionparam \
	assocvertexactionparam \
	assocosnappointrefactionparam \
	blockparamdependencybody \
	blockalignedconstraintparameter \
	blockangularconstraintparameter \
	blockarrayaction \
	blockdiametricconstraintparameter \
	blockhorizontalconstraintparameter \
	blocklinearconstraintparameter \
	blockradialconstraintparameter \
	blockverticalconstraintparameter \
	blocklookupaction \
	blocklookupparameter \
	blockpointparameter \
	blockpolarstretchaction \
	blockrotateaction \
	blockstretchaction \
	blockuserparameter \
	blockxygrip

# NB: After you modify this list, do "make update-ignorance"
#     and include this directory's .gitignore in the commit.
if ENABLE_DEBUG
testdebug = \
	acmecommandhistory \
	acmescope \
	acmestatemgr \
	acsh_extrusion_class \
	acsh_loft_class \
	acsh_revolve_class \
	acsh_sweep_class \
	angdimobjectcontextdata \
	annotscaleobjectcontextdata \
	arcalignedtext \
	assocarraymodifyactionbody \
	assocmleaderactionbody \
	assocedgechamferactionbody \
	assocedgefilletactionbody \
	assocrestoreentitystateactionbody \
	assoc3pointangulardimactionbody \
	assocaligneddimactionbody \
	assocordinatedimactionbody \
	assocrotateddimactionbody \
	assocsweptsurfaceactionbody \
	assocperssubentmanager \
	assocedgeactionparam \
	contextdatamanager \
	csacdocumentoptions \
	curvepath \
	datatable \
	dmdimobjectcontextdata \
	dimassoc \
	extrudedsurface \
	geomapimage \
	geopositionmarker \
	helix \
	loftedsurface \
	mleaderobjectcontextdata \
	motionpath \
	mpolygon \
	mtextattributeobjectcontextdata \
	navisworksmodel \
	navisworksmodeldef \
	nurbsurface \
	orddimobjectcontextdata \
	partial_viewing_index \
	persubentmgr \
	pointpath \
	radimobjectcontextdata \
	radimlgobjectcontextdata \
	revolvedsurface \
	rtext \
	sunstudy \
	sweptsurface \
	table \
	tablecontent \
	tvdeviceproperties \
	breakdata \
	breakpointref \
	flipgripentity \
	lineargripentity \
	polargripentity \
	rotationgripentity \
	visibilitygripentity \
	xygripentity \
	visibilityparameterentity \
	alignmentparameterentity \
	basepointparameterentity \
	blockpropertiestable \
	blockpropertiestablegrip \
	dynamicblockproxynode \
	flipparameterentity \
	linearparameterentity \
	pointparameterentity \
	rotationparameterentity \
	xyparameterentity \
	aecc_contour \
	aecc_contourview \
	aecc_contour_style \
	aecc_gradeview \
	aecc_point \
	aecc_pointview \
	aecmx_db_disp_rep_dim_group \
	aecs_disp_props_member \
	aecs_disp_props_member_logical \
	aecs_disp_props_member_plan \
	aecs_disp_props_member_plan_sketch \
	aecs_disp_props_member_projected \
	aecs_disp_rep_member \
	aecs_disp_rep_member_elevation_design \
	aecs_disp_rep_member_elevation_detail \
	aecs_disp_rep_member_logical \
	aecs_disp_rep_member_model \
	aecs_disp_rep_member_model_design \
	aecs_disp_rep_member_model_detail \
	aecs_disp_rep_member_plan \
	aecs_disp_rep_member_plan_design \
	aecs_disp_rep_member_plan_detail \
	aecs_disp_rep_member_plan_sketch \
	aecs_disp_rep_member_projected \
	aecs_member \
	aecs_member_node_shape \
	aecs_member_style \
	aec_2dsection_style \
	aec_2d_section \
	aec_aecdbareagroupdef \
	aec_aecdbareagroupstyle \
	aec_aecdbareamodifier \
	aec_aecdbareaproposalnames \
	aec_aecdbareastyle \
	aec_aecdbdispreparea100 \
	aec_aecdbdispreparea50 \
	aec_aecdbdisprepareagroup100 \
	aec_aecdbdisprepareagroup50 \
	aec_aecdbdisprepbdgelevlineplan100 \
	aec_aecdbdisprepbdgelevlineplan50 \
	aec_aecdbdisprepbdgsectionlineplan100 \
	aec_aecdbdisprepbdgsectionlineplan50 \
	aec_aecdbdisprepceilinggridplan100 \
	aec_aecdbdisprepceilinggridplan50 \
	aec_aecdbdisprepcolumngridplan100 \
	aec_aecdbdisprepcolumngridplan50 \
	aec_aecdbdisprepcurtainwalllayoutplan100 \
	aec_aecdbdisprepcurtainwalllayoutplan50 \
	aec_aecdbdisprepcurtainwalllayoutxsection \
	aec_aecdbdisprepcurtainwallunitplan100 \
	aec_aecdbdisprepcurtainwallunitplan50 \
	aec_aecdbdisprepcurtainwallunitxsection \
	aec_aecdbdisprepdoorxsection \
	aec_aecdbdisprepmasselemxsection \
	aec_aecdbdisprepmemberxsection \
	aec_aecdbdisprepmvblockrefplan100 \
	aec_aecdbdisprepmvblockrefplan50 \
	aec_aecdbdispreproofplan100 \
	aec_aecdbdispreproofplan50 \
	aec_aecdbdispreproofslabplan100 \
	aec_aecdbdispreproofslabplan50 \
	aec_aecdbdispreproofslabxsection \
	aec_aecdbdispreproofxsection \
	aec_aecdbdisprepslabplan100 \
	aec_aecdbdisprepslabplan50 \
	aec_aecdbdisprepslabxsection \
	aec_aecdbdisprepspaceboundaryplan100 \
	aec_aecdbdisprepspaceboundaryplan50 \
	aec_aecdbdisprepspaceboundaryxsection \
	aec_aecdbdisprepspaceplan100 \
	aec_aecdbdisprepspaceplan50 \
	aec_aecdbdisprepspacexsection \
	aec_aecdbdisprepwallplan100 \
	aec_aecdbdisprepwallplan50 \
	aec_aecdbdisprepwindowassemblyplan100 \
	aec_aecdbdisprepwindowassemblyplan50 \
	aec_aecdbdisprepwindowassemblyxsection \
	aec_aecdbdisprepwindowxsection \
	aec_aecdbdisprepzone100 \
	aec_aecdbdisprepzone50 \
	aec_aecdbzonedef \
	aec_aecdbzonestyle \
	aec_aecsdbdisprepmemberplan100 \
	aec_aecsdbdisprepmemberplan50 \
	aec_anchor \
	aec_anchortoreffreetrans \
	aec_anchortoreffreetransopening \
	aec_anchor_bub_to_colgrid \
	aec_anchor_ent_to_curve \
	aec_anchor_ent_to_ent \
	aec_anchor_ent_to_grid_assembly \
	aec_anchor_ent_to_layout_cell \
	aec_anchor_ent_to_layout_node \
	aec_anchor_ent_to_layout_volume \
	aec_anchor_ent_to_spaceboundary \
	aec_anchor_ent_to_stair_landing \
	aec_anchor_ent_to_wall \
	aec_anchor_extended_tag_to_ent \
	aec_anchor_free_railing_to_stair \
	aec_anchor_lead_ent_to_node \
	aec_anchor_mvb_to_ucs \
	aec_anchor_openingbase_to_wall \
	aec_anchor_point_to_ent \
	aec_anchor_railing \
	aec_anchor_railing_to_stair \
	aec_anchor_tag_to_ent \
	aec_anchor_to_n_ref \
	aec_anchor_to_ref \
	aec_anchor_winassembly_to_wall \
	aec_area \
	aec_areagroup \
	aec_bdg_elevline \
	aec_bdg_section \
	aec_bdg_sectionline \
	aec_block_ref \
	aec_block_ref_path \
	aec_block_ref_path_dict_rec \
	aec_camera \
	aec_ceiling_grid \
	aec_cell_layout_tool \
	aec_classification_def \
	aec_classification_system_def \
	aec_cleanup_group_def \
	aec_clip_volume \
	aec_clip_volume_result \
	aec_column_grid \
	aec_curtain_wall_layout \
	aec_curtain_wall_layout_style \
	aec_curtain_wall_unit \
	aec_curtain_wall_unit_style \
	aec_cvsectionview \
	aec_db_disp_rep_dim_group_plan \
	aec_db_disp_rep_dim_group_plan100 \
	aec_db_disp_rep_dim_group_plan50 \
	aec_dc_content \
	aec_dict_record \
	aec_dimension_group \
	aec_dimgroup_override_container \
	aec_dim_style \
	aec_displaytheme \
	aec_displaytheme_style \
	aec_disprepaecdbdisprepmasselemplan100 \
	aec_disprepaecdbdisprepmasselemplan50 \
	aec_disprepaecdbdisprepmasselemplancommon \
	aec_disprepaecdbdisprepmassgroupplan100 \
	aec_disprepaecdbdisprepmassgroupplan50 \
	aec_disprepaecdbdisprepopeningplan100 \
	aec_disprepaecdbdisprepopeningplan50 \
	aec_disprepaecdbdisprepopeningplancommon \
	aec_disprepaecdbdisprepopeningplancommonhatched \
	aec_disprepaecdbdisprepopeningplanreflected \
	aec_disprepaecdbdisprepopeningsillplan \
	aec_disprepmassgroupxsection \
	aec_dispreprailingxsection \
	aec_disprepstairxsection \
	aec_disprepwallxsection \
	aec_dispropsmasselemplancommon \
	aec_dispropsmassgroupplancommon \
	aec_dispropsopeningplancommon \
	aec_dispropsopeningplancommonhatched \
	aec_dispropsopeningsillplan \
	aec_dispropsxsectioncommon \
	aec_dispropsxsectionwall \
	aec_disp_props \
	aec_disp_props_2d_section \
	aec_disp_props_area \
	aec_disp_props_areagroup \
	aec_disp_props_area_decomposed \
	aec_disp_props_camera \
	aec_disp_props_clip_volume \
	aec_disp_props_clip_volume_result \
	aec_disp_props_dim \
	aec_disp_props_displaytheme \
	aec_disp_props_door \
	aec_disp_props_door_nominal \
	aec_disp_props_door_plan_100 \
	aec_disp_props_door_plan_50 \
	aec_disp_props_door_plan_ger \
	aec_disp_props_door_threshold_plan \
	aec_disp_props_door_threshold_symbol_plan \
	aec_disp_props_editinplaceprofile_model \
	aec_disp_props_ent \
	aec_disp_props_ent_ref \
	aec_disp_props_grid_assembly_model \
	aec_disp_props_grid_assembly_plan \
	aec_disp_props_layout_curve \
	aec_disp_props_layout_grid2d \
	aec_disp_props_layout_grid3d \
	aec_disp_props_maskblock \
	aec_disp_props_mass_elem_model \
	aec_disp_props_mass_group \
	aec_disp_props_material \
	aec_disp_props_opening \
	aec_disp_props_openingbase \
	aec_disp_props_polygon_model \
	aec_disp_props_polygon_truecolour \
	aec_disp_props_profilebased \
	aec_disp_props_railing_model \
	aec_disp_props_railing_plan \
	aec_disp_props_roof \
	aec_disp_props_roofslab \
	aec_disp_props_roofslab_plan \
	aec_disp_props_schedule_table \
	aec_disp_props_slab \
	aec_disp_props_slab_plan \
	aec_disp_props_slice \
	aec_disp_props_space_boundary \
	aec_disp_props_space_decomposed \
	aec_disp_props_space_model \
	aec_disp_props_space_plan \
	aec_disp_props_stair_model \
	aec_disp_props_stair_plan \
	aec_disp_props_stair_plan_overlapping \
	aec_disp_props_wall \
	aec_disp_props_wall_graph \
	aec_disp_props_wall_model \
	aec_disp_props_wall_plan \
	aec_disp_props_wall_schem \
	aec_disp_props_window \
	aec_disp_props_window_assembly_sill_plan \
	aec_disp_props_window_nominal \
	aec_disp_props_window_plan_100 \
	aec_disp_props_window_plan_50 \
	aec_disp_props_window_sill_plan \
	aec_disp_props_zone \
	aec_disp_rep \
	aec_disp_rep_2d_section \
	aec_disp_rep_anchor \
	aec_disp_rep_anchor_bub_to_grid \
	aec_disp_rep_anchor_bub_to_grid_model \
	aec_disp_rep_anchor_bub_to_grid_rcp \
	aec_disp_rep_anchor_ent_to_node \
	aec_disp_rep_anchor_ext_tag_to_ent \
	aec_disp_rep_anchor_tag_to_ent \
	aec_disp_rep_area \
	aec_disp_rep_areagroup \
	aec_disp_rep_area_decomposed \
	aec_disp_rep_bdg_elevline_model \
	aec_disp_rep_bdg_elevline_plan \
	aec_disp_rep_bdg_elevline_rcp \
	aec_disp_rep_bdg_sectionline_model \
	aec_disp_rep_bdg_sectionline_plan \
	aec_disp_rep_bdg_sectionline_rcp \
	aec_disp_rep_bdg_section_model \
	aec_disp_rep_bdg_section_subdiv \
	aec_disp_rep_camera \
	aec_disp_rep_ceiling_grid \
	aec_disp_rep_ceiling_grid_model \
	aec_disp_rep_ceiling_grid_rcp \
	aec_disp_rep_clip_volume \
	aec_disp_rep_clip_volume_model \
	aec_disp_rep_clip_volume_plan \
	aec_disp_rep_clip_volume_result \
	aec_disp_rep_clip_volume_result_subdiv \
	aec_disp_rep_column_grid \
	aec_disp_rep_column_grid_model \
	aec_disp_rep_column_grid_rcp \
	aec_disp_rep_config \
	aec_disp_rep_curtain_wall_layout \
	aec_disp_rep_curtain_wall_layout_model \
	aec_disp_rep_curtain_wall_layout_plan \
	aec_disp_rep_curtain_wall_unit \
	aec_disp_rep_curtain_wall_unit_model \
	aec_disp_rep_curtain_wall_unit_plan \
	aec_disp_rep_displaytheme \
	aec_disp_rep_door \
	aec_disp_rep_door_elev \
	aec_disp_rep_door_model \
	aec_disp_rep_door_nominal \
	aec_disp_rep_door_plan \
	aec_disp_rep_door_plan_50 \
	aec_disp_rep_door_plan_hekto \
	aec_disp_rep_door_rcp \
	aec_disp_rep_door_threshold_plan \
	aec_disp_rep_door_threshold_symbol_plan \
	aec_disp_rep_editinplaceprofile \
	aec_disp_rep_ent_ref \
	aec_disp_rep_grid_assembly \
	aec_disp_rep_layout_curve \
	aec_disp_rep_layout_grid2d \
	aec_disp_rep_layout_grid3d \
	aec_disp_rep_maskblock_ref \
	aec_disp_rep_maskblock_ref_rcp \
	aec_disp_rep_mass_elem \
	aec_disp_rep_mass_elem_model \
	aec_disp_rep_mass_elem_rcp \
	aec_disp_rep_mass_elem_schem \
	aec_disp_rep_mass_group \
	aec_disp_rep_mass_group_model \
	aec_disp_rep_mass_group_plan \
	aec_disp_rep_mass_group_rcp \
	aec_disp_rep_material \
	aec_disp_rep_mvblock_ref \
	aec_disp_rep_mvblock_ref_model \
	aec_disp_rep_mvblock_ref_rcp \
	aec_disp_rep_opening \
	aec_disp_rep_openingbase \
	aec_disp_rep_opening_model \
	aec_disp_rep_polygon \
	aec_disp_rep_polygon_model \
	aec_disp_rep_polygon_truecolour \
	aec_disp_rep_profilebased \
	aec_disp_rep_railing \
	aec_disp_rep_railing_model \
	aec_disp_rep_railing_plan \
	aec_disp_rep_railing_plan_100 \
	aec_disp_rep_railing_plan_50 \
	aec_disp_rep_railing_plan_common \
	aec_disp_rep_roof \
	aec_disp_rep_roofslab \
	aec_disp_rep_roofslab_model \
	aec_disp_rep_roofslab_plan \
	aec_disp_rep_roof_model \
	aec_disp_rep_roof_plan \
	aec_disp_rep_roof_rcp \
	aec_disp_rep_schedule_table \
	aec_disp_rep_set \
	aec_disp_rep_slab \
	aec_disp_rep_slab_model \
	aec_disp_rep_slab_plan \
	aec_disp_rep_slice \
	aec_disp_rep_space \
	aec_disp_rep_space_boundary \
	aec_disp_rep_space_boundary_diagram \
	aec_disp_rep_space_boundary_model \
	aec_disp_rep_space_boundary_plan \
	aec_disp_rep_space_boundary_schem \
	aec_disp_rep_space_decomposed \
	aec_disp_rep_space_model \
	aec_disp_rep_space_plan \
	aec_disp_rep_space_rcp \
	aec_disp_rep_space_volume \
	aec_disp_rep_stair \
	aec_disp_rep_stair_model \
	aec_disp_rep_stair_plan \
	aec_disp_rep_stair_plan_100 \
	aec_disp_rep_stair_plan_50 \
	aec_disp_rep_stair_plan_common \
	aec_disp_rep_stair_plan_overlapping \
	aec_disp_rep_stair_rcp \
	aec_disp_rep_wall \
	aec_disp_rep_wall_graph \
	aec_disp_rep_wall_model \
	aec_disp_rep_wall_plan \
	aec_disp_rep_wall_rcp \
	aec_disp_rep_wall_schem \
	aec_disp_rep_window \
	aec_disp_rep_windowassembly_sill_plan \
	aec_disp_rep_window_assembly \
	aec_disp_rep_window_assembly_model \
	aec_disp_rep_window_assembly_plan \
	aec_disp_rep_window_elev \
	aec_disp_rep_window_model \
	aec_disp_rep_window_nominal \
	aec_disp_rep_window_plan \
	aec_disp_rep_window_plan_100 \
	aec_disp_rep_window_plan_50 \
	aec_disp_rep_window_rcp \
	aec_disp_rep_window_sill_plan \
	aec_disp_rep_zone \
	aec_disp_rops_railing_plan_100 \
	aec_disp_rops_railing_plan_50 \
	aec_disp_rops_railing_plan_common \
	aec_disp_rops_stair_plan_100 \
	aec_disp_rops_stair_plan_50 \
	aec_disp_rops_stair_plan_common \
	aec_door \
	aec_door_style \
	aec_endcap_style \
	aec_entity \
	aec_ent_ref \
	aec_frame_def \
	aec_geo \
	aec_grid_assembly \
	aec_grid_assembly_style \
	aec_layerkey_style \
	aec_layout_curve \
	aec_layout_grid2d \
	aec_layout_grid3d \
	aec_layout_tool \
	aec_list_def \
	aec_list_item \
	aec_maskblock_def \
	aec_maskblock_ref \
	aec_mass_elem \
	aec_mass_elem_style \
	aec_mass_group \
	aec_material_def \
	aec_mvblock_def \
	aec_mvblock_ref \
	aec_object \
	aec_object_geometry_version_container \
	aec_openfiller \
	aec_opening \
	aec_openingbase \
	aec_point \
	aec_polygon \
	aec_polygon_style \
	aec_profile_def \
	aec_property_set_def \
	aec_prop_set_override_container \
	aec_railing \
	aec_railing_style \
	aec_ref_doc \
	aec_roof \
	aec_roofslab \
	aec_roofslabedge_style \
	aec_roofslab_style \
	aec_schedule_data_format \
	aec_schedule_table \
	aec_schedule_table_style \
	aec_slab \
	aec_slabbase \
	aec_slabedge_style \
	aec_slab_style \
	aec_slice \
	aec_space \
	aec_space_boundary \
	aec_space_styles \
	aec_stair \
	aec_stair_style \
	aec_stair_winder_style \
	aec_stair_winder_type \
	aec_stair_winder_type_balanced \
	aec_stair_winder_type_manual \
	aec_stair_winder_type_single_point \
	aec_stdsize_openings \
	aec_text_note \
	aec_vars \
	aec_vars_archbase \
	aec_vars_dwg_setup \
	aec_vars_munich \
	aec_vars_structurebase \
	aec_volume_layout_tool \
	aec_wall \
	aec_wallmod_style \
	aec_wall_style \
	aec_window \
	aec_window_assembly \
	aec_window_assembly_style \
	aec_window_style \
	aec_zone

testobjects += $(testdebug)
endif

check_minimal = \
	bits_test$(EXEEXT) \
	common_test$(EXEEXT) \
	geom_test$(EXEEXT) \
	hash_test$(EXEEXT) \
	dynapi_test$(EXEEXT) \
	dxf_test$(EXEEXT)
if USE_WRITE
check_minimal += add_test$(EXEEXT)
endif
if !HAVE_MINGW
check_minimal += decode_test$(EXEEXT)
if USE_WRITE
check_minimal += encode_test$(EXEEXT)
check_minimal += encode_r2007_test$(EXEEXT)
endif
endif

if CHECK_LESS
check_PROGRAMS = $(check_minimal)
else
check_PROGRAMS = $(check_minimal) $(testobjects)
endif

check-prep: $(check_PROGRAMS)
list:
	echo $(testobjects) dynapi_test

#dynapi_test.c: $(srcdir)/dynapi_test.c.in \
#		$(top_srcdir)/include/dwg.h \
#	        $(top_srcdir)/src/gen-dynapi.pl
#	echo make regen-dynapi might be needed

.c.i:
	$(AM_V_CC)depbase=`echo $@ | sed 's|[^/]*$$|$(DEPDIR)/&|;s|\.o$$||'`;\
	$(COMPILE) -E -o $@ $<

TESTS = $(check_PROGRAMS)
if HAVE_PERL
TESTS += check-objects.pl
endif
TESTS_ENVIRONMENT = \
  @AM_TESTS_ENVIRONMENT@ \
  top_srcdir="$(top_srcdir)"

check-minimal: $(check_minimal)
	$(MAKE) check check_PROGRAMS="$(check_minimal)"
check-debug: $(testdebug)
	$(MAKE) check check_PROGRAMS="$(testdebug)"

bits_test.cbmc: bits_test.c $(top_srcdir)/src/bits.c
	cbmc -I. -I$(top_srcdir)/include -I/opt/local/include \
	     bits_test.c $(top_srcdir)/src/bits.c \
	     --unwind 6  --cover decision > $@

CLEANFILES = *.o
MAINTAINERCLEANFILES  = *_flymake.[ch] *~ *.i

update-ignorance:
	printf '/%s\n' $(check_PROGRAMS) > $(srcdir)/.gitignore

EXTRA_DIST = \
	tests_common.h \
	tests_common.c \
	dynapi_test.c.in \
	dynapi_test.c \
	check-objects.pl

@VALGRIND_CHECK_RULES@
VALGRIND_SUPPRESSIONS_FILE = @VALGRIND_SUPPRESSIONS_FILE@
VALGRIND_SUPPRESSIONS = @VALGRIND_SUPPRESSIONS@

# emacs flymake-mode
check-syntax:
	test -n "$(CHK_SOURCES)" && \
	  $(COMPILE) -o /dev/null -S $(CHK_SOURCES)
.PHONY: check-syntax

if ENABLE_GCOV
AM_CFLAGS += @GCOV_CFLAGS@
LIBS      += @GCOV_LIBS@
gcov: $(check_PROGRAMS) check
	-test -f gcov.log && rm gcov.log
	$(GCOV) -lp *.gcno | tee -a $(builddir)/gcov.log

CLEANFILES  += *.gcov *.gcno *.gcda gcov.log
endif
