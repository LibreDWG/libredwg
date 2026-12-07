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
 * classes.c: map type to name. classify into unstable, debugging and
 * unhandled. written by Reini Urban
 */

#include "config.h"
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "common.h"
#include "dwg.h"
#include "classes.h"
#include "dynapi.h"
#include "dec_macros.h"
#include "encode.h"
#define DWG_LOGLEVEL loglevel
#include "logging.h"

// Now with direct O[1] access by type.
static const char *const _dwg_type_names_fixed[] = {
  "UNUSED",             /* DWG_TYPE_UNUSED 0x00 */
  "TEXT",               /* DWG_TYPE_TEXT 0x01 */
  "ATTRIB",             /* DWG_TYPE_ATTRIB 0x02 */
  "ATTDEF",             /* DWG_TYPE_ATTDEF 0x03 */
  "BLOCK",              /* DWG_TYPE_BLOCK 0x04 */
  "ENDBLK",             /* DWG_TYPE_ENDBLK 0x05 */
  "SEQEND",             /* DWG_TYPE_SEQEND 0x06 */
  "INSERT",             /* DWG_TYPE_INSERT 0x07 */
  "MINSERT",            /* DWG_TYPE_MINSERT 0x08 */
  NULL,                 /* DWG_TYPE_<UNKNOWN> = 0x09, */
  "VERTEX_2D",          /* DWG_TYPE_VERTEX_2D 0x0a */
  "VERTEX_3D",          /* DWG_TYPE_VERTEX_3D 0x0b */
  "VERTEX_MESH",        /* DWG_TYPE_VERTEX_MESH 0x0c */
  "VERTEX_PFACE",       /* DWG_TYPE_VERTEX_PFACE 0x0d */
  "VERTEX_PFACE_FACE",  /* DWG_TYPE_VERTEX_PFACE_FACE 0x0e */
  "POLYLINE_2D",        /* DWG_TYPE_POLYLINE_2D 0x0f */
  "POLYLINE_3D",        /* DWG_TYPE_POLYLINE_3D 0x10 */
  "ARC",                /* DWG_TYPE_ARC 0x11 */
  "CIRCLE",             /* DWG_TYPE_CIRCLE 0x12 */
  "LINE",               /* DWG_TYPE_LINE 0x13 */
  "DIMENSION_ORDINATE", /* DWG_TYPE_DIMENSION_ORDINATE 0x14 */
  "DIMENSION_LINEAR",   /* DWG_TYPE_DIMENSION_LINEAR 0x15 */
  "DIMENSION_ALIGNED",  /* DWG_TYPE_DIMENSION_ALIGNED 0x16 */
  "DIMENSION_ANG3PT",   /* DWG_TYPE_DIMENSION_ANG3PT 0x17 */
  "DIMENSION_ANG2LN",   /* DWG_TYPE_DIMENSION_ANG2LN 0x18 */
  "DIMENSION_RADIUS",   /* DWG_TYPE_DIMENSION_RADIUS 0x19 */
  "DIMENSION_DIAMETER", /* DWG_TYPE_DIMENSION_DIAMETER 0x1A */
  "POINT",              /* DWG_TYPE_POINT 0x1b */
  "3DFACE",             /* DWG_TYPE__3DFACE 0x1c */
  "POLYLINE_PFACE",     /* DWG_TYPE_POLYLINE_PFACE 0x1d */
  "POLYLINE_MESH",      /* DWG_TYPE_POLYLINE_MESH 0x1e */
  "SOLID",              /* DWG_TYPE_SOLID 0x1f */
  "TRACE",              /* DWG_TYPE_TRACE 0x20 */
  "SHAPE",              /* DWG_TYPE_SHAPE 0x21 */
  "VIEWPORT",           /* DWG_TYPE_VIEWPORT 0x22 */
  "ELLIPSE",            /* DWG_TYPE_ELLIPSE 0x23 */
  "SPLINE",             /* DWG_TYPE_SPLINE 0x24 */
  "REGION",             /* DWG_TYPE_REGION 0x25 */
  "3DSOLID",            /* DWG_TYPE__3DSOLID 0x26 */
  "BODY",               /* DWG_TYPE_BODY 0x27 */
  "RAY",                /* DWG_TYPE_RAY 0x28 */
  "XLINE",              /* DWG_TYPE_XLINE 0x29 */
  "DICTIONARY",         /* DWG_TYPE_DICTIONARY 0x2a */
  "OLEFRAME",           /* DWG_TYPE_OLEFRAME = 0x2b */
  "MTEXT",              /* DWG_TYPE_MTEXT = 0x2c */
  "LEADER",             /* DWG_TYPE_LEADER = 0x2d */
  "TOLERANCE",          /* DWG_TYPE_TOLERANCE = 0x2e */
  "MLINE",              /* DWG_TYPE_MLINE 0x2f */
  "BLOCK_CONTROL",      /* DWG_TYPE_BLOCK_CONTROL 0x30 */
  "BLOCK_HEADER",       /* DWG_TYPE_BLOCK_HEADER 0x31 */
  "LAYER_CONTROL",      /* DWG_TYPE_LAYER_CONTROL 0x32 */
  "LAYER",              /* DWG_TYPE_LAYER 0x33 */
  "STYLE_CONTROL",      /* DWG_TYPE_STYLE_CONTROL 0x34 */
  "STYLE",              /* DWG_TYPE_STYLE 0x35 */
  NULL,                 /* DWG_TYPE_<UNKNOWN> = 0x36, */
  NULL,                 /* DWG_TYPE_<UNKNOWN> = 0x37, */
  "LTYPE_CONTROL",      /* DWG_TYPE_LTYPE_CONTROL 0x38 */
  "LTYPE",              /* DWG_TYPE_LTYPE 0x39 */
  NULL,                 /* DWG_TYPE_<UNKNOWN> = 0x3a, */
  NULL,                 /* DWG_TYPE_<UNKNOWN> = 0x3b, */
  "VIEW_CONTROL",       /* DWG_TYPE_VIEW_CONTROL 0x3c */
  "VIEW",               /* DWG_TYPE_VIEW 0x3d */
  "UCS_CONTROL",        /* DWG_TYPE_UCS_CONTROL 0x3e */
  "UCS",                /* DWG_TYPE_UCS 0x3f */
  "VPORT_CONTROL",      /* DWG_TYPE_VPORT_CONTROL 0x40 */
  "VPORT",              /* DWG_TYPE_VPORT 0x41 */
  "APPID_CONTROL",      /* DWG_TYPE_APPID_CONTROL 0x42 */
  "APPID",              /* DWG_TYPE_APPID 0x43 */
  "DIMSTYLE_CONTROL",   /* DWG_TYPE_DIMSTYLE_CONTROL 0x44 */
  "DIMSTYLE",           /* DWG_TYPE_DIMSTYLE 0x45 */
  "VX_CONTROL",         /* DWG_TYPE_VX_CONTROL 0x46 */
  "VX_TABLE_RECORD",    /* DWG_TYPE_VX_TABLE_RECORD 0x47 */
  "GROUP",              /* DWG_TYPE_GROUP 0x48 */
  "MLINESTYLE",         /* DWG_TYPE_MLINESTYLE 0x49 */
  "OLE2FRAME",          /* DWG_TYPE_OLE2FRAME 0x4a */
  "DUMMY",              /* DWG_TYPE_DUMMY 0x4b */
  "LONG_TRANSACTION",   /* DWG_TYPE_LONG_TRANSACTION 0x4c */
  "LWPOLYLINE",         /* DWG_TYPE_LWPOLYLINE 0x4d */
  "HATCH",              /* DWG_TYPE_HATCH 0x4e */
  "XRECORD",            /* DWG_TYPE_XRECORD 0x4f */
  "PLACEHOLDER",        /* DWG_TYPE_PLACEHOLDER 0x50 */
  "VBA_PROJECT",        /* DWG_TYPE_VBA_PROJECT 0x51 */
  "LAYOUT",             /* DWG_TYPE_LAYOUT 0x52 */
};

//  "PROXY_ENTITY" 0x1f2 498
//  "PROXY_OBJECT" 0x1f3 499

// Auto-generated array of names starting at index 500, with direct access by
// fixedtype.
static const char *const _dwg_type_names_variable[] = {
  /* Start auto-generated variable. Do not modify */
  // clang-format: off
  "ACDSRECORD",                                               /* 500 */
  "ACDMBODYINSTANCEDATA",                                     /* 501 */
  "ACDMDISPLAYATTRIBS",                                       /* 502 */
  "ACDMPARTVIEWDATA",                                         /* 503 */
  "ACDMVIEWGEOM",                                             /* 504 */
  "ACDMVWEDARC",                                              /* 505 */
  "ACDMVWEDCIRC",                                             /* 506 */
  "ACDMVWEDELLIPSE",                                          /* 507 */
  "ACDMVWEDLINE",                                             /* 508 */
  "ACDMVWEDSPLINE",                                           /* 509 */
  "ACDSSCHEMA",                                               /* 510 */
  "ACIDBLOCKREFERENCE",                                       /* 511 */
  "ACIDCOMPLEXENTITY",                                        /* 512 */
  "ACIDINTERNALVERSION",                                      /* 513 */
  "ACIDMAPPINGS",                                             /* 514 */
  "ACIDOBJECTTONOTIFY",                                       /* 515 */
  "ACIDSTREAM",                                               /* 516 */
  "ACIDVERSION",                                              /* 517 */
  "ACMECOMMANDHISTORY",                                       /* 518 */
  "ACMESCOPE",                                                /* 519 */
  "ACMESTATEMGR",                                             /* 520 */
  "ACRFVPORTINSADJ",                                          /* 521 */
  "ACSH_BOOLEAN_CLASS",                                       /* 522 */
  "ACSH_BOX_CLASS",                                           /* 523 */
  "ACSH_BREP_CLASS",                                          /* 524 */
  "ACSH_CHAMFER_CLASS",                                       /* 525 */
  "ACSH_CONE_CLASS",                                          /* 526 */
  "ACSH_CYLINDER_CLASS",                                      /* 527 */
  "ACSH_EXTRUSION_CLASS",                                     /* 528 */
  "ACSH_FILLET_CLASS",                                        /* 529 */
  "ACSH_HISTORY_CLASS",                                       /* 530 */
  "ACSH_LOFT_CLASS",                                          /* 531 */
  "ACSH_PYRAMID_CLASS",                                       /* 532 */
  "ACSH_REVOLVE_CLASS",                                       /* 533 */
  "ACSH_SPHERE_CLASS",                                        /* 534 */
  "ACSH_SUBENT_COLOR_CLASS",                                  /* 535 */
  "ACSH_SWEEP_CLASS",                                         /* 536 */
  "ACSH_TORUS_CLASS",                                         /* 537 */
  "ACSH_WEDGE_CLASS",                                         /* 538 */
  "ALDIMOBJECTCONTEXTDATA",                                   /* 539 */
  "ALIGNMENTPARAMETERENTITY",                                 /* 540 */
  "AM_VIEW_DISPLAY",                                          /* 541 */
  "AM_VIEW_SELECT_FILTER",                                    /* 542 */
  "AM_VWNOTEADAPTER",                                         /* 543 */
  "ANGDIMOBJECTCONTEXTDATA",                                  /* 544 */
  "ANNOTSCALEOBJECTCONTEXTDATA",                              /* 545 */
  "ARCALIGNEDTEXT",                                           /* 546 */
  "ARC_DIMENSION",                                            /* 547 */
  "ASSOC2DCONSTRAINTGROUP",                                   /* 548 */
  "ASSOC3POINTANGULARDIMACTIONBODY",                          /* 549 */
  "ASSOCACTION",                                              /* 550 */
  "ASSOCACTIONPARAM",                                         /* 551 */
  "ASSOCALIGNEDDIMACTIONBODY",                                /* 552 */
  "ASSOCARRAYACTIONBODY",                                     /* 553 */
  "ASSOCARRAYMODIFYACTIONBODY",                               /* 554 */
  "ASSOCARRAYMODIFYPARAMETERS",                               /* 555 */
  "ASSOCARRAYPATHPARAMETERS",                                 /* 556 */
  "ASSOCARRAYPOLARPARAMETERS",                                /* 557 */
  "ASSOCARRAYRECTANGULARPARAMETERS",                          /* 558 */
  "ASSOCASMBODYACTIONPARAM",                                  /* 559 */
  "ASSOCBALLOONACTIONBODY",                                   /* 560 */
  "ASSOCBENDIDACTIONBODY",                                    /* 561 */
  "ASSOCBENDNODEACTIONBODY",                                  /* 562 */
  "ASSOCBENDTABLEACTIONBODY",                                 /* 563 */
  "ASSOCBLENDSURFACEACTIONBODY",                              /* 564 */
  "ASSOCCOMPOUNDACTIONPARAM",                                 /* 565 */
  "ASSOCDEPENDENCY",                                          /* 566 */
  "ASSOCDIMDEPENDENCYBODY",                                   /* 567 */
  "ASSOCEDGEACTIONPARAM",                                     /* 568 */
  "ASSOCEDGECHAMFERACTIONBODY",                               /* 569 */
  "ASSOCEDGEFILLETACTIONBODY",                                /* 570 */
  "ASSOCEXTENDSURFACEACTIONBODY",                             /* 571 */
  "ASSOCEXTRUDEDSURFACEACTIONBODY",                           /* 572 */
  "ASSOCFACEACTIONPARAM",                                     /* 573 */
  "ASSOCFDMLEADERACTIONBODY",                                 /* 574 */
  "ASSOCFILLETSURFACEACTIONBODY",                             /* 575 */
  "ASSOCGEOMDEPENDENCY",                                      /* 576 */
  "ASSOCLOFTEDSURFACEACTIONBODY",                             /* 577 */
  "ASSOCMLEADERACTIONBODY",                                   /* 578 */
  "ASSOCNETWORK",                                             /* 579 */
  "ASSOCNETWORKSURFACEACTIONBODY",                            /* 580 */
  "ASSOCOBJECTACTIONPARAM",                                   /* 581 */
  "ASSOCOFFSETSURFACEACTIONBODY",                             /* 582 */
  "ASSOCORDINATEDIMACTIONBODY",                               /* 583 */
  "ASSOCOSNAPPOINTREFACTIONPARAM",                            /* 584 */
  "ASSOCPARTSLISTACTIONBODY",                                 /* 585 */
  "ASSOCPATCHSURFACEACTIONBODY",                              /* 586 */
  "ASSOCPATHACTIONPARAM",                                     /* 587 */
  "ASSOCPERSSUBENTMANAGER",                                   /* 588 */
  "ASSOCPLANESURFACEACTIONBODY",                              /* 589 */
  "ASSOCPOINTREFACTIONPARAM",                                 /* 590 */
  "ASSOCREFTABLEACTIONBODY",                                  /* 591 */
  "ASSOCRESTOREENTITYSTATEACTIONBODY",                        /* 592 */
  "ASSOCREVOLVEDSURFACEACTIONBODY",                           /* 593 */
  "ASSOCROTATEDDIMACTIONBODY",                                /* 594 */
  "ASSOCSWEPTSURFACEACTIONBODY",                              /* 595 */
  "ASSOCTRIMSURFACEACTIONBODY",                               /* 596 */
  "ASSOCVALUEDEPENDENCY",                                     /* 597 */
  "ASSOCVARIABLE",                                            /* 598 */
  "ASSOCVERTEXACTIONPARAM",                                   /* 599 */
  "ASSOCVIEWBORDERACTIONPARAM",                               /* 600 */
  "ASSOCVIEWLABELACTIONPARAM",                                /* 601 */
  "ASSOCVIEWREPACTIONBODY",                                   /* 602 */
  "ASSOCVIEWREPACTIONPARAM",                                  /* 603 */
  "ASSOCVIEWREPHATCHACTIONPARAM",                             /* 604 */
  "ASSOCVIEWREPHATCHMANAGER",                                 /* 605 */
  "ASSOCVIEWSTYLEACTIONPARAM",                                /* 606 */
  "ASSOCVIEWSYMBOLACTIONPARAM",                               /* 607 */
  "BASEPOINTPARAMETERENTITY",                                 /* 608 */
  "BLKREFOBJECTCONTEXTDATA",                                  /* 609 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 610 */
  "BLOCKALIGNMENTGRIP",                                       /* 611 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 612 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 613 */
  "BLOCKARRAYACTION",                                         /* 614 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 615 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 616 */
  "BLOCKFLIPACTION",                                          /* 617 */
  "BLOCKFLIPGRIP",                                            /* 618 */
  "BLOCKFLIPPARAMETER",                                       /* 619 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 620 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 621 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 622 */
  "BLOCKLINEARGRIP",                                          /* 623 */
  "BLOCKLINEARPARAMETER",                                     /* 624 */
  "BLOCKLOOKUPACTION",                                        /* 625 */
  "BLOCKLOOKUPGRIP",                                          /* 626 */
  "BLOCKLOOKUPPARAMETER",                                     /* 627 */
  "BLOCKMOVEACTION",                                          /* 628 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 629 */
  "BLOCKPOINTPARAMETER",                                      /* 630 */
  "BLOCKPOLARGRIP",                                           /* 631 */
  "BLOCKPOLARPARAMETER",                                      /* 632 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 633 */
  "BLOCKPROPERTIESTABLE",                                     /* 634 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 635 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 636 */
  "BLOCKREPRESENTATION",                                      /* 637 */
  "BLOCKROTATEACTION",                                        /* 638 */
  "BLOCKROTATIONGRIP",                                        /* 639 */
  "BLOCKROTATIONPARAMETER",                                   /* 640 */
  "BLOCKSCALEACTION",                                         /* 641 */
  "BLOCKSTRETCHACTION",                                       /* 642 */
  "BLOCKUSERPARAMETER",                                       /* 643 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 644 */
  "BLOCKVISIBILITYGRIP",                                      /* 645 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 646 */
  "BLOCKXYGRIP",                                              /* 647 */
  "BLOCKXYPARAMETER",                                         /* 648 */
  "CAMERA",                                                   /* 649 */
  "CELLSTYLEMAP",                                             /* 650 */
  "CENTERLINEACTIONBODY",                                     /* 651 */
  "CENTERMARKACTIONBODY",                                     /* 652 */
  "CENTERMARKPATTERNACTIONBODY",                              /* 653 */
  "CONTEXTDATAMANAGER",                                       /* 654 */
  "CSACDOCUMENTOPTIONS",                                      /* 655 */
  "CURVEPATH",                                                /* 656 */
  "DATALINK",                                                 /* 657 */
  "DATATABLE",                                                /* 658 */
  "DBCOLOR",                                                  /* 659 */
  "DETAILVIEWSTYLE",                                          /* 660 */
  "DGNDEFINITION",                                            /* 661 */
  "DGNUNDERLAY",                                              /* 662 */
  "DICTIONARYVAR",                                            /* 663 */
  "DICTIONARYWDFLT",                                          /* 664 */
  "DIMASSOC",                                                 /* 665 */
  "DMDIMOBJECTCONTEXTDATA",                                   /* 666 */
  "DRAWINGVIEW",                                              /* 667 */
  "DWFDEFINITION",                                            /* 668 */
  "DWFUNDERLAY",                                              /* 669 */
  "DYNAMICBLOCKPROXYNODE",                                    /* 670 */
  "DYNAMICBLOCKPURGEPREVENTER",                               /* 671 */
  "EDGEEXTENSIONACTIONBODY",                                  /* 672 */
  "EVALUATION_GRAPH",                                         /* 673 */
  "EXTRUDEDSURFACE",                                          /* 674 */
  "FCFOBJECTCONTEXTDATA",                                     /* 675 */
  "FIELD",                                                    /* 676 */
  "FIELDLIST",                                                /* 677 */
  "FLIPPARAMETERENTITY",                                      /* 678 */
  "FLIPACTIONENTITY",                                         /* 679 */
  "FUSIONBULLETIN",                                           /* 680 */
  "GEODATA",                                                  /* 681 */
  "GEOMAPIMAGE",                                              /* 682 */
  "GEOPOSITIONMARKER",                                        /* 683 */
  "GRADIENT_BACKGROUND",                                      /* 684 */
  "GROUND_PLANE_BACKGROUND",                                  /* 685 */
  "HELIX",                                                    /* 686 */
  "IBL_BACKGROUND",                                           /* 687 */
  "IDBUFFER",                                                 /* 688 */
  "IMAGE",                                                    /* 689 */
  "IMAGEDEF",                                                 /* 690 */
  "IMAGEDEF_REACTOR",                                         /* 691 */
  "IMAGE_BACKGROUND",                                         /* 692 */
  "IM_STATIC_MAN",                                            /* 693 */
  "INDEX",                                                    /* 694 */
  "LARGE_RADIAL_DIMENSION",                                   /* 695 */
  "LAYER_FILTER",                                             /* 696 */
  "LAYER_INDEX",                                              /* 697 */
  "LAYOUTPRINTCONFIG",                                        /* 698 */
  "LEADEROBJECTCONTEXTDATA",                                  /* 699 */
  "LIGHT",                                                    /* 700 */
  "LIGHTLIST",                                                /* 701 */
  "LINEARPARAMETERENTITY",                                    /* 702 */
  "LOFTEDSURFACE",                                            /* 703 */
  "LSCOMPOUNDCOMPONENT",                                      /* 704 */
  "LSDEFINITION",                                             /* 705 */
  "LSINTERNALCOMPONENT",                                      /* 706 */
  "LSPOINTCOMPONENT",                                         /* 707 */
  "LSSTROKEPATTERNCOMPONENT",                                 /* 708 */
  "LSSYMBOLCOMPONENT",                                        /* 709 */
  "MATERIAL",                                                 /* 710 */
  "MENTALRAYRENDERSETTINGS",                                  /* 711 */
  "MESH",                                                     /* 712 */
  "MLEADEROBJECTCONTEXTDATA",                                 /* 713 */
  "MLEADERSTYLE",                                             /* 714 */
  "MOVEACTIONENTITY",                                         /* 715 */
  "MOTIONPATH",                                               /* 716 */
  "MPOLYGON",                                                 /* 717 */
  "MTEXTATTRIBUTEOBJECTCONTEXTDATA",                          /* 718 */
  "MTEXTOBJECTCONTEXTDATA",                                   /* 719 */
  "MULTILEADER",                                              /* 720 */
  "NAVISWORKSMODEL",                                          /* 721 */
  "NAVISWORKSMODELDEF",                                       /* 722 */
  "NOTETEMPLATEDATA",                                         /* 723 */
  "NPOCOLLECTION",                                            /* 724 */
  "NURBSURFACE",                                              /* 725 */
  "OBJECT_PTR",                                               /* 726 */
  "ORDDIMOBJECTCONTEXTDATA",                                  /* 727 */
  "PARTIAL_VIEWING_INDEX",                                    /* 728 */
  "PDFDEFINITION",                                            /* 729 */
  "PDFUNDERLAY",                                              /* 730 */
  "PERSUBENTMGR",                                             /* 731 */
  "PLANESURFACE",                                             /* 732 */
  "PLOTSETTINGS",                                             /* 733 */
  "POINTCLOUD",                                               /* 734 */
  "POINTCLOUDCOLORMAP",                                       /* 735 */
  "POINTCLOUDDEF",                                            /* 736 */
  "POINTCLOUDDEFEX",                                          /* 737 */
  "POINTCLOUDDEF_REACTOR",                                    /* 738 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 739 */
  "POINTCLOUDEX",                                             /* 740 */
  "POINTPARAMETERENTITY",                                     /* 741 */
  "POINTPATH",                                                /* 742 */
  "POLARGRIPENTITY",                                          /* 743 */
  "RADIMLGOBJECTCONTEXTDATA",                                 /* 744 */
  "RADIMOBJECTCONTEXTDATA",                                   /* 745 */
  "RAPIDRTRENDERSETTINGS",                                    /* 746 */
  "RASTERVARIABLES",                                          /* 747 */
  "REDIRECTIONSSTREAM",                                       /* 748 */
  "REFERENCEDATA",                                            /* 749 */
  "RENDERENTRY",                                              /* 750 */
  "RENDERENVIRONMENT",                                        /* 751 */
  "RENDERGLOBAL",                                             /* 752 */
  "RENDERSETTINGS",                                           /* 753 */
  "REVOLVEDSURFACE",                                          /* 754 */
  "ROTATIONPARAMETERENTITY",                                  /* 755 */
  "ROTATEACTIONENTITY",                                       /* 756 */
  "RTEXT",                                                    /* 757 */
  "SCALE",                                                    /* 758 */
  "SCALEACTIONENTITY",                                        /* 759 */
  "SECTIONOBJECT",                                            /* 760 */
  "SECTIONVIEWSTYLE",                                         /* 761 */
  "SECTION_MANAGER",                                          /* 762 */
  "SECTION_SETTINGS",                                         /* 763 */
  "SKYLIGHT_BACKGROUND",                                      /* 764 */
  "SMARTCENTERACTIONBODY",                                    /* 765 */
  "SMARTCENTERACTIONBODYBASE",                                /* 766 */
  "SOLID_BACKGROUND",                                         /* 767 */
  "SORTENTSTABLE",                                            /* 768 */
  "SPATIAL_FILTER",                                           /* 769 */
  "SPATIAL_INDEX",                                            /* 770 */
  "STRETCHACTIONENTITY",                                      /* 771 */
  "SUN",                                                      /* 772 */
  "SUNSTUDY",                                                 /* 773 */
  "SWEPTSURFACE",                                             /* 774 */
  "SYMODELSPACEVIEWSELSET",                                   /* 775 */
  "SYNERGYBULLETIN",                                          /* 776 */
  "SYNERGYMAPPINGS",                                          /* 777 */
  "SYSTEM_VAR_BASE",                                          /* 778 */
  "TABLE",                                                    /* 779 */
  "TABLECONTENT",                                             /* 780 */
  "TABLEGEOMETRY",                                            /* 781 */
  "TABLESTYLE",                                               /* 782 */
  "TEXTOBJECTCONTEXTDATA",                                    /* 783 */
  "TVDEVICEPROPERTIES",                                       /* 784 */
  "VIEWREPCUTDEFINITION",                                     /* 785 */
  "VIEWREPDETAILDEFINITION",                                  /* 786 */
  "VIEWREPFUSIONSOURCE",                                      /* 787 */
  "VIEWREPIMAGE",                                             /* 788 */
  "VIEWREPINVENTORSOURCE",                                    /* 789 */
  "VIEWREPMODELPLANEDEF",                                     /* 790 */
  "VIEWREPMODELSPACESOURCE",                                  /* 791 */
  "VIEWREPORIENTATION",                                       /* 792 */
  "VIEWREPORIENTATIONDEF",                                    /* 793 */
  "VIEWREPPROJECTIONDEF",                                     /* 794 */
  "VIEWREPSECTIONDEFINITION",                                 /* 795 */
  "VIEWREPSOURCE",                                            /* 796 */
  "VIEWREPSOURCEMGR",                                         /* 797 */
  "VIEWREPSTANDARD",                                          /* 798 */
  "VISIBILITYGRIPENTITY",                                     /* 799 */
  "VISIBILITYPARAMETERENTITY",                                /* 800 */
  "VISUALSTYLE",                                              /* 801 */
  "WIPEOUT",                                                  /* 802 */
  "WIPEOUTVARIABLES",                                         /* 803 */
  "XREFPANELOBJECT",                                          /* 804 */
  "XYPARAMETERENTITY",                                        /* 805 */
  "BREAKDATA",                                                /* 806 */
  "BREAKPOINTREF",                                            /* 807 */
  "FLIPGRIPENTITY",                                           /* 808 */
  "LINEARGRIPENTITY",                                         /* 809 */
  "ROTATIONGRIPENTITY",                                       /* 810 */
  "XYGRIPENTITY",                                             /* 811 */
  "3DLINE",                                                   /* 812 */
  "REPEAT",                                                   /* 813 */
  "ENDREP",                                                   /* 814 */
  "JUMP",                                                     /* 815 */
  "LOAD",                                                     /* 816 */
  "ABSHDRAWINGSETTINGS",                                      /* 817 */
  "ACAECUSTOBJ",                                              /* 818 */
  "ACAEEEMGROBJ",                                             /* 819 */
  "ACAMCOMP",                                                 /* 820 */
  "ACAMCOMPDEF",                                              /* 821 */
  "ACAMCOMPDEFMGR",                                           /* 822 */
  "ACAMCOMPENT",                                              /* 823 */
  "ACAMCOMPENTCLONE",                                         /* 824 */
  "ACAMCONTEXT",                                              /* 825 */
  "ACAMCONTEXTMODELER",                                       /* 826 */
  "ACAMGBOMSTANDARDANSI",                                     /* 827 */
  "ACAMGBOMSTANDARDBSI",                                      /* 828 */
  "ACAMGBOMSTANDARDCSN",                                      /* 829 */
  "ACAMGBOMSTANDARDDIN",                                      /* 830 */
  "ACAMGBOMSTANDARDGB",                                       /* 831 */
  "ACAMGBOMSTANDARDGOST",                                     /* 832 */
  "ACAMGBOMSTANDARDISO",                                      /* 833 */
  "ACAMGBOMSTANDARDJIS",                                      /* 834 */
  "ACAMGDIMSTD",                                              /* 835 */
  "ACAMGFILTERDAT",                                           /* 836 */
  "ACAMGFILTEREDHOLECHART",                                   /* 837 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 838 */
  "ACAMGHOLECHARTORIGIN",                                     /* 839 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 840 */
  "ACAMGHOLECHARTPOINT",                                      /* 841 */
  "ACAMGHOLECHARTSTANDARDANSI",                               /* 842 */
  "ACAMGHOLECHARTSTANDARDBSI",                                /* 843 */
  "ACAMGHOLECHARTSTANDARDCSN",                                /* 844 */
  "ACAMGHOLECHARTSTANDARDDIN",                                /* 845 */
  "ACAMGHOLECHARTSTANDARDGB",                                 /* 846 */
  "ACAMGHOLECHARTSTANDARDGOST",                               /* 847 */
  "ACAMGHOLECHARTSTANDARDISO",                                /* 848 */
  "ACAMGHOLECHARTSTANDARDJIS",                                /* 849 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 850 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 851 */
  "ACAMGHOLECHARTSTDISO",                                     /* 852 */
  "ACAMGLAYSTD",                                              /* 853 */
  "ACAMGRCOMPDEF",                                            /* 854 */
  "ACAMGRCOMPDEFSET",                                         /* 855 */
  "ACAMGTITLESTD",                                            /* 856 */
  "ACAMMVDBACKUPOBJECT",                                      /* 857 */
  "ACAMPROJECT",                                              /* 858 */
  "ACAMSHAFTCOMPDEF",                                         /* 859 */
  "ACAMSTDPCOMPDEF",                                          /* 860 */
  "ACAMWBLOCKTEMPENTS",                                       /* 861 */
  "ACARRAYJIGENTITY",                                         /* 862 */
  "ACCMCONTEXT",                                              /* 863 */
  "ACDBCIRCARCRES",                                           /* 864 */
  "ACDBCYLINDERRES",                                          /* 865 */
  "ACDBDATTGTRES",                                            /* 866 */
  "ACDBDIMENSIONRES",                                         /* 867 */
  "ACDBELLIPSERES",                                           /* 868 */
  "ACDBENTITYCACHE",                                          /* 869 */
  "ACDBFCFRES",                                               /* 870 */
  "ACDBLINERES",                                              /* 871 */
  "ACDBNURBCURVERES",                                         /* 872 */
  "ACDBOPPOLYLINERES",                                        /* 873 */
  "ACDBPOINTRES",                                             /* 874 */
  "ACDBPOLYLINERES",                                          /* 875 */
  "ACDBRESOBJECT",                                            /* 876 */
  "ACDBSOLCIRCARCRES",                                        /* 877 */
  "ACDBSOLELLIPEDGERES",                                      /* 878 */
  "ACDBSOLLINEDGRES",                                         /* 879 */
  "ACDBSOLPLANERES",                                          /* 880 */
  "ACDBSOLSPLINEEDGERES",                                     /* 881 */
  "ACDBSTDPARTRES_ARC",                                       /* 882 */
  "ACDBSTDPARTRES_LINE",                                      /* 883 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 884 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 885 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 886 */
  "ACGREFACADMASTER",                                         /* 887 */
  "ACGREFMASTER",                                             /* 888 */
  "ACIDVIEWARC",                                              /* 889 */
  "ACIDVIEWCIRCLE",                                           /* 890 */
  "ACIDVIEWELLIPSE",                                          /* 891 */
  "ACIDVIEWLINE",                                             /* 892 */
  "ACIDVIEWSPLINE",                                           /* 893 */
  "ACIMDBLSTATICVAR",                                         /* 894 */
  "ACIMINTSTATICVAR",                                         /* 895 */
  "ACIMINTSYSVAR",                                            /* 896 */
  "ACIMREALSYSVAR",                                           /* 897 */
  "ACIMSTATICVAR",                                            /* 898 */
  "ACIMSTRSTATICVAR",                                         /* 899 */
  "ACIMSTRSYSVAR",                                            /* 900 */
  "ACIMSYSVARMAN",                                            /* 901 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 902 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 903 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 904 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 905 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 906 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 907 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 908 */
  "ACMAPLEGENDDBOBJECT",                                      /* 909 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 910 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 911 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 912 */
  "ACMBALLOON",                                               /* 913 */
  "ACMBOM",                                                   /* 914 */
  "ACMBOMROW",                                                /* 915 */
  "ACMBOMROWSTRUCT",                                          /* 916 */
  "ACMBOMSTANDARDANSI",                                       /* 917 */
  "ACMBOMSTANDARDCSN",                                        /* 918 */
  "ACMBOMSTANDARDDIN",                                        /* 919 */
  "ACMBOMSTANDARDISO",                                        /* 920 */
  "ACMCENTERLINESTANDARDANSI",                                /* 921 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 922 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 923 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 924 */
  "ACMCENTERLINESTANDARDGB",                                  /* 925 */
  "ACMCENTERLINESTANDARDISO",                                 /* 926 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 927 */
  "ACMDATADICTIONARY",                                        /* 928 */
  "ACMDATAENTRY",                                             /* 929 */
  "ACMDATAENTRYBLOCK",                                        /* 930 */
  "ACMDATAENTRYPART",                                         /* 931 */
  "ACMDATUMID",                                               /* 932 */
  "ACMDATUMSTANDARDANSI",                                     /* 933 */
  "ACMDATUMSTANDARDBSI",                                      /* 934 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 935 */
  "ACMDATUMSTANDARDCSN",                                      /* 936 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 937 */
  "ACMDATUMSTANDARDDIN",                                      /* 938 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 939 */
  "ACMDATUMSTANDARDGB",                                       /* 940 */
  "ACMDATUMSTANDARDGOST",                                     /* 941 */
  "ACMDATUMSTANDARDISO",                                      /* 942 */
  "ACMDATUMSTANDARDISO2012",                                  /* 943 */
  "ACMDATUMSTANDARDJIS",                                      /* 944 */
  "ACMDATUMTARGET",                                           /* 945 */
  "ACMDETAILSTANDARDANSI",                                    /* 946 */
  "ACMDETAILSTANDARDBSI",                                     /* 947 */
  "ACMDETAILSTANDARDCSN",                                     /* 948 */
  "ACMDETAILSTANDARDCUSTOM",                                  /* 949 */
  "ACMDETAILSTANDARDDIN",                                     /* 950 */
  "ACMDETAILSTANDARDGB",                                      /* 951 */
  "ACMDETAILSTANDARDGOST",                                    /* 952 */
  "ACMDETAILSTANDARDISO",                                     /* 953 */
  "ACMDETAILSTANDARDJIS",                                     /* 954 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 955 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 956 */
  "ACMEDGRAPH",                                               /* 957 */
  "ACMEDGRNODE",                                              /* 958 */
  "ACMEDRAWINGMAN",                                           /* 959 */
  "ACMEVIEW",                                                 /* 960 */
  "ACME_DATABASE",                                            /* 961 */
  "ACME_DOCUMENT",                                            /* 962 */
  "ACMFCFRAME",                                               /* 963 */
  "ACMFCFSTANDARDANSI",                                       /* 964 */
  "ACMFCFSTANDARDANSI82",                                     /* 965 */
  "ACMFCFSTANDARDBSI",                                        /* 966 */
  "ACMFCFSTANDARDBSI2013",                                    /* 967 */
  "ACMFCFSTANDARDCSN",                                        /* 968 */
  "ACMFCFSTANDARDCSN2013",                                    /* 969 */
  "ACMFCFSTANDARDDIN",                                        /* 970 */
  "ACMFCFSTANDARDDIN2008",                                    /* 971 */
  "ACMFCFSTANDARDGB",                                         /* 972 */
  "ACMFCFSTANDARDGB2008",                                     /* 973 */
  "ACMFCFSTANDARDGOST",                                       /* 974 */
  "ACMFCFSTANDARDISO",                                        /* 975 */
  "ACMFCFSTANDARDISO2004",                                    /* 976 */
  "ACMFCFSTANDARDISO2012",                                    /* 977 */
  "ACMFCFSTANDARDJIS",                                        /* 978 */
  "ACMFCFSTANDARDJIS98",                                      /* 979 */
  "ACMFEATID",                                                /* 980 */
  "ACMIDSTANDARDANSI",                                        /* 981 */
  "ACMIDSTANDARDANSI82",                                      /* 982 */
  "ACMIDSTANDARDBSI",                                         /* 983 */
  "ACMIDSTANDARDBSI2013",                                     /* 984 */
  "ACMIDSTANDARDCSN",                                         /* 985 */
  "ACMIDSTANDARDCSN2013",                                     /* 986 */
  "ACMIDSTANDARDDIN",                                         /* 987 */
  "ACMIDSTANDARDDIN2008",                                     /* 988 */
  "ACMIDSTANDARDDIN2012",                                     /* 989 */
  "ACMIDSTANDARDGB",                                          /* 990 */
  "ACMIDSTANDARDGB2008",                                      /* 991 */
  "ACMIDSTANDARDGOST",                                        /* 992 */
  "ACMIDSTANDARDISO",                                         /* 993 */
  "ACMIDSTANDARDISO2004",                                     /* 994 */
  "ACMIDSTANDARDISO2012",                                     /* 995 */
  "ACMIDSTANDARDJIS",                                         /* 996 */
  "ACMIDSTDJIS",                                              /* 997 */
  "ACMJOINT",                                                 /* 998 */
  "ACMJOINTSTANDARDGOST",                                     /* 999 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 1000 */
  "ACMNOTESTANDARDANSI",                                      /* 1001 */
  "ACMNOTESTANDARDBSI",                                       /* 1002 */
  "ACMNOTESTANDARDCSN",                                       /* 1003 */
  "ACMNOTESTANDARDDIN",                                       /* 1004 */
  "ACMNOTESTANDARDGB",                                        /* 1005 */
  "ACMNOTESTANDARDGOST",                                      /* 1006 */
  "ACMNOTESTANDARDISO",                                       /* 1007 */
  "ACMNOTESTANDARDJIS",                                       /* 1008 */
  "ACMPARAMPROPMGR",                                          /* 1009 */
  "ACMPARTLIST",                                              /* 1010 */
  "ACMPARTREF",                                               /* 1011 */
  "ACMPICKOBJ",                                               /* 1012 */
  "ACMPPTEMPLATEMGR",                                         /* 1013 */
  "ACMPPVIEWDATAFILER",                                       /* 1014 */
  "ACMSECTIONSTANDARDANSI",                                   /* 1015 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 1016 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 1017 */
  "ACMSECTIONSTANDARDDIN",                                    /* 1018 */
  "ACMSECTIONSTANDARDISO",                                    /* 1019 */
  "ACMSECTIONSTANDARDISO2001",                                /* 1020 */
  "ACMSECTIONSYMSTANDARDANSI",                                /* 1021 */
  "ACMSECTIONSYMSTANDARDBSI",                                 /* 1022 */
  "ACMSECTIONSYMSTANDARDBSI2001",                             /* 1023 */
  "ACMSECTIONSYMSTANDARDCSN",                                 /* 1024 */
  "ACMSECTIONSYMSTANDARDCSN2002",                             /* 1025 */
  "ACMSECTIONSYMSTANDARDCUSTOM",                              /* 1026 */
  "ACMSECTIONSYMSTANDARDDIN",                                 /* 1027 */
  "ACMSECTIONSYMSTANDARDGB",                                  /* 1028 */
  "ACMSECTIONSYMSTANDARDGB1998",                              /* 1029 */
  "ACMSECTIONSYMSTANDARDGOST",                                /* 1030 */
  "ACMSECTIONSYMSTANDARDISO",                                 /* 1031 */
  "ACMSECTIONSYMSTANDARDISO2001",                             /* 1032 */
  "ACMSECTIONSYMSTANDARDJIS",                                 /* 1033 */
  "ACMSTANDARDANSI",                                          /* 1034 */
  "ACMSTANDARDBSI",                                           /* 1035 */
  "ACMSTANDARDCSN",                                           /* 1036 */
  "ACMSTANDARDDIN",                                           /* 1037 */
  "ACMSTANDARDGB",                                            /* 1038 */
  "ACMSTANDARDGOST",                                          /* 1039 */
  "ACMSTANDARDISO",                                           /* 1040 */
  "ACMSTANDARDJIS",                                           /* 1041 */
  "ACMSURFSTANDARDANSI",                                      /* 1042 */
  "ACMSURFSTANDARDCSN",                                       /* 1043 */
  "ACMSURFSTANDARDDIN",                                       /* 1044 */
  "ACMSURFSTANDARDGB2006",                                    /* 1045 */
  "ACMSURFSTANDARDISO",                                       /* 1046 */
  "ACMSURFSTANDARDISO2002",                                   /* 1047 */
  "ACMSURFSYM",                                               /* 1048 */
  "ACMSURFTEXTSTANDARDANSI",                                  /* 1049 */
  "ACMSURFTEXTSTANDARDBSI",                                   /* 1050 */
  "ACMSURFTEXTSTANDARDBSI2002",                               /* 1051 */
  "ACMSURFTEXTSTANDARDCSN",                                   /* 1052 */
  "ACMSURFTEXTSTANDARDDIN",                                   /* 1053 */
  "ACMSURFTEXTSTANDARDDIN2002",                               /* 1054 */
  "ACMSURFTEXTSTANDARDGB",                                    /* 1055 */
  "ACMSURFTEXTSTANDARDGOST",                                  /* 1056 */
  "ACMSURFTEXTSTANDARDGOST2002",                              /* 1057 */
  "ACMSURFTEXTSTANDARDISO",                                   /* 1058 */
  "ACMSURFTEXTSTANDARDISO2002",                               /* 1059 */
  "ACMSURFTEXTSTANDARDJIS",                                   /* 1060 */
  "ACMSURFTEXTSTANDARDJIS2003",                               /* 1061 */
  "ACMTAPERSTANDARDANSI",                                     /* 1062 */
  "ACMTAPERSTANDARDBSI",                                      /* 1063 */
  "ACMTAPERSTANDARDCSN",                                      /* 1064 */
  "ACMTAPERSTANDARDDIN",                                      /* 1065 */
  "ACMTAPERSTANDARDGB",                                       /* 1066 */
  "ACMTAPERSTANDARDGOST",                                     /* 1067 */
  "ACMTAPERSTANDARDISO",                                      /* 1068 */
  "ACMTAPERSTANDARDJIS",                                      /* 1069 */
  "ACMTAPERSYM",                                              /* 1070 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1071 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1072 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1073 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1074 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1075 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1076 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1077 */
  "ACMWELDINGSTANDARDANSI",                                   /* 1078 */
  "ACMWELDINGSTANDARDBSI",                                    /* 1079 */
  "ACMWELDINGSTANDARDCSN",                                    /* 1080 */
  "ACMWELDINGSTANDARDDIN",                                    /* 1081 */
  "ACMWELDINGSTANDARDGB",                                     /* 1082 */
  "ACMWELDINGSTANDARDGOST",                                   /* 1083 */
  "ACMWELDINGSTANDARDISO",                                    /* 1084 */
  "ACMWELDINGSTANDARDJIS",                                    /* 1085 */
  "ACMWELDSTANDARDANSI",                                      /* 1086 */
  "ACMWELDSTANDARDCSN",                                       /* 1087 */
  "ACMWELDSTANDARDDIN",                                       /* 1088 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1089 */
  "ACMWELDSTANDARDISO",                                       /* 1090 */
  "ACMWELDSTANDARDISO2013",                                   /* 1091 */
  "ACMWELDSTANDARDISO2019",                                   /* 1092 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1093 */
  "ACMWELDSYM",                                               /* 1094 */
  "ACRFATTGENMGR",                                            /* 1095 */
  "ACRFINSADJ",                                               /* 1096 */
  "ACRFINSADJUSTERMGR",                                       /* 1097 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1098 */
  "ACRFOBJATTMGR",                                            /* 1099 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1100 */
  "AC_AM_2D_XREF_MGR",                                        /* 1101 */
  "AC_AM_BASIC_VIEW",                                         /* 1102 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1103 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1104 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1105 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1106 */
  "AC_AM_DETAIL_VIEW",                                        /* 1107 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1108 */
  "AC_AM_DIRTY_NODES",                                        /* 1109 */
  "AC_AM_HIDE_SITUATION",                                     /* 1110 */
  "AC_AM_MAPPER_CACHE",                                       /* 1111 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1112 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1113 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1114 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1115 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1116 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1117 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1118 */
  "ADAPPL",                                                   /* 1119 */
  "AECC_ALIGNMENT",                                           /* 1120 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1121 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1122 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1123 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1124 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1125 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1126 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1127 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1128 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1129 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1130 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1131 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1132 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1133 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1134 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1135 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1136 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1137 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1138 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1139 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1140 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1141 */
  "AECC_ANNOTATION",                                          /* 1142 */
  "AECC_APPURTENANCE",                                        /* 1143 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1144 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1145 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1146 */
  "AECC_ASSEMBLY",                                            /* 1147 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1148 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1149 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1150 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1151 */
  "AECC_BAND_STYLE",                                          /* 1152 */
  "AECC_BAND_STYLE_SET",                                      /* 1153 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1154 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1155 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1156 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1157 */
  "AECC_CATCHMENT_STYLE",                                     /* 1158 */
  "AECC_CIVILBASESTATE",                                      /* 1159 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1160 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1161 */
  "AECC_CLASS_NODE",                                          /* 1162 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1163 */
  "AECC_COGO_POINT",                                          /* 1164 */
  "AECC_CONTOUR",                                             /* 1165 */
  "AECC_CONTOURVIEW",                                         /* 1166 */
  "AECC_CONTOUR_STYLE",                                       /* 1167 */
  "AECC_CORRIDOR",                                            /* 1168 */
  "AECC_CORRIDOR_STYLE",                                      /* 1169 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1170 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1171 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1172 */
  "AECC_CURVE_TABLE",                                         /* 1173 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1174 */
  "AECC_DB_CFDBDATA",                                         /* 1175 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1176 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1177 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1178 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1179 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1180 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1181 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1182 */
  "AECC_DICT_RECORD",                                         /* 1183 */
  "AECC_DISP_REP",                                            /* 1184 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1185 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1186 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1187 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1188 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1189 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1190 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1191 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1192 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1193 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1194 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1195 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1196 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1197 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1198 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1199 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1200 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1201 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1202 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1203 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1204 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1205 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1206 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1207 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1208 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1209 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1210 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1211 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1212 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1213 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1214 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1215 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1216 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1217 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1218 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1219 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1220 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1221 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1222 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1223 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1224 */
  "AECC_DISP_REP_FACE",                                       /* 1225 */
  "AECC_DISP_REP_FEATURE",                                    /* 1226 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1227 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1228 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1229 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1230 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1231 */
  "AECC_DISP_REP_FITTING",                                    /* 1232 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1233 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1234 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1235 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1236 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1237 */
  "AECC_DISP_REP_GRADING",                                    /* 1238 */
  "AECC_DISP_REP_GRAPH",                                      /* 1239 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1240 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1241 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1242 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1243 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1244 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1245 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1246 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1247 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1248 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1249 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1250 */
  "AECC_DISP_REP_LABELING",                                   /* 1251 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1252 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1253 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1254 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1255 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1256 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1257 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1258 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1259 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1260 */
  "AECC_DISP_REP_NETWORK",                                    /* 1261 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1262 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1263 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1264 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1265 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1266 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1267 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1268 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1269 */
  "AECC_DISP_REP_PIPE",                                       /* 1270 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1271 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1272 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1273 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1274 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1275 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1276 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1277 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1278 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1279 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1280 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1281 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1282 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1283 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1284 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1285 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1286 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1287 */
  "AECC_DISP_REP_PROFILE",                                    /* 1288 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1289 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1290 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1291 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1292 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1293 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1294 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1295 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1296 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1297 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1298 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1299 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1300 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1301 */
  "AECC_DISP_REP_SECTION",                                    /* 1302 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1303 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1304 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1305 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1306 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1307 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1308 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1309 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1310 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1311 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1312 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1313 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1314 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1315 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1316 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1317 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1318 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1319 */
  "AECC_DISP_REP_SHEET",                                      /* 1320 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1321 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1322 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1323 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1324 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1325 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1326 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1327 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1328 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1329 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1330 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1331 */
  "AECC_DISP_REP_SURFACE",                                    /* 1332 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1333 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1334 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1335 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1336 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1337 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1338 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1339 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1340 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1341 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1342 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1343 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1344 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1345 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1346 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1347 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1348 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1349 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1350 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1351 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1352 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1353 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1354 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1355 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1356 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1357 */
  "AECC_ENTITY",                                              /* 1358 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1359 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1360 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1361 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1362 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1363 */
  "AECC_FCCL_INFOS",                                          /* 1364 */
  "AECC_FEATURE",                                             /* 1365 */
  "AECC_FEATURELINE_STYLE",                                   /* 1366 */
  "AECC_FEATURE_LABEL",                                       /* 1367 */
  "AECC_FEATURE_LINE",                                        /* 1368 */
  "AECC_FEATURE_STYLE",                                       /* 1369 */
  "AECC_FITTING",                                             /* 1370 */
  "AECC_FITTING_LABEL",                                       /* 1371 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1372 */
  "AECC_FITTING_STYLE",                                       /* 1373 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1374 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1375 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1376 */
  "AECC_GEO",                                                 /* 1377 */
  "AECC_GEO_AEC",                                             /* 1378 */
  "AECC_GRADEVIEW",                                           /* 1379 */
  "AECC_GRADING",                                             /* 1380 */
  "AECC_GRADING_CRITERIA",                                    /* 1381 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1382 */
  "AECC_GRADING_GROUP",                                       /* 1383 */
  "AECC_GRADING_STYLE",                                       /* 1384 */
  "AECC_GRAPH",                                               /* 1385 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1386 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1387 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1388 */
  "AECC_GRAPH_STYLE",                                         /* 1389 */
  "AECC_GRID_SURFACE",                                        /* 1390 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1391 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1392 */
  "AECC_INTERFERENCE",                                        /* 1393 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1394 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1395 */
  "AECC_INTERSECTION",                                        /* 1396 */
  "AECC_INTERSECTION_BASE",                                   /* 1397 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1398 */
  "AECC_INTERSECTION_STYLE",                                  /* 1399 */
  "AECC_LABEL",                                               /* 1400 */
  "AECC_LABELING",                                            /* 1401 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1402 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1403 */
  "AECC_LABEL_NODE",                                          /* 1404 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1405 */
  "AECC_LABEL_STYLE",                                         /* 1406 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1407 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1408 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1409 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1410 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1411 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1412 */
  "AECC_LEGEND_TABLE",                                        /* 1413 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1414 */
  "AECC_LINE_TABLE",                                          /* 1415 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1416 */
  "AECC_MAPCHECK",                                            /* 1417 */
  "AECC_MARKER_STYLE",                                        /* 1418 */
  "AECC_MASSHAULLINE",                                        /* 1419 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1420 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1421 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1422 */
  "AECC_MATCHLINE",                                           /* 1423 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1424 */
  "AECC_MATCHLINE_STYLE",                                     /* 1425 */
  "AECC_MATERIAL_STYLE",                                      /* 1426 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1427 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1428 */
  "AECC_NETWORK",                                             /* 1429 */
  "AECC_NETWORK_BASE",                                        /* 1430 */
  "AECC_NETWORK_PART",                                        /* 1431 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1432 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1433 */
  "AECC_NETWORK_PART_DEF",                                    /* 1434 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1435 */
  "AECC_NETWORK_PART_LIST",                                   /* 1436 */
  "AECC_NETWORK_PART_RULES",                                  /* 1437 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1438 */
  "AECC_NETWORK_RULE",                                        /* 1439 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1440 */
  "AECC_OBJECT",                                              /* 1441 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1442 */
  "AECC_PARCEL",                                              /* 1443 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1444 */
  "AECC_PARCEL_NODE",                                         /* 1445 */
  "AECC_PARCEL_SEGMENT",                                      /* 1446 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1447 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1448 */
  "AECC_PARCEL_STYLE",                                        /* 1449 */
  "AECC_PARCEL_TABLE",                                        /* 1450 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1451 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1452 */
  "AECC_PART_SECTION_LABEL",                                  /* 1453 */
  "AECC_PART_SIZE_FILTER",                                    /* 1454 */
  "AECC_PIPE",                                                /* 1455 */
  "AECC_PIPE_LABEL",                                          /* 1456 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1457 */
  "AECC_PIPE_RULES",                                          /* 1458 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1459 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1460 */
  "AECC_PIPE_STYLE",                                          /* 1461 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1462 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1463 */
  "AECC_PLANPROD",                                            /* 1464 */
  "AECC_POINT",                                               /* 1465 */
  "AECC_POINTCLOUD_DATA",                                     /* 1466 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1467 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1468 */
  "AECC_POINTVIEW",                                           /* 1469 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1470 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1471 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1472 */
  "AECC_POINT_GROUP",                                         /* 1473 */
  "AECC_POINT_GROUP_NODE",                                    /* 1474 */
  "AECC_POINT_NODE",                                          /* 1475 */
  "AECC_POINT_PG",                                            /* 1476 */
  "AECC_POINT_STYLE",                                         /* 1477 */
  "AECC_POINT_TABLE",                                         /* 1478 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1479 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1480 */
  "AECC_PRESSUREPIPE",                                        /* 1481 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1482 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1483 */
  "AECC_PRESSURE_PART",                                       /* 1484 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1485 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1486 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1487 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1488 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1489 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1490 */
  "AECC_PROFILE",                                             /* 1491 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1492 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1493 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1494 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1495 */
  "AECC_PROFILE_CROSSING",                                    /* 1496 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1497 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1498 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1499 */
  "AECC_PROFILE_PROJECTION",                                  /* 1500 */
  "AECC_PROFILE_STYLE",                                       /* 1501 */
  "AECC_PROFILE_VIEW",                                        /* 1502 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1503 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1504 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1505 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1506 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1507 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1508 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1509 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1510 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1511 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1512 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1513 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1514 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1515 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1516 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1517 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1518 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1519 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1520 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1521 */
  "AECC_QUERY_STATEMENT",                                     /* 1522 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1523 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1524 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1525 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1526 */
  "AECC_ROADWAYSTATE",                                        /* 1527 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1528 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1529 */
  "AECC_RUNTIMESTATE",                                        /* 1530 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1531 */
  "AECC_SAMPLE_LINE",                                         /* 1532 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1533 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1534 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1535 */
  "AECC_SECTION",                                             /* 1536 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1537 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1538 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1539 */
  "AECC_SECTION_CORRIDOR",                                    /* 1540 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1541 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1542 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1543 */
  "AECC_SECTION_LABEL_SET",                                   /* 1544 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1545 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1546 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1547 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1548 */
  "AECC_SECTION_PROJECTION",                                  /* 1549 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1550 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1551 */
  "AECC_SECTION_STYLE",                                       /* 1552 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1553 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1554 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1555 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1556 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1557 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1558 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1559 */
  "AECC_SETTINGS_NODE",                                       /* 1560 */
  "AECC_SHEET",                                               /* 1561 */
  "AECC_SHEET_STYLE",                                         /* 1562 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1563 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1564 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1565 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1566 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1567 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1568 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1569 */
  "AECC_STRUCTURE",                                           /* 1570 */
  "AECC_STRUCTURE_LABEL",                                     /* 1571 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1572 */
  "AECC_STRUCTURE_RULES",                                     /* 1573 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1574 */
  "AECC_STUCTURE_STYLE",                                      /* 1575 */
  "AECC_STYLE",                                               /* 1576 */
  "AECC_SUBASSEMBLY",                                         /* 1577 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1578 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1579 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1580 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1581 */
  "AECC_SURFACE",                                             /* 1582 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1583 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1584 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1585 */
  "AECC_SURFACE_STYLE",                                       /* 1586 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1587 */
  "AECC_SVFIGURE",                                            /* 1588 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1589 */
  "AECC_SVFIGURE_STYLE",                                      /* 1590 */
  "AECC_SVNETWORK",                                           /* 1591 */
  "AECC_SVNETWORK_STYLE",                                     /* 1592 */
  "AECC_TABLE",                                               /* 1593 */
  "AECC_TABLE_STYLE",                                         /* 1594 */
  "AECC_TAG_MANAGER",                                         /* 1595 */
  "AECC_TIN_SURFACE",                                         /* 1596 */
  "AECC_TREE_NODE",                                           /* 1597 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1598 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1599 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1600 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1601 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1602 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1603 */
  "AECC_VALIGNMENT_LABELING",                                 /* 1604 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1605 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1606 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1607 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1608 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1609 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1610 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1611 */
  "AECC_VIEWFRAME",                                           /* 1612 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1613 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1614 */
  "AECC_VIEWPORT_NODE",                                       /* 1615 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1616 */
  "AECC_XTREE_NODE",                                          /* 1617 */
  "AECIDBCOLOR",                                              /* 1618 */
  "AECIDBCOLORMAP",                                           /* 1619 */
  "AECIDBEMBEDDEDIMAGEDATA",                                  /* 1620 */
  "AECIDBEMBEDDEDRASTERIMAGE",                                /* 1621 */
  "AECIDBEMBEDDEDRASTERIMAGEDEF",                             /* 1622 */
  "AECIDBRASTERIMAGEDEF",                                     /* 1623 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1624 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1625 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1626 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1627 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1628 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1629 */
  "AECS_DISP_REP_MEMBER",                                     /* 1630 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1631 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1632 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1633 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1634 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1635 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1636 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1637 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1638 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1639 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1640 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1641 */
  "AECS_MEMBER",                                              /* 1642 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1643 */
  "AECS_MEMBER_STYLE",                                        /* 1644 */
  "AEC_2DSECTION_STYLE",                                      /* 1645 */
  "AEC_2D_SECTION",                                           /* 1646 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1647 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1648 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1649 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1650 */
  "AEC_AECDBAREASTYLE",                                       /* 1651 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1652 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1653 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1654 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1655 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1656 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1657 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1658 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1659 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1660 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1661 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1662 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1663 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1664 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1665 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1666 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1667 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1668 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1669 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1670 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1671 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1672 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1673 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1674 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1675 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1676 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1677 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1678 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1679 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1680 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1681 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1682 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1683 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1684 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1685 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1686 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1687 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1688 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1689 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1690 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1691 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1692 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1693 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1694 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1695 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1696 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1697 */
  "AEC_AECDBZONEDEF",                                         /* 1698 */
  "AEC_AECDBZONESTYLE",                                       /* 1699 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1700 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1701 */
  "AEC_ANCHOR",                                               /* 1702 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1703 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1704 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1705 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1706 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1707 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1708 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1709 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1710 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1711 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1712 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1713 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1714 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1715 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1716 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1717 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1718 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1719 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1720 */
  "AEC_ANCHOR_RAILING",                                       /* 1721 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1722 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1723 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1724 */
  "AEC_ANCHOR_TO_REF",                                        /* 1725 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1726 */
  "AEC_AREA",                                                 /* 1727 */
  "AEC_AREAGROUP",                                            /* 1728 */
  "AEC_BDG_ELEVLINE",                                         /* 1729 */
  "AEC_BDG_SECTION",                                          /* 1730 */
  "AEC_BDG_SECTIONLINE",                                      /* 1731 */
  "AEC_BLOCK_REF",                                            /* 1732 */
  "AEC_BLOCK_REF_PATH",                                       /* 1733 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1734 */
  "AEC_CAMERA",                                               /* 1735 */
  "AEC_CEILING_GRID",                                         /* 1736 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1737 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1738 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1739 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1740 */
  "AEC_CLIP_VOLUME",                                          /* 1741 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1742 */
  "AEC_COLUMN_GRID",                                          /* 1743 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1744 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1745 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1746 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1747 */
  "AEC_CVSECTIONVIEW",                                        /* 1748 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1749 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1750 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1751 */
  "AEC_DC_CONTENT",                                           /* 1752 */
  "AEC_DICT_RECORD",                                          /* 1753 */
  "AEC_DIMENSION_GROUP",                                      /* 1754 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1755 */
  "AEC_DIM_STYLE",                                            /* 1756 */
  "AEC_DISPLAYTHEME",                                         /* 1757 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1758 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1759 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1760 */
  "AEC_DISP_PROPS",                                           /* 1761 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1762 */
  "AEC_DISP_PROPS_AREA",                                      /* 1763 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1764 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1765 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1766 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1767 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1768 */
  "AEC_DISP_PROPS_DIM",                                       /* 1769 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1770 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1771 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1772 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1773 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1774 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1775 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1776 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1777 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1778 */
  "AEC_DISP_PROPS_ENT",                                       /* 1779 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1780 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1781 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1782 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1783 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1784 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1785 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1786 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1787 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1788 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1789 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1790 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1791 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1792 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1793 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1794 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1795 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1796 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1797 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1798 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1799 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1800 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1801 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1802 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1803 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1804 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1805 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1806 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1807 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1808 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1809 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1810 */
  "AEC_DISP_PROPS_WALL",                                      /* 1811 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1812 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1813 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1814 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1815 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1816 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1817 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1818 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1819 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1820 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1821 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1822 */
  "AEC_DISP_REP",                                             /* 1823 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1824 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1825 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1826 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1827 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1828 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1829 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1830 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1831 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1832 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1833 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1834 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1835 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1836 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1837 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1838 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1839 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1840 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1841 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1842 */
  "AEC_DISP_REP_AREA",                                        /* 1843 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1844 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1845 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1846 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1847 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1848 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1849 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1850 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1851 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1852 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1853 */
  "AEC_DISP_REP_CAMERA",                                      /* 1854 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1855 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1856 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1857 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1858 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1859 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1860 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1861 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1862 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1863 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1864 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1865 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1866 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1867 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1868 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1869 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1870 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1871 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1872 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1873 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1874 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1875 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1876 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1877 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1878 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1879 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1880 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1881 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1882 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1883 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1884 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1885 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1886 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1887 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1888 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1889 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1890 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1891 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1892 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1893 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1894 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1895 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1896 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1897 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1898 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1899 */
  "AEC_DISP_REP_CONFIG",                                      /* 1900 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1901 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1902 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1903 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1904 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1905 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1906 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1907 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1908 */
  "AEC_DISP_REP_DOOR",                                        /* 1909 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1910 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1911 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1912 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1913 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1914 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1915 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1916 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1917 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1918 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1919 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1920 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1921 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1922 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1923 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1924 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1925 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1926 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1927 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1928 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1929 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1930 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1931 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1932 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1933 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1934 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1935 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1936 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1937 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1938 */
  "AEC_DISP_REP_OPENING",                                     /* 1939 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1940 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1941 */
  "AEC_DISP_REP_POLYGON",                                     /* 1942 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1943 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1944 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1945 */
  "AEC_DISP_REP_RAILING",                                     /* 1946 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1947 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1948 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1949 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1950 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1951 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1952 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1953 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1954 */
  "AEC_DISP_REP_ROOF",                                        /* 1955 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1956 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1957 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1958 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1959 */
  "AEC_DISP_REP_SET",                                         /* 1960 */
  "AEC_DISP_REP_SLAB",                                        /* 1961 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1962 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1963 */
  "AEC_DISP_REP_SLICE",                                       /* 1964 */
  "AEC_DISP_REP_SPACE",                                       /* 1965 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1966 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1967 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1968 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1969 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1970 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1971 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1972 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1973 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1974 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1975 */
  "AEC_DISP_REP_STAIR",                                       /* 1976 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1977 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1978 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1979 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1980 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1981 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1982 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1983 */
  "AEC_DISP_REP_WALL",                                        /* 1984 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1985 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1986 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1987 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1988 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1989 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1990 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1991 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1992 */
  "AEC_DISP_REP_WINDOW",                                      /* 1993 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1994 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1995 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1996 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1997 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1998 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1999 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 2000 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 2001 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 2002 */
  "AEC_DISP_REP_ZONE",                                        /* 2003 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 2004 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 2005 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 2006 */
  "AEC_DISPREPWALLXSECTION",                                  /* 2007 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 2008 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 2009 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 2010 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 2011 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 2012 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 2013 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 2014 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 2015 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 2016 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 2017 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 2018 */
  "AEC_DOOR",                                                 /* 2019 */
  "AEC_DOOR_STYLE",                                           /* 2020 */
  "AEC_ENDCAP_STYLE",                                         /* 2021 */
  "AEC_ENTITY",                                               /* 2022 */
  "AEC_ENT_REF",                                              /* 2023 */
  "AEC_FRAME_DEF",                                            /* 2024 */
  "AEC_GEO",                                                  /* 2025 */
  "AEC_GRID_ASSEMBLY",                                        /* 2026 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 2027 */
  "AEC_LAYERKEY_STYLE",                                       /* 2028 */
  "AEC_LAYOUT_CURVE",                                         /* 2029 */
  "AEC_LAYOUT_GRID2D",                                        /* 2030 */
  "AEC_LAYOUT_GRID3D",                                        /* 2031 */
  "AEC_LAYOUT_TOOL",                                          /* 2032 */
  "AEC_LIST_DEF",                                             /* 2033 */
  "AEC_LIST_ITEM",                                            /* 2034 */
  "AEC_MASKBLOCK_DEF",                                        /* 2035 */
  "AEC_MASKBLOCK_REF",                                        /* 2036 */
  "AEC_MASS_ELEM",                                            /* 2037 */
  "AEC_MASS_ELEM_STYLE",                                      /* 2038 */
  "AEC_MASS_GROUP",                                           /* 2039 */
  "AEC_MATERIAL_DEF",                                         /* 2040 */
  "AEC_MVBLOCK_DEF",                                          /* 2041 */
  "AEC_MVBLOCK_REF",                                          /* 2042 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 2043 */
  "AEC_OBJECT",                                               /* 2044 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 2045 */
  "AEC_OPENFILLER",                                           /* 2046 */
  "AEC_OPENING",                                              /* 2047 */
  "AEC_OPENINGBASE",                                          /* 2048 */
  "AEC_POINT",                                                /* 2049 */
  "AEC_POLYGON",                                              /* 2050 */
  "AEC_POLYGON_STYLE",                                        /* 2051 */
  "AEC_PROFILE_DEF",                                          /* 2052 */
  "AEC_PROPERTY_SET_DEF",                                     /* 2053 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 2054 */
  "AEC_RAILING",                                              /* 2055 */
  "AEC_RAILING_STYLE",                                        /* 2056 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 2057 */
  "AEC_REF_DOC",                                              /* 2058 */
  "AEC_ROOF",                                                 /* 2059 */
  "AEC_ROOFSLAB",                                             /* 2060 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2061 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2062 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2063 */
  "AEC_SCHEDULE_TABLE",                                       /* 2064 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2065 */
  "AEC_SLAB",                                                 /* 2066 */
  "AEC_SLABBASE",                                             /* 2067 */
  "AEC_SLABEDGE_STYLE",                                       /* 2068 */
  "AEC_SLAB_STYLE",                                           /* 2069 */
  "AEC_SLICE",                                                /* 2070 */
  "AEC_SPACE",                                                /* 2071 */
  "AEC_SPACE_BOUNDARY",                                       /* 2072 */
  "AEC_SPACE_STYLES",                                         /* 2073 */
  "AEC_STAIR",                                                /* 2074 */
  "AEC_STAIR_STYLE",                                          /* 2075 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2076 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2077 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2078 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2079 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2080 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2081 */
  "AEC_TEXT_NOTE",                                            /* 2082 */
  "AEC_VARS",                                                 /* 2083 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2084 */
  "AEC_VARS_ARCHBASE",                                        /* 2085 */
  "AEC_VARS_DWG_SETUP",                                       /* 2086 */
  "AEC_VARS_MUNICH",                                          /* 2087 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2088 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2089 */
  "AEC_WALL",                                                 /* 2090 */
  "AEC_WALLMOD_STYLE",                                        /* 2091 */
  "AEC_WALL_STYLE",                                           /* 2092 */
  "AEC_WINDOW",                                               /* 2093 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2094 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2095 */
  "AEC_WINDOW_STYLE",                                         /* 2096 */
  "AEC_ZONE",                                                 /* 2097 */
  "ALIGNMENTGRIPENTITY",                                      /* 2098 */
  "AMCONTEXTMGR",                                             /* 2099 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2100 */
  "AMDTADMENUSTATE",                                          /* 2101 */
  "AMDTAMMENUSTATE",                                          /* 2102 */
  "AMDTANNOTATIONLABEL",                                      /* 2103 */
  "AMDTBROWSERDBTAB",                                         /* 2104 */
  "AMDTDETAILSYM",                                            /* 2105 */
  "AMDTDETAILSYMLABEL",                                       /* 2106 */
  "AMDTDMMENUSTATE",                                          /* 2107 */
  "AMDTEDGELIBOBJECT",                                        /* 2108 */
  "AMDTEDGELIBRARY",                                          /* 2109 */
  "AMDTEDGESTANDARDDIN",                                      /* 2110 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2111 */
  "AMDTEDGESTANDARDGB",                                       /* 2112 */
  "AMDTEDGESTANDARDGOST",                                     /* 2113 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2114 */
  "AMDTEDGESTANDARDISO",                                      /* 2115 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2116 */
  "AMDTEDGESTANDARDJIS",                                      /* 2117 */
  "AMDTEDGESYM",                                              /* 2118 */
  "AMDTFCFLIBOBJECT",                                         /* 2119 */
  "AMDTFCFLIBRARY",                                           /* 2120 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2121 */
  "AMDTGROUPOBJECT",                                          /* 2122 */
  "AMDTINTERNALREACTOR",                                      /* 2123 */
  "AMDTITEMFILTER",                                           /* 2124 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2125 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2126 */
  "AMDTITEMFILTERPARTS",                                      /* 2127 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2128 */
  "AMDTJOINTLIBOBJECT",                                       /* 2129 */
  "AMDTJOINTLIBRARY",                                         /* 2130 */
  "AMDTMCOMMENUSTATE",                                        /* 2131 */
  "AMDTMENUSTATEMGR",                                         /* 2132 */
  "AMDTNAMEDATTR",                                            /* 2133 */
  "AMDTNOTE",                                                 /* 2134 */
  "AMDTNOTETEMPLATEDB",                                       /* 2135 */
  "AMDTRANGEFLTR",                                            /* 2136 */
  "AMDTSECTIONSYM",                                           /* 2137 */
  "AMDTSECTIONSYMLABEL",                                      /* 2138 */
  "AMDTSHEETFLTR",                                            /* 2139 */
  "AMDTSURFPROCESS",                                          /* 2140 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2141 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2142 */
  "AMDTSYSATTR",                                              /* 2143 */
  "AMDTVIEWFLTR",                                             /* 2144 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2145 */
  "AMDTWELDINGLIBRARY",                                       /* 2146 */
  "AMGCAMSYMDIAGRAM",                                         /* 2147 */
  "AMGCAMSYMFLATCAM",                                         /* 2148 */
  "AMGCAMSYMFOLLOWER",                                        /* 2149 */
  "AMGCAMSYMTABLE",                                           /* 2150 */
  "AMGOBJPROPCFG",                                            /* 2151 */
  "AMGSETTINGSOBJ",                                           /* 2152 */
  "AMIMASTER",                                                /* 2153 */
  "AM_ADCIRCTRLINE",                                          /* 2154 */
  "AM_ADLINCTRLINE",                                          /* 2155 */
  "AM_BASE_VIEW",                                             /* 2156 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2157 */
  "AM_CLDFLTS",                                               /* 2158 */
  "AM_DRAWING_MGR",                                           /* 2159 */
  "AM_DWGMGR_NAME",                                           /* 2160 */
  "AM_DWG_DOCUMENT",                                          /* 2161 */
  "AM_DWG_SHEET",                                             /* 2162 */
  "AM_DWG_VIEWPORT",                                          /* 2163 */
  "AM_GREF_AXIS",                                             /* 2164 */
  "AM_GREF_PLANE",                                            /* 2165 */
  "AM_ORTHO_VIEW",                                            /* 2166 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2167 */
  "AM_VIEWDIMDIAMETER",                                       /* 2168 */
  "AM_VIEWDIMLINEAR",                                         /* 2169 */
  "AM_VIEWDIMPARMAP",                                         /* 2170 */
  "ASSOCBOOLOPERACTIONBODY",                                  /* 2171 */
  "ASSOCCLONEANDPOSITIONENTITYACTIONBODY",                    /* 2172 */
  "ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY",                     /* 2173 */
  "ASSOCINVENTORPERSSUBENTIDMANAGER",                         /* 2174 */
  "ASSOCPOSITIONENTITYACTIONBODY",                            /* 2175 */
  "ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER",                   /* 2176 */
  "BINRECORD",                                                /* 2177 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2178 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2179 */
  "CATALOGSTATE",                                             /* 2180 */
  "CBROWSERAPPOBJECT",                                        /* 2181 */
  "DEPMGR",                                                   /* 2182 */
  "DMBASEELEMENT",                                            /* 2183 */
  "DMDEFAULTSTYLE",                                           /* 2184 */
  "DMLEGEND",                                                 /* 2185 */
  "DMMAP",                                                    /* 2186 */
  "DMMAPMANAGER",                                             /* 2187 */
  "DMSTYLECATEGORY",                                          /* 2188 */
  "DMSTYLELIBRARY",                                           /* 2189 */
  "DMSTYLEREFERENCE",                                         /* 2190 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2191 */
  "DMSURROGATESTYLESETS",                                     /* 2192 */
  "DM_PLACEHOLDER",                                           /* 2193 */
  "EXACTERMXREFMAP",                                          /* 2194 */
  "EXACXREFPANELOBJECT",                                      /* 2195 */
  "EXPO_NOTIFYBLOCK",                                         /* 2196 */
  "EXPO_NOTIFYHALL",                                          /* 2197 */
  "EXPO_NOTIFYPILLAR",                                        /* 2198 */
  "EXPO_NOTIFYSTAND",                                         /* 2199 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2200 */
  "GSMANAGER",                                                /* 2201 */
  "IDWSTREAM",                                                /* 2202 */
  "IDWVERSION",                                               /* 2203 */
  "IRD_DSC_DICT",                                             /* 2204 */
  "IRD_DSC_RECORD",                                           /* 2205 */
  "IRD_OBJ_RECORD",                                           /* 2206 */
  "MAPFSMRVOBJECT",                                           /* 2207 */
  "MAPGWSUNDOOBJECT",                                         /* 2208 */
  "MAPIAMMODULE",                                             /* 2209 */
  "MAPIAMMOUDLE",                                             /* 2210 */
  "MAPMETADATAOBJECT",                                        /* 2211 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2212 */
  "McDbContainer2",                                           /* 2213 */
  "McDbMarker",                                               /* 2214 */
  "NAMEDAPPL",                                                /* 2215 */
  "NEWSTDPARTPARLIST",                                        /* 2216 */
  "NOTEPOSITION",                                             /* 2217 */
  "OBJCLONER",                                                /* 2218 */
  "PARAMMGR",                                                 /* 2219 */
  "PARAMSCOPE",                                               /* 2220 */
  "PILLAR",                                                   /* 2221 */
  "STDPART2D",                                                /* 2222 */
  "TCH_ARROW",                                                /* 2223 */
  "TCH_AXIS_LABEL",                                           /* 2224 */
  "TCH_BLOCK_INSERT",                                         /* 2225 */
  "TCH_COLUMN",                                               /* 2226 */
  "TCH_DBCONFIG",                                             /* 2227 */
  "TCH_DIMENSION2",                                           /* 2228 */
  "TCH_DRAWINGINDEX",                                         /* 2229 */
  "TCH_HANDRAIL",                                             /* 2230 */
  "TCH_LINESTAIR",                                            /* 2231 */
  "TCH_OPENING",                                              /* 2232 */
  "TCH_RECTSTAIR",                                            /* 2233 */
  "TCH_SLAB",                                                 /* 2234 */
  "TCH_SPACE",                                                /* 2235 */
  "TCH_TEXT",                                                 /* 2236 */
  "TCH_WALL",                                                 /* 2237 */
  "TGrupoPuntos",                                             /* 2238 */
  "VAACIMAGEINVENTORY",                                       /* 2239 */
  "VAACXREFPANELOBJECT",                                      /* 2240 */
  "VIEWREP",                                                  /* 2241 */
  "VIEWREPBLOCKREFERENCE",                                    /* 2242 */
  // clang-format: on
  /* End auto-generated variable */
};

// after 1.0 add new types here for binary compat
/*
  { DWG_TYPE_FREED      , "FREED      " }, // 0xfffd
  { DWG_TYPE_UNKNOWN_ENT, "UNKNOWN_ENT" }, // 0xfffe
  { DWG_TYPE_UNKNOWN_OBJ, "UNKNOWN_OBJ" }, // 0xffff
*/

/* Fast type -> name */
const char *
dwg_type_name (const Dwg_Object_Type type)
{
#if 1
  if (type <= DWG_TYPE_LAYOUT)
    return _dwg_type_names_fixed[type];
  else if ((unsigned)type >= 500
           && type < ARRAY_SIZE (_dwg_type_names_variable) + 500)
    return _dwg_type_names_variable[type - 500];
  else if (type == DWG_TYPE_UNKNOWN_ENT)
    return "UNKNOWN_ENT";
  else if (type == DWG_TYPE_UNKNOWN_OBJ)
    return "UNKNOWN_OBJ";
  else if (type == DWG_TYPE_PROXY_ENTITY)
    return "ACAD_PROXY_ENTITY";
  else if (type == DWG_TYPE_PROXY_OBJECT)
    return "ACAD_PROXY_OBJECT";
  else if (type == DWG_TYPE_FREED)
    return "FREED";
  else
    return "INVALID";
#else
  const struct _obj_type_name *s = (struct _obj_type_name *)_dwg_type_name;
  // just 12 unhandled are missing in objects.inc
  for (; s->type != DWG_TYPE_UNKNOWN_OBJ; s++)
    {
      if (type == s->type)
        return s->name;
    }
  return "INVALID";
#endif
}

// gperf lookup: name -> type, dxfname
Dwg_Object_Type
dwg_name_type (const char *name)
{
#if 1
  Dwg_Object_Type type;
  if (dwg_object_name (name, NULL, &type, NULL, NULL))
    return type;
  else
    return DWG_TYPE_UNUSED;
#else
  struct _obj_type_name *s = (struct _obj_type_name *)_dwg_type_name;
  for (; s->type != DWG_TYPE_UNKNOWN_OBJ; s++)
    {
      if (strEQ (name, s->name))
        return s->type;
    }
  return DWG_TYPE_UNUSED;
#endif
}

bool
is_type_stable (const Dwg_Object_Type type)
{
  // clang-format off
  return !is_type_unstable (type)
      && !is_type_debugging (type)
      && !is_type_unstable (type)
      && type != DWG_TYPE_UNKNOWN_OBJ
      && type != DWG_TYPE_UNKNOWN_ENT
      && type != DWG_TYPE_FREED;
  // clang-format on
}

bool
is_type_unstable_all (const Dwg_Object_Type type)
{
  return is_type_unstable (type) || is_type_debugging (type);
}

bool
is_type_unstable (const Dwg_Object_Type type)
{
#if 1
  return is_class_unstable (dwg_type_name (type));
#else
  // unsorted, only linear
  for (int i = 0; i < ARRAY_SIZE (_classes_unstable); i++)
    {
      if (type == _classes_unstable[i])
        return true;
    }
#endif
  return false;
}
bool
is_type_debugging (const Dwg_Object_Type type)
{
#if 1
  return is_class_debugging (dwg_type_name (type));
#else
  // unsorted, only linear
  for (int i = 0; i < ARRAY_SIZE (_classes_debugging); i++)
    {
      if (type == _classes_debugging[i])
        return true;
    }
#endif
  return false;
}
bool
is_type_unhandled (const Dwg_Object_Type type)
{
#if 1
  return is_class_unhandled (dwg_type_name (type));
#else
  // unsorted, only linear
  for (int i = 0; i < ARRAY_SIZE (_classes_unhandled); i++)
    {
      if (type == _classes_unhandled[i])
        return true;
    }
#endif
  return false;
}

bool
is_class_stable (const char *name)
{
#if 1
  // hash lookup
  Dwg_Class_Stability stable;
  if (dwg_object_name (name, NULL, NULL, NULL, &stable))
    return stable == DWG_CLASS_STABLE;
  else
    return false;
#else
  return is_type_stable (dwg_name_type (name));
#endif
}
bool
is_class_unstable (const char *name)
{
#if 1
  // hash lookup
  Dwg_Class_Stability stable;
  if (dwg_object_name (name, NULL, NULL, NULL, &stable))
    return stable == DWG_CLASS_UNSTABLE;
  else
    return false;
#else
  return is_type_unstable (dwg_name_type (name));
#endif
}
bool
is_class_debugging (const char *name)
{
#if 1
  // hash lookup
  Dwg_Class_Stability stable;
  if (dwg_object_name (name, NULL, NULL, NULL, &stable))
    return stable == DWG_CLASS_DEBUGGING;
  else
    return false;
#else
  return is_type_debugging (dwg_name_type (name));
#endif
}
bool
is_class_unhandled (const char *name)
{
#if 1
  // hash lookup
  Dwg_Class_Stability stable;
  if (dwg_object_name (name, NULL, NULL, NULL, &stable))
    return stable == DWG_CLASS_UNHANDLED;
  else
    return true;
#else
  return is_type_unhandled (dwg_name_type (name));
#endif
}

// if all DXF groups are known
bool
is_dxf_class_importable (const char *name)
{
  // hash lookup
  Dwg_Class_Stability stability;
  if (dwg_object_name (name, NULL, NULL, NULL, &stability))
    {
      if (stability == DWG_CLASS_UNSTABLE)
        {
          return !strEQc (name, "MATERIAL") &&     // 72 missing
                 !strEQc (name, "SUN") &&          // 421 missing
                 !strEQc (name, "PROXY_ENTITY") && // 90 missing
                 !strEQc (name, "PROXY_OBJECT");   // 90 missing
        }
      else
        return stability == DWG_CLASS_STABLE;
    }
  else
    return false;
}

bool
dwg_find_class (const Dwg_Data *restrict dwg, const char *dxfname,
                BITCODE_BS *numberp)
{
  assert (dwg);
  assert (dxfname);
  // linear search is good enough, with ~20 classes
  for (BITCODE_BS i = 0; i < dwg->num_classes; i++)
    {
      // ->dxfname is always ASCII/UTF-8, dxfname_u is the TU counterpart
      if (dwg->dwg_class[i].dxfname
          && strEQ (dwg->dwg_class[i].dxfname, dxfname))
        {
          if (numberp)
            *numberp = dwg->dwg_class[i].number;
          return true;
        }
    }
  return false;
}

// Similar to _dwg_type_name, just with immediate access, no linear/binary
// search.
static const char *_dwg_dxfnames_fixed[] = {
  NULL,               /* UNUSED = 0x00, */
  "TEXT",             /* 0x01 */
  "ATTRIB",           /* 0x02 */
  "ATTDEF",           /* 0x03, */
  "BLOCK",            /* 0x04, */
  "ENDBLK",           /* 0x05, */
  "SEQEND",           /* 0x06, */
  "INSERT",           /* 0x07, */
  "INSERT",           /* MINSERT 0x08, */
  "TRACE",            /* TRACE_old = 0x09, old TRACE r10-r11 only */
  "VERTEX",           /* _2D 0x0a, */
  "VERTEX",           /* _3D 0x0b, */
  "VERTEX",           /* _MESH 0x0c, */
  "VERTEX",           /* _PFACE 0x0d, */
  "VERTEX",           /* _PFACE_FACE 0x0e, */
  "POLYLINE",         /* _2D 0x0f, */
  "POLYLINE",         /* _3D 0x10, */
  "ARC",              /* 0x11, */
  "CIRCLE",           /* 0x12, */
  "LINE",             /* 0x13, */
  "DIMENSION",        /* _ORDINATE 0x14, */
  "DIMENSION",        /* _LINEAR 0x15, */
  "DIMENSION",        /* _ALIGNED 0x16, */
  "DIMENSION",        /* _ANG3PT 0x17, */
  "DIMENSION",        /* _ANG2LN 0x18, */
  "DIMENSION",        /* _RADIUS 0x19, */
  "DIMENSION",        /* _DIAMETER 0x1A, */
  "POINT",            /* 0x1b, */
  "3DFACE",           /* 0x1c, */
  "POLYLINE",         /* POLYLINE_PFACE 0x1d, */
  "POLYLINE",         /* POLYLINE_MESH 0x1e, */
  "SOLID",            /* 0x1f, */
  "TRACE",            /* 0x20, */
  "SHAPE",            /* 0x21, */
  "VIEWPORT",         /* 0x22, */
  "ELLIPSE",          /* 0x23, */
  "SPLINE",           /* 0x24, */
  "REGION",           /* 0x25, */
  "3DSOLID",          /* 0x26, */
  "BODY",             /* 0x27, */
  "RAY",              /* 0x28, */
  "XLINE",            /* 0x29, */
  "DICTIONARY",       /* 0x2a, */
  "OLEFRAME",         /* 0x2b, */
  "MTEXT",            /* 0x2c, */
  "LEADER",           /* 0x2d, */
  "TOLERANCE",        /* 0x2e, */
  "MLINE",            /* 0x2f, */
  "BLOCK_CONTROL",    /* 0x30, */
  "BLOCK_HEADER",     /* 0x31, */
  "LAYER_CONTROL",    /* 0x32, */
  "LAYER",            /* 0x33, */
  "STYLE_CONTROL",    /* 0x34, 52 SHAPEFILE_CONTROL */
  "STYLE",            /* 0x35, */
  NULL,               /* DWG_TYPE_<UNKNOWN> = 0x36, */
  NULL,               /* DWG_TYPE_<UNKNOWN> = 0x37, */
  "LTYPE_CONTROL",    /* 0x38, */
  "LTYPE",            /* 0x39, */
  NULL,               /* DWG_TYPE_<UNKNOWN> = 0x3a, */
  NULL,               /* DWG_TYPE_<UNKNOWN> = 0x3b, */
  "VIEW_CONTROL",     /* 0x3c, */
  "VIEW",             /* 0x3d, */
  "UCS_CONTROL",      /* 0x3e, */
  "UCS",              /* 0x3f, */
  "VPORT_CONTROL",    /* 0x40, */
  "VPORT",            /* 0x41, */
  "APPID_CONTROL",    /* 0x42, */
  "APPID",            /* 0x43, */
  "DIMSTYLE_CONTROL", /* 0x44, */
  "DIMSTYLE",         /* 0x45, */
  "VX_CONTROL",       /* 0x46, */
  "VX_TABLE_RECORD",  /* 0x47, */
  "GROUP",            /* 0x48, */
  "MLINESTYLE",       /* 0x49, */
  "OLE2FRAME",        /* 0x4a, */
  "DUMMY",            /* 0x4b, */
  "LONG_TRANSACTION", /* 0x4c, */
  "LWPOLYLINE",       /* 0x4d */
  "HATCH",            /* 0x4e, */
  "XRECORD",          /* 0x4f, */
  "ACDBPLACEHOLDER",  /* 0x50, */
  "VBA_PROJECT",      /* 0x51, */
  "LAYOUT"            /* 0x52 */
};

/* Non-fixed types > 500. Not stored as type, but as fixedtype. */
static const char *_dwg_dxfnames_variable[] = {
  /* Start auto-generated dxfnames. Do not modify */
  // clang-format: off
  "ACDSRECORD",                                               /* 500 */
  "ACDMBODYINSTANCEDATA",                                     /* 501 */
  "ACDMDISPLAYATTRIBS",                                       /* 502 */
  "ACDMPARTVIEWDATA",                                         /* 503 */
  "ACDMVIEWGEOM",                                             /* 504 */
  "ACDMVWEDARC",                                              /* 505 */
  "ACDMVWEDCIRC",                                             /* 506 */
  "ACDMVWEDELLIPSE",                                          /* 507 */
  "ACDMVWEDLINE",                                             /* 508 */
  "ACDMVWEDSPLINE",                                           /* 509 */
  "ACDSSCHEMA",                                               /* 510 */
  "ACIDBLOCKREFERENCE",                                       /* 511 */
  "ACIDCOMPLEXENTITY",                                        /* 512 */
  "ACIDINTERNALVERSION",                                      /* 513 */
  "ACIDMAPPINGS",                                             /* 514 */
  "ACIDOBJECTTONOTIFY",                                       /* 515 */
  "ACIDSTREAM",                                               /* 516 */
  "ACIDVERSION",                                              /* 517 */
  "ACMECOMMANDHISTORY",                                       /* 518 */
  "ACMESCOPE",                                                /* 519 */
  "ACMESTATEMGR",                                             /* 520 */
  "ACRFVPORTINSADJ",                                          /* 521 */
  "ACSH_BOOLEAN_CLASS",                                       /* 522 */
  "ACSH_BOX_CLASS",                                           /* 523 */
  "ACSH_BREP_CLASS",                                          /* 524 */
  "ACSH_CHAMFER_CLASS",                                       /* 525 */
  "ACSH_CONE_CLASS",                                          /* 526 */
  "ACSH_CYLINDER_CLASS",                                      /* 527 */
  "ACSH_EXTRUSION_CLASS",                                     /* 528 */
  "ACSH_FILLET_CLASS",                                        /* 529 */
  "ACSH_HISTORY_CLASS",                                       /* 530 */
  "ACSH_LOFT_CLASS",                                          /* 531 */
  "ACSH_PYRAMID_CLASS",                                       /* 532 */
  "ACSH_REVOLVE_CLASS",                                       /* 533 */
  "ACSH_SPHERE_CLASS",                                        /* 534 */
  "ACSH_SUBENT_COLOR_CLASS",                                  /* 535 */
  "ACSH_SWEEP_CLASS",                                         /* 536 */
  "ACSH_TORUS_CLASS",                                         /* 537 */
  "ACSH_WEDGE_CLASS",                                         /* 538 */
  "ACDB_ALDIMOBJECTCONTEXTDATA_CLASS",                        /* 539 */
  "ALIGNMENTPARAMETERENTITY",                                 /* 540 */
  "AM_VIEW_DISPLAY",                                          /* 541 */
  "AM_VIEW_SELECT_FILTER",                                    /* 542 */
  "AM_VWNOTEADAPTER",                                         /* 543 */
  "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",                       /* 544 */
  "ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS",                   /* 545 */
  "ARCALIGNEDTEXT",                                           /* 546 */
  "ARC_DIMENSION",                                            /* 547 */
  "ACDBASSOC2DCONSTRAINTGROUP",                               /* 548 */
  "ACDBASSOC3POINTANGULARDIMACTIONBODY",                      /* 549 */
  "ACDBASSOCACTION",                                          /* 550 */
  "ACDBASSOCACTIONPARAM",                                     /* 551 */
  "ACDBASSOCALIGNEDDIMACTIONBODY",                            /* 552 */
  "ACDBASSOCARRAYACTIONBODY",                                 /* 553 */
  "ACDBASSOCARRAYMODIFYACTIONBODY",                           /* 554 */
  "ACDBASSOCARRAYMODIFYPARAMETERS",                           /* 555 */
  "ACDBASSOCARRAYPATHPARAMETERS",                             /* 556 */
  "ACDBASSOCARRAYPOLARPARAMETERS",                            /* 557 */
  "ACDBASSOCARRAYRECTANGULARPARAMETERS",                      /* 558 */
  "ACDBASSOCASMBODYACTIONPARAM",                              /* 559 */
  "ACDBASSOCBALLOONACTIONBODY",                               /* 560 */
  "ACDBASSOCBENDIDACTIONBODY",                                /* 561 */
  "ACDBASSOCBENDNODEACTIONBODY",                              /* 562 */
  "ACDBASSOCBENDTABLEACTIONBODY",                             /* 563 */
  "ACDBASSOCBLENDSURFACEACTIONBODY",                          /* 564 */
  "ACDBASSOCCOMPOUNDACTIONPARAM",                             /* 565 */
  "ACDBASSOCDEPENDENCY",                                      /* 566 */
  "ACDBASSOCDIMDEPENDENCYBODY",                               /* 567 */
  "ACDBASSOCEDGEACTIONPARAM",                                 /* 568 */
  "ACDBASSOCEDGECHAMFERACTIONBODY",                           /* 569 */
  "ACDBASSOCEDGEFILLETACTIONBODY",                            /* 570 */
  "ACDBASSOCEXTENDSURFACEACTIONBODY",                         /* 571 */
  "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",                       /* 572 */
  "ACDBASSOCFACEACTIONPARAM",                                 /* 573 */
  "ACDBASSOCFDMLEADERACTIONBODY",                             /* 574 */
  "ACDBASSOCFILLETSURFACEACTIONBODY",                         /* 575 */
  "ACDBASSOCGEOMDEPENDENCY",                                  /* 576 */
  "ACDBASSOCLOFTEDSURFACEACTIONBODY",                         /* 577 */
  "ACDBASSOCMLEADERACTIONBODY",                               /* 578 */
  "ACDBASSOCNETWORK",                                         /* 579 */
  "ACDBASSOCNETWORKSURFACEACTIONBODY",                        /* 580 */
  "ACDBASSOCOBJECTACTIONPARAM",                               /* 581 */
  "ACDBASSOCOFFSETSURFACEACTIONBODY",                         /* 582 */
  "ACDBASSOCORDINATEDIMACTIONBODY",                           /* 583 */
  "ACDBASSOCOSNAPPOINTREFACTIONPARAM",                        /* 584 */
  "ACDBASSOCPARTSLISTACTIONBODY",                             /* 585 */
  "ACDBASSOCPATCHSURFACEACTIONBODY",                          /* 586 */
  "ACDBASSOCPATHACTIONPARAM",                                 /* 587 */
  "ACDBASSOCPERSSUBENTMANAGER",                               /* 588 */
  "ACDBASSOCPLANESURFACEACTIONBODY",                          /* 589 */
  "ACDBASSOCPOINTREFACTIONPARAM",                             /* 590 */
  "ACDBASSOCREFTABLEACTIONBODY",                              /* 591 */
  "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",                    /* 592 */
  "ACDBASSOCREVOLVEDSURFACEACTIONBODY",                       /* 593 */
  "ACDBASSOCROTATEDDIMACTIONBODY",                            /* 594 */
  "ACDBASSOCSWEPTSURFACEACTIONBODY",                          /* 595 */
  "ACDBASSOCTRIMSURFACEACTIONBODY",                           /* 596 */
  "ACDBASSOCVALUEDEPENDENCY",                                 /* 597 */
  "ACDBASSOCVARIABLE",                                        /* 598 */
  "ACDBASSOCVERTEXACTIONPARAM",                               /* 599 */
  "ACDBASSOCVIEWBORDERACTIONPARAM",                           /* 600 */
  "ACDBASSOCVIEWLABELACTIONPARAM",                            /* 601 */
  "ACDBASSOCVIEWREPACTIONBODY",                               /* 602 */
  "ACDBASSOCVIEWREPACTIONPARAM",                              /* 603 */
  "ACDBASSOCVIEWREPHATCHACTIONPARAM",                         /* 604 */
  "ACDBASSOCVIEWREPHATCHMANAGER",                             /* 605 */
  "ACDBASSOCVIEWSTYLEACTIONPARAM",                            /* 606 */
  "ACDBASSOCVIEWSYMBOLACTIONPARAM",                           /* 607 */
  "BASEPOINTPARAMETERENTITY",                                 /* 608 */
  "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",                       /* 609 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 610 */
  "BLOCKALIGNMENTGRIP",                                       /* 611 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 612 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 613 */
  "BLOCKARRAYACTION",                                         /* 614 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 615 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 616 */
  "BLOCKFLIPACTION",                                          /* 617 */
  "BLOCKFLIPGRIP",                                            /* 618 */
  "BLOCKFLIPPARAMETER",                                       /* 619 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 620 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 621 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 622 */
  "BLOCKLINEARGRIP",                                          /* 623 */
  "BLOCKLINEARPARAMETER",                                     /* 624 */
  "BLOCKLOOKUPACTION",                                        /* 625 */
  "BLOCKLOOKUPGRIP",                                          /* 626 */
  "BLOCKLOOKUPPARAMETER",                                     /* 627 */
  "BLOCKMOVEACTION",                                          /* 628 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 629 */
  "BLOCKPOINTPARAMETER",                                      /* 630 */
  "BLOCKPOLARGRIP",                                           /* 631 */
  "BLOCKPOLARPARAMETER",                                      /* 632 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 633 */
  "BLOCKPROPERTIESTABLE",                                     /* 634 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 635 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 636 */
  "ACDB_BLOCKREPRESENTATION_DATA",                            /* 637 */
  "BLOCKROTATEACTION",                                        /* 638 */
  "BLOCKROTATIONGRIP",                                        /* 639 */
  "BLOCKROTATIONPARAMETER",                                   /* 640 */
  "BLOCKSCALEACTION",                                         /* 641 */
  "BLOCKSTRETCHACTION",                                       /* 642 */
  "BLOCKUSERPARAMETER",                                       /* 643 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 644 */
  "BLOCKVISIBILITYGRIP",                                      /* 645 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 646 */
  "BLOCKXYGRIP",                                              /* 647 */
  "BLOCKXYPARAMETER",                                         /* 648 */
  "CAMERA",                                                   /* 649 */
  "CELLSTYLEMAP",                                             /* 650 */
  "ACDBCENTERLINEACTIONBODY",                                 /* 651 */
  "ACDBCENTERMARKACTIONBODY",                                 /* 652 */
  "ACDBCENTERMARKPATTERNACTIONBODY",                          /* 653 */
  "CONTEXTDATAMANAGER",                                       /* 654 */
  "CSACDOCUMENTOPTIONS",                                      /* 655 */
  "ACDBCURVEPATH",                                            /* 656 */
  "DATALINK",                                                 /* 657 */
  "DATATABLE",                                                /* 658 */
  "DBCOLOR",                                                  /* 659 */
  "ACDBDETAILVIEWSTYLE",                                      /* 660 */
  "DGNDEFINITION",                                            /* 661 */
  "DGNUNDERLAY",                                              /* 662 */
  "DICTIONARYVAR",                                            /* 663 */
  "ACDBDICTIONARYWDFLT",                                      /* 664 */
  "DIMASSOC",                                                 /* 665 */
  "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",                        /* 666 */
  "DRAWINGVIEW",                                              /* 667 */
  "DWFDEFINITION",                                            /* 668 */
  "DWFUNDERLAY",                                              /* 669 */
  "ACDB_DYNAMICBLOCKPROXYNODE",                               /* 670 */
  "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",                  /* 671 */
  "ACDBEDGEEXTENSIONACTIONBODY",                              /* 672 */
  "ACAD_EVALUATION_GRAPH",                                    /* 673 */
  "EXTRUDEDSURFACE",                                          /* 674 */
  "ACDB_FCFOBJECTCONTEXTDATA_CLASS",                          /* 675 */
  "FIELD",                                                    /* 676 */
  "FIELDLIST",                                                /* 677 */
  "FLIPPARAMETERENTITY",                                      /* 678 */
  "FLIPACTIONENTITY",                                         /* 679 */
  "ACDBFUSIONBULLETIN",                                       /* 680 */
  "GEODATA",                                                  /* 681 */
  "GEOMAPIMAGE",                                              /* 682 */
  "POSITIONMARKER",                                           /* 683 */
  "GRADIENT_BACKGROUND",                                      /* 684 */
  "GROUND_PLANE_BACKGROUND",                                  /* 685 */
  "HELIX",                                                    /* 686 */
  "RAPIDRTRENDERENVIRONMENT",                                 /* 687 */
  "IDBUFFER",                                                 /* 688 */
  "IMAGE",                                                    /* 689 */
  "IMAGEDEF",                                                 /* 690 */
  "IMAGEDEF_REACTOR",                                         /* 691 */
  "IMAGE_BACKGROUND",                                         /* 692 */
  "IM_STATIC_MAN",                                            /* 693 */
  "INDEX",                                                    /* 694 */
  "LARGE_RADIAL_DIMENSION",                                   /* 695 */
  "LAYER_FILTER",                                             /* 696 */
  "LAYER_INDEX",                                              /* 697 */
  "LAYOUTPRINTCONFIG",                                        /* 698 */
  "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",                       /* 699 */
  "LIGHT",                                                    /* 700 */
  "LIGHTLIST",                                                /* 701 */
  "LINEARPARAMETERENTITY",                                    /* 702 */
  "LOFTEDSURFACE",                                            /* 703 */
  "LSCOMPOUNDCOMPONENT",                                      /* 704 */
  "LSDEFINITION",                                             /* 705 */
  "LSINTERNALCOMPONENT",                                      /* 706 */
  "LSPOINTCOMPONENT",                                         /* 707 */
  "LSSTROKEPATTERNCOMPONENT",                                 /* 708 */
  "LSSYMBOLCOMPONENT",                                        /* 709 */
  "MATERIAL",                                                 /* 710 */
  "MENTALRAYRENDERSETTINGS",                                  /* 711 */
  "MESH",                                                     /* 712 */
  "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",                      /* 713 */
  "MLEADERSTYLE",                                             /* 714 */
  "MOVEACTIONENTITY",                                         /* 715 */
  "ACDBMOTIONPATH",                                           /* 716 */
  "MPOLYGON",                                                 /* 717 */
  "ACDB_MTEXTATTRIBUTEOBJECTCONTEXTDATA_CLASS",               /* 718 */
  "ACDB_MTEXTOBJECTCONTEXTDATA_CLASS",                        /* 719 */
  "MULTILEADER",                                              /* 720 */
  "COORDINATION_MODEL",                                       /* 721 */
  "ACDBNAVISWORKSMODELDEF",                                   /* 722 */
  "ACDBNOTETEMPLATEDATA",                                     /* 723 */
  "NPOCOLLECTION",                                            /* 724 */
  "NURBSURFACE",                                              /* 725 */
  "OBJECT_PTR",                                               /* 726 */
  "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",                       /* 727 */
  "PARTIAL_VIEWING_INDEX",                                    /* 728 */
  "PDFDEFINITION",                                            /* 729 */
  "PDFUNDERLAY",                                              /* 730 */
  "ACDBPERSSUBENTMANAGER",                                    /* 731 */
  "PLANESURFACE",                                             /* 732 */
  "PLOTSETTINGS",                                             /* 733 */
  "POINTCLOUD",                                               /* 734 */
  "ACDBPOINTCLOUDCOLORMAP",                                   /* 735 */
  "POINTCLOUDDEF",                                            /* 736 */
  "POINTCLOUDDEFEX",                                          /* 737 */
  "POINTCLOUDDEF_REACTOR",                                    /* 738 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 739 */
  "POINTCLOUDEX",                                             /* 740 */
  "POINTPARAMETERENTITY",                                     /* 741 */
  "ACDBPOINTPATH",                                            /* 742 */
  "POLARGRIPENTITY",                                          /* 743 */
  "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",                      /* 744 */
  "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",                        /* 745 */
  "RAPIDRTRENDERSETTINGS",                                    /* 746 */
  "RASTERVARIABLES",                                          /* 747 */
  "ACDBREDIRECTIONSSTREAM",                                   /* 748 */
  "ACDBREFERENCEDATA",                                        /* 749 */
  "RENDERENTRY",                                              /* 750 */
  "RENDERENVIRONMENT",                                        /* 751 */
  "RENDERGLOBAL",                                             /* 752 */
  "RENDERSETTINGS",                                           /* 753 */
  "REVOLVEDSURFACE",                                          /* 754 */
  "ROTATIONPARAMETERENTITY",                                  /* 755 */
  "ROTATEACTIONENTITY",                                       /* 756 */
  "RTEXT",                                                    /* 757 */
  "SCALE",                                                    /* 758 */
  "SCALEACTIONENTITY",                                        /* 759 */
  "SECTIONOBJECT",                                            /* 760 */
  "ACDBSECTIONVIEWSTYLE",                                     /* 761 */
  "SECTION_MANAGER",                                          /* 762 */
  "SECTION_SETTINGS",                                         /* 763 */
  "SKYLIGHT_BACKGROUND",                                      /* 764 */
  "ACDBSMARTCENTERACTIONBODY",                                /* 765 */
  "ACDBSMARTCENTERACTIONBODYBASE",                            /* 766 */
  "SOLID_BACKGROUND",                                         /* 767 */
  "SORTENTSTABLE",                                            /* 768 */
  "SPATIAL_FILTER",                                           /* 769 */
  "SPATIAL_INDEX",                                            /* 770 */
  "STRETCHACTIONENTITY",                                      /* 771 */
  "SUN",                                                      /* 772 */
  "SUNSTUDY",                                                 /* 773 */
  "SWEPTSURFACE",                                             /* 774 */
  "ACDBSYMODELSPACEVIEWSELSET",                               /* 775 */
  "ACDBSYNERGYBULLETIN",                                      /* 776 */
  "ACDBSYNERGYMAPPINGS",                                      /* 777 */
  "SYSTEM_VAR_BASE",                                          /* 778 */
  "ACAD_TABLE",                                               /* 779 */
  "TABLECONTENT",                                             /* 780 */
  "TABLEGEOMETRY",                                            /* 781 */
  "TABLESTYLE",                                               /* 782 */
  "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",                         /* 783 */
  "TVDEVICEPROPERTIES",                                       /* 784 */
  "ACDBVIEWREPCUTDEFINITION",                                 /* 785 */
  "ACDBVIEWREPDETAILDEFINITION",                              /* 786 */
  "ACDBVIEWREPFUSIONSOURCE",                                  /* 787 */
  "ACDBVIEWREPIMAGE",                                         /* 788 */
  "ACDBVIEWREPINVENTORSOURCE",                                /* 789 */
  "ACDBVIEWREPMODELPLANEDEF",                                 /* 790 */
  "ACDBVIEWREPMODELSPACESOURCE",                              /* 791 */
  "ACDBVIEWREPORIENTATION",                                   /* 792 */
  "ACDBVIEWREPORIENTATIONDEF",                                /* 793 */
  "ACDBVIEWREPPROJECTIONDEF",                                 /* 794 */
  "ACDBVIEWREPSECTIONDEFINITION",                             /* 795 */
  "ACDBVIEWREPSOURCE",                                        /* 796 */
  "ACDBVIEWREPSOURCEMGR",                                     /* 797 */
  "ACDBVIEWREPSTANDARD",                                      /* 798 */
  "VISIBILITYGRIPENTITY",                                     /* 799 */
  "VISIBILITYPARAMETERENTITY",                                /* 800 */
  "VISUALSTYLE",                                              /* 801 */
  "WIPEOUT",                                                  /* 802 */
  "WIPEOUTVARIABLES",                                         /* 803 */
  "EXACXREFPANELOBJECT",                                      /* 804 */
  "XYPARAMETERENTITY",                                        /* 805 */
  "BREAKDATA",                                                /* 806 */
  "BREAKPOINTREF",                                            /* 807 */
  "FLIPGRIPENTITY",                                           /* 808 */
  "LINEARGRIPENTITY",                                         /* 809 */
  "ROTATIONGRIPENTITY",                                       /* 810 */
  "XYGRIPENTITY",                                             /* 811 */
  "3DLINE",                                                   /* 812 */
  "REPEAT",                                                   /* 813 */
  "ENDREP",                                                   /* 814 */
  "JUMP",                                                     /* 815 */
  "LOAD",                                                     /* 816 */
  "ABSHDRAWINGSETTINGS",                                      /* 817 */
  "ACAECUSTOBJ",                                              /* 818 */
  "ACAEEEMGROBJ",                                             /* 819 */
  "ACAMCOMP",                                                 /* 820 */
  "ACAMCOMPDEF",                                              /* 821 */
  "ACAMCOMPDEFMGR",                                           /* 822 */
  "ACAMCOMPENT",                                              /* 823 */
  "ACAMCOMPENTCLONE",                                         /* 824 */
  "ACAMCONTEXT",                                              /* 825 */
  "ACAMCONTEXTMODELER",                                       /* 826 */
  "ACMBOMSTANDARDANSI",                                       /* 827 */
  "ACMBOMSTANDARDBSI",                                        /* 828 */
  "ACMBOMSTANDARDCSN",                                        /* 829 */
  "ACMBOMSTANDARDDIN",                                        /* 830 */
  "ACMBOMSTANDARDGB",                                         /* 831 */
  "ACMBOMSTANDARDGOST",                                       /* 832 */
  "ACMBOMSTANDARDISO",                                        /* 833 */
  "ACMBOMSTANDARDJIS",                                        /* 834 */
  "ACAMGDIMSTD",                                              /* 835 */
  "ACAMGFILTERDAT",                                           /* 836 */
  "ACAMGFILTEREDHOLECHART",                                   /* 837 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 838 */
  "ACAMGHOLECHARTORIGIN",                                     /* 839 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 840 */
  "ACAMGHOLECHARTPOINT",                                      /* 841 */
  "ACAMGHOLECHARTSTDANSI",                                    /* 842 */
  "ACAMGHOLECHARTSTDBSI",                                     /* 843 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 844 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 845 */
  "ACAMGHOLECHARTSTDGB",                                      /* 846 */
  "ACAMGHOLECHARTSTDGOST",                                    /* 847 */
  "ACAMGHOLECHARTSTDISO",                                     /* 848 */
  "ACAMGHOLECHARTSTDJIS",                                     /* 849 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 850 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 851 */
  "ACAMGHOLECHARTSTDISO",                                     /* 852 */
  "ACAMGLAYSTD",                                              /* 853 */
  "ACAMGRCOMPDEF",                                            /* 854 */
  "ACAMGRCOMPDEFSET",                                         /* 855 */
  "ACAMGTITLESTD",                                            /* 856 */
  "ACAMMVDBACKUPOBJECT",                                      /* 857 */
  "ACAMPROJECT",                                              /* 858 */
  "ACAMSHAFTCOMPDEF",                                         /* 859 */
  "ACAMSTDPCOMPDEF",                                          /* 860 */
  "ACAMWBLOCKTEMPENTS",                                       /* 861 */
  "ACARRAYJIGENTITY",                                         /* 862 */
  "ACCMCONTEXT",                                              /* 863 */
  "ACDBCIRCARCRES",                                           /* 864 */
  "ACDBCYLINDERRES",                                          /* 865 */
  "ACDBDATTGTRES",                                            /* 866 */
  "ACDBDIMENSIONRES",                                         /* 867 */
  "ACDBELLIPSERES",                                           /* 868 */
  "ACDBENTITYCACHE",                                          /* 869 */
  "ACDBFCFRES",                                               /* 870 */
  "ACDBLINERES",                                              /* 871 */
  "ACDBNURBCURVERES",                                         /* 872 */
  "ACDBOPPOLYLINERES",                                        /* 873 */
  "ACDBPOINTRES",                                             /* 874 */
  "ACDBPOLYLINERES",                                          /* 875 */
  "ACDBRESOBJECT",                                            /* 876 */
  "ACDBSOLCIRCARCRES",                                        /* 877 */
  "ACDBSOLELLIPEDGERES",                                      /* 878 */
  "ACDBSOLLINEDGRES",                                         /* 879 */
  "ACDBSOLPLANERES",                                          /* 880 */
  "ACDBSOLSPLINEEDGERES",                                     /* 881 */
  "ACDBSTDPARTRES_ARC",                                       /* 882 */
  "ACDBSTDPARTRES_LINE",                                      /* 883 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 884 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 885 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 886 */
  "ACGREFACADMASTER",                                         /* 887 */
  "ACGREFMASTER",                                             /* 888 */
  "ACIDVIEWARC",                                              /* 889 */
  "ACIDVIEWCIRCLE",                                           /* 890 */
  "ACIDVIEWELLIPSE",                                          /* 891 */
  "ACIDVIEWLINE",                                             /* 892 */
  "ACIDVIEWSPLINE",                                           /* 893 */
  "ACIMDBLSTATICVAR",                                         /* 894 */
  "ACIMINTSTATICVAR",                                         /* 895 */
  "ACIMINTSYSVAR",                                            /* 896 */
  "ACIMREALSYSVAR",                                           /* 897 */
  "ACIMSTATICVAR",                                            /* 898 */
  "ACIMSTRSTATICVAR",                                         /* 899 */
  "ACIMSTRSYSVAR",                                            /* 900 */
  "ACIMSYSVARMAN",                                            /* 901 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 902 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 903 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 904 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 905 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 906 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 907 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 908 */
  "ACMAPLEGENDDBOBJECT",                                      /* 909 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 910 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 911 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 912 */
  "ACMBALLOON",                                               /* 913 */
  "ACMBOM",                                                   /* 914 */
  "ACMBOMROW",                                                /* 915 */
  "ACMBOMROWSTRUCT",                                          /* 916 */
  "ACMBOMSTANDARDANSI",                                       /* 917 */
  "ACMBOMSTANDARDCSN",                                        /* 918 */
  "ACMBOMSTANDARDDIN",                                        /* 919 */
  "ACMBOMSTANDARDISO",                                        /* 920 */
  "ACMCENTERLINESTANDARDANSI",                                /* 921 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 922 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 923 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 924 */
  "ACMCENTERLINESTANDARDGB",                                  /* 925 */
  "ACMCENTERLINESTANDARDISO",                                 /* 926 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 927 */
  "ACMDATADICTIONARY",                                        /* 928 */
  "ACMDATAENTRY",                                             /* 929 */
  "ACMDATAENTRYBLOCK",                                        /* 930 */
  "ACMDATAENTRYPART",                                         /* 931 */
  "ACMDATUMID",                                               /* 932 */
  "ACMDATUMSTANDARDANSI",                                     /* 933 */
  "ACMDATUMSTANDARDBSI",                                      /* 934 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 935 */
  "ACMDATUMSTANDARDCSN",                                      /* 936 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 937 */
  "ACMDATUMSTANDARDDIN",                                      /* 938 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 939 */
  "ACMDATUMSTANDARDGB",                                       /* 940 */
  "ACMDATUMSTANDARDGOST",                                     /* 941 */
  "ACMDATUMSTANDARDISO",                                      /* 942 */
  "ACMDATUMSTANDARDISO2012",                                  /* 943 */
  "ACMDATUMSTANDARDJIS",                                      /* 944 */
  "ACMDATUMTARGET",                                           /* 945 */
  "ACMDETAILSTANDARDANSI",                                    /* 946 */
  "ACMDETAILSTANDARDBSI",                                     /* 947 */
  "ACMDETAILSTANDARDCSN",                                     /* 948 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 949 */
  "ACMDETAILSTANDARDDIN",                                     /* 950 */
  "ACMDETAILSTANDARDGB",                                      /* 951 */
  "ACMDETAILSTANDARDGOST",                                    /* 952 */
  "ACMDETAILSTANDARDISO",                                     /* 953 */
  "ACMDETAILSTANDARDJIS",                                     /* 954 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 955 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 956 */
  "ACMEDGRAPH",                                               /* 957 */
  "ACMEDGRNODE",                                              /* 958 */
  "ACMEDRAWINGMAN",                                           /* 959 */
  "ACMEVIEW",                                                 /* 960 */
  "ACME_DATABASE",                                            /* 961 */
  "ACME_DOCUMENT",                                            /* 962 */
  "ACMFCFRAME",                                               /* 963 */
  "ACMFCFSTANDARDANSI",                                       /* 964 */
  "ACMFCFSTANDARDANSI82",                                     /* 965 */
  "ACMFCFSTANDARDBSI",                                        /* 966 */
  "ACMFCFSTANDARDBSI2013",                                    /* 967 */
  "ACMFCFSTANDARDCSN",                                        /* 968 */
  "ACMFCFSTANDARDCSN2013",                                    /* 969 */
  "ACMFCFSTANDARDDIN",                                        /* 970 */
  "ACMFCFSTANDARDDIN2008",                                    /* 971 */
  "ACMFCFSTANDARDGB",                                         /* 972 */
  "ACMFCFSTANDARDGB2008",                                     /* 973 */
  "ACMFCFSTANDARDGOST",                                       /* 974 */
  "ACMFCFSTANDARDISO",                                        /* 975 */
  "ACMFCFSTANDARDISO2004",                                    /* 976 */
  "ACMFCFSTANDARDISO2012",                                    /* 977 */
  "ACMFCFSTANDARDJIS",                                        /* 978 */
  "ACMFCFSTANDARDJIS98",                                      /* 979 */
  "ACMFEATID",                                                /* 980 */
  "ACMIDSTANDARDANSI",                                        /* 981 */
  "ACMIDSTANDARDANSI82",                                      /* 982 */
  "ACMIDSTANDARDBSI",                                         /* 983 */
  "ACMIDSTANDARDBSI2013",                                     /* 984 */
  "ACMIDSTANDARDCSN",                                         /* 985 */
  "ACMIDSTANDARDCSN2013",                                     /* 986 */
  "ACMIDSTANDARDDIN",                                         /* 987 */
  "ACMIDSTANDARDDIN2008",                                     /* 988 */
  "ACMIDSTANDARDDIN2012",                                     /* 989 */
  "ACMIDSTANDARDGB",                                          /* 990 */
  "ACMIDSTANDARDGB2008",                                      /* 991 */
  "ACMIDSTANDARDGOST",                                        /* 992 */
  "ACMIDSTANDARDISO",                                         /* 993 */
  "ACMIDSTANDARDISO2004",                                     /* 994 */
  "ACMIDSTANDARDISO2012",                                     /* 995 */
  "ACMIDSTANDARDJIS",                                         /* 996 */
  "ACMIDSTANDARDJIS",                                         /* 997 */
  "ACMJOINT",                                                 /* 998 */
  "ACMJOINTSTANDARDGOST",                                     /* 999 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 1000 */
  "ACMNOTESTANDARDANSI",                                      /* 1001 */
  "ACMNOTESTANDARDBSI",                                       /* 1002 */
  "ACMNOTESTANDARDCSN",                                       /* 1003 */
  "ACMNOTESTANDARDDIN",                                       /* 1004 */
  "ACMNOTESTANDARDGB",                                        /* 1005 */
  "ACMNOTESTANDARDGOST",                                      /* 1006 */
  "ACMNOTESTANDARDISO",                                       /* 1007 */
  "ACMNOTESTANDARDJIS",                                       /* 1008 */
  "ACMPARAMPROPMGR",                                          /* 1009 */
  "ACMPARTLIST",                                              /* 1010 */
  "ACMPARTREF",                                               /* 1011 */
  "ACMPICKOBJ",                                               /* 1012 */
  "ACMPPTEMPLATEMGR",                                         /* 1013 */
  "ACMPPVIEWDATAFILER",                                       /* 1014 */
  "ACMSECTIONSTANDARDANSI",                                   /* 1015 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 1016 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 1017 */
  "ACMSECTIONSTANDARDDIN",                                    /* 1018 */
  "ACMSECTIONSTANDARDISO",                                    /* 1019 */
  "ACMSECTIONSTANDARDISO2001",                                /* 1020 */
  "ACMSECTIONSTANDARDANSI",                                   /* 1021 */
  "ACMSECTIONSTANDARDBSI",                                    /* 1022 */
  "ACMSECTIONSTANDARDBSI2001",                                /* 1023 */
  "ACMSECTIONSTANDARDCSN",                                    /* 1024 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 1025 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 1026 */
  "ACMSECTIONSTANDARDDIN",                                    /* 1027 */
  "ACMSECTIONSTANDARDGB",                                     /* 1028 */
  "ACMSECTIONSTANDARDGB1998",                                 /* 1029 */
  "ACMSECTIONSTANDARDGOST",                                   /* 1030 */
  "ACMSECTIONSTANDARDISO",                                    /* 1031 */
  "ACMSECTIONSTANDARDISO2001",                                /* 1032 */
  "ACMSECTIONSTANDARDJIS",                                    /* 1033 */
  "ACMSTANDARDANSI",                                          /* 1034 */
  "ACMSTANDARDBSI",                                           /* 1035 */
  "ACMSTANDARDCSN",                                           /* 1036 */
  "ACMSTANDARDDIN",                                           /* 1037 */
  "ACMSTANDARDGB",                                            /* 1038 */
  "ACMSTANDARDGOST",                                          /* 1039 */
  "ACMSTANDARDISO",                                           /* 1040 */
  "ACMSTANDARDJIS",                                           /* 1041 */
  "ACMSURFSTANDARDANSI",                                      /* 1042 */
  "ACMSURFSTANDARDCSN",                                       /* 1043 */
  "ACMSURFSTANDARDDIN",                                       /* 1044 */
  "ACMSURFSTANDARDGB2006",                                    /* 1045 */
  "ACMSURFSTANDARDISO",                                       /* 1046 */
  "ACMSURFSTANDARDISO2002",                                   /* 1047 */
  "ACMSURFSYM",                                               /* 1048 */
  "ACMSURFSTANDARDANSI",                                      /* 1049 */
  "ACMSURFSTANDARDBSI",                                       /* 1050 */
  "ACMSURFSTANDARDBSI2002",                                   /* 1051 */
  "ACMSURFSTANDARDCSN",                                       /* 1052 */
  "ACMSURFSTANDARDDIN",                                       /* 1053 */
  "ACMSURFSTANDARDDIN2002",                                   /* 1054 */
  "ACMSURFSTANDARDGB",                                        /* 1055 */
  "ACMSURFSTANDARDGOST",                                      /* 1056 */
  "ACMSURFSTANDARDGOST2002",                                  /* 1057 */
  "ACMSURFSTANDARDISO",                                       /* 1058 */
  "ACMSURFSTANDARDISO2002",                                   /* 1059 */
  "ACMSURFSTANDARDJIS",                                       /* 1060 */
  "ACMSURFSTANDARDJIS2003",                                   /* 1061 */
  "ACMTAPERSTANDARDANSI",                                     /* 1062 */
  "ACMTAPERSTANDARDBSI",                                      /* 1063 */
  "ACMTAPERSTANDARDCSN",                                      /* 1064 */
  "ACMTAPERSTANDARDDIN",                                      /* 1065 */
  "ACMTAPERSTANDARDGB",                                       /* 1066 */
  "ACMTAPERSTANDARDGOST",                                     /* 1067 */
  "ACMTAPERSTANDARDISO",                                      /* 1068 */
  "ACMTAPERSTANDARDJIS",                                      /* 1069 */
  "ACMTAPERSYM",                                              /* 1070 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1071 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1072 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1073 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1074 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1075 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1076 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1077 */
  "ACMWELDSTANDARDANSI",                                      /* 1078 */
  "ACMWELDSTANDARDBSI",                                       /* 1079 */
  "ACMWELDSTANDARDCSN",                                       /* 1080 */
  "ACMWELDSTANDARDDIN",                                       /* 1081 */
  "ACMWELDSTANDARDGB",                                        /* 1082 */
  "ACMWELDSTANDARDGOST",                                      /* 1083 */
  "ACMWELDSTANDARDISO",                                       /* 1084 */
  "ACMWELDSTANDARDJIS",                                       /* 1085 */
  "ACMWELDSTANDARDANSI",                                      /* 1086 */
  "ACMWELDSTANDARDCSN",                                       /* 1087 */
  "ACMWELDSTANDARDDIN",                                       /* 1088 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1089 */
  "ACMWELDSTANDARDISO",                                       /* 1090 */
  "ACMWELDSTANDARDISO2013",                                   /* 1091 */
  "ACMWELDSTANDARDISO2019",                                   /* 1092 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1093 */
  "ACMWELDSYM",                                               /* 1094 */
  "ACRFATTGENMGR",                                            /* 1095 */
  "ACRFINSADJ",                                               /* 1096 */
  "ACRFINSADJUSTERMGR",                                       /* 1097 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1098 */
  "ACRFOBJATTMGR",                                            /* 1099 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1100 */
  "AC_AM_2D_XREF_MGR",                                        /* 1101 */
  "AC_AM_BASIC_VIEW",                                         /* 1102 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1103 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1104 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1105 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1106 */
  "AC_AM_DETAIL_VIEW",                                        /* 1107 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1108 */
  "AC_AM_DIRTY_NODES",                                        /* 1109 */
  "AC_AM_HIDE_SITUATION",                                     /* 1110 */
  "AC_AM_MAPPER_CACHE",                                       /* 1111 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1112 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1113 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1114 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1115 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1116 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1117 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1118 */
  "ADAPPL",                                                   /* 1119 */
  "AECC_ALIGNMENT",                                           /* 1120 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1121 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1122 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1123 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1124 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1125 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1126 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1127 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1128 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1129 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1130 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1131 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1132 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1133 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1134 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1135 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1136 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1137 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1138 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1139 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1140 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1141 */
  "AECC_ANNOTATION",                                          /* 1142 */
  "AECC_APPURTENANCE",                                        /* 1143 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1144 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1145 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1146 */
  "AECC_ASSEMBLY",                                            /* 1147 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1148 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1149 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1150 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1151 */
  "AECC_BAND_STYLE",                                          /* 1152 */
  "AECC_BAND_STYLE_SET",                                      /* 1153 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1154 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1155 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1156 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1157 */
  "AECC_CATCHMENT_STYLE",                                     /* 1158 */
  "AECC_CIVILBASESTATE",                                      /* 1159 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1160 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1161 */
  "AECC_CLASS_NODE",                                          /* 1162 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1163 */
  "AECC_COGO_POINT",                                          /* 1164 */
  "AECC_CONTOUR",                                             /* 1165 */
  "AECC_CONTOURVIEW",                                         /* 1166 */
  "AECC_CONTOUR_STYLE",                                       /* 1167 */
  "AECC_CORRIDOR",                                            /* 1168 */
  "AECC_CORRIDOR_STYLE",                                      /* 1169 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1170 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1171 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1172 */
  "AECC_CURVE_TABLE",                                         /* 1173 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1174 */
  "AECC_DB_CFDBDATA",                                         /* 1175 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1176 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1177 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1178 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1179 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1180 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1181 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1182 */
  "AECC_DICT_RECORD",                                         /* 1183 */
  "AECC_DISP_REP",                                            /* 1184 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1185 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1186 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1187 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1188 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1189 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1190 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1191 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1192 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1193 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1194 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1195 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1196 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1197 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1198 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1199 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1200 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1201 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1202 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1203 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1204 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1205 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1206 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1207 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1208 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1209 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1210 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1211 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1212 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1213 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1214 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1215 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1216 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1217 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1218 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1219 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1220 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1221 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1222 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1223 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1224 */
  "AECC_DISP_REP_FACE",                                       /* 1225 */
  "AECC_DISP_REP_FEATURE",                                    /* 1226 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1227 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1228 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1229 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1230 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1231 */
  "AECC_DISP_REP_FITTING",                                    /* 1232 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1233 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1234 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1235 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1236 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1237 */
  "AECC_DISP_REP_GRADING",                                    /* 1238 */
  "AECC_DISP_REP_GRAPH",                                      /* 1239 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1240 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1241 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1242 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1243 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1244 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1245 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1246 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1247 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1248 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1249 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1250 */
  "AECC_DISP_REP_LABELING",                                   /* 1251 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1252 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1253 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1254 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1255 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1256 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1257 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1258 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1259 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1260 */
  "AECC_DISP_REP_NETWORK",                                    /* 1261 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1262 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1263 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1264 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1265 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1266 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1267 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1268 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1269 */
  "AECC_DISP_REP_PIPE",                                       /* 1270 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1271 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1272 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1273 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1274 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1275 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1276 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1277 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1278 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1279 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1280 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1281 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1282 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1283 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1284 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1285 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1286 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1287 */
  "AECC_DISP_REP_PROFILE",                                    /* 1288 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1289 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1290 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1291 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1292 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1293 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1294 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1295 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1296 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1297 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1298 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1299 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1300 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1301 */
  "AECC_DISP_REP_SECTION",                                    /* 1302 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1303 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1304 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1305 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1306 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1307 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1308 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1309 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1310 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1311 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1312 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1313 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1314 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1315 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1316 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1317 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1318 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1319 */
  "AECC_DISP_REP_SHEET",                                      /* 1320 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1321 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1322 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1323 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1324 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1325 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1326 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1327 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1328 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1329 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1330 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1331 */
  "AECC_DISP_REP_SURFACE",                                    /* 1332 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1333 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1334 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1335 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1336 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1337 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1338 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1339 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1340 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1341 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1342 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1343 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1344 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1345 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1346 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1347 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1348 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1349 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1350 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1351 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1352 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1353 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1354 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1355 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1356 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1357 */
  "AECC_ENTITY",                                              /* 1358 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1359 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1360 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1361 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1362 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1363 */
  "AECC_FCCL_INFOS",                                          /* 1364 */
  "AECC_FEATURE",                                             /* 1365 */
  "AECC_FEATURELINE_STYLE",                                   /* 1366 */
  "AECC_FEATURE_LABEL",                                       /* 1367 */
  "AECC_FEATURE_LINE",                                        /* 1368 */
  "AECC_FEATURE_STYLE",                                       /* 1369 */
  "AECC_FITTING",                                             /* 1370 */
  "AECC_FITTING_LABEL",                                       /* 1371 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1372 */
  "AECC_FITTING_STYLE",                                       /* 1373 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1374 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1375 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1376 */
  "AECC_GEO",                                                 /* 1377 */
  "AECC_GEO_AEC",                                             /* 1378 */
  "AECC_GRADEVIEW",                                           /* 1379 */
  "AECC_GRADING",                                             /* 1380 */
  "AECC_GRADING_CRITERIA",                                    /* 1381 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1382 */
  "AECC_GRADING_GROUP",                                       /* 1383 */
  "AECC_GRADING_STYLE",                                       /* 1384 */
  "AECC_GRAPH",                                               /* 1385 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1386 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1387 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1388 */
  "AECC_GRAPH_STYLE",                                         /* 1389 */
  "AECC_GRID_SURFACE",                                        /* 1390 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1391 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1392 */
  "AECC_INTERFERENCE",                                        /* 1393 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1394 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1395 */
  "AECC_INTERSECTION",                                        /* 1396 */
  "AECC_INTERSECTION_BASE",                                   /* 1397 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1398 */
  "AECC_INTERSECTION_STYLE",                                  /* 1399 */
  "AECC_LABEL",                                               /* 1400 */
  "AECC_LABELING",                                            /* 1401 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1402 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1403 */
  "AECC_LABEL_NODE",                                          /* 1404 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1405 */
  "AECC_LABEL_STYLE",                                         /* 1406 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1407 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1408 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1409 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1410 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1411 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1412 */
  "AECC_LEGEND_TABLE",                                        /* 1413 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1414 */
  "AECC_LINE_TABLE",                                          /* 1415 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1416 */
  "AECC_MAPCHECK",                                            /* 1417 */
  "AECC_MARKER_STYLE",                                        /* 1418 */
  "AECC_MASSHAULLINE",                                        /* 1419 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1420 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1421 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1422 */
  "AECC_MATCHLINE",                                           /* 1423 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1424 */
  "AECC_MATCHLINE_STYLE",                                     /* 1425 */
  "AECC_MATERIAL_STYLE",                                      /* 1426 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1427 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1428 */
  "AECC_NETWORK",                                             /* 1429 */
  "AECC_NETWORK_BASE",                                        /* 1430 */
  "AECC_NETWORK_PART",                                        /* 1431 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1432 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1433 */
  "AECC_NETWORK_PART_DEF",                                    /* 1434 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1435 */
  "AECC_NETWORK_PART_LIST",                                   /* 1436 */
  "AECC_NETWORK_PART_RULES",                                  /* 1437 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1438 */
  "AECC_NETWORK_RULE",                                        /* 1439 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1440 */
  "AECC_OBJECT",                                              /* 1441 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1442 */
  "AECC_PARCEL",                                              /* 1443 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1444 */
  "AECC_PARCEL_NODE",                                         /* 1445 */
  "AECC_PARCEL_SEGMENT",                                      /* 1446 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1447 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1448 */
  "AECC_PARCEL_STYLE",                                        /* 1449 */
  "AECC_PARCEL_TABLE",                                        /* 1450 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1451 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1452 */
  "AECC_PART_SECTION_LABEL",                                  /* 1453 */
  "AECC_PART_SIZE_FILTER",                                    /* 1454 */
  "AECC_PIPE",                                                /* 1455 */
  "AECC_PIPE_LABEL",                                          /* 1456 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1457 */
  "AECC_PIPE_RULES",                                          /* 1458 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1459 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1460 */
  "AECC_PIPE_STYLE",                                          /* 1461 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1462 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1463 */
  "AECC_PLANPROD",                                            /* 1464 */
  "AECC_POINT",                                               /* 1465 */
  "AECC_POINTCLOUD_DATA",                                     /* 1466 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1467 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1468 */
  "AECC_POINTVIEW",                                           /* 1469 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1470 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1471 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1472 */
  "AECC_POINT_GROUP",                                         /* 1473 */
  "AECC_POINT_GROUP_NODE",                                    /* 1474 */
  "AECC_POINT_NODE",                                          /* 1475 */
  "AECC_POINT_PG",                                            /* 1476 */
  "AECC_POINT_STYLE",                                         /* 1477 */
  "AECC_POINT_TABLE",                                         /* 1478 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1479 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1480 */
  "AECC_PRESSUREPIPE",                                        /* 1481 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1482 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1483 */
  "AECC_PRESSURE_PART",                                       /* 1484 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1485 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1486 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1487 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1488 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1489 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1490 */
  "AECC_PROFILE",                                             /* 1491 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1492 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1493 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1494 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1495 */
  "AECC_PROFILE_CROSSING",                                    /* 1496 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1497 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1498 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1499 */
  "AECC_PROFILE_PROJECTION",                                  /* 1500 */
  "AECC_PROFILE_STYLE",                                       /* 1501 */
  "AECC_PROFILE_VIEW",                                        /* 1502 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1503 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1504 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1505 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1506 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1507 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1508 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1509 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1510 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1511 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1512 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1513 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1514 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1515 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1516 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1517 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1518 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1519 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1520 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1521 */
  "AECC_QUERY_STATEMENT",                                     /* 1522 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1523 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1524 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1525 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1526 */
  "AECC_ROADWAYSTATE",                                        /* 1527 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1528 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1529 */
  "AECC_RUNTIMESTATE",                                        /* 1530 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1531 */
  "AECC_SAMPLE_LINE",                                         /* 1532 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1533 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1534 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1535 */
  "AECC_SECTION",                                             /* 1536 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1537 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1538 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1539 */
  "AECC_SECTION_CORRIDOR",                                    /* 1540 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1541 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1542 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1543 */
  "AECC_SECTION_LABEL_SET",                                   /* 1544 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1545 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1546 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1547 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1548 */
  "AECC_SECTION_PROJECTION",                                  /* 1549 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1550 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1551 */
  "AECC_SECTION_STYLE",                                       /* 1552 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1553 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1554 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1555 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1556 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1557 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1558 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1559 */
  "AECC_SETTINGS_NODE",                                       /* 1560 */
  "AECC_SHEET",                                               /* 1561 */
  "AECC_SHEET_STYLE",                                         /* 1562 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1563 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1564 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1565 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1566 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1567 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1568 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1569 */
  "AECC_STRUCTURE",                                           /* 1570 */
  "AECC_STRUCTURE_LABEL",                                     /* 1571 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1572 */
  "AECC_STRUCTURE_RULES",                                     /* 1573 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1574 */
  "AECC_STUCTURE_STYLE",                                      /* 1575 */
  "AECC_STYLE",                                               /* 1576 */
  "AECC_SUBASSEMBLY",                                         /* 1577 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1578 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1579 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1580 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1581 */
  "AECC_SURFACE",                                             /* 1582 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1583 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1584 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1585 */
  "AECC_SURFACE_STYLE",                                       /* 1586 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1587 */
  "AECC_SVFIGURE",                                            /* 1588 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1589 */
  "AECC_SVFIGURE_STYLE",                                      /* 1590 */
  "AECC_SVNETWORK",                                           /* 1591 */
  "AECC_SVNETWORK_STYLE",                                     /* 1592 */
  "AECC_TABLE",                                               /* 1593 */
  "AECC_TABLE_STYLE",                                         /* 1594 */
  "AECC_TAG_MANAGER",                                         /* 1595 */
  "AECC_TIN_SURFACE",                                         /* 1596 */
  "AECC_TREE_NODE",                                           /* 1597 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1598 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1599 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1600 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1601 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1602 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1603 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1604 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1605 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1606 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1607 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1608 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1609 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1610 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1611 */
  "AECC_VIEWFRAME",                                           /* 1612 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1613 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1614 */
  "AECC_VIEWPORT_NODE",                                       /* 1615 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1616 */
  "AECC_XTREE_NODE",                                          /* 1617 */
  "AECIDBCOLOR",                                              /* 1618 */
  "AECIDBCOLORMAP",                                           /* 1619 */
  "AECIDBEMBEDDEDIMAGEDATA",                                  /* 1620 */
  "AECIDBEMBEDDEDRASTERIMAGE",                                /* 1621 */
  "AECIDBEMBEDDEDRASTERIMAGEDEF",                             /* 1622 */
  "AECIDBRASTERIMAGEDEF",                                     /* 1623 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1624 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1625 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1626 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1627 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1628 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1629 */
  "AECS_DISP_REP_MEMBER",                                     /* 1630 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1631 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1632 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1633 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1634 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1635 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1636 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1637 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1638 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1639 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1640 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1641 */
  "AECS_MEMBER",                                              /* 1642 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1643 */
  "AECS_MEMBER_STYLE",                                        /* 1644 */
  "AEC_2DSECTION_STYLE",                                      /* 1645 */
  "AEC_2D_SECTION",                                           /* 1646 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1647 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1648 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1649 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1650 */
  "AEC_AECDBAREASTYLE",                                       /* 1651 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1652 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1653 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1654 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1655 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1656 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1657 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1658 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1659 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1660 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1661 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1662 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1663 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1664 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1665 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1666 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1667 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1668 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1669 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1670 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1671 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1672 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1673 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1674 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1675 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1676 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1677 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1678 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1679 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1680 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1681 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1682 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1683 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1684 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1685 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1686 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1687 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1688 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1689 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1690 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1691 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1692 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1693 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1694 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1695 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1696 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1697 */
  "AEC_AECDBZONEDEF",                                         /* 1698 */
  "AEC_AECDBZONESTYLE",                                       /* 1699 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1700 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1701 */
  "AEC_ANCHOR",                                               /* 1702 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1703 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1704 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1705 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1706 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1707 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1708 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1709 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1710 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1711 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1712 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1713 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1714 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1715 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1716 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1717 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1718 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1719 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1720 */
  "AEC_ANCHOR_RAILING",                                       /* 1721 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1722 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1723 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1724 */
  "AEC_ANCHOR_TO_REF",                                        /* 1725 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1726 */
  "AEC_AREA",                                                 /* 1727 */
  "AEC_AREAGROUP",                                            /* 1728 */
  "AEC_BDG_ELEVLINE",                                         /* 1729 */
  "AEC_BDG_SECTION",                                          /* 1730 */
  "AEC_BDG_SECTIONLINE",                                      /* 1731 */
  "AEC_BLOCK_REF",                                            /* 1732 */
  "AEC_BLOCK_REF_PATH",                                       /* 1733 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1734 */
  "AEC_CAMERA",                                               /* 1735 */
  "AEC_CEILING_GRID",                                         /* 1736 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1737 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1738 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1739 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1740 */
  "AEC_CLIP_VOLUME",                                          /* 1741 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1742 */
  "AEC_COLUMN_GRID",                                          /* 1743 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1744 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1745 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1746 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1747 */
  "AEC_CVSECTIONVIEW",                                        /* 1748 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1749 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1750 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1751 */
  "AEC_DC_CONTENT",                                           /* 1752 */
  "AEC_DICT_RECORD",                                          /* 1753 */
  "AEC_DIMENSION_GROUP",                                      /* 1754 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1755 */
  "AEC_DIM_STYLE",                                            /* 1756 */
  "AEC_DISPLAYTHEME",                                         /* 1757 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1758 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1759 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1760 */
  "AEC_DISP_PROPS",                                           /* 1761 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1762 */
  "AEC_DISP_PROPS_AREA",                                      /* 1763 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1764 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1765 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1766 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1767 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1768 */
  "AEC_DISP_PROPS_DIM",                                       /* 1769 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1770 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1771 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1772 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1773 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1774 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1775 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1776 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1777 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1778 */
  "AEC_DISP_PROPS_ENT",                                       /* 1779 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1780 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1781 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1782 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1783 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1784 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1785 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1786 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1787 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1788 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1789 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1790 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1791 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1792 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1793 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1794 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1795 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1796 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1797 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1798 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1799 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1800 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1801 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1802 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1803 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1804 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1805 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1806 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1807 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1808 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1809 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1810 */
  "AEC_DISP_PROPS_WALL",                                      /* 1811 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1812 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1813 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1814 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1815 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1816 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1817 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1818 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1819 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1820 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1821 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1822 */
  "AEC_DISP_REP",                                             /* 1823 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1824 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1825 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1826 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1827 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1828 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1829 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1830 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1831 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1832 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1833 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1834 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1835 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1836 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1837 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1838 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1839 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1840 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1841 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1842 */
  "AEC_DISP_REP_AREA",                                        /* 1843 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1844 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1845 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1846 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1847 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1848 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1849 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1850 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1851 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1852 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1853 */
  "AEC_DISP_REP_CAMERA",                                      /* 1854 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1855 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1856 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1857 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1858 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1859 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1860 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1861 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1862 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1863 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1864 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1865 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1866 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1867 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1868 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1869 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1870 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1871 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1872 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1873 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1874 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1875 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1876 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1877 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1878 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1879 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1880 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1881 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1882 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1883 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1884 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1885 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1886 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1887 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1888 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1889 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1890 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1891 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1892 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1893 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1894 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1895 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1896 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1897 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1898 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1899 */
  "AEC_DISP_REP_CONFIG",                                      /* 1900 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1901 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1902 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1903 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1904 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1905 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1906 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1907 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1908 */
  "AEC_DISP_REP_DOOR",                                        /* 1909 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1910 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1911 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1912 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1913 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1914 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1915 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1916 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1917 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1918 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1919 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1920 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1921 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1922 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1923 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1924 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1925 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1926 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1927 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1928 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1929 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1930 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1931 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1932 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1933 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1934 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1935 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1936 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1937 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1938 */
  "AEC_DISP_REP_OPENING",                                     /* 1939 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1940 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1941 */
  "AEC_DISP_REP_POLYGON",                                     /* 1942 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1943 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1944 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1945 */
  "AEC_DISP_REP_RAILING",                                     /* 1946 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1947 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1948 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1949 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1950 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1951 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1952 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1953 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1954 */
  "AEC_DISP_REP_ROOF",                                        /* 1955 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1956 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1957 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1958 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1959 */
  "AEC_DISP_REP_SET",                                         /* 1960 */
  "AEC_DISP_REP_SLAB",                                        /* 1961 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1962 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1963 */
  "AEC_DISP_REP_SLICE",                                       /* 1964 */
  "AEC_DISP_REP_SPACE",                                       /* 1965 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1966 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1967 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1968 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1969 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1970 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1971 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1972 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1973 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1974 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1975 */
  "AEC_DISP_REP_STAIR",                                       /* 1976 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1977 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1978 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1979 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1980 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1981 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1982 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1983 */
  "AEC_DISP_REP_WALL",                                        /* 1984 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1985 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1986 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1987 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1988 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1989 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1990 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1991 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1992 */
  "AEC_DISP_REP_WINDOW",                                      /* 1993 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1994 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1995 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1996 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1997 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1998 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1999 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 2000 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 2001 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 2002 */
  "AEC_DISP_REP_ZONE",                                        /* 2003 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 2004 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 2005 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 2006 */
  "AEC_DISPREPWALLXSECTION",                                  /* 2007 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 2008 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 2009 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 2010 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 2011 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 2012 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 2013 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 2014 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 2015 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 2016 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 2017 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 2018 */
  "AEC_DOOR",                                                 /* 2019 */
  "AEC_DOOR_STYLE",                                           /* 2020 */
  "AEC_ENDCAP_STYLE",                                         /* 2021 */
  "AEC_ENTITY",                                               /* 2022 */
  "AEC_ENT_REF",                                              /* 2023 */
  "AEC_FRAME_DEF",                                            /* 2024 */
  "AEC_GEO",                                                  /* 2025 */
  "AEC_GRID_ASSEMBLY",                                        /* 2026 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 2027 */
  "AEC_LAYERKEY_STYLE",                                       /* 2028 */
  "AEC_LAYOUT_CURVE",                                         /* 2029 */
  "AEC_LAYOUT_GRID2D",                                        /* 2030 */
  "AEC_LAYOUT_GRID3D",                                        /* 2031 */
  "AEC_LAYOUT_TOOL",                                          /* 2032 */
  "AEC_LIST_DEF",                                             /* 2033 */
  "AEC_LIST_DEF",                                             /* 2034 */
  "AEC_MASKBLOCK_DEF",                                        /* 2035 */
  "AEC_MASKBLOCK_REF",                                        /* 2036 */
  "AEC_MASS_ELEM",                                            /* 2037 */
  "AEC_MASS_ELEM_STYLE",                                      /* 2038 */
  "AEC_MASS_GROUP",                                           /* 2039 */
  "AEC_MATERIAL_DEF",                                         /* 2040 */
  "AEC_MVBLOCK_DEF",                                          /* 2041 */
  "AEC_MVBLOCK_REF",                                          /* 2042 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 2043 */
  "AEC_OBJECT",                                               /* 2044 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 2045 */
  "AEC_OPENFILLER",                                           /* 2046 */
  "AEC_OPENING",                                              /* 2047 */
  "AEC_OPENINGBASE",                                          /* 2048 */
  "AEC_POINT",                                                /* 2049 */
  "AEC_POLYGON",                                              /* 2050 */
  "AEC_POLYGON_STYLE",                                        /* 2051 */
  "AEC_PROFILE_DEF",                                          /* 2052 */
  "AEC_PROPERTY_SET_DEF",                                     /* 2053 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 2054 */
  "AEC_RAILING",                                              /* 2055 */
  "AEC_RAILING_STYLE",                                        /* 2056 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 2057 */
  "AEC_REF_DOC",                                              /* 2058 */
  "AEC_ROOF",                                                 /* 2059 */
  "AEC_ROOFSLAB",                                             /* 2060 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2061 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2062 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2063 */
  "AEC_SCHEDULE_TABLE",                                       /* 2064 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2065 */
  "AEC_SLAB",                                                 /* 2066 */
  "AEC_SLABBASE",                                             /* 2067 */
  "AEC_SLABEDGE_STYLE",                                       /* 2068 */
  "AEC_SLAB_STYLE",                                           /* 2069 */
  "AEC_SLICE",                                                /* 2070 */
  "AEC_SPACE",                                                /* 2071 */
  "AEC_SPACE_BOUNDARY",                                       /* 2072 */
  "AEC_SPACE_STYLES",                                         /* 2073 */
  "AEC_STAIR",                                                /* 2074 */
  "AEC_STAIR_STYLE",                                          /* 2075 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2076 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2077 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2078 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2079 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2080 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2081 */
  "AEC_TEXT_NOTE",                                            /* 2082 */
  "AEC_VARS",                                                 /* 2083 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2084 */
  "AEC_VARS_ARCHBASE",                                        /* 2085 */
  "AEC_VARS_DWG_SETUP",                                       /* 2086 */
  "AEC_VARS_MUNICH",                                          /* 2087 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2088 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2089 */
  "AEC_WALL",                                                 /* 2090 */
  "AEC_WALLMOD_STYLE",                                        /* 2091 */
  "AEC_WALL_STYLE",                                           /* 2092 */
  "AEC_WINDOW",                                               /* 2093 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2094 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2095 */
  "AEC_WINDOW_STYLE",                                         /* 2096 */
  "AEC_ZONE",                                                 /* 2097 */
  "ALIGNMENTGRIPENTITY",                                      /* 2098 */
  "AMCONTEXTMGR",                                             /* 2099 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2100 */
  "AMDTADMENUSTATE",                                          /* 2101 */
  "AMDTAMMENUSTATE",                                          /* 2102 */
  "AMDTANNOTATIONLABEL",                                      /* 2103 */
  "AMDTBROWSERDBTAB",                                         /* 2104 */
  "AMDTDETAILSYM",                                            /* 2105 */
  "AMDTDETAILSYMLABEL",                                       /* 2106 */
  "AMDTDMMENUSTATE",                                          /* 2107 */
  "AMDTEDGELIBOBJECT",                                        /* 2108 */
  "AMDTEDGELIBRARY",                                          /* 2109 */
  "AMDTEDGESTANDARDDIN",                                      /* 2110 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2111 */
  "AMDTEDGESTANDARDGB",                                       /* 2112 */
  "AMDTEDGESTANDARDGOST",                                     /* 2113 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2114 */
  "AMDTEDGESTANDARDISO",                                      /* 2115 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2116 */
  "AMDTEDGESTANDARDJIS",                                      /* 2117 */
  "AMDTEDGESYM",                                              /* 2118 */
  "AMDTFCFLIBOBJECT",                                         /* 2119 */
  "AMDTFCFLIBRARY",                                           /* 2120 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2121 */
  "AMDTGROUPOBJECT",                                          /* 2122 */
  "AMDTINTERNALREACTOR",                                      /* 2123 */
  "AMDTITEMFILTER",                                           /* 2124 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2125 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2126 */
  "AMDTITEMFILTERPARTS",                                      /* 2127 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2128 */
  "AMDTJOINTLIBOBJECT",                                       /* 2129 */
  "AMDTJOINTLIBRARY",                                         /* 2130 */
  "AMDTMCOMMENUSTATE",                                        /* 2131 */
  "AMDTMENUSTATEMGR",                                         /* 2132 */
  "AMDTNAMEDATTR",                                            /* 2133 */
  "AMDTNOTE",                                                 /* 2134 */
  "AMDTNOTETEMPLATEDB",                                       /* 2135 */
  "AMDTRANGEFLTR",                                            /* 2136 */
  "AMDTSECTIONSYM",                                           /* 2137 */
  "AMDTSECTIONSYMLABEL",                                      /* 2138 */
  "AMDTSHEETFLTR",                                            /* 2139 */
  "AMDTSURFPROCESS",                                          /* 2140 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2141 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2142 */
  "AMDTSYSATTR",                                              /* 2143 */
  "AMDTVIEWFLTR",                                             /* 2144 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2145 */
  "AMDTWELDINGLIBRARY",                                       /* 2146 */
  "AMGCAMSYMDIAGRAM",                                         /* 2147 */
  "AMGCAMSYMFLATCAM",                                         /* 2148 */
  "AMGCAMSYMFOLLOWER",                                        /* 2149 */
  "AMGCAMSYMTABLE",                                           /* 2150 */
  "AMGOBJPROPCFG",                                            /* 2151 */
  "AMGSETTINGSOBJ",                                           /* 2152 */
  "AMIMASTER",                                                /* 2153 */
  "AM_ADCIRCTRLINE",                                          /* 2154 */
  "AM_ADLINCTRLINE",                                          /* 2155 */
  "AM_BASE_VIEW",                                             /* 2156 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2157 */
  "AM_CLDFLTS",                                               /* 2158 */
  "AM_DRAWING_MGR",                                           /* 2159 */
  "AM_DWGMGR_NAME",                                           /* 2160 */
  "AM_DWG_DOCUMENT",                                          /* 2161 */
  "AM_DWG_SHEET",                                             /* 2162 */
  "AM_DWG_VIEWPORT",                                          /* 2163 */
  "AM_GREF_AXIS",                                             /* 2164 */
  "AM_GREF_PLANE",                                            /* 2165 */
  "AM_ORTHO_VIEW",                                            /* 2166 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2167 */
  "AM_VIEWDIMDIAMETER",                                       /* 2168 */
  "AM_VIEWDIMLINEAR",                                         /* 2169 */
  "AM_VIEWDIMPARMAP",                                         /* 2170 */
  "ACDBASSOCBOOLOPERACTIONBODY",                              /* 2171 */
  "ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY",                /* 2172 */
  "ACDBASSOCIMPLIEDSURFACEORSOLIDACTIONBODY",                 /* 2173 */
  "ACDBASSOCINVENTORPERSSUBENTIDMANAGER",                     /* 2174 */
  "ACDBASSOCPOSITIONENTITYACTIONBODY",                        /* 2175 */
  "ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER",               /* 2176 */
  "BINRECORD",                                                /* 2177 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2178 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2179 */
  "CATALOGSTATE",                                             /* 2180 */
  "CBROWSERAPPOBJECT",                                        /* 2181 */
  "DEPMGR",                                                   /* 2182 */
  "DMBASEELEMENT",                                            /* 2183 */
  "DMDEFAULTSTYLE",                                           /* 2184 */
  "DMLEGEND",                                                 /* 2185 */
  "DMMAP",                                                    /* 2186 */
  "DMMAPMANAGER",                                             /* 2187 */
  "DMSTYLECATEGORY",                                          /* 2188 */
  "DMSTYLELIBRARY",                                           /* 2189 */
  "DMSTYLEREFERENCE",                                         /* 2190 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2191 */
  "DMSURROGATESTYLESETS",                                     /* 2192 */
  "DM_PLACEHOLDER",                                           /* 2193 */
  "EXACTERMXREFMAP",                                          /* 2194 */
  "EXACXREFPANELOBJECT",                                      /* 2195 */
  "EXPO_NOTIFYBLOCK",                                         /* 2196 */
  "EXPO_NOTIFYHALL",                                          /* 2197 */
  "EXPO_NOTIFYPILLAR",                                        /* 2198 */
  "EXPO_NOTIFYSTAND",                                         /* 2199 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2200 */
  "GSMANAGER",                                                /* 2201 */
  "IDWSTREAM",                                                /* 2202 */
  "IDWVERSION",                                               /* 2203 */
  "IRD_DSC_DICT",                                             /* 2204 */
  "IRD_DSC_RECORD",                                           /* 2205 */
  "IRD_OBJ_RECORD",                                           /* 2206 */
  "MAPFSMRVOBJECT",                                           /* 2207 */
  "MAPGWSUNDOOBJECT",                                         /* 2208 */
  "MAPIAMMOUDLE",                                             /* 2209 */
  "MAPIAMMOUDLE",                                             /* 2210 */
  "MAPMETADATAOBJECT",                                        /* 2211 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2212 */
  "McDbContainer2",                                           /* 2213 */
  "McDbMarker",                                               /* 2214 */
  "NAMEDAPPL",                                                /* 2215 */
  "NEWSTDPARTPARLIST",                                        /* 2216 */
  "NOTEPOSITION",                                             /* 2217 */
  "OBJCLONER",                                                /* 2218 */
  "PARAMMGR",                                                 /* 2219 */
  "PARAMSCOPE",                                               /* 2220 */
  "PILLAR",                                                   /* 2221 */
  "STDPART2D",                                                /* 2222 */
  "TCH_ARROW",                                                /* 2223 */
  "TCH_AXIS_LABEL",                                           /* 2224 */
  "TCH_BLOCK_INSERT",                                         /* 2225 */
  "TCH_COLUMN",                                               /* 2226 */
  "TCH_DBCONFIG",                                             /* 2227 */
  "TCH_DIMENSION2",                                           /* 2228 */
  "TCH_DRAWINGINDEX",                                         /* 2229 */
  "TCH_HANDRAIL",                                             /* 2230 */
  "TCH_LINESTAIR",                                            /* 2231 */
  "TCH_OPENING",                                              /* 2232 */
  "TCH_RECTSTAIR",                                            /* 2233 */
  "TCH_SLAB",                                                 /* 2234 */
  "TCH_SPACE",                                                /* 2235 */
  "TCH_TEXT",                                                 /* 2236 */
  "TCH_WALL",                                                 /* 2237 */
  "TGrupoPuntos",                                             /* 2238 */
  "VAACIMAGEINVENTORY",                                       /* 2239 */
  "VAACXREFPANELOBJECT",                                      /* 2240 */
  "VIEWREP",                                                  /* 2241 */
  "VIEWREPBLOCKREFERENCE",                                    /* 2242 */
  // clang-format: on
  /* End auto-generated dxfnames */
};

/* Find the dxfname for our internal object/entity name.
 * The reverse of the _alias() functions, replaces dxf_encode_alias (name).
 * Only needed for the add API.
 * Some names return either NULL or one of many possibilities,
 * like UNDERLAY => PDFUNDERLAY.
 */
const char *
dwg_type_dxfname (const Dwg_Object_Type type)
{
  if (type <= DWG_TYPE_LAYOUT)
    return _dwg_dxfnames_fixed[type];
  else if ((unsigned)type >= 500 && type <= DWG_TYPE_XYGRIPENTITY)
    return _dwg_dxfnames_variable[type - 500];
  // DWG_TYPE_PROXY_ENTITY = 0x1f2, /* 498 */
  // DWG_TYPE_PROXY_OBJECT = 0x1f3, /* 499 */
  else if (type == DWG_TYPE_PROXY_ENTITY)
    return "ACAD_PROXY_ENTITY";
  else if (type == DWG_TYPE_PROXY_OBJECT)
    return "ACAD_PROXY_OBJECT";
  else if (type == DWG_TYPE_FREED || type == DWG_TYPE_UNKNOWN_ENT
           || type == DWG_TYPE_UNKNOWN_OBJ)
    return NULL;
  else
    {
      // LOG_ERROR ("Unknown object type %d", type);
      return NULL;
    }
}

// expand aliases: name => CLASSES.dxfname
static const char *
dxf_encode_alias (char *restrict name)
{
  if (strEQc (name, "DICTIONARYWDFLT"))
    return "ACDBDICTIONARYWDFLT";
  else if (strEQc (name, "SECTIONVIEWSTYLE"))
    return "ACDBSECTIONVIEWSTYLE";
  else if (strEQc (name, "PLACEHOLDER"))
    return "ACDBPLACEHOLDER";
  else if (strEQc (name, "DETAILVIEWSTYLE"))
    return "ACDBDETAILVIEWSTYLE";
  else if (strEQc (name, "ASSOCPERSSUBENTMANAGER"))
    return "ACDBASSOCPERSSUBENTMANAGER";
  else if (strEQc (name, "EVALUATION_GRAPH"))
    return "ACAD_EVALUATION_GRAPH";
  else if (strEQc (name, "ASSOCACTION"))
    return "ACDBASSOCACTION";
  else if (strEQc (name, "ASSOCALIGNEDDIMACTIONBODY"))
    return "ACDBASSOCALIGNEDDIMACTIONBODY";
  else if (strEQc (name, "ASSOCOSNAPPOINTREFACTIONPARAM"))
    return "ACDBASSOCOSNAPPOINTREFACTIONPARAM";
  else if (strEQc (name, "ASSOCVERTEXACTIONPARAM"))
    return "ACDBASSOCVERTEXACTIONPARAM";
  else if (strEQc (name, "ASSOCGEOMDEPENDENCY"))
    return "ACDBASSOCGEOMDEPENDENCY";
  else if (strEQc (name, "ASSOCDEPENDENCY"))
    return "ACDBASSOCDEPENDENCY";
  else if (strEQc (name, "TABLE"))
    return "ACAD_TABLE";
  else
    return NULL;
}

Dwg_Class *
dwg_encode_get_class (Dwg_Data *dwg, Dwg_Object *obj)
{
  int i;
  Dwg_Class *klass = NULL;
  if (!dwg || !dwg->dwg_class)
    return NULL;
  // Several classes can have the same dxfname: keep the class of the type.
  // Not with indxf, which has a different class order.
  if (obj->dxfname && !(dwg->opts & DWG_OPTS_IN) && obj->type >= 500
      && obj->type - 500 < dwg->num_classes)
    {
      klass = &dwg->dwg_class[obj->type - 500];
      if (klass->dxfname && strEQ (obj->dxfname, klass->dxfname))
        return klass;
      klass = NULL;
    }
  if (obj->dxfname) // search class by name, not offset
    {
      int invalid_klass = 0;
      for (i = 0; i < dwg->num_classes; i++)
        {
          klass = &dwg->dwg_class[i];
          if (!klass->dxfname)
            {
              invalid_klass++;
              continue;
            }
          if (strEQ (obj->dxfname, klass->dxfname))
            {
              obj->type = 500 + i;
              break;
            }
          else
            {
              // alias DICTIONARYWDFLT => ACDBDICTIONARYWDFLT
              const char *alias = dxf_encode_alias (obj->dxfname);
              if (alias && klass->dxfname && strEQ (alias, klass->dxfname))
                {
                  // a static string, which cannot be free'd. important for
                  // indxf
                  if (dwg->opts & DWG_OPTS_IN)
                    {
                      free (obj->dxfname);
                      obj->dxfname = strdup ((char *)alias);
                    }
                  else
                    obj->dxfname = (char *)alias;
                  obj->type = 500 + i;
                  break;
                }
              klass = NULL; // inefficient

              if (invalid_klass > 2 && !(dwg->opts & DWG_OPTS_IN))
                goto search_by_index;
            }
        }
    }
  else // search by index
    {
    search_by_index:
      i = obj->type - 500;
      if (i < 0 || i >= (int)dwg->num_classes)
        {
          LOG_WARN ("Invalid object type %d, only %u classes", obj->type,
                    dwg->num_classes);
          return NULL;
        }

      klass = &dwg->dwg_class[i];
      if (!klass->dxfname)
        return NULL;
      if (dwg->opts & DWG_OPTS_IN)
        {
          free (obj->dxfname);
          obj->dxfname = strdup (klass->dxfname);
        }
      else
        obj->dxfname = klass->dxfname;
    }
  return klass;
}

Dwg_Object *
find_prev_entity (Dwg_Object *obj)
{
  Dwg_Data *dwg = obj->parent;
  if (obj->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  if (dwg->prev_entity_index < obj->index
      && dwg->prev_entity_index < dwg->num_objects)
    {
      Dwg_Object *prev = &dwg->object[dwg->prev_entity_index];
      if (prev->supertype == DWG_SUPERTYPE_ENTITY
          && prev->tio.entity->entmode == obj->tio.entity->entmode)
        {
          if (prev->fixedtype == DWG_TYPE_SEQEND
              || prev->fixedtype == DWG_TYPE_ENDBLK)
            return NULL;
          else
            return prev;
        }
    }
  /*
  for (BITCODE_BL i = obj->index - 1; i > 0; i--)
    {
      Dwg_Object *prev = &dwg->object[i];
      if (prev->supertype == DWG_SUPERTYPE_ENTITY
          && prev->tio.entity->entmode == obj->tio.entity->entmode)
        {
          if (prev->fixedtype == DWG_TYPE_SEQEND
              || prev->fixedtype == DWG_TYPE_ENDBLK)
            return NULL;
          else
            return prev;
        }
    }
  */
  return NULL;
}

// return a relative softptr (4 handle) to the prev_ref handle, relative to
// obj.
static Dwg_Object_Ref *
dwg_link_prev (Dwg_Object_Ref *restrict prev_ref, Dwg_Object *restrict obj)
{
  Dwg_Object *prev;
  Dwg_Data *dwg = obj ? obj->parent : NULL;
  if (!prev_ref)
    return dwg_add_handleref (dwg, 4, 0, NULL);
  if (!obj)
    return NULL;
  prev = dwg_ref_object (dwg, prev_ref);
  if (!prev || prev->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  if (obj && obj->supertype == DWG_SUPERTYPE_ENTITY)
    obj->tio.entity->nolinks = 1;
  return dwg_add_handleref (dwg, 4, prev->handle.value, obj);
}

// return a relative softptr (4 handle) to the next_ref handle, relative to
// obj. sets obj nolinks to 1 or 0.
static Dwg_Object_Ref *
dwg_link_next (Dwg_Object_Ref *restrict next_ref, Dwg_Object *restrict obj)
{
  Dwg_Object *next;
  Dwg_Object_Ref *prev_ref;
  Dwg_Data *dwg = obj ? obj->parent : NULL;
  if (!next_ref)
    return dwg_add_handleref (dwg, 4, 0, NULL);
  if (!obj || obj->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  next = dwg_ref_object (dwg, next_ref);
  if (!next || next->supertype != DWG_SUPERTYPE_ENTITY)
    return NULL;
  if (next->index == obj->index + 1)
    {
      prev_ref = obj->tio.entity->prev_entity;
      // check if nolinks can be set
      if (prev_ref && prev_ref->handleref.code == 8
          && prev_ref->handleref.value == 0)
        {
          obj->tio.entity->nolinks = 1;
          LOG_TRACE ("%s.nolinks = 1\n", obj->name);
          return NULL;
        }
    }
  obj->tio.entity->nolinks = 0;
  return dwg_add_handleref (dwg, 4, next->handle.value, obj);
}

// Also exported to in_json and dwg_api, where we have no target version still.
// To set to linked list of children in POLYLINE_*/*INSERT
// similar to dwg_fixup_BLOCKS_entities()
void
in_postprocess_SEQEND (Dwg_Object *restrict obj, BITCODE_BL num_owned,
                       BITCODE_H *owned)
{
  Dwg_Data *dwg;
  // Dwg_Entity_SEQEND *o = obj->tio.entity->tio.SEQEND;
  Dwg_Object *owner;
  Dwg_Entity_POLYLINE_2D *ow;
  const char *owhdls; // the name of the H*
  const char *firstfield;
  const char *lastfield;

  if (!obj || !obj->parent || obj->fixedtype != DWG_TYPE_SEQEND
      || !obj->tio.entity)
    {
      LOG_ERROR ("wrong in_postprocess_SEQEND obj");
      return;
    }
  dwg = obj->parent;
  loglevel = dwg->opts & DWG_OPTS_LOGLEVEL;
  LOG_TRACE ("in_postprocess_SEQEND (%u):\n", (unsigned)num_owned);
  owner = dwg_ref_object (dwg, obj->tio.entity->ownerhandle);
  // r12 and earlier: search for owner backwards
  if (dwg->header.from_version < R_13b1 && !owner
      && !obj->tio.entity->ownerhandle)
    {
      for (BITCODE_BL i = obj->index - 1; i > 0; i--)
        {
          Dwg_Object *_o = &dwg->object[i];
          if (is_insert_polyline (_o->fixedtype))
            {
              owner = _o;
              obj->tio.entity->ownerhandle
                  = dwg_add_handleref (dwg, 4, _o->handle.value, obj);
              LOG_TRACE ("SEQEND.owner = " FORMAT_H " (%s) [H* 0]\n",
                         ARGS_H (_o->handle), _o->name);
              break;
            }
        }
    }
  if (!owner || !owner->tio.entity || !owner->name)
    {
      if (obj->tio.entity->ownerhandle)
        LOG_WARN ("Missing owner (" FORMAT_HV ") from " FORMAT_REF " [H 330]",
                  obj->handle.value, ARGS_REF (obj->tio.entity->ownerhandle));
      else
        LOG_WARN ("Missing owner (" FORMAT_HV ")", obj->handle.value);
      return;
    }

  obj->tio.entity->ownerhandle->obj = NULL;
  owhdls = memBEGINc (owner->name, "POLYLINE_") ? "vertex" : "attribs";
  // not the same layout for all possible owners
  ow = owner->tio.entity->tio.POLYLINE_2D;
  if (!num_owned || !owned)
    {
      dwg_dynapi_entity_value (ow, owner->name, "num_owned", &num_owned, 0);
      dwg_dynapi_entity_value (ow, owner->name, owhdls, &owned, 0);
    }
  if (!num_owned)
    return;

  if (memBEGINc (owner->name, "POLYLINE_"))
    {
      firstfield = "first_vertex";
      lastfield = "last_vertex";
    }
  else
    {
      firstfield = "first_attrib";
      lastfield = "last_attrib";
    }
  // store all these fields, or just the ones for the requested version?
  // this is also called from IN_JSON and DWG_API which has not target version
  // yet
  if ((dwg->header.from_version > R_2000 || dwg->opts & DWG_OPTS_INDXF)
      && owned)
    {
      Dwg_Object *owned_obj;
      Dwg_Object_Entity *ent;
      Dwg_Object_Ref *hdl;
      // need to turn code 3 into absolute 4.
      if (owned[0])
        {
          hdl = dwg_add_handleref (dwg, 4, owned[0]->absolute_ref, NULL);
          dwg_dynapi_entity_set_value (ow, owner->name, firstfield, &hdl, 0);
          LOG_TRACE ("%s[0].%s = " FORMAT_REF "[H 0]\n", owner->name,
                     firstfield, ARGS_REF (hdl));
        }
      if (owned[num_owned - 1])
        {
          hdl = dwg_add_handleref (dwg, 4, owned[num_owned - 1]->absolute_ref,
                                   NULL);
          dwg_dynapi_entity_set_value (ow, owner->name, lastfield, &hdl, 0);
          LOG_TRACE ("%s[%u].%s = " FORMAT_REF "[H 0]\n", owner->name,
                     num_owned - 1, lastfield, ARGS_REF (hdl));
        }
      dwg->dirty_refs = 1; // the new refs have no obj yet
      // link the list, because the children have entmode, different to the
      // owner.
      owned_obj = dwg_ref_object (dwg, owned[0]);
      if (!owned_obj || owned_obj->supertype != DWG_SUPERTYPE_ENTITY)
        return;
      ent = owned_obj->tio.entity;
      ent->prev_entity = dwg_link_prev (NULL, owned_obj);
      if (ent->prev_entity)
        {
          LOG_TRACE ("%s[0].prev_entity = " FORMAT_REF "[H 0]\n",
                     owned_obj->name, ARGS_REF (ent->prev_entity));
        }
      else
        ent->nolinks = 0;
      ent->next_entity
          = dwg_link_next (num_owned > 1 ? owned[1] : NULL, owned_obj);
      if (ent->next_entity)
        LOG_TRACE ("%s[0].next_entity = " FORMAT_REF "[H 0]\n",
                   owned_obj->name, ARGS_REF (ent->next_entity));
      else
        ent->nolinks = 0;
      if (ent->nolinks == 1 && num_owned == 1)
        {
          ent->nolinks = 0;
          LOG_TRACE ("%s[0].nolinks = 0\n", owned_obj->name);
        }
      for (unsigned i = 1; i < num_owned; i++)
        {
          owned_obj = dwg_ref_object (dwg, owned[i]);
          if (!owned_obj || owned_obj->supertype != DWG_SUPERTYPE_ENTITY
              || !owned_obj->tio.entity)
            continue;
          ent = owned_obj->tio.entity;
          ent->prev_entity = dwg_link_prev (owned[i - 1], owned_obj);
          if (ent->prev_entity)
            {
              LOG_TRACE ("%s[%u].prev_entity = " FORMAT_REF "[H 0]\n",
                         owned_obj->name, i, ARGS_REF (ent->prev_entity));
            }
          if (i == num_owned - 1) // the last
            {
              if (ent->nolinks == 1)
                {
                  ent->nolinks = 0;
                  LOG_TRACE ("%s[%u].nolinks = 0\n", owned_obj->name, i);
                }
            }
          else
            {
              ent->next_entity = dwg_link_next (owned[i + 1], owned_obj);
              if (ent->next_entity)
                LOG_TRACE ("%s[%u].next_entity = " FORMAT_REF "[H 0]\n",
                           owned_obj->name, i, ARGS_REF (ent->next_entity));
            }
        }
    }
  else if ((dwg->header.from_version <= R_2000 || dwg->opts & DWG_OPTS_INDXF)
           && !owned)
    {
      BITCODE_H first, last, ref;
      unsigned i = 0;
      owned = (BITCODE_H *)calloc (1, sizeof (BITCODE_H));
      dwg_dynapi_entity_value (ow, owner->name, firstfield, &first, 0);
      dwg_dynapi_entity_value (ow, owner->name, lastfield, &last, 0);
      ref = first;
      if (!first || !last || !last->absolute_ref)
        {
          num_owned = 0;
          owned[0] = first;
        }
      else if (first->absolute_ref == last->absolute_ref)
        {
          num_owned = 1;
          owned[0] = first;
        }
      else
        {
          const unsigned max_steps = dwg->num_objects;
          unsigned steps = 0;
          while (ref && ref->absolute_ref
                 && ref->absolute_ref != last->absolute_ref)
            {
              Dwg_Object *ref_obj = dwg_ref_object (dwg, ref);
              if (steps++ > max_steps)
                {
                  LOG_WARN ("Cycle in subentity chain for %s\n", owner->name);
                  break;
                }
              if (!ref_obj || ref_obj->supertype != DWG_SUPERTYPE_ENTITY
                  || !ref_obj->tio.entity)
                break;
              if (i > 0)
                owned = (BITCODE_H *)realloc (owned,
                                              (i + 1) * sizeof (BITCODE_H));
              owned[i] = ref;
              if (ref)
                LOG_TRACE ("%s.%s[%u] = " FORMAT_REF "[H 0]\n", owner->name,
                           owhdls, i, ARGS_REF (ref));
              ref = ref_obj->tio.entity->next_entity;
              i++;
              num_owned = i;
            }
        }
      dwg_dynapi_entity_set_value (ow, owner->name, "num_owned", &num_owned,
                                   0);
      dwg_dynapi_entity_set_value (ow, owner->name, owhdls, &owned, 0);
    }
}

void
in_postprocess_handles (Dwg_Object *restrict obj)
{
  Dwg_Data *dwg = obj->parent;
#ifndef __AFL_COMPILER
  const char *name = obj->name;
#endif
  int is_entity = obj->supertype == DWG_SUPERTYPE_ENTITY;

  // common_entity_handle_data:
  // set is_xdic_missing and xdicobjhandle if <2004
  if (is_entity ? !obj->tio.entity->xdicobjhandle
                : !obj->tio.object->xdicobjhandle)
    {
      if (dwg->header.version >= R_2004)
        {
          if (is_entity)
            obj->tio.entity->is_xdic_missing = 1;
          else
            obj->tio.object->is_xdic_missing = 1;
        }
      else if (dwg->header.version >= R_13b1 && !is_entity)
        obj->tio.object->xdicobjhandle = dwg_add_handleref (dwg, 3, 0, obj);
      else if (dwg->header.version >= R_13b1 && is_entity)
        obj->tio.entity->xdicobjhandle = dwg_add_handleref (dwg, 3, 0, obj);
    }

  if (is_entity)
    {
      Dwg_Object_Entity *ent = obj->tio.entity;
      if (dwg->header.version >= R_13b1 && dwg->header.version <= R_14)
        {
          if (ent->ltype_flags < 3)
            ent->isbylayerlt = 1;
        }
      if (dwg->header.version >= R_13b1 && dwg->header.version <= R_2000
          && obj->type != DWG_TYPE_SEQEND && obj->type != DWG_TYPE_ENDBLK)
        {
          Dwg_Object *prev = find_prev_entity (obj);
          ent->next_entity = NULL; // temp.
          if (prev)
            {
              // if (prev->tio.entity->prev_entity)
              //  prev->tio.entity->nolinks = 0;
              if (prev->index + 1 != obj->index)
                {
                  prev->tio.entity->nolinks = 0;
                  prev->tio.entity->next_entity
                      = dwg_add_handleref (dwg, 4, obj->handle.value, prev);
                  LOG_TRACE ("prev %s(" FORMAT_HV ").next_entity = " FORMAT_REF
                             "\n",
                             prev->name, prev->handle.value,
                             ARGS_REF (prev->tio.entity->next_entity));
                  ent->nolinks = 0;
                  ent->prev_entity
                      = dwg_add_handleref (dwg, 4, prev->handle.value, obj);
                  LOG_TRACE ("%s.prev_entity = " FORMAT_REF "\n", name,
                             ARGS_REF (ent->prev_entity));
                }
              else
                {
                  LOG_TRACE ("%s.prev_entity = NULL HANDLE 4\n", name);
                  ent->prev_entity = NULL;
                  ent->nolinks = 1;
                }
            }
          else if (obj->type == DWG_TYPE_BLOCK)
            {
              ent->nolinks = 0;
              ent->prev_entity = dwg_add_handleref (dwg, 4, 0, NULL);
              ent->next_entity = dwg_add_handleref (dwg, 4, 0, NULL);
              LOG_TRACE ("%s.prev_entity = next_entity = " FORMAT_REF "\n",
                         name, ARGS_REF (ent->prev_entity));
            }
          else
            {
              LOG_TRACE ("%s.prev_entity = NULL HANDLE 4\n", name);
              ent->prev_entity = NULL;
              ent->nolinks = 1;
            }
        }
      else if (obj->type != DWG_TYPE_SEQEND && obj->type != DWG_TYPE_ENDBLK)
        ent->nolinks = 1;
    }
}

// dxfname => name
void
object_alias (char *restrict name)
{
  const size_t len = strlen (name);
  // check aliases (dxfname => name)
  if (strEQc (name, "ACAD_PROXY_OBJECT"))
    strcpy (name, "PROXY_OBJECT");
  else if (strEQc (name, "ACDBPERSSUBENTMANAGER"))
    strcpy (name, "PERSUBENTMGR");
  else if (strEQc (name, "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION"))
    strcpy (name, "DYNAMICBLOCKPURGEPREVENTER");
  else if (strEQc (name, "ACDB_BLOCKREPRESENTATION_DATA"))
    strcpy (name, "BLOCKREPRESENTATION");
  else if (strEQc (name, "ACDB_DYNAMICBLOCKPROXYNODE"))
    strcpy (name, "DYNAMICBLOCKPROXYNODE");
  else if (strEQc (name, "EXACXREFPANELOBJECT"))
    strcpy (name, "XREFPANELOBJECT");
  else if (strEQc (name, "RAPIDRTRENDERENVIRONMENT"))
    strcpy (name, "IBL_BACKGROUND");
  // ACDB_*OBJECTCONTEXTDATA_CLASS => *OBJECTCONTEXTDATA
  else if (memBEGINc (name, "ACDB_") && len > 28
           && strEQc (&name[len - 6], "_CLASS"))
    {
      name[len - 6] = '\0';
      if (is_dwg_object (&name[5]))
        memmove (name, &name[5], len - 4);
      else
        name[len - 6] = '_';
    }
  // strip ACAD_ prefix
  else if (memBEGINc (name, "ACAD_") && is_dwg_object (&name[5]))
    memmove (name, &name[5], len - 4);
  // strip the ACDB prefix
  else if (memBEGINc (name, "ACDB") && is_dwg_object (&name[4]))
    memmove (name, &name[4], len - 3);
}

// dxfname => name
void
entity_alias (char *restrict name)
{
  const size_t len = strlen (name);
  // check aliases (dxfname => name)
  if (strEQc (name, "ACAD_TABLE"))
    strcpy (name, "TABLE");
  else if (strEQc (name, "ACAD_PROXY_ENTITY"))
    strcpy (name, "PROXY_ENTITY");
  /* else if (strEQc (name, "ACAD_PROXY_ENTITY_WRAPPER"))
    strcpy (name, "PROXY_ENTITY_WRAPPER"); */
  else if (strEQc (name, "ACDBPLACEHOLDER"))
    strcpy (name, "PLACEHOLDER");
  else if (strEQc (name, "POLYLINE"))
    strcpy (name, "POLYLINE_2D"); // other POLYLINE_* by flag or subclass?
  else if (strEQc (name, "VERTEX"))
    strcpy (name, "VERTEX_2D"); // other VERTEX_* by flag?
  else if (strEQc (name, "SURFACE"))
    strcpy (name, "PLANESURFACE");
  else if (strEQc (name, "COORDINATION_MODEL")) //??
    strcpy (name, "NAVISWORKSMODEL");
  else if (strEQc (name, "POSITIONMARKER"))
    strcpy (name, "GEOPOSITIONMARKER");
  // if (strEQc (name, "BLOCK"))
  //  strcpy (name, "BLOCK_HEADER");
  // else if (strEQc (name, "VERTEX_MESH") || strEQc (name, "VERTEX_PFACE"))
  //  strcpy (name, "VERTEX_3D");
  // else if (strEQc (name, "DIMENSION"))
  //  strcpy (name, "DIMENSION_ANG2LN");   // allocate room for the largest
  // strip a ACAD_ prefix
  else if (memBEGINc (name, "ACAD_") && is_dwg_entity (&name[5]))
    memmove (name, &name[5], len - 4);
  // strip the ACDB prefix
  else if (memBEGINc (name, "ACDB") && is_dwg_entity (&name[4]))
    memmove (name, &name[4], len - 3);
}

bool
has_entity_DD (const Dwg_Object *obj)
{
  const Dwg_Version_Type version = obj->parent->header.version;
  const Dwg_Object_Type type = obj->fixedtype;
  if (version < R_2000)
    return false;
  if (type == DWG_TYPE_LWPOLYLINE || type == DWG_TYPE_LINE
      || type == DWG_TYPE_INSERT || type == DWG_TYPE_MINSERT
      || type == DWG_TYPE_ACIDBLOCKREFERENCE || type == DWG_TYPE_TABLE)
    return true;
  return false;
}

bool
obj_has_strings (const Dwg_Object *obj)
{
  const Dwg_Version_Type version = obj->parent->header.from_version;
  const Dwg_Object_Type type = obj->fixedtype;
  if (version >= R_2007)
    return obj->has_strings ? true : false;
  if (dwg_obj_is_table (obj))
    return true;
  if (type == DWG_TYPE_TEXT || type == DWG_TYPE_ATTRIB
      || type == DWG_TYPE_ATTDEF || type == DWG_TYPE_BLOCK
      || type == DWG_TYPE_DIMENSION_ORDINATE
      || type == DWG_TYPE_DIMENSION_LINEAR
      || type == DWG_TYPE_DIMENSION_ALIGNED
      || type == DWG_TYPE_DIMENSION_ANG3PT || type == DWG_TYPE_DIMENSION_ANG2LN
      || type == DWG_TYPE_DIMENSION_RADIUS
      || type == DWG_TYPE_DIMENSION_DIAMETER
      || type == DWG_TYPE_LARGE_RADIAL_DIMENSION
      || type == DWG_TYPE_ARC_DIMENSION || type == DWG_TYPE_SHAPE
      || type == DWG_TYPE_VIEWPORT || type == DWG_TYPE__3DSOLID
      || type == DWG_TYPE_REGION || type == DWG_TYPE_BODY
      || type == DWG_TYPE_DICTIONARY || type == DWG_TYPE_DICTIONARYVAR
      || type == DWG_TYPE_DICTIONARYWDFLT || type == DWG_TYPE_MTEXT
      || type == DWG_TYPE_TOLERANCE || type == DWG_TYPE_BLOCK_HEADER
      || type == DWG_TYPE_GROUP || type == DWG_TYPE_MLINESTYLE
      || type == DWG_TYPE_HATCH || type == DWG_TYPE_MPOLYGON
      || type == DWG_TYPE_IMAGEDEF || type == DWG_TYPE_LAYER_INDEX
      || type == DWG_TYPE_PLOTSETTINGS || type == DWG_TYPE_LAYOUT
      || type == DWG_TYPE_OLE2FRAME || type == DWG_TYPE_FIELD
      || type == DWG_TYPE_GEODATA || type == DWG_TYPE_TABLECONTENT
      || type == DWG_TYPE_TABLE || type == DWG_TYPE_TABLESTYLE
      || type == DWG_TYPE_CELLSTYLEMAP || type == DWG_TYPE_SCALE
      || type == DWG_TYPE_MULTILEADER || type == DWG_TYPE_MLEADERSTYLE
      || type == DWG_TYPE_PDFDEFINITION || type == DWG_TYPE_DGNDEFINITION
      || type == DWG_TYPE_DWFDEFINITION || type == DWG_TYPE_SECTIONOBJECT
      || type == DWG_TYPE_SECTION_SETTINGS || type == DWG_TYPE_VISUALSTYLE
      || type == DWG_TYPE_LIGHT || type == DWG_TYPE_LIGHTLIST
      || type == DWG_TYPE_SUN || type == DWG_TYPE_RENDERSETTINGS
      || type == DWG_TYPE_MENTALRAYRENDERSETTINGS
      || type == DWG_TYPE_RAPIDRTRENDERSETTINGS || type == DWG_TYPE_DBCOLOR
      || type == DWG_TYPE_MATERIAL || type == DWG_TYPE_LAYER_FILTER
      || type == DWG_TYPE_ASSOCDEPENDENCY
      || type == DWG_TYPE_ASSOCEDGEACTIONPARAM
      || type == DWG_TYPE_CONTEXTDATAMANAGER
      || (type >= DWG_TYPE_ACSH_BOOLEAN_CLASS
          && type <= DWG_TYPE_ACSH_WEDGE_CLASS)
      || (type >= DWG_TYPE_ASSOC2DCONSTRAINTGROUP
          && type <= DWG_TYPE_ASSOCVERTEXACTIONPARAM)
      || dwg_has_subclass (obj->name, "AcDbEvalVariant")
      || dwg_has_subclass (obj->name, "AcDbValueParam")
      || dwg_has_subclass (obj->name, "AcDbAssocActionParam")
      || dwg_has_subclass (obj->name, "AcDbAssocDependency")
      || dwg_has_subclass (obj->name, "AcDbEvalExpr")
      || dwg_has_subclass (obj->name, "AdDbAssocIndexPersSubentId")
      || dwg_has_subclass (obj->name, "AcDbAssocPersSubentId")
      || dwg_has_subclass (obj->name, "AcDbAssocEdgePersSubentId")
      || dwg_has_subclass (obj->name, "AcDbBlockElement")
      || dwg_has_subclass (obj->name, "AcDbBlockGripExpr")
      || type == DWG_TYPE_DIMASSOC || type == DWG_TYPE_SUNSTUDY
      || type == DWG_TYPE_GEOPOSITIONMARKER
      || type == DWG_TYPE_NAVISWORKSMODELDEF || type == DWG_TYPE_DATATABLE
      || type == DWG_TYPE_DATALINK || type == DWG_TYPE_DETAILVIEWSTYLE
      || type == DWG_TYPE_SECTIONVIEWSTYLE || type == DWG_TYPE_IBL_BACKGROUND
      || type == DWG_TYPE_IMAGE_BACKGROUND || type == DWG_TYPE_RENDERENTRY
      || type == DWG_TYPE_RENDERENVIRONMENT || type == DWG_TYPE_RENDERGLOBAL
      || type == DWG_TYPE_ARCALIGNEDTEXT || type == DWG_TYPE_RTEXT
      || type == DWG_TYPE_POINTCLOUD || type == DWG_TYPE_POINTCLOUDEX
      || type == DWG_TYPE_POINTCLOUDDEF || type == DWG_TYPE_POINTCLOUDDEFEX
      || type == DWG_TYPE_POINTCLOUDCOLORMAP || type == DWG_TYPE_ASSOCVARIABLE
      || dwg_has_subclass (obj->name, "AcDbCompoundObjectId")
      || type == DWG_TYPE_BLOCKPOLARPARAMETER
      || type == DWG_TYPE_ASSOCDIMDEPENDENCYBODY
      || type == DWG_TYPE_BLOCKANGULARCONSTRAINTPARAMETER
      || dwg_has_subclass (obj->name, "AcDbAssocArrayActionBody")
      || dwg_has_subclass (obj->name, "AcDbAssocArrayCommonParameters")
      || dwg_has_subclass (obj->name, "AcDbImpAssocDimDependencyBodyBase")
      || dwg_has_subclass (obj->name, "AcDbBlockConstraintParameter")
      || type == DWG_TYPE_BLOCKLOOKUPACTION
      || type == DWG_TYPE_BLOCKLOOKUPPARAMETER
      || type == DWG_TYPE_BLOCKPOINTPARAMETER
      || type == DWG_TYPE_BLOCKUSERPARAMETER || 0)
    return true;
  return false;
}
