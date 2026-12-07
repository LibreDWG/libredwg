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
  "ASSOCBLENDSURFACEACTIONBODY",                              /* 560 */
  "ASSOCCOMPOUNDACTIONPARAM",                                 /* 561 */
  "ASSOCDEPENDENCY",                                          /* 562 */
  "ASSOCDIMDEPENDENCYBODY",                                   /* 563 */
  "ASSOCEDGEACTIONPARAM",                                     /* 564 */
  "ASSOCEDGECHAMFERACTIONBODY",                               /* 565 */
  "ASSOCEDGEFILLETACTIONBODY",                                /* 566 */
  "ASSOCEXTENDSURFACEACTIONBODY",                             /* 567 */
  "ASSOCEXTRUDEDSURFACEACTIONBODY",                           /* 568 */
  "ASSOCFACEACTIONPARAM",                                     /* 569 */
  "ASSOCFILLETSURFACEACTIONBODY",                             /* 570 */
  "ASSOCGEOMDEPENDENCY",                                      /* 571 */
  "ASSOCLOFTEDSURFACEACTIONBODY",                             /* 572 */
  "ASSOCMLEADERACTIONBODY",                                   /* 573 */
  "ASSOCNETWORK",                                             /* 574 */
  "ASSOCNETWORKSURFACEACTIONBODY",                            /* 575 */
  "ASSOCOBJECTACTIONPARAM",                                   /* 576 */
  "ASSOCOFFSETSURFACEACTIONBODY",                             /* 577 */
  "ASSOCORDINATEDIMACTIONBODY",                               /* 578 */
  "ASSOCOSNAPPOINTREFACTIONPARAM",                            /* 579 */
  "ASSOCPATCHSURFACEACTIONBODY",                              /* 580 */
  "ASSOCPATHACTIONPARAM",                                     /* 581 */
  "ASSOCPERSSUBENTMANAGER",                                   /* 582 */
  "ASSOCPLANESURFACEACTIONBODY",                              /* 583 */
  "ASSOCPOINTREFACTIONPARAM",                                 /* 584 */
  "ASSOCRESTOREENTITYSTATEACTIONBODY",                        /* 585 */
  "ASSOCREVOLVEDSURFACEACTIONBODY",                           /* 586 */
  "ASSOCROTATEDDIMACTIONBODY",                                /* 587 */
  "ASSOCSWEPTSURFACEACTIONBODY",                              /* 588 */
  "ASSOCTRIMSURFACEACTIONBODY",                               /* 589 */
  "ASSOCVALUEDEPENDENCY",                                     /* 590 */
  "ASSOCVARIABLE",                                            /* 591 */
  "ASSOCVERTEXACTIONPARAM",                                   /* 592 */
  "BASEPOINTPARAMETERENTITY",                                 /* 593 */
  "BLKREFOBJECTCONTEXTDATA",                                  /* 594 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 595 */
  "BLOCKALIGNMENTGRIP",                                       /* 596 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 597 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 598 */
  "BLOCKARRAYACTION",                                         /* 599 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 600 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 601 */
  "BLOCKFLIPACTION",                                          /* 602 */
  "BLOCKFLIPGRIP",                                            /* 603 */
  "BLOCKFLIPPARAMETER",                                       /* 604 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 605 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 606 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 607 */
  "BLOCKLINEARGRIP",                                          /* 608 */
  "BLOCKLINEARPARAMETER",                                     /* 609 */
  "BLOCKLOOKUPACTION",                                        /* 610 */
  "BLOCKLOOKUPGRIP",                                          /* 611 */
  "BLOCKLOOKUPPARAMETER",                                     /* 612 */
  "BLOCKMOVEACTION",                                          /* 613 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 614 */
  "BLOCKPOINTPARAMETER",                                      /* 615 */
  "BLOCKPOLARGRIP",                                           /* 616 */
  "BLOCKPOLARPARAMETER",                                      /* 617 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 618 */
  "BLOCKPROPERTIESTABLE",                                     /* 619 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 620 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 621 */
  "BLOCKREPRESENTATION",                                      /* 622 */
  "BLOCKROTATEACTION",                                        /* 623 */
  "BLOCKROTATIONGRIP",                                        /* 624 */
  "BLOCKROTATIONPARAMETER",                                   /* 625 */
  "BLOCKSCALEACTION",                                         /* 626 */
  "BLOCKSTRETCHACTION",                                       /* 627 */
  "BLOCKUSERPARAMETER",                                       /* 628 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 629 */
  "BLOCKVISIBILITYGRIP",                                      /* 630 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 631 */
  "BLOCKXYGRIP",                                              /* 632 */
  "BLOCKXYPARAMETER",                                         /* 633 */
  "CAMERA",                                                   /* 634 */
  "CELLSTYLEMAP",                                             /* 635 */
  "CONTEXTDATAMANAGER",                                       /* 636 */
  "CSACDOCUMENTOPTIONS",                                      /* 637 */
  "CURVEPATH",                                                /* 638 */
  "DATALINK",                                                 /* 639 */
  "DATATABLE",                                                /* 640 */
  "DBCOLOR",                                                  /* 641 */
  "DETAILVIEWSTYLE",                                          /* 642 */
  "DGNDEFINITION",                                            /* 643 */
  "DGNUNDERLAY",                                              /* 644 */
  "DICTIONARYVAR",                                            /* 645 */
  "DICTIONARYWDFLT",                                          /* 646 */
  "DIMASSOC",                                                 /* 647 */
  "DMDIMOBJECTCONTEXTDATA",                                   /* 648 */
  "DWFDEFINITION",                                            /* 649 */
  "DWFUNDERLAY",                                              /* 650 */
  "DYNAMICBLOCKPROXYNODE",                                    /* 651 */
  "DYNAMICBLOCKPURGEPREVENTER",                               /* 652 */
  "EVALUATION_GRAPH",                                         /* 653 */
  "EXTRUDEDSURFACE",                                          /* 654 */
  "FCFOBJECTCONTEXTDATA",                                     /* 655 */
  "FIELD",                                                    /* 656 */
  "FIELDLIST",                                                /* 657 */
  "FLIPPARAMETERENTITY",                                      /* 658 */
  "FLIPACTIONENTITY",                                         /* 659 */
  "GEODATA",                                                  /* 660 */
  "GEOMAPIMAGE",                                              /* 661 */
  "GEOPOSITIONMARKER",                                        /* 662 */
  "GRADIENT_BACKGROUND",                                      /* 663 */
  "GROUND_PLANE_BACKGROUND",                                  /* 664 */
  "HELIX",                                                    /* 665 */
  "IBL_BACKGROUND",                                           /* 666 */
  "IDBUFFER",                                                 /* 667 */
  "IMAGE",                                                    /* 668 */
  "IMAGEDEF",                                                 /* 669 */
  "IMAGEDEF_REACTOR",                                         /* 670 */
  "IMAGE_BACKGROUND",                                         /* 671 */
  "IM_STATIC_MAN",                                            /* 672 */
  "INDEX",                                                    /* 673 */
  "LARGE_RADIAL_DIMENSION",                                   /* 674 */
  "LAYER_FILTER",                                             /* 675 */
  "LAYER_INDEX",                                              /* 676 */
  "LAYOUTPRINTCONFIG",                                        /* 677 */
  "LEADEROBJECTCONTEXTDATA",                                  /* 678 */
  "LIGHT",                                                    /* 679 */
  "LIGHTLIST",                                                /* 680 */
  "LINEARPARAMETERENTITY",                                    /* 681 */
  "LOFTEDSURFACE",                                            /* 682 */
  "MATERIAL",                                                 /* 683 */
  "MENTALRAYRENDERSETTINGS",                                  /* 684 */
  "MESH",                                                     /* 685 */
  "MLEADEROBJECTCONTEXTDATA",                                 /* 686 */
  "MLEADERSTYLE",                                             /* 687 */
  "MOVEACTIONENTITY",                                         /* 688 */
  "MOTIONPATH",                                               /* 689 */
  "MPOLYGON",                                                 /* 690 */
  "MTEXTATTRIBUTEOBJECTCONTEXTDATA",                          /* 691 */
  "MTEXTOBJECTCONTEXTDATA",                                   /* 692 */
  "MULTILEADER",                                              /* 693 */
  "NAVISWORKSMODEL",                                          /* 694 */
  "NAVISWORKSMODELDEF",                                       /* 695 */
  "NPOCOLLECTION",                                            /* 696 */
  "NURBSURFACE",                                              /* 697 */
  "OBJECT_PTR",                                               /* 698 */
  "ORDDIMOBJECTCONTEXTDATA",                                  /* 699 */
  "PARTIAL_VIEWING_INDEX",                                    /* 700 */
  "PDFDEFINITION",                                            /* 701 */
  "PDFUNDERLAY",                                              /* 702 */
  "PERSUBENTMGR",                                             /* 703 */
  "PLANESURFACE",                                             /* 704 */
  "PLOTSETTINGS",                                             /* 705 */
  "POINTCLOUD",                                               /* 706 */
  "POINTCLOUDCOLORMAP",                                       /* 707 */
  "POINTCLOUDDEF",                                            /* 708 */
  "POINTCLOUDDEFEX",                                          /* 709 */
  "POINTCLOUDDEF_REACTOR",                                    /* 710 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 711 */
  "POINTCLOUDEX",                                             /* 712 */
  "POINTPARAMETERENTITY",                                     /* 713 */
  "POINTPATH",                                                /* 714 */
  "POLARGRIPENTITY",                                          /* 715 */
  "RADIMLGOBJECTCONTEXTDATA",                                 /* 716 */
  "RADIMOBJECTCONTEXTDATA",                                   /* 717 */
  "RAPIDRTRENDERSETTINGS",                                    /* 718 */
  "RASTERVARIABLES",                                          /* 719 */
  "RENDERENTRY",                                              /* 720 */
  "RENDERENVIRONMENT",                                        /* 721 */
  "RENDERGLOBAL",                                             /* 722 */
  "RENDERSETTINGS",                                           /* 723 */
  "REVOLVEDSURFACE",                                          /* 724 */
  "ROTATIONPARAMETERENTITY",                                  /* 725 */
  "ROTATEACTIONENTITY",                                       /* 726 */
  "RTEXT",                                                    /* 727 */
  "SCALE",                                                    /* 728 */
  "SCALEACTIONENTITY",                                        /* 729 */
  "SECTIONOBJECT",                                            /* 730 */
  "SECTIONVIEWSTYLE",                                         /* 731 */
  "SECTION_MANAGER",                                          /* 732 */
  "SECTION_SETTINGS",                                         /* 733 */
  "SKYLIGHT_BACKGROUND",                                      /* 734 */
  "SOLID_BACKGROUND",                                         /* 735 */
  "SORTENTSTABLE",                                            /* 736 */
  "SPATIAL_FILTER",                                           /* 737 */
  "SPATIAL_INDEX",                                            /* 738 */
  "STRETCHACTIONENTITY",                                      /* 739 */
  "SUN",                                                      /* 740 */
  "SUNSTUDY",                                                 /* 741 */
  "SWEPTSURFACE",                                             /* 742 */
  "SYSTEM_VAR_BASE",                                          /* 743 */
  "TABLE",                                                    /* 744 */
  "TABLECONTENT",                                             /* 745 */
  "TABLEGEOMETRY",                                            /* 746 */
  "TABLESTYLE",                                               /* 747 */
  "TEXTOBJECTCONTEXTDATA",                                    /* 748 */
  "TVDEVICEPROPERTIES",                                       /* 749 */
  "VISIBILITYGRIPENTITY",                                     /* 750 */
  "VISIBILITYPARAMETERENTITY",                                /* 751 */
  "VISUALSTYLE",                                              /* 752 */
  "WIPEOUT",                                                  /* 753 */
  "WIPEOUTVARIABLES",                                         /* 754 */
  "XREFPANELOBJECT",                                          /* 755 */
  "XYPARAMETERENTITY",                                        /* 756 */
  "BREAKDATA",                                                /* 757 */
  "BREAKPOINTREF",                                            /* 758 */
  "FLIPGRIPENTITY",                                           /* 759 */
  "LINEARGRIPENTITY",                                         /* 760 */
  "ROTATIONGRIPENTITY",                                       /* 761 */
  "XYGRIPENTITY",                                             /* 762 */
  "3DLINE",                                                   /* 763 */
  "REPEAT",                                                   /* 764 */
  "ENDREP",                                                   /* 765 */
  "JUMP",                                                     /* 766 */
  "LOAD",                                                     /* 767 */
  "ABSHDRAWINGSETTINGS",                                      /* 768 */
  "ACAECUSTOBJ",                                              /* 769 */
  "ACAEEEMGROBJ",                                             /* 770 */
  "ACAMCOMP",                                                 /* 771 */
  "ACAMCOMPDEF",                                              /* 772 */
  "ACAMCOMPDEFMGR",                                           /* 773 */
  "ACAMCOMPENT",                                              /* 774 */
  "ACAMCOMPENTCLONE",                                         /* 775 */
  "ACAMCONTEXT",                                              /* 776 */
  "ACAMCONTEXTMODELER",                                       /* 777 */
  "ACAMGBOMSTANDARDANSI",                                     /* 778 */
  "ACAMGBOMSTANDARDBSI",                                      /* 779 */
  "ACAMGBOMSTANDARDCSN",                                      /* 780 */
  "ACAMGBOMSTANDARDDIN",                                      /* 781 */
  "ACAMGBOMSTANDARDGB",                                       /* 782 */
  "ACAMGBOMSTANDARDGOST",                                     /* 783 */
  "ACAMGBOMSTANDARDISO",                                      /* 784 */
  "ACAMGBOMSTANDARDJIS",                                      /* 785 */
  "ACAMGDIMSTD",                                              /* 786 */
  "ACAMGFILTERDAT",                                           /* 787 */
  "ACAMGFILTEREDHOLECHART",                                   /* 788 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 789 */
  "ACAMGHOLECHARTORIGIN",                                     /* 790 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 791 */
  "ACAMGHOLECHARTPOINT",                                      /* 792 */
  "ACAMGHOLECHARTSTANDARDANSI",                               /* 793 */
  "ACAMGHOLECHARTSTANDARDBSI",                                /* 794 */
  "ACAMGHOLECHARTSTANDARDCSN",                                /* 795 */
  "ACAMGHOLECHARTSTANDARDDIN",                                /* 796 */
  "ACAMGHOLECHARTSTANDARDGB",                                 /* 797 */
  "ACAMGHOLECHARTSTANDARDGOST",                               /* 798 */
  "ACAMGHOLECHARTSTANDARDISO",                                /* 799 */
  "ACAMGHOLECHARTSTANDARDJIS",                                /* 800 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 801 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 802 */
  "ACAMGHOLECHARTSTDISO",                                     /* 803 */
  "ACAMGLAYSTD",                                              /* 804 */
  "ACAMGRCOMPDEF",                                            /* 805 */
  "ACAMGRCOMPDEFSET",                                         /* 806 */
  "ACAMGTITLESTD",                                            /* 807 */
  "ACAMMVDBACKUPOBJECT",                                      /* 808 */
  "ACAMPROJECT",                                              /* 809 */
  "ACAMSHAFTCOMPDEF",                                         /* 810 */
  "ACAMSTDPCOMPDEF",                                          /* 811 */
  "ACAMWBLOCKTEMPENTS",                                       /* 812 */
  "ACARRAYJIGENTITY",                                         /* 813 */
  "ACCMCONTEXT",                                              /* 814 */
  "ACDBCIRCARCRES",                                           /* 815 */
  "ACDBCYLINDERRES",                                          /* 816 */
  "ACDBDATTGTRES",                                            /* 817 */
  "ACDBDIMENSIONRES",                                         /* 818 */
  "ACDBELLIPSERES",                                           /* 819 */
  "ACDBENTITYCACHE",                                          /* 820 */
  "ACDBFCFRES",                                               /* 821 */
  "ACDBLINERES",                                              /* 822 */
  "ACDBNURBCURVERES",                                         /* 823 */
  "ACDBOPPOLYLINERES",                                        /* 824 */
  "ACDBPOINTRES",                                             /* 825 */
  "ACDBPOLYLINERES",                                          /* 826 */
  "ACDBRESOBJECT",                                            /* 827 */
  "ACDBSOLCIRCARCRES",                                        /* 828 */
  "ACDBSOLELLIPEDGERES",                                      /* 829 */
  "ACDBSOLLINEDGRES",                                         /* 830 */
  "ACDBSOLPLANERES",                                          /* 831 */
  "ACDBSOLSPLINEEDGERES",                                     /* 832 */
  "ACDBSTDPARTRES_ARC",                                       /* 833 */
  "ACDBSTDPARTRES_LINE",                                      /* 834 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 835 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 836 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 837 */
  "ACGREFACADMASTER",                                         /* 838 */
  "ACGREFMASTER",                                             /* 839 */
  "ACIMDBLSTATICVAR",                                         /* 840 */
  "ACIMINTSTATICVAR",                                         /* 841 */
  "ACIMINTSYSVAR",                                            /* 842 */
  "ACIMREALSYSVAR",                                           /* 843 */
  "ACIMSTATICVAR",                                            /* 844 */
  "ACIMSTRSTATICVAR",                                         /* 845 */
  "ACIMSTRSYSVAR",                                            /* 846 */
  "ACIMSYSVARMAN",                                            /* 847 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 848 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 849 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 850 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 851 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 852 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 853 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 854 */
  "ACMAPLEGENDDBOBJECT",                                      /* 855 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 856 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 857 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 858 */
  "ACMBALLOON",                                               /* 859 */
  "ACMBOM",                                                   /* 860 */
  "ACMBOMROW",                                                /* 861 */
  "ACMBOMROWSTRUCT",                                          /* 862 */
  "ACMBOMSTANDARDANSI",                                       /* 863 */
  "ACMBOMSTANDARDCSN",                                        /* 864 */
  "ACMBOMSTANDARDDIN",                                        /* 865 */
  "ACMBOMSTANDARDISO",                                        /* 866 */
  "ACMCENTERLINESTANDARDANSI",                                /* 867 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 868 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 869 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 870 */
  "ACMCENTERLINESTANDARDGB",                                  /* 871 */
  "ACMCENTERLINESTANDARDISO",                                 /* 872 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 873 */
  "ACMDATADICTIONARY",                                        /* 874 */
  "ACMDATAENTRY",                                             /* 875 */
  "ACMDATAENTRYBLOCK",                                        /* 876 */
  "ACMDATAENTRYPART",                                         /* 877 */
  "ACMDATUMID",                                               /* 878 */
  "ACMDATUMSTANDARDANSI",                                     /* 879 */
  "ACMDATUMSTANDARDBSI",                                      /* 880 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 881 */
  "ACMDATUMSTANDARDCSN",                                      /* 882 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 883 */
  "ACMDATUMSTANDARDDIN",                                      /* 884 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 885 */
  "ACMDATUMSTANDARDGB",                                       /* 886 */
  "ACMDATUMSTANDARDGOST",                                     /* 887 */
  "ACMDATUMSTANDARDISO",                                      /* 888 */
  "ACMDATUMSTANDARDISO2012",                                  /* 889 */
  "ACMDATUMSTANDARDJIS",                                      /* 890 */
  "ACMDATUMTARGET",                                           /* 891 */
  "ACMDETAILSTANDARDANSI",                                    /* 892 */
  "ACMDETAILSTANDARDBSI",                                     /* 893 */
  "ACMDETAILSTANDARDCSN",                                     /* 894 */
  "ACMDETAILSTANDARDCUSTOM",                                  /* 895 */
  "ACMDETAILSTANDARDDIN",                                     /* 896 */
  "ACMDETAILSTANDARDGB",                                      /* 897 */
  "ACMDETAILSTANDARDGOST",                                    /* 898 */
  "ACMDETAILSTANDARDISO",                                     /* 899 */
  "ACMDETAILSTANDARDJIS",                                     /* 900 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 901 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 902 */
  "ACMEDGRAPH",                                               /* 903 */
  "ACMEDGRNODE",                                              /* 904 */
  "ACMEDRAWINGMAN",                                           /* 905 */
  "ACMEVIEW",                                                 /* 906 */
  "ACME_DATABASE",                                            /* 907 */
  "ACME_DOCUMENT",                                            /* 908 */
  "ACMFCFRAME",                                               /* 909 */
  "ACMFCFSTANDARDANSI",                                       /* 910 */
  "ACMFCFSTANDARDANSI82",                                     /* 911 */
  "ACMFCFSTANDARDBSI",                                        /* 912 */
  "ACMFCFSTANDARDBSI2013",                                    /* 913 */
  "ACMFCFSTANDARDCSN",                                        /* 914 */
  "ACMFCFSTANDARDCSN2013",                                    /* 915 */
  "ACMFCFSTANDARDDIN",                                        /* 916 */
  "ACMFCFSTANDARDDIN2008",                                    /* 917 */
  "ACMFCFSTANDARDGB",                                         /* 918 */
  "ACMFCFSTANDARDGB2008",                                     /* 919 */
  "ACMFCFSTANDARDGOST",                                       /* 920 */
  "ACMFCFSTANDARDISO",                                        /* 921 */
  "ACMFCFSTANDARDISO2004",                                    /* 922 */
  "ACMFCFSTANDARDISO2012",                                    /* 923 */
  "ACMFCFSTANDARDJIS",                                        /* 924 */
  "ACMFCFSTANDARDJIS98",                                      /* 925 */
  "ACMFEATID",                                                /* 926 */
  "ACMIDSTANDARDANSI",                                        /* 927 */
  "ACMIDSTANDARDANSI82",                                      /* 928 */
  "ACMIDSTANDARDBSI",                                         /* 929 */
  "ACMIDSTANDARDBSI2013",                                     /* 930 */
  "ACMIDSTANDARDCSN",                                         /* 931 */
  "ACMIDSTANDARDCSN2013",                                     /* 932 */
  "ACMIDSTANDARDDIN",                                         /* 933 */
  "ACMIDSTANDARDDIN2008",                                     /* 934 */
  "ACMIDSTANDARDDIN2012",                                     /* 935 */
  "ACMIDSTANDARDGB",                                          /* 936 */
  "ACMIDSTANDARDGB2008",                                      /* 937 */
  "ACMIDSTANDARDGOST",                                        /* 938 */
  "ACMIDSTANDARDISO",                                         /* 939 */
  "ACMIDSTANDARDISO2004",                                     /* 940 */
  "ACMIDSTANDARDISO2012",                                     /* 941 */
  "ACMIDSTANDARDJIS",                                         /* 942 */
  "ACMIDSTDJIS",                                              /* 943 */
  "ACMJOINT",                                                 /* 944 */
  "ACMJOINTSTANDARDGOST",                                     /* 945 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 946 */
  "ACMNOTESTANDARDANSI",                                      /* 947 */
  "ACMNOTESTANDARDBSI",                                       /* 948 */
  "ACMNOTESTANDARDCSN",                                       /* 949 */
  "ACMNOTESTANDARDDIN",                                       /* 950 */
  "ACMNOTESTANDARDGB",                                        /* 951 */
  "ACMNOTESTANDARDGOST",                                      /* 952 */
  "ACMNOTESTANDARDISO",                                       /* 953 */
  "ACMNOTESTANDARDJIS",                                       /* 954 */
  "ACMPARAMPROPMGR",                                          /* 955 */
  "ACMPARTLIST",                                              /* 956 */
  "ACMPARTREF",                                               /* 957 */
  "ACMPICKOBJ",                                               /* 958 */
  "ACMPPTEMPLATEMGR",                                         /* 959 */
  "ACMPPVIEWDATAFILER",                                       /* 960 */
  "ACMSECTIONSTANDARDANSI",                                   /* 961 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 962 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 963 */
  "ACMSECTIONSTANDARDDIN",                                    /* 964 */
  "ACMSECTIONSTANDARDISO",                                    /* 965 */
  "ACMSECTIONSTANDARDISO2001",                                /* 966 */
  "ACMSECTIONSYMSTANDARDANSI",                                /* 967 */
  "ACMSECTIONSYMSTANDARDBSI",                                 /* 968 */
  "ACMSECTIONSYMSTANDARDBSI2001",                             /* 969 */
  "ACMSECTIONSYMSTANDARDCSN",                                 /* 970 */
  "ACMSECTIONSYMSTANDARDCSN2002",                             /* 971 */
  "ACMSECTIONSYMSTANDARDCUSTOM",                              /* 972 */
  "ACMSECTIONSYMSTANDARDDIN",                                 /* 973 */
  "ACMSECTIONSYMSTANDARDGB",                                  /* 974 */
  "ACMSECTIONSYMSTANDARDGB1998",                              /* 975 */
  "ACMSECTIONSYMSTANDARDGOST",                                /* 976 */
  "ACMSECTIONSYMSTANDARDISO",                                 /* 977 */
  "ACMSECTIONSYMSTANDARDISO2001",                             /* 978 */
  "ACMSECTIONSYMSTANDARDJIS",                                 /* 979 */
  "ACMSTANDARDANSI",                                          /* 980 */
  "ACMSTANDARDBSI",                                           /* 981 */
  "ACMSTANDARDCSN",                                           /* 982 */
  "ACMSTANDARDDIN",                                           /* 983 */
  "ACMSTANDARDGB",                                            /* 984 */
  "ACMSTANDARDGOST",                                          /* 985 */
  "ACMSTANDARDISO",                                           /* 986 */
  "ACMSTANDARDJIS",                                           /* 987 */
  "ACMSURFSTANDARDANSI",                                      /* 988 */
  "ACMSURFSTANDARDCSN",                                       /* 989 */
  "ACMSURFSTANDARDDIN",                                       /* 990 */
  "ACMSURFSTANDARDGB2006",                                    /* 991 */
  "ACMSURFSTANDARDISO",                                       /* 992 */
  "ACMSURFSTANDARDISO2002",                                   /* 993 */
  "ACMSURFSYM",                                               /* 994 */
  "ACMSURFTEXTSTANDARDANSI",                                  /* 995 */
  "ACMSURFTEXTSTANDARDBSI",                                   /* 996 */
  "ACMSURFTEXTSTANDARDBSI2002",                               /* 997 */
  "ACMSURFTEXTSTANDARDCSN",                                   /* 998 */
  "ACMSURFTEXTSTANDARDDIN",                                   /* 999 */
  "ACMSURFTEXTSTANDARDDIN2002",                               /* 1000 */
  "ACMSURFTEXTSTANDARDGB",                                    /* 1001 */
  "ACMSURFTEXTSTANDARDGOST",                                  /* 1002 */
  "ACMSURFTEXTSTANDARDGOST2002",                              /* 1003 */
  "ACMSURFTEXTSTANDARDISO",                                   /* 1004 */
  "ACMSURFTEXTSTANDARDISO2002",                               /* 1005 */
  "ACMSURFTEXTSTANDARDJIS",                                   /* 1006 */
  "ACMSURFTEXTSTANDARDJIS2003",                               /* 1007 */
  "ACMTAPERSTANDARDANSI",                                     /* 1008 */
  "ACMTAPERSTANDARDBSI",                                      /* 1009 */
  "ACMTAPERSTANDARDCSN",                                      /* 1010 */
  "ACMTAPERSTANDARDDIN",                                      /* 1011 */
  "ACMTAPERSTANDARDGB",                                       /* 1012 */
  "ACMTAPERSTANDARDGOST",                                     /* 1013 */
  "ACMTAPERSTANDARDISO",                                      /* 1014 */
  "ACMTAPERSTANDARDJIS",                                      /* 1015 */
  "ACMTAPERSYM",                                              /* 1016 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1017 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1018 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1019 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1020 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1021 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1022 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1023 */
  "ACMWELDINGSTANDARDANSI",                                   /* 1024 */
  "ACMWELDINGSTANDARDBSI",                                    /* 1025 */
  "ACMWELDINGSTANDARDCSN",                                    /* 1026 */
  "ACMWELDINGSTANDARDDIN",                                    /* 1027 */
  "ACMWELDINGSTANDARDGB",                                     /* 1028 */
  "ACMWELDINGSTANDARDGOST",                                   /* 1029 */
  "ACMWELDINGSTANDARDISO",                                    /* 1030 */
  "ACMWELDINGSTANDARDJIS",                                    /* 1031 */
  "ACMWELDSTANDARDANSI",                                      /* 1032 */
  "ACMWELDSTANDARDCSN",                                       /* 1033 */
  "ACMWELDSTANDARDDIN",                                       /* 1034 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1035 */
  "ACMWELDSTANDARDISO",                                       /* 1036 */
  "ACMWELDSTANDARDISO2013",                                   /* 1037 */
  "ACMWELDSTANDARDISO2019",                                   /* 1038 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1039 */
  "ACMWELDSYM",                                               /* 1040 */
  "ACRFATTGENMGR",                                            /* 1041 */
  "ACRFINSADJ",                                               /* 1042 */
  "ACRFINSADJUSTERMGR",                                       /* 1043 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1044 */
  "ACRFOBJATTMGR",                                            /* 1045 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1046 */
  "AC_AM_2D_XREF_MGR",                                        /* 1047 */
  "AC_AM_BASIC_VIEW",                                         /* 1048 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1049 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1050 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1051 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1052 */
  "AC_AM_DETAIL_VIEW",                                        /* 1053 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1054 */
  "AC_AM_DIRTY_NODES",                                        /* 1055 */
  "AC_AM_HIDE_SITUATION",                                     /* 1056 */
  "AC_AM_MAPPER_CACHE",                                       /* 1057 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1058 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1059 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1060 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1061 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1062 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1063 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1064 */
  "ADAPPL",                                                   /* 1065 */
  "AECC_ALIGNMENT",                                           /* 1066 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1067 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1068 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1069 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1070 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1071 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1072 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1073 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1074 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1075 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1076 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1077 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1078 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1079 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1080 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1081 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1082 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1083 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1084 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1085 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1086 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1087 */
  "AECC_ANNOTATION",                                          /* 1088 */
  "AECC_APPURTENANCE",                                        /* 1089 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1090 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1091 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1092 */
  "AECC_ASSEMBLY",                                            /* 1093 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1094 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1095 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1096 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1097 */
  "AECC_BAND_STYLE",                                          /* 1098 */
  "AECC_BAND_STYLE_SET",                                      /* 1099 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1100 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1101 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1102 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1103 */
  "AECC_CATCHMENT_STYLE",                                     /* 1104 */
  "AECC_CIVILBASESTATE",                                      /* 1105 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1106 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1107 */
  "AECC_CLASS_NODE",                                          /* 1108 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1109 */
  "AECC_COGO_POINT",                                          /* 1110 */
  "AECC_CONTOUR",                                             /* 1111 */
  "AECC_CONTOURVIEW",                                         /* 1112 */
  "AECC_CONTOUR_STYLE",                                       /* 1113 */
  "AECC_CORRIDOR",                                            /* 1114 */
  "AECC_CORRIDOR_STYLE",                                      /* 1115 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1116 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1117 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1118 */
  "AECC_CURVE_TABLE",                                         /* 1119 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1120 */
  "AECC_DB_CFDBDATA",                                         /* 1121 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1122 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1123 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1124 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1125 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1126 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1127 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1128 */
  "AECC_DICT_RECORD",                                         /* 1129 */
  "AECC_DISP_REP",                                            /* 1130 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1131 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1132 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1133 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1134 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1135 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1136 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1137 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1138 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1139 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1140 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1141 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1142 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1143 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1144 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1145 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1146 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1147 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1148 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1149 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1150 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1151 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1152 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1153 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1154 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1155 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1156 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1157 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1158 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1159 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1160 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1161 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1162 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1163 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1164 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1165 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1166 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1167 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1168 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1169 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1170 */
  "AECC_DISP_REP_FACE",                                       /* 1171 */
  "AECC_DISP_REP_FEATURE",                                    /* 1172 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1173 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1174 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1175 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1176 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1177 */
  "AECC_DISP_REP_FITTING",                                    /* 1178 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1179 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1180 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1181 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1182 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1183 */
  "AECC_DISP_REP_GRADING",                                    /* 1184 */
  "AECC_DISP_REP_GRAPH",                                      /* 1185 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1186 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1187 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1188 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1189 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1190 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1191 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1192 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1193 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1194 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1195 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1196 */
  "AECC_DISP_REP_LABELING",                                   /* 1197 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1198 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1199 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1200 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1201 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1202 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1203 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1204 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1205 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1206 */
  "AECC_DISP_REP_NETWORK",                                    /* 1207 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1208 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1209 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1210 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1211 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1212 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1213 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1214 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1215 */
  "AECC_DISP_REP_PIPE",                                       /* 1216 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1217 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1218 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1219 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1220 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1221 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1222 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1223 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1224 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1225 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1226 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1227 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1228 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1229 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1230 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1231 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1232 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1233 */
  "AECC_DISP_REP_PROFILE",                                    /* 1234 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1235 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1236 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1237 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1238 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1239 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1240 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1241 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1242 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1243 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1244 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1245 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1246 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1247 */
  "AECC_DISP_REP_SECTION",                                    /* 1248 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1249 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1250 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1251 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1252 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1253 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1254 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1255 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1256 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1257 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1258 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1259 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1260 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1261 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1262 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1263 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1264 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1265 */
  "AECC_DISP_REP_SHEET",                                      /* 1266 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1267 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1268 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1269 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1270 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1271 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1272 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1273 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1274 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1275 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1276 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1277 */
  "AECC_DISP_REP_SURFACE",                                    /* 1278 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1279 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1280 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1281 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1282 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1283 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1284 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1285 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1286 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1287 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1288 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1289 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1290 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1291 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1292 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1293 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1294 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1295 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1296 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1297 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1298 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1299 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1300 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1301 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1302 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1303 */
  "AECC_ENTITY",                                              /* 1304 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1305 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1306 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1307 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1308 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1309 */
  "AECC_FCCL_INFOS",                                          /* 1310 */
  "AECC_FEATURE",                                             /* 1311 */
  "AECC_FEATURELINE_STYLE",                                   /* 1312 */
  "AECC_FEATURE_LABEL",                                       /* 1313 */
  "AECC_FEATURE_LINE",                                        /* 1314 */
  "AECC_FEATURE_STYLE",                                       /* 1315 */
  "AECC_FITTING",                                             /* 1316 */
  "AECC_FITTING_LABEL",                                       /* 1317 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1318 */
  "AECC_FITTING_STYLE",                                       /* 1319 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1320 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1321 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1322 */
  "AECC_GEO",                                                 /* 1323 */
  "AECC_GEO_AEC",                                             /* 1324 */
  "AECC_GRADEVIEW",                                           /* 1325 */
  "AECC_GRADING",                                             /* 1326 */
  "AECC_GRADING_CRITERIA",                                    /* 1327 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1328 */
  "AECC_GRADING_GROUP",                                       /* 1329 */
  "AECC_GRADING_STYLE",                                       /* 1330 */
  "AECC_GRAPH",                                               /* 1331 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1332 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1333 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1334 */
  "AECC_GRAPH_STYLE",                                         /* 1335 */
  "AECC_GRID_SURFACE",                                        /* 1336 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1337 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1338 */
  "AECC_INTERFERENCE",                                        /* 1339 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1340 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1341 */
  "AECC_INTERSECTION",                                        /* 1342 */
  "AECC_INTERSECTION_BASE",                                   /* 1343 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1344 */
  "AECC_INTERSECTION_STYLE",                                  /* 1345 */
  "AECC_LABEL",                                               /* 1346 */
  "AECC_LABELING",                                            /* 1347 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1348 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1349 */
  "AECC_LABEL_NODE",                                          /* 1350 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1351 */
  "AECC_LABEL_STYLE",                                         /* 1352 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1353 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1354 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1355 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1356 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1357 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1358 */
  "AECC_LEGEND_TABLE",                                        /* 1359 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1360 */
  "AECC_LINE_TABLE",                                          /* 1361 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1362 */
  "AECC_MAPCHECK",                                            /* 1363 */
  "AECC_MARKER_STYLE",                                        /* 1364 */
  "AECC_MASSHAULLINE",                                        /* 1365 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1366 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1367 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1368 */
  "AECC_MATCHLINE",                                           /* 1369 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1370 */
  "AECC_MATCHLINE_STYLE",                                     /* 1371 */
  "AECC_MATERIAL_STYLE",                                      /* 1372 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1373 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1374 */
  "AECC_NETWORK",                                             /* 1375 */
  "AECC_NETWORK_BASE",                                        /* 1376 */
  "AECC_NETWORK_PART",                                        /* 1377 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1378 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1379 */
  "AECC_NETWORK_PART_DEF",                                    /* 1380 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1381 */
  "AECC_NETWORK_PART_LIST",                                   /* 1382 */
  "AECC_NETWORK_PART_RULES",                                  /* 1383 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1384 */
  "AECC_NETWORK_RULE",                                        /* 1385 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1386 */
  "AECC_OBJECT",                                              /* 1387 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1388 */
  "AECC_PARCEL",                                              /* 1389 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1390 */
  "AECC_PARCEL_NODE",                                         /* 1391 */
  "AECC_PARCEL_SEGMENT",                                      /* 1392 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1393 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1394 */
  "AECC_PARCEL_STYLE",                                        /* 1395 */
  "AECC_PARCEL_TABLE",                                        /* 1396 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1397 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1398 */
  "AECC_PART_SECTION_LABEL",                                  /* 1399 */
  "AECC_PART_SIZE_FILTER",                                    /* 1400 */
  "AECC_PIPE",                                                /* 1401 */
  "AECC_PIPE_LABEL",                                          /* 1402 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1403 */
  "AECC_PIPE_RULES",                                          /* 1404 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1405 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1406 */
  "AECC_PIPE_STYLE",                                          /* 1407 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1408 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1409 */
  "AECC_PLANPROD",                                            /* 1410 */
  "AECC_POINT",                                               /* 1411 */
  "AECC_POINTCLOUD_DATA",                                     /* 1412 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1413 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1414 */
  "AECC_POINTVIEW",                                           /* 1415 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1416 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1417 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1418 */
  "AECC_POINT_GROUP",                                         /* 1419 */
  "AECC_POINT_GROUP_NODE",                                    /* 1420 */
  "AECC_POINT_NODE",                                          /* 1421 */
  "AECC_POINT_PG",                                            /* 1422 */
  "AECC_POINT_STYLE",                                         /* 1423 */
  "AECC_POINT_TABLE",                                         /* 1424 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1425 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1426 */
  "AECC_PRESSUREPIPE",                                        /* 1427 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1428 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1429 */
  "AECC_PRESSURE_PART",                                       /* 1430 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1431 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1432 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1433 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1434 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1435 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1436 */
  "AECC_PROFILE",                                             /* 1437 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1438 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1439 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1440 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1441 */
  "AECC_PROFILE_CROSSING",                                    /* 1442 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1443 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1444 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1445 */
  "AECC_PROFILE_PROJECTION",                                  /* 1446 */
  "AECC_PROFILE_STYLE",                                       /* 1447 */
  "AECC_PROFILE_VIEW",                                        /* 1448 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1449 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1450 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1451 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1452 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1453 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1454 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1455 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1456 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1457 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1458 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1459 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1460 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1461 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1462 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1463 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1464 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1465 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1466 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1467 */
  "AECC_QUERY_STATEMENT",                                     /* 1468 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1469 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1470 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1471 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1472 */
  "AECC_ROADWAYSTATE",                                        /* 1473 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1474 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1475 */
  "AECC_RUNTIMESTATE",                                        /* 1476 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1477 */
  "AECC_SAMPLE_LINE",                                         /* 1478 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1479 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1480 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1481 */
  "AECC_SECTION",                                             /* 1482 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1483 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1484 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1485 */
  "AECC_SECTION_CORRIDOR",                                    /* 1486 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1487 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1488 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1489 */
  "AECC_SECTION_LABEL_SET",                                   /* 1490 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1491 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1492 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1493 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1494 */
  "AECC_SECTION_PROJECTION",                                  /* 1495 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1496 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1497 */
  "AECC_SECTION_STYLE",                                       /* 1498 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1499 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1500 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1501 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1502 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1503 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1504 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1505 */
  "AECC_SETTINGS_NODE",                                       /* 1506 */
  "AECC_SHEET",                                               /* 1507 */
  "AECC_SHEET_STYLE",                                         /* 1508 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1509 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1510 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1511 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1512 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1513 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1514 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1515 */
  "AECC_STRUCTURE",                                           /* 1516 */
  "AECC_STRUCTURE_LABEL",                                     /* 1517 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1518 */
  "AECC_STRUCTURE_RULES",                                     /* 1519 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1520 */
  "AECC_STUCTURE_STYLE",                                      /* 1521 */
  "AECC_STYLE",                                               /* 1522 */
  "AECC_SUBASSEMBLY",                                         /* 1523 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1524 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1525 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1526 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1527 */
  "AECC_SURFACE",                                             /* 1528 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1529 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1530 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1531 */
  "AECC_SURFACE_STYLE",                                       /* 1532 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1533 */
  "AECC_SVFIGURE",                                            /* 1534 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1535 */
  "AECC_SVFIGURE_STYLE",                                      /* 1536 */
  "AECC_SVNETWORK",                                           /* 1537 */
  "AECC_SVNETWORK_STYLE",                                     /* 1538 */
  "AECC_TABLE",                                               /* 1539 */
  "AECC_TABLE_STYLE",                                         /* 1540 */
  "AECC_TAG_MANAGER",                                         /* 1541 */
  "AECC_TIN_SURFACE",                                         /* 1542 */
  "AECC_TREE_NODE",                                           /* 1543 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1544 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1545 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1546 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1547 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1548 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1549 */
  "AECC_VALIGNMENT_LABELING",                                 /* 1550 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1551 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1552 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1553 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1554 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1555 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1556 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1557 */
  "AECC_VIEWFRAME",                                           /* 1558 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1559 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1560 */
  "AECC_VIEWPORT_NODE",                                       /* 1561 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1562 */
  "AECC_XTREE_NODE",                                          /* 1563 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1564 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1565 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1566 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1567 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1568 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1569 */
  "AECS_DISP_REP_MEMBER",                                     /* 1570 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1571 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1572 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1573 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1574 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1575 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1576 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1577 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1578 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1579 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1580 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1581 */
  "AECS_MEMBER",                                              /* 1582 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1583 */
  "AECS_MEMBER_STYLE",                                        /* 1584 */
  "AEC_2DSECTION_STYLE",                                      /* 1585 */
  "AEC_2D_SECTION",                                           /* 1586 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1587 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1588 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1589 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1590 */
  "AEC_AECDBAREASTYLE",                                       /* 1591 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1592 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1593 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1594 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1595 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1596 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1597 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1598 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1599 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1600 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1601 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1602 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1603 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1604 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1605 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1606 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1607 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1608 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1609 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1610 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1611 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1612 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1613 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1614 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1615 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1616 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1617 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1618 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1619 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1620 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1621 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1622 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1623 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1624 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1625 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1626 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1627 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1628 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1629 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1630 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1631 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1632 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1633 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1634 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1635 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1636 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1637 */
  "AEC_AECDBZONEDEF",                                         /* 1638 */
  "AEC_AECDBZONESTYLE",                                       /* 1639 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1640 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1641 */
  "AEC_ANCHOR",                                               /* 1642 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1643 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1644 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1645 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1646 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1647 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1648 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1649 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1650 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1651 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1652 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1653 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1654 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1655 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1656 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1657 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1658 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1659 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1660 */
  "AEC_ANCHOR_RAILING",                                       /* 1661 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1662 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1663 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1664 */
  "AEC_ANCHOR_TO_REF",                                        /* 1665 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1666 */
  "AEC_AREA",                                                 /* 1667 */
  "AEC_AREAGROUP",                                            /* 1668 */
  "AEC_BDG_ELEVLINE",                                         /* 1669 */
  "AEC_BDG_SECTION",                                          /* 1670 */
  "AEC_BDG_SECTIONLINE",                                      /* 1671 */
  "AEC_BLOCK_REF",                                            /* 1672 */
  "AEC_BLOCK_REF_PATH",                                       /* 1673 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1674 */
  "AEC_CAMERA",                                               /* 1675 */
  "AEC_CEILING_GRID",                                         /* 1676 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1677 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1678 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1679 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1680 */
  "AEC_CLIP_VOLUME",                                          /* 1681 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1682 */
  "AEC_COLUMN_GRID",                                          /* 1683 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1684 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1685 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1686 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1687 */
  "AEC_CVSECTIONVIEW",                                        /* 1688 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1689 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1690 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1691 */
  "AEC_DC_CONTENT",                                           /* 1692 */
  "AEC_DICT_RECORD",                                          /* 1693 */
  "AEC_DIMENSION_GROUP",                                      /* 1694 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1695 */
  "AEC_DIM_STYLE",                                            /* 1696 */
  "AEC_DISPLAYTHEME",                                         /* 1697 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1698 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1699 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1700 */
  "AEC_DISP_PROPS",                                           /* 1701 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1702 */
  "AEC_DISP_PROPS_AREA",                                      /* 1703 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1704 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1705 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1706 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1707 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1708 */
  "AEC_DISP_PROPS_DIM",                                       /* 1709 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1710 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1711 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1712 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1713 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1714 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1715 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1716 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1717 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1718 */
  "AEC_DISP_PROPS_ENT",                                       /* 1719 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1720 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1721 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1722 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1723 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1724 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1725 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1726 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1727 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1728 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1729 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1730 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1731 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1732 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1733 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1734 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1735 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1736 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1737 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1738 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1739 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1740 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1741 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1742 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1743 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1744 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1745 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1746 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1747 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1748 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1749 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1750 */
  "AEC_DISP_PROPS_WALL",                                      /* 1751 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1752 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1753 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1754 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1755 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1756 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1757 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1758 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1759 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1760 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1761 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1762 */
  "AEC_DISP_REP",                                             /* 1763 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1764 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1765 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1766 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1767 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1768 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1769 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1770 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1771 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1772 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1773 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1774 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1775 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1776 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1777 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1778 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1779 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1780 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1781 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1782 */
  "AEC_DISP_REP_AREA",                                        /* 1783 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1784 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1785 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1786 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1787 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1788 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1789 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1790 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1791 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1792 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1793 */
  "AEC_DISP_REP_CAMERA",                                      /* 1794 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1795 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1796 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1797 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1798 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1799 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1800 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1801 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1802 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1803 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1804 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1805 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1806 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1807 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1808 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1809 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1810 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1811 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1812 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1813 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1814 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1815 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1816 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1817 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1818 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1819 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1820 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1821 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1822 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1823 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1824 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1825 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1826 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1827 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1828 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1829 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1830 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1831 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1832 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1833 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1834 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1835 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1836 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1837 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1838 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1839 */
  "AEC_DISP_REP_CONFIG",                                      /* 1840 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1841 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1842 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1843 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1844 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1845 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1846 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1847 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1848 */
  "AEC_DISP_REP_DOOR",                                        /* 1849 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1850 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1851 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1852 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1853 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1854 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1855 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1856 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1857 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1858 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1859 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1860 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1861 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1862 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1863 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1864 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1865 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1866 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1867 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1868 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1869 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1870 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1871 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1872 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1873 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1874 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1875 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1876 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1877 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1878 */
  "AEC_DISP_REP_OPENING",                                     /* 1879 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1880 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1881 */
  "AEC_DISP_REP_POLYGON",                                     /* 1882 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1883 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1884 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1885 */
  "AEC_DISP_REP_RAILING",                                     /* 1886 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1887 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1888 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1889 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1890 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1891 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1892 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1893 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1894 */
  "AEC_DISP_REP_ROOF",                                        /* 1895 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1896 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1897 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1898 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1899 */
  "AEC_DISP_REP_SET",                                         /* 1900 */
  "AEC_DISP_REP_SLAB",                                        /* 1901 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1902 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1903 */
  "AEC_DISP_REP_SLICE",                                       /* 1904 */
  "AEC_DISP_REP_SPACE",                                       /* 1905 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1906 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1907 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1908 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1909 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1910 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1911 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1912 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1913 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1914 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1915 */
  "AEC_DISP_REP_STAIR",                                       /* 1916 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1917 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1918 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1919 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1920 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1921 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1922 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1923 */
  "AEC_DISP_REP_WALL",                                        /* 1924 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1925 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1926 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1927 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1928 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1929 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1930 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1931 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1932 */
  "AEC_DISP_REP_WINDOW",                                      /* 1933 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1934 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1935 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1936 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1937 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1938 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1939 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 1940 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 1941 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 1942 */
  "AEC_DISP_REP_ZONE",                                        /* 1943 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 1944 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 1945 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 1946 */
  "AEC_DISPREPWALLXSECTION",                                  /* 1947 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 1948 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 1949 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 1950 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 1951 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 1952 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 1953 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 1954 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 1955 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 1956 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 1957 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 1958 */
  "AEC_DOOR",                                                 /* 1959 */
  "AEC_DOOR_STYLE",                                           /* 1960 */
  "AEC_ENDCAP_STYLE",                                         /* 1961 */
  "AEC_ENTITY",                                               /* 1962 */
  "AEC_ENT_REF",                                              /* 1963 */
  "AEC_FRAME_DEF",                                            /* 1964 */
  "AEC_GEO",                                                  /* 1965 */
  "AEC_GRID_ASSEMBLY",                                        /* 1966 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 1967 */
  "AEC_LAYERKEY_STYLE",                                       /* 1968 */
  "AEC_LAYOUT_CURVE",                                         /* 1969 */
  "AEC_LAYOUT_GRID2D",                                        /* 1970 */
  "AEC_LAYOUT_GRID3D",                                        /* 1971 */
  "AEC_LAYOUT_TOOL",                                          /* 1972 */
  "AEC_LIST_DEF",                                             /* 1973 */
  "AEC_LIST_ITEM",                                            /* 1974 */
  "AEC_MASKBLOCK_DEF",                                        /* 1975 */
  "AEC_MASKBLOCK_REF",                                        /* 1976 */
  "AEC_MASS_ELEM",                                            /* 1977 */
  "AEC_MASS_ELEM_STYLE",                                      /* 1978 */
  "AEC_MASS_GROUP",                                           /* 1979 */
  "AEC_MATERIAL_DEF",                                         /* 1980 */
  "AEC_MVBLOCK_DEF",                                          /* 1981 */
  "AEC_MVBLOCK_REF",                                          /* 1982 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 1983 */
  "AEC_OBJECT",                                               /* 1984 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 1985 */
  "AEC_OPENFILLER",                                           /* 1986 */
  "AEC_OPENING",                                              /* 1987 */
  "AEC_OPENINGBASE",                                          /* 1988 */
  "AEC_POINT",                                                /* 1989 */
  "AEC_POLYGON",                                              /* 1990 */
  "AEC_POLYGON_STYLE",                                        /* 1991 */
  "AEC_PROFILE_DEF",                                          /* 1992 */
  "AEC_PROPERTY_SET_DEF",                                     /* 1993 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 1994 */
  "AEC_RAILING",                                              /* 1995 */
  "AEC_RAILING_STYLE",                                        /* 1996 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 1997 */
  "AEC_REF_DOC",                                              /* 1998 */
  "AEC_ROOF",                                                 /* 1999 */
  "AEC_ROOFSLAB",                                             /* 2000 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2001 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2002 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2003 */
  "AEC_SCHEDULE_TABLE",                                       /* 2004 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2005 */
  "AEC_SLAB",                                                 /* 2006 */
  "AEC_SLABBASE",                                             /* 2007 */
  "AEC_SLABEDGE_STYLE",                                       /* 2008 */
  "AEC_SLAB_STYLE",                                           /* 2009 */
  "AEC_SLICE",                                                /* 2010 */
  "AEC_SPACE",                                                /* 2011 */
  "AEC_SPACE_BOUNDARY",                                       /* 2012 */
  "AEC_SPACE_STYLES",                                         /* 2013 */
  "AEC_STAIR",                                                /* 2014 */
  "AEC_STAIR_STYLE",                                          /* 2015 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2016 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2017 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2018 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2019 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2020 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2021 */
  "AEC_TEXT_NOTE",                                            /* 2022 */
  "AEC_VARS",                                                 /* 2023 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2024 */
  "AEC_VARS_ARCHBASE",                                        /* 2025 */
  "AEC_VARS_DWG_SETUP",                                       /* 2026 */
  "AEC_VARS_MUNICH",                                          /* 2027 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2028 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2029 */
  "AEC_WALL",                                                 /* 2030 */
  "AEC_WALLMOD_STYLE",                                        /* 2031 */
  "AEC_WALL_STYLE",                                           /* 2032 */
  "AEC_WINDOW",                                               /* 2033 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2034 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2035 */
  "AEC_WINDOW_STYLE",                                         /* 2036 */
  "AEC_ZONE",                                                 /* 2037 */
  "ALIGNMENTGRIPENTITY",                                      /* 2038 */
  "AMCONTEXTMGR",                                             /* 2039 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2040 */
  "AMDTADMENUSTATE",                                          /* 2041 */
  "AMDTAMMENUSTATE",                                          /* 2042 */
  "AMDTANNOTATIONLABEL",                                      /* 2043 */
  "AMDTBROWSERDBTAB",                                         /* 2044 */
  "AMDTDETAILSYM",                                            /* 2045 */
  "AMDTDETAILSYMLABEL",                                       /* 2046 */
  "AMDTDMMENUSTATE",                                          /* 2047 */
  "AMDTEDGELIBOBJECT",                                        /* 2048 */
  "AMDTEDGELIBRARY",                                          /* 2049 */
  "AMDTEDGESTANDARDDIN",                                      /* 2050 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2051 */
  "AMDTEDGESTANDARDGB",                                       /* 2052 */
  "AMDTEDGESTANDARDGOST",                                     /* 2053 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2054 */
  "AMDTEDGESTANDARDISO",                                      /* 2055 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2056 */
  "AMDTEDGESTANDARDJIS",                                      /* 2057 */
  "AMDTEDGESYM",                                              /* 2058 */
  "AMDTFCFLIBOBJECT",                                         /* 2059 */
  "AMDTFCFLIBRARY",                                           /* 2060 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2061 */
  "AMDTGROUPOBJECT",                                          /* 2062 */
  "AMDTINTERNALREACTOR",                                      /* 2063 */
  "AMDTITEMFILTER",                                           /* 2064 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2065 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2066 */
  "AMDTITEMFILTERPARTS",                                      /* 2067 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2068 */
  "AMDTJOINTLIBOBJECT",                                       /* 2069 */
  "AMDTJOINTLIBRARY",                                         /* 2070 */
  "AMDTMCOMMENUSTATE",                                        /* 2071 */
  "AMDTMENUSTATEMGR",                                         /* 2072 */
  "AMDTNAMEDATTR",                                            /* 2073 */
  "AMDTNOTE",                                                 /* 2074 */
  "AMDTNOTETEMPLATEDB",                                       /* 2075 */
  "AMDTRANGEFLTR",                                            /* 2076 */
  "AMDTSECTIONSYM",                                           /* 2077 */
  "AMDTSECTIONSYMLABEL",                                      /* 2078 */
  "AMDTSHEETFLTR",                                            /* 2079 */
  "AMDTSURFPROCESS",                                          /* 2080 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2081 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2082 */
  "AMDTSYSATTR",                                              /* 2083 */
  "AMDTVIEWFLTR",                                             /* 2084 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2085 */
  "AMDTWELDINGLIBRARY",                                       /* 2086 */
  "AMGCAMSYMDIAGRAM",                                         /* 2087 */
  "AMGCAMSYMFLATCAM",                                         /* 2088 */
  "AMGCAMSYMFOLLOWER",                                        /* 2089 */
  "AMGCAMSYMTABLE",                                           /* 2090 */
  "AMGOBJPROPCFG",                                            /* 2091 */
  "AMGSETTINGSOBJ",                                           /* 2092 */
  "AMIMASTER",                                                /* 2093 */
  "AM_ADCIRCTRLINE",                                          /* 2094 */
  "AM_ADLINCTRLINE",                                          /* 2095 */
  "AM_BASE_VIEW",                                             /* 2096 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2097 */
  "AM_CLDFLTS",                                               /* 2098 */
  "AM_DRAWING_MGR",                                           /* 2099 */
  "AM_DWGMGR_NAME",                                           /* 2100 */
  "AM_DWG_DOCUMENT",                                          /* 2101 */
  "AM_DWG_SHEET",                                             /* 2102 */
  "AM_DWG_VIEWPORT",                                          /* 2103 */
  "AM_GREF_AXIS",                                             /* 2104 */
  "AM_GREF_PLANE",                                            /* 2105 */
  "AM_ORTHO_VIEW",                                            /* 2106 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2107 */
  "AM_VIEWDIMDIAMETER",                                       /* 2108 */
  "AM_VIEWDIMLINEAR",                                         /* 2109 */
  "AM_VIEWDIMPARMAP",                                         /* 2110 */
  "BINRECORD",                                                /* 2111 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2112 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2113 */
  "CATALOGSTATE",                                             /* 2114 */
  "CBROWSERAPPOBJECT",                                        /* 2115 */
  "DEPMGR",                                                   /* 2116 */
  "DMBASEELEMENT",                                            /* 2117 */
  "DMDEFAULTSTYLE",                                           /* 2118 */
  "DMLEGEND",                                                 /* 2119 */
  "DMMAP",                                                    /* 2120 */
  "DMMAPMANAGER",                                             /* 2121 */
  "DMSTYLECATEGORY",                                          /* 2122 */
  "DMSTYLELIBRARY",                                           /* 2123 */
  "DMSTYLEREFERENCE",                                         /* 2124 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2125 */
  "DMSURROGATESTYLESETS",                                     /* 2126 */
  "DM_PLACEHOLDER",                                           /* 2127 */
  "EXACTERMXREFMAP",                                          /* 2128 */
  "EXACXREFPANELOBJECT",                                      /* 2129 */
  "EXPO_NOTIFYBLOCK",                                         /* 2130 */
  "EXPO_NOTIFYHALL",                                          /* 2131 */
  "EXPO_NOTIFYPILLAR",                                        /* 2132 */
  "EXPO_NOTIFYSTAND",                                         /* 2133 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2134 */
  "GSMANAGER",                                                /* 2135 */
  "IRD_DSC_DICT",                                             /* 2136 */
  "IRD_DSC_RECORD",                                           /* 2137 */
  "IRD_OBJ_RECORD",                                           /* 2138 */
  "MAPFSMRVOBJECT",                                           /* 2139 */
  "MAPGWSUNDOOBJECT",                                         /* 2140 */
  "MAPIAMMODULE",                                             /* 2141 */
  "MAPIAMMOUDLE",                                             /* 2142 */
  "MAPMETADATAOBJECT",                                        /* 2143 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2144 */
  "McDbContainer2",                                           /* 2145 */
  "McDbMarker",                                               /* 2146 */
  "NAMEDAPPL",                                                /* 2147 */
  "NEWSTDPARTPARLIST",                                        /* 2148 */
  "NOTEPOSITION",                                             /* 2149 */
  "OBJCLONER",                                                /* 2150 */
  "PARAMMGR",                                                 /* 2151 */
  "PARAMSCOPE",                                               /* 2152 */
  "PILLAR",                                                   /* 2153 */
  "STDPART2D",                                                /* 2154 */
  "TCH_ARROW",                                                /* 2155 */
  "TCH_AXIS_LABEL",                                           /* 2156 */
  "TCH_BLOCK_INSERT",                                         /* 2157 */
  "TCH_COLUMN",                                               /* 2158 */
  "TCH_DBCONFIG",                                             /* 2159 */
  "TCH_DIMENSION2",                                           /* 2160 */
  "TCH_DRAWINGINDEX",                                         /* 2161 */
  "TCH_HANDRAIL",                                             /* 2162 */
  "TCH_LINESTAIR",                                            /* 2163 */
  "TCH_OPENING",                                              /* 2164 */
  "TCH_RECTSTAIR",                                            /* 2165 */
  "TCH_SLAB",                                                 /* 2166 */
  "TCH_SPACE",                                                /* 2167 */
  "TCH_TEXT",                                                 /* 2168 */
  "TCH_WALL",                                                 /* 2169 */
  "TGrupoPuntos",                                             /* 2170 */
  "VAACIMAGEINVENTORY",                                       /* 2171 */
  "VAACXREFPANELOBJECT",                                      /* 2172 */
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
  "ACDBASSOCBLENDSURFACEACTIONBODY",                          /* 560 */
  "ACDBASSOCCOMPOUNDACTIONPARAM",                             /* 561 */
  "ACDBASSOCDEPENDENCY",                                      /* 562 */
  "ACDBASSOCDIMDEPENDENCYBODY",                               /* 563 */
  "ACDBASSOCEDGEACTIONPARAM",                                 /* 564 */
  "ACDBASSOCEDGECHAMFERACTIONBODY",                           /* 565 */
  "ACDBASSOCEDGEFILLETACTIONBODY",                            /* 566 */
  "ACDBASSOCEXTENDSURFACEACTIONBODY",                         /* 567 */
  "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",                       /* 568 */
  "ACDBASSOCFACEACTIONPARAM",                                 /* 569 */
  "ACDBASSOCFILLETSURFACEACTIONBODY",                         /* 570 */
  "ACDBASSOCGEOMDEPENDENCY",                                  /* 571 */
  "ACDBASSOCLOFTEDSURFACEACTIONBODY",                         /* 572 */
  "ACDBASSOCMLEADERACTIONBODY",                               /* 573 */
  "ACDBASSOCNETWORK",                                         /* 574 */
  "ACDBASSOCNETWORKSURFACEACTIONBODY",                        /* 575 */
  "ACDBASSOCOBJECTACTIONPARAM",                               /* 576 */
  "ACDBASSOCOFFSETSURFACEACTIONBODY",                         /* 577 */
  "ACDBASSOCORDINATEDIMACTIONBODY",                           /* 578 */
  "ACDBASSOCOSNAPPOINTREFACTIONPARAM",                        /* 579 */
  "ACDBASSOCPATCHSURFACEACTIONBODY",                          /* 580 */
  "ACDBASSOCPATHACTIONPARAM",                                 /* 581 */
  "ACDBASSOCPERSSUBENTMANAGER",                               /* 582 */
  "ACDBASSOCPLANESURFACEACTIONBODY",                          /* 583 */
  "ACDBASSOCPOINTREFACTIONPARAM",                             /* 584 */
  "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",                    /* 585 */
  "ACDBASSOCREVOLVEDSURFACEACTIONBODY",                       /* 586 */
  "ACDBASSOCROTATEDDIMACTIONBODY",                            /* 587 */
  "ACDBASSOCSWEPTSURFACEACTIONBODY",                          /* 588 */
  "ACDBASSOCTRIMSURFACEACTIONBODY",                           /* 589 */
  "ACDBASSOCVALUEDEPENDENCY",                                 /* 590 */
  "ACDBASSOCVARIABLE",                                        /* 591 */
  "ACDBASSOCVERTEXACTIONPARAM",                               /* 592 */
  "BASEPOINTPARAMETERENTITY",                                 /* 593 */
  "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",                       /* 594 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 595 */
  "BLOCKALIGNMENTGRIP",                                       /* 596 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 597 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 598 */
  "BLOCKARRAYACTION",                                         /* 599 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 600 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 601 */
  "BLOCKFLIPACTION",                                          /* 602 */
  "BLOCKFLIPGRIP",                                            /* 603 */
  "BLOCKFLIPPARAMETER",                                       /* 604 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 605 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 606 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 607 */
  "BLOCKLINEARGRIP",                                          /* 608 */
  "BLOCKLINEARPARAMETER",                                     /* 609 */
  "BLOCKLOOKUPACTION",                                        /* 610 */
  "BLOCKLOOKUPGRIP",                                          /* 611 */
  "BLOCKLOOKUPPARAMETER",                                     /* 612 */
  "BLOCKMOVEACTION",                                          /* 613 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 614 */
  "BLOCKPOINTPARAMETER",                                      /* 615 */
  "BLOCKPOLARGRIP",                                           /* 616 */
  "BLOCKPOLARPARAMETER",                                      /* 617 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 618 */
  "BLOCKPROPERTIESTABLE",                                     /* 619 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 620 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 621 */
  "ACDB_BLOCKREPRESENTATION_DATA",                            /* 622 */
  "BLOCKROTATEACTION",                                        /* 623 */
  "BLOCKROTATIONGRIP",                                        /* 624 */
  "BLOCKROTATIONPARAMETER",                                   /* 625 */
  "BLOCKSCALEACTION",                                         /* 626 */
  "BLOCKSTRETCHACTION",                                       /* 627 */
  "BLOCKUSERPARAMETER",                                       /* 628 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 629 */
  "BLOCKVISIBILITYGRIP",                                      /* 630 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 631 */
  "BLOCKXYGRIP",                                              /* 632 */
  "BLOCKXYPARAMETER",                                         /* 633 */
  "CAMERA",                                                   /* 634 */
  "CELLSTYLEMAP",                                             /* 635 */
  "CONTEXTDATAMANAGER",                                       /* 636 */
  "CSACDOCUMENTOPTIONS",                                      /* 637 */
  "ACDBCURVEPATH",                                            /* 638 */
  "DATALINK",                                                 /* 639 */
  "DATATABLE",                                                /* 640 */
  "DBCOLOR",                                                  /* 641 */
  "ACDBDETAILVIEWSTYLE",                                      /* 642 */
  "DGNDEFINITION",                                            /* 643 */
  "DGNUNDERLAY",                                              /* 644 */
  "DICTIONARYVAR",                                            /* 645 */
  "ACDBDICTIONARYWDFLT",                                      /* 646 */
  "DIMASSOC",                                                 /* 647 */
  "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",                        /* 648 */
  "DWFDEFINITION",                                            /* 649 */
  "DWFUNDERLAY",                                              /* 650 */
  "ACDB_DYNAMICBLOCKPROXYNODE",                               /* 651 */
  "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",                  /* 652 */
  "ACAD_EVALUATION_GRAPH",                                    /* 653 */
  "EXTRUDEDSURFACE",                                          /* 654 */
  "ACDB_FCFOBJECTCONTEXTDATA_CLASS",                          /* 655 */
  "FIELD",                                                    /* 656 */
  "FIELDLIST",                                                /* 657 */
  "FLIPPARAMETERENTITY",                                      /* 658 */
  "FLIPACTIONENTITY",                                         /* 659 */
  "GEODATA",                                                  /* 660 */
  "GEOMAPIMAGE",                                              /* 661 */
  "POSITIONMARKER",                                           /* 662 */
  "GRADIENT_BACKGROUND",                                      /* 663 */
  "GROUND_PLANE_BACKGROUND",                                  /* 664 */
  "HELIX",                                                    /* 665 */
  "RAPIDRTRENDERENVIRONMENT",                                 /* 666 */
  "IDBUFFER",                                                 /* 667 */
  "IMAGE",                                                    /* 668 */
  "IMAGEDEF",                                                 /* 669 */
  "IMAGEDEF_REACTOR",                                         /* 670 */
  "IMAGE_BACKGROUND",                                         /* 671 */
  "IM_STATIC_MAN",                                            /* 672 */
  "INDEX",                                                    /* 673 */
  "LARGE_RADIAL_DIMENSION",                                   /* 674 */
  "LAYER_FILTER",                                             /* 675 */
  "LAYER_INDEX",                                              /* 676 */
  "LAYOUTPRINTCONFIG",                                        /* 677 */
  "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",                       /* 678 */
  "LIGHT",                                                    /* 679 */
  "LIGHTLIST",                                                /* 680 */
  "LINEARPARAMETERENTITY",                                    /* 681 */
  "LOFTEDSURFACE",                                            /* 682 */
  "MATERIAL",                                                 /* 683 */
  "MENTALRAYRENDERSETTINGS",                                  /* 684 */
  "MESH",                                                     /* 685 */
  "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",                      /* 686 */
  "MLEADERSTYLE",                                             /* 687 */
  "MOVEACTIONENTITY",                                         /* 688 */
  "ACDBMOTIONPATH",                                           /* 689 */
  "MPOLYGON",                                                 /* 690 */
  "ACDB_MTEXTATTRIBUTEOBJECTCONTEXTDATA_CLASS",               /* 691 */
  "ACDB_MTEXTOBJECTCONTEXTDATA_CLASS",                        /* 692 */
  "MULTILEADER",                                              /* 693 */
  "COORDINATION_MODEL",                                       /* 694 */
  "ACDBNAVISWORKSMODELDEF",                                   /* 695 */
  "NPOCOLLECTION",                                            /* 696 */
  "NURBSURFACE",                                              /* 697 */
  "OBJECT_PTR",                                               /* 698 */
  "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",                       /* 699 */
  "PARTIAL_VIEWING_INDEX",                                    /* 700 */
  "PDFDEFINITION",                                            /* 701 */
  "PDFUNDERLAY",                                              /* 702 */
  "ACDBPERSSUBENTMANAGER",                                    /* 703 */
  "PLANESURFACE",                                             /* 704 */
  "PLOTSETTINGS",                                             /* 705 */
  "POINTCLOUD",                                               /* 706 */
  "ACDBPOINTCLOUDCOLORMAP",                                   /* 707 */
  "POINTCLOUDDEF",                                            /* 708 */
  "POINTCLOUDDEFEX",                                          /* 709 */
  "POINTCLOUDDEF_REACTOR",                                    /* 710 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 711 */
  "POINTCLOUDEX",                                             /* 712 */
  "POINTPARAMETERENTITY",                                     /* 713 */
  "ACDBPOINTPATH",                                            /* 714 */
  "POLARGRIPENTITY",                                          /* 715 */
  "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",                      /* 716 */
  "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",                        /* 717 */
  "RAPIDRTRENDERSETTINGS",                                    /* 718 */
  "RASTERVARIABLES",                                          /* 719 */
  "RENDERENTRY",                                              /* 720 */
  "RENDERENVIRONMENT",                                        /* 721 */
  "RENDERGLOBAL",                                             /* 722 */
  "RENDERSETTINGS",                                           /* 723 */
  "REVOLVEDSURFACE",                                          /* 724 */
  "ROTATIONPARAMETERENTITY",                                  /* 725 */
  "ROTATEACTIONENTITY",                                       /* 726 */
  "RTEXT",                                                    /* 727 */
  "SCALE",                                                    /* 728 */
  "SCALEACTIONENTITY",                                        /* 729 */
  "SECTIONOBJECT",                                            /* 730 */
  "ACDBSECTIONVIEWSTYLE",                                     /* 731 */
  "SECTION_MANAGER",                                          /* 732 */
  "SECTION_SETTINGS",                                         /* 733 */
  "SKYLIGHT_BACKGROUND",                                      /* 734 */
  "SOLID_BACKGROUND",                                         /* 735 */
  "SORTENTSTABLE",                                            /* 736 */
  "SPATIAL_FILTER",                                           /* 737 */
  "SPATIAL_INDEX",                                            /* 738 */
  "STRETCHACTIONENTITY",                                      /* 739 */
  "SUN",                                                      /* 740 */
  "SUNSTUDY",                                                 /* 741 */
  "SWEPTSURFACE",                                             /* 742 */
  "SYSTEM_VAR_BASE",                                          /* 743 */
  "ACAD_TABLE",                                               /* 744 */
  "TABLECONTENT",                                             /* 745 */
  "TABLEGEOMETRY",                                            /* 746 */
  "TABLESTYLE",                                               /* 747 */
  "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",                         /* 748 */
  "TVDEVICEPROPERTIES",                                       /* 749 */
  "VISIBILITYGRIPENTITY",                                     /* 750 */
  "VISIBILITYPARAMETERENTITY",                                /* 751 */
  "VISUALSTYLE",                                              /* 752 */
  "WIPEOUT",                                                  /* 753 */
  "WIPEOUTVARIABLES",                                         /* 754 */
  "EXACXREFPANELOBJECT",                                      /* 755 */
  "XYPARAMETERENTITY",                                        /* 756 */
  "BREAKDATA",                                                /* 757 */
  "BREAKPOINTREF",                                            /* 758 */
  "FLIPGRIPENTITY",                                           /* 759 */
  "LINEARGRIPENTITY",                                         /* 760 */
  "ROTATIONGRIPENTITY",                                       /* 761 */
  "XYGRIPENTITY",                                             /* 762 */
  "3DLINE",                                                   /* 763 */
  "REPEAT",                                                   /* 764 */
  "ENDREP",                                                   /* 765 */
  "JUMP",                                                     /* 766 */
  "LOAD",                                                     /* 767 */
  "ABSHDRAWINGSETTINGS",                                      /* 768 */
  "ACAECUSTOBJ",                                              /* 769 */
  "ACAEEEMGROBJ",                                             /* 770 */
  "ACAMCOMP",                                                 /* 771 */
  "ACAMCOMPDEF",                                              /* 772 */
  "ACAMCOMPDEFMGR",                                           /* 773 */
  "ACAMCOMPENT",                                              /* 774 */
  "ACAMCOMPENTCLONE",                                         /* 775 */
  "ACAMCONTEXT",                                              /* 776 */
  "ACAMCONTEXTMODELER",                                       /* 777 */
  "ACMBOMSTANDARDANSI",                                       /* 778 */
  "ACMBOMSTANDARDBSI",                                        /* 779 */
  "ACMBOMSTANDARDCSN",                                        /* 780 */
  "ACMBOMSTANDARDDIN",                                        /* 781 */
  "ACMBOMSTANDARDGB",                                         /* 782 */
  "ACMBOMSTANDARDGOST",                                       /* 783 */
  "ACMBOMSTANDARDISO",                                        /* 784 */
  "ACMBOMSTANDARDJIS",                                        /* 785 */
  "ACAMGDIMSTD",                                              /* 786 */
  "ACAMGFILTERDAT",                                           /* 787 */
  "ACAMGFILTEREDHOLECHART",                                   /* 788 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 789 */
  "ACAMGHOLECHARTORIGIN",                                     /* 790 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 791 */
  "ACAMGHOLECHARTPOINT",                                      /* 792 */
  "ACAMGHOLECHARTSTDANSI",                                    /* 793 */
  "ACAMGHOLECHARTSTDBSI",                                     /* 794 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 795 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 796 */
  "ACAMGHOLECHARTSTDGB",                                      /* 797 */
  "ACAMGHOLECHARTSTDGOST",                                    /* 798 */
  "ACAMGHOLECHARTSTDISO",                                     /* 799 */
  "ACAMGHOLECHARTSTDJIS",                                     /* 800 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 801 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 802 */
  "ACAMGHOLECHARTSTDISO",                                     /* 803 */
  "ACAMGLAYSTD",                                              /* 804 */
  "ACAMGRCOMPDEF",                                            /* 805 */
  "ACAMGRCOMPDEFSET",                                         /* 806 */
  "ACAMGTITLESTD",                                            /* 807 */
  "ACAMMVDBACKUPOBJECT",                                      /* 808 */
  "ACAMPROJECT",                                              /* 809 */
  "ACAMSHAFTCOMPDEF",                                         /* 810 */
  "ACAMSTDPCOMPDEF",                                          /* 811 */
  "ACAMWBLOCKTEMPENTS",                                       /* 812 */
  "ACARRAYJIGENTITY",                                         /* 813 */
  "ACCMCONTEXT",                                              /* 814 */
  "ACDBCIRCARCRES",                                           /* 815 */
  "ACDBCYLINDERRES",                                          /* 816 */
  "ACDBDATTGTRES",                                            /* 817 */
  "ACDBDIMENSIONRES",                                         /* 818 */
  "ACDBELLIPSERES",                                           /* 819 */
  "ACDBENTITYCACHE",                                          /* 820 */
  "ACDBFCFRES",                                               /* 821 */
  "ACDBLINERES",                                              /* 822 */
  "ACDBNURBCURVERES",                                         /* 823 */
  "ACDBOPPOLYLINERES",                                        /* 824 */
  "ACDBPOINTRES",                                             /* 825 */
  "ACDBPOLYLINERES",                                          /* 826 */
  "ACDBRESOBJECT",                                            /* 827 */
  "ACDBSOLCIRCARCRES",                                        /* 828 */
  "ACDBSOLELLIPEDGERES",                                      /* 829 */
  "ACDBSOLLINEDGRES",                                         /* 830 */
  "ACDBSOLPLANERES",                                          /* 831 */
  "ACDBSOLSPLINEEDGERES",                                     /* 832 */
  "ACDBSTDPARTRES_ARC",                                       /* 833 */
  "ACDBSTDPARTRES_LINE",                                      /* 834 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 835 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 836 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 837 */
  "ACGREFACADMASTER",                                         /* 838 */
  "ACGREFMASTER",                                             /* 839 */
  "ACIMDBLSTATICVAR",                                         /* 840 */
  "ACIMINTSTATICVAR",                                         /* 841 */
  "ACIMINTSYSVAR",                                            /* 842 */
  "ACIMREALSYSVAR",                                           /* 843 */
  "ACIMSTATICVAR",                                            /* 844 */
  "ACIMSTRSTATICVAR",                                         /* 845 */
  "ACIMSTRSYSVAR",                                            /* 846 */
  "ACIMSYSVARMAN",                                            /* 847 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 848 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 849 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 850 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 851 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 852 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 853 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 854 */
  "ACMAPLEGENDDBOBJECT",                                      /* 855 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 856 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 857 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 858 */
  "ACMBALLOON",                                               /* 859 */
  "ACMBOM",                                                   /* 860 */
  "ACMBOMROW",                                                /* 861 */
  "ACMBOMROWSTRUCT",                                          /* 862 */
  "ACMBOMSTANDARDANSI",                                       /* 863 */
  "ACMBOMSTANDARDCSN",                                        /* 864 */
  "ACMBOMSTANDARDDIN",                                        /* 865 */
  "ACMBOMSTANDARDISO",                                        /* 866 */
  "ACMCENTERLINESTANDARDANSI",                                /* 867 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 868 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 869 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 870 */
  "ACMCENTERLINESTANDARDGB",                                  /* 871 */
  "ACMCENTERLINESTANDARDISO",                                 /* 872 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 873 */
  "ACMDATADICTIONARY",                                        /* 874 */
  "ACMDATAENTRY",                                             /* 875 */
  "ACMDATAENTRYBLOCK",                                        /* 876 */
  "ACMDATAENTRYPART",                                         /* 877 */
  "ACMDATUMID",                                               /* 878 */
  "ACMDATUMSTANDARDANSI",                                     /* 879 */
  "ACMDATUMSTANDARDBSI",                                      /* 880 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 881 */
  "ACMDATUMSTANDARDCSN",                                      /* 882 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 883 */
  "ACMDATUMSTANDARDDIN",                                      /* 884 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 885 */
  "ACMDATUMSTANDARDGB",                                       /* 886 */
  "ACMDATUMSTANDARDGOST",                                     /* 887 */
  "ACMDATUMSTANDARDISO",                                      /* 888 */
  "ACMDATUMSTANDARDISO2012",                                  /* 889 */
  "ACMDATUMSTANDARDJIS",                                      /* 890 */
  "ACMDATUMTARGET",                                           /* 891 */
  "ACMDETAILSTANDARDANSI",                                    /* 892 */
  "ACMDETAILSTANDARDBSI",                                     /* 893 */
  "ACMDETAILSTANDARDCSN",                                     /* 894 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 895 */
  "ACMDETAILSTANDARDDIN",                                     /* 896 */
  "ACMDETAILSTANDARDGB",                                      /* 897 */
  "ACMDETAILSTANDARDGOST",                                    /* 898 */
  "ACMDETAILSTANDARDISO",                                     /* 899 */
  "ACMDETAILSTANDARDJIS",                                     /* 900 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 901 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 902 */
  "ACMEDGRAPH",                                               /* 903 */
  "ACMEDGRNODE",                                              /* 904 */
  "ACMEDRAWINGMAN",                                           /* 905 */
  "ACMEVIEW",                                                 /* 906 */
  "ACME_DATABASE",                                            /* 907 */
  "ACME_DOCUMENT",                                            /* 908 */
  "ACMFCFRAME",                                               /* 909 */
  "ACMFCFSTANDARDANSI",                                       /* 910 */
  "ACMFCFSTANDARDANSI82",                                     /* 911 */
  "ACMFCFSTANDARDBSI",                                        /* 912 */
  "ACMFCFSTANDARDBSI2013",                                    /* 913 */
  "ACMFCFSTANDARDCSN",                                        /* 914 */
  "ACMFCFSTANDARDCSN2013",                                    /* 915 */
  "ACMFCFSTANDARDDIN",                                        /* 916 */
  "ACMFCFSTANDARDDIN2008",                                    /* 917 */
  "ACMFCFSTANDARDGB",                                         /* 918 */
  "ACMFCFSTANDARDGB2008",                                     /* 919 */
  "ACMFCFSTANDARDGOST",                                       /* 920 */
  "ACMFCFSTANDARDISO",                                        /* 921 */
  "ACMFCFSTANDARDISO2004",                                    /* 922 */
  "ACMFCFSTANDARDISO2012",                                    /* 923 */
  "ACMFCFSTANDARDJIS",                                        /* 924 */
  "ACMFCFSTANDARDJIS98",                                      /* 925 */
  "ACMFEATID",                                                /* 926 */
  "ACMIDSTANDARDANSI",                                        /* 927 */
  "ACMIDSTANDARDANSI82",                                      /* 928 */
  "ACMIDSTANDARDBSI",                                         /* 929 */
  "ACMIDSTANDARDBSI2013",                                     /* 930 */
  "ACMIDSTANDARDCSN",                                         /* 931 */
  "ACMIDSTANDARDCSN2013",                                     /* 932 */
  "ACMIDSTANDARDDIN",                                         /* 933 */
  "ACMIDSTANDARDDIN2008",                                     /* 934 */
  "ACMIDSTANDARDDIN2012",                                     /* 935 */
  "ACMIDSTANDARDGB",                                          /* 936 */
  "ACMIDSTANDARDGB2008",                                      /* 937 */
  "ACMIDSTANDARDGOST",                                        /* 938 */
  "ACMIDSTANDARDISO",                                         /* 939 */
  "ACMIDSTANDARDISO2004",                                     /* 940 */
  "ACMIDSTANDARDISO2012",                                     /* 941 */
  "ACMIDSTANDARDJIS",                                         /* 942 */
  "ACMIDSTANDARDJIS",                                         /* 943 */
  "ACMJOINT",                                                 /* 944 */
  "ACMJOINTSTANDARDGOST",                                     /* 945 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 946 */
  "ACMNOTESTANDARDANSI",                                      /* 947 */
  "ACMNOTESTANDARDBSI",                                       /* 948 */
  "ACMNOTESTANDARDCSN",                                       /* 949 */
  "ACMNOTESTANDARDDIN",                                       /* 950 */
  "ACMNOTESTANDARDGB",                                        /* 951 */
  "ACMNOTESTANDARDGOST",                                      /* 952 */
  "ACMNOTESTANDARDISO",                                       /* 953 */
  "ACMNOTESTANDARDJIS",                                       /* 954 */
  "ACMPARAMPROPMGR",                                          /* 955 */
  "ACMPARTLIST",                                              /* 956 */
  "ACMPARTREF",                                               /* 957 */
  "ACMPICKOBJ",                                               /* 958 */
  "ACMPPTEMPLATEMGR",                                         /* 959 */
  "ACMPPVIEWDATAFILER",                                       /* 960 */
  "ACMSECTIONSTANDARDANSI",                                   /* 961 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 962 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 963 */
  "ACMSECTIONSTANDARDDIN",                                    /* 964 */
  "ACMSECTIONSTANDARDISO",                                    /* 965 */
  "ACMSECTIONSTANDARDISO2001",                                /* 966 */
  "ACMSECTIONSTANDARDANSI",                                   /* 967 */
  "ACMSECTIONSTANDARDBSI",                                    /* 968 */
  "ACMSECTIONSTANDARDBSI2001",                                /* 969 */
  "ACMSECTIONSTANDARDCSN",                                    /* 970 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 971 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 972 */
  "ACMSECTIONSTANDARDDIN",                                    /* 973 */
  "ACMSECTIONSTANDARDGB",                                     /* 974 */
  "ACMSECTIONSTANDARDGB1998",                                 /* 975 */
  "ACMSECTIONSTANDARDGOST",                                   /* 976 */
  "ACMSECTIONSTANDARDISO",                                    /* 977 */
  "ACMSECTIONSTANDARDISO2001",                                /* 978 */
  "ACMSECTIONSTANDARDJIS",                                    /* 979 */
  "ACMSTANDARDANSI",                                          /* 980 */
  "ACMSTANDARDBSI",                                           /* 981 */
  "ACMSTANDARDCSN",                                           /* 982 */
  "ACMSTANDARDDIN",                                           /* 983 */
  "ACMSTANDARDGB",                                            /* 984 */
  "ACMSTANDARDGOST",                                          /* 985 */
  "ACMSTANDARDISO",                                           /* 986 */
  "ACMSTANDARDJIS",                                           /* 987 */
  "ACMSURFSTANDARDANSI",                                      /* 988 */
  "ACMSURFSTANDARDCSN",                                       /* 989 */
  "ACMSURFSTANDARDDIN",                                       /* 990 */
  "ACMSURFSTANDARDGB2006",                                    /* 991 */
  "ACMSURFSTANDARDISO",                                       /* 992 */
  "ACMSURFSTANDARDISO2002",                                   /* 993 */
  "ACMSURFSYM",                                               /* 994 */
  "ACMSURFSTANDARDANSI",                                      /* 995 */
  "ACMSURFSTANDARDBSI",                                       /* 996 */
  "ACMSURFSTANDARDBSI2002",                                   /* 997 */
  "ACMSURFSTANDARDCSN",                                       /* 998 */
  "ACMSURFSTANDARDDIN",                                       /* 999 */
  "ACMSURFSTANDARDDIN2002",                                   /* 1000 */
  "ACMSURFSTANDARDGB",                                        /* 1001 */
  "ACMSURFSTANDARDGOST",                                      /* 1002 */
  "ACMSURFSTANDARDGOST2002",                                  /* 1003 */
  "ACMSURFSTANDARDISO",                                       /* 1004 */
  "ACMSURFSTANDARDISO2002",                                   /* 1005 */
  "ACMSURFSTANDARDJIS",                                       /* 1006 */
  "ACMSURFSTANDARDJIS2003",                                   /* 1007 */
  "ACMTAPERSTANDARDANSI",                                     /* 1008 */
  "ACMTAPERSTANDARDBSI",                                      /* 1009 */
  "ACMTAPERSTANDARDCSN",                                      /* 1010 */
  "ACMTAPERSTANDARDDIN",                                      /* 1011 */
  "ACMTAPERSTANDARDGB",                                       /* 1012 */
  "ACMTAPERSTANDARDGOST",                                     /* 1013 */
  "ACMTAPERSTANDARDISO",                                      /* 1014 */
  "ACMTAPERSTANDARDJIS",                                      /* 1015 */
  "ACMTAPERSYM",                                              /* 1016 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1017 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1018 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1019 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1020 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1021 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1022 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1023 */
  "ACMWELDSTANDARDANSI",                                      /* 1024 */
  "ACMWELDSTANDARDBSI",                                       /* 1025 */
  "ACMWELDSTANDARDCSN",                                       /* 1026 */
  "ACMWELDSTANDARDDIN",                                       /* 1027 */
  "ACMWELDSTANDARDGB",                                        /* 1028 */
  "ACMWELDSTANDARDGOST",                                      /* 1029 */
  "ACMWELDSTANDARDISO",                                       /* 1030 */
  "ACMWELDSTANDARDJIS",                                       /* 1031 */
  "ACMWELDSTANDARDANSI",                                      /* 1032 */
  "ACMWELDSTANDARDCSN",                                       /* 1033 */
  "ACMWELDSTANDARDDIN",                                       /* 1034 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1035 */
  "ACMWELDSTANDARDISO",                                       /* 1036 */
  "ACMWELDSTANDARDISO2013",                                   /* 1037 */
  "ACMWELDSTANDARDISO2019",                                   /* 1038 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1039 */
  "ACMWELDSYM",                                               /* 1040 */
  "ACRFATTGENMGR",                                            /* 1041 */
  "ACRFINSADJ",                                               /* 1042 */
  "ACRFINSADJUSTERMGR",                                       /* 1043 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1044 */
  "ACRFOBJATTMGR",                                            /* 1045 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1046 */
  "AC_AM_2D_XREF_MGR",                                        /* 1047 */
  "AC_AM_BASIC_VIEW",                                         /* 1048 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1049 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1050 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1051 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1052 */
  "AC_AM_DETAIL_VIEW",                                        /* 1053 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1054 */
  "AC_AM_DIRTY_NODES",                                        /* 1055 */
  "AC_AM_HIDE_SITUATION",                                     /* 1056 */
  "AC_AM_MAPPER_CACHE",                                       /* 1057 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1058 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1059 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1060 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1061 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1062 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1063 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1064 */
  "ADAPPL",                                                   /* 1065 */
  "AECC_ALIGNMENT",                                           /* 1066 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1067 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1068 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1069 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1070 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1071 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1072 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1073 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1074 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1075 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1076 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1077 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1078 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1079 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1080 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1081 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1082 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1083 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1084 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1085 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1086 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1087 */
  "AECC_ANNOTATION",                                          /* 1088 */
  "AECC_APPURTENANCE",                                        /* 1089 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1090 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1091 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1092 */
  "AECC_ASSEMBLY",                                            /* 1093 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1094 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1095 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1096 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1097 */
  "AECC_BAND_STYLE",                                          /* 1098 */
  "AECC_BAND_STYLE_SET",                                      /* 1099 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1100 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1101 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1102 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1103 */
  "AECC_CATCHMENT_STYLE",                                     /* 1104 */
  "AECC_CIVILBASESTATE",                                      /* 1105 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1106 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1107 */
  "AECC_CLASS_NODE",                                          /* 1108 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1109 */
  "AECC_COGO_POINT",                                          /* 1110 */
  "AECC_CONTOUR",                                             /* 1111 */
  "AECC_CONTOURVIEW",                                         /* 1112 */
  "AECC_CONTOUR_STYLE",                                       /* 1113 */
  "AECC_CORRIDOR",                                            /* 1114 */
  "AECC_CORRIDOR_STYLE",                                      /* 1115 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1116 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1117 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1118 */
  "AECC_CURVE_TABLE",                                         /* 1119 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1120 */
  "AECC_DB_CFDBDATA",                                         /* 1121 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1122 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1123 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1124 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1125 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1126 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1127 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1128 */
  "AECC_DICT_RECORD",                                         /* 1129 */
  "AECC_DISP_REP",                                            /* 1130 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1131 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1132 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1133 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1134 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1135 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1136 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1137 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1138 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1139 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1140 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1141 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1142 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1143 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1144 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1145 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1146 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1147 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1148 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1149 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1150 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1151 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1152 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1153 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1154 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1155 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1156 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1157 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1158 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1159 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1160 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1161 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1162 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1163 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1164 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1165 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1166 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1167 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1168 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1169 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1170 */
  "AECC_DISP_REP_FACE",                                       /* 1171 */
  "AECC_DISP_REP_FEATURE",                                    /* 1172 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1173 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1174 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1175 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1176 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1177 */
  "AECC_DISP_REP_FITTING",                                    /* 1178 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1179 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1180 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1181 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1182 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1183 */
  "AECC_DISP_REP_GRADING",                                    /* 1184 */
  "AECC_DISP_REP_GRAPH",                                      /* 1185 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1186 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1187 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1188 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1189 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1190 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1191 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1192 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1193 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1194 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1195 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1196 */
  "AECC_DISP_REP_LABELING",                                   /* 1197 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1198 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1199 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1200 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1201 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1202 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1203 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1204 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1205 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1206 */
  "AECC_DISP_REP_NETWORK",                                    /* 1207 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1208 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1209 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1210 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1211 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1212 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1213 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1214 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1215 */
  "AECC_DISP_REP_PIPE",                                       /* 1216 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1217 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1218 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1219 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1220 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1221 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1222 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1223 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1224 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1225 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1226 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1227 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1228 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1229 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1230 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1231 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1232 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1233 */
  "AECC_DISP_REP_PROFILE",                                    /* 1234 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1235 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1236 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1237 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1238 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1239 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1240 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1241 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1242 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1243 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1244 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1245 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1246 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1247 */
  "AECC_DISP_REP_SECTION",                                    /* 1248 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1249 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1250 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1251 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1252 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1253 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1254 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1255 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1256 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1257 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1258 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1259 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1260 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1261 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1262 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1263 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1264 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1265 */
  "AECC_DISP_REP_SHEET",                                      /* 1266 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1267 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1268 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1269 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1270 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1271 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1272 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1273 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1274 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1275 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1276 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1277 */
  "AECC_DISP_REP_SURFACE",                                    /* 1278 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1279 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1280 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1281 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1282 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1283 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1284 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1285 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1286 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1287 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1288 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1289 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1290 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1291 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1292 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1293 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1294 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1295 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1296 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1297 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1298 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1299 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1300 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1301 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1302 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1303 */
  "AECC_ENTITY",                                              /* 1304 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1305 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1306 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1307 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1308 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1309 */
  "AECC_FCCL_INFOS",                                          /* 1310 */
  "AECC_FEATURE",                                             /* 1311 */
  "AECC_FEATURELINE_STYLE",                                   /* 1312 */
  "AECC_FEATURE_LABEL",                                       /* 1313 */
  "AECC_FEATURE_LINE",                                        /* 1314 */
  "AECC_FEATURE_STYLE",                                       /* 1315 */
  "AECC_FITTING",                                             /* 1316 */
  "AECC_FITTING_LABEL",                                       /* 1317 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1318 */
  "AECC_FITTING_STYLE",                                       /* 1319 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1320 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1321 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1322 */
  "AECC_GEO",                                                 /* 1323 */
  "AECC_GEO_AEC",                                             /* 1324 */
  "AECC_GRADEVIEW",                                           /* 1325 */
  "AECC_GRADING",                                             /* 1326 */
  "AECC_GRADING_CRITERIA",                                    /* 1327 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1328 */
  "AECC_GRADING_GROUP",                                       /* 1329 */
  "AECC_GRADING_STYLE",                                       /* 1330 */
  "AECC_GRAPH",                                               /* 1331 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1332 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1333 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1334 */
  "AECC_GRAPH_STYLE",                                         /* 1335 */
  "AECC_GRID_SURFACE",                                        /* 1336 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1337 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1338 */
  "AECC_INTERFERENCE",                                        /* 1339 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1340 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1341 */
  "AECC_INTERSECTION",                                        /* 1342 */
  "AECC_INTERSECTION_BASE",                                   /* 1343 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1344 */
  "AECC_INTERSECTION_STYLE",                                  /* 1345 */
  "AECC_LABEL",                                               /* 1346 */
  "AECC_LABELING",                                            /* 1347 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1348 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1349 */
  "AECC_LABEL_NODE",                                          /* 1350 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1351 */
  "AECC_LABEL_STYLE",                                         /* 1352 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1353 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1354 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1355 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1356 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1357 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1358 */
  "AECC_LEGEND_TABLE",                                        /* 1359 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1360 */
  "AECC_LINE_TABLE",                                          /* 1361 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1362 */
  "AECC_MAPCHECK",                                            /* 1363 */
  "AECC_MARKER_STYLE",                                        /* 1364 */
  "AECC_MASSHAULLINE",                                        /* 1365 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1366 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1367 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1368 */
  "AECC_MATCHLINE",                                           /* 1369 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1370 */
  "AECC_MATCHLINE_STYLE",                                     /* 1371 */
  "AECC_MATERIAL_STYLE",                                      /* 1372 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1373 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1374 */
  "AECC_NETWORK",                                             /* 1375 */
  "AECC_NETWORK_BASE",                                        /* 1376 */
  "AECC_NETWORK_PART",                                        /* 1377 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1378 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1379 */
  "AECC_NETWORK_PART_DEF",                                    /* 1380 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1381 */
  "AECC_NETWORK_PART_LIST",                                   /* 1382 */
  "AECC_NETWORK_PART_RULES",                                  /* 1383 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1384 */
  "AECC_NETWORK_RULE",                                        /* 1385 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1386 */
  "AECC_OBJECT",                                              /* 1387 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1388 */
  "AECC_PARCEL",                                              /* 1389 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1390 */
  "AECC_PARCEL_NODE",                                         /* 1391 */
  "AECC_PARCEL_SEGMENT",                                      /* 1392 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1393 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1394 */
  "AECC_PARCEL_STYLE",                                        /* 1395 */
  "AECC_PARCEL_TABLE",                                        /* 1396 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1397 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1398 */
  "AECC_PART_SECTION_LABEL",                                  /* 1399 */
  "AECC_PART_SIZE_FILTER",                                    /* 1400 */
  "AECC_PIPE",                                                /* 1401 */
  "AECC_PIPE_LABEL",                                          /* 1402 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1403 */
  "AECC_PIPE_RULES",                                          /* 1404 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1405 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1406 */
  "AECC_PIPE_STYLE",                                          /* 1407 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1408 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1409 */
  "AECC_PLANPROD",                                            /* 1410 */
  "AECC_POINT",                                               /* 1411 */
  "AECC_POINTCLOUD_DATA",                                     /* 1412 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1413 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1414 */
  "AECC_POINTVIEW",                                           /* 1415 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1416 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1417 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1418 */
  "AECC_POINT_GROUP",                                         /* 1419 */
  "AECC_POINT_GROUP_NODE",                                    /* 1420 */
  "AECC_POINT_NODE",                                          /* 1421 */
  "AECC_POINT_PG",                                            /* 1422 */
  "AECC_POINT_STYLE",                                         /* 1423 */
  "AECC_POINT_TABLE",                                         /* 1424 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1425 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1426 */
  "AECC_PRESSUREPIPE",                                        /* 1427 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1428 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1429 */
  "AECC_PRESSURE_PART",                                       /* 1430 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1431 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1432 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1433 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1434 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1435 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1436 */
  "AECC_PROFILE",                                             /* 1437 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1438 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1439 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1440 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1441 */
  "AECC_PROFILE_CROSSING",                                    /* 1442 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1443 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1444 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1445 */
  "AECC_PROFILE_PROJECTION",                                  /* 1446 */
  "AECC_PROFILE_STYLE",                                       /* 1447 */
  "AECC_PROFILE_VIEW",                                        /* 1448 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1449 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1450 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1451 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1452 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1453 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1454 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1455 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1456 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1457 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1458 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1459 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1460 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1461 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1462 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1463 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1464 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1465 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1466 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1467 */
  "AECC_QUERY_STATEMENT",                                     /* 1468 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1469 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1470 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1471 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1472 */
  "AECC_ROADWAYSTATE",                                        /* 1473 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1474 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1475 */
  "AECC_RUNTIMESTATE",                                        /* 1476 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1477 */
  "AECC_SAMPLE_LINE",                                         /* 1478 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1479 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1480 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1481 */
  "AECC_SECTION",                                             /* 1482 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1483 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1484 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1485 */
  "AECC_SECTION_CORRIDOR",                                    /* 1486 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1487 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1488 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1489 */
  "AECC_SECTION_LABEL_SET",                                   /* 1490 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1491 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1492 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1493 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1494 */
  "AECC_SECTION_PROJECTION",                                  /* 1495 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1496 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1497 */
  "AECC_SECTION_STYLE",                                       /* 1498 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1499 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1500 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1501 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1502 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1503 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1504 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1505 */
  "AECC_SETTINGS_NODE",                                       /* 1506 */
  "AECC_SHEET",                                               /* 1507 */
  "AECC_SHEET_STYLE",                                         /* 1508 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1509 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1510 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1511 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1512 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1513 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1514 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1515 */
  "AECC_STRUCTURE",                                           /* 1516 */
  "AECC_STRUCTURE_LABEL",                                     /* 1517 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1518 */
  "AECC_STRUCTURE_RULES",                                     /* 1519 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1520 */
  "AECC_STUCTURE_STYLE",                                      /* 1521 */
  "AECC_STYLE",                                               /* 1522 */
  "AECC_SUBASSEMBLY",                                         /* 1523 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1524 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1525 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1526 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1527 */
  "AECC_SURFACE",                                             /* 1528 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1529 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1530 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1531 */
  "AECC_SURFACE_STYLE",                                       /* 1532 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1533 */
  "AECC_SVFIGURE",                                            /* 1534 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1535 */
  "AECC_SVFIGURE_STYLE",                                      /* 1536 */
  "AECC_SVNETWORK",                                           /* 1537 */
  "AECC_SVNETWORK_STYLE",                                     /* 1538 */
  "AECC_TABLE",                                               /* 1539 */
  "AECC_TABLE_STYLE",                                         /* 1540 */
  "AECC_TAG_MANAGER",                                         /* 1541 */
  "AECC_TIN_SURFACE",                                         /* 1542 */
  "AECC_TREE_NODE",                                           /* 1543 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1544 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1545 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1546 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1547 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1548 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1549 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1550 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1551 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1552 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1553 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1554 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1555 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1556 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1557 */
  "AECC_VIEWFRAME",                                           /* 1558 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1559 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1560 */
  "AECC_VIEWPORT_NODE",                                       /* 1561 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1562 */
  "AECC_XTREE_NODE",                                          /* 1563 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1564 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1565 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1566 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1567 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1568 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1569 */
  "AECS_DISP_REP_MEMBER",                                     /* 1570 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1571 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1572 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1573 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1574 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1575 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1576 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1577 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1578 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1579 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1580 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1581 */
  "AECS_MEMBER",                                              /* 1582 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1583 */
  "AECS_MEMBER_STYLE",                                        /* 1584 */
  "AEC_2DSECTION_STYLE",                                      /* 1585 */
  "AEC_2D_SECTION",                                           /* 1586 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1587 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1588 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1589 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1590 */
  "AEC_AECDBAREASTYLE",                                       /* 1591 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1592 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1593 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1594 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1595 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1596 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1597 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1598 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1599 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1600 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1601 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1602 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1603 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1604 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1605 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1606 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1607 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1608 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1609 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1610 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1611 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1612 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1613 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1614 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1615 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1616 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1617 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1618 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1619 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1620 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1621 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1622 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1623 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1624 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1625 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1626 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1627 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1628 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1629 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1630 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1631 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1632 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1633 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1634 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1635 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1636 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1637 */
  "AEC_AECDBZONEDEF",                                         /* 1638 */
  "AEC_AECDBZONESTYLE",                                       /* 1639 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1640 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1641 */
  "AEC_ANCHOR",                                               /* 1642 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1643 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1644 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1645 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1646 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1647 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1648 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1649 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1650 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1651 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1652 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1653 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1654 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1655 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1656 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1657 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1658 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1659 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1660 */
  "AEC_ANCHOR_RAILING",                                       /* 1661 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1662 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1663 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1664 */
  "AEC_ANCHOR_TO_REF",                                        /* 1665 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1666 */
  "AEC_AREA",                                                 /* 1667 */
  "AEC_AREAGROUP",                                            /* 1668 */
  "AEC_BDG_ELEVLINE",                                         /* 1669 */
  "AEC_BDG_SECTION",                                          /* 1670 */
  "AEC_BDG_SECTIONLINE",                                      /* 1671 */
  "AEC_BLOCK_REF",                                            /* 1672 */
  "AEC_BLOCK_REF_PATH",                                       /* 1673 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1674 */
  "AEC_CAMERA",                                               /* 1675 */
  "AEC_CEILING_GRID",                                         /* 1676 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1677 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1678 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1679 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1680 */
  "AEC_CLIP_VOLUME",                                          /* 1681 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1682 */
  "AEC_COLUMN_GRID",                                          /* 1683 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1684 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1685 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1686 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1687 */
  "AEC_CVSECTIONVIEW",                                        /* 1688 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1689 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1690 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1691 */
  "AEC_DC_CONTENT",                                           /* 1692 */
  "AEC_DICT_RECORD",                                          /* 1693 */
  "AEC_DIMENSION_GROUP",                                      /* 1694 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1695 */
  "AEC_DIM_STYLE",                                            /* 1696 */
  "AEC_DISPLAYTHEME",                                         /* 1697 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1698 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1699 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1700 */
  "AEC_DISP_PROPS",                                           /* 1701 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1702 */
  "AEC_DISP_PROPS_AREA",                                      /* 1703 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1704 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1705 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1706 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1707 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1708 */
  "AEC_DISP_PROPS_DIM",                                       /* 1709 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1710 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1711 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1712 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1713 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1714 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1715 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1716 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1717 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1718 */
  "AEC_DISP_PROPS_ENT",                                       /* 1719 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1720 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1721 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1722 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1723 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1724 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1725 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1726 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1727 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1728 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1729 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1730 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1731 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1732 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1733 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1734 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1735 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1736 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1737 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1738 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1739 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1740 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1741 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1742 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1743 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1744 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1745 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1746 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1747 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1748 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1749 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1750 */
  "AEC_DISP_PROPS_WALL",                                      /* 1751 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1752 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1753 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1754 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1755 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1756 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1757 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1758 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1759 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1760 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1761 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1762 */
  "AEC_DISP_REP",                                             /* 1763 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1764 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1765 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1766 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1767 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1768 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1769 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1770 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1771 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1772 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1773 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1774 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1775 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1776 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1777 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1778 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1779 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1780 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1781 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1782 */
  "AEC_DISP_REP_AREA",                                        /* 1783 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1784 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1785 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1786 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1787 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1788 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1789 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1790 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1791 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1792 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1793 */
  "AEC_DISP_REP_CAMERA",                                      /* 1794 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1795 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1796 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1797 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1798 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1799 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1800 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1801 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1802 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1803 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1804 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1805 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1806 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1807 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1808 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1809 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1810 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1811 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1812 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1813 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1814 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1815 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1816 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1817 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1818 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1819 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1820 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1821 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1822 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1823 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1824 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1825 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1826 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1827 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1828 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1829 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1830 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1831 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1832 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1833 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1834 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1835 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1836 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1837 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1838 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1839 */
  "AEC_DISP_REP_CONFIG",                                      /* 1840 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1841 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1842 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1843 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1844 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1845 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1846 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1847 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1848 */
  "AEC_DISP_REP_DOOR",                                        /* 1849 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1850 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1851 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1852 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1853 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1854 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1855 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1856 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1857 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1858 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1859 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1860 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1861 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1862 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1863 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1864 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1865 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1866 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1867 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1868 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1869 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1870 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1871 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1872 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1873 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1874 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1875 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1876 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1877 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1878 */
  "AEC_DISP_REP_OPENING",                                     /* 1879 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1880 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1881 */
  "AEC_DISP_REP_POLYGON",                                     /* 1882 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1883 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1884 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1885 */
  "AEC_DISP_REP_RAILING",                                     /* 1886 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1887 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1888 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1889 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1890 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1891 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1892 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1893 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1894 */
  "AEC_DISP_REP_ROOF",                                        /* 1895 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1896 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1897 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1898 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1899 */
  "AEC_DISP_REP_SET",                                         /* 1900 */
  "AEC_DISP_REP_SLAB",                                        /* 1901 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1902 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1903 */
  "AEC_DISP_REP_SLICE",                                       /* 1904 */
  "AEC_DISP_REP_SPACE",                                       /* 1905 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1906 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1907 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1908 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1909 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1910 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1911 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1912 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1913 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1914 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1915 */
  "AEC_DISP_REP_STAIR",                                       /* 1916 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1917 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1918 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1919 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1920 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1921 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1922 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1923 */
  "AEC_DISP_REP_WALL",                                        /* 1924 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1925 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1926 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1927 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1928 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1929 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1930 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1931 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1932 */
  "AEC_DISP_REP_WINDOW",                                      /* 1933 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1934 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1935 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1936 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1937 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1938 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1939 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 1940 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 1941 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 1942 */
  "AEC_DISP_REP_ZONE",                                        /* 1943 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 1944 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 1945 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 1946 */
  "AEC_DISPREPWALLXSECTION",                                  /* 1947 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 1948 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 1949 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 1950 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 1951 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 1952 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 1953 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 1954 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 1955 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 1956 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 1957 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 1958 */
  "AEC_DOOR",                                                 /* 1959 */
  "AEC_DOOR_STYLE",                                           /* 1960 */
  "AEC_ENDCAP_STYLE",                                         /* 1961 */
  "AEC_ENTITY",                                               /* 1962 */
  "AEC_ENT_REF",                                              /* 1963 */
  "AEC_FRAME_DEF",                                            /* 1964 */
  "AEC_GEO",                                                  /* 1965 */
  "AEC_GRID_ASSEMBLY",                                        /* 1966 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 1967 */
  "AEC_LAYERKEY_STYLE",                                       /* 1968 */
  "AEC_LAYOUT_CURVE",                                         /* 1969 */
  "AEC_LAYOUT_GRID2D",                                        /* 1970 */
  "AEC_LAYOUT_GRID3D",                                        /* 1971 */
  "AEC_LAYOUT_TOOL",                                          /* 1972 */
  "AEC_LIST_DEF",                                             /* 1973 */
  "AEC_LIST_DEF",                                             /* 1974 */
  "AEC_MASKBLOCK_DEF",                                        /* 1975 */
  "AEC_MASKBLOCK_REF",                                        /* 1976 */
  "AEC_MASS_ELEM",                                            /* 1977 */
  "AEC_MASS_ELEM_STYLE",                                      /* 1978 */
  "AEC_MASS_GROUP",                                           /* 1979 */
  "AEC_MATERIAL_DEF",                                         /* 1980 */
  "AEC_MVBLOCK_DEF",                                          /* 1981 */
  "AEC_MVBLOCK_REF",                                          /* 1982 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 1983 */
  "AEC_OBJECT",                                               /* 1984 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 1985 */
  "AEC_OPENFILLER",                                           /* 1986 */
  "AEC_OPENING",                                              /* 1987 */
  "AEC_OPENINGBASE",                                          /* 1988 */
  "AEC_POINT",                                                /* 1989 */
  "AEC_POLYGON",                                              /* 1990 */
  "AEC_POLYGON_STYLE",                                        /* 1991 */
  "AEC_PROFILE_DEF",                                          /* 1992 */
  "AEC_PROPERTY_SET_DEF",                                     /* 1993 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 1994 */
  "AEC_RAILING",                                              /* 1995 */
  "AEC_RAILING_STYLE",                                        /* 1996 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 1997 */
  "AEC_REF_DOC",                                              /* 1998 */
  "AEC_ROOF",                                                 /* 1999 */
  "AEC_ROOFSLAB",                                             /* 2000 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2001 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2002 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2003 */
  "AEC_SCHEDULE_TABLE",                                       /* 2004 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2005 */
  "AEC_SLAB",                                                 /* 2006 */
  "AEC_SLABBASE",                                             /* 2007 */
  "AEC_SLABEDGE_STYLE",                                       /* 2008 */
  "AEC_SLAB_STYLE",                                           /* 2009 */
  "AEC_SLICE",                                                /* 2010 */
  "AEC_SPACE",                                                /* 2011 */
  "AEC_SPACE_BOUNDARY",                                       /* 2012 */
  "AEC_SPACE_STYLES",                                         /* 2013 */
  "AEC_STAIR",                                                /* 2014 */
  "AEC_STAIR_STYLE",                                          /* 2015 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2016 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2017 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2018 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2019 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2020 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2021 */
  "AEC_TEXT_NOTE",                                            /* 2022 */
  "AEC_VARS",                                                 /* 2023 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2024 */
  "AEC_VARS_ARCHBASE",                                        /* 2025 */
  "AEC_VARS_DWG_SETUP",                                       /* 2026 */
  "AEC_VARS_MUNICH",                                          /* 2027 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2028 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2029 */
  "AEC_WALL",                                                 /* 2030 */
  "AEC_WALLMOD_STYLE",                                        /* 2031 */
  "AEC_WALL_STYLE",                                           /* 2032 */
  "AEC_WINDOW",                                               /* 2033 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2034 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2035 */
  "AEC_WINDOW_STYLE",                                         /* 2036 */
  "AEC_ZONE",                                                 /* 2037 */
  "ALIGNMENTGRIPENTITY",                                      /* 2038 */
  "AMCONTEXTMGR",                                             /* 2039 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2040 */
  "AMDTADMENUSTATE",                                          /* 2041 */
  "AMDTAMMENUSTATE",                                          /* 2042 */
  "AMDTANNOTATIONLABEL",                                      /* 2043 */
  "AMDTBROWSERDBTAB",                                         /* 2044 */
  "AMDTDETAILSYM",                                            /* 2045 */
  "AMDTDETAILSYMLABEL",                                       /* 2046 */
  "AMDTDMMENUSTATE",                                          /* 2047 */
  "AMDTEDGELIBOBJECT",                                        /* 2048 */
  "AMDTEDGELIBRARY",                                          /* 2049 */
  "AMDTEDGESTANDARDDIN",                                      /* 2050 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2051 */
  "AMDTEDGESTANDARDGB",                                       /* 2052 */
  "AMDTEDGESTANDARDGOST",                                     /* 2053 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2054 */
  "AMDTEDGESTANDARDISO",                                      /* 2055 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2056 */
  "AMDTEDGESTANDARDJIS",                                      /* 2057 */
  "AMDTEDGESYM",                                              /* 2058 */
  "AMDTFCFLIBOBJECT",                                         /* 2059 */
  "AMDTFCFLIBRARY",                                           /* 2060 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2061 */
  "AMDTGROUPOBJECT",                                          /* 2062 */
  "AMDTINTERNALREACTOR",                                      /* 2063 */
  "AMDTITEMFILTER",                                           /* 2064 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2065 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2066 */
  "AMDTITEMFILTERPARTS",                                      /* 2067 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2068 */
  "AMDTJOINTLIBOBJECT",                                       /* 2069 */
  "AMDTJOINTLIBRARY",                                         /* 2070 */
  "AMDTMCOMMENUSTATE",                                        /* 2071 */
  "AMDTMENUSTATEMGR",                                         /* 2072 */
  "AMDTNAMEDATTR",                                            /* 2073 */
  "AMDTNOTE",                                                 /* 2074 */
  "AMDTNOTETEMPLATEDB",                                       /* 2075 */
  "AMDTRANGEFLTR",                                            /* 2076 */
  "AMDTSECTIONSYM",                                           /* 2077 */
  "AMDTSECTIONSYMLABEL",                                      /* 2078 */
  "AMDTSHEETFLTR",                                            /* 2079 */
  "AMDTSURFPROCESS",                                          /* 2080 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2081 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2082 */
  "AMDTSYSATTR",                                              /* 2083 */
  "AMDTVIEWFLTR",                                             /* 2084 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2085 */
  "AMDTWELDINGLIBRARY",                                       /* 2086 */
  "AMGCAMSYMDIAGRAM",                                         /* 2087 */
  "AMGCAMSYMFLATCAM",                                         /* 2088 */
  "AMGCAMSYMFOLLOWER",                                        /* 2089 */
  "AMGCAMSYMTABLE",                                           /* 2090 */
  "AMGOBJPROPCFG",                                            /* 2091 */
  "AMGSETTINGSOBJ",                                           /* 2092 */
  "AMIMASTER",                                                /* 2093 */
  "AM_ADCIRCTRLINE",                                          /* 2094 */
  "AM_ADLINCTRLINE",                                          /* 2095 */
  "AM_BASE_VIEW",                                             /* 2096 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2097 */
  "AM_CLDFLTS",                                               /* 2098 */
  "AM_DRAWING_MGR",                                           /* 2099 */
  "AM_DWGMGR_NAME",                                           /* 2100 */
  "AM_DWG_DOCUMENT",                                          /* 2101 */
  "AM_DWG_SHEET",                                             /* 2102 */
  "AM_DWG_VIEWPORT",                                          /* 2103 */
  "AM_GREF_AXIS",                                             /* 2104 */
  "AM_GREF_PLANE",                                            /* 2105 */
  "AM_ORTHO_VIEW",                                            /* 2106 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2107 */
  "AM_VIEWDIMDIAMETER",                                       /* 2108 */
  "AM_VIEWDIMLINEAR",                                         /* 2109 */
  "AM_VIEWDIMPARMAP",                                         /* 2110 */
  "BINRECORD",                                                /* 2111 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2112 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2113 */
  "CATALOGSTATE",                                             /* 2114 */
  "CBROWSERAPPOBJECT",                                        /* 2115 */
  "DEPMGR",                                                   /* 2116 */
  "DMBASEELEMENT",                                            /* 2117 */
  "DMDEFAULTSTYLE",                                           /* 2118 */
  "DMLEGEND",                                                 /* 2119 */
  "DMMAP",                                                    /* 2120 */
  "DMMAPMANAGER",                                             /* 2121 */
  "DMSTYLECATEGORY",                                          /* 2122 */
  "DMSTYLELIBRARY",                                           /* 2123 */
  "DMSTYLEREFERENCE",                                         /* 2124 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2125 */
  "DMSURROGATESTYLESETS",                                     /* 2126 */
  "DM_PLACEHOLDER",                                           /* 2127 */
  "EXACTERMXREFMAP",                                          /* 2128 */
  "EXACXREFPANELOBJECT",                                      /* 2129 */
  "EXPO_NOTIFYBLOCK",                                         /* 2130 */
  "EXPO_NOTIFYHALL",                                          /* 2131 */
  "EXPO_NOTIFYPILLAR",                                        /* 2132 */
  "EXPO_NOTIFYSTAND",                                         /* 2133 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2134 */
  "GSMANAGER",                                                /* 2135 */
  "IRD_DSC_DICT",                                             /* 2136 */
  "IRD_DSC_RECORD",                                           /* 2137 */
  "IRD_OBJ_RECORD",                                           /* 2138 */
  "MAPFSMRVOBJECT",                                           /* 2139 */
  "MAPGWSUNDOOBJECT",                                         /* 2140 */
  "MAPIAMMOUDLE",                                             /* 2141 */
  "MAPIAMMOUDLE",                                             /* 2142 */
  "MAPMETADATAOBJECT",                                        /* 2143 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2144 */
  "McDbContainer2",                                           /* 2145 */
  "McDbMarker",                                               /* 2146 */
  "NAMEDAPPL",                                                /* 2147 */
  "NEWSTDPARTPARLIST",                                        /* 2148 */
  "NOTEPOSITION",                                             /* 2149 */
  "OBJCLONER",                                                /* 2150 */
  "PARAMMGR",                                                 /* 2151 */
  "PARAMSCOPE",                                               /* 2152 */
  "PILLAR",                                                   /* 2153 */
  "STDPART2D",                                                /* 2154 */
  "TCH_ARROW",                                                /* 2155 */
  "TCH_AXIS_LABEL",                                           /* 2156 */
  "TCH_BLOCK_INSERT",                                         /* 2157 */
  "TCH_COLUMN",                                               /* 2158 */
  "TCH_DBCONFIG",                                             /* 2159 */
  "TCH_DIMENSION2",                                           /* 2160 */
  "TCH_DRAWINGINDEX",                                         /* 2161 */
  "TCH_HANDRAIL",                                             /* 2162 */
  "TCH_LINESTAIR",                                            /* 2163 */
  "TCH_OPENING",                                              /* 2164 */
  "TCH_RECTSTAIR",                                            /* 2165 */
  "TCH_SLAB",                                                 /* 2166 */
  "TCH_SPACE",                                                /* 2167 */
  "TCH_TEXT",                                                 /* 2168 */
  "TCH_WALL",                                                 /* 2169 */
  "TGrupoPuntos",                                             /* 2170 */
  "VAACIMAGEINVENTORY",                                       /* 2171 */
  "VAACXREFPANELOBJECT",                                      /* 2172 */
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
