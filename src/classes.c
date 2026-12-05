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
  "ACSH_SWEEP_CLASS",                                         /* 535 */
  "ACSH_TORUS_CLASS",                                         /* 536 */
  "ACSH_WEDGE_CLASS",                                         /* 537 */
  "ALDIMOBJECTCONTEXTDATA",                                   /* 538 */
  "ALIGNMENTPARAMETERENTITY",                                 /* 539 */
  "AM_VIEW_DISPLAY",                                          /* 540 */
  "AM_VIEW_SELECT_FILTER",                                    /* 541 */
  "AM_VWNOTEADAPTER",                                         /* 542 */
  "ANGDIMOBJECTCONTEXTDATA",                                  /* 543 */
  "ANNOTSCALEOBJECTCONTEXTDATA",                              /* 544 */
  "ARCALIGNEDTEXT",                                           /* 545 */
  "ARC_DIMENSION",                                            /* 546 */
  "ASSOC2DCONSTRAINTGROUP",                                   /* 547 */
  "ASSOC3POINTANGULARDIMACTIONBODY",                          /* 548 */
  "ASSOCACTION",                                              /* 549 */
  "ASSOCACTIONPARAM",                                         /* 550 */
  "ASSOCALIGNEDDIMACTIONBODY",                                /* 551 */
  "ASSOCARRAYACTIONBODY",                                     /* 552 */
  "ASSOCARRAYMODIFYACTIONBODY",                               /* 553 */
  "ASSOCARRAYMODIFYPARAMETERS",                               /* 554 */
  "ASSOCARRAYPATHPARAMETERS",                                 /* 555 */
  "ASSOCARRAYPOLARPARAMETERS",                                /* 556 */
  "ASSOCARRAYRECTANGULARPARAMETERS",                          /* 557 */
  "ASSOCASMBODYACTIONPARAM",                                  /* 558 */
  "ASSOCBLENDSURFACEACTIONBODY",                              /* 559 */
  "ASSOCCOMPOUNDACTIONPARAM",                                 /* 560 */
  "ASSOCDEPENDENCY",                                          /* 561 */
  "ASSOCDIMDEPENDENCYBODY",                                   /* 562 */
  "ASSOCEDGEACTIONPARAM",                                     /* 563 */
  "ASSOCEDGECHAMFERACTIONBODY",                               /* 564 */
  "ASSOCEDGEFILLETACTIONBODY",                                /* 565 */
  "ASSOCEXTENDSURFACEACTIONBODY",                             /* 566 */
  "ASSOCEXTRUDEDSURFACEACTIONBODY",                           /* 567 */
  "ASSOCFACEACTIONPARAM",                                     /* 568 */
  "ASSOCFILLETSURFACEACTIONBODY",                             /* 569 */
  "ASSOCGEOMDEPENDENCY",                                      /* 570 */
  "ASSOCLOFTEDSURFACEACTIONBODY",                             /* 571 */
  "ASSOCMLEADERACTIONBODY",                                   /* 572 */
  "ASSOCNETWORK",                                             /* 573 */
  "ASSOCNETWORKSURFACEACTIONBODY",                            /* 574 */
  "ASSOCOBJECTACTIONPARAM",                                   /* 575 */
  "ASSOCOFFSETSURFACEACTIONBODY",                             /* 576 */
  "ASSOCORDINATEDIMACTIONBODY",                               /* 577 */
  "ASSOCOSNAPPOINTREFACTIONPARAM",                            /* 578 */
  "ASSOCPATCHSURFACEACTIONBODY",                              /* 579 */
  "ASSOCPATHACTIONPARAM",                                     /* 580 */
  "ASSOCPERSSUBENTMANAGER",                                   /* 581 */
  "ASSOCPLANESURFACEACTIONBODY",                              /* 582 */
  "ASSOCPOINTREFACTIONPARAM",                                 /* 583 */
  "ASSOCRESTOREENTITYSTATEACTIONBODY",                        /* 584 */
  "ASSOCREVOLVEDSURFACEACTIONBODY",                           /* 585 */
  "ASSOCROTATEDDIMACTIONBODY",                                /* 586 */
  "ASSOCSWEPTSURFACEACTIONBODY",                              /* 587 */
  "ASSOCTRIMSURFACEACTIONBODY",                               /* 588 */
  "ASSOCVALUEDEPENDENCY",                                     /* 589 */
  "ASSOCVARIABLE",                                            /* 590 */
  "ASSOCVERTEXACTIONPARAM",                                   /* 591 */
  "BASEPOINTPARAMETERENTITY",                                 /* 592 */
  "BLKREFOBJECTCONTEXTDATA",                                  /* 593 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 594 */
  "BLOCKALIGNMENTGRIP",                                       /* 595 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 596 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 597 */
  "BLOCKARRAYACTION",                                         /* 598 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 599 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 600 */
  "BLOCKFLIPACTION",                                          /* 601 */
  "BLOCKFLIPGRIP",                                            /* 602 */
  "BLOCKFLIPPARAMETER",                                       /* 603 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 604 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 605 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 606 */
  "BLOCKLINEARGRIP",                                          /* 607 */
  "BLOCKLINEARPARAMETER",                                     /* 608 */
  "BLOCKLOOKUPACTION",                                        /* 609 */
  "BLOCKLOOKUPGRIP",                                          /* 610 */
  "BLOCKLOOKUPPARAMETER",                                     /* 611 */
  "BLOCKMOVEACTION",                                          /* 612 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 613 */
  "BLOCKPOINTPARAMETER",                                      /* 614 */
  "BLOCKPOLARGRIP",                                           /* 615 */
  "BLOCKPOLARPARAMETER",                                      /* 616 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 617 */
  "BLOCKPROPERTIESTABLE",                                     /* 618 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 619 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 620 */
  "BLOCKREPRESENTATION",                                      /* 621 */
  "BLOCKROTATEACTION",                                        /* 622 */
  "BLOCKROTATIONGRIP",                                        /* 623 */
  "BLOCKROTATIONPARAMETER",                                   /* 624 */
  "BLOCKSCALEACTION",                                         /* 625 */
  "BLOCKSTRETCHACTION",                                       /* 626 */
  "BLOCKUSERPARAMETER",                                       /* 627 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 628 */
  "BLOCKVISIBILITYGRIP",                                      /* 629 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 630 */
  "BLOCKXYGRIP",                                              /* 631 */
  "BLOCKXYPARAMETER",                                         /* 632 */
  "CAMERA",                                                   /* 633 */
  "CELLSTYLEMAP",                                             /* 634 */
  "CONTEXTDATAMANAGER",                                       /* 635 */
  "CSACDOCUMENTOPTIONS",                                      /* 636 */
  "CURVEPATH",                                                /* 637 */
  "DATALINK",                                                 /* 638 */
  "DATATABLE",                                                /* 639 */
  "DBCOLOR",                                                  /* 640 */
  "DETAILVIEWSTYLE",                                          /* 641 */
  "DGNDEFINITION",                                            /* 642 */
  "DGNUNDERLAY",                                              /* 643 */
  "DICTIONARYVAR",                                            /* 644 */
  "DICTIONARYWDFLT",                                          /* 645 */
  "DIMASSOC",                                                 /* 646 */
  "DMDIMOBJECTCONTEXTDATA",                                   /* 647 */
  "DWFDEFINITION",                                            /* 648 */
  "DWFUNDERLAY",                                              /* 649 */
  "DYNAMICBLOCKPROXYNODE",                                    /* 650 */
  "DYNAMICBLOCKPURGEPREVENTER",                               /* 651 */
  "EVALUATION_GRAPH",                                         /* 652 */
  "EXTRUDEDSURFACE",                                          /* 653 */
  "FCFOBJECTCONTEXTDATA",                                     /* 654 */
  "FIELD",                                                    /* 655 */
  "FIELDLIST",                                                /* 656 */
  "FLIPPARAMETERENTITY",                                      /* 657 */
  "FLIPACTIONENTITY",                                         /* 658 */
  "GEODATA",                                                  /* 659 */
  "GEOMAPIMAGE",                                              /* 660 */
  "GEOPOSITIONMARKER",                                        /* 661 */
  "GRADIENT_BACKGROUND",                                      /* 662 */
  "GROUND_PLANE_BACKGROUND",                                  /* 663 */
  "HELIX",                                                    /* 664 */
  "IBL_BACKGROUND",                                           /* 665 */
  "IDBUFFER",                                                 /* 666 */
  "IMAGE",                                                    /* 667 */
  "IMAGEDEF",                                                 /* 668 */
  "IMAGEDEF_REACTOR",                                         /* 669 */
  "IMAGE_BACKGROUND",                                         /* 670 */
  "IM_STATIC_MAN",                                            /* 671 */
  "INDEX",                                                    /* 672 */
  "LARGE_RADIAL_DIMENSION",                                   /* 673 */
  "LAYER_FILTER",                                             /* 674 */
  "LAYER_INDEX",                                              /* 675 */
  "LAYOUTPRINTCONFIG",                                        /* 676 */
  "LEADEROBJECTCONTEXTDATA",                                  /* 677 */
  "LIGHT",                                                    /* 678 */
  "LIGHTLIST",                                                /* 679 */
  "LINEARPARAMETERENTITY",                                    /* 680 */
  "LOFTEDSURFACE",                                            /* 681 */
  "MATERIAL",                                                 /* 682 */
  "MENTALRAYRENDERSETTINGS",                                  /* 683 */
  "MESH",                                                     /* 684 */
  "MLEADEROBJECTCONTEXTDATA",                                 /* 685 */
  "MLEADERSTYLE",                                             /* 686 */
  "MOVEACTIONENTITY",                                         /* 687 */
  "MOTIONPATH",                                               /* 688 */
  "MPOLYGON",                                                 /* 689 */
  "MTEXTATTRIBUTEOBJECTCONTEXTDATA",                          /* 690 */
  "MTEXTOBJECTCONTEXTDATA",                                   /* 691 */
  "MULTILEADER",                                              /* 692 */
  "NAVISWORKSMODEL",                                          /* 693 */
  "NAVISWORKSMODELDEF",                                       /* 694 */
  "NPOCOLLECTION",                                            /* 695 */
  "NURBSURFACE",                                              /* 696 */
  "OBJECT_PTR",                                               /* 697 */
  "ORDDIMOBJECTCONTEXTDATA",                                  /* 698 */
  "PARTIAL_VIEWING_INDEX",                                    /* 699 */
  "PDFDEFINITION",                                            /* 700 */
  "PDFUNDERLAY",                                              /* 701 */
  "PERSUBENTMGR",                                             /* 702 */
  "PLANESURFACE",                                             /* 703 */
  "PLOTSETTINGS",                                             /* 704 */
  "POINTCLOUD",                                               /* 705 */
  "POINTCLOUDCOLORMAP",                                       /* 706 */
  "POINTCLOUDDEF",                                            /* 707 */
  "POINTCLOUDDEFEX",                                          /* 708 */
  "POINTCLOUDDEF_REACTOR",                                    /* 709 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 710 */
  "POINTCLOUDEX",                                             /* 711 */
  "POINTPARAMETERENTITY",                                     /* 712 */
  "POINTPATH",                                                /* 713 */
  "POLARGRIPENTITY",                                          /* 714 */
  "RADIMLGOBJECTCONTEXTDATA",                                 /* 715 */
  "RADIMOBJECTCONTEXTDATA",                                   /* 716 */
  "RAPIDRTRENDERSETTINGS",                                    /* 717 */
  "RASTERVARIABLES",                                          /* 718 */
  "RENDERENTRY",                                              /* 719 */
  "RENDERENVIRONMENT",                                        /* 720 */
  "RENDERGLOBAL",                                             /* 721 */
  "RENDERSETTINGS",                                           /* 722 */
  "REVOLVEDSURFACE",                                          /* 723 */
  "ROTATIONPARAMETERENTITY",                                  /* 724 */
  "ROTATEACTIONENTITY",                                       /* 725 */
  "RTEXT",                                                    /* 726 */
  "SCALE",                                                    /* 727 */
  "SCALEACTIONENTITY",                                        /* 728 */
  "SECTIONOBJECT",                                            /* 729 */
  "SECTIONVIEWSTYLE",                                         /* 730 */
  "SECTION_MANAGER",                                          /* 731 */
  "SECTION_SETTINGS",                                         /* 732 */
  "SKYLIGHT_BACKGROUND",                                      /* 733 */
  "SOLID_BACKGROUND",                                         /* 734 */
  "SORTENTSTABLE",                                            /* 735 */
  "SPATIAL_FILTER",                                           /* 736 */
  "SPATIAL_INDEX",                                            /* 737 */
  "STRETCHACTIONENTITY",                                      /* 738 */
  "SUN",                                                      /* 739 */
  "SUNSTUDY",                                                 /* 740 */
  "SWEPTSURFACE",                                             /* 741 */
  "SYSTEM_VAR_BASE",                                          /* 742 */
  "TABLE",                                                    /* 743 */
  "TABLECONTENT",                                             /* 744 */
  "TABLEGEOMETRY",                                            /* 745 */
  "TABLESTYLE",                                               /* 746 */
  "TEXTOBJECTCONTEXTDATA",                                    /* 747 */
  "TVDEVICEPROPERTIES",                                       /* 748 */
  "VISIBILITYGRIPENTITY",                                     /* 749 */
  "VISIBILITYPARAMETERENTITY",                                /* 750 */
  "VISUALSTYLE",                                              /* 751 */
  "WIPEOUT",                                                  /* 752 */
  "WIPEOUTVARIABLES",                                         /* 753 */
  "XREFPANELOBJECT",                                          /* 754 */
  "XYPARAMETERENTITY",                                        /* 755 */
  "BREAKDATA",                                                /* 756 */
  "BREAKPOINTREF",                                            /* 757 */
  "FLIPGRIPENTITY",                                           /* 758 */
  "LINEARGRIPENTITY",                                         /* 759 */
  "ROTATIONGRIPENTITY",                                       /* 760 */
  "XYGRIPENTITY",                                             /* 761 */
  "3DLINE",                                                   /* 762 */
  "REPEAT",                                                   /* 763 */
  "ENDREP",                                                   /* 764 */
  "JUMP",                                                     /* 765 */
  "LOAD",                                                     /* 766 */
  "ABSHDRAWINGSETTINGS",                                      /* 767 */
  "ACAECUSTOBJ",                                              /* 768 */
  "ACAEEEMGROBJ",                                             /* 769 */
  "ACAMCOMP",                                                 /* 770 */
  "ACAMCOMPDEF",                                              /* 771 */
  "ACAMCOMPDEFMGR",                                           /* 772 */
  "ACAMCOMPENT",                                              /* 773 */
  "ACAMCOMPENTCLONE",                                         /* 774 */
  "ACAMCONTEXT",                                              /* 775 */
  "ACAMCONTEXTMODELER",                                       /* 776 */
  "ACAMGBOMSTANDARDANSI",                                     /* 777 */
  "ACAMGBOMSTANDARDBSI",                                      /* 778 */
  "ACAMGBOMSTANDARDCSN",                                      /* 779 */
  "ACAMGBOMSTANDARDDIN",                                      /* 780 */
  "ACAMGBOMSTANDARDGB",                                       /* 781 */
  "ACAMGBOMSTANDARDGOST",                                     /* 782 */
  "ACAMGBOMSTANDARDISO",                                      /* 783 */
  "ACAMGBOMSTANDARDJIS",                                      /* 784 */
  "ACAMGDIMSTD",                                              /* 785 */
  "ACAMGFILTERDAT",                                           /* 786 */
  "ACAMGFILTEREDHOLECHART",                                   /* 787 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 788 */
  "ACAMGHOLECHARTORIGIN",                                     /* 789 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 790 */
  "ACAMGHOLECHARTPOINT",                                      /* 791 */
  "ACAMGHOLECHARTSTANDARDANSI",                               /* 792 */
  "ACAMGHOLECHARTSTANDARDBSI",                                /* 793 */
  "ACAMGHOLECHARTSTANDARDCSN",                                /* 794 */
  "ACAMGHOLECHARTSTANDARDDIN",                                /* 795 */
  "ACAMGHOLECHARTSTANDARDGB",                                 /* 796 */
  "ACAMGHOLECHARTSTANDARDGOST",                               /* 797 */
  "ACAMGHOLECHARTSTANDARDISO",                                /* 798 */
  "ACAMGHOLECHARTSTANDARDJIS",                                /* 799 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 800 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 801 */
  "ACAMGHOLECHARTSTDISO",                                     /* 802 */
  "ACAMGLAYSTD",                                              /* 803 */
  "ACAMGRCOMPDEF",                                            /* 804 */
  "ACAMGRCOMPDEFSET",                                         /* 805 */
  "ACAMGTITLESTD",                                            /* 806 */
  "ACAMMVDBACKUPOBJECT",                                      /* 807 */
  "ACAMPROJECT",                                              /* 808 */
  "ACAMSHAFTCOMPDEF",                                         /* 809 */
  "ACAMSTDPCOMPDEF",                                          /* 810 */
  "ACAMWBLOCKTEMPENTS",                                       /* 811 */
  "ACARRAYJIGENTITY",                                         /* 812 */
  "ACCMCONTEXT",                                              /* 813 */
  "ACDBCIRCARCRES",                                           /* 814 */
  "ACDBCYLINDERRES",                                          /* 815 */
  "ACDBDATTGTRES",                                            /* 816 */
  "ACDBDIMENSIONRES",                                         /* 817 */
  "ACDBELLIPSERES",                                           /* 818 */
  "ACDBENTITYCACHE",                                          /* 819 */
  "ACDBFCFRES",                                               /* 820 */
  "ACDBLINERES",                                              /* 821 */
  "ACDBNURBCURVERES",                                         /* 822 */
  "ACDBOPPOLYLINERES",                                        /* 823 */
  "ACDBPOINTRES",                                             /* 824 */
  "ACDBPOLYLINERES",                                          /* 825 */
  "ACDBRESOBJECT",                                            /* 826 */
  "ACDBSOLCIRCARCRES",                                        /* 827 */
  "ACDBSOLELLIPEDGERES",                                      /* 828 */
  "ACDBSOLLINEDGRES",                                         /* 829 */
  "ACDBSOLPLANERES",                                          /* 830 */
  "ACDBSOLSPLINEEDGERES",                                     /* 831 */
  "ACDBSTDPARTRES_ARC",                                       /* 832 */
  "ACDBSTDPARTRES_LINE",                                      /* 833 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 834 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 835 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 836 */
  "ACGREFACADMASTER",                                         /* 837 */
  "ACGREFMASTER",                                             /* 838 */
  "ACIMDBLSTATICVAR",                                         /* 839 */
  "ACIMINTSTATICVAR",                                         /* 840 */
  "ACIMINTSYSVAR",                                            /* 841 */
  "ACIMREALSYSVAR",                                           /* 842 */
  "ACIMSTATICVAR",                                            /* 843 */
  "ACIMSTRSTATICVAR",                                         /* 844 */
  "ACIMSTRSYSVAR",                                            /* 845 */
  "ACIMSYSVARMAN",                                            /* 846 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 847 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 848 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 849 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 850 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 851 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 852 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 853 */
  "ACMAPLEGENDDBOBJECT",                                      /* 854 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 855 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 856 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 857 */
  "ACMBALLOON",                                               /* 858 */
  "ACMBOM",                                                   /* 859 */
  "ACMBOMROW",                                                /* 860 */
  "ACMBOMROWSTRUCT",                                          /* 861 */
  "ACMBOMSTANDARDANSI",                                       /* 862 */
  "ACMBOMSTANDARDCSN",                                        /* 863 */
  "ACMBOMSTANDARDDIN",                                        /* 864 */
  "ACMBOMSTANDARDISO",                                        /* 865 */
  "ACMCENTERLINESTANDARDANSI",                                /* 866 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 867 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 868 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 869 */
  "ACMCENTERLINESTANDARDGB",                                  /* 870 */
  "ACMCENTERLINESTANDARDISO",                                 /* 871 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 872 */
  "ACMDATADICTIONARY",                                        /* 873 */
  "ACMDATAENTRY",                                             /* 874 */
  "ACMDATAENTRYBLOCK",                                        /* 875 */
  "ACMDATAENTRYPART",                                         /* 876 */
  "ACMDATUMID",                                               /* 877 */
  "ACMDATUMSTANDARDANSI",                                     /* 878 */
  "ACMDATUMSTANDARDBSI",                                      /* 879 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 880 */
  "ACMDATUMSTANDARDCSN",                                      /* 881 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 882 */
  "ACMDATUMSTANDARDDIN",                                      /* 883 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 884 */
  "ACMDATUMSTANDARDGB",                                       /* 885 */
  "ACMDATUMSTANDARDGOST",                                     /* 886 */
  "ACMDATUMSTANDARDISO",                                      /* 887 */
  "ACMDATUMSTANDARDISO2012",                                  /* 888 */
  "ACMDATUMSTANDARDJIS",                                      /* 889 */
  "ACMDATUMTARGET",                                           /* 890 */
  "ACMDETAILSTANDARDANSI",                                    /* 891 */
  "ACMDETAILSTANDARDBSI",                                     /* 892 */
  "ACMDETAILSTANDARDCSN",                                     /* 893 */
  "ACMDETAILSTANDARDCUSTOM",                                  /* 894 */
  "ACMDETAILSTANDARDDIN",                                     /* 895 */
  "ACMDETAILSTANDARDGB",                                      /* 896 */
  "ACMDETAILSTANDARDGOST",                                    /* 897 */
  "ACMDETAILSTANDARDISO",                                     /* 898 */
  "ACMDETAILSTANDARDJIS",                                     /* 899 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 900 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 901 */
  "ACMEDGRAPH",                                               /* 902 */
  "ACMEDGRNODE",                                              /* 903 */
  "ACMEDRAWINGMAN",                                           /* 904 */
  "ACMEVIEW",                                                 /* 905 */
  "ACME_DATABASE",                                            /* 906 */
  "ACME_DOCUMENT",                                            /* 907 */
  "ACMFCFRAME",                                               /* 908 */
  "ACMFCFSTANDARDANSI",                                       /* 909 */
  "ACMFCFSTANDARDANSI82",                                     /* 910 */
  "ACMFCFSTANDARDBSI",                                        /* 911 */
  "ACMFCFSTANDARDBSI2013",                                    /* 912 */
  "ACMFCFSTANDARDCSN",                                        /* 913 */
  "ACMFCFSTANDARDCSN2013",                                    /* 914 */
  "ACMFCFSTANDARDDIN",                                        /* 915 */
  "ACMFCFSTANDARDDIN2008",                                    /* 916 */
  "ACMFCFSTANDARDGB",                                         /* 917 */
  "ACMFCFSTANDARDGB2008",                                     /* 918 */
  "ACMFCFSTANDARDGOST",                                       /* 919 */
  "ACMFCFSTANDARDISO",                                        /* 920 */
  "ACMFCFSTANDARDISO2004",                                    /* 921 */
  "ACMFCFSTANDARDISO2012",                                    /* 922 */
  "ACMFCFSTANDARDJIS",                                        /* 923 */
  "ACMFCFSTANDARDJIS98",                                      /* 924 */
  "ACMFEATID",                                                /* 925 */
  "ACMIDSTANDARDANSI",                                        /* 926 */
  "ACMIDSTANDARDANSI82",                                      /* 927 */
  "ACMIDSTANDARDBSI",                                         /* 928 */
  "ACMIDSTANDARDBSI2013",                                     /* 929 */
  "ACMIDSTANDARDCSN",                                         /* 930 */
  "ACMIDSTANDARDCSN2013",                                     /* 931 */
  "ACMIDSTANDARDDIN",                                         /* 932 */
  "ACMIDSTANDARDDIN2008",                                     /* 933 */
  "ACMIDSTANDARDDIN2012",                                     /* 934 */
  "ACMIDSTANDARDGB",                                          /* 935 */
  "ACMIDSTANDARDGB2008",                                      /* 936 */
  "ACMIDSTANDARDGOST",                                        /* 937 */
  "ACMIDSTANDARDISO",                                         /* 938 */
  "ACMIDSTANDARDISO2004",                                     /* 939 */
  "ACMIDSTANDARDISO2012",                                     /* 940 */
  "ACMIDSTANDARDJIS",                                         /* 941 */
  "ACMIDSTDJIS",                                              /* 942 */
  "ACMJOINT",                                                 /* 943 */
  "ACMJOINTSTANDARDGOST",                                     /* 944 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 945 */
  "ACMNOTESTANDARDANSI",                                      /* 946 */
  "ACMNOTESTANDARDBSI",                                       /* 947 */
  "ACMNOTESTANDARDCSN",                                       /* 948 */
  "ACMNOTESTANDARDDIN",                                       /* 949 */
  "ACMNOTESTANDARDGB",                                        /* 950 */
  "ACMNOTESTANDARDGOST",                                      /* 951 */
  "ACMNOTESTANDARDISO",                                       /* 952 */
  "ACMNOTESTANDARDJIS",                                       /* 953 */
  "ACMPARAMPROPMGR",                                          /* 954 */
  "ACMPARTLIST",                                              /* 955 */
  "ACMPARTREF",                                               /* 956 */
  "ACMPICKOBJ",                                               /* 957 */
  "ACMPPTEMPLATEMGR",                                         /* 958 */
  "ACMPPVIEWDATAFILER",                                       /* 959 */
  "ACMSECTIONSTANDARDANSI",                                   /* 960 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 961 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 962 */
  "ACMSECTIONSTANDARDDIN",                                    /* 963 */
  "ACMSECTIONSTANDARDISO",                                    /* 964 */
  "ACMSECTIONSTANDARDISO2001",                                /* 965 */
  "ACMSECTIONSYMSTANDARDANSI",                                /* 966 */
  "ACMSECTIONSYMSTANDARDBSI",                                 /* 967 */
  "ACMSECTIONSYMSTANDARDBSI2001",                             /* 968 */
  "ACMSECTIONSYMSTANDARDCSN",                                 /* 969 */
  "ACMSECTIONSYMSTANDARDCSN2002",                             /* 970 */
  "ACMSECTIONSYMSTANDARDCUSTOM",                              /* 971 */
  "ACMSECTIONSYMSTANDARDDIN",                                 /* 972 */
  "ACMSECTIONSYMSTANDARDGB",                                  /* 973 */
  "ACMSECTIONSYMSTANDARDGB1998",                              /* 974 */
  "ACMSECTIONSYMSTANDARDGOST",                                /* 975 */
  "ACMSECTIONSYMSTANDARDISO",                                 /* 976 */
  "ACMSECTIONSYMSTANDARDISO2001",                             /* 977 */
  "ACMSECTIONSYMSTANDARDJIS",                                 /* 978 */
  "ACMSTANDARDANSI",                                          /* 979 */
  "ACMSTANDARDBSI",                                           /* 980 */
  "ACMSTANDARDCSN",                                           /* 981 */
  "ACMSTANDARDDIN",                                           /* 982 */
  "ACMSTANDARDGB",                                            /* 983 */
  "ACMSTANDARDGOST",                                          /* 984 */
  "ACMSTANDARDISO",                                           /* 985 */
  "ACMSTANDARDJIS",                                           /* 986 */
  "ACMSURFSTANDARDANSI",                                      /* 987 */
  "ACMSURFSTANDARDCSN",                                       /* 988 */
  "ACMSURFSTANDARDDIN",                                       /* 989 */
  "ACMSURFSTANDARDGB2006",                                    /* 990 */
  "ACMSURFSTANDARDISO",                                       /* 991 */
  "ACMSURFSTANDARDISO2002",                                   /* 992 */
  "ACMSURFSYM",                                               /* 993 */
  "ACMSURFTEXTSTANDARDANSI",                                  /* 994 */
  "ACMSURFTEXTSTANDARDBSI",                                   /* 995 */
  "ACMSURFTEXTSTANDARDBSI2002",                               /* 996 */
  "ACMSURFTEXTSTANDARDCSN",                                   /* 997 */
  "ACMSURFTEXTSTANDARDDIN",                                   /* 998 */
  "ACMSURFTEXTSTANDARDDIN2002",                               /* 999 */
  "ACMSURFTEXTSTANDARDGB",                                    /* 1000 */
  "ACMSURFTEXTSTANDARDGOST",                                  /* 1001 */
  "ACMSURFTEXTSTANDARDGOST2002",                              /* 1002 */
  "ACMSURFTEXTSTANDARDISO",                                   /* 1003 */
  "ACMSURFTEXTSTANDARDISO2002",                               /* 1004 */
  "ACMSURFTEXTSTANDARDJIS",                                   /* 1005 */
  "ACMSURFTEXTSTANDARDJIS2003",                               /* 1006 */
  "ACMTAPERSTANDARDANSI",                                     /* 1007 */
  "ACMTAPERSTANDARDBSI",                                      /* 1008 */
  "ACMTAPERSTANDARDCSN",                                      /* 1009 */
  "ACMTAPERSTANDARDDIN",                                      /* 1010 */
  "ACMTAPERSTANDARDGB",                                       /* 1011 */
  "ACMTAPERSTANDARDGOST",                                     /* 1012 */
  "ACMTAPERSTANDARDISO",                                      /* 1013 */
  "ACMTAPERSTANDARDJIS",                                      /* 1014 */
  "ACMTAPERSYM",                                              /* 1015 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1016 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1017 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1018 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1019 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1020 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1021 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1022 */
  "ACMWELDINGSTANDARDANSI",                                   /* 1023 */
  "ACMWELDINGSTANDARDBSI",                                    /* 1024 */
  "ACMWELDINGSTANDARDCSN",                                    /* 1025 */
  "ACMWELDINGSTANDARDDIN",                                    /* 1026 */
  "ACMWELDINGSTANDARDGB",                                     /* 1027 */
  "ACMWELDINGSTANDARDGOST",                                   /* 1028 */
  "ACMWELDINGSTANDARDISO",                                    /* 1029 */
  "ACMWELDINGSTANDARDJIS",                                    /* 1030 */
  "ACMWELDSTANDARDANSI",                                      /* 1031 */
  "ACMWELDSTANDARDCSN",                                       /* 1032 */
  "ACMWELDSTANDARDDIN",                                       /* 1033 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1034 */
  "ACMWELDSTANDARDISO",                                       /* 1035 */
  "ACMWELDSTANDARDISO2013",                                   /* 1036 */
  "ACMWELDSTANDARDISO2019",                                   /* 1037 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1038 */
  "ACMWELDSYM",                                               /* 1039 */
  "ACRFATTGENMGR",                                            /* 1040 */
  "ACRFINSADJ",                                               /* 1041 */
  "ACRFINSADJUSTERMGR",                                       /* 1042 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1043 */
  "ACRFOBJATTMGR",                                            /* 1044 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1045 */
  "AC_AM_2D_XREF_MGR",                                        /* 1046 */
  "AC_AM_BASIC_VIEW",                                         /* 1047 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1048 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1049 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1050 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1051 */
  "AC_AM_DETAIL_VIEW",                                        /* 1052 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1053 */
  "AC_AM_DIRTY_NODES",                                        /* 1054 */
  "AC_AM_HIDE_SITUATION",                                     /* 1055 */
  "AC_AM_MAPPER_CACHE",                                       /* 1056 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1057 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1058 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1059 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1060 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1061 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1062 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1063 */
  "ADAPPL",                                                   /* 1064 */
  "AECC_ALIGNMENT",                                           /* 1065 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1066 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1067 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1068 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1069 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1070 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1071 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1072 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1073 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1074 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1075 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1076 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1077 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1078 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1079 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1080 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1081 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1082 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1083 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1084 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1085 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1086 */
  "AECC_ANNOTATION",                                          /* 1087 */
  "AECC_APPURTENANCE",                                        /* 1088 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1089 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1090 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1091 */
  "AECC_ASSEMBLY",                                            /* 1092 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1093 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1094 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1095 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1096 */
  "AECC_BAND_STYLE",                                          /* 1097 */
  "AECC_BAND_STYLE_SET",                                      /* 1098 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1099 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1100 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1101 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1102 */
  "AECC_CATCHMENT_STYLE",                                     /* 1103 */
  "AECC_CIVILBASESTATE",                                      /* 1104 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1105 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1106 */
  "AECC_CLASS_NODE",                                          /* 1107 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1108 */
  "AECC_COGO_POINT",                                          /* 1109 */
  "AECC_CONTOUR",                                             /* 1110 */
  "AECC_CONTOURVIEW",                                         /* 1111 */
  "AECC_CONTOUR_STYLE",                                       /* 1112 */
  "AECC_CORRIDOR",                                            /* 1113 */
  "AECC_CORRIDOR_STYLE",                                      /* 1114 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1115 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1116 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1117 */
  "AECC_CURVE_TABLE",                                         /* 1118 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1119 */
  "AECC_DB_CFDBDATA",                                         /* 1120 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1121 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1122 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1123 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1124 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1125 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1126 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1127 */
  "AECC_DICT_RECORD",                                         /* 1128 */
  "AECC_DISP_REP",                                            /* 1129 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1130 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1131 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1132 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1133 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1134 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1135 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1136 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1137 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1138 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1139 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1140 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1141 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1142 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1143 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1144 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1145 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1146 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1147 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1148 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1149 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1150 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1151 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1152 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1153 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1154 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1155 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1156 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1157 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1158 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1159 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1160 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1161 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1162 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1163 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1164 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1165 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1166 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1167 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1168 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1169 */
  "AECC_DISP_REP_FACE",                                       /* 1170 */
  "AECC_DISP_REP_FEATURE",                                    /* 1171 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1172 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1173 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1174 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1175 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1176 */
  "AECC_DISP_REP_FITTING",                                    /* 1177 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1178 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1179 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1180 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1181 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1182 */
  "AECC_DISP_REP_GRADING",                                    /* 1183 */
  "AECC_DISP_REP_GRAPH",                                      /* 1184 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1185 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1186 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1187 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1188 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1189 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1190 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1191 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1192 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1193 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1194 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1195 */
  "AECC_DISP_REP_LABELING",                                   /* 1196 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1197 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1198 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1199 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1200 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1201 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1202 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1203 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1204 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1205 */
  "AECC_DISP_REP_NETWORK",                                    /* 1206 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1207 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1208 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1209 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1210 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1211 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1212 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1213 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1214 */
  "AECC_DISP_REP_PIPE",                                       /* 1215 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1216 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1217 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1218 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1219 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1220 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1221 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1222 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1223 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1224 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1225 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1226 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1227 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1228 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1229 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1230 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1231 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1232 */
  "AECC_DISP_REP_PROFILE",                                    /* 1233 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1234 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1235 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1236 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1237 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1238 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1239 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1240 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1241 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1242 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1243 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1244 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1245 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1246 */
  "AECC_DISP_REP_SECTION",                                    /* 1247 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1248 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1249 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1250 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1251 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1252 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1253 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1254 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1255 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1256 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1257 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1258 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1259 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1260 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1261 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1262 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1263 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1264 */
  "AECC_DISP_REP_SHEET",                                      /* 1265 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1266 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1267 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1268 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1269 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1270 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1271 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1272 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1273 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1274 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1275 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1276 */
  "AECC_DISP_REP_SURFACE",                                    /* 1277 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1278 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1279 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1280 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1281 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1282 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1283 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1284 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1285 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1286 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1287 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1288 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1289 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1290 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1291 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1292 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1293 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1294 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1295 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1296 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1297 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1298 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1299 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1300 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1301 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1302 */
  "AECC_ENTITY",                                              /* 1303 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1304 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1305 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1306 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1307 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1308 */
  "AECC_FCCL_INFOS",                                          /* 1309 */
  "AECC_FEATURE",                                             /* 1310 */
  "AECC_FEATURELINE_STYLE",                                   /* 1311 */
  "AECC_FEATURE_LABEL",                                       /* 1312 */
  "AECC_FEATURE_LINE",                                        /* 1313 */
  "AECC_FEATURE_STYLE",                                       /* 1314 */
  "AECC_FITTING",                                             /* 1315 */
  "AECC_FITTING_LABEL",                                       /* 1316 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1317 */
  "AECC_FITTING_STYLE",                                       /* 1318 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1319 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1320 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1321 */
  "AECC_GEO",                                                 /* 1322 */
  "AECC_GEO_AEC",                                             /* 1323 */
  "AECC_GRADEVIEW",                                           /* 1324 */
  "AECC_GRADING",                                             /* 1325 */
  "AECC_GRADING_CRITERIA",                                    /* 1326 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1327 */
  "AECC_GRADING_GROUP",                                       /* 1328 */
  "AECC_GRADING_STYLE",                                       /* 1329 */
  "AECC_GRAPH",                                               /* 1330 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1331 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1332 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1333 */
  "AECC_GRAPH_STYLE",                                         /* 1334 */
  "AECC_GRID_SURFACE",                                        /* 1335 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1336 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1337 */
  "AECC_INTERFERENCE",                                        /* 1338 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1339 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1340 */
  "AECC_INTERSECTION",                                        /* 1341 */
  "AECC_INTERSECTION_BASE",                                   /* 1342 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1343 */
  "AECC_INTERSECTION_STYLE",                                  /* 1344 */
  "AECC_LABEL",                                               /* 1345 */
  "AECC_LABELING",                                            /* 1346 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1347 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1348 */
  "AECC_LABEL_NODE",                                          /* 1349 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1350 */
  "AECC_LABEL_STYLE",                                         /* 1351 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1352 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1353 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1354 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1355 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1356 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1357 */
  "AECC_LEGEND_TABLE",                                        /* 1358 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1359 */
  "AECC_LINE_TABLE",                                          /* 1360 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1361 */
  "AECC_MAPCHECK",                                            /* 1362 */
  "AECC_MARKER_STYLE",                                        /* 1363 */
  "AECC_MASSHAULLINE",                                        /* 1364 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1365 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1366 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1367 */
  "AECC_MATCHLINE",                                           /* 1368 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1369 */
  "AECC_MATCHLINE_STYLE",                                     /* 1370 */
  "AECC_MATERIAL_STYLE",                                      /* 1371 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1372 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1373 */
  "AECC_NETWORK",                                             /* 1374 */
  "AECC_NETWORK_BASE",                                        /* 1375 */
  "AECC_NETWORK_PART",                                        /* 1376 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1377 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1378 */
  "AECC_NETWORK_PART_DEF",                                    /* 1379 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1380 */
  "AECC_NETWORK_PART_LIST",                                   /* 1381 */
  "AECC_NETWORK_PART_RULES",                                  /* 1382 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1383 */
  "AECC_NETWORK_RULE",                                        /* 1384 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1385 */
  "AECC_OBJECT",                                              /* 1386 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1387 */
  "AECC_PARCEL",                                              /* 1388 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1389 */
  "AECC_PARCEL_NODE",                                         /* 1390 */
  "AECC_PARCEL_SEGMENT",                                      /* 1391 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1392 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1393 */
  "AECC_PARCEL_STYLE",                                        /* 1394 */
  "AECC_PARCEL_TABLE",                                        /* 1395 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1396 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1397 */
  "AECC_PART_SECTION_LABEL",                                  /* 1398 */
  "AECC_PART_SIZE_FILTER",                                    /* 1399 */
  "AECC_PIPE",                                                /* 1400 */
  "AECC_PIPE_LABEL",                                          /* 1401 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1402 */
  "AECC_PIPE_RULES",                                          /* 1403 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1404 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1405 */
  "AECC_PIPE_STYLE",                                          /* 1406 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1407 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1408 */
  "AECC_PLANPROD",                                            /* 1409 */
  "AECC_POINT",                                               /* 1410 */
  "AECC_POINTCLOUD_DATA",                                     /* 1411 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1412 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1413 */
  "AECC_POINTVIEW",                                           /* 1414 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1415 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1416 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1417 */
  "AECC_POINT_GROUP",                                         /* 1418 */
  "AECC_POINT_GROUP_NODE",                                    /* 1419 */
  "AECC_POINT_NODE",                                          /* 1420 */
  "AECC_POINT_PG",                                            /* 1421 */
  "AECC_POINT_STYLE",                                         /* 1422 */
  "AECC_POINT_TABLE",                                         /* 1423 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1424 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1425 */
  "AECC_PRESSUREPIPE",                                        /* 1426 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1427 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1428 */
  "AECC_PRESSURE_PART",                                       /* 1429 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1430 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1431 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1432 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1433 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1434 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1435 */
  "AECC_PROFILE",                                             /* 1436 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1437 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1438 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1439 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1440 */
  "AECC_PROFILE_CROSSING",                                    /* 1441 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1442 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1443 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1444 */
  "AECC_PROFILE_PROJECTION",                                  /* 1445 */
  "AECC_PROFILE_STYLE",                                       /* 1446 */
  "AECC_PROFILE_VIEW",                                        /* 1447 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1448 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1449 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1450 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1451 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1452 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1453 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1454 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1455 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1456 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1457 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1458 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1459 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1460 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1461 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1462 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1463 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1464 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1465 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1466 */
  "AECC_QUERY_STATEMENT",                                     /* 1467 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1468 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1469 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1470 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1471 */
  "AECC_ROADWAYSTATE",                                        /* 1472 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1473 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1474 */
  "AECC_RUNTIMESTATE",                                        /* 1475 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1476 */
  "AECC_SAMPLE_LINE",                                         /* 1477 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1478 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1479 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1480 */
  "AECC_SECTION",                                             /* 1481 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1482 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1483 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1484 */
  "AECC_SECTION_CORRIDOR",                                    /* 1485 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1486 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1487 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1488 */
  "AECC_SECTION_LABEL_SET",                                   /* 1489 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1490 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1491 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1492 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1493 */
  "AECC_SECTION_PROJECTION",                                  /* 1494 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1495 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1496 */
  "AECC_SECTION_STYLE",                                       /* 1497 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1498 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1499 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1500 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1501 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1502 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1503 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1504 */
  "AECC_SETTINGS_NODE",                                       /* 1505 */
  "AECC_SHEET",                                               /* 1506 */
  "AECC_SHEET_STYLE",                                         /* 1507 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1508 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1509 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1510 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1511 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1512 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1513 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1514 */
  "AECC_STRUCTURE",                                           /* 1515 */
  "AECC_STRUCTURE_LABEL",                                     /* 1516 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1517 */
  "AECC_STRUCTURE_RULES",                                     /* 1518 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1519 */
  "AECC_STUCTURE_STYLE",                                      /* 1520 */
  "AECC_STYLE",                                               /* 1521 */
  "AECC_SUBASSEMBLY",                                         /* 1522 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1523 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1524 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1525 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1526 */
  "AECC_SURFACE",                                             /* 1527 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1528 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1529 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1530 */
  "AECC_SURFACE_STYLE",                                       /* 1531 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1532 */
  "AECC_SVFIGURE",                                            /* 1533 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1534 */
  "AECC_SVFIGURE_STYLE",                                      /* 1535 */
  "AECC_SVNETWORK",                                           /* 1536 */
  "AECC_SVNETWORK_STYLE",                                     /* 1537 */
  "AECC_TABLE",                                               /* 1538 */
  "AECC_TABLE_STYLE",                                         /* 1539 */
  "AECC_TAG_MANAGER",                                         /* 1540 */
  "AECC_TIN_SURFACE",                                         /* 1541 */
  "AECC_TREE_NODE",                                           /* 1542 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1543 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1544 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1545 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1546 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1547 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1548 */
  "AECC_VALIGNMENT_LABELING",                                 /* 1549 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1550 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1551 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1552 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1553 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1554 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1555 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1556 */
  "AECC_VIEWFRAME",                                           /* 1557 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1558 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1559 */
  "AECC_VIEWPORT_NODE",                                       /* 1560 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1561 */
  "AECC_XTREE_NODE",                                          /* 1562 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1563 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1564 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1565 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1566 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1567 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1568 */
  "AECS_DISP_REP_MEMBER",                                     /* 1569 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1570 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1571 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1572 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1573 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1574 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1575 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1576 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1577 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1578 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1579 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1580 */
  "AECS_MEMBER",                                              /* 1581 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1582 */
  "AECS_MEMBER_STYLE",                                        /* 1583 */
  "AEC_2DSECTION_STYLE",                                      /* 1584 */
  "AEC_2D_SECTION",                                           /* 1585 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1586 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1587 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1588 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1589 */
  "AEC_AECDBAREASTYLE",                                       /* 1590 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1591 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1592 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1593 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1594 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1595 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1596 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1597 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1598 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1599 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1600 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1601 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1602 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1603 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1604 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1605 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1606 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1607 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1608 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1609 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1610 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1611 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1612 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1613 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1614 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1615 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1616 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1617 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1618 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1619 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1620 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1621 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1622 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1623 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1624 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1625 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1626 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1627 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1628 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1629 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1630 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1631 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1632 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1633 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1634 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1635 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1636 */
  "AEC_AECDBZONEDEF",                                         /* 1637 */
  "AEC_AECDBZONESTYLE",                                       /* 1638 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1639 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1640 */
  "AEC_ANCHOR",                                               /* 1641 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1642 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1643 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1644 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1645 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1646 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1647 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1648 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1649 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1650 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1651 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1652 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1653 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1654 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1655 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1656 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1657 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1658 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1659 */
  "AEC_ANCHOR_RAILING",                                       /* 1660 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1661 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1662 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1663 */
  "AEC_ANCHOR_TO_REF",                                        /* 1664 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1665 */
  "AEC_AREA",                                                 /* 1666 */
  "AEC_AREAGROUP",                                            /* 1667 */
  "AEC_BDG_ELEVLINE",                                         /* 1668 */
  "AEC_BDG_SECTION",                                          /* 1669 */
  "AEC_BDG_SECTIONLINE",                                      /* 1670 */
  "AEC_BLOCK_REF",                                            /* 1671 */
  "AEC_BLOCK_REF_PATH",                                       /* 1672 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1673 */
  "AEC_CAMERA",                                               /* 1674 */
  "AEC_CEILING_GRID",                                         /* 1675 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1676 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1677 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1678 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1679 */
  "AEC_CLIP_VOLUME",                                          /* 1680 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1681 */
  "AEC_COLUMN_GRID",                                          /* 1682 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1683 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1684 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1685 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1686 */
  "AEC_CVSECTIONVIEW",                                        /* 1687 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1688 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1689 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1690 */
  "AEC_DC_CONTENT",                                           /* 1691 */
  "AEC_DICT_RECORD",                                          /* 1692 */
  "AEC_DIMENSION_GROUP",                                      /* 1693 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1694 */
  "AEC_DIM_STYLE",                                            /* 1695 */
  "AEC_DISPLAYTHEME",                                         /* 1696 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1697 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1698 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1699 */
  "AEC_DISP_PROPS",                                           /* 1700 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1701 */
  "AEC_DISP_PROPS_AREA",                                      /* 1702 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1703 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1704 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1705 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1706 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1707 */
  "AEC_DISP_PROPS_DIM",                                       /* 1708 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1709 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1710 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1711 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1712 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1713 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1714 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1715 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1716 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1717 */
  "AEC_DISP_PROPS_ENT",                                       /* 1718 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1719 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1720 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1721 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1722 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1723 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1724 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1725 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1726 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1727 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1728 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1729 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1730 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1731 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1732 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1733 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1734 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1735 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1736 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1737 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1738 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1739 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1740 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1741 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1742 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1743 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1744 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1745 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1746 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1747 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1748 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1749 */
  "AEC_DISP_PROPS_WALL",                                      /* 1750 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1751 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1752 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1753 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1754 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1755 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1756 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1757 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1758 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1759 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1760 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1761 */
  "AEC_DISP_REP",                                             /* 1762 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1763 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1764 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1765 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1766 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1767 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1768 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1769 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1770 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1771 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1772 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1773 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1774 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1775 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1776 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1777 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1778 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1779 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1780 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1781 */
  "AEC_DISP_REP_AREA",                                        /* 1782 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1783 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1784 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1785 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1786 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1787 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1788 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1789 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1790 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1791 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1792 */
  "AEC_DISP_REP_CAMERA",                                      /* 1793 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1794 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1795 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1796 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1797 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1798 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1799 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1800 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1801 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1802 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1803 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1804 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1805 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1806 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1807 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1808 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1809 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1810 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1811 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1812 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1813 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1814 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1815 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1816 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1817 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1818 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1819 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1820 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1821 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1822 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1823 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1824 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1825 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1826 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1827 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1828 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1829 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1830 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1831 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1832 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1833 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1834 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1835 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1836 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1837 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1838 */
  "AEC_DISP_REP_CONFIG",                                      /* 1839 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1840 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1841 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1842 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1843 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1844 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1845 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1846 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1847 */
  "AEC_DISP_REP_DOOR",                                        /* 1848 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1849 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1850 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1851 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1852 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1853 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1854 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1855 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1856 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1857 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1858 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1859 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1860 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1861 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1862 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1863 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1864 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1865 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1866 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1867 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1868 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1869 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1870 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1871 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1872 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1873 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1874 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1875 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1876 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1877 */
  "AEC_DISP_REP_OPENING",                                     /* 1878 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1879 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1880 */
  "AEC_DISP_REP_POLYGON",                                     /* 1881 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1882 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1883 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1884 */
  "AEC_DISP_REP_RAILING",                                     /* 1885 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1886 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1887 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1888 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1889 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1890 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1891 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1892 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1893 */
  "AEC_DISP_REP_ROOF",                                        /* 1894 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1895 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1896 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1897 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1898 */
  "AEC_DISP_REP_SET",                                         /* 1899 */
  "AEC_DISP_REP_SLAB",                                        /* 1900 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1901 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1902 */
  "AEC_DISP_REP_SLICE",                                       /* 1903 */
  "AEC_DISP_REP_SPACE",                                       /* 1904 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1905 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1906 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1907 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1908 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1909 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1910 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1911 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1912 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1913 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1914 */
  "AEC_DISP_REP_STAIR",                                       /* 1915 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1916 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1917 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1918 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1919 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1920 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1921 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1922 */
  "AEC_DISP_REP_WALL",                                        /* 1923 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1924 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1925 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1926 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1927 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1928 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1929 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1930 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1931 */
  "AEC_DISP_REP_WINDOW",                                      /* 1932 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1933 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1934 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1935 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1936 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1937 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1938 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 1939 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 1940 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 1941 */
  "AEC_DISP_REP_ZONE",                                        /* 1942 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 1943 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 1944 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 1945 */
  "AEC_DISPREPWALLXSECTION",                                  /* 1946 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 1947 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 1948 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 1949 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 1950 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 1951 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 1952 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 1953 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 1954 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 1955 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 1956 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 1957 */
  "AEC_DOOR",                                                 /* 1958 */
  "AEC_DOOR_STYLE",                                           /* 1959 */
  "AEC_ENDCAP_STYLE",                                         /* 1960 */
  "AEC_ENTITY",                                               /* 1961 */
  "AEC_ENT_REF",                                              /* 1962 */
  "AEC_FRAME_DEF",                                            /* 1963 */
  "AEC_GEO",                                                  /* 1964 */
  "AEC_GRID_ASSEMBLY",                                        /* 1965 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 1966 */
  "AEC_LAYERKEY_STYLE",                                       /* 1967 */
  "AEC_LAYOUT_CURVE",                                         /* 1968 */
  "AEC_LAYOUT_GRID2D",                                        /* 1969 */
  "AEC_LAYOUT_GRID3D",                                        /* 1970 */
  "AEC_LAYOUT_TOOL",                                          /* 1971 */
  "AEC_LIST_DEF",                                             /* 1972 */
  "AEC_LIST_ITEM",                                            /* 1973 */
  "AEC_MASKBLOCK_DEF",                                        /* 1974 */
  "AEC_MASKBLOCK_REF",                                        /* 1975 */
  "AEC_MASS_ELEM",                                            /* 1976 */
  "AEC_MASS_ELEM_STYLE",                                      /* 1977 */
  "AEC_MASS_GROUP",                                           /* 1978 */
  "AEC_MATERIAL_DEF",                                         /* 1979 */
  "AEC_MVBLOCK_DEF",                                          /* 1980 */
  "AEC_MVBLOCK_REF",                                          /* 1981 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 1982 */
  "AEC_OBJECT",                                               /* 1983 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 1984 */
  "AEC_OPENFILLER",                                           /* 1985 */
  "AEC_OPENING",                                              /* 1986 */
  "AEC_OPENINGBASE",                                          /* 1987 */
  "AEC_POINT",                                                /* 1988 */
  "AEC_POLYGON",                                              /* 1989 */
  "AEC_POLYGON_STYLE",                                        /* 1990 */
  "AEC_PROFILE_DEF",                                          /* 1991 */
  "AEC_PROPERTY_SET_DEF",                                     /* 1992 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 1993 */
  "AEC_RAILING",                                              /* 1994 */
  "AEC_RAILING_STYLE",                                        /* 1995 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 1996 */
  "AEC_REF_DOC",                                              /* 1997 */
  "AEC_ROOF",                                                 /* 1998 */
  "AEC_ROOFSLAB",                                             /* 1999 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2000 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2001 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2002 */
  "AEC_SCHEDULE_TABLE",                                       /* 2003 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2004 */
  "AEC_SLAB",                                                 /* 2005 */
  "AEC_SLABBASE",                                             /* 2006 */
  "AEC_SLABEDGE_STYLE",                                       /* 2007 */
  "AEC_SLAB_STYLE",                                           /* 2008 */
  "AEC_SLICE",                                                /* 2009 */
  "AEC_SPACE",                                                /* 2010 */
  "AEC_SPACE_BOUNDARY",                                       /* 2011 */
  "AEC_SPACE_STYLES",                                         /* 2012 */
  "AEC_STAIR",                                                /* 2013 */
  "AEC_STAIR_STYLE",                                          /* 2014 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2015 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2016 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2017 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2018 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2019 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2020 */
  "AEC_TEXT_NOTE",                                            /* 2021 */
  "AEC_VARS",                                                 /* 2022 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2023 */
  "AEC_VARS_ARCHBASE",                                        /* 2024 */
  "AEC_VARS_DWG_SETUP",                                       /* 2025 */
  "AEC_VARS_MUNICH",                                          /* 2026 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2027 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2028 */
  "AEC_WALL",                                                 /* 2029 */
  "AEC_WALLMOD_STYLE",                                        /* 2030 */
  "AEC_WALL_STYLE",                                           /* 2031 */
  "AEC_WINDOW",                                               /* 2032 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2033 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2034 */
  "AEC_WINDOW_STYLE",                                         /* 2035 */
  "AEC_ZONE",                                                 /* 2036 */
  "ALIGNMENTGRIPENTITY",                                      /* 2037 */
  "AMCONTEXTMGR",                                             /* 2038 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2039 */
  "AMDTADMENUSTATE",                                          /* 2040 */
  "AMDTAMMENUSTATE",                                          /* 2041 */
  "AMDTANNOTATIONLABEL",                                      /* 2042 */
  "AMDTBROWSERDBTAB",                                         /* 2043 */
  "AMDTDETAILSYM",                                            /* 2044 */
  "AMDTDETAILSYMLABEL",                                       /* 2045 */
  "AMDTDMMENUSTATE",                                          /* 2046 */
  "AMDTEDGELIBOBJECT",                                        /* 2047 */
  "AMDTEDGELIBRARY",                                          /* 2048 */
  "AMDTEDGESTANDARDDIN",                                      /* 2049 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2050 */
  "AMDTEDGESTANDARDGB",                                       /* 2051 */
  "AMDTEDGESTANDARDGOST",                                     /* 2052 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2053 */
  "AMDTEDGESTANDARDISO",                                      /* 2054 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2055 */
  "AMDTEDGESTANDARDJIS",                                      /* 2056 */
  "AMDTEDGESYM",                                              /* 2057 */
  "AMDTFCFLIBOBJECT",                                         /* 2058 */
  "AMDTFCFLIBRARY",                                           /* 2059 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2060 */
  "AMDTGROUPOBJECT",                                          /* 2061 */
  "AMDTINTERNALREACTOR",                                      /* 2062 */
  "AMDTITEMFILTER",                                           /* 2063 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2064 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2065 */
  "AMDTITEMFILTERPARTS",                                      /* 2066 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2067 */
  "AMDTJOINTLIBOBJECT",                                       /* 2068 */
  "AMDTJOINTLIBRARY",                                         /* 2069 */
  "AMDTMCOMMENUSTATE",                                        /* 2070 */
  "AMDTMENUSTATEMGR",                                         /* 2071 */
  "AMDTNAMEDATTR",                                            /* 2072 */
  "AMDTNOTE",                                                 /* 2073 */
  "AMDTNOTETEMPLATEDB",                                       /* 2074 */
  "AMDTRANGEFLTR",                                            /* 2075 */
  "AMDTSECTIONSYM",                                           /* 2076 */
  "AMDTSECTIONSYMLABEL",                                      /* 2077 */
  "AMDTSHEETFLTR",                                            /* 2078 */
  "AMDTSURFPROCESS",                                          /* 2079 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2080 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2081 */
  "AMDTSYSATTR",                                              /* 2082 */
  "AMDTVIEWFLTR",                                             /* 2083 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2084 */
  "AMDTWELDINGLIBRARY",                                       /* 2085 */
  "AMGCAMSYMDIAGRAM",                                         /* 2086 */
  "AMGCAMSYMFLATCAM",                                         /* 2087 */
  "AMGCAMSYMFOLLOWER",                                        /* 2088 */
  "AMGCAMSYMTABLE",                                           /* 2089 */
  "AMGOBJPROPCFG",                                            /* 2090 */
  "AMGSETTINGSOBJ",                                           /* 2091 */
  "AMIMASTER",                                                /* 2092 */
  "AM_ADCIRCTRLINE",                                          /* 2093 */
  "AM_ADLINCTRLINE",                                          /* 2094 */
  "AM_BASE_VIEW",                                             /* 2095 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2096 */
  "AM_CLDFLTS",                                               /* 2097 */
  "AM_DRAWING_MGR",                                           /* 2098 */
  "AM_DWGMGR_NAME",                                           /* 2099 */
  "AM_DWG_DOCUMENT",                                          /* 2100 */
  "AM_DWG_SHEET",                                             /* 2101 */
  "AM_DWG_VIEWPORT",                                          /* 2102 */
  "AM_GREF_AXIS",                                             /* 2103 */
  "AM_GREF_PLANE",                                            /* 2104 */
  "AM_ORTHO_VIEW",                                            /* 2105 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2106 */
  "AM_VIEWDIMDIAMETER",                                       /* 2107 */
  "AM_VIEWDIMLINEAR",                                         /* 2108 */
  "AM_VIEWDIMPARMAP",                                         /* 2109 */
  "BINRECORD",                                                /* 2110 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2111 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2112 */
  "CATALOGSTATE",                                             /* 2113 */
  "CBROWSERAPPOBJECT",                                        /* 2114 */
  "DEPMGR",                                                   /* 2115 */
  "DMBASEELEMENT",                                            /* 2116 */
  "DMDEFAULTSTYLE",                                           /* 2117 */
  "DMLEGEND",                                                 /* 2118 */
  "DMMAP",                                                    /* 2119 */
  "DMMAPMANAGER",                                             /* 2120 */
  "DMSTYLECATEGORY",                                          /* 2121 */
  "DMSTYLELIBRARY",                                           /* 2122 */
  "DMSTYLEREFERENCE",                                         /* 2123 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2124 */
  "DMSURROGATESTYLESETS",                                     /* 2125 */
  "DM_PLACEHOLDER",                                           /* 2126 */
  "EXACTERMXREFMAP",                                          /* 2127 */
  "EXACXREFPANELOBJECT",                                      /* 2128 */
  "EXPO_NOTIFYBLOCK",                                         /* 2129 */
  "EXPO_NOTIFYHALL",                                          /* 2130 */
  "EXPO_NOTIFYPILLAR",                                        /* 2131 */
  "EXPO_NOTIFYSTAND",                                         /* 2132 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2133 */
  "GSMANAGER",                                                /* 2134 */
  "IRD_DSC_DICT",                                             /* 2135 */
  "IRD_DSC_RECORD",                                           /* 2136 */
  "IRD_OBJ_RECORD",                                           /* 2137 */
  "MAPFSMRVOBJECT",                                           /* 2138 */
  "MAPGWSUNDOOBJECT",                                         /* 2139 */
  "MAPIAMMODULE",                                             /* 2140 */
  "MAPIAMMOUDLE",                                             /* 2141 */
  "MAPMETADATAOBJECT",                                        /* 2142 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2143 */
  "McDbContainer2",                                           /* 2144 */
  "McDbMarker",                                               /* 2145 */
  "NAMEDAPPL",                                                /* 2146 */
  "NEWSTDPARTPARLIST",                                        /* 2147 */
  "NOTEPOSITION",                                             /* 2148 */
  "OBJCLONER",                                                /* 2149 */
  "PARAMMGR",                                                 /* 2150 */
  "PARAMSCOPE",                                               /* 2151 */
  "PILLAR",                                                   /* 2152 */
  "STDPART2D",                                                /* 2153 */
  "TCH_ARROW",                                                /* 2154 */
  "TCH_AXIS_LABEL",                                           /* 2155 */
  "TCH_BLOCK_INSERT",                                         /* 2156 */
  "TCH_COLUMN",                                               /* 2157 */
  "TCH_DBCONFIG",                                             /* 2158 */
  "TCH_DIMENSION2",                                           /* 2159 */
  "TCH_DRAWINGINDEX",                                         /* 2160 */
  "TCH_HANDRAIL",                                             /* 2161 */
  "TCH_LINESTAIR",                                            /* 2162 */
  "TCH_OPENING",                                              /* 2163 */
  "TCH_RECTSTAIR",                                            /* 2164 */
  "TCH_SLAB",                                                 /* 2165 */
  "TCH_SPACE",                                                /* 2166 */
  "TCH_TEXT",                                                 /* 2167 */
  "TCH_WALL",                                                 /* 2168 */
  "TGrupoPuntos",                                             /* 2169 */
  "VAACIMAGEINVENTORY",                                       /* 2170 */
  "VAACXREFPANELOBJECT",                                      /* 2171 */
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
  "ACSH_SWEEP_CLASS",                                         /* 535 */
  "ACSH_TORUS_CLASS",                                         /* 536 */
  "ACSH_WEDGE_CLASS",                                         /* 537 */
  "ACDB_ALDIMOBJECTCONTEXTDATA_CLASS",                        /* 538 */
  "ALIGNMENTPARAMETERENTITY",                                 /* 539 */
  "AM_VIEW_DISPLAY",                                          /* 540 */
  "AM_VIEW_SELECT_FILTER",                                    /* 541 */
  "AM_VWNOTEADAPTER",                                         /* 542 */
  "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",                       /* 543 */
  "ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS",                   /* 544 */
  "ARCALIGNEDTEXT",                                           /* 545 */
  "ARC_DIMENSION",                                            /* 546 */
  "ACDBASSOC2DCONSTRAINTGROUP",                               /* 547 */
  "ACDBASSOC3POINTANGULARDIMACTIONBODY",                      /* 548 */
  "ACDBASSOCACTION",                                          /* 549 */
  "ACDBASSOCACTIONPARAM",                                     /* 550 */
  "ACDBASSOCALIGNEDDIMACTIONBODY",                            /* 551 */
  "ACDBASSOCARRAYACTIONBODY",                                 /* 552 */
  "ACDBASSOCARRAYMODIFYACTIONBODY",                           /* 553 */
  "ACDBASSOCARRAYMODIFYPARAMETERS",                           /* 554 */
  "ACDBASSOCARRAYPATHPARAMETERS",                             /* 555 */
  "ACDBASSOCARRAYPOLARPARAMETERS",                            /* 556 */
  "ACDBASSOCARRAYRECTANGULARPARAMETERS",                      /* 557 */
  "ACDBASSOCASMBODYACTIONPARAM",                              /* 558 */
  "ACDBASSOCBLENDSURFACEACTIONBODY",                          /* 559 */
  "ACDBASSOCCOMPOUNDACTIONPARAM",                             /* 560 */
  "ACDBASSOCDEPENDENCY",                                      /* 561 */
  "ACDBASSOCDIMDEPENDENCYBODY",                               /* 562 */
  "ACDBASSOCEDGEACTIONPARAM",                                 /* 563 */
  "ACDBASSOCEDGECHAMFERACTIONBODY",                           /* 564 */
  "ACDBASSOCEDGEFILLETACTIONBODY",                            /* 565 */
  "ACDBASSOCEXTENDSURFACEACTIONBODY",                         /* 566 */
  "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",                       /* 567 */
  "ACDBASSOCFACEACTIONPARAM",                                 /* 568 */
  "ACDBASSOCFILLETSURFACEACTIONBODY",                         /* 569 */
  "ACDBASSOCGEOMDEPENDENCY",                                  /* 570 */
  "ACDBASSOCLOFTEDSURFACEACTIONBODY",                         /* 571 */
  "ACDBASSOCMLEADERACTIONBODY",                               /* 572 */
  "ACDBASSOCNETWORK",                                         /* 573 */
  "ACDBASSOCNETWORKSURFACEACTIONBODY",                        /* 574 */
  "ACDBASSOCOBJECTACTIONPARAM",                               /* 575 */
  "ACDBASSOCOFFSETSURFACEACTIONBODY",                         /* 576 */
  "ACDBASSOCORDINATEDIMACTIONBODY",                           /* 577 */
  "ACDBASSOCOSNAPPOINTREFACTIONPARAM",                        /* 578 */
  "ACDBASSOCPATCHSURFACEACTIONBODY",                          /* 579 */
  "ACDBASSOCPATHACTIONPARAM",                                 /* 580 */
  "ACDBASSOCPERSSUBENTMANAGER",                               /* 581 */
  "ACDBASSOCPLANESURFACEACTIONBODY",                          /* 582 */
  "ACDBASSOCPOINTREFACTIONPARAM",                             /* 583 */
  "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",                    /* 584 */
  "ACDBASSOCREVOLVEDSURFACEACTIONBODY",                       /* 585 */
  "ACDBASSOCROTATEDDIMACTIONBODY",                            /* 586 */
  "ACDBASSOCSWEPTSURFACEACTIONBODY",                          /* 587 */
  "ACDBASSOCTRIMSURFACEACTIONBODY",                           /* 588 */
  "ACDBASSOCVALUEDEPENDENCY",                                 /* 589 */
  "ACDBASSOCVARIABLE",                                        /* 590 */
  "ACDBASSOCVERTEXACTIONPARAM",                               /* 591 */
  "BASEPOINTPARAMETERENTITY",                                 /* 592 */
  "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",                       /* 593 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 594 */
  "BLOCKALIGNMENTGRIP",                                       /* 595 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 596 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 597 */
  "BLOCKARRAYACTION",                                         /* 598 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 599 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 600 */
  "BLOCKFLIPACTION",                                          /* 601 */
  "BLOCKFLIPGRIP",                                            /* 602 */
  "BLOCKFLIPPARAMETER",                                       /* 603 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 604 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 605 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 606 */
  "BLOCKLINEARGRIP",                                          /* 607 */
  "BLOCKLINEARPARAMETER",                                     /* 608 */
  "BLOCKLOOKUPACTION",                                        /* 609 */
  "BLOCKLOOKUPGRIP",                                          /* 610 */
  "BLOCKLOOKUPPARAMETER",                                     /* 611 */
  "BLOCKMOVEACTION",                                          /* 612 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 613 */
  "BLOCKPOINTPARAMETER",                                      /* 614 */
  "BLOCKPOLARGRIP",                                           /* 615 */
  "BLOCKPOLARPARAMETER",                                      /* 616 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 617 */
  "BLOCKPROPERTIESTABLE",                                     /* 618 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 619 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 620 */
  "ACDB_BLOCKREPRESENTATION_DATA",                            /* 621 */
  "BLOCKROTATEACTION",                                        /* 622 */
  "BLOCKROTATIONGRIP",                                        /* 623 */
  "BLOCKROTATIONPARAMETER",                                   /* 624 */
  "BLOCKSCALEACTION",                                         /* 625 */
  "BLOCKSTRETCHACTION",                                       /* 626 */
  "BLOCKUSERPARAMETER",                                       /* 627 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 628 */
  "BLOCKVISIBILITYGRIP",                                      /* 629 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 630 */
  "BLOCKXYGRIP",                                              /* 631 */
  "BLOCKXYPARAMETER",                                         /* 632 */
  "CAMERA",                                                   /* 633 */
  "CELLSTYLEMAP",                                             /* 634 */
  "CONTEXTDATAMANAGER",                                       /* 635 */
  "CSACDOCUMENTOPTIONS",                                      /* 636 */
  "ACDBCURVEPATH",                                            /* 637 */
  "DATALINK",                                                 /* 638 */
  "DATATABLE",                                                /* 639 */
  "DBCOLOR",                                                  /* 640 */
  "ACDBDETAILVIEWSTYLE",                                      /* 641 */
  "DGNDEFINITION",                                            /* 642 */
  "DGNUNDERLAY",                                              /* 643 */
  "DICTIONARYVAR",                                            /* 644 */
  "ACDBDICTIONARYWDFLT",                                      /* 645 */
  "DIMASSOC",                                                 /* 646 */
  "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",                        /* 647 */
  "DWFDEFINITION",                                            /* 648 */
  "DWFUNDERLAY",                                              /* 649 */
  "ACDB_DYNAMICBLOCKPROXYNODE",                               /* 650 */
  "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",                  /* 651 */
  "ACAD_EVALUATION_GRAPH",                                    /* 652 */
  "EXTRUDEDSURFACE",                                          /* 653 */
  "ACDB_FCFOBJECTCONTEXTDATA_CLASS",                          /* 654 */
  "FIELD",                                                    /* 655 */
  "FIELDLIST",                                                /* 656 */
  "FLIPPARAMETERENTITY",                                      /* 657 */
  "FLIPACTIONENTITY",                                         /* 658 */
  "GEODATA",                                                  /* 659 */
  "GEOMAPIMAGE",                                              /* 660 */
  "POSITIONMARKER",                                           /* 661 */
  "GRADIENT_BACKGROUND",                                      /* 662 */
  "GROUND_PLANE_BACKGROUND",                                  /* 663 */
  "HELIX",                                                    /* 664 */
  "RAPIDRTRENDERENVIRONMENT",                                 /* 665 */
  "IDBUFFER",                                                 /* 666 */
  "IMAGE",                                                    /* 667 */
  "IMAGEDEF",                                                 /* 668 */
  "IMAGEDEF_REACTOR",                                         /* 669 */
  "IMAGE_BACKGROUND",                                         /* 670 */
  "IM_STATIC_MAN",                                            /* 671 */
  "INDEX",                                                    /* 672 */
  "LARGE_RADIAL_DIMENSION",                                   /* 673 */
  "LAYER_FILTER",                                             /* 674 */
  "LAYER_INDEX",                                              /* 675 */
  "LAYOUTPRINTCONFIG",                                        /* 676 */
  "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",                       /* 677 */
  "LIGHT",                                                    /* 678 */
  "LIGHTLIST",                                                /* 679 */
  "LINEARPARAMETERENTITY",                                    /* 680 */
  "LOFTEDSURFACE",                                            /* 681 */
  "MATERIAL",                                                 /* 682 */
  "MENTALRAYRENDERSETTINGS",                                  /* 683 */
  "MESH",                                                     /* 684 */
  "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",                      /* 685 */
  "MLEADERSTYLE",                                             /* 686 */
  "MOVEACTIONENTITY",                                         /* 687 */
  "ACDBMOTIONPATH",                                           /* 688 */
  "MPOLYGON",                                                 /* 689 */
  "ACDB_MTEXTATTRIBUTEOBJECTCONTEXTDATA_CLASS",               /* 690 */
  "ACDB_MTEXTOBJECTCONTEXTDATA_CLASS",                        /* 691 */
  "MULTILEADER",                                              /* 692 */
  "COORDINATION_MODEL",                                       /* 693 */
  "ACDBNAVISWORKSMODELDEF",                                   /* 694 */
  "NPOCOLLECTION",                                            /* 695 */
  "NURBSURFACE",                                              /* 696 */
  "OBJECT_PTR",                                               /* 697 */
  "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",                       /* 698 */
  "PARTIAL_VIEWING_INDEX",                                    /* 699 */
  "PDFDEFINITION",                                            /* 700 */
  "PDFUNDERLAY",                                              /* 701 */
  "ACDBPERSSUBENTMANAGER",                                    /* 702 */
  "PLANESURFACE",                                             /* 703 */
  "PLOTSETTINGS",                                             /* 704 */
  "POINTCLOUD",                                               /* 705 */
  "ACDBPOINTCLOUDCOLORMAP",                                   /* 706 */
  "POINTCLOUDDEF",                                            /* 707 */
  "POINTCLOUDDEFEX",                                          /* 708 */
  "POINTCLOUDDEF_REACTOR",                                    /* 709 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 710 */
  "POINTCLOUDEX",                                             /* 711 */
  "POINTPARAMETERENTITY",                                     /* 712 */
  "ACDBPOINTPATH",                                            /* 713 */
  "POLARGRIPENTITY",                                          /* 714 */
  "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",                      /* 715 */
  "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",                        /* 716 */
  "RAPIDRTRENDERSETTINGS",                                    /* 717 */
  "RASTERVARIABLES",                                          /* 718 */
  "RENDERENTRY",                                              /* 719 */
  "RENDERENVIRONMENT",                                        /* 720 */
  "RENDERGLOBAL",                                             /* 721 */
  "RENDERSETTINGS",                                           /* 722 */
  "REVOLVEDSURFACE",                                          /* 723 */
  "ROTATIONPARAMETERENTITY",                                  /* 724 */
  "ROTATEACTIONENTITY",                                       /* 725 */
  "RTEXT",                                                    /* 726 */
  "SCALE",                                                    /* 727 */
  "SCALEACTIONENTITY",                                        /* 728 */
  "SECTIONOBJECT",                                            /* 729 */
  "ACDBSECTIONVIEWSTYLE",                                     /* 730 */
  "SECTION_MANAGER",                                          /* 731 */
  "SECTION_SETTINGS",                                         /* 732 */
  "SKYLIGHT_BACKGROUND",                                      /* 733 */
  "SOLID_BACKGROUND",                                         /* 734 */
  "SORTENTSTABLE",                                            /* 735 */
  "SPATIAL_FILTER",                                           /* 736 */
  "SPATIAL_INDEX",                                            /* 737 */
  "STRETCHACTIONENTITY",                                      /* 738 */
  "SUN",                                                      /* 739 */
  "SUNSTUDY",                                                 /* 740 */
  "SWEPTSURFACE",                                             /* 741 */
  "SYSTEM_VAR_BASE",                                          /* 742 */
  "ACAD_TABLE",                                               /* 743 */
  "TABLECONTENT",                                             /* 744 */
  "TABLEGEOMETRY",                                            /* 745 */
  "TABLESTYLE",                                               /* 746 */
  "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",                         /* 747 */
  "TVDEVICEPROPERTIES",                                       /* 748 */
  "VISIBILITYGRIPENTITY",                                     /* 749 */
  "VISIBILITYPARAMETERENTITY",                                /* 750 */
  "VISUALSTYLE",                                              /* 751 */
  "WIPEOUT",                                                  /* 752 */
  "WIPEOUTVARIABLES",                                         /* 753 */
  "EXACXREFPANELOBJECT",                                      /* 754 */
  "XYPARAMETERENTITY",                                        /* 755 */
  "BREAKDATA",                                                /* 756 */
  "BREAKPOINTREF",                                            /* 757 */
  "FLIPGRIPENTITY",                                           /* 758 */
  "LINEARGRIPENTITY",                                         /* 759 */
  "ROTATIONGRIPENTITY",                                       /* 760 */
  "XYGRIPENTITY",                                             /* 761 */
  "3DLINE",                                                   /* 762 */
  "REPEAT",                                                   /* 763 */
  "ENDREP",                                                   /* 764 */
  "JUMP",                                                     /* 765 */
  "LOAD",                                                     /* 766 */
  "ABSHDRAWINGSETTINGS",                                      /* 767 */
  "ACAECUSTOBJ",                                              /* 768 */
  "ACAEEEMGROBJ",                                             /* 769 */
  "ACAMCOMP",                                                 /* 770 */
  "ACAMCOMPDEF",                                              /* 771 */
  "ACAMCOMPDEFMGR",                                           /* 772 */
  "ACAMCOMPENT",                                              /* 773 */
  "ACAMCOMPENTCLONE",                                         /* 774 */
  "ACAMCONTEXT",                                              /* 775 */
  "ACAMCONTEXTMODELER",                                       /* 776 */
  "ACMBOMSTANDARDANSI",                                       /* 777 */
  "ACMBOMSTANDARDBSI",                                        /* 778 */
  "ACMBOMSTANDARDCSN",                                        /* 779 */
  "ACMBOMSTANDARDDIN",                                        /* 780 */
  "ACMBOMSTANDARDGB",                                         /* 781 */
  "ACMBOMSTANDARDGOST",                                       /* 782 */
  "ACMBOMSTANDARDISO",                                        /* 783 */
  "ACMBOMSTANDARDJIS",                                        /* 784 */
  "ACAMGDIMSTD",                                              /* 785 */
  "ACAMGFILTERDAT",                                           /* 786 */
  "ACAMGFILTEREDHOLECHART",                                   /* 787 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 788 */
  "ACAMGHOLECHARTORIGIN",                                     /* 789 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 790 */
  "ACAMGHOLECHARTPOINT",                                      /* 791 */
  "ACAMGHOLECHARTSTDANSI",                                    /* 792 */
  "ACAMGHOLECHARTSTDBSI",                                     /* 793 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 794 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 795 */
  "ACAMGHOLECHARTSTDGB",                                      /* 796 */
  "ACAMGHOLECHARTSTDGOST",                                    /* 797 */
  "ACAMGHOLECHARTSTDISO",                                     /* 798 */
  "ACAMGHOLECHARTSTDJIS",                                     /* 799 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 800 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 801 */
  "ACAMGHOLECHARTSTDISO",                                     /* 802 */
  "ACAMGLAYSTD",                                              /* 803 */
  "ACAMGRCOMPDEF",                                            /* 804 */
  "ACAMGRCOMPDEFSET",                                         /* 805 */
  "ACAMGTITLESTD",                                            /* 806 */
  "ACAMMVDBACKUPOBJECT",                                      /* 807 */
  "ACAMPROJECT",                                              /* 808 */
  "ACAMSHAFTCOMPDEF",                                         /* 809 */
  "ACAMSTDPCOMPDEF",                                          /* 810 */
  "ACAMWBLOCKTEMPENTS",                                       /* 811 */
  "ACARRAYJIGENTITY",                                         /* 812 */
  "ACCMCONTEXT",                                              /* 813 */
  "ACDBCIRCARCRES",                                           /* 814 */
  "ACDBCYLINDERRES",                                          /* 815 */
  "ACDBDATTGTRES",                                            /* 816 */
  "ACDBDIMENSIONRES",                                         /* 817 */
  "ACDBELLIPSERES",                                           /* 818 */
  "ACDBENTITYCACHE",                                          /* 819 */
  "ACDBFCFRES",                                               /* 820 */
  "ACDBLINERES",                                              /* 821 */
  "ACDBNURBCURVERES",                                         /* 822 */
  "ACDBOPPOLYLINERES",                                        /* 823 */
  "ACDBPOINTRES",                                             /* 824 */
  "ACDBPOLYLINERES",                                          /* 825 */
  "ACDBRESOBJECT",                                            /* 826 */
  "ACDBSOLCIRCARCRES",                                        /* 827 */
  "ACDBSOLELLIPEDGERES",                                      /* 828 */
  "ACDBSOLLINEDGRES",                                         /* 829 */
  "ACDBSOLPLANERES",                                          /* 830 */
  "ACDBSOLSPLINEEDGERES",                                     /* 831 */
  "ACDBSTDPARTRES_ARC",                                       /* 832 */
  "ACDBSTDPARTRES_LINE",                                      /* 833 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 834 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 835 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 836 */
  "ACGREFACADMASTER",                                         /* 837 */
  "ACGREFMASTER",                                             /* 838 */
  "ACIMDBLSTATICVAR",                                         /* 839 */
  "ACIMINTSTATICVAR",                                         /* 840 */
  "ACIMINTSYSVAR",                                            /* 841 */
  "ACIMREALSYSVAR",                                           /* 842 */
  "ACIMSTATICVAR",                                            /* 843 */
  "ACIMSTRSTATICVAR",                                         /* 844 */
  "ACIMSTRSYSVAR",                                            /* 845 */
  "ACIMSYSVARMAN",                                            /* 846 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 847 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 848 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 849 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 850 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 851 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 852 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 853 */
  "ACMAPLEGENDDBOBJECT",                                      /* 854 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 855 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 856 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 857 */
  "ACMBALLOON",                                               /* 858 */
  "ACMBOM",                                                   /* 859 */
  "ACMBOMROW",                                                /* 860 */
  "ACMBOMROWSTRUCT",                                          /* 861 */
  "ACMBOMSTANDARDANSI",                                       /* 862 */
  "ACMBOMSTANDARDCSN",                                        /* 863 */
  "ACMBOMSTANDARDDIN",                                        /* 864 */
  "ACMBOMSTANDARDISO",                                        /* 865 */
  "ACMCENTERLINESTANDARDANSI",                                /* 866 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 867 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 868 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 869 */
  "ACMCENTERLINESTANDARDGB",                                  /* 870 */
  "ACMCENTERLINESTANDARDISO",                                 /* 871 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 872 */
  "ACMDATADICTIONARY",                                        /* 873 */
  "ACMDATAENTRY",                                             /* 874 */
  "ACMDATAENTRYBLOCK",                                        /* 875 */
  "ACMDATAENTRYPART",                                         /* 876 */
  "ACMDATUMID",                                               /* 877 */
  "ACMDATUMSTANDARDANSI",                                     /* 878 */
  "ACMDATUMSTANDARDBSI",                                      /* 879 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 880 */
  "ACMDATUMSTANDARDCSN",                                      /* 881 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 882 */
  "ACMDATUMSTANDARDDIN",                                      /* 883 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 884 */
  "ACMDATUMSTANDARDGB",                                       /* 885 */
  "ACMDATUMSTANDARDGOST",                                     /* 886 */
  "ACMDATUMSTANDARDISO",                                      /* 887 */
  "ACMDATUMSTANDARDISO2012",                                  /* 888 */
  "ACMDATUMSTANDARDJIS",                                      /* 889 */
  "ACMDATUMTARGET",                                           /* 890 */
  "ACMDETAILSTANDARDANSI",                                    /* 891 */
  "ACMDETAILSTANDARDBSI",                                     /* 892 */
  "ACMDETAILSTANDARDCSN",                                     /* 893 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 894 */
  "ACMDETAILSTANDARDDIN",                                     /* 895 */
  "ACMDETAILSTANDARDGB",                                      /* 896 */
  "ACMDETAILSTANDARDGOST",                                    /* 897 */
  "ACMDETAILSTANDARDISO",                                     /* 898 */
  "ACMDETAILSTANDARDJIS",                                     /* 899 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 900 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 901 */
  "ACMEDGRAPH",                                               /* 902 */
  "ACMEDGRNODE",                                              /* 903 */
  "ACMEDRAWINGMAN",                                           /* 904 */
  "ACMEVIEW",                                                 /* 905 */
  "ACME_DATABASE",                                            /* 906 */
  "ACME_DOCUMENT",                                            /* 907 */
  "ACMFCFRAME",                                               /* 908 */
  "ACMFCFSTANDARDANSI",                                       /* 909 */
  "ACMFCFSTANDARDANSI82",                                     /* 910 */
  "ACMFCFSTANDARDBSI",                                        /* 911 */
  "ACMFCFSTANDARDBSI2013",                                    /* 912 */
  "ACMFCFSTANDARDCSN",                                        /* 913 */
  "ACMFCFSTANDARDCSN2013",                                    /* 914 */
  "ACMFCFSTANDARDDIN",                                        /* 915 */
  "ACMFCFSTANDARDDIN2008",                                    /* 916 */
  "ACMFCFSTANDARDGB",                                         /* 917 */
  "ACMFCFSTANDARDGB2008",                                     /* 918 */
  "ACMFCFSTANDARDGOST",                                       /* 919 */
  "ACMFCFSTANDARDISO",                                        /* 920 */
  "ACMFCFSTANDARDISO2004",                                    /* 921 */
  "ACMFCFSTANDARDISO2012",                                    /* 922 */
  "ACMFCFSTANDARDJIS",                                        /* 923 */
  "ACMFCFSTANDARDJIS98",                                      /* 924 */
  "ACMFEATID",                                                /* 925 */
  "ACMIDSTANDARDANSI",                                        /* 926 */
  "ACMIDSTANDARDANSI82",                                      /* 927 */
  "ACMIDSTANDARDBSI",                                         /* 928 */
  "ACMIDSTANDARDBSI2013",                                     /* 929 */
  "ACMIDSTANDARDCSN",                                         /* 930 */
  "ACMIDSTANDARDCSN2013",                                     /* 931 */
  "ACMIDSTANDARDDIN",                                         /* 932 */
  "ACMIDSTANDARDDIN2008",                                     /* 933 */
  "ACMIDSTANDARDDIN2012",                                     /* 934 */
  "ACMIDSTANDARDGB",                                          /* 935 */
  "ACMIDSTANDARDGB2008",                                      /* 936 */
  "ACMIDSTANDARDGOST",                                        /* 937 */
  "ACMIDSTANDARDISO",                                         /* 938 */
  "ACMIDSTANDARDISO2004",                                     /* 939 */
  "ACMIDSTANDARDISO2012",                                     /* 940 */
  "ACMIDSTANDARDJIS",                                         /* 941 */
  "ACMIDSTANDARDJIS",                                         /* 942 */
  "ACMJOINT",                                                 /* 943 */
  "ACMJOINTSTANDARDGOST",                                     /* 944 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 945 */
  "ACMNOTESTANDARDANSI",                                      /* 946 */
  "ACMNOTESTANDARDBSI",                                       /* 947 */
  "ACMNOTESTANDARDCSN",                                       /* 948 */
  "ACMNOTESTANDARDDIN",                                       /* 949 */
  "ACMNOTESTANDARDGB",                                        /* 950 */
  "ACMNOTESTANDARDGOST",                                      /* 951 */
  "ACMNOTESTANDARDISO",                                       /* 952 */
  "ACMNOTESTANDARDJIS",                                       /* 953 */
  "ACMPARAMPROPMGR",                                          /* 954 */
  "ACMPARTLIST",                                              /* 955 */
  "ACMPARTREF",                                               /* 956 */
  "ACMPICKOBJ",                                               /* 957 */
  "ACMPPTEMPLATEMGR",                                         /* 958 */
  "ACMPPVIEWDATAFILER",                                       /* 959 */
  "ACMSECTIONSTANDARDANSI",                                   /* 960 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 961 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 962 */
  "ACMSECTIONSTANDARDDIN",                                    /* 963 */
  "ACMSECTIONSTANDARDISO",                                    /* 964 */
  "ACMSECTIONSTANDARDISO2001",                                /* 965 */
  "ACMSECTIONSTANDARDANSI",                                   /* 966 */
  "ACMSECTIONSTANDARDBSI",                                    /* 967 */
  "ACMSECTIONSTANDARDBSI2001",                                /* 968 */
  "ACMSECTIONSTANDARDCSN",                                    /* 969 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 970 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 971 */
  "ACMSECTIONSTANDARDDIN",                                    /* 972 */
  "ACMSECTIONSTANDARDGB",                                     /* 973 */
  "ACMSECTIONSTANDARDGB1998",                                 /* 974 */
  "ACMSECTIONSTANDARDGOST",                                   /* 975 */
  "ACMSECTIONSTANDARDISO",                                    /* 976 */
  "ACMSECTIONSTANDARDISO2001",                                /* 977 */
  "ACMSECTIONSTANDARDJIS",                                    /* 978 */
  "ACMSTANDARDANSI",                                          /* 979 */
  "ACMSTANDARDBSI",                                           /* 980 */
  "ACMSTANDARDCSN",                                           /* 981 */
  "ACMSTANDARDDIN",                                           /* 982 */
  "ACMSTANDARDGB",                                            /* 983 */
  "ACMSTANDARDGOST",                                          /* 984 */
  "ACMSTANDARDISO",                                           /* 985 */
  "ACMSTANDARDJIS",                                           /* 986 */
  "ACMSURFSTANDARDANSI",                                      /* 987 */
  "ACMSURFSTANDARDCSN",                                       /* 988 */
  "ACMSURFSTANDARDDIN",                                       /* 989 */
  "ACMSURFSTANDARDGB2006",                                    /* 990 */
  "ACMSURFSTANDARDISO",                                       /* 991 */
  "ACMSURFSTANDARDISO2002",                                   /* 992 */
  "ACMSURFSYM",                                               /* 993 */
  "ACMSURFSTANDARDANSI",                                      /* 994 */
  "ACMSURFSTANDARDBSI",                                       /* 995 */
  "ACMSURFSTANDARDBSI2002",                                   /* 996 */
  "ACMSURFSTANDARDCSN",                                       /* 997 */
  "ACMSURFSTANDARDDIN",                                       /* 998 */
  "ACMSURFSTANDARDDIN2002",                                   /* 999 */
  "ACMSURFSTANDARDGB",                                        /* 1000 */
  "ACMSURFSTANDARDGOST",                                      /* 1001 */
  "ACMSURFSTANDARDGOST2002",                                  /* 1002 */
  "ACMSURFSTANDARDISO",                                       /* 1003 */
  "ACMSURFSTANDARDISO2002",                                   /* 1004 */
  "ACMSURFSTANDARDJIS",                                       /* 1005 */
  "ACMSURFSTANDARDJIS2003",                                   /* 1006 */
  "ACMTAPERSTANDARDANSI",                                     /* 1007 */
  "ACMTAPERSTANDARDBSI",                                      /* 1008 */
  "ACMTAPERSTANDARDCSN",                                      /* 1009 */
  "ACMTAPERSTANDARDDIN",                                      /* 1010 */
  "ACMTAPERSTANDARDGB",                                       /* 1011 */
  "ACMTAPERSTANDARDGOST",                                     /* 1012 */
  "ACMTAPERSTANDARDISO",                                      /* 1013 */
  "ACMTAPERSTANDARDJIS",                                      /* 1014 */
  "ACMTAPERSYM",                                              /* 1015 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1016 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1017 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1018 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1019 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1020 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1021 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1022 */
  "ACMWELDSTANDARDANSI",                                      /* 1023 */
  "ACMWELDSTANDARDBSI",                                       /* 1024 */
  "ACMWELDSTANDARDCSN",                                       /* 1025 */
  "ACMWELDSTANDARDDIN",                                       /* 1026 */
  "ACMWELDSTANDARDGB",                                        /* 1027 */
  "ACMWELDSTANDARDGOST",                                      /* 1028 */
  "ACMWELDSTANDARDISO",                                       /* 1029 */
  "ACMWELDSTANDARDJIS",                                       /* 1030 */
  "ACMWELDSTANDARDANSI",                                      /* 1031 */
  "ACMWELDSTANDARDCSN",                                       /* 1032 */
  "ACMWELDSTANDARDDIN",                                       /* 1033 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1034 */
  "ACMWELDSTANDARDISO",                                       /* 1035 */
  "ACMWELDSTANDARDISO2013",                                   /* 1036 */
  "ACMWELDSTANDARDISO2019",                                   /* 1037 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1038 */
  "ACMWELDSYM",                                               /* 1039 */
  "ACRFATTGENMGR",                                            /* 1040 */
  "ACRFINSADJ",                                               /* 1041 */
  "ACRFINSADJUSTERMGR",                                       /* 1042 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1043 */
  "ACRFOBJATTMGR",                                            /* 1044 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1045 */
  "AC_AM_2D_XREF_MGR",                                        /* 1046 */
  "AC_AM_BASIC_VIEW",                                         /* 1047 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1048 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1049 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1050 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1051 */
  "AC_AM_DETAIL_VIEW",                                        /* 1052 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1053 */
  "AC_AM_DIRTY_NODES",                                        /* 1054 */
  "AC_AM_HIDE_SITUATION",                                     /* 1055 */
  "AC_AM_MAPPER_CACHE",                                       /* 1056 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1057 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1058 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1059 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1060 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1061 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1062 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1063 */
  "ADAPPL",                                                   /* 1064 */
  "AECC_ALIGNMENT",                                           /* 1065 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1066 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1067 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1068 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1069 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1070 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1071 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1072 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1073 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1074 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1075 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1076 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1077 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1078 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1079 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1080 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1081 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1082 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1083 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1084 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1085 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1086 */
  "AECC_ANNOTATION",                                          /* 1087 */
  "AECC_APPURTENANCE",                                        /* 1088 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1089 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1090 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1091 */
  "AECC_ASSEMBLY",                                            /* 1092 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1093 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1094 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1095 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1096 */
  "AECC_BAND_STYLE",                                          /* 1097 */
  "AECC_BAND_STYLE_SET",                                      /* 1098 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1099 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1100 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1101 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1102 */
  "AECC_CATCHMENT_STYLE",                                     /* 1103 */
  "AECC_CIVILBASESTATE",                                      /* 1104 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1105 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1106 */
  "AECC_CLASS_NODE",                                          /* 1107 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1108 */
  "AECC_COGO_POINT",                                          /* 1109 */
  "AECC_CONTOUR",                                             /* 1110 */
  "AECC_CONTOURVIEW",                                         /* 1111 */
  "AECC_CONTOUR_STYLE",                                       /* 1112 */
  "AECC_CORRIDOR",                                            /* 1113 */
  "AECC_CORRIDOR_STYLE",                                      /* 1114 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1115 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1116 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1117 */
  "AECC_CURVE_TABLE",                                         /* 1118 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1119 */
  "AECC_DB_CFDBDATA",                                         /* 1120 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1121 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1122 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1123 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1124 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1125 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1126 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1127 */
  "AECC_DICT_RECORD",                                         /* 1128 */
  "AECC_DISP_REP",                                            /* 1129 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1130 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1131 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1132 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1133 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1134 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1135 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1136 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1137 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1138 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1139 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1140 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1141 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1142 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1143 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1144 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1145 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1146 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1147 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1148 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1149 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1150 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1151 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1152 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1153 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1154 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1155 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1156 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1157 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1158 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1159 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1160 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1161 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1162 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1163 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1164 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1165 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1166 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1167 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1168 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1169 */
  "AECC_DISP_REP_FACE",                                       /* 1170 */
  "AECC_DISP_REP_FEATURE",                                    /* 1171 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1172 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1173 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1174 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1175 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1176 */
  "AECC_DISP_REP_FITTING",                                    /* 1177 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1178 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1179 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1180 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1181 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1182 */
  "AECC_DISP_REP_GRADING",                                    /* 1183 */
  "AECC_DISP_REP_GRAPH",                                      /* 1184 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1185 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1186 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1187 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1188 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1189 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1190 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1191 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1192 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1193 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1194 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1195 */
  "AECC_DISP_REP_LABELING",                                   /* 1196 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1197 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1198 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1199 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1200 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1201 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1202 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1203 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1204 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1205 */
  "AECC_DISP_REP_NETWORK",                                    /* 1206 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1207 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1208 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1209 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1210 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1211 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1212 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1213 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1214 */
  "AECC_DISP_REP_PIPE",                                       /* 1215 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1216 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1217 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1218 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1219 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1220 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1221 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1222 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1223 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1224 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1225 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1226 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1227 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1228 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1229 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1230 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1231 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1232 */
  "AECC_DISP_REP_PROFILE",                                    /* 1233 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1234 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1235 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1236 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1237 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1238 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1239 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1240 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1241 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1242 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1243 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1244 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1245 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1246 */
  "AECC_DISP_REP_SECTION",                                    /* 1247 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1248 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1249 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1250 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1251 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1252 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1253 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1254 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1255 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1256 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1257 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1258 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1259 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1260 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1261 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1262 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1263 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1264 */
  "AECC_DISP_REP_SHEET",                                      /* 1265 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1266 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1267 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1268 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1269 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1270 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1271 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1272 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1273 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1274 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1275 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1276 */
  "AECC_DISP_REP_SURFACE",                                    /* 1277 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1278 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1279 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1280 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1281 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1282 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1283 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1284 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1285 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1286 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1287 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1288 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1289 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1290 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1291 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1292 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1293 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1294 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1295 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1296 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1297 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1298 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1299 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1300 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1301 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1302 */
  "AECC_ENTITY",                                              /* 1303 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1304 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1305 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1306 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1307 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1308 */
  "AECC_FCCL_INFOS",                                          /* 1309 */
  "AECC_FEATURE",                                             /* 1310 */
  "AECC_FEATURELINE_STYLE",                                   /* 1311 */
  "AECC_FEATURE_LABEL",                                       /* 1312 */
  "AECC_FEATURE_LINE",                                        /* 1313 */
  "AECC_FEATURE_STYLE",                                       /* 1314 */
  "AECC_FITTING",                                             /* 1315 */
  "AECC_FITTING_LABEL",                                       /* 1316 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1317 */
  "AECC_FITTING_STYLE",                                       /* 1318 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1319 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1320 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1321 */
  "AECC_GEO",                                                 /* 1322 */
  "AECC_GEO_AEC",                                             /* 1323 */
  "AECC_GRADEVIEW",                                           /* 1324 */
  "AECC_GRADING",                                             /* 1325 */
  "AECC_GRADING_CRITERIA",                                    /* 1326 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1327 */
  "AECC_GRADING_GROUP",                                       /* 1328 */
  "AECC_GRADING_STYLE",                                       /* 1329 */
  "AECC_GRAPH",                                               /* 1330 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1331 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1332 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1333 */
  "AECC_GRAPH_STYLE",                                         /* 1334 */
  "AECC_GRID_SURFACE",                                        /* 1335 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1336 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1337 */
  "AECC_INTERFERENCE",                                        /* 1338 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1339 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1340 */
  "AECC_INTERSECTION",                                        /* 1341 */
  "AECC_INTERSECTION_BASE",                                   /* 1342 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1343 */
  "AECC_INTERSECTION_STYLE",                                  /* 1344 */
  "AECC_LABEL",                                               /* 1345 */
  "AECC_LABELING",                                            /* 1346 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1347 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1348 */
  "AECC_LABEL_NODE",                                          /* 1349 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1350 */
  "AECC_LABEL_STYLE",                                         /* 1351 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1352 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1353 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1354 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1355 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1356 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1357 */
  "AECC_LEGEND_TABLE",                                        /* 1358 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1359 */
  "AECC_LINE_TABLE",                                          /* 1360 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1361 */
  "AECC_MAPCHECK",                                            /* 1362 */
  "AECC_MARKER_STYLE",                                        /* 1363 */
  "AECC_MASSHAULLINE",                                        /* 1364 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1365 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1366 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1367 */
  "AECC_MATCHLINE",                                           /* 1368 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1369 */
  "AECC_MATCHLINE_STYLE",                                     /* 1370 */
  "AECC_MATERIAL_STYLE",                                      /* 1371 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1372 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1373 */
  "AECC_NETWORK",                                             /* 1374 */
  "AECC_NETWORK_BASE",                                        /* 1375 */
  "AECC_NETWORK_PART",                                        /* 1376 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1377 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1378 */
  "AECC_NETWORK_PART_DEF",                                    /* 1379 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1380 */
  "AECC_NETWORK_PART_LIST",                                   /* 1381 */
  "AECC_NETWORK_PART_RULES",                                  /* 1382 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1383 */
  "AECC_NETWORK_RULE",                                        /* 1384 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1385 */
  "AECC_OBJECT",                                              /* 1386 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1387 */
  "AECC_PARCEL",                                              /* 1388 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1389 */
  "AECC_PARCEL_NODE",                                         /* 1390 */
  "AECC_PARCEL_SEGMENT",                                      /* 1391 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1392 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1393 */
  "AECC_PARCEL_STYLE",                                        /* 1394 */
  "AECC_PARCEL_TABLE",                                        /* 1395 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1396 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1397 */
  "AECC_PART_SECTION_LABEL",                                  /* 1398 */
  "AECC_PART_SIZE_FILTER",                                    /* 1399 */
  "AECC_PIPE",                                                /* 1400 */
  "AECC_PIPE_LABEL",                                          /* 1401 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1402 */
  "AECC_PIPE_RULES",                                          /* 1403 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1404 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1405 */
  "AECC_PIPE_STYLE",                                          /* 1406 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1407 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1408 */
  "AECC_PLANPROD",                                            /* 1409 */
  "AECC_POINT",                                               /* 1410 */
  "AECC_POINTCLOUD_DATA",                                     /* 1411 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1412 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1413 */
  "AECC_POINTVIEW",                                           /* 1414 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1415 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1416 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1417 */
  "AECC_POINT_GROUP",                                         /* 1418 */
  "AECC_POINT_GROUP_NODE",                                    /* 1419 */
  "AECC_POINT_NODE",                                          /* 1420 */
  "AECC_POINT_PG",                                            /* 1421 */
  "AECC_POINT_STYLE",                                         /* 1422 */
  "AECC_POINT_TABLE",                                         /* 1423 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1424 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1425 */
  "AECC_PRESSUREPIPE",                                        /* 1426 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1427 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1428 */
  "AECC_PRESSURE_PART",                                       /* 1429 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1430 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1431 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1432 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1433 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1434 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1435 */
  "AECC_PROFILE",                                             /* 1436 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1437 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1438 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1439 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1440 */
  "AECC_PROFILE_CROSSING",                                    /* 1441 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1442 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1443 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1444 */
  "AECC_PROFILE_PROJECTION",                                  /* 1445 */
  "AECC_PROFILE_STYLE",                                       /* 1446 */
  "AECC_PROFILE_VIEW",                                        /* 1447 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1448 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1449 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1450 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1451 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1452 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1453 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1454 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1455 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1456 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1457 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1458 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1459 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1460 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1461 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1462 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1463 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1464 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1465 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1466 */
  "AECC_QUERY_STATEMENT",                                     /* 1467 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1468 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1469 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1470 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1471 */
  "AECC_ROADWAYSTATE",                                        /* 1472 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1473 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1474 */
  "AECC_RUNTIMESTATE",                                        /* 1475 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1476 */
  "AECC_SAMPLE_LINE",                                         /* 1477 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1478 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1479 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1480 */
  "AECC_SECTION",                                             /* 1481 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1482 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1483 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1484 */
  "AECC_SECTION_CORRIDOR",                                    /* 1485 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1486 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1487 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1488 */
  "AECC_SECTION_LABEL_SET",                                   /* 1489 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1490 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1491 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1492 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1493 */
  "AECC_SECTION_PROJECTION",                                  /* 1494 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1495 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1496 */
  "AECC_SECTION_STYLE",                                       /* 1497 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1498 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1499 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1500 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1501 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1502 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1503 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1504 */
  "AECC_SETTINGS_NODE",                                       /* 1505 */
  "AECC_SHEET",                                               /* 1506 */
  "AECC_SHEET_STYLE",                                         /* 1507 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1508 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1509 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1510 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1511 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1512 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1513 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1514 */
  "AECC_STRUCTURE",                                           /* 1515 */
  "AECC_STRUCTURE_LABEL",                                     /* 1516 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1517 */
  "AECC_STRUCTURE_RULES",                                     /* 1518 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1519 */
  "AECC_STUCTURE_STYLE",                                      /* 1520 */
  "AECC_STYLE",                                               /* 1521 */
  "AECC_SUBASSEMBLY",                                         /* 1522 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1523 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1524 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1525 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1526 */
  "AECC_SURFACE",                                             /* 1527 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1528 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1529 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1530 */
  "AECC_SURFACE_STYLE",                                       /* 1531 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1532 */
  "AECC_SVFIGURE",                                            /* 1533 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1534 */
  "AECC_SVFIGURE_STYLE",                                      /* 1535 */
  "AECC_SVNETWORK",                                           /* 1536 */
  "AECC_SVNETWORK_STYLE",                                     /* 1537 */
  "AECC_TABLE",                                               /* 1538 */
  "AECC_TABLE_STYLE",                                         /* 1539 */
  "AECC_TAG_MANAGER",                                         /* 1540 */
  "AECC_TIN_SURFACE",                                         /* 1541 */
  "AECC_TREE_NODE",                                           /* 1542 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1543 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1544 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1545 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1546 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1547 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1548 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1549 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1550 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1551 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1552 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1553 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1554 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1555 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1556 */
  "AECC_VIEWFRAME",                                           /* 1557 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1558 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1559 */
  "AECC_VIEWPORT_NODE",                                       /* 1560 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1561 */
  "AECC_XTREE_NODE",                                          /* 1562 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1563 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1564 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1565 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1566 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1567 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1568 */
  "AECS_DISP_REP_MEMBER",                                     /* 1569 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1570 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1571 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1572 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1573 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1574 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1575 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1576 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1577 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1578 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1579 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1580 */
  "AECS_MEMBER",                                              /* 1581 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1582 */
  "AECS_MEMBER_STYLE",                                        /* 1583 */
  "AEC_2DSECTION_STYLE",                                      /* 1584 */
  "AEC_2D_SECTION",                                           /* 1585 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1586 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1587 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1588 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1589 */
  "AEC_AECDBAREASTYLE",                                       /* 1590 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1591 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1592 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1593 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1594 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1595 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1596 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1597 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1598 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1599 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1600 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1601 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1602 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1603 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1604 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1605 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1606 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1607 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1608 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1609 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1610 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1611 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1612 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1613 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1614 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1615 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1616 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1617 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1618 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1619 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1620 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1621 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1622 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1623 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1624 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1625 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1626 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1627 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1628 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1629 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1630 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1631 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1632 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1633 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1634 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1635 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1636 */
  "AEC_AECDBZONEDEF",                                         /* 1637 */
  "AEC_AECDBZONESTYLE",                                       /* 1638 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1639 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1640 */
  "AEC_ANCHOR",                                               /* 1641 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1642 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1643 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1644 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1645 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1646 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1647 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1648 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1649 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1650 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1651 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1652 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1653 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1654 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1655 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1656 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1657 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1658 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1659 */
  "AEC_ANCHOR_RAILING",                                       /* 1660 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1661 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1662 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1663 */
  "AEC_ANCHOR_TO_REF",                                        /* 1664 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1665 */
  "AEC_AREA",                                                 /* 1666 */
  "AEC_AREAGROUP",                                            /* 1667 */
  "AEC_BDG_ELEVLINE",                                         /* 1668 */
  "AEC_BDG_SECTION",                                          /* 1669 */
  "AEC_BDG_SECTIONLINE",                                      /* 1670 */
  "AEC_BLOCK_REF",                                            /* 1671 */
  "AEC_BLOCK_REF_PATH",                                       /* 1672 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1673 */
  "AEC_CAMERA",                                               /* 1674 */
  "AEC_CEILING_GRID",                                         /* 1675 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1676 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1677 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1678 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1679 */
  "AEC_CLIP_VOLUME",                                          /* 1680 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1681 */
  "AEC_COLUMN_GRID",                                          /* 1682 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1683 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1684 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1685 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1686 */
  "AEC_CVSECTIONVIEW",                                        /* 1687 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1688 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1689 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1690 */
  "AEC_DC_CONTENT",                                           /* 1691 */
  "AEC_DICT_RECORD",                                          /* 1692 */
  "AEC_DIMENSION_GROUP",                                      /* 1693 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1694 */
  "AEC_DIM_STYLE",                                            /* 1695 */
  "AEC_DISPLAYTHEME",                                         /* 1696 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1697 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1698 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1699 */
  "AEC_DISP_PROPS",                                           /* 1700 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1701 */
  "AEC_DISP_PROPS_AREA",                                      /* 1702 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1703 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1704 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1705 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1706 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1707 */
  "AEC_DISP_PROPS_DIM",                                       /* 1708 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1709 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1710 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1711 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1712 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1713 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1714 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1715 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1716 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1717 */
  "AEC_DISP_PROPS_ENT",                                       /* 1718 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1719 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1720 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1721 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1722 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1723 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1724 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1725 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1726 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1727 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1728 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1729 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1730 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1731 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1732 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1733 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1734 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1735 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1736 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1737 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1738 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1739 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1740 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1741 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1742 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1743 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1744 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1745 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1746 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1747 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1748 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1749 */
  "AEC_DISP_PROPS_WALL",                                      /* 1750 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1751 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1752 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1753 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1754 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1755 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1756 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1757 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1758 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1759 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1760 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1761 */
  "AEC_DISP_REP",                                             /* 1762 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1763 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1764 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1765 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1766 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1767 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1768 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1769 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1770 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1771 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1772 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1773 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1774 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1775 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1776 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1777 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1778 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1779 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1780 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1781 */
  "AEC_DISP_REP_AREA",                                        /* 1782 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1783 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1784 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1785 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1786 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1787 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1788 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1789 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1790 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1791 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1792 */
  "AEC_DISP_REP_CAMERA",                                      /* 1793 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1794 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1795 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1796 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1797 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1798 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1799 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1800 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1801 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1802 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1803 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1804 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1805 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1806 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1807 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1808 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1809 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1810 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1811 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1812 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1813 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1814 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1815 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1816 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1817 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1818 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1819 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1820 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1821 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1822 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1823 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1824 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1825 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1826 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1827 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1828 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1829 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1830 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1831 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1832 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1833 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1834 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1835 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1836 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1837 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1838 */
  "AEC_DISP_REP_CONFIG",                                      /* 1839 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1840 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1841 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1842 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1843 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1844 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1845 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1846 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1847 */
  "AEC_DISP_REP_DOOR",                                        /* 1848 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1849 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1850 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1851 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1852 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1853 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1854 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1855 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1856 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1857 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1858 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1859 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1860 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1861 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1862 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1863 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1864 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1865 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1866 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1867 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1868 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1869 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1870 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1871 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1872 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1873 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1874 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1875 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1876 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1877 */
  "AEC_DISP_REP_OPENING",                                     /* 1878 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1879 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1880 */
  "AEC_DISP_REP_POLYGON",                                     /* 1881 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1882 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1883 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1884 */
  "AEC_DISP_REP_RAILING",                                     /* 1885 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1886 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1887 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1888 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1889 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1890 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1891 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1892 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1893 */
  "AEC_DISP_REP_ROOF",                                        /* 1894 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1895 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1896 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1897 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1898 */
  "AEC_DISP_REP_SET",                                         /* 1899 */
  "AEC_DISP_REP_SLAB",                                        /* 1900 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1901 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1902 */
  "AEC_DISP_REP_SLICE",                                       /* 1903 */
  "AEC_DISP_REP_SPACE",                                       /* 1904 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1905 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1906 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1907 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1908 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1909 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1910 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1911 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1912 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1913 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1914 */
  "AEC_DISP_REP_STAIR",                                       /* 1915 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1916 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1917 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1918 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1919 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1920 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1921 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1922 */
  "AEC_DISP_REP_WALL",                                        /* 1923 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1924 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1925 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1926 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1927 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1928 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1929 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1930 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1931 */
  "AEC_DISP_REP_WINDOW",                                      /* 1932 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1933 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1934 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1935 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1936 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1937 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1938 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 1939 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 1940 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 1941 */
  "AEC_DISP_REP_ZONE",                                        /* 1942 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 1943 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 1944 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 1945 */
  "AEC_DISPREPWALLXSECTION",                                  /* 1946 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 1947 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 1948 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 1949 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 1950 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 1951 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 1952 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 1953 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 1954 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 1955 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 1956 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 1957 */
  "AEC_DOOR",                                                 /* 1958 */
  "AEC_DOOR_STYLE",                                           /* 1959 */
  "AEC_ENDCAP_STYLE",                                         /* 1960 */
  "AEC_ENTITY",                                               /* 1961 */
  "AEC_ENT_REF",                                              /* 1962 */
  "AEC_FRAME_DEF",                                            /* 1963 */
  "AEC_GEO",                                                  /* 1964 */
  "AEC_GRID_ASSEMBLY",                                        /* 1965 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 1966 */
  "AEC_LAYERKEY_STYLE",                                       /* 1967 */
  "AEC_LAYOUT_CURVE",                                         /* 1968 */
  "AEC_LAYOUT_GRID2D",                                        /* 1969 */
  "AEC_LAYOUT_GRID3D",                                        /* 1970 */
  "AEC_LAYOUT_TOOL",                                          /* 1971 */
  "AEC_LIST_DEF",                                             /* 1972 */
  "AEC_LIST_DEF",                                             /* 1973 */
  "AEC_MASKBLOCK_DEF",                                        /* 1974 */
  "AEC_MASKBLOCK_REF",                                        /* 1975 */
  "AEC_MASS_ELEM",                                            /* 1976 */
  "AEC_MASS_ELEM_STYLE",                                      /* 1977 */
  "AEC_MASS_GROUP",                                           /* 1978 */
  "AEC_MATERIAL_DEF",                                         /* 1979 */
  "AEC_MVBLOCK_DEF",                                          /* 1980 */
  "AEC_MVBLOCK_REF",                                          /* 1981 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 1982 */
  "AEC_OBJECT",                                               /* 1983 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 1984 */
  "AEC_OPENFILLER",                                           /* 1985 */
  "AEC_OPENING",                                              /* 1986 */
  "AEC_OPENINGBASE",                                          /* 1987 */
  "AEC_POINT",                                                /* 1988 */
  "AEC_POLYGON",                                              /* 1989 */
  "AEC_POLYGON_STYLE",                                        /* 1990 */
  "AEC_PROFILE_DEF",                                          /* 1991 */
  "AEC_PROPERTY_SET_DEF",                                     /* 1992 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 1993 */
  "AEC_RAILING",                                              /* 1994 */
  "AEC_RAILING_STYLE",                                        /* 1995 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 1996 */
  "AEC_REF_DOC",                                              /* 1997 */
  "AEC_ROOF",                                                 /* 1998 */
  "AEC_ROOFSLAB",                                             /* 1999 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 2000 */
  "AEC_ROOFSLAB_STYLE",                                       /* 2001 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 2002 */
  "AEC_SCHEDULE_TABLE",                                       /* 2003 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 2004 */
  "AEC_SLAB",                                                 /* 2005 */
  "AEC_SLABBASE",                                             /* 2006 */
  "AEC_SLABEDGE_STYLE",                                       /* 2007 */
  "AEC_SLAB_STYLE",                                           /* 2008 */
  "AEC_SLICE",                                                /* 2009 */
  "AEC_SPACE",                                                /* 2010 */
  "AEC_SPACE_BOUNDARY",                                       /* 2011 */
  "AEC_SPACE_STYLES",                                         /* 2012 */
  "AEC_STAIR",                                                /* 2013 */
  "AEC_STAIR_STYLE",                                          /* 2014 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2015 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2016 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2017 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2018 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2019 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2020 */
  "AEC_TEXT_NOTE",                                            /* 2021 */
  "AEC_VARS",                                                 /* 2022 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2023 */
  "AEC_VARS_ARCHBASE",                                        /* 2024 */
  "AEC_VARS_DWG_SETUP",                                       /* 2025 */
  "AEC_VARS_MUNICH",                                          /* 2026 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2027 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2028 */
  "AEC_WALL",                                                 /* 2029 */
  "AEC_WALLMOD_STYLE",                                        /* 2030 */
  "AEC_WALL_STYLE",                                           /* 2031 */
  "AEC_WINDOW",                                               /* 2032 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2033 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2034 */
  "AEC_WINDOW_STYLE",                                         /* 2035 */
  "AEC_ZONE",                                                 /* 2036 */
  "ALIGNMENTGRIPENTITY",                                      /* 2037 */
  "AMCONTEXTMGR",                                             /* 2038 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2039 */
  "AMDTADMENUSTATE",                                          /* 2040 */
  "AMDTAMMENUSTATE",                                          /* 2041 */
  "AMDTANNOTATIONLABEL",                                      /* 2042 */
  "AMDTBROWSERDBTAB",                                         /* 2043 */
  "AMDTDETAILSYM",                                            /* 2044 */
  "AMDTDETAILSYMLABEL",                                       /* 2045 */
  "AMDTDMMENUSTATE",                                          /* 2046 */
  "AMDTEDGELIBOBJECT",                                        /* 2047 */
  "AMDTEDGELIBRARY",                                          /* 2048 */
  "AMDTEDGESTANDARDDIN",                                      /* 2049 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2050 */
  "AMDTEDGESTANDARDGB",                                       /* 2051 */
  "AMDTEDGESTANDARDGOST",                                     /* 2052 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2053 */
  "AMDTEDGESTANDARDISO",                                      /* 2054 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2055 */
  "AMDTEDGESTANDARDJIS",                                      /* 2056 */
  "AMDTEDGESYM",                                              /* 2057 */
  "AMDTFCFLIBOBJECT",                                         /* 2058 */
  "AMDTFCFLIBRARY",                                           /* 2059 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2060 */
  "AMDTGROUPOBJECT",                                          /* 2061 */
  "AMDTINTERNALREACTOR",                                      /* 2062 */
  "AMDTITEMFILTER",                                           /* 2063 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2064 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2065 */
  "AMDTITEMFILTERPARTS",                                      /* 2066 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2067 */
  "AMDTJOINTLIBOBJECT",                                       /* 2068 */
  "AMDTJOINTLIBRARY",                                         /* 2069 */
  "AMDTMCOMMENUSTATE",                                        /* 2070 */
  "AMDTMENUSTATEMGR",                                         /* 2071 */
  "AMDTNAMEDATTR",                                            /* 2072 */
  "AMDTNOTE",                                                 /* 2073 */
  "AMDTNOTETEMPLATEDB",                                       /* 2074 */
  "AMDTRANGEFLTR",                                            /* 2075 */
  "AMDTSECTIONSYM",                                           /* 2076 */
  "AMDTSECTIONSYMLABEL",                                      /* 2077 */
  "AMDTSHEETFLTR",                                            /* 2078 */
  "AMDTSURFPROCESS",                                          /* 2079 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2080 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2081 */
  "AMDTSYSATTR",                                              /* 2082 */
  "AMDTVIEWFLTR",                                             /* 2083 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2084 */
  "AMDTWELDINGLIBRARY",                                       /* 2085 */
  "AMGCAMSYMDIAGRAM",                                         /* 2086 */
  "AMGCAMSYMFLATCAM",                                         /* 2087 */
  "AMGCAMSYMFOLLOWER",                                        /* 2088 */
  "AMGCAMSYMTABLE",                                           /* 2089 */
  "AMGOBJPROPCFG",                                            /* 2090 */
  "AMGSETTINGSOBJ",                                           /* 2091 */
  "AMIMASTER",                                                /* 2092 */
  "AM_ADCIRCTRLINE",                                          /* 2093 */
  "AM_ADLINCTRLINE",                                          /* 2094 */
  "AM_BASE_VIEW",                                             /* 2095 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2096 */
  "AM_CLDFLTS",                                               /* 2097 */
  "AM_DRAWING_MGR",                                           /* 2098 */
  "AM_DWGMGR_NAME",                                           /* 2099 */
  "AM_DWG_DOCUMENT",                                          /* 2100 */
  "AM_DWG_SHEET",                                             /* 2101 */
  "AM_DWG_VIEWPORT",                                          /* 2102 */
  "AM_GREF_AXIS",                                             /* 2103 */
  "AM_GREF_PLANE",                                            /* 2104 */
  "AM_ORTHO_VIEW",                                            /* 2105 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2106 */
  "AM_VIEWDIMDIAMETER",                                       /* 2107 */
  "AM_VIEWDIMLINEAR",                                         /* 2108 */
  "AM_VIEWDIMPARMAP",                                         /* 2109 */
  "BINRECORD",                                                /* 2110 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2111 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2112 */
  "CATALOGSTATE",                                             /* 2113 */
  "CBROWSERAPPOBJECT",                                        /* 2114 */
  "DEPMGR",                                                   /* 2115 */
  "DMBASEELEMENT",                                            /* 2116 */
  "DMDEFAULTSTYLE",                                           /* 2117 */
  "DMLEGEND",                                                 /* 2118 */
  "DMMAP",                                                    /* 2119 */
  "DMMAPMANAGER",                                             /* 2120 */
  "DMSTYLECATEGORY",                                          /* 2121 */
  "DMSTYLELIBRARY",                                           /* 2122 */
  "DMSTYLEREFERENCE",                                         /* 2123 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2124 */
  "DMSURROGATESTYLESETS",                                     /* 2125 */
  "DM_PLACEHOLDER",                                           /* 2126 */
  "EXACTERMXREFMAP",                                          /* 2127 */
  "EXACXREFPANELOBJECT",                                      /* 2128 */
  "EXPO_NOTIFYBLOCK",                                         /* 2129 */
  "EXPO_NOTIFYHALL",                                          /* 2130 */
  "EXPO_NOTIFYPILLAR",                                        /* 2131 */
  "EXPO_NOTIFYSTAND",                                         /* 2132 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2133 */
  "GSMANAGER",                                                /* 2134 */
  "IRD_DSC_DICT",                                             /* 2135 */
  "IRD_DSC_RECORD",                                           /* 2136 */
  "IRD_OBJ_RECORD",                                           /* 2137 */
  "MAPFSMRVOBJECT",                                           /* 2138 */
  "MAPGWSUNDOOBJECT",                                         /* 2139 */
  "MAPIAMMOUDLE",                                             /* 2140 */
  "MAPIAMMOUDLE",                                             /* 2141 */
  "MAPMETADATAOBJECT",                                        /* 2142 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2143 */
  "McDbContainer2",                                           /* 2144 */
  "McDbMarker",                                               /* 2145 */
  "NAMEDAPPL",                                                /* 2146 */
  "NEWSTDPARTPARLIST",                                        /* 2147 */
  "NOTEPOSITION",                                             /* 2148 */
  "OBJCLONER",                                                /* 2149 */
  "PARAMMGR",                                                 /* 2150 */
  "PARAMSCOPE",                                               /* 2151 */
  "PILLAR",                                                   /* 2152 */
  "STDPART2D",                                                /* 2153 */
  "TCH_ARROW",                                                /* 2154 */
  "TCH_AXIS_LABEL",                                           /* 2155 */
  "TCH_BLOCK_INSERT",                                         /* 2156 */
  "TCH_COLUMN",                                               /* 2157 */
  "TCH_DBCONFIG",                                             /* 2158 */
  "TCH_DIMENSION2",                                           /* 2159 */
  "TCH_DRAWINGINDEX",                                         /* 2160 */
  "TCH_HANDRAIL",                                             /* 2161 */
  "TCH_LINESTAIR",                                            /* 2162 */
  "TCH_OPENING",                                              /* 2163 */
  "TCH_RECTSTAIR",                                            /* 2164 */
  "TCH_SLAB",                                                 /* 2165 */
  "TCH_SPACE",                                                /* 2166 */
  "TCH_TEXT",                                                 /* 2167 */
  "TCH_WALL",                                                 /* 2168 */
  "TGrupoPuntos",                                             /* 2169 */
  "VAACIMAGEINVENTORY",                                       /* 2170 */
  "VAACXREFPANELOBJECT",                                      /* 2171 */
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
