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
#include <ctype.h>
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
  "ASSOCCOORDSYSTEMACTIONPARAM",                              /* 566 */
  "ASSOCDEPENDENCY",                                          /* 567 */
  "ASSOCDIMDEPENDENCYBODY",                                   /* 568 */
  "ASSOCEDGEACTIONPARAM",                                     /* 569 */
  "ASSOCEDGECHAMFERACTIONBODY",                               /* 570 */
  "ASSOCEDGEFILLETACTIONBODY",                                /* 571 */
  "ASSOCEXTENDSURFACEACTIONBODY",                             /* 572 */
  "ASSOCEXTERNALPERSSUBENTIDHOLDER",                          /* 573 */
  "ASSOCEXTRUDEDSURFACEACTIONBODY",                           /* 574 */
  "ASSOCFACEACTIONPARAM",                                     /* 575 */
  "ASSOCFDMLEADERACTIONBODY",                                 /* 576 */
  "ASSOCFILLETSURFACEACTIONBODY",                             /* 577 */
  "ASSOCGEOMDEPENDENCY",                                      /* 578 */
  "ASSOCLOFTEDSURFACEACTIONBODY",                             /* 579 */
  "ASSOCMLEADERACTIONBODY",                                   /* 580 */
  "ASSOCNETWORK",                                             /* 581 */
  "ASSOCNETWORKSURFACEACTIONBODY",                            /* 582 */
  "ASSOCOBJECTACTIONPARAM",                                   /* 583 */
  "ASSOCOFFSETSURFACEACTIONBODY",                             /* 584 */
  "ASSOCORDINATEDIMACTIONBODY",                               /* 585 */
  "ASSOCOSNAPPOINTREFACTIONPARAM",                            /* 586 */
  "ASSOCPARTSLISTACTIONBODY",                                 /* 587 */
  "ASSOCPATCHSURFACEACTIONBODY",                              /* 588 */
  "ASSOCPATHACTIONPARAM",                                     /* 589 */
  "ASSOCPERSSUBENTMANAGER",                                   /* 590 */
  "ASSOCPLANESURFACEACTIONBODY",                              /* 591 */
  "ASSOCPOINTREFACTIONPARAM",                                 /* 592 */
  "ASSOCREFTABLEACTIONBODY",                                  /* 593 */
  "ASSOCRESTOREENTITYSTATEACTIONBODY",                        /* 594 */
  "ASSOCREVOLVEDSURFACEACTIONBODY",                           /* 595 */
  "ASSOCROTATEDDIMACTIONBODY",                                /* 596 */
  "ASSOCSWEPTSURFACEACTIONBODY",                              /* 597 */
  "ASSOCTRIMMINGBODYACTIONPARAM",                             /* 598 */
  "ASSOCTRIMMINGPATHACTIONPARAM",                             /* 599 */
  "ASSOCTRIMSURFACEACTIONBODY",                               /* 600 */
  "ASSOCVALUEDEPENDENCY",                                     /* 601 */
  "ASSOCVARIABLE",                                            /* 602 */
  "ASSOCVERTEXACTIONPARAM",                                   /* 603 */
  "ASSOCVIEWBORDERACTIONPARAM",                               /* 604 */
  "ASSOCVIEWLABELACTIONPARAM",                                /* 605 */
  "ASSOCVIEWREPACTIONBODY",                                   /* 606 */
  "ASSOCVIEWREPACTIONPARAM",                                  /* 607 */
  "ASSOCVIEWREPHATCHACTIONPARAM",                             /* 608 */
  "ASSOCVIEWREPHATCHMANAGER",                                 /* 609 */
  "ASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER",               /* 610 */
  "ASSOCVIEWSTYLEACTIONPARAM",                                /* 611 */
  "ASSOCVIEWSYMBOLACTIONPARAM",                               /* 612 */
  "BASEPOINTPARAMETERENTITY",                                 /* 613 */
  "BLKREFOBJECTCONTEXTDATA",                                  /* 614 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 615 */
  "BLOCKALIGNMENTGRIP",                                       /* 616 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 617 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 618 */
  "BLOCKARRAYACTION",                                         /* 619 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 620 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 621 */
  "BLOCKFLIPACTION",                                          /* 622 */
  "BLOCKFLIPGRIP",                                            /* 623 */
  "BLOCKFLIPPARAMETER",                                       /* 624 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 625 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 626 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 627 */
  "BLOCKLINEARGRIP",                                          /* 628 */
  "BLOCKLINEARPARAMETER",                                     /* 629 */
  "BLOCKLOOKUPACTION",                                        /* 630 */
  "BLOCKLOOKUPGRIP",                                          /* 631 */
  "BLOCKLOOKUPPARAMETER",                                     /* 632 */
  "BLOCKMOVEACTION",                                          /* 633 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 634 */
  "BLOCKPOINTPARAMETER",                                      /* 635 */
  "BLOCKPOLARGRIP",                                           /* 636 */
  "BLOCKPOLARPARAMETER",                                      /* 637 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 638 */
  "BLOCKPROPERTIESTABLE",                                     /* 639 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 640 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 641 */
  "BLOCKREPRESENTATION",                                      /* 642 */
  "BLOCKROTATEACTION",                                        /* 643 */
  "BLOCKROTATIONGRIP",                                        /* 644 */
  "BLOCKROTATIONPARAMETER",                                   /* 645 */
  "BLOCKSCALEACTION",                                         /* 646 */
  "BLOCKSTRETCHACTION",                                       /* 647 */
  "BLOCKUSERPARAMETER",                                       /* 648 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 649 */
  "BLOCKVISIBILITYGRIP",                                      /* 650 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 651 */
  "BLOCKXYGRIP",                                              /* 652 */
  "BLOCKXYPARAMETER",                                         /* 653 */
  "CAMERA",                                                   /* 654 */
  "CELLSTYLEMAP",                                             /* 655 */
  "CENTERLINEACTIONBODY",                                     /* 656 */
  "CENTERMARKACTIONBODY",                                     /* 657 */
  "CENTERMARKPATTERNACTIONBODY",                              /* 658 */
  "CONTEXTDATAMANAGER",                                       /* 659 */
  "CSACDOCUMENTOPTIONS",                                      /* 660 */
  "CURVEPATH",                                                /* 661 */
  "DATALINK",                                                 /* 662 */
  "DATATABLE",                                                /* 663 */
  "DBCOLOR",                                                  /* 664 */
  "DETAILBOUNDARY",                                           /* 665 */
  "DETAILVIEWSTYLE",                                          /* 666 */
  "DGNDEFINITION",                                            /* 667 */
  "DGNUNDERLAY",                                              /* 668 */
  "DICTIONARYVAR",                                            /* 669 */
  "DICTIONARYWDFLT",                                          /* 670 */
  "DIMASSOC",                                                 /* 671 */
  "DMDIMOBJECTCONTEXTDATA",                                   /* 672 */
  "DRAWINGVIEW",                                              /* 673 */
  "DWFDEFINITION",                                            /* 674 */
  "DWFUNDERLAY",                                              /* 675 */
  "DYNAMICBLOCKPROXYNODE",                                    /* 676 */
  "DYNAMICBLOCKPURGEPREVENTER",                               /* 677 */
  "EDGEEXTENSIONACTIONBODY",                                  /* 678 */
  "EVALUATION_GRAPH",                                         /* 679 */
  "EXTRUDEDSURFACE",                                          /* 680 */
  "FCFOBJECTCONTEXTDATA",                                     /* 681 */
  "FIELD",                                                    /* 682 */
  "FIELDLIST",                                                /* 683 */
  "FLIPPARAMETERENTITY",                                      /* 684 */
  "FLIPACTIONENTITY",                                         /* 685 */
  "FUSIONBULLETIN",                                           /* 686 */
  "GEODATA",                                                  /* 687 */
  "GEOMAPDEF",                                                /* 688 */
  "GEOMAPIMAGE",                                              /* 689 */
  "GEOPOSITIONMARKER",                                        /* 690 */
  "GRADIENT_BACKGROUND",                                      /* 691 */
  "GROUND_PLANE_BACKGROUND",                                  /* 692 */
  "HELIX",                                                    /* 693 */
  "IBL_BACKGROUND",                                           /* 694 */
  "IDBUFFER",                                                 /* 695 */
  "IMAGE",                                                    /* 696 */
  "IMAGEDEF",                                                 /* 697 */
  "IMAGEDEF_REACTOR",                                         /* 698 */
  "IMAGE_BACKGROUND",                                         /* 699 */
  "IM_STATIC_MAN",                                            /* 700 */
  "INDEX",                                                    /* 701 */
  "LARGE_RADIAL_DIMENSION",                                   /* 702 */
  "LAYER_FILTER",                                             /* 703 */
  "LAYER_INDEX",                                              /* 704 */
  "LAYOUTPRINTCONFIG",                                        /* 705 */
  "LEADEROBJECTCONTEXTDATA",                                  /* 706 */
  "LIGHT",                                                    /* 707 */
  "LIGHTLIST",                                                /* 708 */
  "LINEARPARAMETERENTITY",                                    /* 709 */
  "LOFTEDSURFACE",                                            /* 710 */
  "LSCOMPOUNDCOMPONENT",                                      /* 711 */
  "LSDEFINITION",                                             /* 712 */
  "LSINTERNALCOMPONENT",                                      /* 713 */
  "LSPOINTCOMPONENT",                                         /* 714 */
  "LSSTROKEPATTERNCOMPONENT",                                 /* 715 */
  "LSSYMBOLCOMPONENT",                                        /* 716 */
  "MATERIAL",                                                 /* 717 */
  "MENTALRAYRENDERSETTINGS",                                  /* 718 */
  "MESH",                                                     /* 719 */
  "MLEADEROBJECTCONTEXTDATA",                                 /* 720 */
  "MLEADERSTYLE",                                             /* 721 */
  "MOVEACTIONENTITY",                                         /* 722 */
  "MOTIONPATH",                                               /* 723 */
  "MPOLYGON",                                                 /* 724 */
  "MTEXTATTRIBUTEOBJECTCONTEXTDATA",                          /* 725 */
  "MTEXTOBJECTCONTEXTDATA",                                   /* 726 */
  "MULTILEADER",                                              /* 727 */
  "NAVISWORKSMODEL",                                          /* 728 */
  "NAVISWORKSMODELDEF",                                       /* 729 */
  "NOTETEMPLATEDATA",                                         /* 730 */
  "NPOCOLLECTION",                                            /* 731 */
  "NURBSURFACE",                                              /* 732 */
  "OBJECT_PTR",                                               /* 733 */
  "ORDDIMOBJECTCONTEXTDATA",                                  /* 734 */
  "PARTIAL_VIEWING_INDEX",                                    /* 735 */
  "PDFDEFINITION",                                            /* 736 */
  "PDFUNDERLAY",                                              /* 737 */
  "PERSUBENTMGR",                                             /* 738 */
  "PLANESURFACE",                                             /* 739 */
  "PLOTSETTINGS",                                             /* 740 */
  "POINTCLOUD",                                               /* 741 */
  "POINTCLOUDCOLORMAP",                                       /* 742 */
  "POINTCLOUDDEF",                                            /* 743 */
  "POINTCLOUDDEFEX",                                          /* 744 */
  "POINTCLOUDDEF_REACTOR",                                    /* 745 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 746 */
  "POINTCLOUDEX",                                             /* 747 */
  "POINTPARAMETERENTITY",                                     /* 748 */
  "POINTPATH",                                                /* 749 */
  "POLARGRIPENTITY",                                          /* 750 */
  "RADIMLGOBJECTCONTEXTDATA",                                 /* 751 */
  "RADIMOBJECTCONTEXTDATA",                                   /* 752 */
  "RAPIDRTRENDERSETTINGS",                                    /* 753 */
  "RASTERVARIABLES",                                          /* 754 */
  "REDIRECTIONSSTREAM",                                       /* 755 */
  "REFERENCEDATA",                                            /* 756 */
  "RENDERENTRY",                                              /* 757 */
  "RENDERENVIRONMENT",                                        /* 758 */
  "RENDERGLOBAL",                                             /* 759 */
  "RENDERSETTINGS",                                           /* 760 */
  "REVOLVEDSURFACE",                                          /* 761 */
  "ROTATIONPARAMETERENTITY",                                  /* 762 */
  "ROTATEACTIONENTITY",                                       /* 763 */
  "RTEXT",                                                    /* 764 */
  "SCALE",                                                    /* 765 */
  "SCALEACTIONENTITY",                                        /* 766 */
  "SECTIONLINE",                                              /* 767 */
  "SECTIONOBJECT",                                            /* 768 */
  "SECTIONVIEWSTYLE",                                         /* 769 */
  "SECTION_MANAGER",                                          /* 770 */
  "SECTION_SETTINGS",                                         /* 771 */
  "SKYLIGHT_BACKGROUND",                                      /* 772 */
  "SMARTCENTERACTIONBODY",                                    /* 773 */
  "SMARTCENTERACTIONBODYBASE",                                /* 774 */
  "SOLID_BACKGROUND",                                         /* 775 */
  "SORTENTSTABLE",                                            /* 776 */
  "SPATIAL_FILTER",                                           /* 777 */
  "SPATIAL_INDEX",                                            /* 778 */
  "STRETCHACTIONENTITY",                                      /* 779 */
  "SUN",                                                      /* 780 */
  "SUNSTUDY",                                                 /* 781 */
  "SURFACE",                                                  /* 782 */
  "SWEPTSURFACE",                                             /* 783 */
  "SYMODELSPACEVIEWSELSET",                                   /* 784 */
  "SYNERGYBULLETIN",                                          /* 785 */
  "SYNERGYMAPPINGS",                                          /* 786 */
  "SYSTEM_VAR_BASE",                                          /* 787 */
  "TABLE",                                                    /* 788 */
  "TABLECONTENT",                                             /* 789 */
  "TABLEGEOMETRY",                                            /* 790 */
  "TABLESTYLE",                                               /* 791 */
  "TEXTOBJECTCONTEXTDATA",                                    /* 792 */
  "TVDEVICEPROPERTIES",                                       /* 793 */
  "VIEWREPCUTDEFINITION",                                     /* 794 */
  "VIEWREPDETAILDEFINITION",                                  /* 795 */
  "VIEWREPFUSIONSOURCE",                                      /* 796 */
  "VIEWREPIMAGE",                                             /* 797 */
  "VIEWREPINVENTORSOURCE",                                    /* 798 */
  "VIEWREPMODELPLANEDEF",                                     /* 799 */
  "VIEWREPMODELSPACESOURCE",                                  /* 800 */
  "VIEWREPORIENTATION",                                       /* 801 */
  "VIEWREPORIENTATIONDEF",                                    /* 802 */
  "VIEWREPPROJECTIONDEF",                                     /* 803 */
  "VIEWREPSECTIONDEFINITION",                                 /* 804 */
  "VIEWREPSOURCE",                                            /* 805 */
  "VIEWREPSOURCEMGR",                                         /* 806 */
  "VIEWREPSTANDARD",                                          /* 807 */
  "VISIBILITYGRIPENTITY",                                     /* 808 */
  "VISIBILITYPARAMETERENTITY",                                /* 809 */
  "VISUALSTYLE",                                              /* 810 */
  "WIPEOUT",                                                  /* 811 */
  "WIPEOUTVARIABLES",                                         /* 812 */
  "XREFPANELOBJECT",                                          /* 813 */
  "XYPARAMETERENTITY",                                        /* 814 */
  "BREAKDATA",                                                /* 815 */
  "BREAKPOINTREF",                                            /* 816 */
  "FLIPGRIPENTITY",                                           /* 817 */
  "LINEARGRIPENTITY",                                         /* 818 */
  "ROTATIONGRIPENTITY",                                       /* 819 */
  "XYGRIPENTITY",                                             /* 820 */
  "3DLINE",                                                   /* 821 */
  "REPEAT",                                                   /* 822 */
  "ENDREP",                                                   /* 823 */
  "JUMP",                                                     /* 824 */
  "POLYLINE_R11",                                             /* 825 */
  "VERTEX_R11",                                               /* 826 */
  "LOAD",                                                     /* 827 */
  "ABSHDRAWINGSETTINGS",                                      /* 828 */
  "ACAECUSTOBJ",                                              /* 829 */
  "ACAEEEMGROBJ",                                             /* 830 */
  "ACAMCOMP",                                                 /* 831 */
  "ACAMCOMPDEF",                                              /* 832 */
  "ACAMCOMPDEFMGR",                                           /* 833 */
  "ACAMCOMPENT",                                              /* 834 */
  "ACAMCOMPENTCLONE",                                         /* 835 */
  "ACAMCONTEXT",                                              /* 836 */
  "ACAMCONTEXTMODELER",                                       /* 837 */
  "ACAMGBOMSTANDARDANSI",                                     /* 838 */
  "ACAMGBOMSTANDARDBSI",                                      /* 839 */
  "ACAMGBOMSTANDARDCSN",                                      /* 840 */
  "ACAMGBOMSTANDARDDIN",                                      /* 841 */
  "ACAMGBOMSTANDARDGB",                                       /* 842 */
  "ACAMGBOMSTANDARDGOST",                                     /* 843 */
  "ACAMGBOMSTANDARDISO",                                      /* 844 */
  "ACAMGBOMSTANDARDJIS",                                      /* 845 */
  "ACAMGDIMSTD",                                              /* 846 */
  "ACAMGFILTERDAT",                                           /* 847 */
  "ACAMGFILTEREDHOLECHART",                                   /* 848 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 849 */
  "ACAMGHOLECHARTORIGIN",                                     /* 850 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 851 */
  "ACAMGHOLECHARTPOINT",                                      /* 852 */
  "ACAMGHOLECHARTSTANDARDANSI",                               /* 853 */
  "ACAMGHOLECHARTSTANDARDBSI",                                /* 854 */
  "ACAMGHOLECHARTSTANDARDCSN",                                /* 855 */
  "ACAMGHOLECHARTSTANDARDDIN",                                /* 856 */
  "ACAMGHOLECHARTSTANDARDGB",                                 /* 857 */
  "ACAMGHOLECHARTSTANDARDGOST",                               /* 858 */
  "ACAMGHOLECHARTSTANDARDISO",                                /* 859 */
  "ACAMGHOLECHARTSTANDARDJIS",                                /* 860 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 861 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 862 */
  "ACAMGHOLECHARTSTDISO",                                     /* 863 */
  "ACAMGLAYSTD",                                              /* 864 */
  "ACAMGRCOMPDEF",                                            /* 865 */
  "ACAMGRCOMPDEFSET",                                         /* 866 */
  "ACAMGTITLESTD",                                            /* 867 */
  "ACAMMVDBACKUPOBJECT",                                      /* 868 */
  "ACAMPROJECT",                                              /* 869 */
  "ACAMSHAFTCOMPDEF",                                         /* 870 */
  "ACAMSTDPCOMPDEF",                                          /* 871 */
  "ACAMWBLOCKTEMPENTS",                                       /* 872 */
  "ACARRAYJIGENTITY",                                         /* 873 */
  "ACCMCONTEXT",                                              /* 874 */
  "ACDBCIRCARCRES",                                           /* 875 */
  "ACDBCYLINDERRES",                                          /* 876 */
  "ACDBDATTGTRES",                                            /* 877 */
  "ACDBDIMENSIONRES",                                         /* 878 */
  "ACDBELLIPSERES",                                           /* 879 */
  "ACDBENTITYCACHE",                                          /* 880 */
  "ACDBFCFRES",                                               /* 881 */
  "ACDBLINERES",                                              /* 882 */
  "ACDBNURBCURVERES",                                         /* 883 */
  "ACDBOPPOLYLINERES",                                        /* 884 */
  "ACDBPOINTRES",                                             /* 885 */
  "ACDBPOLYLINERES",                                          /* 886 */
  "ACDBRESOBJECT",                                            /* 887 */
  "ACDBSOLCIRCARCRES",                                        /* 888 */
  "ACDBSOLELLIPEDGERES",                                      /* 889 */
  "ACDBSOLLINEDGRES",                                         /* 890 */
  "ACDBSOLPLANERES",                                          /* 891 */
  "ACDBSOLSPLINEEDGERES",                                     /* 892 */
  "ACDBSTDPARTRES_ARC",                                       /* 893 */
  "ACDBSTDPARTRES_LINE",                                      /* 894 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 895 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 896 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 897 */
  "ACGREFACADMASTER",                                         /* 898 */
  "ACGREFMASTER",                                             /* 899 */
  "ACIDVIEWARC",                                              /* 900 */
  "ACIDVIEWCIRCLE",                                           /* 901 */
  "ACIDVIEWELLIPSE",                                          /* 902 */
  "ACIDVIEWLINE",                                             /* 903 */
  "ACIDVIEWSPLINE",                                           /* 904 */
  "ACIMDBLSTATICVAR",                                         /* 905 */
  "ACIMINTSTATICVAR",                                         /* 906 */
  "ACIMINTSYSVAR",                                            /* 907 */
  "ACIMREALSYSVAR",                                           /* 908 */
  "ACIMSTATICVAR",                                            /* 909 */
  "ACIMSTRSTATICVAR",                                         /* 910 */
  "ACIMSTRSYSVAR",                                            /* 911 */
  "ACIMSYSVARMAN",                                            /* 912 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 913 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 914 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 915 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 916 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 917 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 918 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 919 */
  "ACMAPLEGENDDBOBJECT",                                      /* 920 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 921 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 922 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 923 */
  "ACMBALLOON",                                               /* 924 */
  "ACMBOM",                                                   /* 925 */
  "ACMBOMROW",                                                /* 926 */
  "ACMBOMROWSTRUCT",                                          /* 927 */
  "ACMBOMSTANDARDANSI",                                       /* 928 */
  "ACMBOMSTANDARDCSN",                                        /* 929 */
  "ACMBOMSTANDARDDIN",                                        /* 930 */
  "ACMBOMSTANDARDISO",                                        /* 931 */
  "ACMCENTERLINESTANDARDANSI",                                /* 932 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 933 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 934 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 935 */
  "ACMCENTERLINESTANDARDGB",                                  /* 936 */
  "ACMCENTERLINESTANDARDISO",                                 /* 937 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 938 */
  "ACMDATADICTIONARY",                                        /* 939 */
  "ACMDATAENTRY",                                             /* 940 */
  "ACMDATAENTRYBLOCK",                                        /* 941 */
  "ACMDATAENTRYPART",                                         /* 942 */
  "ACMDATUMID",                                               /* 943 */
  "ACMDATUMSTANDARDANSI",                                     /* 944 */
  "ACMDATUMSTANDARDBSI",                                      /* 945 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 946 */
  "ACMDATUMSTANDARDCSN",                                      /* 947 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 948 */
  "ACMDATUMSTANDARDDIN",                                      /* 949 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 950 */
  "ACMDATUMSTANDARDGB",                                       /* 951 */
  "ACMDATUMSTANDARDGOST",                                     /* 952 */
  "ACMDATUMSTANDARDISO",                                      /* 953 */
  "ACMDATUMSTANDARDISO2012",                                  /* 954 */
  "ACMDATUMSTANDARDJIS",                                      /* 955 */
  "ACMDATUMTARGET",                                           /* 956 */
  "ACMDETAILSTANDARDANSI",                                    /* 957 */
  "ACMDETAILSTANDARDBSI",                                     /* 958 */
  "ACMDETAILSTANDARDCSN",                                     /* 959 */
  "ACMDETAILSTANDARDCUSTOM",                                  /* 960 */
  "ACMDETAILSTANDARDDIN",                                     /* 961 */
  "ACMDETAILSTANDARDGB",                                      /* 962 */
  "ACMDETAILSTANDARDGOST",                                    /* 963 */
  "ACMDETAILSTANDARDISO",                                     /* 964 */
  "ACMDETAILSTANDARDJIS",                                     /* 965 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 966 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 967 */
  "ACMEDGRAPH",                                               /* 968 */
  "ACMEDGRNODE",                                              /* 969 */
  "ACMEDRAWINGMAN",                                           /* 970 */
  "ACMEVIEW",                                                 /* 971 */
  "ACME_DATABASE",                                            /* 972 */
  "ACME_DOCUMENT",                                            /* 973 */
  "ACMFCFRAME",                                               /* 974 */
  "ACMFCFSTANDARDANSI",                                       /* 975 */
  "ACMFCFSTANDARDANSI82",                                     /* 976 */
  "ACMFCFSTANDARDBSI",                                        /* 977 */
  "ACMFCFSTANDARDBSI2013",                                    /* 978 */
  "ACMFCFSTANDARDCSN",                                        /* 979 */
  "ACMFCFSTANDARDCSN2013",                                    /* 980 */
  "ACMFCFSTANDARDDIN",                                        /* 981 */
  "ACMFCFSTANDARDDIN2008",                                    /* 982 */
  "ACMFCFSTANDARDGB",                                         /* 983 */
  "ACMFCFSTANDARDGB2008",                                     /* 984 */
  "ACMFCFSTANDARDGOST",                                       /* 985 */
  "ACMFCFSTANDARDISO",                                        /* 986 */
  "ACMFCFSTANDARDISO2004",                                    /* 987 */
  "ACMFCFSTANDARDISO2012",                                    /* 988 */
  "ACMFCFSTANDARDJIS",                                        /* 989 */
  "ACMFCFSTANDARDJIS98",                                      /* 990 */
  "ACMFEATID",                                                /* 991 */
  "ACMIDSTANDARDANSI",                                        /* 992 */
  "ACMIDSTANDARDANSI82",                                      /* 993 */
  "ACMIDSTANDARDBSI",                                         /* 994 */
  "ACMIDSTANDARDBSI2013",                                     /* 995 */
  "ACMIDSTANDARDCSN",                                         /* 996 */
  "ACMIDSTANDARDCSN2013",                                     /* 997 */
  "ACMIDSTANDARDDIN",                                         /* 998 */
  "ACMIDSTANDARDDIN2008",                                     /* 999 */
  "ACMIDSTANDARDDIN2012",                                     /* 1000 */
  "ACMIDSTANDARDGB",                                          /* 1001 */
  "ACMIDSTANDARDGB2008",                                      /* 1002 */
  "ACMIDSTANDARDGOST",                                        /* 1003 */
  "ACMIDSTANDARDISO",                                         /* 1004 */
  "ACMIDSTANDARDISO2004",                                     /* 1005 */
  "ACMIDSTANDARDISO2012",                                     /* 1006 */
  "ACMIDSTANDARDJIS",                                         /* 1007 */
  "ACMIDSTDJIS",                                              /* 1008 */
  "ACMJOINT",                                                 /* 1009 */
  "ACMJOINTSTANDARDGOST",                                     /* 1010 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 1011 */
  "ACMNOTESTANDARDANSI",                                      /* 1012 */
  "ACMNOTESTANDARDBSI",                                       /* 1013 */
  "ACMNOTESTANDARDCSN",                                       /* 1014 */
  "ACMNOTESTANDARDDIN",                                       /* 1015 */
  "ACMNOTESTANDARDGB",                                        /* 1016 */
  "ACMNOTESTANDARDGOST",                                      /* 1017 */
  "ACMNOTESTANDARDISO",                                       /* 1018 */
  "ACMNOTESTANDARDJIS",                                       /* 1019 */
  "ACMPARAMPROPMGR",                                          /* 1020 */
  "ACMPARTLIST",                                              /* 1021 */
  "ACMPARTREF",                                               /* 1022 */
  "ACMPICKOBJ",                                               /* 1023 */
  "ACMPPTEMPLATEMGR",                                         /* 1024 */
  "ACMPPVIEWDATAFILER",                                       /* 1025 */
  "ACMSECTIONSTANDARDANSI",                                   /* 1026 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 1027 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 1028 */
  "ACMSECTIONSTANDARDDIN",                                    /* 1029 */
  "ACMSECTIONSTANDARDISO",                                    /* 1030 */
  "ACMSECTIONSTANDARDISO2001",                                /* 1031 */
  "ACMSECTIONSYMSTANDARDANSI",                                /* 1032 */
  "ACMSECTIONSYMSTANDARDBSI",                                 /* 1033 */
  "ACMSECTIONSYMSTANDARDBSI2001",                             /* 1034 */
  "ACMSECTIONSYMSTANDARDCSN",                                 /* 1035 */
  "ACMSECTIONSYMSTANDARDCSN2002",                             /* 1036 */
  "ACMSECTIONSYMSTANDARDCUSTOM",                              /* 1037 */
  "ACMSECTIONSYMSTANDARDDIN",                                 /* 1038 */
  "ACMSECTIONSYMSTANDARDGB",                                  /* 1039 */
  "ACMSECTIONSYMSTANDARDGB1998",                              /* 1040 */
  "ACMSECTIONSYMSTANDARDGOST",                                /* 1041 */
  "ACMSECTIONSYMSTANDARDISO",                                 /* 1042 */
  "ACMSECTIONSYMSTANDARDISO2001",                             /* 1043 */
  "ACMSECTIONSYMSTANDARDJIS",                                 /* 1044 */
  "ACMSTANDARDANSI",                                          /* 1045 */
  "ACMSTANDARDBSI",                                           /* 1046 */
  "ACMSTANDARDCSN",                                           /* 1047 */
  "ACMSTANDARDDIN",                                           /* 1048 */
  "ACMSTANDARDGB",                                            /* 1049 */
  "ACMSTANDARDGOST",                                          /* 1050 */
  "ACMSTANDARDISO",                                           /* 1051 */
  "ACMSTANDARDJIS",                                           /* 1052 */
  "ACMSURFSTANDARDANSI",                                      /* 1053 */
  "ACMSURFSTANDARDCSN",                                       /* 1054 */
  "ACMSURFSTANDARDDIN",                                       /* 1055 */
  "ACMSURFSTANDARDGB2006",                                    /* 1056 */
  "ACMSURFSTANDARDISO",                                       /* 1057 */
  "ACMSURFSTANDARDISO2002",                                   /* 1058 */
  "ACMSURFSYM",                                               /* 1059 */
  "ACMSURFTEXTSTANDARDANSI",                                  /* 1060 */
  "ACMSURFTEXTSTANDARDBSI",                                   /* 1061 */
  "ACMSURFTEXTSTANDARDBSI2002",                               /* 1062 */
  "ACMSURFTEXTSTANDARDCSN",                                   /* 1063 */
  "ACMSURFTEXTSTANDARDDIN",                                   /* 1064 */
  "ACMSURFTEXTSTANDARDDIN2002",                               /* 1065 */
  "ACMSURFTEXTSTANDARDGB",                                    /* 1066 */
  "ACMSURFTEXTSTANDARDGOST",                                  /* 1067 */
  "ACMSURFTEXTSTANDARDGOST2002",                              /* 1068 */
  "ACMSURFTEXTSTANDARDISO",                                   /* 1069 */
  "ACMSURFTEXTSTANDARDISO2002",                               /* 1070 */
  "ACMSURFTEXTSTANDARDJIS",                                   /* 1071 */
  "ACMSURFTEXTSTANDARDJIS2003",                               /* 1072 */
  "ACMTAPERSTANDARDANSI",                                     /* 1073 */
  "ACMTAPERSTANDARDBSI",                                      /* 1074 */
  "ACMTAPERSTANDARDCSN",                                      /* 1075 */
  "ACMTAPERSTANDARDDIN",                                      /* 1076 */
  "ACMTAPERSTANDARDGB",                                       /* 1077 */
  "ACMTAPERSTANDARDGOST",                                     /* 1078 */
  "ACMTAPERSTANDARDISO",                                      /* 1079 */
  "ACMTAPERSTANDARDJIS",                                      /* 1080 */
  "ACMTAPERSYM",                                              /* 1081 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1082 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1083 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1084 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1085 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1086 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1087 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1088 */
  "ACMWELDINGSTANDARDANSI",                                   /* 1089 */
  "ACMWELDINGSTANDARDBSI",                                    /* 1090 */
  "ACMWELDINGSTANDARDCSN",                                    /* 1091 */
  "ACMWELDINGSTANDARDDIN",                                    /* 1092 */
  "ACMWELDINGSTANDARDGB",                                     /* 1093 */
  "ACMWELDINGSTANDARDGOST",                                   /* 1094 */
  "ACMWELDINGSTANDARDISO",                                    /* 1095 */
  "ACMWELDINGSTANDARDJIS",                                    /* 1096 */
  "ACMWELDSTANDARDANSI",                                      /* 1097 */
  "ACMWELDSTANDARDCSN",                                       /* 1098 */
  "ACMWELDSTANDARDDIN",                                       /* 1099 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1100 */
  "ACMWELDSTANDARDISO",                                       /* 1101 */
  "ACMWELDSTANDARDISO2013",                                   /* 1102 */
  "ACMWELDSTANDARDISO2019",                                   /* 1103 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1104 */
  "ACMWELDSYM",                                               /* 1105 */
  "ACRFATTGENMGR",                                            /* 1106 */
  "ACRFINSADJ",                                               /* 1107 */
  "ACRFINSADJUSTERMGR",                                       /* 1108 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1109 */
  "ACRFOBJATTMGR",                                            /* 1110 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1111 */
  "AC_AM_2D_XREF_MGR",                                        /* 1112 */
  "AC_AM_BASIC_VIEW",                                         /* 1113 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1114 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1115 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1116 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1117 */
  "AC_AM_DETAIL_VIEW",                                        /* 1118 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1119 */
  "AC_AM_DIRTY_NODES",                                        /* 1120 */
  "AC_AM_HIDE_SITUATION",                                     /* 1121 */
  "AC_AM_MAPPER_CACHE",                                       /* 1122 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1123 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1124 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1125 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1126 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1127 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1128 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1129 */
  "ADAPPL",                                                   /* 1130 */
  "AECCU_COL_BLOCK",                                          /* 1131 */
  "AECCU_COL_CONNECTOR",                                      /* 1132 */
  "AECCU_COL_CON_COINCIDENT",                                 /* 1133 */
  "AECCU_COL_CON_CONCENTRIC",                                 /* 1134 */
  "AECCU_COL_CON_EQUAL_DISTANCE",                             /* 1135 */
  "AECCU_COL_CON_EQUAL_RADIUS",                               /* 1136 */
  "AECCU_COL_CON_MIDPOINT",                                   /* 1137 */
  "AECCU_COL_CON_NORMAL",                                     /* 1138 */
  "AECCU_COL_CON_PARALLEL",                                   /* 1139 */
  "AECCU_COL_CON_PERPENDICULAR",                              /* 1140 */
  "AECCU_COL_CON_SYMMETRIC",                                  /* 1141 */
  "AECCU_COL_CON_TANGENT",                                    /* 1142 */
  "AECCU_COL_DIM_ANGLE",                                      /* 1143 */
  "AECCU_COL_DIM_DIAMETER",                                   /* 1144 */
  "AECCU_COL_DIM_DISTANCE",                                   /* 1145 */
  "AECCU_COL_DIM_LENGTH",                                     /* 1146 */
  "AECCU_COL_DIM_MAJOR_RADIUS",                               /* 1147 */
  "AECCU_COL_DIM_MINOR_RADIUS",                               /* 1148 */
  "AECCU_COL_DIM_RADIUS",                                     /* 1149 */
  "AECCU_COL_GEOMETRY_CIRCARC2D",                             /* 1150 */
  "AECCU_COL_GEOMETRY_ELLIPARC2D",                            /* 1151 */
  "AECCU_COL_GEOMETRY_LINE2D",                                /* 1152 */
  "AECCU_COL_GEOMETRY_POINT2D",                               /* 1153 */
  "AECCU_COL_LAYOUTDATA",                                     /* 1154 */
  "AECCU_COL_MODIFIER_ADD",                                   /* 1155 */
  "AECCU_COL_MODIFIER_CUTPLANE",                              /* 1156 */
  "AECCU_COL_MODIFIER_EXTRUSION",                             /* 1157 */
  "AECCU_COL_MODIFIER_GROUP",                                 /* 1158 */
  "AECCU_COL_MODIFIER_PATH",                                  /* 1159 */
  "AECCU_COL_MODIFIER_SUBTRACT",                              /* 1160 */
  "AECCU_COL_MODIFIER_TRANSITION",                            /* 1161 */
  "AECCU_COL_PROFILE",                                        /* 1162 */
  "AECCU_COL_PROFILE_REL",                                    /* 1163 */
  "AECCU_COL_WORKPLANE",                                      /* 1164 */
  "AECCU_COL_WORKPLANE_REF",                                  /* 1165 */
  "AECC_ALIGNMENT",                                           /* 1166 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1167 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1168 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1169 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1170 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1171 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1172 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1173 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1174 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1175 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1176 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1177 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1178 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1179 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1180 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1181 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1182 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1183 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1184 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1185 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1186 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1187 */
  "AECC_ANNOTATION",                                          /* 1188 */
  "AECC_APPURTENANCE",                                        /* 1189 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1190 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1191 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1192 */
  "AECC_ASSEMBLY",                                            /* 1193 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1194 */
  "AECC_ASSOC_ACTION",                                        /* 1195 */
  "AECC_ASSOC_DEPENDENCY",                                    /* 1196 */
  "AECC_ASSOC_DEPENDENCY_BODY",                               /* 1197 */
  "AECC_ASSOC_INTERSECTION_ACTION_BODY",                      /* 1198 */
  "AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY",        /* 1199 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1200 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1201 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1202 */
  "AECC_BAND_STYLE",                                          /* 1203 */
  "AECC_BAND_STYLE_SET",                                      /* 1204 */
  "AECC_BUILDINGELEMENTCOL",                                  /* 1205 */
  "AECC_BUILDINGSITE",                                        /* 1206 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1207 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1208 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1209 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1210 */
  "AECC_CATCHMENT",                                           /* 1211 */
  "AECC_CATCHMENTAREA_LABEL",                                 /* 1212 */
  "AECC_CATCHMENT_STYLE",                                     /* 1213 */
  "AECC_CIVILBASESTATE",                                      /* 1214 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1215 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1216 */
  "AECC_CLASS_NODE",                                          /* 1217 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1218 */
  "AECC_COGO_POINT",                                          /* 1219 */
  "AECC_CONTOUR",                                             /* 1220 */
  "AECC_CONTOURVIEW",                                         /* 1221 */
  "AECC_CONTOUR_STYLE",                                       /* 1222 */
  "AECC_CORRIDOR",                                            /* 1223 */
  "AECC_CORRIDOR_STYLE",                                      /* 1224 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1225 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1226 */
  "AECC_CSVGRID",                                             /* 1227 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1228 */
  "AECC_CURVE_TABLE",                                         /* 1229 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1230 */
  "AECC_DB_CFDBDATA",                                         /* 1231 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1232 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1233 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1234 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1235 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1236 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1237 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1238 */
  "AECC_DICT_RECORD",                                         /* 1239 */
  "AECC_DISP_REP",                                            /* 1240 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1241 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1242 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1243 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1244 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1245 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1246 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1247 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1248 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1249 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1250 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1251 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1252 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1253 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1254 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1255 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1256 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1257 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1258 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1259 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1260 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1261 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1262 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1263 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1264 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1265 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1266 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1267 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1268 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1269 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1270 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1271 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1272 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1273 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1274 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1275 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1276 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1277 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1278 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1279 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1280 */
  "AECC_DISP_REP_FACE",                                       /* 1281 */
  "AECC_DISP_REP_FEATURE",                                    /* 1282 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1283 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1284 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1285 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1286 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1287 */
  "AECC_DISP_REP_FITTING",                                    /* 1288 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1289 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1290 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1291 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1292 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1293 */
  "AECC_DISP_REP_GRADING",                                    /* 1294 */
  "AECC_DISP_REP_GRAPH",                                      /* 1295 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1296 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1297 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1298 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1299 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1300 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1301 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1302 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1303 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1304 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1305 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1306 */
  "AECC_DISP_REP_LABELING",                                   /* 1307 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1308 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1309 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1310 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1311 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1312 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1313 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1314 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1315 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1316 */
  "AECC_DISP_REP_NETWORK",                                    /* 1317 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1318 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1319 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1320 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1321 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1322 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1323 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1324 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1325 */
  "AECC_DISP_REP_PIPE",                                       /* 1326 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1327 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1328 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1329 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1330 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1331 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1332 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1333 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1334 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1335 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1336 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1337 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1338 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1339 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1340 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1341 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1342 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1343 */
  "AECC_DISP_REP_PROFILE",                                    /* 1344 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1345 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1346 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1347 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1348 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1349 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1350 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1351 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1352 */
  "AECC_DISP_REP_REHAB_NOTE_LABEL",                           /* 1353 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1354 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1355 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1356 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1357 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1358 */
  "AECC_DISP_REP_SECTION",                                    /* 1359 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1360 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1361 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1362 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1363 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1364 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1365 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1366 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1367 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1368 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1369 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1370 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1371 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1372 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1373 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1374 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1375 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1376 */
  "AECC_DISP_REP_SHEET",                                      /* 1377 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1378 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1379 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1380 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1381 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1382 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1383 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1384 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1385 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1386 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1387 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1388 */
  "AECC_DISP_REP_SURFACE",                                    /* 1389 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1390 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1391 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1392 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1393 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1394 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1395 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1396 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1397 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1398 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1399 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1400 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1401 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1402 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1403 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1404 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1405 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1406 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1407 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1408 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1409 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1410 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1411 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1412 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1413 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1414 */
  "AECC_ENTITY",                                              /* 1415 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1416 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1417 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1418 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1419 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1420 */
  "AECC_FCCL_INFOS",                                          /* 1421 */
  "AECC_FEATURE",                                             /* 1422 */
  "AECC_FEATURELINE_STYLE",                                   /* 1423 */
  "AECC_FEATURE_LABEL",                                       /* 1424 */
  "AECC_FEATURE_LINE",                                        /* 1425 */
  "AECC_FEATURE_STYLE",                                       /* 1426 */
  "AECC_FITTING",                                             /* 1427 */
  "AECC_FITTING_LABEL",                                       /* 1428 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1429 */
  "AECC_FITTING_STYLE",                                       /* 1430 */
  "AECC_FLOWPATH_LABEL",                                      /* 1431 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1432 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1433 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1434 */
  "AECC_GEO",                                                 /* 1435 */
  "AECC_GEO_AEC",                                             /* 1436 */
  "AECC_GRADEVIEW",                                           /* 1437 */
  "AECC_GRADING",                                             /* 1438 */
  "AECC_GRADING_CRITERIA",                                    /* 1439 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1440 */
  "AECC_GRADING_GROUP",                                       /* 1441 */
  "AECC_GRADING_STYLE",                                       /* 1442 */
  "AECC_GRAPH",                                               /* 1443 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1444 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1445 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1446 */
  "AECC_GRAPH_STYLE",                                         /* 1447 */
  "AECC_GRID_SURFACE",                                        /* 1448 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1449 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1450 */
  "AECC_INTERFERENCE",                                        /* 1451 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1452 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1453 */
  "AECC_INTERNAL_POINTS_API",                                 /* 1454 */
  "AECC_INTERSECTION",                                        /* 1455 */
  "AECC_INTERSECTION_BASE",                                   /* 1456 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1457 */
  "AECC_INTERSECTION_STYLE",                                  /* 1458 */
  "AECC_LABEL",                                               /* 1459 */
  "AECC_LABELING",                                            /* 1460 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1461 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1462 */
  "AECC_LABEL_NODE",                                          /* 1463 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1464 */
  "AECC_LABEL_STYLE",                                         /* 1465 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1466 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1467 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1468 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1469 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1470 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1471 */
  "AECC_LEGEND_TABLE",                                        /* 1472 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1473 */
  "AECC_LINE_TABLE",                                          /* 1474 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1475 */
  "AECC_MAPCHECK",                                            /* 1476 */
  "AECC_MARKER_STYLE",                                        /* 1477 */
  "AECC_MASSHAULLINE",                                        /* 1478 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1479 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1480 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1481 */
  "AECC_MATCHLINE",                                           /* 1482 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1483 */
  "AECC_MATCHLINE_STYLE",                                     /* 1484 */
  "AECC_MATERIAL_STYLE",                                      /* 1485 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1486 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1487 */
  "AECC_NETWORK",                                             /* 1488 */
  "AECC_NETWORK_BASE",                                        /* 1489 */
  "AECC_NETWORK_PART",                                        /* 1490 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1491 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1492 */
  "AECC_NETWORK_PART_DEF",                                    /* 1493 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1494 */
  "AECC_NETWORK_PART_LIST",                                   /* 1495 */
  "AECC_NETWORK_PART_RULES",                                  /* 1496 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1497 */
  "AECC_NETWORK_RULE",                                        /* 1498 */
  "AECC_NETWORK_TRUESECTION",                                 /* 1499 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1500 */
  "AECC_OBJECT",                                              /* 1501 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1502 */
  "AECC_PARCEL",                                              /* 1503 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1504 */
  "AECC_PARCEL_NODE",                                         /* 1505 */
  "AECC_PARCEL_SEGMENT",                                      /* 1506 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1507 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1508 */
  "AECC_PARCEL_STYLE",                                        /* 1509 */
  "AECC_PARCEL_TABLE",                                        /* 1510 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1511 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1512 */
  "AECC_PART_SECTION_LABEL",                                  /* 1513 */
  "AECC_PART_SIZE_FILTER",                                    /* 1514 */
  "AECC_PIPE",                                                /* 1515 */
  "AECC_PIPENETWORKBAND_LABELGROUP",                          /* 1516 */
  "AECC_PIPE_LABEL",                                          /* 1517 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1518 */
  "AECC_PIPE_RULES",                                          /* 1519 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1520 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1521 */
  "AECC_PIPE_STYLE",                                          /* 1522 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1523 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1524 */
  "AECC_PLANPROD",                                            /* 1525 */
  "AECC_POINT",                                               /* 1526 */
  "AECC_POINTCLOUD_DATA",                                     /* 1527 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1528 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1529 */
  "AECC_POINTVIEW",                                           /* 1530 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1531 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1532 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1533 */
  "AECC_POINT_GROUP",                                         /* 1534 */
  "AECC_POINT_GROUP_NODE",                                    /* 1535 */
  "AECC_POINT_NODE",                                          /* 1536 */
  "AECC_POINT_PG",                                            /* 1537 */
  "AECC_POINT_STYLE",                                         /* 1538 */
  "AECC_POINT_TABLE",                                         /* 1539 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1540 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1541 */
  "AECC_PRESSUREPIPE",                                        /* 1542 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1543 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1544 */
  "AECC_PRESSURE_PART",                                       /* 1545 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1546 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1547 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1548 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1549 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1550 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1551 */
  "AECC_PROFILE",                                             /* 1552 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1553 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1554 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1555 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1556 */
  "AECC_PROFILE_CROSSING",                                    /* 1557 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1558 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1559 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1560 */
  "AECC_PROFILE_PROJECTION",                                  /* 1561 */
  "AECC_PROFILE_STYLE",                                       /* 1562 */
  "AECC_PROFILE_VIEW",                                        /* 1563 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1564 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1565 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1566 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1567 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1568 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1569 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1570 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1571 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1572 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1573 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1574 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1575 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1576 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1577 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1578 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1579 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1580 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1581 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1582 */
  "AECC_QUERY_STATEMENT",                                     /* 1583 */
  "AECC_REFERENCED_ITEM_HOST",                                /* 1584 */
  "AECC_REFERENCED_STYLE_CACHE",                              /* 1585 */
  "AECC_REFERENCED_STYLE_INFO_HOST",                          /* 1586 */
  "AECC_REFERENCED_STYLE_INFO_INDEX",                         /* 1587 */
  "AECC_REFERENCED_TEMPLATE_HOST",                            /* 1588 */
  "AECC_REFERENCED_TEMPLATE_RECORD_LIST",                     /* 1589 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1590 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1591 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1592 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1593 */
  "AECC_ROADWAYSTATE",                                        /* 1594 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1595 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1596 */
  "AECC_RUNTIMESTATE",                                        /* 1597 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1598 */
  "AECC_SAMPLE_LINE",                                         /* 1599 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1600 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1601 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1602 */
  "AECC_SECTION",                                             /* 1603 */
  "AECC_SECTIONALDTABAND_LABELGROUP",                         /* 1604 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1605 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1606 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1607 */
  "AECC_SECTION_CORRIDOR",                                    /* 1608 */
  "AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP",                  /* 1609 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1610 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1611 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1612 */
  "AECC_SECTION_LABEL_SET",                                   /* 1613 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1614 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1615 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1616 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1617 */
  "AECC_SECTION_PROJECTION",                                  /* 1618 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1619 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1620 */
  "AECC_SECTION_STYLE",                                       /* 1621 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1622 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1623 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1624 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1625 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1626 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1627 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1628 */
  "AECC_SETTINGS_NODE",                                       /* 1629 */
  "AECC_SHEET",                                               /* 1630 */
  "AECC_SHEET_STYLE",                                         /* 1631 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1632 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1633 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1634 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1635 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1636 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1637 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1638 */
  "AECC_STRUCTURE",                                           /* 1639 */
  "AECC_STRUCTURE_LABEL",                                     /* 1640 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1641 */
  "AECC_STRUCTURE_RULES",                                     /* 1642 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1643 */
  "AECC_STR_CATCHMENT_AREA_GROUP",                            /* 1644 */
  "AECC_STR_CATCHMENT_AREA_GROUPS",                           /* 1645 */
  "AECC_STUCTURE_STYLE",                                      /* 1646 */
  "AECC_STYLE",                                               /* 1647 */
  "AECC_SUBASSEMBLY",                                         /* 1648 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1649 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1650 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1651 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1652 */
  "AECC_SURFACE",                                             /* 1653 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1654 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1655 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1656 */
  "AECC_SURFACE_STYLE",                                       /* 1657 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1658 */
  "AECC_SVFIGURE",                                            /* 1659 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1660 */
  "AECC_SVFIGURE_STYLE",                                      /* 1661 */
  "AECC_SVNETWORK",                                           /* 1662 */
  "AECC_SVNETWORK_STYLE",                                     /* 1663 */
  "AECC_TABLE",                                               /* 1664 */
  "AECC_TABLE_STYLE",                                         /* 1665 */
  "AECC_TAG_MANAGER",                                         /* 1666 */
  "AECC_TIN_SURFACE",                                         /* 1667 */
  "AECC_TREE_NODE",                                           /* 1668 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1669 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1670 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1671 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1672 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1673 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1674 */
  "AECC_VALIGNMENT_LABELING",                                 /* 1675 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1676 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1677 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1678 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1679 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1680 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1681 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1682 */
  "AECC_VIEWFRAME",                                           /* 1683 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1684 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1685 */
  "AECC_VIEWPORT_NODE",                                       /* 1686 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1687 */
  "AECC_XTREE_NODE",                                          /* 1688 */
  "AECIDBCOLOR",                                              /* 1689 */
  "AECIDBCOLORMAP",                                           /* 1690 */
  "AECIDBEMBEDDEDIMAGEDATA",                                  /* 1691 */
  "AECIDBEMBEDDEDRASTERIMAGE",                                /* 1692 */
  "AECIDBEMBEDDEDRASTERIMAGEDEF",                             /* 1693 */
  "AECIDBRASTERIMAGEDEF",                                     /* 1694 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1695 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1696 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1697 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1698 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1699 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1700 */
  "AECS_DISP_REP_MEMBER",                                     /* 1701 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1702 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1703 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1704 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1705 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1706 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1707 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1708 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1709 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1710 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1711 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1712 */
  "AECS_MEMBER",                                              /* 1713 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1714 */
  "AECS_MEMBER_STYLE",                                        /* 1715 */
  "AEC_2DSECTION_STYLE",                                      /* 1716 */
  "AEC_2D_SECTION",                                           /* 1717 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1718 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1719 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1720 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1721 */
  "AEC_AECDBAREASTYLE",                                       /* 1722 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1723 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1724 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1725 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1726 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1727 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1728 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1729 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1730 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1731 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1732 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1733 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1734 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1735 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1736 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1737 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1738 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1739 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1740 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1741 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1742 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1743 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1744 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1745 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1746 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1747 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1748 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1749 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1750 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1751 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1752 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1753 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1754 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1755 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1756 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1757 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1758 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1759 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1760 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1761 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1762 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1763 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1764 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1765 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1766 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1767 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1768 */
  "AEC_AECDBZONEDEF",                                         /* 1769 */
  "AEC_AECDBZONESTYLE",                                       /* 1770 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1771 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1772 */
  "AEC_ANCHOR",                                               /* 1773 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1774 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1775 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1776 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1777 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1778 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1779 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1780 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1781 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1782 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1783 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1784 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1785 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1786 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1787 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1788 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1789 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1790 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1791 */
  "AEC_ANCHOR_RAILING",                                       /* 1792 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1793 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1794 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1795 */
  "AEC_ANCHOR_TO_REF",                                        /* 1796 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1797 */
  "AEC_AREA",                                                 /* 1798 */
  "AEC_AREAGROUP",                                            /* 1799 */
  "AEC_BDG_ELEVLINE",                                         /* 1800 */
  "AEC_BDG_SECTION",                                          /* 1801 */
  "AEC_BDG_SECTIONLINE",                                      /* 1802 */
  "AEC_BLOCK_REF",                                            /* 1803 */
  "AEC_BLOCK_REF_PATH",                                       /* 1804 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1805 */
  "AEC_CAMERA",                                               /* 1806 */
  "AEC_CEILING_GRID",                                         /* 1807 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1808 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1809 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1810 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1811 */
  "AEC_CLIP_VOLUME",                                          /* 1812 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1813 */
  "AEC_COLUMN_GRID",                                          /* 1814 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1815 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1816 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1817 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1818 */
  "AEC_CVSECTIONVIEW",                                        /* 1819 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1820 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1821 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1822 */
  "AEC_DC_CONTENT",                                           /* 1823 */
  "AEC_DICT_RECORD",                                          /* 1824 */
  "AEC_DIMENSION_GROUP",                                      /* 1825 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1826 */
  "AEC_DIM_STYLE",                                            /* 1827 */
  "AEC_DISPLAYTHEME",                                         /* 1828 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1829 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1830 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1831 */
  "AEC_DISP_PROPS",                                           /* 1832 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1833 */
  "AEC_DISP_PROPS_AREA",                                      /* 1834 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1835 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1836 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1837 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1838 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1839 */
  "AEC_DISP_PROPS_DIM",                                       /* 1840 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1841 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1842 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1843 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1844 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1845 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1846 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1847 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1848 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1849 */
  "AEC_DISP_PROPS_ENT",                                       /* 1850 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1851 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1852 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1853 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1854 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1855 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1856 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1857 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1858 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1859 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1860 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1861 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1862 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1863 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1864 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1865 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1866 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1867 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1868 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1869 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1870 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1871 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1872 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1873 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1874 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1875 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1876 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1877 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1878 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1879 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1880 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1881 */
  "AEC_DISP_PROPS_WALL",                                      /* 1882 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1883 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1884 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1885 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1886 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1887 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1888 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1889 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1890 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1891 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1892 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1893 */
  "AEC_DISP_REP",                                             /* 1894 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1895 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1896 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1897 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1898 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1899 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1900 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1901 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1902 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1903 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1904 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1905 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1906 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1907 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1908 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1909 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1910 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1911 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1912 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1913 */
  "AEC_DISP_REP_AREA",                                        /* 1914 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1915 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1916 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1917 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1918 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1919 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1920 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1921 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1922 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1923 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1924 */
  "AEC_DISP_REP_CAMERA",                                      /* 1925 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1926 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1927 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1928 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1929 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1930 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1931 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1932 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1933 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1934 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1935 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1936 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1937 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1938 */
  "AEC_DISP_REP_COL_CONEQUALRADIUS",                          /* 1939 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1940 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1941 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1942 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1943 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1944 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1945 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1946 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1947 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1948 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1949 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1950 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1951 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1952 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1953 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1954 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1955 */
  "AEC_DISP_REP_COL_MODIFIER",                                /* 1956 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1957 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1958 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1959 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1960 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1961 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1962 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1963 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1964 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1965 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1966 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1967 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1968 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1969 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1970 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1971 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1972 */
  "AEC_DISP_REP_CONFIG",                                      /* 1973 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1974 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1975 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1976 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1977 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1978 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1979 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1980 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1981 */
  "AEC_DISP_REP_DOOR",                                        /* 1982 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1983 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1984 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1985 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1986 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1987 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1988 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1989 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1990 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1991 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1992 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1993 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1994 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1995 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1996 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1997 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1998 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1999 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 2000 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 2001 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 2002 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 2003 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 2004 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 2005 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 2006 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 2007 */
  "AEC_DISP_REP_MATERIAL",                                    /* 2008 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 2009 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 2010 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 2011 */
  "AEC_DISP_REP_OPENING",                                     /* 2012 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 2013 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 2014 */
  "AEC_DISP_REP_POLYGON",                                     /* 2015 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 2016 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 2017 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 2018 */
  "AEC_DISP_REP_RAILING",                                     /* 2019 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 2020 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 2021 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 2022 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 2023 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 2024 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 2025 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 2026 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 2027 */
  "AEC_DISP_REP_ROOF",                                        /* 2028 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 2029 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 2030 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 2031 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 2032 */
  "AEC_DISP_REP_SET",                                         /* 2033 */
  "AEC_DISP_REP_SLAB",                                        /* 2034 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 2035 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 2036 */
  "AEC_DISP_REP_SLICE",                                       /* 2037 */
  "AEC_DISP_REP_SPACE",                                       /* 2038 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 2039 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 2040 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 2041 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 2042 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 2043 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 2044 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 2045 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 2046 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 2047 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 2048 */
  "AEC_DISP_REP_STAIR",                                       /* 2049 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 2050 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 2051 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 2052 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 2053 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 2054 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 2055 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 2056 */
  "AEC_DISP_REP_WALL",                                        /* 2057 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 2058 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 2059 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 2060 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 2061 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 2062 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 2063 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 2064 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 2065 */
  "AEC_DISP_REP_WINDOW",                                      /* 2066 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 2067 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 2068 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 2069 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 2070 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 2071 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 2072 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 2073 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 2074 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 2075 */
  "AEC_DISP_REP_ZONE",                                        /* 2076 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 2077 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 2078 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 2079 */
  "AEC_DISPREPWALLXSECTION",                                  /* 2080 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 2081 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 2082 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 2083 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 2084 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 2085 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 2086 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 2087 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 2088 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 2089 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 2090 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 2091 */
  "AEC_DOOR",                                                 /* 2092 */
  "AEC_DOOR_STYLE",                                           /* 2093 */
  "AEC_ENDCAP_STYLE",                                         /* 2094 */
  "AEC_ENTITY",                                               /* 2095 */
  "AEC_ENT_REF",                                              /* 2096 */
  "AEC_FRAME_DEF",                                            /* 2097 */
  "AEC_GEO",                                                  /* 2098 */
  "AEC_GRID_ASSEMBLY",                                        /* 2099 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 2100 */
  "AEC_LAYERKEY_STYLE",                                       /* 2101 */
  "AEC_LAYOUT_CURVE",                                         /* 2102 */
  "AEC_LAYOUT_GRID2D",                                        /* 2103 */
  "AEC_LAYOUT_GRID3D",                                        /* 2104 */
  "AEC_LAYOUT_TOOL",                                          /* 2105 */
  "AEC_LIST_DEF",                                             /* 2106 */
  "AEC_LIST_ITEM",                                            /* 2107 */
  "AEC_MASKBLOCK_DEF",                                        /* 2108 */
  "AEC_MASKBLOCK_REF",                                        /* 2109 */
  "AEC_MASS_ELEM",                                            /* 2110 */
  "AEC_MASS_ELEM_STYLE",                                      /* 2111 */
  "AEC_MASS_GROUP",                                           /* 2112 */
  "AEC_MATERIAL_DEF",                                         /* 2113 */
  "AEC_MVBLOCK_DEF",                                          /* 2114 */
  "AEC_MVBLOCK_REF",                                          /* 2115 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 2116 */
  "AEC_OBJECT",                                               /* 2117 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 2118 */
  "AEC_OPENFILLER",                                           /* 2119 */
  "AEC_OPENING",                                              /* 2120 */
  "AEC_OPENINGBASE",                                          /* 2121 */
  "AEC_POINT",                                                /* 2122 */
  "AEC_POLYGON",                                              /* 2123 */
  "AEC_POLYGON_STYLE",                                        /* 2124 */
  "AEC_PROFILE_DEF",                                          /* 2125 */
  "AEC_PROPERTY_SET_DEF",                                     /* 2126 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 2127 */
  "AEC_RAILING",                                              /* 2128 */
  "AEC_RAILING_STYLE",                                        /* 2129 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 2130 */
  "AEC_REF_DOC",                                              /* 2131 */
  "AEC_ROOF",                                                 /* 2132 */
  "AEC_ROOFSLAB",                                             /* 2133 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2134 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2135 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2136 */
  "AEC_SCHEDULE_TABLE",                                       /* 2137 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2138 */
  "AEC_SLAB",                                                 /* 2139 */
  "AEC_SLABBASE",                                             /* 2140 */
  "AEC_SLABEDGE_STYLE",                                       /* 2141 */
  "AEC_SLAB_STYLE",                                           /* 2142 */
  "AEC_SLICE",                                                /* 2143 */
  "AEC_SPACE",                                                /* 2144 */
  "AEC_SPACE_BOUNDARY",                                       /* 2145 */
  "AEC_SPACE_STYLES",                                         /* 2146 */
  "AEC_STAIR",                                                /* 2147 */
  "AEC_STAIR_STYLE",                                          /* 2148 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2149 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2150 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2151 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2152 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2153 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2154 */
  "AEC_TEXT_NOTE",                                            /* 2155 */
  "AEC_VARS",                                                 /* 2156 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2157 */
  "AEC_VARS_AECBCOL",                                         /* 2158 */
  "AEC_VARS_ARCHBASE",                                        /* 2159 */
  "AEC_VARS_DWG_SETUP",                                       /* 2160 */
  "AEC_VARS_MUNICH",                                          /* 2161 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2162 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2163 */
  "AEC_WALL",                                                 /* 2164 */
  "AEC_WALLMOD_STYLE",                                        /* 2165 */
  "AEC_WALL_STYLE",                                           /* 2166 */
  "AEC_WINDOW",                                               /* 2167 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2168 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2169 */
  "AEC_WINDOW_STYLE",                                         /* 2170 */
  "AEC_ZONE",                                                 /* 2171 */
  "ALIGNMENTGRIPENTITY",                                      /* 2172 */
  "AMCONTEXTMGR",                                             /* 2173 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2174 */
  "AMDTADMENUSTATE",                                          /* 2175 */
  "AMDTAMMENUSTATE",                                          /* 2176 */
  "AMDTANNOTATIONLABEL",                                      /* 2177 */
  "AMDTBROWSERDBTAB",                                         /* 2178 */
  "AMDTDETAILSYM",                                            /* 2179 */
  "AMDTDETAILSYMLABEL",                                       /* 2180 */
  "AMDTDMMENUSTATE",                                          /* 2181 */
  "AMDTEDGELIBOBJECT",                                        /* 2182 */
  "AMDTEDGELIBRARY",                                          /* 2183 */
  "AMDTEDGESTANDARDDIN",                                      /* 2184 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2185 */
  "AMDTEDGESTANDARDGB",                                       /* 2186 */
  "AMDTEDGESTANDARDGOST",                                     /* 2187 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2188 */
  "AMDTEDGESTANDARDISO",                                      /* 2189 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2190 */
  "AMDTEDGESTANDARDJIS",                                      /* 2191 */
  "AMDTEDGESYM",                                              /* 2192 */
  "AMDTFCFLIBOBJECT",                                         /* 2193 */
  "AMDTFCFLIBRARY",                                           /* 2194 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2195 */
  "AMDTGROUPOBJECT",                                          /* 2196 */
  "AMDTINTERNALREACTOR",                                      /* 2197 */
  "AMDTITEMFILTER",                                           /* 2198 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2199 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2200 */
  "AMDTITEMFILTERPARTS",                                      /* 2201 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2202 */
  "AMDTJOINTLIBOBJECT",                                       /* 2203 */
  "AMDTJOINTLIBRARY",                                         /* 2204 */
  "AMDTMCOMMENUSTATE",                                        /* 2205 */
  "AMDTMENUSTATEMGR",                                         /* 2206 */
  "AMDTNAMEDATTR",                                            /* 2207 */
  "AMDTNOTE",                                                 /* 2208 */
  "AMDTNOTETEMPLATEDB",                                       /* 2209 */
  "AMDTRANGEFLTR",                                            /* 2210 */
  "AMDTSECTIONSYM",                                           /* 2211 */
  "AMDTSECTIONSYMLABEL",                                      /* 2212 */
  "AMDTSHEETFLTR",                                            /* 2213 */
  "AMDTSURFPROCESS",                                          /* 2214 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2215 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2216 */
  "AMDTSYSATTR",                                              /* 2217 */
  "AMDTVIEWFLTR",                                             /* 2218 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2219 */
  "AMDTWELDINGLIBRARY",                                       /* 2220 */
  "AMGCAMSYMDIAGRAM",                                         /* 2221 */
  "AMGCAMSYMFLATCAM",                                         /* 2222 */
  "AMGCAMSYMFOLLOWER",                                        /* 2223 */
  "AMGCAMSYMTABLE",                                           /* 2224 */
  "AMGOBJPROPCFG",                                            /* 2225 */
  "AMGSETTINGSOBJ",                                           /* 2226 */
  "AMIMASTER",                                                /* 2227 */
  "AM_ADCIRCTRLINE",                                          /* 2228 */
  "AM_ADLINCTRLINE",                                          /* 2229 */
  "AM_BASE_VIEW",                                             /* 2230 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2231 */
  "AM_CLDFLTS",                                               /* 2232 */
  "AM_DRAWING_MGR",                                           /* 2233 */
  "AM_DWGMGR_NAME",                                           /* 2234 */
  "AM_DWG_DOCUMENT",                                          /* 2235 */
  "AM_DWG_SHEET",                                             /* 2236 */
  "AM_DWG_VIEWPORT",                                          /* 2237 */
  "AM_GREF_AXIS",                                             /* 2238 */
  "AM_GREF_PLANE",                                            /* 2239 */
  "AM_ORTHO_VIEW",                                            /* 2240 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2241 */
  "AM_VIEWDIMDIAMETER",                                       /* 2242 */
  "AM_VIEWDIMLINEAR",                                         /* 2243 */
  "AM_VIEWDIMPARMAP",                                         /* 2244 */
  "ASSOCBOOLOPERACTIONBODY",                                  /* 2245 */
  "ASSOCCLONEANDPOSITIONENTITYACTIONBODY",                    /* 2246 */
  "ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY",                     /* 2247 */
  "ASSOCINVENTORPERSSUBENTIDMANAGER",                         /* 2248 */
  "ASSOCPOSITIONENTITYACTIONBODY",                            /* 2249 */
  "ASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER",                   /* 2250 */
  "BINRECORD",                                                /* 2251 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2252 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2253 */
  "CATALOGSTATE",                                             /* 2254 */
  "CBROWSERAPPOBJECT",                                        /* 2255 */
  "DEPMGR",                                                   /* 2256 */
  "DMBASEELEMENT",                                            /* 2257 */
  "DMDEFAULTSTYLE",                                           /* 2258 */
  "DMFASTDISPLAYELEMENT",                                     /* 2259 */
  "DMGROUP",                                                  /* 2260 */
  "DMLEGEND",                                                 /* 2261 */
  "DMMAP",                                                    /* 2262 */
  "DMMAPMANAGER",                                             /* 2263 */
  "DMSTYLECATEGORY",                                          /* 2264 */
  "DMSTYLELIBRARY",                                           /* 2265 */
  "DMSTYLEREFERENCE",                                         /* 2266 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2267 */
  "DMSURROGATESTYLESETS",                                     /* 2268 */
  "DM_PLACEHOLDER",                                           /* 2269 */
  "EXACTERMXREFMAP",                                          /* 2270 */
  "EXACXREFPANELOBJECT",                                      /* 2271 */
  "EXPO_NOTIFYBLOCK",                                         /* 2272 */
  "EXPO_NOTIFYHALL",                                          /* 2273 */
  "EXPO_NOTIFYPILLAR",                                        /* 2274 */
  "EXPO_NOTIFYSTAND",                                         /* 2275 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2276 */
  "GSMANAGER",                                                /* 2277 */
  "IDWSTREAM",                                                /* 2278 */
  "IDWVERSION",                                               /* 2279 */
  "IRD_DSC_DICT",                                             /* 2280 */
  "IRD_DSC_RECORD",                                           /* 2281 */
  "IRD_OBJ_RECORD",                                           /* 2282 */
  "LEGENDENTITY",                                             /* 2283 */
  "MAPFSMRVOBJECT",                                           /* 2284 */
  "MAPGWSUNDOOBJECT",                                         /* 2285 */
  "MAPIAMMODULE",                                             /* 2286 */
  "MAPIAMMOUDLE",                                             /* 2287 */
  "MAPMETADATAOBJECT",                                        /* 2288 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2289 */
  "McDbContainer2",                                           /* 2290 */
  "McDbMarker",                                               /* 2291 */
  "NAMEDAPPL",                                                /* 2292 */
  "NEWSTDPARTPARLIST",                                        /* 2293 */
  "NOTEPOSITION",                                             /* 2294 */
  "OBJCLONER",                                                /* 2295 */
  "PARAMMGR",                                                 /* 2296 */
  "PARAMSCOPE",                                               /* 2297 */
  "PILLAR",                                                   /* 2298 */
  "STDPART2D",                                                /* 2299 */
  "TCH_ARROW",                                                /* 2300 */
  "TCH_AXIS_LABEL",                                           /* 2301 */
  "TCH_BLOCK_INSERT",                                         /* 2302 */
  "TCH_COLUMN",                                               /* 2303 */
  "TCH_DBCONFIG",                                             /* 2304 */
  "TCH_DIMENSION2",                                           /* 2305 */
  "TCH_DRAWINGINDEX",                                         /* 2306 */
  "TCH_HANDRAIL",                                             /* 2307 */
  "TCH_LINESTAIR",                                            /* 2308 */
  "TCH_OPENING",                                              /* 2309 */
  "TCH_RECTSTAIR",                                            /* 2310 */
  "TCH_SLAB",                                                 /* 2311 */
  "TCH_SPACE",                                                /* 2312 */
  "TCH_TEXT",                                                 /* 2313 */
  "TCH_WALL",                                                 /* 2314 */
  "TGrupoPuntos",                                             /* 2315 */
  "VAACIMAGEINVENTORY",                                       /* 2316 */
  "VAACXREFPANELOBJECT",                                      /* 2317 */
  "VIEWREP",                                                  /* 2318 */
  "VIEWREPBLOCKREFERENCE",                                    /* 2319 */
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
          // The Architecture and Civil classes: none of their groups
          if (memBEGINc (name, "AEC"))
            return false;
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
  "ACDBASSOCCOORDSYSTEMACTIONPARAM",                          /* 566 */
  "ACDBASSOCDEPENDENCY",                                      /* 567 */
  "ACDBASSOCDIMDEPENDENCYBODY",                               /* 568 */
  "ACDBASSOCEDGEACTIONPARAM",                                 /* 569 */
  "ACDBASSOCEDGECHAMFERACTIONBODY",                           /* 570 */
  "ACDBASSOCEDGEFILLETACTIONBODY",                            /* 571 */
  "ACDBASSOCEXTENDSURFACEACTIONBODY",                         /* 572 */
  "ACDBASSOCEXTERNALPERSSUBENTIDHOLDER",                      /* 573 */
  "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",                       /* 574 */
  "ACDBASSOCFACEACTIONPARAM",                                 /* 575 */
  "ACDBASSOCFDMLEADERACTIONBODY",                             /* 576 */
  "ACDBASSOCFILLETSURFACEACTIONBODY",                         /* 577 */
  "ACDBASSOCGEOMDEPENDENCY",                                  /* 578 */
  "ACDBASSOCLOFTEDSURFACEACTIONBODY",                         /* 579 */
  "ACDBASSOCMLEADERACTIONBODY",                               /* 580 */
  "ACDBASSOCNETWORK",                                         /* 581 */
  "ACDBASSOCNETWORKSURFACEACTIONBODY",                        /* 582 */
  "ACDBASSOCOBJECTACTIONPARAM",                               /* 583 */
  "ACDBASSOCOFFSETSURFACEACTIONBODY",                         /* 584 */
  "ACDBASSOCORDINATEDIMACTIONBODY",                           /* 585 */
  "ACDBASSOCOSNAPPOINTREFACTIONPARAM",                        /* 586 */
  "ACDBASSOCPARTSLISTACTIONBODY",                             /* 587 */
  "ACDBASSOCPATCHSURFACEACTIONBODY",                          /* 588 */
  "ACDBASSOCPATHACTIONPARAM",                                 /* 589 */
  "ACDBASSOCPERSSUBENTMANAGER",                               /* 590 */
  "ACDBASSOCPLANESURFACEACTIONBODY",                          /* 591 */
  "ACDBASSOCPOINTREFACTIONPARAM",                             /* 592 */
  "ACDBASSOCREFTABLEACTIONBODY",                              /* 593 */
  "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",                    /* 594 */
  "ACDBASSOCREVOLVEDSURFACEACTIONBODY",                       /* 595 */
  "ACDBASSOCROTATEDDIMACTIONBODY",                            /* 596 */
  "ACDBASSOCSWEPTSURFACEACTIONBODY",                          /* 597 */
  "ACDBASSOCTRIMMINGBODYACTIONPARAM",                         /* 598 */
  "ACDBASSOCTRIMMINGPATHACTIONPARAM",                         /* 599 */
  "ACDBASSOCTRIMSURFACEACTIONBODY",                           /* 600 */
  "ACDBASSOCVALUEDEPENDENCY",                                 /* 601 */
  "ACDBASSOCVARIABLE",                                        /* 602 */
  "ACDBASSOCVERTEXACTIONPARAM",                               /* 603 */
  "ACDBASSOCVIEWBORDERACTIONPARAM",                           /* 604 */
  "ACDBASSOCVIEWLABELACTIONPARAM",                            /* 605 */
  "ACDBASSOCVIEWREPACTIONBODY",                               /* 606 */
  "ACDBASSOCVIEWREPACTIONPARAM",                              /* 607 */
  "ACDBASSOCVIEWREPHATCHACTIONPARAM",                         /* 608 */
  "ACDBASSOCVIEWREPHATCHMANAGER",                             /* 609 */
  "ACDBASSOCVIEWREPPROVISIONALPERSSUBENTIDMANAGER",           /* 610 */
  "ACDBASSOCVIEWSTYLEACTIONPARAM",                            /* 611 */
  "ACDBASSOCVIEWSYMBOLACTIONPARAM",                           /* 612 */
  "BASEPOINTPARAMETERENTITY",                                 /* 613 */
  "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",                       /* 614 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 615 */
  "BLOCKALIGNMENTGRIP",                                       /* 616 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 617 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 618 */
  "BLOCKARRAYACTION",                                         /* 619 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 620 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 621 */
  "BLOCKFLIPACTION",                                          /* 622 */
  "BLOCKFLIPGRIP",                                            /* 623 */
  "BLOCKFLIPPARAMETER",                                       /* 624 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 625 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 626 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 627 */
  "BLOCKLINEARGRIP",                                          /* 628 */
  "BLOCKLINEARPARAMETER",                                     /* 629 */
  "BLOCKLOOKUPACTION",                                        /* 630 */
  "BLOCKLOOKUPGRIP",                                          /* 631 */
  "BLOCKLOOKUPPARAMETER",                                     /* 632 */
  "BLOCKMOVEACTION",                                          /* 633 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 634 */
  "BLOCKPOINTPARAMETER",                                      /* 635 */
  "BLOCKPOLARGRIP",                                           /* 636 */
  "BLOCKPOLARPARAMETER",                                      /* 637 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 638 */
  "BLOCKPROPERTIESTABLE",                                     /* 639 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 640 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 641 */
  "ACDB_BLOCKREPRESENTATION_DATA",                            /* 642 */
  "BLOCKROTATEACTION",                                        /* 643 */
  "BLOCKROTATIONGRIP",                                        /* 644 */
  "BLOCKROTATIONPARAMETER",                                   /* 645 */
  "BLOCKSCALEACTION",                                         /* 646 */
  "BLOCKSTRETCHACTION",                                       /* 647 */
  "BLOCKUSERPARAMETER",                                       /* 648 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 649 */
  "BLOCKVISIBILITYGRIP",                                      /* 650 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 651 */
  "BLOCKXYGRIP",                                              /* 652 */
  "BLOCKXYPARAMETER",                                         /* 653 */
  "CAMERA",                                                   /* 654 */
  "CELLSTYLEMAP",                                             /* 655 */
  "AcDbCenterLineActionBody",                                 /* 656 */
  "AcDbCenterMarkActionBody",                                 /* 657 */
  "AcDbCenterMarkPatternActionBody",                          /* 658 */
  "CONTEXTDATAMANAGER",                                       /* 659 */
  "CSACDOCUMENTOPTIONS",                                      /* 660 */
  "ACDBCURVEPATH",                                            /* 661 */
  "DATALINK",                                                 /* 662 */
  "DATATABLE",                                                /* 663 */
  "DBCOLOR",                                                  /* 664 */
  "DETAILBOUNDARY",                                           /* 665 */
  "ACDBDETAILVIEWSTYLE",                                      /* 666 */
  "DGNDEFINITION",                                            /* 667 */
  "DGNUNDERLAY",                                              /* 668 */
  "DICTIONARYVAR",                                            /* 669 */
  "ACDBDICTIONARYWDFLT",                                      /* 670 */
  "DIMASSOC",                                                 /* 671 */
  "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",                        /* 672 */
  "DRAWINGVIEW",                                              /* 673 */
  "DWFDEFINITION",                                            /* 674 */
  "DWFUNDERLAY",                                              /* 675 */
  "ACDB_DYNAMICBLOCKPROXYNODE",                               /* 676 */
  "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",                  /* 677 */
  "AcDbEdgeExtensionActionBody",                              /* 678 */
  "ACAD_EVALUATION_GRAPH",                                    /* 679 */
  "EXTRUDEDSURFACE",                                          /* 680 */
  "ACDB_FCFOBJECTCONTEXTDATA_CLASS",                          /* 681 */
  "FIELD",                                                    /* 682 */
  "FIELDLIST",                                                /* 683 */
  "FLIPPARAMETERENTITY",                                      /* 684 */
  "FLIPACTIONENTITY",                                         /* 685 */
  "ACDBFUSIONBULLETIN",                                       /* 686 */
  "GEODATA",                                                  /* 687 */
  "AcDbGeoMapDef",                                            /* 688 */
  "GEOMAPIMAGE",                                              /* 689 */
  "POSITIONMARKER",                                           /* 690 */
  "GRADIENT_BACKGROUND",                                      /* 691 */
  "GROUND_PLANE_BACKGROUND",                                  /* 692 */
  "HELIX",                                                    /* 693 */
  "RAPIDRTRENDERENVIRONMENT",                                 /* 694 */
  "IDBUFFER",                                                 /* 695 */
  "IMAGE",                                                    /* 696 */
  "IMAGEDEF",                                                 /* 697 */
  "IMAGEDEF_REACTOR",                                         /* 698 */
  "IMAGE_BACKGROUND",                                         /* 699 */
  "IM_STATIC_MAN",                                            /* 700 */
  "INDEX",                                                    /* 701 */
  "LARGE_RADIAL_DIMENSION",                                   /* 702 */
  "LAYER_FILTER",                                             /* 703 */
  "LAYER_INDEX",                                              /* 704 */
  "LAYOUTPRINTCONFIG",                                        /* 705 */
  "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",                       /* 706 */
  "LIGHT",                                                    /* 707 */
  "LIGHTLIST",                                                /* 708 */
  "LINEARPARAMETERENTITY",                                    /* 709 */
  "LOFTEDSURFACE",                                            /* 710 */
  "LSCOMPOUNDCOMPONENT",                                      /* 711 */
  "LSDEFINITION",                                             /* 712 */
  "LSINTERNALCOMPONENT",                                      /* 713 */
  "LSPOINTCOMPONENT",                                         /* 714 */
  "LSSTROKEPATTERNCOMPONENT",                                 /* 715 */
  "LSSYMBOLCOMPONENT",                                        /* 716 */
  "MATERIAL",                                                 /* 717 */
  "MENTALRAYRENDERSETTINGS",                                  /* 718 */
  "MESH",                                                     /* 719 */
  "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",                      /* 720 */
  "MLEADERSTYLE",                                             /* 721 */
  "MOVEACTIONENTITY",                                         /* 722 */
  "ACDBMOTIONPATH",                                           /* 723 */
  "MPOLYGON",                                                 /* 724 */
  "ACDB_MTEXTATTRIBUTEOBJECTCONTEXTDATA_CLASS",               /* 725 */
  "ACDB_MTEXTOBJECTCONTEXTDATA_CLASS",                        /* 726 */
  "MULTILEADER",                                              /* 727 */
  "Coordination Model",                                       /* 728 */
  "ACDBNAVISWORKSMODELDEF",                                   /* 729 */
  "ACDBNOTETEMPLATEDATA",                                     /* 730 */
  "NPOCOLLECTION",                                            /* 731 */
  "NURBSURFACE",                                              /* 732 */
  "OBJECT_PTR",                                               /* 733 */
  "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",                       /* 734 */
  "PARTIAL_VIEWING_INDEX",                                    /* 735 */
  "PDFDEFINITION",                                            /* 736 */
  "PDFUNDERLAY",                                              /* 737 */
  "ACDBPERSSUBENTMANAGER",                                    /* 738 */
  "PLANESURFACE",                                             /* 739 */
  "PLOTSETTINGS",                                             /* 740 */
  "POINTCLOUD",                                               /* 741 */
  "ACDBPOINTCLOUDCOLORMAP",                                   /* 742 */
  "POINTCLOUDDEF",                                            /* 743 */
  "POINTCLOUDDEFEX",                                          /* 744 */
  "POINTCLOUDDEF_REACTOR",                                    /* 745 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 746 */
  "POINTCLOUDEX",                                             /* 747 */
  "POINTPARAMETERENTITY",                                     /* 748 */
  "ACDBPOINTPATH",                                            /* 749 */
  "POLARGRIPENTITY",                                          /* 750 */
  "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",                      /* 751 */
  "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",                        /* 752 */
  "RAPIDRTRENDERSETTINGS",                                    /* 753 */
  "RASTERVARIABLES",                                          /* 754 */
  "ACDBREDIRECTIONSSTREAM",                                   /* 755 */
  "ACDBREFERENCEDATA",                                        /* 756 */
  "RENDERENTRY",                                              /* 757 */
  "RENDERENVIRONMENT",                                        /* 758 */
  "RENDERGLOBAL",                                             /* 759 */
  "RENDERSETTINGS",                                           /* 760 */
  "REVOLVEDSURFACE",                                          /* 761 */
  "ROTATIONPARAMETERENTITY",                                  /* 762 */
  "ROTATEACTIONENTITY",                                       /* 763 */
  "RTEXT",                                                    /* 764 */
  "SCALE",                                                    /* 765 */
  "SCALEACTIONENTITY",                                        /* 766 */
  "SECTIONLINE",                                              /* 767 */
  "SECTIONOBJECT",                                            /* 768 */
  "ACDBSECTIONVIEWSTYLE",                                     /* 769 */
  "SECTION_MANAGER",                                          /* 770 */
  "SECTION_SETTINGS",                                         /* 771 */
  "SKYLIGHT_BACKGROUND",                                      /* 772 */
  "AcDbSmartCenterActionBody",                                /* 773 */
  "AcDbSmartCenterActionBodyBase",                            /* 774 */
  "SOLID_BACKGROUND",                                         /* 775 */
  "SORTENTSTABLE",                                            /* 776 */
  "SPATIAL_FILTER",                                           /* 777 */
  "SPATIAL_INDEX",                                            /* 778 */
  "STRETCHACTIONENTITY",                                      /* 779 */
  "SUN",                                                      /* 780 */
  "SUNSTUDY",                                                 /* 781 */
  "SURFACE",                                                  /* 782 */
  "SWEPTSURFACE",                                             /* 783 */
  "ACDBSYMODELSPACEVIEWSELSET",                               /* 784 */
  "ACDBSYNERGYBULLETIN",                                      /* 785 */
  "ACDBSYNERGYMAPPINGS",                                      /* 786 */
  "SYSTEM_VAR_BASE",                                          /* 787 */
  "ACAD_TABLE",                                               /* 788 */
  "TABLECONTENT",                                             /* 789 */
  "TABLEGEOMETRY",                                            /* 790 */
  "TABLESTYLE",                                               /* 791 */
  "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",                         /* 792 */
  "TVDEVICEPROPERTIES",                                       /* 793 */
  "ACDBVIEWREPCUTDEFINITION",                                 /* 794 */
  "ACDBVIEWREPDETAILDEFINITION",                              /* 795 */
  "ACDBVIEWREPFUSIONSOURCE",                                  /* 796 */
  "ACDBVIEWREPIMAGE",                                         /* 797 */
  "ACDBVIEWREPINVENTORSOURCE",                                /* 798 */
  "ACDBVIEWREPMODELPLANEDEF",                                 /* 799 */
  "ACDBVIEWREPMODELSPACESOURCE",                              /* 800 */
  "ACDBVIEWREPORIENTATION",                                   /* 801 */
  "ACDBVIEWREPORIENTATIONDEF",                                /* 802 */
  "ACDBVIEWREPPROJECTIONDEF",                                 /* 803 */
  "ACDBVIEWREPSECTIONDEFINITION",                             /* 804 */
  "ACDBVIEWREPSOURCE",                                        /* 805 */
  "ACDBVIEWREPSOURCEMGR",                                     /* 806 */
  "ACDBVIEWREPSTANDARD",                                      /* 807 */
  "VISIBILITYGRIPENTITY",                                     /* 808 */
  "VISIBILITYPARAMETERENTITY",                                /* 809 */
  "VISUALSTYLE",                                              /* 810 */
  "WIPEOUT",                                                  /* 811 */
  "WIPEOUTVARIABLES",                                         /* 812 */
  "EXACXREFPANELOBJECT",                                      /* 813 */
  "XYPARAMETERENTITY",                                        /* 814 */
  "BREAKDATA",                                                /* 815 */
  "BREAKPOINTREF",                                            /* 816 */
  "FLIPGRIPENTITY",                                           /* 817 */
  "LINEARGRIPENTITY",                                         /* 818 */
  "ROTATIONGRIPENTITY",                                       /* 819 */
  "XYGRIPENTITY",                                             /* 820 */
  "3DLINE",                                                   /* 821 */
  "REPEAT",                                                   /* 822 */
  "ENDREP",                                                   /* 823 */
  "JUMP",                                                     /* 824 */
  "POLYLINE_R11",                                             /* 825 */
  "VERTEX_R11",                                               /* 826 */
  "LOAD",                                                     /* 827 */
  "ABSHDRAWINGSETTINGS",                                      /* 828 */
  "ACAECUSTOBJ",                                              /* 829 */
  "ACAEEEMGROBJ",                                             /* 830 */
  "ACAMCOMP",                                                 /* 831 */
  "ACAMCOMPDEF",                                              /* 832 */
  "ACAMCOMPDEFMGR",                                           /* 833 */
  "ACAMCOMPENT",                                              /* 834 */
  "ACAMCOMPENTCLONE",                                         /* 835 */
  "ACAMCONTEXT",                                              /* 836 */
  "ACAMCONTEXTMODELER",                                       /* 837 */
  "ACMBOMSTANDARDANSI",                                       /* 838 */
  "ACMBOMSTANDARDBSI",                                        /* 839 */
  "ACMBOMSTANDARDCSN",                                        /* 840 */
  "ACMBOMSTANDARDDIN",                                        /* 841 */
  "ACMBOMSTANDARDGB",                                         /* 842 */
  "ACMBOMSTANDARDGOST",                                       /* 843 */
  "ACMBOMSTANDARDISO",                                        /* 844 */
  "ACMBOMSTANDARDJIS",                                        /* 845 */
  "ACAMGDIMSTD",                                              /* 846 */
  "ACAMGFILTERDAT",                                           /* 847 */
  "ACAMGFILTEREDHOLECHART",                                   /* 848 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 849 */
  "ACAMGHOLECHARTORIGIN",                                     /* 850 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 851 */
  "ACAMGHOLECHARTPOINT",                                      /* 852 */
  "ACAMGHOLECHARTSTDANSI",                                    /* 853 */
  "ACAMGHOLECHARTSTDBSI",                                     /* 854 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 855 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 856 */
  "ACAMGHOLECHARTSTDGB",                                      /* 857 */
  "ACAMGHOLECHARTSTDGOST",                                    /* 858 */
  "ACAMGHOLECHARTSTDISO",                                     /* 859 */
  "ACAMGHOLECHARTSTDJIS",                                     /* 860 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 861 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 862 */
  "ACAMGHOLECHARTSTDISO",                                     /* 863 */
  "ACAMGLAYSTD",                                              /* 864 */
  "ACAMGRCOMPDEF",                                            /* 865 */
  "ACAMGRCOMPDEFSET",                                         /* 866 */
  "ACAMGTITLESTD",                                            /* 867 */
  "ACAMMVDBACKUPOBJECT",                                      /* 868 */
  "ACAMPROJECT",                                              /* 869 */
  "ACAMSHAFTCOMPDEF",                                         /* 870 */
  "ACAMSTDPCOMPDEF",                                          /* 871 */
  "ACAMWBLOCKTEMPENTS",                                       /* 872 */
  "ACARRAYJIGENTITY",                                         /* 873 */
  "ACCMCONTEXT",                                              /* 874 */
  "ACDBCIRCARCRES",                                           /* 875 */
  "ACDBCYLINDERRES",                                          /* 876 */
  "ACDBDATTGTRES",                                            /* 877 */
  "ACDBDIMENSIONRES",                                         /* 878 */
  "ACDBELLIPSERES",                                           /* 879 */
  "ACDBENTITYCACHE",                                          /* 880 */
  "ACDBFCFRES",                                               /* 881 */
  "ACDBLINERES",                                              /* 882 */
  "ACDBNURBCURVERES",                                         /* 883 */
  "ACDBOPPOLYLINERES",                                        /* 884 */
  "ACDBPOINTRES",                                             /* 885 */
  "ACDBPOLYLINERES",                                          /* 886 */
  "ACDBRESOBJECT",                                            /* 887 */
  "ACDBSOLCIRCARCRES",                                        /* 888 */
  "ACDBSOLELLIPEDGERES",                                      /* 889 */
  "ACDBSOLLINEDGRES",                                         /* 890 */
  "ACDBSOLPLANERES",                                          /* 891 */
  "ACDBSOLSPLINEEDGERES",                                     /* 892 */
  "ACDBSTDPARTRES_ARC",                                       /* 893 */
  "ACDBSTDPARTRES_LINE",                                      /* 894 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 895 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 896 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 897 */
  "ACGREFACADMASTER",                                         /* 898 */
  "ACGREFMASTER",                                             /* 899 */
  "ACIDVIEWARC",                                              /* 900 */
  "ACIDVIEWCIRCLE",                                           /* 901 */
  "ACIDVIEWELLIPSE",                                          /* 902 */
  "ACIDVIEWLINE",                                             /* 903 */
  "ACIDVIEWSPLINE",                                           /* 904 */
  "ACIMDBLSTATICVAR",                                         /* 905 */
  "ACIMINTSTATICVAR",                                         /* 906 */
  "ACIMINTSYSVAR",                                            /* 907 */
  "ACIMREALSYSVAR",                                           /* 908 */
  "ACIMSTATICVAR",                                            /* 909 */
  "ACIMSTRSTATICVAR",                                         /* 910 */
  "ACIMSTRSYSVAR",                                            /* 911 */
  "ACIMSYSVARMAN",                                            /* 912 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 913 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 914 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 915 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 916 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 917 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 918 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 919 */
  "ACMAPLEGENDDBOBJECT",                                      /* 920 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 921 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 922 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 923 */
  "ACMBALLOON",                                               /* 924 */
  "ACMBOM",                                                   /* 925 */
  "ACMBOMROW",                                                /* 926 */
  "ACMBOMROWSTRUCT",                                          /* 927 */
  "ACMBOMSTANDARDANSI",                                       /* 928 */
  "ACMBOMSTANDARDCSN",                                        /* 929 */
  "ACMBOMSTANDARDDIN",                                        /* 930 */
  "ACMBOMSTANDARDISO",                                        /* 931 */
  "ACMCENTERLINESTANDARDANSI",                                /* 932 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 933 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 934 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 935 */
  "ACMCENTERLINESTANDARDGB",                                  /* 936 */
  "ACMCENTERLINESTANDARDISO",                                 /* 937 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 938 */
  "ACMDATADICTIONARY",                                        /* 939 */
  "ACMDATAENTRY",                                             /* 940 */
  "ACMDATAENTRYBLOCK",                                        /* 941 */
  "ACMDATAENTRYPART",                                         /* 942 */
  "ACMDATUMID",                                               /* 943 */
  "ACMDATUMSTANDARDANSI",                                     /* 944 */
  "ACMDATUMSTANDARDBSI",                                      /* 945 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 946 */
  "ACMDATUMSTANDARDCSN",                                      /* 947 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 948 */
  "ACMDATUMSTANDARDDIN",                                      /* 949 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 950 */
  "ACMDATUMSTANDARDGB",                                       /* 951 */
  "ACMDATUMSTANDARDGOST",                                     /* 952 */
  "ACMDATUMSTANDARDISO",                                      /* 953 */
  "ACMDATUMSTANDARDISO2012",                                  /* 954 */
  "ACMDATUMSTANDARDJIS",                                      /* 955 */
  "ACMDATUMTARGET",                                           /* 956 */
  "ACMDETAILSTANDARDANSI",                                    /* 957 */
  "ACMDETAILSTANDARDBSI",                                     /* 958 */
  "ACMDETAILSTANDARDCSN",                                     /* 959 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 960 */
  "ACMDETAILSTANDARDDIN",                                     /* 961 */
  "ACMDETAILSTANDARDGB",                                      /* 962 */
  "ACMDETAILSTANDARDGOST",                                    /* 963 */
  "ACMDETAILSTANDARDISO",                                     /* 964 */
  "ACMDETAILSTANDARDJIS",                                     /* 965 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 966 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 967 */
  "ACMEDGRAPH",                                               /* 968 */
  "ACMEDGRNODE",                                              /* 969 */
  "ACMEDRAWINGMAN",                                           /* 970 */
  "ACMEVIEW",                                                 /* 971 */
  "ACME_DATABASE",                                            /* 972 */
  "ACME_DOCUMENT",                                            /* 973 */
  "ACMFCFRAME",                                               /* 974 */
  "ACMFCFSTANDARDANSI",                                       /* 975 */
  "ACMFCFSTANDARDANSI82",                                     /* 976 */
  "ACMFCFSTANDARDBSI",                                        /* 977 */
  "ACMFCFSTANDARDBSI2013",                                    /* 978 */
  "ACMFCFSTANDARDCSN",                                        /* 979 */
  "ACMFCFSTANDARDCSN2013",                                    /* 980 */
  "ACMFCFSTANDARDDIN",                                        /* 981 */
  "ACMFCFSTANDARDDIN2008",                                    /* 982 */
  "ACMFCFSTANDARDGB",                                         /* 983 */
  "ACMFCFSTANDARDGB2008",                                     /* 984 */
  "ACMFCFSTANDARDGOST",                                       /* 985 */
  "ACMFCFSTANDARDISO",                                        /* 986 */
  "ACMFCFSTANDARDISO2004",                                    /* 987 */
  "ACMFCFSTANDARDISO2012",                                    /* 988 */
  "ACMFCFSTANDARDJIS",                                        /* 989 */
  "ACMFCFSTANDARDJIS98",                                      /* 990 */
  "ACMFEATID",                                                /* 991 */
  "ACMIDSTANDARDANSI",                                        /* 992 */
  "ACMIDSTANDARDANSI82",                                      /* 993 */
  "ACMIDSTANDARDBSI",                                         /* 994 */
  "ACMIDSTANDARDBSI2013",                                     /* 995 */
  "ACMIDSTANDARDCSN",                                         /* 996 */
  "ACMIDSTANDARDCSN2013",                                     /* 997 */
  "ACMIDSTANDARDDIN",                                         /* 998 */
  "ACMIDSTANDARDDIN2008",                                     /* 999 */
  "ACMIDSTANDARDDIN2012",                                     /* 1000 */
  "ACMIDSTANDARDGB",                                          /* 1001 */
  "ACMIDSTANDARDGB2008",                                      /* 1002 */
  "ACMIDSTANDARDGOST",                                        /* 1003 */
  "ACMIDSTANDARDISO",                                         /* 1004 */
  "ACMIDSTANDARDISO2004",                                     /* 1005 */
  "ACMIDSTANDARDISO2012",                                     /* 1006 */
  "ACMIDSTANDARDJIS",                                         /* 1007 */
  "ACMIDSTANDARDJIS",                                         /* 1008 */
  "ACMJOINT",                                                 /* 1009 */
  "ACMJOINTSTANDARDGOST",                                     /* 1010 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 1011 */
  "ACMNOTESTANDARDANSI",                                      /* 1012 */
  "ACMNOTESTANDARDBSI",                                       /* 1013 */
  "ACMNOTESTANDARDCSN",                                       /* 1014 */
  "ACMNOTESTANDARDDIN",                                       /* 1015 */
  "ACMNOTESTANDARDGB",                                        /* 1016 */
  "ACMNOTESTANDARDGOST",                                      /* 1017 */
  "ACMNOTESTANDARDISO",                                       /* 1018 */
  "ACMNOTESTANDARDJIS",                                       /* 1019 */
  "ACMPARAMPROPMGR",                                          /* 1020 */
  "ACMPARTLIST",                                              /* 1021 */
  "ACMPARTREF",                                               /* 1022 */
  "ACMPICKOBJ",                                               /* 1023 */
  "ACMPPTEMPLATEMGR",                                         /* 1024 */
  "ACMPPVIEWDATAFILER",                                       /* 1025 */
  "ACMSECTIONSTANDARDANSI",                                   /* 1026 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 1027 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 1028 */
  "ACMSECTIONSTANDARDDIN",                                    /* 1029 */
  "ACMSECTIONSTANDARDISO",                                    /* 1030 */
  "ACMSECTIONSTANDARDISO2001",                                /* 1031 */
  "ACMSECTIONSTANDARDANSI",                                   /* 1032 */
  "ACMSECTIONSTANDARDBSI",                                    /* 1033 */
  "ACMSECTIONSTANDARDBSI2001",                                /* 1034 */
  "ACMSECTIONSTANDARDCSN",                                    /* 1035 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 1036 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 1037 */
  "ACMSECTIONSTANDARDDIN",                                    /* 1038 */
  "ACMSECTIONSTANDARDGB",                                     /* 1039 */
  "ACMSECTIONSTANDARDGB1998",                                 /* 1040 */
  "ACMSECTIONSTANDARDGOST",                                   /* 1041 */
  "ACMSECTIONSTANDARDISO",                                    /* 1042 */
  "ACMSECTIONSTANDARDISO2001",                                /* 1043 */
  "ACMSECTIONSTANDARDJIS",                                    /* 1044 */
  "ACMSTANDARDANSI",                                          /* 1045 */
  "ACMSTANDARDBSI",                                           /* 1046 */
  "ACMSTANDARDCSN",                                           /* 1047 */
  "ACMSTANDARDDIN",                                           /* 1048 */
  "ACMSTANDARDGB",                                            /* 1049 */
  "ACMSTANDARDGOST",                                          /* 1050 */
  "ACMSTANDARDISO",                                           /* 1051 */
  "ACMSTANDARDJIS",                                           /* 1052 */
  "ACMSURFSTANDARDANSI",                                      /* 1053 */
  "ACMSURFSTANDARDCSN",                                       /* 1054 */
  "ACMSURFSTANDARDDIN",                                       /* 1055 */
  "ACMSURFSTANDARDGB2006",                                    /* 1056 */
  "ACMSURFSTANDARDISO",                                       /* 1057 */
  "ACMSURFSTANDARDISO2002",                                   /* 1058 */
  "ACMSURFSYM",                                               /* 1059 */
  "ACMSURFSTANDARDANSI",                                      /* 1060 */
  "ACMSURFSTANDARDBSI",                                       /* 1061 */
  "ACMSURFSTANDARDBSI2002",                                   /* 1062 */
  "ACMSURFSTANDARDCSN",                                       /* 1063 */
  "ACMSURFSTANDARDDIN",                                       /* 1064 */
  "ACMSURFSTANDARDDIN2002",                                   /* 1065 */
  "ACMSURFSTANDARDGB",                                        /* 1066 */
  "ACMSURFSTANDARDGOST",                                      /* 1067 */
  "ACMSURFSTANDARDGOST2002",                                  /* 1068 */
  "ACMSURFSTANDARDISO",                                       /* 1069 */
  "ACMSURFSTANDARDISO2002",                                   /* 1070 */
  "ACMSURFSTANDARDJIS",                                       /* 1071 */
  "ACMSURFSTANDARDJIS2003",                                   /* 1072 */
  "ACMTAPERSTANDARDANSI",                                     /* 1073 */
  "ACMTAPERSTANDARDBSI",                                      /* 1074 */
  "ACMTAPERSTANDARDCSN",                                      /* 1075 */
  "ACMTAPERSTANDARDDIN",                                      /* 1076 */
  "ACMTAPERSTANDARDGB",                                       /* 1077 */
  "ACMTAPERSTANDARDGOST",                                     /* 1078 */
  "ACMTAPERSTANDARDISO",                                      /* 1079 */
  "ACMTAPERSTANDARDJIS",                                      /* 1080 */
  "ACMTAPERSYM",                                              /* 1081 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1082 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1083 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1084 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1085 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1086 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1087 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1088 */
  "ACMWELDSTANDARDANSI",                                      /* 1089 */
  "ACMWELDSTANDARDBSI",                                       /* 1090 */
  "ACMWELDSTANDARDCSN",                                       /* 1091 */
  "ACMWELDSTANDARDDIN",                                       /* 1092 */
  "ACMWELDSTANDARDGB",                                        /* 1093 */
  "ACMWELDSTANDARDGOST",                                      /* 1094 */
  "ACMWELDSTANDARDISO",                                       /* 1095 */
  "ACMWELDSTANDARDJIS",                                       /* 1096 */
  "ACMWELDSTANDARDANSI",                                      /* 1097 */
  "ACMWELDSTANDARDCSN",                                       /* 1098 */
  "ACMWELDSTANDARDDIN",                                       /* 1099 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1100 */
  "ACMWELDSTANDARDISO",                                       /* 1101 */
  "ACMWELDSTANDARDISO2013",                                   /* 1102 */
  "ACMWELDSTANDARDISO2019",                                   /* 1103 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1104 */
  "ACMWELDSYM",                                               /* 1105 */
  "ACRFATTGENMGR",                                            /* 1106 */
  "ACRFINSADJ",                                               /* 1107 */
  "ACRFINSADJUSTERMGR",                                       /* 1108 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1109 */
  "ACRFOBJATTMGR",                                            /* 1110 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1111 */
  "AC_AM_2D_XREF_MGR",                                        /* 1112 */
  "AC_AM_BASIC_VIEW",                                         /* 1113 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1114 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1115 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1116 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1117 */
  "AC_AM_DETAIL_VIEW",                                        /* 1118 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1119 */
  "AC_AM_DIRTY_NODES",                                        /* 1120 */
  "AC_AM_HIDE_SITUATION",                                     /* 1121 */
  "AC_AM_MAPPER_CACHE",                                       /* 1122 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1123 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1124 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1125 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1126 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1127 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1128 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1129 */
  "ADAPPL",                                                   /* 1130 */
  "AECCU_COL_BLOCK",                                          /* 1131 */
  "AECCU_COL_CONNECTOR",                                      /* 1132 */
  "AECCU_COL_CON_COINCIDENT",                                 /* 1133 */
  "AECCU_COL_CON_CONCENTRIC",                                 /* 1134 */
  "AECCU_COL_CON_EQUAL_DISTANCE",                             /* 1135 */
  "AECCU_COL_CON_EQUAL_RADIUS",                               /* 1136 */
  "AECCU_COL_CON_MIDPOINT",                                   /* 1137 */
  "AECCU_COL_CON_NORMAL",                                     /* 1138 */
  "AECCU_COL_CON_PARALLEL",                                   /* 1139 */
  "AECCU_COL_CON_PERPENDICULAR",                              /* 1140 */
  "AECCU_COL_CON_SYMMETRIC",                                  /* 1141 */
  "AECCU_COL_CON_TANGENT",                                    /* 1142 */
  "AECCU_COL_DIM_ANGLE",                                      /* 1143 */
  "AECCU_COL_DIM_DIAMETER",                                   /* 1144 */
  "AECCU_COL_DIM_DISTANCE",                                   /* 1145 */
  "AECCU_COL_DIM_LENGTH",                                     /* 1146 */
  "AECCU_COL_DIM_MAJOR_RADIUS",                               /* 1147 */
  "AECCU_COL_DIM_MINOR_RADIUS",                               /* 1148 */
  "AECCU_COL_DIM_RADIUS",                                     /* 1149 */
  "AECCU_COL_GEOMETRY_CIRCARC2D",                             /* 1150 */
  "AECCU_COL_GEOMETRY_ELLIPARC2D",                            /* 1151 */
  "AECCU_COL_GEOMETRY_LINE2D",                                /* 1152 */
  "AECCU_COL_GEOMETRY_POINT2D",                               /* 1153 */
  "AECCU_COL_LAYOUTDATA",                                     /* 1154 */
  "AECCU_COL_MODIFIER_ADD",                                   /* 1155 */
  "AECCU_COL_MODIFIER_CUTPLANE",                              /* 1156 */
  "AECCU_COL_MODIFIER_EXTRUSION",                             /* 1157 */
  "AECCU_COL_MODIFIER_GROUP",                                 /* 1158 */
  "AECCU_COL_MODIFIER_PATH",                                  /* 1159 */
  "AECCU_COL_MODIFIER_SUBTRACT",                              /* 1160 */
  "AECCU_COL_MODIFIER_TRANSITION",                            /* 1161 */
  "AECCU_COL_PROFILE",                                        /* 1162 */
  "AECCU_COL_PROFILE_REL",                                    /* 1163 */
  "AECCU_COL_WORKPLANE",                                      /* 1164 */
  "AECCU_COL_WORKPLANE_REF",                                  /* 1165 */
  "AECC_ALIGNMENT",                                           /* 1166 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1167 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1168 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",                   /* 1169 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1170 */
  "AECC_ALIGNMENT_GEOMPOINT_LABEL_GROUP",                     /* 1171 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1172 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1173 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1174 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1175 */
  "AECC_ALIGNMENT_MINOR_STATION_LABEL_GROUP",                 /* 1176 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1177 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1178 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1179 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1180 */
  "AECC_ALIGNMENT_STAEQU_LABEL_GROUP",                        /* 1181 */
  "AECC_ALIGNMENT_STATION_LABEL_GROUP",                       /* 1182 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1183 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1184 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1185 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1186 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1187 */
  "AECC_ANNOTATION",                                          /* 1188 */
  "AECC_APPURTENANCE",                                        /* 1189 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1190 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1191 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1192 */
  "AECC_ASSEMBLY",                                            /* 1193 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1194 */
  "AECC_ASSOC_ACTION",                                        /* 1195 */
  "AECC_ASSOC_DEPENDENCY",                                    /* 1196 */
  "AECC_ASSOC_DEPENDENCY_BODY",                               /* 1197 */
  "AECC_ASSOC_INTERSECTION_ACTION_BODY",                      /* 1198 */
  "AECC_ASSOC_PVILOCKING_ALIGNALIGNINTER_ACTION_BODY",        /* 1199 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1200 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1201 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1202 */
  "AECC_BAND_STYLE",                                          /* 1203 */
  "AECC_BAND_STYLE_SET",                                      /* 1204 */
  "AECC_BUILDINGELEMENTCOL",                                  /* 1205 */
  "AECC_BUILDINGSITE",                                        /* 1206 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1207 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1208 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1209 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1210 */
  "AECC_CATCHMENT",                                           /* 1211 */
  "AECC_CATCHMENTAREA_LABEL",                                 /* 1212 */
  "AECC_CATCHMENT_STYLE",                                     /* 1213 */
  "AECC_CIVILBASESTATE",                                      /* 1214 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1215 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1216 */
  "AECC_CLASS_NODE",                                          /* 1217 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1218 */
  "AECC_COGO_POINT",                                          /* 1219 */
  "AECC_CONTOUR",                                             /* 1220 */
  "AECC_CONTOURVIEW",                                         /* 1221 */
  "AECC_CONTOUR_STYLE",                                       /* 1222 */
  "AECC_CORRIDOR",                                            /* 1223 */
  "AECC_CORRIDOR_STYLE",                                      /* 1224 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1225 */
  "AECC_PIPE_CROSSING_PROFILE_LABEL",                         /* 1226 */
  "AECC_CSVGRID",                                             /* 1227 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1228 */
  "AECC_CURVE_TABLE",                                         /* 1229 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1230 */
  "AECC_DB_CFDBDATA",                                         /* 1231 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1232 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1233 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1234 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1235 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1236 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1237 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1238 */
  "AECC_DICT_RECORD",                                         /* 1239 */
  "AECC_DISP_REP",                                            /* 1240 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1241 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1242 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1243 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1244 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1245 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1246 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1247 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1248 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1249 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL_GROUP",                   /* 1250 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1251 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1252 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1253 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1254 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1255 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1256 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1257 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1258 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1259 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1260 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1261 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1262 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1263 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1264 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1265 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1266 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1267 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1268 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1269 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1270 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1271 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1272 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1273 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1274 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1275 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1276 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1277 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1278 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1279 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1280 */
  "AECC_DISP_REP_FACE",                                       /* 1281 */
  "AECC_DISP_REP_FEATURE",                                    /* 1282 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1283 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1284 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1285 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1286 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1287 */
  "AECC_DISP_REP_FITTING",                                    /* 1288 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1289 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1290 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1291 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1292 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1293 */
  "AECC_DISP_REP_GRADING",                                    /* 1294 */
  "AECC_DISP_REP_GRAPH",                                      /* 1295 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1296 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1297 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1298 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1299 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1300 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1301 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1302 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1303 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1304 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1305 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1306 */
  "AECC_DISP_REP_LABELING",                                   /* 1307 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1308 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1309 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1310 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1311 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1312 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1313 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1314 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1315 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1316 */
  "AECC_DISP_REP_NETWORK",                                    /* 1317 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1318 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1319 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1320 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1321 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1322 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1323 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1324 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1325 */
  "AECC_DISP_REP_PIPE",                                       /* 1326 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1327 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1328 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1329 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1330 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1331 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1332 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1333 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1334 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1335 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1336 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1337 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1338 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1339 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1340 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1341 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1342 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1343 */
  "AECC_DISP_REP_PROFILE",                                    /* 1344 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1345 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1346 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1347 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1348 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1349 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1350 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1351 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1352 */
  "AECC_DISP_REP_REHAB_NOTE_LABEL",                           /* 1353 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1354 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1355 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1356 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1357 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1358 */
  "AECC_DISP_REP_SECTION",                                    /* 1359 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1360 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1361 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1362 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1363 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1364 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1365 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1366 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1367 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1368 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1369 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1370 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1371 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1372 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1373 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1374 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1375 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1376 */
  "AECC_DISP_REP_SHEET",                                      /* 1377 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1378 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1379 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1380 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1381 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1382 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1383 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1384 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1385 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1386 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1387 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1388 */
  "AECC_DISP_REP_SURFACE",                                    /* 1389 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1390 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1391 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1392 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1393 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1394 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1395 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1396 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1397 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1398 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1399 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1400 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1401 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1402 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1403 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1404 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1405 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1406 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1407 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1408 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1409 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1410 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1411 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1412 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1413 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1414 */
  "AECC_ENTITY",                                              /* 1415 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1416 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1417 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1418 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1419 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1420 */
  "AECC_FCCL_INFOS",                                          /* 1421 */
  "AECC_FEATURE",                                             /* 1422 */
  "AECC_FEATURELINE_STYLE",                                   /* 1423 */
  "AECC_FEATURE_LABEL",                                       /* 1424 */
  "AECC_FEATURE_LINE",                                        /* 1425 */
  "AECC_FEATURE_STYLE",                                       /* 1426 */
  "AECC_FITTING",                                             /* 1427 */
  "AECC_FITTING_LABEL",                                       /* 1428 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1429 */
  "AECC_FITTING_STYLE",                                       /* 1430 */
  "AECC_FLOWPATH_LABEL",                                      /* 1431 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1432 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1433 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1434 */
  "AECC_GEO",                                                 /* 1435 */
  "AECC_GEO_AEC",                                             /* 1436 */
  "AECC_GRADEVIEW",                                           /* 1437 */
  "AECC_GRADING",                                             /* 1438 */
  "AECC_GRADING_CRITERIA",                                    /* 1439 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1440 */
  "AECC_GRADING_GROUP",                                       /* 1441 */
  "AECC_GRADING_STYLE",                                       /* 1442 */
  "AECC_GRAPH",                                               /* 1443 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1444 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1445 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1446 */
  "AECC_GRAPH_STYLE",                                         /* 1447 */
  "AECC_GRID_SURFACE",                                        /* 1448 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1449 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1450 */
  "AECC_INTERFERENCE",                                        /* 1451 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1452 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1453 */
  "AECC_INTERNAL_POINTS_API",                                 /* 1454 */
  "AECC_INTERSECTION",                                        /* 1455 */
  "AECC_INTERSECTION_BASE",                                   /* 1456 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1457 */
  "AECC_INTERSECTION_STYLE",                                  /* 1458 */
  "AECC_LABEL",                                               /* 1459 */
  "AECC_LABELING",                                            /* 1460 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1461 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1462 */
  "AECC_LABEL_NODE",                                          /* 1463 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1464 */
  "AECC_LABEL_STYLE",                                         /* 1465 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1466 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1467 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1468 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1469 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1470 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1471 */
  "AECC_LEGEND_TABLE",                                        /* 1472 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1473 */
  "AECC_LINE_TABLE",                                          /* 1474 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1475 */
  "AECC_MAPCHECK",                                            /* 1476 */
  "AECC_MARKER_STYLE",                                        /* 1477 */
  "AECC_MASSHAULLINE",                                        /* 1478 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1479 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1480 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1481 */
  "AECC_MATCHLINE",                                           /* 1482 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1483 */
  "AECC_MATCHLINE_STYLE",                                     /* 1484 */
  "AECC_MATERIAL_STYLE",                                      /* 1485 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1486 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1487 */
  "AECC_NETWORK",                                             /* 1488 */
  "AECC_NETWORK_BASE",                                        /* 1489 */
  "AECC_NETWORK_PART",                                        /* 1490 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1491 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1492 */
  "AECC_NETWORK_PART_DEF",                                    /* 1493 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1494 */
  "AECC_NETWORK_PART_LIST",                                   /* 1495 */
  "AECC_NETWORK_PART_RULES",                                  /* 1496 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1497 */
  "AECC_NETWORK_RULE",                                        /* 1498 */
  "AECC_NETWORK_TRUESECTION",                                 /* 1499 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1500 */
  "AECC_OBJECT",                                              /* 1501 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1502 */
  "AECC_PARCEL",                                              /* 1503 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1504 */
  "AECC_PARCEL_NODE",                                         /* 1505 */
  "AECC_PARCEL_SEGMENT",                                      /* 1506 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1507 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1508 */
  "AECC_PARCEL_STYLE",                                        /* 1509 */
  "AECC_PARCEL_TABLE",                                        /* 1510 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1511 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1512 */
  "AECC_PART_SECTION_LABEL",                                  /* 1513 */
  "AECC_PART_SIZE_FILTER",                                    /* 1514 */
  "AECC_PIPE",                                                /* 1515 */
  "AECC_PIPENETWORKBAND_LABELGROUP",                          /* 1516 */
  "AECC_PIPE_LABEL",                                          /* 1517 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1518 */
  "AECC_PIPE_RULES",                                          /* 1519 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1520 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1521 */
  "AECC_PIPE_STYLE",                                          /* 1522 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1523 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1524 */
  "AECC_PLANPROD",                                            /* 1525 */
  "AECC_POINT",                                               /* 1526 */
  "AECC_POINTCLOUD_DATA",                                     /* 1527 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1528 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1529 */
  "AECC_POINTVIEW",                                           /* 1530 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1531 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1532 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1533 */
  "AECC_POINT_GROUP",                                         /* 1534 */
  "AECC_POINT_GROUP_NODE",                                    /* 1535 */
  "AECC_POINT_NODE",                                          /* 1536 */
  "AECC_POINT_PG",                                            /* 1537 */
  "AECC_POINT_STYLE",                                         /* 1538 */
  "AECC_POINT_TABLE",                                         /* 1539 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1540 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1541 */
  "AECC_PRESSUREPIPE",                                        /* 1542 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1543 */
  "AECC_PRESSURE_PIPE_LABEL",                                 /* 1544 */
  "AECC_PRESSURE_PART",                                       /* 1545 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1546 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1547 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1548 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1549 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1550 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1551 */
  "AECC_PROFILE",                                             /* 1552 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1553 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1554 */
  "AECC_PROFILE_PROJECTION_LABEL",                            /* 1555 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1556 */
  "AECC_PROFILE_CROSSING",                                    /* 1557 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1558 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1559 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1560 */
  "AECC_PROFILE_PROJECTION",                                  /* 1561 */
  "AECC_PROFILE_STYLE",                                       /* 1562 */
  "AECC_PROFILE_VIEW",                                        /* 1563 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1564 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1565 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1566 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1567 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1568 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1569 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1570 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1571 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1572 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1573 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1574 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1575 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1576 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1577 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1578 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1579 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1580 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1581 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1582 */
  "AECC_QUERY_STATEMENT",                                     /* 1583 */
  "AECC_REFERENCED_ITEM_HOST",                                /* 1584 */
  "AECC_REFERENCED_STYLE_CACHE",                              /* 1585 */
  "AECC_REFERENCED_STYLE_INFO_HOST",                          /* 1586 */
  "AECC_REFERENCED_STYLE_INFO_INDEX",                         /* 1587 */
  "AECC_REFERENCED_TEMPLATE_HOST",                            /* 1588 */
  "AECC_REFERENCED_TEMPLATE_RECORD_LIST",                     /* 1589 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1590 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1591 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1592 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1593 */
  "AECC_ROADWAYSTATE",                                        /* 1594 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1595 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1596 */
  "AECC_RUNTIMESTATE",                                        /* 1597 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1598 */
  "AECC_SAMPLE_LINE",                                         /* 1599 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1600 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1601 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1602 */
  "AECC_SECTION",                                             /* 1603 */
  "AECC_SECTIONALDTABAND_LABELGROUP",                         /* 1604 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1605 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1606 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1607 */
  "AECC_SECTION_CORRIDOR",                                    /* 1608 */
  "AECC_SECTION_CORRIDOR_POINT_LABEL_GROUP",                  /* 1609 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1610 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1611 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1612 */
  "AECC_SECTION_LABEL_SET",                                   /* 1613 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1614 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1615 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1616 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1617 */
  "AECC_SECTION_PROJECTION",                                  /* 1618 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1619 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1620 */
  "AECC_SECTION_STYLE",                                       /* 1621 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1622 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1623 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1624 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1625 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1626 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1627 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1628 */
  "AECC_SETTINGS_NODE",                                       /* 1629 */
  "AECC_SHEET",                                               /* 1630 */
  "AECC_SHEET_STYLE",                                         /* 1631 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1632 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1633 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1634 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1635 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1636 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1637 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1638 */
  "AECC_STRUCTURE",                                           /* 1639 */
  "AECC_STRUCTURE_LABEL",                                     /* 1640 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1641 */
  "AECC_STRUCTURE_RULES",                                     /* 1642 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1643 */
  "AECC_STR_CATCHMENT_AREA_GROUP",                            /* 1644 */
  "AECC_STR_CATCHMENT_AREA_GROUPS",                           /* 1645 */
  "AECC_STUCTURE_STYLE",                                      /* 1646 */
  "AECC_STYLE",                                               /* 1647 */
  "AECC_SUBASSEMBLY",                                         /* 1648 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1649 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1650 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1651 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1652 */
  "AECC_SURFACE",                                             /* 1653 */
  "AECC_SURFACE_CONTOUR_LABEL_GROUP",                         /* 1654 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1655 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1656 */
  "AECC_SURFACE_STYLE",                                       /* 1657 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1658 */
  "AECC_SVFIGURE",                                            /* 1659 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1660 */
  "AECC_SVFIGURE_STYLE",                                      /* 1661 */
  "AECC_SVNETWORK",                                           /* 1662 */
  "AECC_SVNETWORK_STYLE",                                     /* 1663 */
  "AECC_TABLE",                                               /* 1664 */
  "AECC_TABLE_STYLE",                                         /* 1665 */
  "AECC_TAG_MANAGER",                                         /* 1666 */
  "AECC_TIN_SURFACE",                                         /* 1667 */
  "AECC_TREE_NODE",                                           /* 1668 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1669 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1670 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1671 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1672 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1673 */
  "AECC_VALIGNMENT_HAGEOMPOINT_LABEL_GROUP",                  /* 1674 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1675 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1676 */
  "AECC_VALIGNMENT_MINOR_STATION_LABEL_GROUP",                /* 1677 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1678 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1679 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1680 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1681 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1682 */
  "AECC_VIEWFRAME",                                           /* 1683 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1684 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1685 */
  "AECC_VIEWPORT_NODE",                                       /* 1686 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1687 */
  "AECC_XTREE_NODE",                                          /* 1688 */
  "AECIDBCOLOR",                                              /* 1689 */
  "AECIDBCOLORMAP",                                           /* 1690 */
  "AECIDBEMBEDDEDIMAGEDATA",                                  /* 1691 */
  "AECIDBEMBEDDEDRASTERIMAGE",                                /* 1692 */
  "AECIDBEMBEDDEDRASTERIMAGEDEF",                             /* 1693 */
  "AECIDBRASTERIMAGEDEF",                                     /* 1694 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1695 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1696 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1697 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1698 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1699 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1700 */
  "AECS_DISP_REP_MEMBER",                                     /* 1701 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1702 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1703 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1704 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1705 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1706 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1707 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1708 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1709 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1710 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1711 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1712 */
  "AECS_MEMBER",                                              /* 1713 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1714 */
  "AECS_MEMBER_STYLE",                                        /* 1715 */
  "AEC_2DSECTION_STYLE",                                      /* 1716 */
  "AEC_2D_SECTION",                                           /* 1717 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1718 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1719 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1720 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1721 */
  "AEC_AECDBAREASTYLE",                                       /* 1722 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1723 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1724 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1725 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1726 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1727 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1728 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1729 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1730 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1731 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1732 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1733 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1734 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1735 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1736 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1737 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1738 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1739 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1740 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1741 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1742 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1743 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1744 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1745 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1746 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1747 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1748 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1749 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1750 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1751 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1752 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1753 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1754 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1755 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1756 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1757 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1758 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1759 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1760 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1761 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1762 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1763 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1764 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1765 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1766 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1767 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1768 */
  "AEC_AECDBZONEDEF",                                         /* 1769 */
  "AEC_AECDBZONESTYLE",                                       /* 1770 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1771 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1772 */
  "AEC_ANCHOR",                                               /* 1773 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1774 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1775 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1776 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1777 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1778 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1779 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1780 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1781 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1782 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1783 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1784 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1785 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1786 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1787 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1788 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1789 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1790 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1791 */
  "AEC_ANCHOR_RAILING",                                       /* 1792 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1793 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1794 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1795 */
  "AEC_ANCHOR_TO_REF",                                        /* 1796 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1797 */
  "AEC_AREA",                                                 /* 1798 */
  "AEC_AREAGROUP",                                            /* 1799 */
  "AEC_BDG_ELEVLINE",                                         /* 1800 */
  "AEC_BDG_SECTION",                                          /* 1801 */
  "AEC_BDG_SECTIONLINE",                                      /* 1802 */
  "AEC_BLOCK_REF",                                            /* 1803 */
  "AEC_BLOCK_REF_PATH",                                       /* 1804 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1805 */
  "AEC_CAMERA",                                               /* 1806 */
  "AEC_CEILING_GRID",                                         /* 1807 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1808 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1809 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1810 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1811 */
  "AEC_CLIP_VOLUME",                                          /* 1812 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1813 */
  "AEC_COLUMN_GRID",                                          /* 1814 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1815 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1816 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1817 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1818 */
  "AEC_CVSECTIONVIEW",                                        /* 1819 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1820 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1821 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1822 */
  "AEC_DC_CONTENT",                                           /* 1823 */
  "AEC_DICT_RECORD",                                          /* 1824 */
  "AEC_DIMENSION_GROUP",                                      /* 1825 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1826 */
  "AEC_DIM_STYLE",                                            /* 1827 */
  "AEC_DISPLAYTHEME",                                         /* 1828 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1829 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1830 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1831 */
  "AEC_DISP_PROPS",                                           /* 1832 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1833 */
  "AEC_DISP_PROPS_AREA",                                      /* 1834 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1835 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1836 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1837 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1838 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1839 */
  "AEC_DISP_PROPS_DIM",                                       /* 1840 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1841 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1842 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1843 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1844 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1845 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1846 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1847 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1848 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1849 */
  "AEC_DISP_PROPS_ENT",                                       /* 1850 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1851 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1852 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1853 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1854 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1855 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1856 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1857 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1858 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1859 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1860 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1861 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1862 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1863 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1864 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1865 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1866 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1867 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1868 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1869 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1870 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1871 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1872 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1873 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1874 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1875 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1876 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1877 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1878 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1879 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1880 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1881 */
  "AEC_DISP_PROPS_WALL",                                      /* 1882 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1883 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1884 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1885 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1886 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1887 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1888 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1889 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1890 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1891 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1892 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1893 */
  "AEC_DISP_REP",                                             /* 1894 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1895 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1896 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1897 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1898 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1899 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1900 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1901 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1902 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1903 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1904 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1905 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1906 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1907 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1908 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1909 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1910 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1911 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1912 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1913 */
  "AEC_DISP_REP_AREA",                                        /* 1914 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1915 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1916 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1917 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1918 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1919 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1920 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1921 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1922 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1923 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1924 */
  "AEC_DISP_REP_CAMERA",                                      /* 1925 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1926 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1927 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1928 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1929 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1930 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1931 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1932 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1933 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1934 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1935 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1936 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1937 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1938 */
  "AEC_DISP_REP_COL_CONEQUALRADIUS",                          /* 1939 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1940 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1941 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1942 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1943 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1944 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1945 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1946 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1947 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1948 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1949 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1950 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1951 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1952 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1953 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1954 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1955 */
  "AEC_DISP_REP_COL_MODIFIER",                                /* 1956 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1957 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1958 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1959 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1960 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1961 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1962 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1963 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1964 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1965 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1966 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1967 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1968 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1969 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1970 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1971 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1972 */
  "AEC_DISP_REP_CONFIG",                                      /* 1973 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1974 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1975 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1976 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1977 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1978 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1979 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1980 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1981 */
  "AEC_DISP_REP_DOOR",                                        /* 1982 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1983 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1984 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1985 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1986 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1987 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1988 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1989 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1990 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1991 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1992 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1993 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1994 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1995 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1996 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1997 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1998 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1999 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 2000 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 2001 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 2002 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 2003 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 2004 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 2005 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 2006 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 2007 */
  "AEC_DISP_REP_MATERIAL",                                    /* 2008 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 2009 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 2010 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 2011 */
  "AEC_DISP_REP_OPENING",                                     /* 2012 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 2013 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 2014 */
  "AEC_DISP_REP_POLYGON",                                     /* 2015 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 2016 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 2017 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 2018 */
  "AEC_DISP_REP_RAILING",                                     /* 2019 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 2020 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 2021 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 2022 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 2023 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 2024 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 2025 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 2026 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 2027 */
  "AEC_DISP_REP_ROOF",                                        /* 2028 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 2029 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 2030 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 2031 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 2032 */
  "AEC_DISP_REP_SET",                                         /* 2033 */
  "AEC_DISP_REP_SLAB",                                        /* 2034 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 2035 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 2036 */
  "AEC_DISP_REP_SLICE",                                       /* 2037 */
  "AEC_DISP_REP_SPACE",                                       /* 2038 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 2039 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 2040 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 2041 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 2042 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 2043 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 2044 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 2045 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 2046 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 2047 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 2048 */
  "AEC_DISP_REP_STAIR",                                       /* 2049 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 2050 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 2051 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 2052 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 2053 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 2054 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 2055 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 2056 */
  "AEC_DISP_REP_WALL",                                        /* 2057 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 2058 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 2059 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 2060 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 2061 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 2062 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 2063 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 2064 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 2065 */
  "AEC_DISP_REP_WINDOW",                                      /* 2066 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 2067 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 2068 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 2069 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 2070 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 2071 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 2072 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 2073 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 2074 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 2075 */
  "AEC_DISP_REP_ZONE",                                        /* 2076 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 2077 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 2078 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 2079 */
  "AEC_DISPREPWALLXSECTION",                                  /* 2080 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 2081 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 2082 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 2083 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 2084 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 2085 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 2086 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 2087 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 2088 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 2089 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 2090 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 2091 */
  "AEC_DOOR",                                                 /* 2092 */
  "AEC_DOOR_STYLE",                                           /* 2093 */
  "AEC_ENDCAP_STYLE",                                         /* 2094 */
  "AEC_ENTITY",                                               /* 2095 */
  "AEC_ENT_REF",                                              /* 2096 */
  "AEC_FRAME_DEF",                                            /* 2097 */
  "AEC_GEO",                                                  /* 2098 */
  "AEC_GRID_ASSEMBLY",                                        /* 2099 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 2100 */
  "AEC_LAYERKEY_STYLE",                                       /* 2101 */
  "AEC_LAYOUT_CURVE",                                         /* 2102 */
  "AEC_LAYOUT_GRID2D",                                        /* 2103 */
  "AEC_LAYOUT_GRID3D",                                        /* 2104 */
  "AEC_LAYOUT_TOOL",                                          /* 2105 */
  "AEC_LIST_DEF",                                             /* 2106 */
  "AEC_LIST_DEF",                                             /* 2107 */
  "AEC_MASKBLOCK_DEF",                                        /* 2108 */
  "AEC_MASKBLOCK_REF",                                        /* 2109 */
  "AEC_MASS_ELEM",                                            /* 2110 */
  "AEC_MASS_ELEM_STYLE",                                      /* 2111 */
  "AEC_MASS_GROUP",                                           /* 2112 */
  "AEC_MATERIAL_DEF",                                         /* 2113 */
  "AEC_MVBLOCK_DEF",                                          /* 2114 */
  "AEC_MVBLOCK_REF",                                          /* 2115 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 2116 */
  "AEC_OBJECT",                                               /* 2117 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 2118 */
  "AEC_OPENFILLER",                                           /* 2119 */
  "AEC_OPENING",                                              /* 2120 */
  "AEC_OPENINGBASE",                                          /* 2121 */
  "AEC_POINT",                                                /* 2122 */
  "AEC_POLYGON",                                              /* 2123 */
  "AEC_POLYGON_STYLE",                                        /* 2124 */
  "AEC_PROFILE_DEF",                                          /* 2125 */
  "AEC_PROPERTY_SET_DEF",                                     /* 2126 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 2127 */
  "AEC_RAILING",                                              /* 2128 */
  "AEC_RAILING_STYLE",                                        /* 2129 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 2130 */
  "AEC_REF_DOC",                                              /* 2131 */
  "AEC_ROOF",                                                 /* 2132 */
  "AEC_ROOFSLAB",                                             /* 2133 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2134 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2135 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2136 */
  "AEC_SCHEDULE_TABLE",                                       /* 2137 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2138 */
  "AEC_SLAB",                                                 /* 2139 */
  "AEC_SLABBASE",                                             /* 2140 */
  "AEC_SLABEDGE_STYLE",                                       /* 2141 */
  "AEC_SLAB_STYLE",                                           /* 2142 */
  "AEC_SLICE",                                                /* 2143 */
  "AEC_SPACE",                                                /* 2144 */
  "AEC_SPACE_BOUNDARY",                                       /* 2145 */
  "AEC_SPACE_STYLES",                                         /* 2146 */
  "AEC_STAIR",                                                /* 2147 */
  "AEC_STAIR_STYLE",                                          /* 2148 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2149 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2150 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2151 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2152 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2153 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2154 */
  "AEC_TEXT_NOTE",                                            /* 2155 */
  "AEC_VARS",                                                 /* 2156 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2157 */
  "AEC_VARS_AECBCOL",                                         /* 2158 */
  "AEC_VARS_ARCHBASE",                                        /* 2159 */
  "AEC_VARS_DWG_SETUP",                                       /* 2160 */
  "AEC_VARS_MUNICH",                                          /* 2161 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2162 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2163 */
  "AEC_WALL",                                                 /* 2164 */
  "AEC_WALLMOD_STYLE",                                        /* 2165 */
  "AEC_WALL_STYLE",                                           /* 2166 */
  "AEC_WINDOW",                                               /* 2167 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2168 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2169 */
  "AEC_WINDOW_STYLE",                                         /* 2170 */
  "AEC_ZONE",                                                 /* 2171 */
  "ALIGNMENTGRIPENTITY",                                      /* 2172 */
  "AMCONTEXTMGR",                                             /* 2173 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2174 */
  "AMDTADMENUSTATE",                                          /* 2175 */
  "AMDTAMMENUSTATE",                                          /* 2176 */
  "AMDTANNOTATIONLABEL",                                      /* 2177 */
  "AMDTBROWSERDBTAB",                                         /* 2178 */
  "AMDTDETAILSYM",                                            /* 2179 */
  "AMDTDETAILSYMLABEL",                                       /* 2180 */
  "AMDTDMMENUSTATE",                                          /* 2181 */
  "AMDTEDGELIBOBJECT",                                        /* 2182 */
  "AMDTEDGELIBRARY",                                          /* 2183 */
  "AMDTEDGESTANDARDDIN",                                      /* 2184 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2185 */
  "AMDTEDGESTANDARDGB",                                       /* 2186 */
  "AMDTEDGESTANDARDGOST",                                     /* 2187 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2188 */
  "AMDTEDGESTANDARDISO",                                      /* 2189 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2190 */
  "AMDTEDGESTANDARDJIS",                                      /* 2191 */
  "AMDTEDGESYM",                                              /* 2192 */
  "AMDTFCFLIBOBJECT",                                         /* 2193 */
  "AMDTFCFLIBRARY",                                           /* 2194 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2195 */
  "AMDTGROUPOBJECT",                                          /* 2196 */
  "AMDTINTERNALREACTOR",                                      /* 2197 */
  "AMDTITEMFILTER",                                           /* 2198 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2199 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2200 */
  "AMDTITEMFILTERPARTS",                                      /* 2201 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2202 */
  "AMDTJOINTLIBOBJECT",                                       /* 2203 */
  "AMDTJOINTLIBRARY",                                         /* 2204 */
  "AMDTMCOMMENUSTATE",                                        /* 2205 */
  "AMDTMENUSTATEMGR",                                         /* 2206 */
  "AMDTNAMEDATTR",                                            /* 2207 */
  "AMDTNOTE",                                                 /* 2208 */
  "AMDTNOTETEMPLATEDB",                                       /* 2209 */
  "AMDTRANGEFLTR",                                            /* 2210 */
  "AMDTSECTIONSYM",                                           /* 2211 */
  "AMDTSECTIONSYMLABEL",                                      /* 2212 */
  "AMDTSHEETFLTR",                                            /* 2213 */
  "AMDTSURFPROCESS",                                          /* 2214 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2215 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2216 */
  "AMDTSYSATTR",                                              /* 2217 */
  "AMDTVIEWFLTR",                                             /* 2218 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2219 */
  "AMDTWELDINGLIBRARY",                                       /* 2220 */
  "AMGCAMSYMDIAGRAM",                                         /* 2221 */
  "AMGCAMSYMFLATCAM",                                         /* 2222 */
  "AMGCAMSYMFOLLOWER",                                        /* 2223 */
  "AMGCAMSYMTABLE",                                           /* 2224 */
  "AMGOBJPROPCFG",                                            /* 2225 */
  "AMGSETTINGSOBJ",                                           /* 2226 */
  "AMIMASTER",                                                /* 2227 */
  "AM_ADCIRCTRLINE",                                          /* 2228 */
  "AM_ADLINCTRLINE",                                          /* 2229 */
  "AM_BASE_VIEW",                                             /* 2230 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2231 */
  "AM_CLDFLTS",                                               /* 2232 */
  "AM_DRAWING_MGR",                                           /* 2233 */
  "AM_DWGMGR_NAME",                                           /* 2234 */
  "AM_DWG_DOCUMENT",                                          /* 2235 */
  "AM_DWG_SHEET",                                             /* 2236 */
  "AM_DWG_VIEWPORT",                                          /* 2237 */
  "AM_GREF_AXIS",                                             /* 2238 */
  "AM_GREF_PLANE",                                            /* 2239 */
  "AM_ORTHO_VIEW",                                            /* 2240 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2241 */
  "AM_VIEWDIMDIAMETER",                                       /* 2242 */
  "AM_VIEWDIMLINEAR",                                         /* 2243 */
  "AM_VIEWDIMPARMAP",                                         /* 2244 */
  "ACDBASSOCBOOLOPERACTIONBODY",                              /* 2245 */
  "ACDBASSOCCLONEANDPOSITIONENTITYACTIONBODY",                /* 2246 */
  "ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY",                  /* 2247 */
  "ACDBASSOCINVENTORPERSSUBENTIDMANAGER",                     /* 2248 */
  "ACDBASSOCPOSITIONENTITYACTIONBODY",                        /* 2249 */
  "ACDBASSOCPROJECTEDENTITYPERSSUBENTIDHOLDER",               /* 2250 */
  "BINRECORD",                                                /* 2251 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2252 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2253 */
  "CATALOGSTATE",                                             /* 2254 */
  "CBROWSERAPPOBJECT",                                        /* 2255 */
  "DEPMGR",                                                   /* 2256 */
  "DMBASEELEMENT",                                            /* 2257 */
  "DMDEFAULTSTYLE",                                           /* 2258 */
  "DMFASTDISPLAYELEMENT",                                     /* 2259 */
  "DMGROUP",                                                  /* 2260 */
  "DMLEGEND",                                                 /* 2261 */
  "DMMAP",                                                    /* 2262 */
  "DMMAPMANAGER",                                             /* 2263 */
  "DMSTYLECATEGORY",                                          /* 2264 */
  "DMSTYLELIBRARY",                                           /* 2265 */
  "DMSTYLEREFERENCE",                                         /* 2266 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2267 */
  "DMSURROGATESTYLESETS",                                     /* 2268 */
  "DM_PLACEHOLDER",                                           /* 2269 */
  "EXACTERMXREFMAP",                                          /* 2270 */
  "EXACXREFPANELOBJECT",                                      /* 2271 */
  "EXPO_NOTIFYBLOCK",                                         /* 2272 */
  "EXPO_NOTIFYHALL",                                          /* 2273 */
  "EXPO_NOTIFYPILLAR",                                        /* 2274 */
  "EXPO_NOTIFYSTAND",                                         /* 2275 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2276 */
  "GSMANAGER",                                                /* 2277 */
  "ACDBIDWSTREAM",                                            /* 2278 */
  "ACDBIDWVERSION",                                           /* 2279 */
  "IRD_DSC_DICT",                                             /* 2280 */
  "IRD_DSC_RECORD",                                           /* 2281 */
  "IRD_OBJ_RECORD",                                           /* 2282 */
  "LEGENDENTITY",                                             /* 2283 */
  "MAPFSMRVOBJECT",                                           /* 2284 */
  "MAPGWSUNDOOBJECT",                                         /* 2285 */
  "MAPIAMMOUDLE",                                             /* 2286 */
  "MAPIAMMOUDLE",                                             /* 2287 */
  "MAPMETADATAOBJECT",                                        /* 2288 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2289 */
  "McDbContainer2",                                           /* 2290 */
  "McDbMarker",                                               /* 2291 */
  "NAMEDAPPL",                                                /* 2292 */
  "NEWSTDPARTPARLIST",                                        /* 2293 */
  "NOTEPOSITION",                                             /* 2294 */
  "OBJCLONER",                                                /* 2295 */
  "PARAMMGR",                                                 /* 2296 */
  "PARAMSCOPE",                                               /* 2297 */
  "PILLAR",                                                   /* 2298 */
  "STDPART2D",                                                /* 2299 */
  "TCH_ARROW",                                                /* 2300 */
  "TCH_AXIS_LABEL",                                           /* 2301 */
  "TCH_BLOCK_INSERT",                                         /* 2302 */
  "TCH_COLUMN",                                               /* 2303 */
  "TCH_DBCONFIG",                                             /* 2304 */
  "TCH_DIMENSION2",                                           /* 2305 */
  "TCH_DRAWINGINDEX",                                         /* 2306 */
  "TCH_HANDRAIL",                                             /* 2307 */
  "TCH_LINESTAIR",                                            /* 2308 */
  "TCH_OPENING",                                              /* 2309 */
  "TCH_RECTSTAIR",                                            /* 2310 */
  "TCH_SLAB",                                                 /* 2311 */
  "TCH_SPACE",                                                /* 2312 */
  "TCH_TEXT",                                                 /* 2313 */
  "TCH_WALL",                                                 /* 2314 */
  "TGrupoPuntos",                                             /* 2315 */
  "VAACIMAGEINVENTORY",                                       /* 2316 */
  "VAACXREFPANELOBJECT",                                      /* 2317 */
  "ACDBVIEWREP",                                              /* 2318 */
  "ACDBVIEWREPBLOCKREFERENCE",                                /* 2319 */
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
              // ODA's class dxfnames as AcDbNavisworksModelDef, for our
              // ACDBNAVISWORKSMODELDEF
              if (!strcasecmp (obj->dxfname, klass->dxfname))
                {
                  if (dwg->opts & DWG_OPTS_IN)
                    {
                      free (obj->dxfname);
                      obj->dxfname = strdup (klass->dxfname);
                    }
                  else
                    obj->dxfname = klass->dxfname;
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
      // not before the first object
      for (BITCODE_BL i = obj->index; i-- > 1;)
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
          // the writers need its obj (GH #1700: not dirty_refs, which
          // resolved all refs for each added polyline)
          hdl->obj = dwg_resolve_handle_silent (dwg, hdl->absolute_ref);
          dwg_dynapi_entity_set_value (ow, owner->name, firstfield, &hdl, 0);
          LOG_TRACE ("%s[0].%s = " FORMAT_REF "[H 0]\n", owner->name,
                     firstfield, ARGS_REF (hdl));
        }
      if (owned[num_owned - 1])
        {
          hdl = dwg_add_handleref (dwg, 4, owned[num_owned - 1]->absolute_ref,
                                   NULL);
          hdl->obj = dwg_resolve_handle_silent (dwg, hdl->absolute_ref);
          dwg_dynapi_entity_set_value (ow, owner->name, lastfield, &hdl, 0);
          LOG_TRACE ("%s[%u].%s = " FORMAT_REF "[H 0]\n", owner->name,
                     num_owned - 1, lastfield, ARGS_REF (hdl));
        }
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
                  /* the adjacent next entity, but this one may stay the
                     last: explicit links. dwg_insert_entity and
                     dwg_fixup_BLOCKS_entities set nolinks when the next
                     entity follows. */
                  ent->nolinks = 0;
                  ent->prev_entity
                      = dwg_add_handleref (dwg, 4, prev->handle.value, obj);
                  LOG_TRACE ("%s.prev_entity = " FORMAT_REF "\n", name,
                             ARGS_REF (ent->prev_entity));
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
              // the first entity: no implicit links, with nolinks the
              // handle - 1 would be the previous entity
              ent->nolinks = 0;
              ent->prev_entity = dwg_add_handleref (dwg, 4, 0, NULL);
              ent->next_entity = dwg_add_handleref (dwg, 4, 0, NULL);
              LOG_TRACE ("%s.prev_entity = next_entity = " FORMAT_REF "\n",
                         name, ARGS_REF (ent->prev_entity));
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
  // sic: without the D of SOLID
  else if (strEQc (name, "ACDBASSOCIMPLIEDSURFACEORSOLIACTIONBODY"))
    strcpy (name, "ASSOCIMPLIEDSURFACEORSOLIDACTIONBODY");
  // ODA's dxfname
  else if (strEQc (name, "ACDbAssocRestoreEntityStateActionBody"))
    strcpy (name, "ASSOCRESTOREENTITYSTATEACTIONBODY");
  else if (strEQc (name, "ACDBPOINTCLOUDDEF_EX"))
    strcpy (name, "POINTCLOUDDEFEX");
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
  // registered with the class name as dxfname, as AcDbGeoMapDef,
  // AcDbNavisworksModelDef or AcDbCenterMarkActionBody
  else if (memBEGINc (name, "AcDb") && len - 4 < 80)
    {
      char upper[80];
      for (size_t i = 4; i <= len; i++)
        upper[i - 4] = (char)toupper ((unsigned char)name[i]);
      if (is_dwg_object (upper))
        memcpy (name, upper, len - 3);
    }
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
  else if (strEQc (name, "Coordination Model"))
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
