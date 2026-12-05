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
  "ACMECOMMANDHISTORY",                                       /* 512 */
  "ACMESCOPE",                                                /* 513 */
  "ACMESTATEMGR",                                             /* 514 */
  "ACRFVPORTINSADJ",                                          /* 515 */
  "ACSH_BOOLEAN_CLASS",                                       /* 516 */
  "ACSH_BOX_CLASS",                                           /* 517 */
  "ACSH_BREP_CLASS",                                          /* 518 */
  "ACSH_CHAMFER_CLASS",                                       /* 519 */
  "ACSH_CONE_CLASS",                                          /* 520 */
  "ACSH_CYLINDER_CLASS",                                      /* 521 */
  "ACSH_EXTRUSION_CLASS",                                     /* 522 */
  "ACSH_FILLET_CLASS",                                        /* 523 */
  "ACSH_HISTORY_CLASS",                                       /* 524 */
  "ACSH_LOFT_CLASS",                                          /* 525 */
  "ACSH_PYRAMID_CLASS",                                       /* 526 */
  "ACSH_REVOLVE_CLASS",                                       /* 527 */
  "ACSH_SPHERE_CLASS",                                        /* 528 */
  "ACSH_SWEEP_CLASS",                                         /* 529 */
  "ACSH_TORUS_CLASS",                                         /* 530 */
  "ACSH_WEDGE_CLASS",                                         /* 531 */
  "ALDIMOBJECTCONTEXTDATA",                                   /* 532 */
  "ALIGNMENTPARAMETERENTITY",                                 /* 533 */
  "AM_VIEW_DISPLAY",                                          /* 534 */
  "AM_VIEW_SELECT_FILTER",                                    /* 535 */
  "AM_VWNOTEADAPTER",                                         /* 536 */
  "ANGDIMOBJECTCONTEXTDATA",                                  /* 537 */
  "ANNOTSCALEOBJECTCONTEXTDATA",                              /* 538 */
  "ARCALIGNEDTEXT",                                           /* 539 */
  "ARC_DIMENSION",                                            /* 540 */
  "ASSOC2DCONSTRAINTGROUP",                                   /* 541 */
  "ASSOC3POINTANGULARDIMACTIONBODY",                          /* 542 */
  "ASSOCACTION",                                              /* 543 */
  "ASSOCACTIONPARAM",                                         /* 544 */
  "ASSOCALIGNEDDIMACTIONBODY",                                /* 545 */
  "ASSOCARRAYACTIONBODY",                                     /* 546 */
  "ASSOCARRAYMODIFYACTIONBODY",                               /* 547 */
  "ASSOCARRAYMODIFYPARAMETERS",                               /* 548 */
  "ASSOCARRAYPATHPARAMETERS",                                 /* 549 */
  "ASSOCARRAYPOLARPARAMETERS",                                /* 550 */
  "ASSOCARRAYRECTANGULARPARAMETERS",                          /* 551 */
  "ASSOCASMBODYACTIONPARAM",                                  /* 552 */
  "ASSOCBLENDSURFACEACTIONBODY",                              /* 553 */
  "ASSOCCOMPOUNDACTIONPARAM",                                 /* 554 */
  "ASSOCDEPENDENCY",                                          /* 555 */
  "ASSOCDIMDEPENDENCYBODY",                                   /* 556 */
  "ASSOCEDGEACTIONPARAM",                                     /* 557 */
  "ASSOCEDGECHAMFERACTIONBODY",                               /* 558 */
  "ASSOCEDGEFILLETACTIONBODY",                                /* 559 */
  "ASSOCEXTENDSURFACEACTIONBODY",                             /* 560 */
  "ASSOCEXTRUDEDSURFACEACTIONBODY",                           /* 561 */
  "ASSOCFACEACTIONPARAM",                                     /* 562 */
  "ASSOCFILLETSURFACEACTIONBODY",                             /* 563 */
  "ASSOCGEOMDEPENDENCY",                                      /* 564 */
  "ASSOCLOFTEDSURFACEACTIONBODY",                             /* 565 */
  "ASSOCMLEADERACTIONBODY",                                   /* 566 */
  "ASSOCNETWORK",                                             /* 567 */
  "ASSOCNETWORKSURFACEACTIONBODY",                            /* 568 */
  "ASSOCOBJECTACTIONPARAM",                                   /* 569 */
  "ASSOCOFFSETSURFACEACTIONBODY",                             /* 570 */
  "ASSOCORDINATEDIMACTIONBODY",                               /* 571 */
  "ASSOCOSNAPPOINTREFACTIONPARAM",                            /* 572 */
  "ASSOCPATCHSURFACEACTIONBODY",                              /* 573 */
  "ASSOCPATHACTIONPARAM",                                     /* 574 */
  "ASSOCPERSSUBENTMANAGER",                                   /* 575 */
  "ASSOCPLANESURFACEACTIONBODY",                              /* 576 */
  "ASSOCPOINTREFACTIONPARAM",                                 /* 577 */
  "ASSOCRESTOREENTITYSTATEACTIONBODY",                        /* 578 */
  "ASSOCREVOLVEDSURFACEACTIONBODY",                           /* 579 */
  "ASSOCROTATEDDIMACTIONBODY",                                /* 580 */
  "ASSOCSWEPTSURFACEACTIONBODY",                              /* 581 */
  "ASSOCTRIMSURFACEACTIONBODY",                               /* 582 */
  "ASSOCVALUEDEPENDENCY",                                     /* 583 */
  "ASSOCVARIABLE",                                            /* 584 */
  "ASSOCVERTEXACTIONPARAM",                                   /* 585 */
  "BASEPOINTPARAMETERENTITY",                                 /* 586 */
  "BLKREFOBJECTCONTEXTDATA",                                  /* 587 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 588 */
  "BLOCKALIGNMENTGRIP",                                       /* 589 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 590 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 591 */
  "BLOCKARRAYACTION",                                         /* 592 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 593 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 594 */
  "BLOCKFLIPACTION",                                          /* 595 */
  "BLOCKFLIPGRIP",                                            /* 596 */
  "BLOCKFLIPPARAMETER",                                       /* 597 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 598 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 599 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 600 */
  "BLOCKLINEARGRIP",                                          /* 601 */
  "BLOCKLINEARPARAMETER",                                     /* 602 */
  "BLOCKLOOKUPACTION",                                        /* 603 */
  "BLOCKLOOKUPGRIP",                                          /* 604 */
  "BLOCKLOOKUPPARAMETER",                                     /* 605 */
  "BLOCKMOVEACTION",                                          /* 606 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 607 */
  "BLOCKPOINTPARAMETER",                                      /* 608 */
  "BLOCKPOLARGRIP",                                           /* 609 */
  "BLOCKPOLARPARAMETER",                                      /* 610 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 611 */
  "BLOCKPROPERTIESTABLE",                                     /* 612 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 613 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 614 */
  "BLOCKREPRESENTATION",                                      /* 615 */
  "BLOCKROTATEACTION",                                        /* 616 */
  "BLOCKROTATIONGRIP",                                        /* 617 */
  "BLOCKROTATIONPARAMETER",                                   /* 618 */
  "BLOCKSCALEACTION",                                         /* 619 */
  "BLOCKSTRETCHACTION",                                       /* 620 */
  "BLOCKUSERPARAMETER",                                       /* 621 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 622 */
  "BLOCKVISIBILITYGRIP",                                      /* 623 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 624 */
  "BLOCKXYGRIP",                                              /* 625 */
  "BLOCKXYPARAMETER",                                         /* 626 */
  "CAMERA",                                                   /* 627 */
  "CELLSTYLEMAP",                                             /* 628 */
  "CONTEXTDATAMANAGER",                                       /* 629 */
  "CSACDOCUMENTOPTIONS",                                      /* 630 */
  "CURVEPATH",                                                /* 631 */
  "DATALINK",                                                 /* 632 */
  "DATATABLE",                                                /* 633 */
  "DBCOLOR",                                                  /* 634 */
  "DETAILVIEWSTYLE",                                          /* 635 */
  "DGNDEFINITION",                                            /* 636 */
  "DGNUNDERLAY",                                              /* 637 */
  "DICTIONARYVAR",                                            /* 638 */
  "DICTIONARYWDFLT",                                          /* 639 */
  "DIMASSOC",                                                 /* 640 */
  "DMDIMOBJECTCONTEXTDATA",                                   /* 641 */
  "DWFDEFINITION",                                            /* 642 */
  "DWFUNDERLAY",                                              /* 643 */
  "DYNAMICBLOCKPROXYNODE",                                    /* 644 */
  "DYNAMICBLOCKPURGEPREVENTER",                               /* 645 */
  "EVALUATION_GRAPH",                                         /* 646 */
  "EXTRUDEDSURFACE",                                          /* 647 */
  "FCFOBJECTCONTEXTDATA",                                     /* 648 */
  "FIELD",                                                    /* 649 */
  "FIELDLIST",                                                /* 650 */
  "FLIPPARAMETERENTITY",                                      /* 651 */
  "FLIPACTIONENTITY",                                         /* 652 */
  "GEODATA",                                                  /* 653 */
  "GEOMAPIMAGE",                                              /* 654 */
  "GEOPOSITIONMARKER",                                        /* 655 */
  "GRADIENT_BACKGROUND",                                      /* 656 */
  "GROUND_PLANE_BACKGROUND",                                  /* 657 */
  "HELIX",                                                    /* 658 */
  "IBL_BACKGROUND",                                           /* 659 */
  "IDBUFFER",                                                 /* 660 */
  "IMAGE",                                                    /* 661 */
  "IMAGEDEF",                                                 /* 662 */
  "IMAGEDEF_REACTOR",                                         /* 663 */
  "IMAGE_BACKGROUND",                                         /* 664 */
  "IM_STATIC_MAN",                                            /* 665 */
  "INDEX",                                                    /* 666 */
  "LARGE_RADIAL_DIMENSION",                                   /* 667 */
  "LAYER_FILTER",                                             /* 668 */
  "LAYER_INDEX",                                              /* 669 */
  "LAYOUTPRINTCONFIG",                                        /* 670 */
  "LEADEROBJECTCONTEXTDATA",                                  /* 671 */
  "LIGHT",                                                    /* 672 */
  "LIGHTLIST",                                                /* 673 */
  "LINEARPARAMETERENTITY",                                    /* 674 */
  "LOFTEDSURFACE",                                            /* 675 */
  "MATERIAL",                                                 /* 676 */
  "MENTALRAYRENDERSETTINGS",                                  /* 677 */
  "MESH",                                                     /* 678 */
  "MLEADEROBJECTCONTEXTDATA",                                 /* 679 */
  "MLEADERSTYLE",                                             /* 680 */
  "MOVEACTIONENTITY",                                         /* 681 */
  "MOTIONPATH",                                               /* 682 */
  "MPOLYGON",                                                 /* 683 */
  "MTEXTATTRIBUTEOBJECTCONTEXTDATA",                          /* 684 */
  "MTEXTOBJECTCONTEXTDATA",                                   /* 685 */
  "MULTILEADER",                                              /* 686 */
  "NAVISWORKSMODEL",                                          /* 687 */
  "NAVISWORKSMODELDEF",                                       /* 688 */
  "NPOCOLLECTION",                                            /* 689 */
  "NURBSURFACE",                                              /* 690 */
  "OBJECT_PTR",                                               /* 691 */
  "ORDDIMOBJECTCONTEXTDATA",                                  /* 692 */
  "PARTIAL_VIEWING_INDEX",                                    /* 693 */
  "PDFDEFINITION",                                            /* 694 */
  "PDFUNDERLAY",                                              /* 695 */
  "PERSUBENTMGR",                                             /* 696 */
  "PLANESURFACE",                                             /* 697 */
  "PLOTSETTINGS",                                             /* 698 */
  "POINTCLOUD",                                               /* 699 */
  "POINTCLOUDCOLORMAP",                                       /* 700 */
  "POINTCLOUDDEF",                                            /* 701 */
  "POINTCLOUDDEFEX",                                          /* 702 */
  "POINTCLOUDDEF_REACTOR",                                    /* 703 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 704 */
  "POINTCLOUDEX",                                             /* 705 */
  "POINTPARAMETERENTITY",                                     /* 706 */
  "POINTPATH",                                                /* 707 */
  "POLARGRIPENTITY",                                          /* 708 */
  "RADIMLGOBJECTCONTEXTDATA",                                 /* 709 */
  "RADIMOBJECTCONTEXTDATA",                                   /* 710 */
  "RAPIDRTRENDERSETTINGS",                                    /* 711 */
  "RASTERVARIABLES",                                          /* 712 */
  "RENDERENTRY",                                              /* 713 */
  "RENDERENVIRONMENT",                                        /* 714 */
  "RENDERGLOBAL",                                             /* 715 */
  "RENDERSETTINGS",                                           /* 716 */
  "REVOLVEDSURFACE",                                          /* 717 */
  "ROTATIONPARAMETERENTITY",                                  /* 718 */
  "ROTATEACTIONENTITY",                                       /* 719 */
  "RTEXT",                                                    /* 720 */
  "SCALE",                                                    /* 721 */
  "SCALEACTIONENTITY",                                        /* 722 */
  "SECTIONOBJECT",                                            /* 723 */
  "SECTIONVIEWSTYLE",                                         /* 724 */
  "SECTION_MANAGER",                                          /* 725 */
  "SECTION_SETTINGS",                                         /* 726 */
  "SKYLIGHT_BACKGROUND",                                      /* 727 */
  "SOLID_BACKGROUND",                                         /* 728 */
  "SORTENTSTABLE",                                            /* 729 */
  "SPATIAL_FILTER",                                           /* 730 */
  "SPATIAL_INDEX",                                            /* 731 */
  "STRETCHACTIONENTITY",                                      /* 732 */
  "SUN",                                                      /* 733 */
  "SUNSTUDY",                                                 /* 734 */
  "SWEPTSURFACE",                                             /* 735 */
  "SYSTEM_VAR_BASE",                                          /* 736 */
  "TABLE",                                                    /* 737 */
  "TABLECONTENT",                                             /* 738 */
  "TABLEGEOMETRY",                                            /* 739 */
  "TABLESTYLE",                                               /* 740 */
  "TEXTOBJECTCONTEXTDATA",                                    /* 741 */
  "TVDEVICEPROPERTIES",                                       /* 742 */
  "VISIBILITYGRIPENTITY",                                     /* 743 */
  "VISIBILITYPARAMETERENTITY",                                /* 744 */
  "VISUALSTYLE",                                              /* 745 */
  "WIPEOUT",                                                  /* 746 */
  "WIPEOUTVARIABLES",                                         /* 747 */
  "XREFPANELOBJECT",                                          /* 748 */
  "XYPARAMETERENTITY",                                        /* 749 */
  "BREAKDATA",                                                /* 750 */
  "BREAKPOINTREF",                                            /* 751 */
  "FLIPGRIPENTITY",                                           /* 752 */
  "LINEARGRIPENTITY",                                         /* 753 */
  "ROTATIONGRIPENTITY",                                       /* 754 */
  "XYGRIPENTITY",                                             /* 755 */
  "3DLINE",                                                   /* 756 */
  "REPEAT",                                                   /* 757 */
  "ENDREP",                                                   /* 758 */
  "JUMP",                                                     /* 759 */
  "LOAD",                                                     /* 760 */
  "ABSHDRAWINGSETTINGS",                                      /* 761 */
  "ACAECUSTOBJ",                                              /* 762 */
  "ACAEEEMGROBJ",                                             /* 763 */
  "ACAMCOMP",                                                 /* 764 */
  "ACAMCOMPDEF",                                              /* 765 */
  "ACAMCOMPDEFMGR",                                           /* 766 */
  "ACAMCOMPENT",                                              /* 767 */
  "ACAMCOMPENTCLONE",                                         /* 768 */
  "ACAMCONTEXT",                                              /* 769 */
  "ACAMCONTEXTMODELER",                                       /* 770 */
  "ACAMGBOMSTANDARDANSI",                                     /* 771 */
  "ACAMGBOMSTANDARDBSI",                                      /* 772 */
  "ACAMGBOMSTANDARDCSN",                                      /* 773 */
  "ACAMGBOMSTANDARDDIN",                                      /* 774 */
  "ACAMGBOMSTANDARDGB",                                       /* 775 */
  "ACAMGBOMSTANDARDGOST",                                     /* 776 */
  "ACAMGBOMSTANDARDISO",                                      /* 777 */
  "ACAMGBOMSTANDARDJIS",                                      /* 778 */
  "ACAMGDIMSTD",                                              /* 779 */
  "ACAMGFILTERDAT",                                           /* 780 */
  "ACAMGFILTEREDHOLECHART",                                   /* 781 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 782 */
  "ACAMGHOLECHARTORIGIN",                                     /* 783 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 784 */
  "ACAMGHOLECHARTPOINT",                                      /* 785 */
  "ACAMGHOLECHARTSTANDARDANSI",                               /* 786 */
  "ACAMGHOLECHARTSTANDARDBSI",                                /* 787 */
  "ACAMGHOLECHARTSTANDARDCSN",                                /* 788 */
  "ACAMGHOLECHARTSTANDARDDIN",                                /* 789 */
  "ACAMGHOLECHARTSTANDARDGB",                                 /* 790 */
  "ACAMGHOLECHARTSTANDARDGOST",                               /* 791 */
  "ACAMGHOLECHARTSTANDARDISO",                                /* 792 */
  "ACAMGHOLECHARTSTANDARDJIS",                                /* 793 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 794 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 795 */
  "ACAMGHOLECHARTSTDISO",                                     /* 796 */
  "ACAMGLAYSTD",                                              /* 797 */
  "ACAMGRCOMPDEF",                                            /* 798 */
  "ACAMGRCOMPDEFSET",                                         /* 799 */
  "ACAMGTITLESTD",                                            /* 800 */
  "ACAMMVDBACKUPOBJECT",                                      /* 801 */
  "ACAMPROJECT",                                              /* 802 */
  "ACAMSHAFTCOMPDEF",                                         /* 803 */
  "ACAMSTDPCOMPDEF",                                          /* 804 */
  "ACAMWBLOCKTEMPENTS",                                       /* 805 */
  "ACARRAYJIGENTITY",                                         /* 806 */
  "ACCMCONTEXT",                                              /* 807 */
  "ACDBCIRCARCRES",                                           /* 808 */
  "ACDBCYLINDERRES",                                          /* 809 */
  "ACDBDATTGTRES",                                            /* 810 */
  "ACDBDIMENSIONRES",                                         /* 811 */
  "ACDBELLIPSERES",                                           /* 812 */
  "ACDBENTITYCACHE",                                          /* 813 */
  "ACDBFCFRES",                                               /* 814 */
  "ACDBLINERES",                                              /* 815 */
  "ACDBNURBCURVERES",                                         /* 816 */
  "ACDBOPPOLYLINERES",                                        /* 817 */
  "ACDBPOINTRES",                                             /* 818 */
  "ACDBPOLYLINERES",                                          /* 819 */
  "ACDBRESOBJECT",                                            /* 820 */
  "ACDBSOLCIRCARCRES",                                        /* 821 */
  "ACDBSOLELLIPEDGERES",                                      /* 822 */
  "ACDBSOLLINEDGRES",                                         /* 823 */
  "ACDBSOLPLANERES",                                          /* 824 */
  "ACDBSOLSPLINEEDGERES",                                     /* 825 */
  "ACDBSTDPARTRES_ARC",                                       /* 826 */
  "ACDBSTDPARTRES_LINE",                                      /* 827 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 828 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 829 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 830 */
  "ACGREFACADMASTER",                                         /* 831 */
  "ACGREFMASTER",                                             /* 832 */
  "ACIMDBLSTATICVAR",                                         /* 833 */
  "ACIMINTSTATICVAR",                                         /* 834 */
  "ACIMINTSYSVAR",                                            /* 835 */
  "ACIMREALSYSVAR",                                           /* 836 */
  "ACIMSTATICVAR",                                            /* 837 */
  "ACIMSTRSTATICVAR",                                         /* 838 */
  "ACIMSTRSYSVAR",                                            /* 839 */
  "ACIMSYSVARMAN",                                            /* 840 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 841 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 842 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 843 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 844 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 845 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 846 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 847 */
  "ACMAPLEGENDDBOBJECT",                                      /* 848 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 849 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 850 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 851 */
  "ACMBALLOON",                                               /* 852 */
  "ACMBOM",                                                   /* 853 */
  "ACMBOMROW",                                                /* 854 */
  "ACMBOMROWSTRUCT",                                          /* 855 */
  "ACMBOMSTANDARDANSI",                                       /* 856 */
  "ACMBOMSTANDARDCSN",                                        /* 857 */
  "ACMBOMSTANDARDDIN",                                        /* 858 */
  "ACMBOMSTANDARDISO",                                        /* 859 */
  "ACMCENTERLINESTANDARDANSI",                                /* 860 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 861 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 862 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 863 */
  "ACMCENTERLINESTANDARDGB",                                  /* 864 */
  "ACMCENTERLINESTANDARDISO",                                 /* 865 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 866 */
  "ACMDATADICTIONARY",                                        /* 867 */
  "ACMDATAENTRY",                                             /* 868 */
  "ACMDATAENTRYBLOCK",                                        /* 869 */
  "ACMDATAENTRYPART",                                         /* 870 */
  "ACMDATUMID",                                               /* 871 */
  "ACMDATUMSTANDARDANSI",                                     /* 872 */
  "ACMDATUMSTANDARDBSI",                                      /* 873 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 874 */
  "ACMDATUMSTANDARDCSN",                                      /* 875 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 876 */
  "ACMDATUMSTANDARDDIN",                                      /* 877 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 878 */
  "ACMDATUMSTANDARDGB",                                       /* 879 */
  "ACMDATUMSTANDARDGOST",                                     /* 880 */
  "ACMDATUMSTANDARDISO",                                      /* 881 */
  "ACMDATUMSTANDARDISO2012",                                  /* 882 */
  "ACMDATUMSTANDARDJIS",                                      /* 883 */
  "ACMDATUMTARGET",                                           /* 884 */
  "ACMDETAILSTANDARDANSI",                                    /* 885 */
  "ACMDETAILSTANDARDBSI",                                     /* 886 */
  "ACMDETAILSTANDARDCSN",                                     /* 887 */
  "ACMDETAILSTANDARDCUSTOM",                                  /* 888 */
  "ACMDETAILSTANDARDDIN",                                     /* 889 */
  "ACMDETAILSTANDARDGB",                                      /* 890 */
  "ACMDETAILSTANDARDGOST",                                    /* 891 */
  "ACMDETAILSTANDARDISO",                                     /* 892 */
  "ACMDETAILSTANDARDJIS",                                     /* 893 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 894 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 895 */
  "ACMEDGRAPH",                                               /* 896 */
  "ACMEDGRNODE",                                              /* 897 */
  "ACMEDRAWINGMAN",                                           /* 898 */
  "ACMEVIEW",                                                 /* 899 */
  "ACME_DATABASE",                                            /* 900 */
  "ACME_DOCUMENT",                                            /* 901 */
  "ACMFCFRAME",                                               /* 902 */
  "ACMFCFSTANDARDANSI",                                       /* 903 */
  "ACMFCFSTANDARDANSI82",                                     /* 904 */
  "ACMFCFSTANDARDBSI",                                        /* 905 */
  "ACMFCFSTANDARDBSI2013",                                    /* 906 */
  "ACMFCFSTANDARDCSN",                                        /* 907 */
  "ACMFCFSTANDARDCSN2013",                                    /* 908 */
  "ACMFCFSTANDARDDIN",                                        /* 909 */
  "ACMFCFSTANDARDDIN2008",                                    /* 910 */
  "ACMFCFSTANDARDGB",                                         /* 911 */
  "ACMFCFSTANDARDGB2008",                                     /* 912 */
  "ACMFCFSTANDARDGOST",                                       /* 913 */
  "ACMFCFSTANDARDISO",                                        /* 914 */
  "ACMFCFSTANDARDISO2004",                                    /* 915 */
  "ACMFCFSTANDARDISO2012",                                    /* 916 */
  "ACMFCFSTANDARDJIS",                                        /* 917 */
  "ACMFCFSTANDARDJIS98",                                      /* 918 */
  "ACMFEATID",                                                /* 919 */
  "ACMIDSTANDARDANSI",                                        /* 920 */
  "ACMIDSTANDARDANSI82",                                      /* 921 */
  "ACMIDSTANDARDBSI",                                         /* 922 */
  "ACMIDSTANDARDBSI2013",                                     /* 923 */
  "ACMIDSTANDARDCSN",                                         /* 924 */
  "ACMIDSTANDARDCSN2013",                                     /* 925 */
  "ACMIDSTANDARDDIN",                                         /* 926 */
  "ACMIDSTANDARDDIN2008",                                     /* 927 */
  "ACMIDSTANDARDDIN2012",                                     /* 928 */
  "ACMIDSTANDARDGB",                                          /* 929 */
  "ACMIDSTANDARDGB2008",                                      /* 930 */
  "ACMIDSTANDARDGOST",                                        /* 931 */
  "ACMIDSTANDARDISO",                                         /* 932 */
  "ACMIDSTANDARDISO2004",                                     /* 933 */
  "ACMIDSTANDARDISO2012",                                     /* 934 */
  "ACMIDSTANDARDJIS",                                         /* 935 */
  "ACMIDSTDJIS",                                              /* 936 */
  "ACMJOINT",                                                 /* 937 */
  "ACMJOINTSTANDARDGOST",                                     /* 938 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 939 */
  "ACMNOTESTANDARDANSI",                                      /* 940 */
  "ACMNOTESTANDARDBSI",                                       /* 941 */
  "ACMNOTESTANDARDCSN",                                       /* 942 */
  "ACMNOTESTANDARDDIN",                                       /* 943 */
  "ACMNOTESTANDARDGB",                                        /* 944 */
  "ACMNOTESTANDARDGOST",                                      /* 945 */
  "ACMNOTESTANDARDISO",                                       /* 946 */
  "ACMNOTESTANDARDJIS",                                       /* 947 */
  "ACMPARAMPROPMGR",                                          /* 948 */
  "ACMPARTLIST",                                              /* 949 */
  "ACMPARTREF",                                               /* 950 */
  "ACMPICKOBJ",                                               /* 951 */
  "ACMPPTEMPLATEMGR",                                         /* 952 */
  "ACMPPVIEWDATAFILER",                                       /* 953 */
  "ACMSECTIONSTANDARDANSI",                                   /* 954 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 955 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 956 */
  "ACMSECTIONSTANDARDDIN",                                    /* 957 */
  "ACMSECTIONSTANDARDISO",                                    /* 958 */
  "ACMSECTIONSTANDARDISO2001",                                /* 959 */
  "ACMSECTIONSYMSTANDARDANSI",                                /* 960 */
  "ACMSECTIONSYMSTANDARDBSI",                                 /* 961 */
  "ACMSECTIONSYMSTANDARDBSI2001",                             /* 962 */
  "ACMSECTIONSYMSTANDARDCSN",                                 /* 963 */
  "ACMSECTIONSYMSTANDARDCSN2002",                             /* 964 */
  "ACMSECTIONSYMSTANDARDCUSTOM",                              /* 965 */
  "ACMSECTIONSYMSTANDARDDIN",                                 /* 966 */
  "ACMSECTIONSYMSTANDARDGB",                                  /* 967 */
  "ACMSECTIONSYMSTANDARDGB1998",                              /* 968 */
  "ACMSECTIONSYMSTANDARDGOST",                                /* 969 */
  "ACMSECTIONSYMSTANDARDISO",                                 /* 970 */
  "ACMSECTIONSYMSTANDARDISO2001",                             /* 971 */
  "ACMSECTIONSYMSTANDARDJIS",                                 /* 972 */
  "ACMSTANDARDANSI",                                          /* 973 */
  "ACMSTANDARDBSI",                                           /* 974 */
  "ACMSTANDARDCSN",                                           /* 975 */
  "ACMSTANDARDDIN",                                           /* 976 */
  "ACMSTANDARDGB",                                            /* 977 */
  "ACMSTANDARDGOST",                                          /* 978 */
  "ACMSTANDARDISO",                                           /* 979 */
  "ACMSTANDARDJIS",                                           /* 980 */
  "ACMSURFSTANDARDANSI",                                      /* 981 */
  "ACMSURFSTANDARDCSN",                                       /* 982 */
  "ACMSURFSTANDARDDIN",                                       /* 983 */
  "ACMSURFSTANDARDGB2006",                                    /* 984 */
  "ACMSURFSTANDARDISO",                                       /* 985 */
  "ACMSURFSTANDARDISO2002",                                   /* 986 */
  "ACMSURFSYM",                                               /* 987 */
  "ACMSURFTEXTSTANDARDANSI",                                  /* 988 */
  "ACMSURFTEXTSTANDARDBSI",                                   /* 989 */
  "ACMSURFTEXTSTANDARDBSI2002",                               /* 990 */
  "ACMSURFTEXTSTANDARDCSN",                                   /* 991 */
  "ACMSURFTEXTSTANDARDDIN",                                   /* 992 */
  "ACMSURFTEXTSTANDARDDIN2002",                               /* 993 */
  "ACMSURFTEXTSTANDARDGB",                                    /* 994 */
  "ACMSURFTEXTSTANDARDGOST",                                  /* 995 */
  "ACMSURFTEXTSTANDARDGOST2002",                              /* 996 */
  "ACMSURFTEXTSTANDARDISO",                                   /* 997 */
  "ACMSURFTEXTSTANDARDISO2002",                               /* 998 */
  "ACMSURFTEXTSTANDARDJIS",                                   /* 999 */
  "ACMSURFTEXTSTANDARDJIS2003",                               /* 1000 */
  "ACMTAPERSTANDARDANSI",                                     /* 1001 */
  "ACMTAPERSTANDARDBSI",                                      /* 1002 */
  "ACMTAPERSTANDARDCSN",                                      /* 1003 */
  "ACMTAPERSTANDARDDIN",                                      /* 1004 */
  "ACMTAPERSTANDARDGB",                                       /* 1005 */
  "ACMTAPERSTANDARDGOST",                                     /* 1006 */
  "ACMTAPERSTANDARDISO",                                      /* 1007 */
  "ACMTAPERSTANDARDJIS",                                      /* 1008 */
  "ACMTAPERSYM",                                              /* 1009 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1010 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1011 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1012 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1013 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1014 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1015 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1016 */
  "ACMWELDINGSTANDARDANSI",                                   /* 1017 */
  "ACMWELDINGSTANDARDBSI",                                    /* 1018 */
  "ACMWELDINGSTANDARDCSN",                                    /* 1019 */
  "ACMWELDINGSTANDARDDIN",                                    /* 1020 */
  "ACMWELDINGSTANDARDGB",                                     /* 1021 */
  "ACMWELDINGSTANDARDGOST",                                   /* 1022 */
  "ACMWELDINGSTANDARDISO",                                    /* 1023 */
  "ACMWELDINGSTANDARDJIS",                                    /* 1024 */
  "ACMWELDSTANDARDANSI",                                      /* 1025 */
  "ACMWELDSTANDARDCSN",                                       /* 1026 */
  "ACMWELDSTANDARDDIN",                                       /* 1027 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1028 */
  "ACMWELDSTANDARDISO",                                       /* 1029 */
  "ACMWELDSTANDARDISO2013",                                   /* 1030 */
  "ACMWELDSTANDARDISO2019",                                   /* 1031 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1032 */
  "ACMWELDSYM",                                               /* 1033 */
  "ACRFATTGENMGR",                                            /* 1034 */
  "ACRFINSADJ",                                               /* 1035 */
  "ACRFINSADJUSTERMGR",                                       /* 1036 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1037 */
  "ACRFOBJATTMGR",                                            /* 1038 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1039 */
  "AC_AM_2D_XREF_MGR",                                        /* 1040 */
  "AC_AM_BASIC_VIEW",                                         /* 1041 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1042 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1043 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1044 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1045 */
  "AC_AM_DETAIL_VIEW",                                        /* 1046 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1047 */
  "AC_AM_DIRTY_NODES",                                        /* 1048 */
  "AC_AM_HIDE_SITUATION",                                     /* 1049 */
  "AC_AM_MAPPER_CACHE",                                       /* 1050 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1051 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1052 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1053 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1054 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1055 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1056 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1057 */
  "ADAPPL",                                                   /* 1058 */
  "AECC_ALIGNMENT",                                           /* 1059 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1060 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1061 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1062 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1063 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1064 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1065 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1066 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1067 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1068 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1069 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1070 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1071 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1072 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1073 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1074 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1075 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1076 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1077 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1078 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1079 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1080 */
  "AECC_ANNOTATION",                                          /* 1081 */
  "AECC_APPURTENANCE",                                        /* 1082 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1083 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1084 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1085 */
  "AECC_ASSEMBLY",                                            /* 1086 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1087 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1088 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1089 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1090 */
  "AECC_BAND_STYLE",                                          /* 1091 */
  "AECC_BAND_STYLE_SET",                                      /* 1092 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1093 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1094 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1095 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1096 */
  "AECC_CATCHMENT_STYLE",                                     /* 1097 */
  "AECC_CIVILBASESTATE",                                      /* 1098 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1099 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1100 */
  "AECC_CLASS_NODE",                                          /* 1101 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1102 */
  "AECC_COGO_POINT",                                          /* 1103 */
  "AECC_CONTOUR",                                             /* 1104 */
  "AECC_CONTOURVIEW",                                         /* 1105 */
  "AECC_CONTOUR_STYLE",                                       /* 1106 */
  "AECC_CORRIDOR",                                            /* 1107 */
  "AECC_CORRIDOR_STYLE",                                      /* 1108 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1109 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1110 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1111 */
  "AECC_CURVE_TABLE",                                         /* 1112 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1113 */
  "AECC_DB_CFDBDATA",                                         /* 1114 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1115 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1116 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1117 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1118 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1119 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1120 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1121 */
  "AECC_DICT_RECORD",                                         /* 1122 */
  "AECC_DISP_REP",                                            /* 1123 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1124 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1125 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1126 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1127 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1128 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1129 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1130 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1131 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1132 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1133 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1134 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1135 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1136 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1137 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1138 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1139 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1140 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1141 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1142 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1143 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1144 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1145 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1146 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1147 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1148 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1149 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1150 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1151 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1152 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1153 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1154 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1155 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1156 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1157 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1158 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1159 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1160 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1161 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1162 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1163 */
  "AECC_DISP_REP_FACE",                                       /* 1164 */
  "AECC_DISP_REP_FEATURE",                                    /* 1165 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1166 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1167 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1168 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1169 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1170 */
  "AECC_DISP_REP_FITTING",                                    /* 1171 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1172 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1173 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1174 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1175 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1176 */
  "AECC_DISP_REP_GRADING",                                    /* 1177 */
  "AECC_DISP_REP_GRAPH",                                      /* 1178 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1179 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1180 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1181 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1182 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1183 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1184 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1185 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1186 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1187 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1188 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1189 */
  "AECC_DISP_REP_LABELING",                                   /* 1190 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1191 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1192 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1193 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1194 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1195 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1196 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1197 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1198 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1199 */
  "AECC_DISP_REP_NETWORK",                                    /* 1200 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1201 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1202 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1203 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1204 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1205 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1206 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1207 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1208 */
  "AECC_DISP_REP_PIPE",                                       /* 1209 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1210 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1211 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1212 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1213 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1214 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1215 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1216 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1217 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1218 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1219 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1220 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1221 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1222 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1223 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1224 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1225 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1226 */
  "AECC_DISP_REP_PROFILE",                                    /* 1227 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1228 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1229 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1230 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1231 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1232 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1233 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1234 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1235 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1236 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1237 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1238 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1239 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1240 */
  "AECC_DISP_REP_SECTION",                                    /* 1241 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1242 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1243 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1244 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1245 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1246 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1247 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1248 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1249 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1250 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1251 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1252 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1253 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1254 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1255 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1256 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1257 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1258 */
  "AECC_DISP_REP_SHEET",                                      /* 1259 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1260 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1261 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1262 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1263 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1264 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1265 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1266 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1267 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1268 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1269 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1270 */
  "AECC_DISP_REP_SURFACE",                                    /* 1271 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1272 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1273 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1274 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1275 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1276 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1277 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1278 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1279 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1280 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1281 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1282 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1283 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1284 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1285 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1286 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1287 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1288 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1289 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1290 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1291 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1292 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1293 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1294 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1295 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1296 */
  "AECC_ENTITY",                                              /* 1297 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1298 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1299 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1300 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1301 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1302 */
  "AECC_FCCL_INFOS",                                          /* 1303 */
  "AECC_FEATURE",                                             /* 1304 */
  "AECC_FEATURELINE_STYLE",                                   /* 1305 */
  "AECC_FEATURE_LABEL",                                       /* 1306 */
  "AECC_FEATURE_LINE",                                        /* 1307 */
  "AECC_FEATURE_STYLE",                                       /* 1308 */
  "AECC_FITTING",                                             /* 1309 */
  "AECC_FITTING_LABEL",                                       /* 1310 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1311 */
  "AECC_FITTING_STYLE",                                       /* 1312 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1313 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1314 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1315 */
  "AECC_GEO",                                                 /* 1316 */
  "AECC_GEO_AEC",                                             /* 1317 */
  "AECC_GRADEVIEW",                                           /* 1318 */
  "AECC_GRADING",                                             /* 1319 */
  "AECC_GRADING_CRITERIA",                                    /* 1320 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1321 */
  "AECC_GRADING_GROUP",                                       /* 1322 */
  "AECC_GRADING_STYLE",                                       /* 1323 */
  "AECC_GRAPH",                                               /* 1324 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1325 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1326 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1327 */
  "AECC_GRAPH_STYLE",                                         /* 1328 */
  "AECC_GRID_SURFACE",                                        /* 1329 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1330 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1331 */
  "AECC_INTERFERENCE",                                        /* 1332 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1333 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1334 */
  "AECC_INTERSECTION",                                        /* 1335 */
  "AECC_INTERSECTION_BASE",                                   /* 1336 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1337 */
  "AECC_INTERSECTION_STYLE",                                  /* 1338 */
  "AECC_LABEL",                                               /* 1339 */
  "AECC_LABELING",                                            /* 1340 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1341 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1342 */
  "AECC_LABEL_NODE",                                          /* 1343 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1344 */
  "AECC_LABEL_STYLE",                                         /* 1345 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1346 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1347 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1348 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1349 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1350 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1351 */
  "AECC_LEGEND_TABLE",                                        /* 1352 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1353 */
  "AECC_LINE_TABLE",                                          /* 1354 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1355 */
  "AECC_MAPCHECK",                                            /* 1356 */
  "AECC_MARKER_STYLE",                                        /* 1357 */
  "AECC_MASSHAULLINE",                                        /* 1358 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1359 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1360 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1361 */
  "AECC_MATCHLINE",                                           /* 1362 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1363 */
  "AECC_MATCHLINE_STYLE",                                     /* 1364 */
  "AECC_MATERIAL_STYLE",                                      /* 1365 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1366 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1367 */
  "AECC_NETWORK",                                             /* 1368 */
  "AECC_NETWORK_BASE",                                        /* 1369 */
  "AECC_NETWORK_PART",                                        /* 1370 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1371 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1372 */
  "AECC_NETWORK_PART_DEF",                                    /* 1373 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1374 */
  "AECC_NETWORK_PART_LIST",                                   /* 1375 */
  "AECC_NETWORK_PART_RULES",                                  /* 1376 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1377 */
  "AECC_NETWORK_RULE",                                        /* 1378 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1379 */
  "AECC_OBJECT",                                              /* 1380 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1381 */
  "AECC_PARCEL",                                              /* 1382 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1383 */
  "AECC_PARCEL_NODE",                                         /* 1384 */
  "AECC_PARCEL_SEGMENT",                                      /* 1385 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1386 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1387 */
  "AECC_PARCEL_STYLE",                                        /* 1388 */
  "AECC_PARCEL_TABLE",                                        /* 1389 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1390 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1391 */
  "AECC_PART_SECTION_LABEL",                                  /* 1392 */
  "AECC_PART_SIZE_FILTER",                                    /* 1393 */
  "AECC_PIPE",                                                /* 1394 */
  "AECC_PIPE_LABEL",                                          /* 1395 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1396 */
  "AECC_PIPE_RULES",                                          /* 1397 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1398 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1399 */
  "AECC_PIPE_STYLE",                                          /* 1400 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1401 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1402 */
  "AECC_PLANPROD",                                            /* 1403 */
  "AECC_POINT",                                               /* 1404 */
  "AECC_POINTCLOUD_DATA",                                     /* 1405 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1406 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1407 */
  "AECC_POINTVIEW",                                           /* 1408 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1409 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1410 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1411 */
  "AECC_POINT_GROUP",                                         /* 1412 */
  "AECC_POINT_GROUP_NODE",                                    /* 1413 */
  "AECC_POINT_NODE",                                          /* 1414 */
  "AECC_POINT_PG",                                            /* 1415 */
  "AECC_POINT_STYLE",                                         /* 1416 */
  "AECC_POINT_TABLE",                                         /* 1417 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1418 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1419 */
  "AECC_PRESSUREPIPE",                                        /* 1420 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1421 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1422 */
  "AECC_PRESSURE_PART",                                       /* 1423 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1424 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1425 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1426 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1427 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1428 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1429 */
  "AECC_PROFILE",                                             /* 1430 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1431 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1432 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1433 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1434 */
  "AECC_PROFILE_CROSSING",                                    /* 1435 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1436 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1437 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1438 */
  "AECC_PROFILE_PROJECTION",                                  /* 1439 */
  "AECC_PROFILE_STYLE",                                       /* 1440 */
  "AECC_PROFILE_VIEW",                                        /* 1441 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1442 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1443 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1444 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1445 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1446 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1447 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1448 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1449 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1450 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1451 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1452 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1453 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1454 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1455 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1456 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1457 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1458 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1459 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1460 */
  "AECC_QUERY_STATEMENT",                                     /* 1461 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1462 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1463 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1464 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1465 */
  "AECC_ROADWAYSTATE",                                        /* 1466 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1467 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1468 */
  "AECC_RUNTIMESTATE",                                        /* 1469 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1470 */
  "AECC_SAMPLE_LINE",                                         /* 1471 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1472 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1473 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1474 */
  "AECC_SECTION",                                             /* 1475 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1476 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1477 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1478 */
  "AECC_SECTION_CORRIDOR",                                    /* 1479 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1480 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1481 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1482 */
  "AECC_SECTION_LABEL_SET",                                   /* 1483 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1484 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1485 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1486 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1487 */
  "AECC_SECTION_PROJECTION",                                  /* 1488 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1489 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1490 */
  "AECC_SECTION_STYLE",                                       /* 1491 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1492 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1493 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1494 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1495 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1496 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1497 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1498 */
  "AECC_SETTINGS_NODE",                                       /* 1499 */
  "AECC_SHEET",                                               /* 1500 */
  "AECC_SHEET_STYLE",                                         /* 1501 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1502 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1503 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1504 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1505 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1506 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1507 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1508 */
  "AECC_STRUCTURE",                                           /* 1509 */
  "AECC_STRUCTURE_LABEL",                                     /* 1510 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1511 */
  "AECC_STRUCTURE_RULES",                                     /* 1512 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1513 */
  "AECC_STUCTURE_STYLE",                                      /* 1514 */
  "AECC_STYLE",                                               /* 1515 */
  "AECC_SUBASSEMBLY",                                         /* 1516 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1517 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1518 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1519 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1520 */
  "AECC_SURFACE",                                             /* 1521 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1522 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1523 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1524 */
  "AECC_SURFACE_STYLE",                                       /* 1525 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1526 */
  "AECC_SVFIGURE",                                            /* 1527 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1528 */
  "AECC_SVFIGURE_STYLE",                                      /* 1529 */
  "AECC_SVNETWORK",                                           /* 1530 */
  "AECC_SVNETWORK_STYLE",                                     /* 1531 */
  "AECC_TABLE",                                               /* 1532 */
  "AECC_TABLE_STYLE",                                         /* 1533 */
  "AECC_TAG_MANAGER",                                         /* 1534 */
  "AECC_TIN_SURFACE",                                         /* 1535 */
  "AECC_TREE_NODE",                                           /* 1536 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1537 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1538 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1539 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1540 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1541 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1542 */
  "AECC_VALIGNMENT_LABELING",                                 /* 1543 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1544 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1545 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1546 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1547 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1548 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1549 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1550 */
  "AECC_VIEWFRAME",                                           /* 1551 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1552 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1553 */
  "AECC_VIEWPORT_NODE",                                       /* 1554 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1555 */
  "AECC_XTREE_NODE",                                          /* 1556 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1557 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1558 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1559 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1560 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1561 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1562 */
  "AECS_DISP_REP_MEMBER",                                     /* 1563 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1564 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1565 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1566 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1567 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1568 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1569 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1570 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1571 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1572 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1573 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1574 */
  "AECS_MEMBER",                                              /* 1575 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1576 */
  "AECS_MEMBER_STYLE",                                        /* 1577 */
  "AEC_2DSECTION_STYLE",                                      /* 1578 */
  "AEC_2D_SECTION",                                           /* 1579 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1580 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1581 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1582 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1583 */
  "AEC_AECDBAREASTYLE",                                       /* 1584 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1585 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1586 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1587 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1588 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1589 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1590 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1591 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1592 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1593 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1594 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1595 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1596 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1597 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1598 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1599 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1600 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1601 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1602 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1603 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1604 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1605 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1606 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1607 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1608 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1609 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1610 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1611 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1612 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1613 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1614 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1615 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1616 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1617 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1618 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1619 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1620 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1621 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1622 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1623 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1624 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1625 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1626 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1627 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1628 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1629 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1630 */
  "AEC_AECDBZONEDEF",                                         /* 1631 */
  "AEC_AECDBZONESTYLE",                                       /* 1632 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1633 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1634 */
  "AEC_ANCHOR",                                               /* 1635 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1636 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1637 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1638 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1639 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1640 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1641 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1642 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1643 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1644 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1645 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1646 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1647 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1648 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1649 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1650 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1651 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1652 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1653 */
  "AEC_ANCHOR_RAILING",                                       /* 1654 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1655 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1656 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1657 */
  "AEC_ANCHOR_TO_REF",                                        /* 1658 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1659 */
  "AEC_AREA",                                                 /* 1660 */
  "AEC_AREAGROUP",                                            /* 1661 */
  "AEC_BDG_ELEVLINE",                                         /* 1662 */
  "AEC_BDG_SECTION",                                          /* 1663 */
  "AEC_BDG_SECTIONLINE",                                      /* 1664 */
  "AEC_BLOCK_REF",                                            /* 1665 */
  "AEC_BLOCK_REF_PATH",                                       /* 1666 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1667 */
  "AEC_CAMERA",                                               /* 1668 */
  "AEC_CEILING_GRID",                                         /* 1669 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1670 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1671 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1672 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1673 */
  "AEC_CLIP_VOLUME",                                          /* 1674 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1675 */
  "AEC_COLUMN_GRID",                                          /* 1676 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1677 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1678 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1679 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1680 */
  "AEC_CVSECTIONVIEW",                                        /* 1681 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1682 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1683 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1684 */
  "AEC_DC_CONTENT",                                           /* 1685 */
  "AEC_DICT_RECORD",                                          /* 1686 */
  "AEC_DIMENSION_GROUP",                                      /* 1687 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1688 */
  "AEC_DIM_STYLE",                                            /* 1689 */
  "AEC_DISPLAYTHEME",                                         /* 1690 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1691 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1692 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1693 */
  "AEC_DISP_PROPS",                                           /* 1694 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1695 */
  "AEC_DISP_PROPS_AREA",                                      /* 1696 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1697 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1698 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1699 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1700 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1701 */
  "AEC_DISP_PROPS_DIM",                                       /* 1702 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1703 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1704 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1705 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1706 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1707 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1708 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1709 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1710 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1711 */
  "AEC_DISP_PROPS_ENT",                                       /* 1712 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1713 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1714 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1715 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1716 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1717 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1718 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1719 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1720 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1721 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1722 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1723 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1724 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1725 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1726 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1727 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1728 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1729 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1730 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1731 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1732 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1733 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1734 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1735 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1736 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1737 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1738 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1739 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1740 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1741 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1742 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1743 */
  "AEC_DISP_PROPS_WALL",                                      /* 1744 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1745 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1746 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1747 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1748 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1749 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1750 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1751 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1752 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1753 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1754 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1755 */
  "AEC_DISP_REP",                                             /* 1756 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1757 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1758 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1759 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1760 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1761 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1762 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1763 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1764 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1765 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1766 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1767 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1768 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1769 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1770 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1771 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1772 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1773 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1774 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1775 */
  "AEC_DISP_REP_AREA",                                        /* 1776 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1777 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1778 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1779 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1780 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1781 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1782 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1783 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1784 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1785 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1786 */
  "AEC_DISP_REP_CAMERA",                                      /* 1787 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1788 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1789 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1790 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1791 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1792 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1793 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1794 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1795 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1796 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1797 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1798 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1799 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1800 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1801 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1802 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1803 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1804 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1805 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1806 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1807 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1808 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1809 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1810 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1811 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1812 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1813 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1814 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1815 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1816 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1817 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1818 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1819 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1820 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1821 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1822 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1823 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1824 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1825 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1826 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1827 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1828 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1829 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1830 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1831 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1832 */
  "AEC_DISP_REP_CONFIG",                                      /* 1833 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1834 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1835 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1836 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1837 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1838 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1839 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1840 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1841 */
  "AEC_DISP_REP_DOOR",                                        /* 1842 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1843 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1844 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1845 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1846 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1847 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1848 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1849 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1850 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1851 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1852 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1853 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1854 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1855 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1856 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1857 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1858 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1859 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1860 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1861 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1862 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1863 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1864 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1865 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1866 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1867 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1868 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1869 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1870 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1871 */
  "AEC_DISP_REP_OPENING",                                     /* 1872 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1873 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1874 */
  "AEC_DISP_REP_POLYGON",                                     /* 1875 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1876 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1877 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1878 */
  "AEC_DISP_REP_RAILING",                                     /* 1879 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1880 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1881 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1882 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1883 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1884 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1885 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1886 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1887 */
  "AEC_DISP_REP_ROOF",                                        /* 1888 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1889 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1890 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1891 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1892 */
  "AEC_DISP_REP_SET",                                         /* 1893 */
  "AEC_DISP_REP_SLAB",                                        /* 1894 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1895 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1896 */
  "AEC_DISP_REP_SLICE",                                       /* 1897 */
  "AEC_DISP_REP_SPACE",                                       /* 1898 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1899 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1900 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1901 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1902 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1903 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1904 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1905 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1906 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1907 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1908 */
  "AEC_DISP_REP_STAIR",                                       /* 1909 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1910 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1911 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1912 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1913 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1914 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1915 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1916 */
  "AEC_DISP_REP_WALL",                                        /* 1917 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1918 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1919 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1920 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1921 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1922 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1923 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1924 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1925 */
  "AEC_DISP_REP_WINDOW",                                      /* 1926 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1927 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1928 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1929 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1930 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1931 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1932 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 1933 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 1934 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 1935 */
  "AEC_DISP_REP_ZONE",                                        /* 1936 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 1937 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 1938 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 1939 */
  "AEC_DISPREPWALLXSECTION",                                  /* 1940 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 1941 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 1942 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 1943 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 1944 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 1945 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 1946 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 1947 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 1948 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 1949 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 1950 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 1951 */
  "AEC_DOOR",                                                 /* 1952 */
  "AEC_DOOR_STYLE",                                           /* 1953 */
  "AEC_ENDCAP_STYLE",                                         /* 1954 */
  "AEC_ENTITY",                                               /* 1955 */
  "AEC_ENT_REF",                                              /* 1956 */
  "AEC_FRAME_DEF",                                            /* 1957 */
  "AEC_GEO",                                                  /* 1958 */
  "AEC_GRID_ASSEMBLY",                                        /* 1959 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 1960 */
  "AEC_LAYERKEY_STYLE",                                       /* 1961 */
  "AEC_LAYOUT_CURVE",                                         /* 1962 */
  "AEC_LAYOUT_GRID2D",                                        /* 1963 */
  "AEC_LAYOUT_GRID3D",                                        /* 1964 */
  "AEC_LAYOUT_TOOL",                                          /* 1965 */
  "AEC_LIST_DEF",                                             /* 1966 */
  "AEC_LIST_ITEM",                                            /* 1967 */
  "AEC_MASKBLOCK_DEF",                                        /* 1968 */
  "AEC_MASKBLOCK_REF",                                        /* 1969 */
  "AEC_MASS_ELEM",                                            /* 1970 */
  "AEC_MASS_ELEM_STYLE",                                      /* 1971 */
  "AEC_MASS_GROUP",                                           /* 1972 */
  "AEC_MATERIAL_DEF",                                         /* 1973 */
  "AEC_MVBLOCK_DEF",                                          /* 1974 */
  "AEC_MVBLOCK_REF",                                          /* 1975 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 1976 */
  "AEC_OBJECT",                                               /* 1977 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 1978 */
  "AEC_OPENFILLER",                                           /* 1979 */
  "AEC_OPENING",                                              /* 1980 */
  "AEC_OPENINGBASE",                                          /* 1981 */
  "AEC_POINT",                                                /* 1982 */
  "AEC_POLYGON",                                              /* 1983 */
  "AEC_POLYGON_STYLE",                                        /* 1984 */
  "AEC_PROFILE_DEF",                                          /* 1985 */
  "AEC_PROPERTY_SET_DEF",                                     /* 1986 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 1987 */
  "AEC_RAILING",                                              /* 1988 */
  "AEC_RAILING_STYLE",                                        /* 1989 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 1990 */
  "AEC_REF_DOC",                                              /* 1991 */
  "AEC_ROOF",                                                 /* 1992 */
  "AEC_ROOFSLAB",                                             /* 1993 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 1994 */
  "AEC_ROOFSLAB_STYLE",                                       /* 1995 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 1996 */
  "AEC_SCHEDULE_TABLE",                                       /* 1997 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 1998 */
  "AEC_SLAB",                                                 /* 1999 */
  "AEC_SLABBASE",                                             /* 2000 */
  "AEC_SLABEDGE_STYLE",                                       /* 2001 */
  "AEC_SLAB_STYLE",                                           /* 2002 */
  "AEC_SLICE",                                                /* 2003 */
  "AEC_SPACE",                                                /* 2004 */
  "AEC_SPACE_BOUNDARY",                                       /* 2005 */
  "AEC_SPACE_STYLES",                                         /* 2006 */
  "AEC_STAIR",                                                /* 2007 */
  "AEC_STAIR_STYLE",                                          /* 2008 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2009 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2010 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2011 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2012 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2013 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2014 */
  "AEC_TEXT_NOTE",                                            /* 2015 */
  "AEC_VARS",                                                 /* 2016 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2017 */
  "AEC_VARS_ARCHBASE",                                        /* 2018 */
  "AEC_VARS_DWG_SETUP",                                       /* 2019 */
  "AEC_VARS_MUNICH",                                          /* 2020 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2021 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2022 */
  "AEC_WALL",                                                 /* 2023 */
  "AEC_WALLMOD_STYLE",                                        /* 2024 */
  "AEC_WALL_STYLE",                                           /* 2025 */
  "AEC_WINDOW",                                               /* 2026 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2027 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2028 */
  "AEC_WINDOW_STYLE",                                         /* 2029 */
  "AEC_ZONE",                                                 /* 2030 */
  "ALIGNMENTGRIPENTITY",                                      /* 2031 */
  "AMCONTEXTMGR",                                             /* 2032 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2033 */
  "AMDTADMENUSTATE",                                          /* 2034 */
  "AMDTAMMENUSTATE",                                          /* 2035 */
  "AMDTANNOTATIONLABEL",                                      /* 2036 */
  "AMDTBROWSERDBTAB",                                         /* 2037 */
  "AMDTDETAILSYM",                                            /* 2038 */
  "AMDTDETAILSYMLABEL",                                       /* 2039 */
  "AMDTDMMENUSTATE",                                          /* 2040 */
  "AMDTEDGELIBOBJECT",                                        /* 2041 */
  "AMDTEDGELIBRARY",                                          /* 2042 */
  "AMDTEDGESTANDARDDIN",                                      /* 2043 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2044 */
  "AMDTEDGESTANDARDGB",                                       /* 2045 */
  "AMDTEDGESTANDARDGOST",                                     /* 2046 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2047 */
  "AMDTEDGESTANDARDISO",                                      /* 2048 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2049 */
  "AMDTEDGESTANDARDJIS",                                      /* 2050 */
  "AMDTEDGESYM",                                              /* 2051 */
  "AMDTFCFLIBOBJECT",                                         /* 2052 */
  "AMDTFCFLIBRARY",                                           /* 2053 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2054 */
  "AMDTGROUPOBJECT",                                          /* 2055 */
  "AMDTINTERNALREACTOR",                                      /* 2056 */
  "AMDTITEMFILTER",                                           /* 2057 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2058 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2059 */
  "AMDTITEMFILTERPARTS",                                      /* 2060 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2061 */
  "AMDTJOINTLIBOBJECT",                                       /* 2062 */
  "AMDTJOINTLIBRARY",                                         /* 2063 */
  "AMDTMCOMMENUSTATE",                                        /* 2064 */
  "AMDTMENUSTATEMGR",                                         /* 2065 */
  "AMDTNAMEDATTR",                                            /* 2066 */
  "AMDTNOTE",                                                 /* 2067 */
  "AMDTNOTETEMPLATEDB",                                       /* 2068 */
  "AMDTRANGEFLTR",                                            /* 2069 */
  "AMDTSECTIONSYM",                                           /* 2070 */
  "AMDTSECTIONSYMLABEL",                                      /* 2071 */
  "AMDTSHEETFLTR",                                            /* 2072 */
  "AMDTSURFPROCESS",                                          /* 2073 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2074 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2075 */
  "AMDTSYSATTR",                                              /* 2076 */
  "AMDTVIEWFLTR",                                             /* 2077 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2078 */
  "AMDTWELDINGLIBRARY",                                       /* 2079 */
  "AMGCAMSYMDIAGRAM",                                         /* 2080 */
  "AMGCAMSYMFLATCAM",                                         /* 2081 */
  "AMGCAMSYMFOLLOWER",                                        /* 2082 */
  "AMGCAMSYMTABLE",                                           /* 2083 */
  "AMGOBJPROPCFG",                                            /* 2084 */
  "AMGSETTINGSOBJ",                                           /* 2085 */
  "AMIMASTER",                                                /* 2086 */
  "AM_ADCIRCTRLINE",                                          /* 2087 */
  "AM_ADLINCTRLINE",                                          /* 2088 */
  "AM_BASE_VIEW",                                             /* 2089 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2090 */
  "AM_CLDFLTS",                                               /* 2091 */
  "AM_DRAWING_MGR",                                           /* 2092 */
  "AM_DWGMGR_NAME",                                           /* 2093 */
  "AM_DWG_DOCUMENT",                                          /* 2094 */
  "AM_DWG_SHEET",                                             /* 2095 */
  "AM_DWG_VIEWPORT",                                          /* 2096 */
  "AM_GREF_AXIS",                                             /* 2097 */
  "AM_GREF_PLANE",                                            /* 2098 */
  "AM_ORTHO_VIEW",                                            /* 2099 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2100 */
  "AM_VIEWDIMDIAMETER",                                       /* 2101 */
  "AM_VIEWDIMLINEAR",                                         /* 2102 */
  "AM_VIEWDIMPARMAP",                                         /* 2103 */
  "BINRECORD",                                                /* 2104 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2105 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2106 */
  "CATALOGSTATE",                                             /* 2107 */
  "CBROWSERAPPOBJECT",                                        /* 2108 */
  "DEPMGR",                                                   /* 2109 */
  "DMBASEELEMENT",                                            /* 2110 */
  "DMDEFAULTSTYLE",                                           /* 2111 */
  "DMLEGEND",                                                 /* 2112 */
  "DMMAP",                                                    /* 2113 */
  "DMMAPMANAGER",                                             /* 2114 */
  "DMSTYLECATEGORY",                                          /* 2115 */
  "DMSTYLELIBRARY",                                           /* 2116 */
  "DMSTYLEREFERENCE",                                         /* 2117 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2118 */
  "DMSURROGATESTYLESETS",                                     /* 2119 */
  "DM_PLACEHOLDER",                                           /* 2120 */
  "EXACTERMXREFMAP",                                          /* 2121 */
  "EXACXREFPANELOBJECT",                                      /* 2122 */
  "EXPO_NOTIFYBLOCK",                                         /* 2123 */
  "EXPO_NOTIFYHALL",                                          /* 2124 */
  "EXPO_NOTIFYPILLAR",                                        /* 2125 */
  "EXPO_NOTIFYSTAND",                                         /* 2126 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2127 */
  "GSMANAGER",                                                /* 2128 */
  "IRD_DSC_DICT",                                             /* 2129 */
  "IRD_DSC_RECORD",                                           /* 2130 */
  "IRD_OBJ_RECORD",                                           /* 2131 */
  "MAPFSMRVOBJECT",                                           /* 2132 */
  "MAPGWSUNDOOBJECT",                                         /* 2133 */
  "MAPIAMMODULE",                                             /* 2134 */
  "MAPIAMMOUDLE",                                             /* 2135 */
  "MAPMETADATAOBJECT",                                        /* 2136 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2137 */
  "McDbContainer2",                                           /* 2138 */
  "McDbMarker",                                               /* 2139 */
  "NAMEDAPPL",                                                /* 2140 */
  "NEWSTDPARTPARLIST",                                        /* 2141 */
  "NOTEPOSITION",                                             /* 2142 */
  "OBJCLONER",                                                /* 2143 */
  "PARAMMGR",                                                 /* 2144 */
  "PARAMSCOPE",                                               /* 2145 */
  "PILLAR",                                                   /* 2146 */
  "STDPART2D",                                                /* 2147 */
  "TCH_ARROW",                                                /* 2148 */
  "TCH_AXIS_LABEL",                                           /* 2149 */
  "TCH_BLOCK_INSERT",                                         /* 2150 */
  "TCH_COLUMN",                                               /* 2151 */
  "TCH_DBCONFIG",                                             /* 2152 */
  "TCH_DIMENSION2",                                           /* 2153 */
  "TCH_DRAWINGINDEX",                                         /* 2154 */
  "TCH_HANDRAIL",                                             /* 2155 */
  "TCH_LINESTAIR",                                            /* 2156 */
  "TCH_OPENING",                                              /* 2157 */
  "TCH_RECTSTAIR",                                            /* 2158 */
  "TCH_SLAB",                                                 /* 2159 */
  "TCH_SPACE",                                                /* 2160 */
  "TCH_TEXT",                                                 /* 2161 */
  "TCH_WALL",                                                 /* 2162 */
  "TGrupoPuntos",                                             /* 2163 */
  "VAACIMAGEINVENTORY",                                       /* 2164 */
  "VAACXREFPANELOBJECT",                                      /* 2165 */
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
  "ACMECOMMANDHISTORY",                                       /* 512 */
  "ACMESCOPE",                                                /* 513 */
  "ACMESTATEMGR",                                             /* 514 */
  "ACRFVPORTINSADJ",                                          /* 515 */
  "ACSH_BOOLEAN_CLASS",                                       /* 516 */
  "ACSH_BOX_CLASS",                                           /* 517 */
  "ACSH_BREP_CLASS",                                          /* 518 */
  "ACSH_CHAMFER_CLASS",                                       /* 519 */
  "ACSH_CONE_CLASS",                                          /* 520 */
  "ACSH_CYLINDER_CLASS",                                      /* 521 */
  "ACSH_EXTRUSION_CLASS",                                     /* 522 */
  "ACSH_FILLET_CLASS",                                        /* 523 */
  "ACSH_HISTORY_CLASS",                                       /* 524 */
  "ACSH_LOFT_CLASS",                                          /* 525 */
  "ACSH_PYRAMID_CLASS",                                       /* 526 */
  "ACSH_REVOLVE_CLASS",                                       /* 527 */
  "ACSH_SPHERE_CLASS",                                        /* 528 */
  "ACSH_SWEEP_CLASS",                                         /* 529 */
  "ACSH_TORUS_CLASS",                                         /* 530 */
  "ACSH_WEDGE_CLASS",                                         /* 531 */
  "ACDB_ALDIMOBJECTCONTEXTDATA_CLASS",                        /* 532 */
  "ALIGNMENTPARAMETERENTITY",                                 /* 533 */
  "AM_VIEW_DISPLAY",                                          /* 534 */
  "AM_VIEW_SELECT_FILTER",                                    /* 535 */
  "AM_VWNOTEADAPTER",                                         /* 536 */
  "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",                       /* 537 */
  "ACDB_ANNOTSCALEOBJECTCONTEXTDATA_CLASS",                   /* 538 */
  "ARCALIGNEDTEXT",                                           /* 539 */
  "ARC_DIMENSION",                                            /* 540 */
  "ACDBASSOC2DCONSTRAINTGROUP",                               /* 541 */
  "ACDBASSOC3POINTANGULARDIMACTIONBODY",                      /* 542 */
  "ACDBASSOCACTION",                                          /* 543 */
  "ACDBASSOCACTIONPARAM",                                     /* 544 */
  "ACDBASSOCALIGNEDDIMACTIONBODY",                            /* 545 */
  "ACDBASSOCARRAYACTIONBODY",                                 /* 546 */
  "ACDBASSOCARRAYMODIFYACTIONBODY",                           /* 547 */
  "ACDBASSOCARRAYMODIFYPARAMETERS",                           /* 548 */
  "ACDBASSOCARRAYPATHPARAMETERS",                             /* 549 */
  "ACDBASSOCARRAYPOLARPARAMETERS",                            /* 550 */
  "ACDBASSOCARRAYRECTANGULARPARAMETERS",                      /* 551 */
  "ACDBASSOCASMBODYACTIONPARAM",                              /* 552 */
  "ACDBASSOCBLENDSURFACEACTIONBODY",                          /* 553 */
  "ACDBASSOCCOMPOUNDACTIONPARAM",                             /* 554 */
  "ACDBASSOCDEPENDENCY",                                      /* 555 */
  "ACDBASSOCDIMDEPENDENCYBODY",                               /* 556 */
  "ACDBASSOCEDGEACTIONPARAM",                                 /* 557 */
  "ACDBASSOCEDGECHAMFERACTIONBODY",                           /* 558 */
  "ACDBASSOCEDGEFILLETACTIONBODY",                            /* 559 */
  "ACDBASSOCEXTENDSURFACEACTIONBODY",                         /* 560 */
  "ACDBASSOCEXTRUDEDSURFACEACTIONBODY",                       /* 561 */
  "ACDBASSOCFACEACTIONPARAM",                                 /* 562 */
  "ACDBASSOCFILLETSURFACEACTIONBODY",                         /* 563 */
  "ACDBASSOCGEOMDEPENDENCY",                                  /* 564 */
  "ACDBASSOCLOFTEDSURFACEACTIONBODY",                         /* 565 */
  "ACDBASSOCMLEADERACTIONBODY",                               /* 566 */
  "ACDBASSOCNETWORK",                                         /* 567 */
  "ACDBASSOCNETWORKSURFACEACTIONBODY",                        /* 568 */
  "ACDBASSOCOBJECTACTIONPARAM",                               /* 569 */
  "ACDBASSOCOFFSETSURFACEACTIONBODY",                         /* 570 */
  "ACDBASSOCORDINATEDIMACTIONBODY",                           /* 571 */
  "ACDBASSOCOSNAPPOINTREFACTIONPARAM",                        /* 572 */
  "ACDBASSOCPATCHSURFACEACTIONBODY",                          /* 573 */
  "ACDBASSOCPATHACTIONPARAM",                                 /* 574 */
  "ACDBASSOCPERSSUBENTMANAGER",                               /* 575 */
  "ACDBASSOCPLANESURFACEACTIONBODY",                          /* 576 */
  "ACDBASSOCPOINTREFACTIONPARAM",                             /* 577 */
  "ACDBASSOCRESTOREENTITYSTATEACTIONBODY",                    /* 578 */
  "ACDBASSOCREVOLVEDSURFACEACTIONBODY",                       /* 579 */
  "ACDBASSOCROTATEDDIMACTIONBODY",                            /* 580 */
  "ACDBASSOCSWEPTSURFACEACTIONBODY",                          /* 581 */
  "ACDBASSOCTRIMSURFACEACTIONBODY",                           /* 582 */
  "ACDBASSOCVALUEDEPENDENCY",                                 /* 583 */
  "ACDBASSOCVARIABLE",                                        /* 584 */
  "ACDBASSOCVERTEXACTIONPARAM",                               /* 585 */
  "BASEPOINTPARAMETERENTITY",                                 /* 586 */
  "ACDB_BLKREFOBJECTCONTEXTDATA_CLASS",                       /* 587 */
  "BLOCKALIGNEDCONSTRAINTPARAMETER",                          /* 588 */
  "BLOCKALIGNMENTGRIP",                                       /* 589 */
  "BLOCKALIGNMENTPARAMETER",                                  /* 590 */
  "BLOCKANGULARCONSTRAINTPARAMETER",                          /* 591 */
  "BLOCKARRAYACTION",                                         /* 592 */
  "BLOCKBASEPOINTPARAMETER",                                  /* 593 */
  "BLOCKDIAMETRICCONSTRAINTPARAMETER",                        /* 594 */
  "BLOCKFLIPACTION",                                          /* 595 */
  "BLOCKFLIPGRIP",                                            /* 596 */
  "BLOCKFLIPPARAMETER",                                       /* 597 */
  "BLOCKGRIPLOCATIONCOMPONENT",                               /* 598 */
  "BLOCKHORIZONTALCONSTRAINTPARAMETER",                       /* 599 */
  "BLOCKLINEARCONSTRAINTPARAMETER",                           /* 600 */
  "BLOCKLINEARGRIP",                                          /* 601 */
  "BLOCKLINEARPARAMETER",                                     /* 602 */
  "BLOCKLOOKUPACTION",                                        /* 603 */
  "BLOCKLOOKUPGRIP",                                          /* 604 */
  "BLOCKLOOKUPPARAMETER",                                     /* 605 */
  "BLOCKMOVEACTION",                                          /* 606 */
  "BLOCKPARAMDEPENDENCYBODY",                                 /* 607 */
  "BLOCKPOINTPARAMETER",                                      /* 608 */
  "BLOCKPOLARGRIP",                                           /* 609 */
  "BLOCKPOLARPARAMETER",                                      /* 610 */
  "BLOCKPOLARSTRETCHACTION",                                  /* 611 */
  "BLOCKPROPERTIESTABLE",                                     /* 612 */
  "BLOCKPROPERTIESTABLEGRIP",                                 /* 613 */
  "BLOCKRADIALCONSTRAINTPARAMETER",                           /* 614 */
  "ACDB_BLOCKREPRESENTATION_DATA",                            /* 615 */
  "BLOCKROTATEACTION",                                        /* 616 */
  "BLOCKROTATIONGRIP",                                        /* 617 */
  "BLOCKROTATIONPARAMETER",                                   /* 618 */
  "BLOCKSCALEACTION",                                         /* 619 */
  "BLOCKSTRETCHACTION",                                       /* 620 */
  "BLOCKUSERPARAMETER",                                       /* 621 */
  "BLOCKVERTICALCONSTRAINTPARAMETER",                         /* 622 */
  "BLOCKVISIBILITYGRIP",                                      /* 623 */
  "BLOCKVISIBILITYPARAMETER",                                 /* 624 */
  "BLOCKXYGRIP",                                              /* 625 */
  "BLOCKXYPARAMETER",                                         /* 626 */
  "CAMERA",                                                   /* 627 */
  "CELLSTYLEMAP",                                             /* 628 */
  "CONTEXTDATAMANAGER",                                       /* 629 */
  "CSACDOCUMENTOPTIONS",                                      /* 630 */
  "ACDBCURVEPATH",                                            /* 631 */
  "DATALINK",                                                 /* 632 */
  "DATATABLE",                                                /* 633 */
  "DBCOLOR",                                                  /* 634 */
  "ACDBDETAILVIEWSTYLE",                                      /* 635 */
  "DGNDEFINITION",                                            /* 636 */
  "DGNUNDERLAY",                                              /* 637 */
  "DICTIONARYVAR",                                            /* 638 */
  "ACDBDICTIONARYWDFLT",                                      /* 639 */
  "DIMASSOC",                                                 /* 640 */
  "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",                        /* 641 */
  "DWFDEFINITION",                                            /* 642 */
  "DWFUNDERLAY",                                              /* 643 */
  "ACDB_DYNAMICBLOCKPROXYNODE",                               /* 644 */
  "ACDB_DYNAMICBLOCKPURGEPREVENTER_VERSION",                  /* 645 */
  "ACAD_EVALUATION_GRAPH",                                    /* 646 */
  "EXTRUDEDSURFACE",                                          /* 647 */
  "ACDB_FCFOBJECTCONTEXTDATA_CLASS",                          /* 648 */
  "FIELD",                                                    /* 649 */
  "FIELDLIST",                                                /* 650 */
  "FLIPPARAMETERENTITY",                                      /* 651 */
  "FLIPACTIONENTITY",                                         /* 652 */
  "GEODATA",                                                  /* 653 */
  "GEOMAPIMAGE",                                              /* 654 */
  "POSITIONMARKER",                                           /* 655 */
  "GRADIENT_BACKGROUND",                                      /* 656 */
  "GROUND_PLANE_BACKGROUND",                                  /* 657 */
  "HELIX",                                                    /* 658 */
  "RAPIDRTRENDERENVIRONMENT",                                 /* 659 */
  "IDBUFFER",                                                 /* 660 */
  "IMAGE",                                                    /* 661 */
  "IMAGEDEF",                                                 /* 662 */
  "IMAGEDEF_REACTOR",                                         /* 663 */
  "IMAGE_BACKGROUND",                                         /* 664 */
  "IM_STATIC_MAN",                                            /* 665 */
  "INDEX",                                                    /* 666 */
  "LARGE_RADIAL_DIMENSION",                                   /* 667 */
  "LAYER_FILTER",                                             /* 668 */
  "LAYER_INDEX",                                              /* 669 */
  "LAYOUTPRINTCONFIG",                                        /* 670 */
  "ACDB_LEADEROBJECTCONTEXTDATA_CLASS",                       /* 671 */
  "LIGHT",                                                    /* 672 */
  "LIGHTLIST",                                                /* 673 */
  "LINEARPARAMETERENTITY",                                    /* 674 */
  "LOFTEDSURFACE",                                            /* 675 */
  "MATERIAL",                                                 /* 676 */
  "MENTALRAYRENDERSETTINGS",                                  /* 677 */
  "MESH",                                                     /* 678 */
  "ACDB_MLEADEROBJECTCONTEXTDATA_CLASS",                      /* 679 */
  "MLEADERSTYLE",                                             /* 680 */
  "MOVEACTIONENTITY",                                         /* 681 */
  "ACDBMOTIONPATH",                                           /* 682 */
  "MPOLYGON",                                                 /* 683 */
  "ACDB_MTEXTATTRIBUTEOBJECTCONTEXTDATA_CLASS",               /* 684 */
  "ACDB_MTEXTOBJECTCONTEXTDATA_CLASS",                        /* 685 */
  "MULTILEADER",                                              /* 686 */
  "COORDINATION_MODEL",                                       /* 687 */
  "ACDBNAVISWORKSMODELDEF",                                   /* 688 */
  "NPOCOLLECTION",                                            /* 689 */
  "NURBSURFACE",                                              /* 690 */
  "OBJECT_PTR",                                               /* 691 */
  "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",                       /* 692 */
  "PARTIAL_VIEWING_INDEX",                                    /* 693 */
  "PDFDEFINITION",                                            /* 694 */
  "PDFUNDERLAY",                                              /* 695 */
  "ACDBPERSSUBENTMANAGER",                                    /* 696 */
  "PLANESURFACE",                                             /* 697 */
  "PLOTSETTINGS",                                             /* 698 */
  "POINTCLOUD",                                               /* 699 */
  "ACDBPOINTCLOUDCOLORMAP",                                   /* 700 */
  "POINTCLOUDDEF",                                            /* 701 */
  "POINTCLOUDDEFEX",                                          /* 702 */
  "POINTCLOUDDEF_REACTOR",                                    /* 703 */
  "POINTCLOUDDEF_REACTOR_EX",                                 /* 704 */
  "POINTCLOUDEX",                                             /* 705 */
  "POINTPARAMETERENTITY",                                     /* 706 */
  "ACDBPOINTPATH",                                            /* 707 */
  "POLARGRIPENTITY",                                          /* 708 */
  "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",                      /* 709 */
  "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",                        /* 710 */
  "RAPIDRTRENDERSETTINGS",                                    /* 711 */
  "RASTERVARIABLES",                                          /* 712 */
  "RENDERENTRY",                                              /* 713 */
  "RENDERENVIRONMENT",                                        /* 714 */
  "RENDERGLOBAL",                                             /* 715 */
  "RENDERSETTINGS",                                           /* 716 */
  "REVOLVEDSURFACE",                                          /* 717 */
  "ROTATIONPARAMETERENTITY",                                  /* 718 */
  "ROTATEACTIONENTITY",                                       /* 719 */
  "RTEXT",                                                    /* 720 */
  "SCALE",                                                    /* 721 */
  "SCALEACTIONENTITY",                                        /* 722 */
  "SECTIONOBJECT",                                            /* 723 */
  "ACDBSECTIONVIEWSTYLE",                                     /* 724 */
  "SECTION_MANAGER",                                          /* 725 */
  "SECTION_SETTINGS",                                         /* 726 */
  "SKYLIGHT_BACKGROUND",                                      /* 727 */
  "SOLID_BACKGROUND",                                         /* 728 */
  "SORTENTSTABLE",                                            /* 729 */
  "SPATIAL_FILTER",                                           /* 730 */
  "SPATIAL_INDEX",                                            /* 731 */
  "STRETCHACTIONENTITY",                                      /* 732 */
  "SUN",                                                      /* 733 */
  "SUNSTUDY",                                                 /* 734 */
  "SWEPTSURFACE",                                             /* 735 */
  "SYSTEM_VAR_BASE",                                          /* 736 */
  "ACAD_TABLE",                                               /* 737 */
  "TABLECONTENT",                                             /* 738 */
  "TABLEGEOMETRY",                                            /* 739 */
  "TABLESTYLE",                                               /* 740 */
  "ACDB_TEXTOBJECTCONTEXTDATA_CLASS",                         /* 741 */
  "TVDEVICEPROPERTIES",                                       /* 742 */
  "VISIBILITYGRIPENTITY",                                     /* 743 */
  "VISIBILITYPARAMETERENTITY",                                /* 744 */
  "VISUALSTYLE",                                              /* 745 */
  "WIPEOUT",                                                  /* 746 */
  "WIPEOUTVARIABLES",                                         /* 747 */
  "EXACXREFPANELOBJECT",                                      /* 748 */
  "XYPARAMETERENTITY",                                        /* 749 */
  "BREAKDATA",                                                /* 750 */
  "BREAKPOINTREF",                                            /* 751 */
  "FLIPGRIPENTITY",                                           /* 752 */
  "LINEARGRIPENTITY",                                         /* 753 */
  "ROTATIONGRIPENTITY",                                       /* 754 */
  "XYGRIPENTITY",                                             /* 755 */
  "3DLINE",                                                   /* 756 */
  "REPEAT",                                                   /* 757 */
  "ENDREP",                                                   /* 758 */
  "JUMP",                                                     /* 759 */
  "LOAD",                                                     /* 760 */
  "ABSHDRAWINGSETTINGS",                                      /* 761 */
  "ACAECUSTOBJ",                                              /* 762 */
  "ACAEEEMGROBJ",                                             /* 763 */
  "ACAMCOMP",                                                 /* 764 */
  "ACAMCOMPDEF",                                              /* 765 */
  "ACAMCOMPDEFMGR",                                           /* 766 */
  "ACAMCOMPENT",                                              /* 767 */
  "ACAMCOMPENTCLONE",                                         /* 768 */
  "ACAMCONTEXT",                                              /* 769 */
  "ACAMCONTEXTMODELER",                                       /* 770 */
  "ACMBOMSTANDARDANSI",                                       /* 771 */
  "ACMBOMSTANDARDBSI",                                        /* 772 */
  "ACMBOMSTANDARDCSN",                                        /* 773 */
  "ACMBOMSTANDARDDIN",                                        /* 774 */
  "ACMBOMSTANDARDGB",                                         /* 775 */
  "ACMBOMSTANDARDGOST",                                       /* 776 */
  "ACMBOMSTANDARDISO",                                        /* 777 */
  "ACMBOMSTANDARDJIS",                                        /* 778 */
  "ACAMGDIMSTD",                                              /* 779 */
  "ACAMGFILTERDAT",                                           /* 780 */
  "ACAMGFILTEREDHOLECHART",                                   /* 781 */
  "ACAMGHOLECHARTCOMPLETETABLE",                              /* 782 */
  "ACAMGHOLECHARTORIGIN",                                     /* 783 */
  "ACAMGHOLECHARTOVERVIEWTABLE",                              /* 784 */
  "ACAMGHOLECHARTPOINT",                                      /* 785 */
  "ACAMGHOLECHARTSTDANSI",                                    /* 786 */
  "ACAMGHOLECHARTSTDBSI",                                     /* 787 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 788 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 789 */
  "ACAMGHOLECHARTSTDGB",                                      /* 790 */
  "ACAMGHOLECHARTSTDGOST",                                    /* 791 */
  "ACAMGHOLECHARTSTDISO",                                     /* 792 */
  "ACAMGHOLECHARTSTDJIS",                                     /* 793 */
  "ACAMGHOLECHARTSTDCSN",                                     /* 794 */
  "ACAMGHOLECHARTSTDDIN",                                     /* 795 */
  "ACAMGHOLECHARTSTDISO",                                     /* 796 */
  "ACAMGLAYSTD",                                              /* 797 */
  "ACAMGRCOMPDEF",                                            /* 798 */
  "ACAMGRCOMPDEFSET",                                         /* 799 */
  "ACAMGTITLESTD",                                            /* 800 */
  "ACAMMVDBACKUPOBJECT",                                      /* 801 */
  "ACAMPROJECT",                                              /* 802 */
  "ACAMSHAFTCOMPDEF",                                         /* 803 */
  "ACAMSTDPCOMPDEF",                                          /* 804 */
  "ACAMWBLOCKTEMPENTS",                                       /* 805 */
  "ACARRAYJIGENTITY",                                         /* 806 */
  "ACCMCONTEXT",                                              /* 807 */
  "ACDBCIRCARCRES",                                           /* 808 */
  "ACDBCYLINDERRES",                                          /* 809 */
  "ACDBDATTGTRES",                                            /* 810 */
  "ACDBDIMENSIONRES",                                         /* 811 */
  "ACDBELLIPSERES",                                           /* 812 */
  "ACDBENTITYCACHE",                                          /* 813 */
  "ACDBFCFRES",                                               /* 814 */
  "ACDBLINERES",                                              /* 815 */
  "ACDBNURBCURVERES",                                         /* 816 */
  "ACDBOPPOLYLINERES",                                        /* 817 */
  "ACDBPOINTRES",                                             /* 818 */
  "ACDBPOLYLINERES",                                          /* 819 */
  "ACDBRESOBJECT",                                            /* 820 */
  "ACDBSOLCIRCARCRES",                                        /* 821 */
  "ACDBSOLELLIPEDGERES",                                      /* 822 */
  "ACDBSOLLINEDGRES",                                         /* 823 */
  "ACDBSOLPLANERES",                                          /* 824 */
  "ACDBSOLSPLINEEDGERES",                                     /* 825 */
  "ACDBSTDPARTRES_ARC",                                       /* 826 */
  "ACDBSTDPARTRES_LINE",                                      /* 827 */
  "ACDB_HATCHSCALECONTEXTDATA_CLASS",                         /* 828 */
  "ACDB_HATCHVIEWCONTEXTDATA_CLASS",                          /* 829 */
  "ACDB_PROXY_ENTITY_DATA",                                   /* 830 */
  "ACGREFACADMASTER",                                         /* 831 */
  "ACGREFMASTER",                                             /* 832 */
  "ACIMDBLSTATICVAR",                                         /* 833 */
  "ACIMINTSTATICVAR",                                         /* 834 */
  "ACIMINTSYSVAR",                                            /* 835 */
  "ACIMREALSYSVAR",                                           /* 836 */
  "ACIMSTATICVAR",                                            /* 837 */
  "ACIMSTRSTATICVAR",                                         /* 838 */
  "ACIMSTRSYSVAR",                                            /* 839 */
  "ACIMSYSVARMAN",                                            /* 840 */
  "ACMANOOTATIONVIEWSTANDARDANSI",                            /* 841 */
  "ACMANOOTATIONVIEWSTANDARDBSI",                             /* 842 */
  "ACMANOOTATIONVIEWSTANDARDCSN",                             /* 843 */
  "ACMANOOTATIONVIEWSTANDARDDIN",                             /* 844 */
  "ACMANOOTATIONVIEWSTANDARDGB",                              /* 845 */
  "ACMANOOTATIONVIEWSTANDARDISO",                             /* 846 */
  "ACMANOOTATIONVIEWSTANDARDJIS",                             /* 847 */
  "ACMAPLEGENDDBOBJECT",                                      /* 848 */
  "ACMAPLEGENDITEMDBOBJECT",                                  /* 849 */
  "ACMAPMAPVIEWPORTDBOBJECT",                                 /* 850 */
  "ACMAPPRINTLAYOUTELEMENTDBOBJECTCONTAINER",                 /* 851 */
  "ACMBALLOON",                                               /* 852 */
  "ACMBOM",                                                   /* 853 */
  "ACMBOMROW",                                                /* 854 */
  "ACMBOMROWSTRUCT",                                          /* 855 */
  "ACMBOMSTANDARDANSI",                                       /* 856 */
  "ACMBOMSTANDARDCSN",                                        /* 857 */
  "ACMBOMSTANDARDDIN",                                        /* 858 */
  "ACMBOMSTANDARDISO",                                        /* 859 */
  "ACMCENTERLINESTANDARDANSI",                                /* 860 */
  "ACMCENTERLINESTANDARDBSI",                                 /* 861 */
  "ACMCENTERLINESTANDARDCSN",                                 /* 862 */
  "ACMCENTERLINESTANDARDDIN",                                 /* 863 */
  "ACMCENTERLINESTANDARDGB",                                  /* 864 */
  "ACMCENTERLINESTANDARDISO",                                 /* 865 */
  "ACMCENTERLINESTANDARDJIS",                                 /* 866 */
  "ACMDATADICTIONARY",                                        /* 867 */
  "ACMDATAENTRY",                                             /* 868 */
  "ACMDATAENTRYBLOCK",                                        /* 869 */
  "ACMDATAENTRYPART",                                         /* 870 */
  "ACMDATUMID",                                               /* 871 */
  "ACMDATUMSTANDARDANSI",                                     /* 872 */
  "ACMDATUMSTANDARDBSI",                                      /* 873 */
  "ACMDATUMSTANDARDBSI2013",                                  /* 874 */
  "ACMDATUMSTANDARDCSN",                                      /* 875 */
  "ACMDATUMSTANDARDCSN2013",                                  /* 876 */
  "ACMDATUMSTANDARDDIN",                                      /* 877 */
  "ACMDATUMSTANDARDDIN2008",                                  /* 878 */
  "ACMDATUMSTANDARDGB",                                       /* 879 */
  "ACMDATUMSTANDARDGOST",                                     /* 880 */
  "ACMDATUMSTANDARDISO",                                      /* 881 */
  "ACMDATUMSTANDARDISO2012",                                  /* 882 */
  "ACMDATUMSTANDARDJIS",                                      /* 883 */
  "ACMDATUMTARGET",                                           /* 884 */
  "ACMDETAILSTANDARDANSI",                                    /* 885 */
  "ACMDETAILSTANDARDBSI",                                     /* 886 */
  "ACMDETAILSTANDARDCSN",                                     /* 887 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 888 */
  "ACMDETAILSTANDARDDIN",                                     /* 889 */
  "ACMDETAILSTANDARDGB",                                      /* 890 */
  "ACMDETAILSTANDARDGOST",                                    /* 891 */
  "ACMDETAILSTANDARDISO",                                     /* 892 */
  "ACMDETAILSTANDARDJIS",                                     /* 893 */
  "ACMDETAILTANDARDCUSTOM",                                   /* 894 */
  "ACMDIMBREAKPERSREACTOR",                                   /* 895 */
  "ACMEDGRAPH",                                               /* 896 */
  "ACMEDGRNODE",                                              /* 897 */
  "ACMEDRAWINGMAN",                                           /* 898 */
  "ACMEVIEW",                                                 /* 899 */
  "ACME_DATABASE",                                            /* 900 */
  "ACME_DOCUMENT",                                            /* 901 */
  "ACMFCFRAME",                                               /* 902 */
  "ACMFCFSTANDARDANSI",                                       /* 903 */
  "ACMFCFSTANDARDANSI82",                                     /* 904 */
  "ACMFCFSTANDARDBSI",                                        /* 905 */
  "ACMFCFSTANDARDBSI2013",                                    /* 906 */
  "ACMFCFSTANDARDCSN",                                        /* 907 */
  "ACMFCFSTANDARDCSN2013",                                    /* 908 */
  "ACMFCFSTANDARDDIN",                                        /* 909 */
  "ACMFCFSTANDARDDIN2008",                                    /* 910 */
  "ACMFCFSTANDARDGB",                                         /* 911 */
  "ACMFCFSTANDARDGB2008",                                     /* 912 */
  "ACMFCFSTANDARDGOST",                                       /* 913 */
  "ACMFCFSTANDARDISO",                                        /* 914 */
  "ACMFCFSTANDARDISO2004",                                    /* 915 */
  "ACMFCFSTANDARDISO2012",                                    /* 916 */
  "ACMFCFSTANDARDJIS",                                        /* 917 */
  "ACMFCFSTANDARDJIS98",                                      /* 918 */
  "ACMFEATID",                                                /* 919 */
  "ACMIDSTANDARDANSI",                                        /* 920 */
  "ACMIDSTANDARDANSI82",                                      /* 921 */
  "ACMIDSTANDARDBSI",                                         /* 922 */
  "ACMIDSTANDARDBSI2013",                                     /* 923 */
  "ACMIDSTANDARDCSN",                                         /* 924 */
  "ACMIDSTANDARDCSN2013",                                     /* 925 */
  "ACMIDSTANDARDDIN",                                         /* 926 */
  "ACMIDSTANDARDDIN2008",                                     /* 927 */
  "ACMIDSTANDARDDIN2012",                                     /* 928 */
  "ACMIDSTANDARDGB",                                          /* 929 */
  "ACMIDSTANDARDGB2008",                                      /* 930 */
  "ACMIDSTANDARDGOST",                                        /* 931 */
  "ACMIDSTANDARDISO",                                         /* 932 */
  "ACMIDSTANDARDISO2004",                                     /* 933 */
  "ACMIDSTANDARDISO2012",                                     /* 934 */
  "ACMIDSTANDARDJIS",                                         /* 935 */
  "ACMIDSTANDARDJIS",                                         /* 936 */
  "ACMJOINT",                                                 /* 937 */
  "ACMJOINTSTANDARDGOST",                                     /* 938 */
  "ACMMARKSTAMPSTANDARDGOST",                                 /* 939 */
  "ACMNOTESTANDARDANSI",                                      /* 940 */
  "ACMNOTESTANDARDBSI",                                       /* 941 */
  "ACMNOTESTANDARDCSN",                                       /* 942 */
  "ACMNOTESTANDARDDIN",                                       /* 943 */
  "ACMNOTESTANDARDGB",                                        /* 944 */
  "ACMNOTESTANDARDGOST",                                      /* 945 */
  "ACMNOTESTANDARDISO",                                       /* 946 */
  "ACMNOTESTANDARDJIS",                                       /* 947 */
  "ACMPARAMPROPMGR",                                          /* 948 */
  "ACMPARTLIST",                                              /* 949 */
  "ACMPARTREF",                                               /* 950 */
  "ACMPICKOBJ",                                               /* 951 */
  "ACMPPTEMPLATEMGR",                                         /* 952 */
  "ACMPPVIEWDATAFILER",                                       /* 953 */
  "ACMSECTIONSTANDARDANSI",                                   /* 954 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 955 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 956 */
  "ACMSECTIONSTANDARDDIN",                                    /* 957 */
  "ACMSECTIONSTANDARDISO",                                    /* 958 */
  "ACMSECTIONSTANDARDISO2001",                                /* 959 */
  "ACMSECTIONSTANDARDANSI",                                   /* 960 */
  "ACMSECTIONSTANDARDBSI",                                    /* 961 */
  "ACMSECTIONSTANDARDBSI2001",                                /* 962 */
  "ACMSECTIONSTANDARDCSN",                                    /* 963 */
  "ACMSECTIONSTANDARDCSN2002",                                /* 964 */
  "ACMSECTIONSTANDARDCUSTOM",                                 /* 965 */
  "ACMSECTIONSTANDARDDIN",                                    /* 966 */
  "ACMSECTIONSTANDARDGB",                                     /* 967 */
  "ACMSECTIONSTANDARDGB1998",                                 /* 968 */
  "ACMSECTIONSTANDARDGOST",                                   /* 969 */
  "ACMSECTIONSTANDARDISO",                                    /* 970 */
  "ACMSECTIONSTANDARDISO2001",                                /* 971 */
  "ACMSECTIONSTANDARDJIS",                                    /* 972 */
  "ACMSTANDARDANSI",                                          /* 973 */
  "ACMSTANDARDBSI",                                           /* 974 */
  "ACMSTANDARDCSN",                                           /* 975 */
  "ACMSTANDARDDIN",                                           /* 976 */
  "ACMSTANDARDGB",                                            /* 977 */
  "ACMSTANDARDGOST",                                          /* 978 */
  "ACMSTANDARDISO",                                           /* 979 */
  "ACMSTANDARDJIS",                                           /* 980 */
  "ACMSURFSTANDARDANSI",                                      /* 981 */
  "ACMSURFSTANDARDCSN",                                       /* 982 */
  "ACMSURFSTANDARDDIN",                                       /* 983 */
  "ACMSURFSTANDARDGB2006",                                    /* 984 */
  "ACMSURFSTANDARDISO",                                       /* 985 */
  "ACMSURFSTANDARDISO2002",                                   /* 986 */
  "ACMSURFSYM",                                               /* 987 */
  "ACMSURFSTANDARDANSI",                                      /* 988 */
  "ACMSURFSTANDARDBSI",                                       /* 989 */
  "ACMSURFSTANDARDBSI2002",                                   /* 990 */
  "ACMSURFSTANDARDCSN",                                       /* 991 */
  "ACMSURFSTANDARDDIN",                                       /* 992 */
  "ACMSURFSTANDARDDIN2002",                                   /* 993 */
  "ACMSURFSTANDARDGB",                                        /* 994 */
  "ACMSURFSTANDARDGOST",                                      /* 995 */
  "ACMSURFSTANDARDGOST2002",                                  /* 996 */
  "ACMSURFSTANDARDISO",                                       /* 997 */
  "ACMSURFSTANDARDISO2002",                                   /* 998 */
  "ACMSURFSTANDARDJIS",                                       /* 999 */
  "ACMSURFSTANDARDJIS2003",                                   /* 1000 */
  "ACMTAPERSTANDARDANSI",                                     /* 1001 */
  "ACMTAPERSTANDARDBSI",                                      /* 1002 */
  "ACMTAPERSTANDARDCSN",                                      /* 1003 */
  "ACMTAPERSTANDARDDIN",                                      /* 1004 */
  "ACMTAPERSTANDARDGB",                                       /* 1005 */
  "ACMTAPERSTANDARDGOST",                                     /* 1006 */
  "ACMTAPERSTANDARDISO",                                      /* 1007 */
  "ACMTAPERSTANDARDJIS",                                      /* 1008 */
  "ACMTAPERSYM",                                              /* 1009 */
  "ACMTHREADLINESTANDARDANSI",                                /* 1010 */
  "ACMTHREADLINESTANDARDBSI",                                 /* 1011 */
  "ACMTHREADLINESTANDARDCSN",                                 /* 1012 */
  "ACMTHREADLINESTANDARDDIN",                                 /* 1013 */
  "ACMTHREADLINESTANDARDGB",                                  /* 1014 */
  "ACMTHREADLINESTANDARDISO",                                 /* 1015 */
  "ACMTHREADLINESTANDARDJIS",                                 /* 1016 */
  "ACMWELDSTANDARDANSI",                                      /* 1017 */
  "ACMWELDSTANDARDBSI",                                       /* 1018 */
  "ACMWELDSTANDARDCSN",                                       /* 1019 */
  "ACMWELDSTANDARDDIN",                                       /* 1020 */
  "ACMWELDSTANDARDGB",                                        /* 1021 */
  "ACMWELDSTANDARDGOST",                                      /* 1022 */
  "ACMWELDSTANDARDISO",                                       /* 1023 */
  "ACMWELDSTANDARDJIS",                                       /* 1024 */
  "ACMWELDSTANDARDANSI",                                      /* 1025 */
  "ACMWELDSTANDARDCSN",                                       /* 1026 */
  "ACMWELDSTANDARDDIN",                                       /* 1027 */
  "ACMWELDSTANDARDDIN2014",                                   /* 1028 */
  "ACMWELDSTANDARDISO",                                       /* 1029 */
  "ACMWELDSTANDARDISO2013",                                   /* 1030 */
  "ACMWELDSTANDARDISO2019",                                   /* 1031 */
  "ACMWELDSTANDARDJIS2016",                                   /* 1032 */
  "ACMWELDSYM",                                               /* 1033 */
  "ACRFATTGENMGR",                                            /* 1034 */
  "ACRFINSADJ",                                               /* 1035 */
  "ACRFINSADJUSTERMGR",                                       /* 1036 */
  "ACRFMCADAPIATTHOLDER",                                     /* 1037 */
  "ACRFOBJATTMGR",                                            /* 1038 */
  "ACSH_SUBENT_MATERIAL_CLASS",                               /* 1039 */
  "AC_AM_2D_XREF_MGR",                                        /* 1040 */
  "AC_AM_BASIC_VIEW",                                         /* 1041 */
  "AC_AM_BASIC_VIEW_DEF",                                     /* 1042 */
  "AC_AM_COMPLEX_HIDE_SITUATION",                             /* 1043 */
  "AC_AM_COMP_VIEW_DEF",                                      /* 1044 */
  "AC_AM_COMP_VIEW_INST",                                     /* 1045 */
  "AC_AM_DETAIL_VIEW",                                        /* 1046 */
  "AC_AM_DETAIL_VIEW_DEF",                                    /* 1047 */
  "AC_AM_DIRTY_NODES",                                        /* 1048 */
  "AC_AM_HIDE_SITUATION",                                     /* 1049 */
  "AC_AM_MAPPER_CACHE",                                       /* 1050 */
  "AC_AM_MASTER_VIEW_DEF",                                    /* 1051 */
  "AC_AM_MVD_DEP_MGR",                                        /* 1052 */
  "AC_AM_OVERRIDE_FILTER",                                    /* 1053 */
  "AC_AM_PROPS_OVERRIDE",                                     /* 1054 */
  "AC_AM_SHAFT_HIDE_SITUATION",                               /* 1055 */
  "AC_AM_STDP_VIEW_DEF",                                      /* 1056 */
  "AC_AM_TRANSFORM_GHOST",                                    /* 1057 */
  "ADAPPL",                                                   /* 1058 */
  "AECC_ALIGNMENT",                                           /* 1059 */
  "AECC_ALIGNMENT_CANT_LABEL_GROUP",                          /* 1060 */
  "AECC_ALIGNMENT_CURVE_LABEL",                               /* 1061 */
  "AECC_ALIGNMENT_DESIGNSPEED_LABELING",                      /* 1062 */
  "AECC_ALIGNMENT_DESIGN_CHECK_SET",                          /* 1063 */
  "AECC_ALIGNMENT_GEOMPOINT_LABELING",                        /* 1064 */
  "AECC_ALIGNMENT_INDEXED_PI_LABEL",                          /* 1065 */
  "AECC_ALIGNMENT_LABELING",                                  /* 1066 */
  "AECC_ALIGNMENT_LABEL_SET",                                 /* 1067 */
  "AECC_ALIGNMENT_LABEL_SET_EXT",                             /* 1068 */
  "AECC_ALIGNMENT_MINOR_STATION_LABELING",                    /* 1069 */
  "AECC_ALIGNMENT_PARCEL_NODE",                               /* 1070 */
  "AECC_ALIGNMENT_PI_LABEL",                                  /* 1071 */
  "AECC_ALIGNMENT_PI_LABELING",                               /* 1072 */
  "AECC_ALIGNMENT_SPIRAL_LABEL",                              /* 1073 */
  "AECC_ALIGNMENT_STAEQU_LABELING",                           /* 1074 */
  "AECC_ALIGNMENT_STATION_LABELING",                          /* 1075 */
  "AECC_ALIGNMENT_STYLE",                                     /* 1076 */
  "AECC_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",                /* 1077 */
  "AECC_ALIGNMENT_TABLE",                                     /* 1078 */
  "AECC_ALIGNMENT_TANGENT_LABEL",                             /* 1079 */
  "AECC_ALIGNMENT_VAGEOMPOINT_LABELING",                      /* 1080 */
  "AECC_ANNOTATION",                                          /* 1081 */
  "AECC_APPURTENANCE",                                        /* 1082 */
  "AECC_APPURTENANCE_LABEL",                                  /* 1083 */
  "AECC_APPURTENANCE_PROFILE_LABEL",                          /* 1084 */
  "AECC_APPURTENANCE_STYLE",                                  /* 1085 */
  "AECC_ASSEMBLY",                                            /* 1086 */
  "AECC_ASSEMBLY_STYLE",                                      /* 1087 */
  "AECC_AUTO_CORRIDOR_FEATURE_LINE",                          /* 1088 */
  "AECC_AUTO_FEATURE_LABELING",                               /* 1089 */
  "AECC_AUTO_FEATURE_LINE",                                   /* 1090 */
  "AECC_BAND_STYLE",                                          /* 1091 */
  "AECC_BAND_STYLE_SET",                                      /* 1092 */
  "AECC_BUILDING_SITE_STYLE",                                 /* 1093 */
  "AECC_CANT_BAND_LABELGROUP",                                /* 1094 */
  "AECC_CANT_DIAGRAM_VIEW",                                   /* 1095 */
  "AECC_CANT_DIAGRAM_VIEW_STYLE",                             /* 1096 */
  "AECC_CATCHMENT_STYLE",                                     /* 1097 */
  "AECC_CIVILBASESTATE",                                      /* 1098 */
  "AECC_CIVIL_VIEWPORT_CONFIG",                               /* 1099 */
  "AECC_CLASS_FOLDER_NODE",                                   /* 1100 */
  "AECC_CLASS_NODE",                                          /* 1101 */
  "AECC_COGO_BAND_LABELGROUP",                                /* 1102 */
  "AECC_COGO_POINT",                                          /* 1103 */
  "AECC_CONTOUR",                                             /* 1104 */
  "AECC_CONTOURVIEW",                                         /* 1105 */
  "AECC_CONTOUR_STYLE",                                       /* 1106 */
  "AECC_CORRIDOR",                                            /* 1107 */
  "AECC_CORRIDOR_STYLE",                                      /* 1108 */
  "AECC_CROSSING_PRESSURE_PIPE_PROFILE_LABEL",                /* 1109 */
  "AECC_CROSSING__PIPE_PROFILE_LABEL",                        /* 1110 */
  "AECC_CSV_VIEWPORT_CONFIG",                                 /* 1111 */
  "AECC_CURVE_TABLE",                                         /* 1112 */
  "AECC_DBMARKER_STYLE_BLOCK_MAP",                            /* 1113 */
  "AECC_DB_CFDBDATA",                                         /* 1114 */
  "AECC_DB_CFDB_BOUNDED_VOL_SURFACE",                         /* 1115 */
  "AECC_DB_CFDB_VOLUME_SET",                                  /* 1116 */
  "AECC_DB_CFDB_VOLUME_SURFACE",                              /* 1117 */
  "AECC_DB_FIXED_ARC_HLPT",                                   /* 1118 */
  "AECC_DB_FIXED_PARABOLA_HLPT",                              /* 1119 */
  "AECC_DB_FIXED_PARABOLA_HLPTPATSPEAK",                      /* 1120 */
  "AECC_DB_FLOAT_TANGENT_GRADELEN",                           /* 1121 */
  "AECC_DICT_RECORD",                                         /* 1122 */
  "AECC_DISP_REP",                                            /* 1123 */
  "AECC_DISP_REP_ALIGNMENT",                                  /* 1124 */
  "AECC_DISP_REP_ALIGNMENT_CANT_LABEL_GROUP",                 /* 1125 */
  "AECC_DISP_REP_ALIGNMENT_CSV",                              /* 1126 */
  "AECC_DISP_REP_ALIGNMENT_CURVE_LABEL",                      /* 1127 */
  "AECC_DISP_REP_ALIGNMENT_DESIGNSPEED_LABEL_GROUP",          /* 1128 */
  "AECC_DISP_REP_ALIGNMENT_GEOMPT_LABEL_GROUP",               /* 1129 */
  "AECC_DISP_REP_ALIGNMENT_INDEXED_PI_LABEL",                 /* 1130 */
  "AECC_DISP_REP_ALIGNMENT_MINOR_STATION_LABEL_GROUP",        /* 1131 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABEL",                         /* 1132 */
  "AECC_DISP_REP_ALIGNMENT_PI_LABELING",                      /* 1133 */
  "AECC_DISP_REP_ALIGNMENT_SPIRAL_LABEL",                     /* 1134 */
  "AECC_DISP_REP_ALIGNMENT_STAEQU_LABEL_GROUP",               /* 1135 */
  "AECC_DISP_REP_ALIGNMENT_STATION_LABEL_GROUP",              /* 1136 */
  "AECC_DISP_REP_ALIGNMENT_STATION_OFFSET_LABEL",             /* 1137 */
  "AECC_DISP_REP_ALIGNMENT_SUPERELEVATION_LABEL_GROUP",       /* 1138 */
  "AECC_DISP_REP_ALIGNMENT_TABLE",                            /* 1139 */
  "AECC_DISP_REP_ALIGNMENT_TANGENT_LABEL",                    /* 1140 */
  "AECC_DISP_REP_ALIGNMENT_VERTICAL_GEOMPT_LABELING",         /* 1141 */
  "AECC_DISP_REP_APPURTENANCE",                               /* 1142 */
  "AECC_DISP_REP_APPURTENANCE_CSV",                           /* 1143 */
  "AECC_DISP_REP_APPURTENANCE_LABELING",                      /* 1144 */
  "AECC_DISP_REP_APPURTENANCE_PROFILE_LABELING",              /* 1145 */
  "AECC_DISP_REP_ASSEMBLY",                                   /* 1146 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE",                 /* 1147 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_PROFILE",         /* 1148 */
  "AECC_DISP_REP_AUTO_CORRIDOR_FEATURE_LINE_SECTION",         /* 1149 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE",                          /* 1150 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_CSV",                      /* 1151 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_PROFILE",                  /* 1152 */
  "AECC_DISP_REP_AUTO_FEATURE_LINE_SECTION",                  /* 1153 */
  "AECC_DISP_REP_BUILDINGSITE",                               /* 1154 */
  "AECC_DISP_REP_BUILDINGUTIL_CONNECTOR",                     /* 1155 */
  "AECC_DISP_REP_CANT_DIAGRAM_VIEW",                          /* 1156 */
  "AECC_DISP_REP_CATCHMENT_AREA",                             /* 1157 */
  "AECC_DISP_REP_CATCHMENT_AREA_LABEL",                       /* 1158 */
  "AECC_DISP_REP_CORRIDOR",                                   /* 1159 */
  "AECC_DISP_REP_CROSSING_PIPE_PROFILE_LABELING",             /* 1160 */
  "AECC_DISP_REP_CROSSING_PRESSURE_PIPE_PROFILE_LABELING",    /* 1161 */
  "AECC_DISP_REP_CSVSTATIONSLIDER",                           /* 1162 */
  "AECC_DISP_REP_CURVE_TABLE",                                /* 1163 */
  "AECC_DISP_REP_FACE",                                       /* 1164 */
  "AECC_DISP_REP_FEATURE",                                    /* 1165 */
  "AECC_DISP_REP_FEATURE_LABEL",                              /* 1166 */
  "AECC_DISP_REP_FEATURE_LINE",                               /* 1167 */
  "AECC_DISP_REP_FEATURE_LINE_CSV",                           /* 1168 */
  "AECC_DISP_REP_FEATURE_LINE_PROFILE",                       /* 1169 */
  "AECC_DISP_REP_FEATURE_LINE_SECTION",                       /* 1170 */
  "AECC_DISP_REP_FITTING",                                    /* 1171 */
  "AECC_DISP_REP_FITTING_CSV",                                /* 1172 */
  "AECC_DISP_REP_FITTING_LABELING",                           /* 1173 */
  "AECC_DISP_REP_FITTING_PROFILE_LABELING",                   /* 1174 */
  "AECC_DISP_REP_FLOW_SEGMENT_LABEL",                         /* 1175 */
  "AECC_DISP_REP_GENERAL_SEGMENT_LABEL",                      /* 1176 */
  "AECC_DISP_REP_GRADING",                                    /* 1177 */
  "AECC_DISP_REP_GRAPH",                                      /* 1178 */
  "AECC_DISP_REP_GRAPHPROFILE_NETWORKPART",                   /* 1179 */
  "AECC_DISP_REP_GRAPHPROFILE_PRESSUREPART",                  /* 1180 */
  "AECC_DISP_REP_GRID_SURFACE",                               /* 1181 */
  "AECC_DISP_REP_GRID_SURFACE_CSV",                           /* 1182 */
  "AECC_DISP_REP_HORGEOMETRY_BAND_LABEL_GROUP",               /* 1183 */
  "AECC_DISP_REP_HYDRO_REGION",                               /* 1184 */
  "AECC_DISP_REP_INTERFERENCE_CHECK",                         /* 1185 */
  "AECC_DISP_REP_INTERFERENCE_PART",                          /* 1186 */
  "AECC_DISP_REP_INTERFERENCE_PART_SECTION",                  /* 1187 */
  "AECC_DISP_REP_INTERSECTION",                               /* 1188 */
  "AECC_DISP_REP_INTERSECTION_LOCATION_LABELING",             /* 1189 */
  "AECC_DISP_REP_LABELING",                                   /* 1190 */
  "AECC_DISP_REP_LEGEND_TABLE",                               /* 1191 */
  "AECC_DISP_REP_LINE_BETWEEN_POINTS_LABEL",                  /* 1192 */
  "AECC_DISP_REP_LINE_TABLE",                                 /* 1193 */
  "AECC_DISP_REP_LOTLINE_CSV",                                /* 1194 */
  "AECC_DISP_REP_MASSHAULLINE",                               /* 1195 */
  "AECC_DISP_REP_MASS_HAUL_VIEW",                             /* 1196 */
  "AECC_DISP_REP_MATCHLINE_LABELING",                         /* 1197 */
  "AECC_DISP_REP_MATCH_LINE",                                 /* 1198 */
  "AECC_DISP_REP_MATERIAL_SECTION",                           /* 1199 */
  "AECC_DISP_REP_NETWORK",                                    /* 1200 */
  "AECC_DISP_REP_NOTE_LABEL",                                 /* 1201 */
  "AECC_DISP_REP_OFFSET_ELEV_LABEL",                          /* 1202 */
  "AECC_DISP_REP_PARCEL_BOUNDARY",                            /* 1203 */
  "AECC_DISP_REP_PARCEL_FACE_LABEL",                          /* 1204 */
  "AECC_DISP_REP_PARCEL_SEGMENT",                             /* 1205 */
  "AECC_DISP_REP_PARCEL_SEGMENT_LABEL",                       /* 1206 */
  "AECC_DISP_REP_PARCEL_SEGMENT_TABLE",                       /* 1207 */
  "AECC_DISP_REP_PARCEL_TABLE",                               /* 1208 */
  "AECC_DISP_REP_PIPE",                                       /* 1209 */
  "AECC_DISP_REP_PIPENETWORK_BAND_LABEL_GROUP",               /* 1210 */
  "AECC_DISP_REP_PIPE_CSV",                                   /* 1211 */
  "AECC_DISP_REP_PIPE_LABELING",                              /* 1212 */
  "AECC_DISP_REP_PIPE_PROFILE_LABELING",                      /* 1213 */
  "AECC_DISP_REP_PIPE_SECTION_LABELING",                      /* 1214 */
  "AECC_DISP_REP_PIPE_TABLE",                                 /* 1215 */
  "AECC_DISP_REP_POINT_ENT",                                  /* 1216 */
  "AECC_DISP_REP_POINT_GROUP",                                /* 1217 */
  "AECC_DISP_REP_POINT_TABLE",                                /* 1218 */
  "AECC_DISP_REP_PRESSUREPIPENETWORK",                        /* 1219 */
  "AECC_DISP_REP_PRESSURE_PART_CSV",                          /* 1220 */
  "AECC_DISP_REP_PRESSURE_PART_TABLE",                        /* 1221 */
  "AECC_DISP_REP_PRESSURE_PIPE",                              /* 1222 */
  "AECC_DISP_REP_PRESSURE_PIPE_CSV",                          /* 1223 */
  "AECC_DISP_REP_PRESSURE_PIPE_LABELING",                     /* 1224 */
  "AECC_DISP_REP_PRESSURE_PIPE_PROFILE_LABELING",             /* 1225 */
  "AECC_DISP_REP_PRESSURE_PIPE_SECTION_LABELING",             /* 1226 */
  "AECC_DISP_REP_PROFILE",                                    /* 1227 */
  "AECC_DISP_REP_PROFILEDATA_BAND_LABEL_GROUP",               /* 1228 */
  "AECC_DISP_REP_PROFILE_CROSSING",                           /* 1229 */
  "AECC_DISP_REP_PROFILE_CROSSING_LABEL",                     /* 1230 */
  "AECC_DISP_REP_PROFILE_PROJECTION",                         /* 1231 */
  "AECC_DISP_REP_PROFILE_PROJECTION_LABEL",                   /* 1232 */
  "AECC_DISP_REP_PROFILE_VIEW",                               /* 1233 */
  "AECC_DISP_REP_PROFILE_VIEW_DEPTH_LABEL",                   /* 1234 */
  "AECC_DISP_REP_QUANTITY_TAKEOFF_AGGREGATE_EARTHWORK_TABLE", /* 1235 */
  "AECC_DISP_REP_REHAB_WARNING_MARKER",                       /* 1236 */
  "AECC_DISP_REP_RIGHT_OF_WAY",                               /* 1237 */
  "AECC_DISP_REP_SAMPLELINE_LABELING",                        /* 1238 */
  "AECC_DISP_REP_SAMPLE_LINE",                                /* 1239 */
  "AECC_DISP_REP_SAMPLE_LINE_GROUP",                          /* 1240 */
  "AECC_DISP_REP_SECTION",                                    /* 1241 */
  "AECC_DISP_REP_SECTIONALDATA_BAND_LABEL_GROUP",             /* 1242 */
  "AECC_DISP_REP_SECTIONDATA_BAND_LABEL_GROUP",               /* 1243 */
  "AECC_DISP_REP_SECTIONSEGMENT_BAND_LABEL_GROUP",            /* 1244 */
  "AECC_DISP_REP_SECTION_CORRIDOR",                           /* 1245 */
  "AECC_DISP_REP_SECTION_CORRIDOR_POINT_LABEL_GROUP",         /* 1246 */
  "AECC_DISP_REP_SECTION_CROSSING_LABEL",                     /* 1247 */
  "AECC_DISP_REP_SECTION_GRADEBREAK_LABEL_GROUP",             /* 1248 */
  "AECC_DISP_REP_SECTION_MINOR_OFFSET_LABEL_GROUP",           /* 1249 */
  "AECC_DISP_REP_SECTION_OFFSET_LABEL_GROUP",                 /* 1250 */
  "AECC_DISP_REP_SECTION_PIPENETWORK",                        /* 1251 */
  "AECC_DISP_REP_SECTION_PRESSUREPIPENETWORK",                /* 1252 */
  "AECC_DISP_REP_SECTION_PROJECTION",                         /* 1253 */
  "AECC_DISP_REP_SECTION_PROJECTION_LABEL",                   /* 1254 */
  "AECC_DISP_REP_SECTION_SEGMENT_LABEL_GROUP",                /* 1255 */
  "AECC_DISP_REP_SECTION_VIEW",                               /* 1256 */
  "AECC_DISP_REP_SECTION_VIEW_DEPTH_LABEL",                   /* 1257 */
  "AECC_DISP_REP_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",        /* 1258 */
  "AECC_DISP_REP_SHEET",                                      /* 1259 */
  "AECC_DISP_REP_SPANNING_PIPE_LABELING",                     /* 1260 */
  "AECC_DISP_REP_SPANNING_PIPE_PROFILE_LABELING",             /* 1261 */
  "AECC_DISP_REP_STATION_ELEV_LABEL",                         /* 1262 */
  "AECC_DISP_REP_STRUCTURE",                                  /* 1263 */
  "AECC_DISP_REP_STRUCTURE_CSV",                              /* 1264 */
  "AECC_DISP_REP_STRUCTURE_LABELING",                         /* 1265 */
  "AECC_DISP_REP_STRUCTURE_PROFILE_LABELING",                 /* 1266 */
  "AECC_DISP_REP_STRUCTURE_SECTION_LABELING",                 /* 1267 */
  "AECC_DISP_REP_SUBASSEMBLY",                                /* 1268 */
  "AECC_DISP_REP_SUPERELEVATION_BAND_LABEL_GROUP",            /* 1269 */
  "AECC_DISP_REP_SUPERELEVATION_DIAGRAM_VIEW",                /* 1270 */
  "AECC_DISP_REP_SURFACE",                                    /* 1271 */
  "AECC_DISP_REP_SURFACE_CONTOUR_LABEL_GROUP",                /* 1272 */
  "AECC_DISP_REP_SURFACE_ELEVATION_LABEL",                    /* 1273 */
  "AECC_DISP_REP_SURFACE_SLOPE_LABEL",                        /* 1274 */
  "AECC_DISP_REP_SURVEY_FIGURE_LABEL_GROUP",                  /* 1275 */
  "AECC_DISP_REP_SVFIGURE",                                   /* 1276 */
  "AECC_DISP_REP_SVFIGURE_CSV",                               /* 1277 */
  "AECC_DISP_REP_SVFIGURE_PROFILE",                           /* 1278 */
  "AECC_DISP_REP_SVFIGURE_SECTION",                           /* 1279 */
  "AECC_DISP_REP_SVFIGURE_SEGMENT_LABEL",                     /* 1280 */
  "AECC_DISP_REP_SVNETWORK",                                  /* 1281 */
  "AECC_DISP_REP_TANGENT_INTERSECTION_TABLE",                 /* 1282 */
  "AECC_DISP_REP_TIN_SURFACE",                                /* 1283 */
  "AECC_DISP_REP_TIN_SURFACE_CSV",                            /* 1284 */
  "AECC_DISP_REP_VALIGNMENT_CRESTCURVE_LABEL_GROUP",          /* 1285 */
  "AECC_DISP_REP_VALIGNMENT_CSV",                             /* 1286 */
  "AECC_DISP_REP_VALIGNMENT_HAGEOMPT_LABEL_GROUP",            /* 1287 */
  "AECC_DISP_REP_VALIGNMENT_LINE_LABEL_GROUP",                /* 1288 */
  "AECC_DISP_REP_VALIGNMENT_MINOR_STATION_LABEL_GROUP",       /* 1289 */
  "AECC_DISP_REP_VALIGNMENT_PVI_LABEL_GROUP",                 /* 1290 */
  "AECC_DISP_REP_VALIGNMENT_SAGCURVE_LABEL_GROUP",            /* 1291 */
  "AECC_DISP_REP_VALIGNMENT_STATION_LABEL_GROUP",             /* 1292 */
  "AECC_DISP_REP_VERTICALGEOMETRY_BAND_LABEL_GROUP",          /* 1293 */
  "AECC_DISP_REP_VIEWFRAME_LABELING",                         /* 1294 */
  "AECC_DISP_REP_VIEW_FRAME",                                 /* 1295 */
  "AECC_DISTANCE_BAND_LABELGROUP",                            /* 1296 */
  "AECC_ENTITY",                                              /* 1297 */
  "AECC_ENTITYCIRCLEINFOS",                                   /* 1298 */
  "AECC_ENTITYEXTENDPARAM",                                   /* 1299 */
  "AECC_EXTERNAL_REFERENCE",                                  /* 1300 */
  "AECC_EXTERNAL_REFERENCE_NODE",                             /* 1301 */
  "AECC_EXTRAPOLATE_SURFACE_OP_OBJECT",                       /* 1302 */
  "AECC_FCCL_INFOS",                                          /* 1303 */
  "AECC_FEATURE",                                             /* 1304 */
  "AECC_FEATURELINE_STYLE",                                   /* 1305 */
  "AECC_FEATURE_LABEL",                                       /* 1306 */
  "AECC_FEATURE_LINE",                                        /* 1307 */
  "AECC_FEATURE_STYLE",                                       /* 1308 */
  "AECC_FITTING",                                             /* 1309 */
  "AECC_FITTING_LABEL",                                       /* 1310 */
  "AECC_FITTING_PROFILE_LABEL",                               /* 1311 */
  "AECC_FITTING_STYLE",                                       /* 1312 */
  "AECC_FORMAT_MANAGER_OBJECT",                               /* 1313 */
  "AECC_GENERAL_NOTE_LABEL",                                  /* 1314 */
  "AECC_GENERAL_SEGMENT_LABEL",                               /* 1315 */
  "AECC_GEO",                                                 /* 1316 */
  "AECC_GEO_AEC",                                             /* 1317 */
  "AECC_GRADEVIEW",                                           /* 1318 */
  "AECC_GRADING",                                             /* 1319 */
  "AECC_GRADING_CRITERIA",                                    /* 1320 */
  "AECC_GRADING_CRITERIA_SET",                                /* 1321 */
  "AECC_GRADING_GROUP",                                       /* 1322 */
  "AECC_GRADING_STYLE",                                       /* 1323 */
  "AECC_GRAPH",                                               /* 1324 */
  "AECC_GRAPH_PROFILE_NETWORK_PART",                          /* 1325 */
  "AECC_GRAPH_PROFILE_PRESSURE_PART",                         /* 1326 */
  "AECC_GRAPH_SECTION_VIEW",                                  /* 1327 */
  "AECC_GRAPH_STYLE",                                         /* 1328 */
  "AECC_GRID_SURFACE",                                        /* 1329 */
  "AECC_HORIZONTALGEOMETRYBAND_LABELGROUP",                   /* 1330 */
  "AECC_IMPORT_STORM_SEWER_DEFAULTS",                         /* 1331 */
  "AECC_INTERFERENCE",                                        /* 1332 */
  "AECC_INTERFERENCE_CHECK",                                  /* 1333 */
  "AECC_INTERFERENCE_STYLE",                                  /* 1334 */
  "AECC_INTERSECTION",                                        /* 1335 */
  "AECC_INTERSECTION_BASE",                                   /* 1336 */
  "AECC_INTERSECTION_LOCATION_LABEL",                         /* 1337 */
  "AECC_INTERSECTION_STYLE",                                  /* 1338 */
  "AECC_LABEL",                                               /* 1339 */
  "AECC_LABELING",                                            /* 1340 */
  "AECC_LABEL_BLOCK_STYLE",                                   /* 1341 */
  "AECC_LABEL_COLLECTOR_STYLE",                               /* 1342 */
  "AECC_LABEL_NODE",                                          /* 1343 */
  "AECC_LABEL_RADIAL_LINE_STYLE",                             /* 1344 */
  "AECC_LABEL_STYLE",                                         /* 1345 */
  "AECC_LABEL_TEXT_ITERATOR_CURVE_OR_SPIRAL_STYLE",           /* 1346 */
  "AECC_LABEL_TEXT_ITERATOR_STYLE",                           /* 1347 */
  "AECC_LABEL_TEXT_PROPFIELDOBJECT_STYLE",                    /* 1348 */
  "AECC_LABEL_TEXT_STYLE",                                    /* 1349 */
  "AECC_LABEL_TICK_STYLE",                                    /* 1350 */
  "AECC_LABEL_VECTOR_ARROW_STYLE",                            /* 1351 */
  "AECC_LEGEND_TABLE",                                        /* 1352 */
  "AECC_LEGEND_TABLE_STYLE",                                  /* 1353 */
  "AECC_LINE_TABLE",                                          /* 1354 */
  "AECC_LOCAL_COORDINATE_SYSTEM",                             /* 1355 */
  "AECC_MAPCHECK",                                            /* 1356 */
  "AECC_MARKER_STYLE",                                        /* 1357 */
  "AECC_MASSHAULLINE",                                        /* 1358 */
  "AECC_MASS_HAUL_LINE_STYLE",                                /* 1359 */
  "AECC_MASS_HAUL_VIEW",                                      /* 1360 */
  "AECC_MASS_HAUL_VIEW_STYLE",                                /* 1361 */
  "AECC_MATCHLINE",                                           /* 1362 */
  "AECC_MATCHLINE_LABEL_GROUP",                               /* 1363 */
  "AECC_MATCHLINE_STYLE",                                     /* 1364 */
  "AECC_MATERIAL_STYLE",                                      /* 1365 */
  "AECC_NAME_TEMPLATES_NODE",                                 /* 1366 */
  "AECC_NAME_TEMPLATES_ROOT",                                 /* 1367 */
  "AECC_NETWORK",                                             /* 1368 */
  "AECC_NETWORK_BASE",                                        /* 1369 */
  "AECC_NETWORK_PART",                                        /* 1370 */
  "AECC_NETWORK_PART_CATALOG_DEF_NODE",                       /* 1371 */
  "AECC_NETWORK_PART_CONNECTOR",                              /* 1372 */
  "AECC_NETWORK_PART_DEF",                                    /* 1373 */
  "AECC_NETWORK_PART_FAMILY_ITEM",                            /* 1374 */
  "AECC_NETWORK_PART_LIST",                                   /* 1375 */
  "AECC_NETWORK_PART_RULES",                                  /* 1376 */
  "AECC_NETWORK_PIPE_RUNS",                                   /* 1377 */
  "AECC_NETWORK_RULE",                                        /* 1378 */
  "AECC_NOTIFICATIONINFOS",                                   /* 1379 */
  "AECC_OBJECT",                                              /* 1380 */
  "AECC_OFFSET_ELEVATION_LABEL",                              /* 1381 */
  "AECC_PARCEL",                                              /* 1382 */
  "AECC_PARCEL_FACE_LABEL",                                   /* 1383 */
  "AECC_PARCEL_NODE",                                         /* 1384 */
  "AECC_PARCEL_SEGMENT",                                      /* 1385 */
  "AECC_PARCEL_SEGMENT_LABEL",                                /* 1386 */
  "AECC_PARCEL_SEGMENT_TABLE",                                /* 1387 */
  "AECC_PARCEL_STYLE",                                        /* 1388 */
  "AECC_PARCEL_TABLE",                                        /* 1389 */
  "AECC_PART_PROFILE_LABEL",                                  /* 1390 */
  "AECC_PART_PROPERTY_MAPPINGS",                              /* 1391 */
  "AECC_PART_SECTION_LABEL",                                  /* 1392 */
  "AECC_PART_SIZE_FILTER",                                    /* 1393 */
  "AECC_PIPE",                                                /* 1394 */
  "AECC_PIPE_LABEL",                                          /* 1395 */
  "AECC_PIPE_PROFILE_LABEL",                                  /* 1396 */
  "AECC_PIPE_RULES",                                          /* 1397 */
  "AECC_PIPE_SECTION_LABEL",                                  /* 1398 */
  "AECC_PIPE_STRUCTURE_TABLE",                                /* 1399 */
  "AECC_PIPE_STYLE",                                          /* 1400 */
  "AECC_PIPE_STYLE_BASE",                                     /* 1401 */
  "AECC_PIPE_STYLE_EXTENSION",                                /* 1402 */
  "AECC_PLANPROD",                                            /* 1403 */
  "AECC_POINT",                                               /* 1404 */
  "AECC_POINTCLOUD_DATA",                                     /* 1405 */
  "AECC_POINTCLOUD_DATA_IMPL",                                /* 1406 */
  "AECC_POINTCLOUD_STYLE",                                    /* 1407 */
  "AECC_POINTVIEW",                                           /* 1408 */
  "AECC_POINT_DESCRIPTION_KEY2",                              /* 1409 */
  "AECC_POINT_DESCRIPTION_KEY_SET",                           /* 1410 */
  "AECC_POINT_DESCRIPTION_KEY_SET_NODE",                      /* 1411 */
  "AECC_POINT_GROUP",                                         /* 1412 */
  "AECC_POINT_GROUP_NODE",                                    /* 1413 */
  "AECC_POINT_NODE",                                          /* 1414 */
  "AECC_POINT_PG",                                            /* 1415 */
  "AECC_POINT_STYLE",                                         /* 1416 */
  "AECC_POINT_TABLE",                                         /* 1417 */
  "AECC_PPRESSURENETWORKBAND_LABELGROUP",                     /* 1418 */
  "AECC_PRESSUREPART_LABEL",                                  /* 1419 */
  "AECC_PRESSUREPIPE",                                        /* 1420 */
  "AECC_PRESSUREPIPES_NETWORK",                               /* 1421 */
  "AECC_PRESSUREPIPE_LABEL",                                  /* 1422 */
  "AECC_PRESSURE_PART",                                       /* 1423 */
  "AECC_PRESSURE_PART_LIST",                                  /* 1424 */
  "AECC_PRESSURE_PART_SECTION_LABEL",                         /* 1425 */
  "AECC_PRESSURE_PART_TABLE",                                 /* 1426 */
  "AECC_PRESSURE_PIPE_PROFILE_LABEL",                         /* 1427 */
  "AECC_PRESSURE_PIPE_SECTION_LABEL",                         /* 1428 */
  "AECC_PRESSURE_PIPE_STYLE",                                 /* 1429 */
  "AECC_PROFILE",                                             /* 1430 */
  "AECC_PROFILEBAND_LABELGROUP",                              /* 1431 */
  "AECC_PROFILEDATABAND_LABELGROUP",                          /* 1432 */
  "AECC_PROFILEPROJECTION_LABEL",                             /* 1433 */
  "AECC_PROFILESECTIONENTITY_STYLE",                          /* 1434 */
  "AECC_PROFILE_CROSSING",                                    /* 1435 */
  "AECC_PROFILE_CROSSING_LABEL",                              /* 1436 */
  "AECC_PROFILE_DESIGN_CHECK_SET",                            /* 1437 */
  "AECC_PROFILE_LABEL_SET",                                   /* 1438 */
  "AECC_PROFILE_PROJECTION",                                  /* 1439 */
  "AECC_PROFILE_STYLE",                                       /* 1440 */
  "AECC_PROFILE_VIEW",                                        /* 1441 */
  "AECC_PROFILE_VIEW_BAND_STYLE",                             /* 1442 */
  "AECC_PROFILE_VIEW_BAND_STYLE_SET",                         /* 1443 */
  "AECC_PROFILE_VIEW_CANT_BAND_STYLE",                        /* 1444 */
  "AECC_PROFILE_VIEW_COGO_BAND_STYLE",                        /* 1445 */
  "AECC_PROFILE_VIEW_DATA_BAND_STYLE",                        /* 1446 */
  "AECC_PROFILE_VIEW_DEPTH_LABEL",                            /* 1447 */
  "AECC_PROFILE_VIEW_DISTANCE_BAND_STYLE",                    /* 1448 */
  "AECC_PROFILE_VIEW_HORIZONTAL_GEOMETRY_BAND_STYLE",         /* 1449 */
  "AECC_PROFILE_VIEW_PIPE_NETWORK_BAND_STYLE",                /* 1450 */
  "AECC_PROFILE_VIEW_PRESSURE_NETWORK_BAND_STYLE",            /* 1451 */
  "AECC_PROFILE_VIEW_ROAD_DESIGN_BAND_STYLE",                 /* 1452 */
  "AECC_PROFILE_VIEW_SECTIONAL_DATA_BAND_STYLE",              /* 1453 */
  "AECC_PROFILE_VIEW_SPEED_BAND_STYLE",                       /* 1454 */
  "AECC_PROFILE_VIEW_STYLE",                                  /* 1455 */
  "AECC_PROFILE_VIEW_SUPERELEVATION_DIAGRAM_BAND_STYLE",      /* 1456 */
  "AECC_PROFILE_VIEW_VERTICAL_GEOMETRY_BAND_STYLE",           /* 1457 */
  "AECC_QUANTITY_TAKEOFF_AGGREGATE_TABLE",                    /* 1458 */
  "AECC_QUANTITY_TAKEOFF_CRITERIA",                           /* 1459 */
  "AECC_QUANTITY_TAKEOFF_MATERIAL_SECTION",                   /* 1460 */
  "AECC_QUERY_STATEMENT",                                     /* 1461 */
  "AECC_REGION_PERSISTENT_REACTOR",                           /* 1462 */
  "AECC_ROADWAYLINK_STYLE",                                   /* 1463 */
  "AECC_ROADWAYMARKER_STYLE",                                 /* 1464 */
  "AECC_ROADWAYSHAPE_STYLE",                                  /* 1465 */
  "AECC_ROADWAYSTATE",                                        /* 1466 */
  "AECC_ROADWAY_STYLE_SET",                                   /* 1467 */
  "AECC_ROOT_SETTINGS_NODE",                                  /* 1468 */
  "AECC_RUNTIMESTATE",                                        /* 1469 */
  "AECC_SAMPLELINE_LABELING",                                 /* 1470 */
  "AECC_SAMPLE_LINE",                                         /* 1471 */
  "AECC_SAMPLE_LINE_GROUP",                                   /* 1472 */
  "AECC_SAMPLE_LINE_GROUP_STYLE",                             /* 1473 */
  "AECC_SAMPLE_LINE_STYLE",                                   /* 1474 */
  "AECC_SECTION",                                             /* 1475 */
  "AECC_SECTIONBAND_LABELGROUP",                              /* 1476 */
  "AECC_SECTIONDATABAND_LABELGROUP",                          /* 1477 */
  "AECC_SECTIONSEGMENTBAND_LABELGROUP",                       /* 1478 */
  "AECC_SECTION_CORRIDOR",                                    /* 1479 */
  "AECC_SECTION_CROSSING_LABEL",                              /* 1480 */
  "AECC_SECTION_GRADEBREAK_LABEL_GROUP",                      /* 1481 */
  "AECC_SECTION_LABEL_GROUP",                                 /* 1482 */
  "AECC_SECTION_LABEL_SET",                                   /* 1483 */
  "AECC_SECTION_MINOR_OFFSET_LABEL_GROUP",                    /* 1484 */
  "AECC_SECTION_OFFSET_LABEL_GROUP",                          /* 1485 */
  "AECC_SECTION_PIPE_NETWORK",                                /* 1486 */
  "AECC_SECTION_PRESSUREPIPE_NETWORK",                        /* 1487 */
  "AECC_SECTION_PROJECTION",                                  /* 1488 */
  "AECC_SECTION_PROJECTION_LABEL",                            /* 1489 */
  "AECC_SECTION_SEGMENT_LABEL_GROUP",                         /* 1490 */
  "AECC_SECTION_STYLE",                                       /* 1491 */
  "AECC_SECTION_VIEW_BAND_STYLE",                             /* 1492 */
  "AECC_SECTION_VIEW_BAND_STYLE_SET",                         /* 1493 */
  "AECC_SECTION_VIEW_DATA_BAND_STYLE",                        /* 1494 */
  "AECC_SECTION_VIEW_DEPTH_LABEL",                            /* 1495 */
  "AECC_SECTION_VIEW_QUANTITY_TAKEOFF_TABLE",                 /* 1496 */
  "AECC_SECTION_VIEW_ROAD_SURFACE_BAND_STYLE",                /* 1497 */
  "AECC_SECTION_VIEW_STYLE",                                  /* 1498 */
  "AECC_SETTINGS_NODE",                                       /* 1499 */
  "AECC_SHEET",                                               /* 1500 */
  "AECC_SHEET_STYLE",                                         /* 1501 */
  "AECC_SLOPE_PATTERN_STYLE",                                 /* 1502 */
  "AECC_SPANNING_PIPE_LABEL",                                 /* 1503 */
  "AECC_SPANNING_PIPE_PROFILE_LABEL",                         /* 1504 */
  "AECC_SPEED_BAND_LABELGROUP",                               /* 1505 */
  "AECC_STATION_ELEVATION_LABEL",                             /* 1506 */
  "AECC_STATION_FORMAT_STYLE",                                /* 1507 */
  "AECC_STATION_OFFSET_LABEL",                                /* 1508 */
  "AECC_STRUCTURE",                                           /* 1509 */
  "AECC_STRUCTURE_LABEL",                                     /* 1510 */
  "AECC_STRUCTURE_PROFILE_LABEL",                             /* 1511 */
  "AECC_STRUCTURE_RULES",                                     /* 1512 */
  "AECC_STRUCTURE_SECTION_LABEL",                             /* 1513 */
  "AECC_STUCTURE_STYLE",                                      /* 1514 */
  "AECC_STYLE",                                               /* 1515 */
  "AECC_SUBASSEMBLY",                                         /* 1516 */
  "AECC_SUBASSEMBLY_STYLE",                                   /* 1517 */
  "AECC_SUPERELEVATIONBAND_LABELGROUP",                       /* 1518 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW",                         /* 1519 */
  "AECC_SUPERELEVATION_DIAGRAM_VIEW_STYLE",                   /* 1520 */
  "AECC_SURFACE",                                             /* 1521 */
  "AECC_SURFACE_CONTOUR_LABELING",                            /* 1522 */
  "AECC_SURFACE_ELEVATION_LABEL",                             /* 1523 */
  "AECC_SURFACE_SLOPE_LABEL",                                 /* 1524 */
  "AECC_SURFACE_STYLE",                                       /* 1525 */
  "AECC_SURVERY_FIGURE_LABEL",                                /* 1526 */
  "AECC_SVFIGURE",                                            /* 1527 */
  "AECC_SVFIGURE_SEGMENT_LABEL",                              /* 1528 */
  "AECC_SVFIGURE_STYLE",                                      /* 1529 */
  "AECC_SVNETWORK",                                           /* 1530 */
  "AECC_SVNETWORK_STYLE",                                     /* 1531 */
  "AECC_TABLE",                                               /* 1532 */
  "AECC_TABLE_STYLE",                                         /* 1533 */
  "AECC_TAG_MANAGER",                                         /* 1534 */
  "AECC_TIN_SURFACE",                                         /* 1535 */
  "AECC_TREE_NODE",                                           /* 1536 */
  "AECC_TREE_NODE_CLONE_HELPER",                              /* 1537 */
  "AECC_USED_PROPERTYSET_PATH_HOST",                          /* 1538 */
  "AECC_USER_DEFINED_ATTRIBUTE",                              /* 1539 */
  "AECC_USER_DEFINED_ATTRIBUTE_CLASSIFICATION",               /* 1540 */
  "AECC_VALIGNMENT_CRESTCURVE_LABEL_GROUP",                   /* 1541 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1542 */
  "AECC_VALIGNMENT_LABELGROUP",                               /* 1543 */
  "AECC_VALIGNMENT_LINE_LABEL_GROUP",                         /* 1544 */
  "AECC_VALIGNMENT_MINOR_STATION_LABELGROUP",                 /* 1545 */
  "AECC_VALIGNMENT_PVI_LABEL_GROUP",                          /* 1546 */
  "AECC_VALIGNMENT_SAGCURVE_LABEL_GROUP",                     /* 1547 */
  "AECC_VALIGNMENT_STATION_LABEL_GROUP",                      /* 1548 */
  "AECC_VALIGNMENT_STYLE_EXTENSION",                          /* 1549 */
  "AECC_VERTICALGEOMETRYBAND_LABELGROUP",                     /* 1550 */
  "AECC_VIEWFRAME",                                           /* 1551 */
  "AECC_VIEWFRAME_LABEL_GROUP",                               /* 1552 */
  "AECC_VIEWPORT_CONFIG",                                     /* 1553 */
  "AECC_VIEWPORT_NODE",                                       /* 1554 */
  "AECC_VIEW_FRAME_STYLE",                                    /* 1555 */
  "AECC_XTREE_NODE",                                          /* 1556 */
  "AECMX_DB_DISP_REP_DIM_GROUP",                              /* 1557 */
  "AECS_DISP_PROPS_MEMBER",                                   /* 1558 */
  "AECS_DISP_PROPS_MEMBER_LOGICAL",                           /* 1559 */
  "AECS_DISP_PROPS_MEMBER_PLAN",                              /* 1560 */
  "AECS_DISP_PROPS_MEMBER_PLAN_SKETCH",                       /* 1561 */
  "AECS_DISP_PROPS_MEMBER_PROJECTED",                         /* 1562 */
  "AECS_DISP_REP_MEMBER",                                     /* 1563 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DESIGN",                    /* 1564 */
  "AECS_DISP_REP_MEMBER_ELEVATION_DETAIL",                    /* 1565 */
  "AECS_DISP_REP_MEMBER_LOGICAL",                             /* 1566 */
  "AECS_DISP_REP_MEMBER_MODEL",                               /* 1567 */
  "AECS_DISP_REP_MEMBER_MODEL_DESIGN",                        /* 1568 */
  "AECS_DISP_REP_MEMBER_MODEL_DETAIL",                        /* 1569 */
  "AECS_DISP_REP_MEMBER_PLAN",                                /* 1570 */
  "AECS_DISP_REP_MEMBER_PLAN_DESIGN",                         /* 1571 */
  "AECS_DISP_REP_MEMBER_PLAN_DETAIL",                         /* 1572 */
  "AECS_DISP_REP_MEMBER_PLAN_SKETCH",                         /* 1573 */
  "AECS_DISP_REP_MEMBER_PROJECTED",                           /* 1574 */
  "AECS_MEMBER",                                              /* 1575 */
  "AECS_MEMBER_NODE_SHAPE",                                   /* 1576 */
  "AECS_MEMBER_STYLE",                                        /* 1577 */
  "AEC_2DSECTION_STYLE",                                      /* 1578 */
  "AEC_2D_SECTION",                                           /* 1579 */
  "AEC_AECDBAREAGROUPDEF",                                    /* 1580 */
  "AEC_AECDBAREAGROUPSTYLE",                                  /* 1581 */
  "AEC_AECDBAREAMODIFIER",                                    /* 1582 */
  "AEC_AECDBAREAPROPOSALNAMES",                               /* 1583 */
  "AEC_AECDBAREASTYLE",                                       /* 1584 */
  "AEC_AECDBDISPREPAREA100",                                  /* 1585 */
  "AEC_AECDBDISPREPAREA50",                                   /* 1586 */
  "AEC_AECDBDISPREPAREAGROUP100",                             /* 1587 */
  "AEC_AECDBDISPREPAREAGROUP50",                              /* 1588 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN100",                       /* 1589 */
  "AEC_AECDBDISPREPBDGELEVLINEPLAN50",                        /* 1590 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN100",                    /* 1591 */
  "AEC_AECDBDISPREPBDGSECTIONLINEPLAN50",                     /* 1592 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN100",                       /* 1593 */
  "AEC_AECDBDISPREPCEILINGGRIDPLAN50",                        /* 1594 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN100",                        /* 1595 */
  "AEC_AECDBDISPREPCOLUMNGRIDPLAN50",                         /* 1596 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN100",                 /* 1597 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTPLAN50",                  /* 1598 */
  "AEC_AECDBDISPREPCURTAINWALLLAYOUTXSECTION",                /* 1599 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN100",                   /* 1600 */
  "AEC_AECDBDISPREPCURTAINWALLUNITPLAN50",                    /* 1601 */
  "AEC_AECDBDISPREPCURTAINWALLUNITXSECTION",                  /* 1602 */
  "AEC_AECDBDISPREPDOORXSECTION",                             /* 1603 */
  "AEC_AECDBDISPREPMASSELEMXSECTION",                         /* 1604 */
  "AEC_AECDBDISPREPMEMBERXSECTION",                           /* 1605 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN100",                        /* 1606 */
  "AEC_AECDBDISPREPMVBLOCKREFPLAN50",                         /* 1607 */
  "AEC_AECDBDISPREPROOFPLAN100",                              /* 1608 */
  "AEC_AECDBDISPREPROOFPLAN50",                               /* 1609 */
  "AEC_AECDBDISPREPROOFSLABPLAN100",                          /* 1610 */
  "AEC_AECDBDISPREPROOFSLABPLAN50",                           /* 1611 */
  "AEC_AECDBDISPREPROOFSLABXSECTION",                         /* 1612 */
  "AEC_AECDBDISPREPROOFXSECTION",                             /* 1613 */
  "AEC_AECDBDISPREPSLABPLAN100",                              /* 1614 */
  "AEC_AECDBDISPREPSLABPLAN50",                               /* 1615 */
  "AEC_AECDBDISPREPSLABXSECTION",                             /* 1616 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN100",                     /* 1617 */
  "AEC_AECDBDISPREPSPACEBOUNDARYPLAN50",                      /* 1618 */
  "AEC_AECDBDISPREPSPACEBOUNDARYXSECTION",                    /* 1619 */
  "AEC_AECDBDISPREPSPACEPLAN100",                             /* 1620 */
  "AEC_AECDBDISPREPSPACEPLAN50",                              /* 1621 */
  "AEC_AECDBDISPREPSPACEXSECTION",                            /* 1622 */
  "AEC_AECDBDISPREPWALLPLAN100",                              /* 1623 */
  "AEC_AECDBDISPREPWALLPLAN50",                               /* 1624 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN100",                    /* 1625 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYPLAN50",                     /* 1626 */
  "AEC_AECDBDISPREPWINDOWASSEMBLYXSECTION",                   /* 1627 */
  "AEC_AECDBDISPREPWINDOWXSECTION",                           /* 1628 */
  "AEC_AECDBDISPREPZONE100",                                  /* 1629 */
  "AEC_AECDBDISPREPZONE50",                                   /* 1630 */
  "AEC_AECDBZONEDEF",                                         /* 1631 */
  "AEC_AECDBZONESTYLE",                                       /* 1632 */
  "AEC_AECSDBDISPREPMEMBERPLAN100",                           /* 1633 */
  "AEC_AECSDBDISPREPMEMBERPLAN50",                            /* 1634 */
  "AEC_ANCHOR",                                               /* 1635 */
  "AEC_ANCHORTOREFFREETRANS",                                 /* 1636 */
  "AEC_ANCHORTOREFFREETRANSOPENING",                          /* 1637 */
  "AEC_ANCHOR_BUB_TO_COLGRID",                                /* 1638 */
  "AEC_ANCHOR_ENT_TO_CURVE",                                  /* 1639 */
  "AEC_ANCHOR_ENT_TO_ENT",                                    /* 1640 */
  "AEC_ANCHOR_ENT_TO_GRID_ASSEMBLY",                          /* 1641 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_CELL",                            /* 1642 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_NODE",                            /* 1643 */
  "AEC_ANCHOR_ENT_TO_LAYOUT_VOLUME",                          /* 1644 */
  "AEC_ANCHOR_ENT_TO_SPACEBOUNDARY",                          /* 1645 */
  "AEC_ANCHOR_ENT_TO_STAIR_LANDING",                          /* 1646 */
  "AEC_ANCHOR_ENT_TO_WALL",                                   /* 1647 */
  "AEC_ANCHOR_EXTENDED_TAG_TO_ENT",                           /* 1648 */
  "AEC_ANCHOR_FREE_RAILING_TO_STAIR",                         /* 1649 */
  "AEC_ANCHOR_LEAD_ENT_TO_NODE",                              /* 1650 */
  "AEC_ANCHOR_MVB_TO_UCS",                                    /* 1651 */
  "AEC_ANCHOR_OPENINGBASE_TO_WALL",                           /* 1652 */
  "AEC_ANCHOR_POINT_TO_ENT",                                  /* 1653 */
  "AEC_ANCHOR_RAILING",                                       /* 1654 */
  "AEC_ANCHOR_RAILING_TO_STAIR",                              /* 1655 */
  "AEC_ANCHOR_TAG_TO_ENT",                                    /* 1656 */
  "AEC_ANCHOR_TO_N_REF",                                      /* 1657 */
  "AEC_ANCHOR_TO_REF",                                        /* 1658 */
  "AEC_ANCHOR_WINASSEMBLY_TO_WALL",                           /* 1659 */
  "AEC_AREA",                                                 /* 1660 */
  "AEC_AREAGROUP",                                            /* 1661 */
  "AEC_BDG_ELEVLINE",                                         /* 1662 */
  "AEC_BDG_SECTION",                                          /* 1663 */
  "AEC_BDG_SECTIONLINE",                                      /* 1664 */
  "AEC_BLOCK_REF",                                            /* 1665 */
  "AEC_BLOCK_REF_PATH",                                       /* 1666 */
  "AEC_BLOCK_REF_PATH_DICT_REC",                              /* 1667 */
  "AEC_CAMERA",                                               /* 1668 */
  "AEC_CEILING_GRID",                                         /* 1669 */
  "AEC_CELL_LAYOUT_TOOL",                                     /* 1670 */
  "AEC_CLASSIFICATION_DEF",                                   /* 1671 */
  "AEC_CLASSIFICATION_SYSTEM_DEF",                            /* 1672 */
  "AEC_CLEANUP_GROUP_DEF",                                    /* 1673 */
  "AEC_CLIP_VOLUME",                                          /* 1674 */
  "AEC_CLIP_VOLUME_RESULT",                                   /* 1675 */
  "AEC_COLUMN_GRID",                                          /* 1676 */
  "AEC_CURTAIN_WALL_LAYOUT",                                  /* 1677 */
  "AEC_CURTAIN_WALL_LAYOUT_STYLE",                            /* 1678 */
  "AEC_CURTAIN_WALL_UNIT",                                    /* 1679 */
  "AEC_CURTAIN_WALL_UNIT_STYLE",                              /* 1680 */
  "AEC_CVSECTIONVIEW",                                        /* 1681 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN",                           /* 1682 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN100",                        /* 1683 */
  "AEC_DB_DISP_REP_DIM_GROUP_PLAN50",                         /* 1684 */
  "AEC_DC_CONTENT",                                           /* 1685 */
  "AEC_DICT_RECORD",                                          /* 1686 */
  "AEC_DIMENSION_GROUP",                                      /* 1687 */
  "AEC_DIMGROUP_OVERRIDE_CONTAINER",                          /* 1688 */
  "AEC_DIM_STYLE",                                            /* 1689 */
  "AEC_DISPLAYTHEME",                                         /* 1690 */
  "AEC_DISPLAYTHEME_STYLE",                                   /* 1691 */
  "AEC_DISPROPSXSECTIONCOMMON",                               /* 1692 */
  "AEC_DISPROPSXSECTIONWALL",                                 /* 1693 */
  "AEC_DISP_PROPS",                                           /* 1694 */
  "AEC_DISP_PROPS_2D_SECTION",                                /* 1695 */
  "AEC_DISP_PROPS_AREA",                                      /* 1696 */
  "AEC_DISP_PROPS_AREAGROUP",                                 /* 1697 */
  "AEC_DISP_PROPS_AREA_DECOMPOSED",                           /* 1698 */
  "AEC_DISP_PROPS_CAMERA",                                    /* 1699 */
  "AEC_DISP_PROPS_CLIP_VOLUME",                               /* 1700 */
  "AEC_DISP_PROPS_CLIP_VOLUME_RESULT",                        /* 1701 */
  "AEC_DISP_PROPS_DIM",                                       /* 1702 */
  "AEC_DISP_PROPS_DISPLAYTHEME",                              /* 1703 */
  "AEC_DISP_PROPS_DOOR",                                      /* 1704 */
  "AEC_DISP_PROPS_DOOR_NOMINAL",                              /* 1705 */
  "AEC_DISP_PROPS_DOOR_PLAN_100",                             /* 1706 */
  "AEC_DISP_PROPS_DOOR_PLAN_50",                              /* 1707 */
  "AEC_DISP_PROPS_DOOR_PLAN_GER",                             /* 1708 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_PLAN",                       /* 1709 */
  "AEC_DISP_PROPS_DOOR_THRESHOLD_SYMBOL_PLAN",                /* 1710 */
  "AEC_DISP_PROPS_EDITINPLACEPROFILE_MODEL",                  /* 1711 */
  "AEC_DISP_PROPS_ENT",                                       /* 1712 */
  "AEC_DISP_PROPS_ENT_REF",                                   /* 1713 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_MODEL",                       /* 1714 */
  "AEC_DISP_PROPS_GRID_ASSEMBLY_PLAN",                        /* 1715 */
  "AEC_DISP_PROPS_LAYOUT_CURVE",                              /* 1716 */
  "AEC_DISP_PROPS_LAYOUT_GRID2D",                             /* 1717 */
  "AEC_DISP_PROPS_LAYOUT_GRID3D",                             /* 1718 */
  "AEC_DISP_PROPS_MASKBLOCK",                                 /* 1719 */
  "AEC_DISP_PROPS_MASS_ELEM_MODEL",                           /* 1720 */
  "AEC_DISP_PROPS_MASS_GROUP",                                /* 1721 */
  "AEC_DISP_PROPS_MATERIAL",                                  /* 1722 */
  "AEC_DISP_PROPS_OPENING",                                   /* 1723 */
  "AEC_DISP_PROPS_OPENINGBASE",                               /* 1724 */
  "AEC_DISP_PROPS_POLYGON_MODEL",                             /* 1725 */
  "AEC_DISP_PROPS_POLYGON_TRUECOLOUR",                        /* 1726 */
  "AEC_DISP_PROPS_PROFILEBASED",                              /* 1727 */
  "AEC_DISP_PROPS_RAILING_MODEL",                             /* 1728 */
  "AEC_DISP_PROPS_RAILING_PLAN",                              /* 1729 */
  "AEC_DISP_PROPS_ROOF",                                      /* 1730 */
  "AEC_DISP_PROPS_ROOFSLAB",                                  /* 1731 */
  "AEC_DISP_PROPS_ROOFSLAB_PLAN",                             /* 1732 */
  "AEC_DISP_PROPS_SCHEDULE_TABLE",                            /* 1733 */
  "AEC_DISP_PROPS_SLAB",                                      /* 1734 */
  "AEC_DISP_PROPS_SLAB_PLAN",                                 /* 1735 */
  "AEC_DISP_PROPS_SLICE",                                     /* 1736 */
  "AEC_DISP_PROPS_SPACE_BOUNDARY",                            /* 1737 */
  "AEC_DISP_PROPS_SPACE_DECOMPOSED",                          /* 1738 */
  "AEC_DISP_PROPS_SPACE_MODEL",                               /* 1739 */
  "AEC_DISP_PROPS_SPACE_PLAN",                                /* 1740 */
  "AEC_DISP_PROPS_STAIR_MODEL",                               /* 1741 */
  "AEC_DISP_PROPS_STAIR_PLAN",                                /* 1742 */
  "AEC_DISP_PROPS_STAIR_PLAN_OVERLAPPING",                    /* 1743 */
  "AEC_DISP_PROPS_WALL",                                      /* 1744 */
  "AEC_DISP_PROPS_WALL_GRAPH",                                /* 1745 */
  "AEC_DISP_PROPS_WALL_MODEL",                                /* 1746 */
  "AEC_DISP_PROPS_WALL_PLAN",                                 /* 1747 */
  "AEC_DISP_PROPS_WALL_SCHEM",                                /* 1748 */
  "AEC_DISP_PROPS_WINDOW",                                    /* 1749 */
  "AEC_DISP_PROPS_WINDOW_ASSEMBLY_SILL_PLAN",                 /* 1750 */
  "AEC_DISP_PROPS_WINDOW_NOMINAL",                            /* 1751 */
  "AEC_DISP_PROPS_WINDOW_PLAN_100",                           /* 1752 */
  "AEC_DISP_PROPS_WINDOW_PLAN_50",                            /* 1753 */
  "AEC_DISP_PROPS_WINDOW_SILL_PLAN",                          /* 1754 */
  "AEC_DISP_PROPS_ZONE",                                      /* 1755 */
  "AEC_DISP_REP",                                             /* 1756 */
  "AEC_DISP_REP_2D_SECTION",                                  /* 1757 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN100",                   /* 1758 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLAN50",                    /* 1759 */
  "AEC_DISPREPAECDBDISPREPMASSELEMPLANCOMMON",                /* 1760 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN100",                  /* 1761 */
  "AEC_DISPREPAECDBDISPREPMASSGROUPPLAN50",                   /* 1762 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN100",                    /* 1763 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLAN50",                     /* 1764 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMON",                 /* 1765 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANCOMMONHATCHED",          /* 1766 */
  "AEC_DISPREPAECDBDISPREPOPENINGPLANREFLECTED",              /* 1767 */
  "AEC_DISPREPAECDBDISPREPOPENINGSILLPLAN",                   /* 1768 */
  "AEC_DISP_REP_ANCHOR",                                      /* 1769 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID",                          /* 1770 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_MODEL",                    /* 1771 */
  "AEC_DISP_REP_ANCHOR_BUB_TO_GRID_RCP",                      /* 1772 */
  "AEC_DISP_REP_ANCHOR_ENT_TO_NODE",                          /* 1773 */
  "AEC_DISP_REP_ANCHOR_EXT_TAG_TO_ENT",                       /* 1774 */
  "AEC_DISP_REP_ANCHOR_TAG_TO_ENT",                           /* 1775 */
  "AEC_DISP_REP_AREA",                                        /* 1776 */
  "AEC_DISP_REP_AREAGROUP",                                   /* 1777 */
  "AEC_DISP_REP_AREA_DECOMPOSED",                             /* 1778 */
  "AEC_DISP_REP_BDG_ELEVLINE_MODEL",                          /* 1779 */
  "AEC_DISP_REP_BDG_ELEVLINE_PLAN",                           /* 1780 */
  "AEC_DISP_REP_BDG_ELEVLINE_RCP",                            /* 1781 */
  "AEC_DISP_REP_BDG_SECTIONLINE_MODEL",                       /* 1782 */
  "AEC_DISP_REP_BDG_SECTIONLINE_PLAN",                        /* 1783 */
  "AEC_DISP_REP_BDG_SECTIONLINE_RCP",                         /* 1784 */
  "AEC_DISP_REP_BDG_SECTION_MODEL",                           /* 1785 */
  "AEC_DISP_REP_BDG_SECTION_SUBDIV",                          /* 1786 */
  "AEC_DISP_REP_CAMERA",                                      /* 1787 */
  "AEC_DISP_REP_CEILING_GRID",                                /* 1788 */
  "AEC_DISP_REP_CEILING_GRID_MODEL",                          /* 1789 */
  "AEC_DISP_REP_CEILING_GRID_RCP",                            /* 1790 */
  "AEC_DISP_REP_CLIP_VOLUME",                                 /* 1791 */
  "AEC_DISP_REP_CLIP_VOLUME_MODEL",                           /* 1792 */
  "AEC_DISP_REP_CLIP_VOLUME_PLAN",                            /* 1793 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT",                          /* 1794 */
  "AEC_DISP_REP_CLIP_VOLUME_RESULT_SUBDIV",                   /* 1795 */
  "AEC_DISP_REP_COL_BLOCK",                                   /* 1796 */
  "AEC_DISP_REP_COL_CIRCARC2D",                               /* 1797 */
  "AEC_DISP_REP_COL_CONCOINCIDENT",                           /* 1798 */
  "AEC_DISP_REP_COL_CONCONCENTRIC",                           /* 1799 */
  "AEC_DISP_REP_COL_CONEQUALDISTANCE",                        /* 1800 */
  "AEC_DISP_REP_COL_CONMIDPOINT",                             /* 1801 */
  "AEC_DISP_REP_COL_CONNECTOR",                               /* 1802 */
  "AEC_DISP_REP_COL_CONNORMAL",                               /* 1803 */
  "AEC_DISP_REP_COL_CONPARALLEL",                             /* 1804 */
  "AEC_DISP_REP_COL_CONPERPENDICULAR",                        /* 1805 */
  "AEC_DISP_REP_COL_CONSYMMETRIC",                            /* 1806 */
  "AEC_DISP_REP_COL_CONTANGENT",                              /* 1807 */
  "AEC_DISP_REP_COL_DIMANGLE",                                /* 1808 */
  "AEC_DISP_REP_COL_DIMDIAMETER",                             /* 1809 */
  "AEC_DISP_REP_COL_DIMDISTANCE",                             /* 1810 */
  "AEC_DISP_REP_COL_DIMLENGTH",                               /* 1811 */
  "AEC_DISP_REP_COL_DIMMAJORRADIUS",                          /* 1812 */
  "AEC_DISP_REP_COL_DIMMINORRADIUS",                          /* 1813 */
  "AEC_DISP_REP_COL_ELLIPARC2D",                              /* 1814 */
  "AEC_DISP_REP_COL_LAYOUTDATA",                              /* 1815 */
  "AEC_DISP_REP_COL_LINE2D",                                  /* 1816 */
  "AEC_DISP_REP_COL_MODIFIER_ADD",                            /* 1817 */
  "AEC_DISP_REP_COL_MODIFIER_CUTPLANE",                       /* 1818 */
  "AEC_DISP_REP_COL_MODIFIER_EXTRUSION",                      /* 1819 */
  "AEC_DISP_REP_COL_MODIFIER_GROUP",                          /* 1820 */
  "AEC_DISP_REP_COL_MODIFIER_LOFT",                           /* 1821 */
  "AEC_DISP_REP_COL_MODIFIER_PATH",                           /* 1822 */
  "AEC_DISP_REP_COL_MODIFIER_REVOLVE",                        /* 1823 */
  "AEC_DISP_REP_COL_MODIFIER_SUBTRACT",                       /* 1824 */
  "AEC_DISP_REP_COL_MODIFIER_TRANSITION",                     /* 1825 */
  "AEC_DISP_REP_COL_POINT2D",                                 /* 1826 */
  "AEC_DISP_REP_COL_PROFILE",                                 /* 1827 */
  "AEC_DISP_REP_COLUMN_GRID",                                 /* 1828 */
  "AEC_DISP_REP_COLUMN_GRID_MODEL",                           /* 1829 */
  "AEC_DISP_REP_COLUMN_GRID_RCP",                             /* 1830 */
  "AEC_DISP_REP_COL_WORKPLANE",                               /* 1831 */
  "AEC_DISP_REP_COL_WORKPLANE_REF",                           /* 1832 */
  "AEC_DISP_REP_CONFIG",                                      /* 1833 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT",                         /* 1834 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_MODEL",                   /* 1835 */
  "AEC_DISP_REP_CURTAIN_WALL_LAYOUT_PLAN",                    /* 1836 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT",                           /* 1837 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_MODEL",                     /* 1838 */
  "AEC_DISP_REP_CURTAIN_WALL_UNIT_PLAN",                      /* 1839 */
  "AEC_DISP_REP_DCM_DIMRADIUS",                               /* 1840 */
  "AEC_DISP_REP_DISPLAYTHEME",                                /* 1841 */
  "AEC_DISP_REP_DOOR",                                        /* 1842 */
  "AEC_DISP_REP_DOOR_ELEV",                                   /* 1843 */
  "AEC_DISP_REP_DOOR_MODEL",                                  /* 1844 */
  "AEC_DISP_REP_DOOR_NOMINAL",                                /* 1845 */
  "AEC_DISP_REP_DOOR_PLAN",                                   /* 1846 */
  "AEC_DISP_REP_DOOR_PLAN_50",                                /* 1847 */
  "AEC_DISP_REP_DOOR_PLAN_HEKTO",                             /* 1848 */
  "AEC_DISP_REP_DOOR_RCP",                                    /* 1849 */
  "AEC_DISP_REP_DOOR_THRESHOLD_PLAN",                         /* 1850 */
  "AEC_DISP_REP_DOOR_THRESHOLD_SYMBOL_PLAN",                  /* 1851 */
  "AEC_DISP_REP_EDITINPLACEPROFILE",                          /* 1852 */
  "AEC_DISP_REP_ENT_REF",                                     /* 1853 */
  "AEC_DISP_REP_GRID_ASSEMBLY",                               /* 1854 */
  "AEC_DISP_REP_LAYOUT_CURVE",                                /* 1855 */
  "AEC_DISP_REP_LAYOUT_GRID2D",                               /* 1856 */
  "AEC_DISP_REP_LAYOUT_GRID3D",                               /* 1857 */
  "AEC_DISP_REP_MASKBLOCK_REF",                               /* 1858 */
  "AEC_DISP_REP_MASKBLOCK_REF_RCP",                           /* 1859 */
  "AEC_DISP_REP_MASS_ELEM",                                   /* 1860 */
  "AEC_DISP_REP_MASS_ELEM_MODEL",                             /* 1861 */
  "AEC_DISP_REP_MASS_ELEM_RCP",                               /* 1862 */
  "AEC_DISP_REP_MASS_ELEM_SCHEM",                             /* 1863 */
  "AEC_DISP_REP_MASS_GROUP",                                  /* 1864 */
  "AEC_DISP_REP_MASS_GROUP_MODEL",                            /* 1865 */
  "AEC_DISP_REP_MASS_GROUP_PLAN",                             /* 1866 */
  "AEC_DISP_REP_MASS_GROUP_RCP",                              /* 1867 */
  "AEC_DISP_REP_MATERIAL",                                    /* 1868 */
  "AEC_DISP_REP_MVBLOCK_REF",                                 /* 1869 */
  "AEC_DISP_REP_MVBLOCK_REF_MODEL",                           /* 1870 */
  "AEC_DISP_REP_MVBLOCK_REF_RCP",                             /* 1871 */
  "AEC_DISP_REP_OPENING",                                     /* 1872 */
  "AEC_DISP_REP_OPENINGBASE",                                 /* 1873 */
  "AEC_DISP_REP_OPENING_MODEL",                               /* 1874 */
  "AEC_DISP_REP_POLYGON",                                     /* 1875 */
  "AEC_DISP_REP_POLYGON_MODEL",                               /* 1876 */
  "AEC_DISP_REP_POLYGON_TRUECOLOUR",                          /* 1877 */
  "AEC_DISP_REP_PROFILEBASED",                                /* 1878 */
  "AEC_DISP_REP_RAILING",                                     /* 1879 */
  "AEC_DISP_REP_RAILING_MODEL",                               /* 1880 */
  "AEC_DISP_REP_RAILING_PLAN",                                /* 1881 */
  "AEC_DISP_REP_RAILING_PLAN_100",                            /* 1882 */
  "AEC_DISP_REP_RAILING_PLAN_50",                             /* 1883 */
  "AEC_DISP_REP_ROOF_MODEL",                                  /* 1884 */
  "AEC_DISP_REP_ROOF_PLAN",                                   /* 1885 */
  "AEC_DISP_REP_ROOF_RCP",                                    /* 1886 */
  "AEC_DISP_REP_RAILING_PLAN_COMMON",                         /* 1887 */
  "AEC_DISP_REP_ROOF",                                        /* 1888 */
  "AEC_DISP_REP_ROOFSLAB",                                    /* 1889 */
  "AEC_DISP_REP_ROOFSLAB_MODEL",                              /* 1890 */
  "AEC_DISP_REP_ROOFSLAB_PLAN",                               /* 1891 */
  "AEC_DISP_REP_SCHEDULE_TABLE",                              /* 1892 */
  "AEC_DISP_REP_SET",                                         /* 1893 */
  "AEC_DISP_REP_SLAB",                                        /* 1894 */
  "AEC_DISP_REP_SLAB_MODEL",                                  /* 1895 */
  "AEC_DISP_REP_SLAB_PLAN",                                   /* 1896 */
  "AEC_DISP_REP_SLICE",                                       /* 1897 */
  "AEC_DISP_REP_SPACE",                                       /* 1898 */
  "AEC_DISP_REP_SPACE_BOUNDARY",                              /* 1899 */
  "AEC_DISP_REP_SPACE_BOUNDARY_DIAGRAM",                      /* 1900 */
  "AEC_DISP_REP_SPACE_BOUNDARY_MODEL",                        /* 1901 */
  "AEC_DISP_REP_SPACE_BOUNDARY_PLAN",                         /* 1902 */
  "AEC_DISP_REP_SPACE_BOUNDARY_SCHEM",                        /* 1903 */
  "AEC_DISP_REP_SPACE_DECOMPOSED",                            /* 1904 */
  "AEC_DISP_REP_SPACE_MODEL",                                 /* 1905 */
  "AEC_DISP_REP_SPACE_PLAN",                                  /* 1906 */
  "AEC_DISP_REP_SPACE_RCP",                                   /* 1907 */
  "AEC_DISP_REP_SPACE_VOLUME",                                /* 1908 */
  "AEC_DISP_REP_STAIR",                                       /* 1909 */
  "AEC_DISP_REP_STAIR_MODEL",                                 /* 1910 */
  "AEC_DISP_REP_STAIR_PLAN",                                  /* 1911 */
  "AEC_DISP_REP_STAIR_PLAN_100",                              /* 1912 */
  "AEC_DISP_REP_STAIR_PLAN_50",                               /* 1913 */
  "AEC_DISP_REP_STAIR_PLAN_COMMON",                           /* 1914 */
  "AEC_DISP_REP_STAIR_PLAN_OVERLAPPING",                      /* 1915 */
  "AEC_DISP_REP_STAIR_RCP",                                   /* 1916 */
  "AEC_DISP_REP_WALL",                                        /* 1917 */
  "AEC_DISP_REP_WALL_GRAPH",                                  /* 1918 */
  "AEC_DISP_REP_WALL_MODEL",                                  /* 1919 */
  "AEC_DISP_REP_WALL_PLAN",                                   /* 1920 */
  "AEC_DISP_REP_WALL_RCP",                                    /* 1921 */
  "AEC_DISP_REP_WALL_SCHEM",                                  /* 1922 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY",                             /* 1923 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_MODEL",                       /* 1924 */
  "AEC_DISP_REP_WINDOW_ASSEMBLY_PLAN",                        /* 1925 */
  "AEC_DISP_REP_WINDOW",                                      /* 1926 */
  "AEC_DISP_REP_WINDOWASSEMBLY_SILL_PLAN",                    /* 1927 */
  "AEC_DISP_REP_WINDOW_ELEV",                                 /* 1928 */
  "AEC_DISP_REP_WINDOW_MODEL",                                /* 1929 */
  "AEC_DISP_REP_WINDOW_NOMINAL",                              /* 1930 */
  "AEC_DISP_REP_WINDOW_PLAN",                                 /* 1931 */
  "AEC_DISP_REP_WINDOW_PLAN_100",                             /* 1932 */
  "AEC_DISP_REP_WINDOW_PLAN_50",                              /* 1933 */
  "AEC_DISP_REP_WINDOW_RCP",                                  /* 1934 */
  "AEC_DISP_REP_WINDOW_SILL_PLAN",                            /* 1935 */
  "AEC_DISP_REP_ZONE",                                        /* 1936 */
  "AEC_DISPREPMASSGROUPXSECTION",                             /* 1937 */
  "AEC_DISPREPRAILINGXSECTION",                               /* 1938 */
  "AEC_DISPREPSTAIRXSECTION",                                 /* 1939 */
  "AEC_DISPREPWALLXSECTION",                                  /* 1940 */
  "AEC_DISPROPSMASSELEMPLANCOMMON",                           /* 1941 */
  "AEC_DISPROPSMASSGROUPPLANCOMMON",                          /* 1942 */
  "AEC_DISPROPSOPENINGPLANCOMMON",                            /* 1943 */
  "AEC_DISPROPSOPENINGPLANCOMMONHATCHED",                     /* 1944 */
  "AEC_DISPROPSOPENINGSILLPLAN",                              /* 1945 */
  "AEC_DISP_ROPS_RAILING_PLAN_100",                           /* 1946 */
  "AEC_DISP_ROPS_RAILING_PLAN_50",                            /* 1947 */
  "AEC_DISP_ROPS_RAILING_PLAN_COMMON",                        /* 1948 */
  "AEC_DISP_ROPS_STAIR_PLAN_100",                             /* 1949 */
  "AEC_DISP_ROPS_STAIR_PLAN_50",                              /* 1950 */
  "AEC_DISP_ROPS_STAIR_PLAN_COMMON",                          /* 1951 */
  "AEC_DOOR",                                                 /* 1952 */
  "AEC_DOOR_STYLE",                                           /* 1953 */
  "AEC_ENDCAP_STYLE",                                         /* 1954 */
  "AEC_ENTITY",                                               /* 1955 */
  "AEC_ENT_REF",                                              /* 1956 */
  "AEC_FRAME_DEF",                                            /* 1957 */
  "AEC_GEO",                                                  /* 1958 */
  "AEC_GRID_ASSEMBLY",                                        /* 1959 */
  "AEC_GRID_ASSEMBLY_STYLE",                                  /* 1960 */
  "AEC_LAYERKEY_STYLE",                                       /* 1961 */
  "AEC_LAYOUT_CURVE",                                         /* 1962 */
  "AEC_LAYOUT_GRID2D",                                        /* 1963 */
  "AEC_LAYOUT_GRID3D",                                        /* 1964 */
  "AEC_LAYOUT_TOOL",                                          /* 1965 */
  "AEC_LIST_DEF",                                             /* 1966 */
  "AEC_LIST_DEF",                                             /* 1967 */
  "AEC_MASKBLOCK_DEF",                                        /* 1968 */
  "AEC_MASKBLOCK_REF",                                        /* 1969 */
  "AEC_MASS_ELEM",                                            /* 1970 */
  "AEC_MASS_ELEM_STYLE",                                      /* 1971 */
  "AEC_MASS_GROUP",                                           /* 1972 */
  "AEC_MATERIAL_DEF",                                         /* 1973 */
  "AEC_MVBLOCK_DEF",                                          /* 1974 */
  "AEC_MVBLOCK_REF",                                          /* 1975 */
  "AEC_NOTIFICATION_TRACKER",                                 /* 1976 */
  "AEC_OBJECT",                                               /* 1977 */
  "AEC_OBJECT_GEOMETRY_VERSION_CONTAINER",                    /* 1978 */
  "AEC_OPENFILLER",                                           /* 1979 */
  "AEC_OPENING",                                              /* 1980 */
  "AEC_OPENINGBASE",                                          /* 1981 */
  "AEC_POINT",                                                /* 1982 */
  "AEC_POLYGON",                                              /* 1983 */
  "AEC_POLYGON_STYLE",                                        /* 1984 */
  "AEC_PROFILE_DEF",                                          /* 1985 */
  "AEC_PROPERTY_SET_DEF",                                     /* 1986 */
  "AEC_PROP_SET_OVERRIDE_CONTAINER",                          /* 1987 */
  "AEC_RAILING",                                              /* 1988 */
  "AEC_RAILING_STYLE",                                        /* 1989 */
  "AEC_REFEDIT_STATUS_TRACKER",                               /* 1990 */
  "AEC_REF_DOC",                                              /* 1991 */
  "AEC_ROOF",                                                 /* 1992 */
  "AEC_ROOFSLAB",                                             /* 1993 */
  "AEC_ROOFSLABEDGE_STYLE",                                   /* 1994 */
  "AEC_ROOFSLAB_STYLE",                                       /* 1995 */
  "AEC_SCHEDULE_DATA_FORMAT",                                 /* 1996 */
  "AEC_SCHEDULE_TABLE",                                       /* 1997 */
  "AEC_SCHEDULE_TABLE_STYLE",                                 /* 1998 */
  "AEC_SLAB",                                                 /* 1999 */
  "AEC_SLABBASE",                                             /* 2000 */
  "AEC_SLABEDGE_STYLE",                                       /* 2001 */
  "AEC_SLAB_STYLE",                                           /* 2002 */
  "AEC_SLICE",                                                /* 2003 */
  "AEC_SPACE",                                                /* 2004 */
  "AEC_SPACE_BOUNDARY",                                       /* 2005 */
  "AEC_SPACE_STYLES",                                         /* 2006 */
  "AEC_STAIR",                                                /* 2007 */
  "AEC_STAIR_STYLE",                                          /* 2008 */
  "AEC_STAIR_WINDER_STYLE",                                   /* 2009 */
  "AEC_STAIR_WINDER_TYPE",                                    /* 2010 */
  "AEC_STAIR_WINDER_TYPE_BALANCED",                           /* 2011 */
  "AEC_STAIR_WINDER_TYPE_MANUAL",                             /* 2012 */
  "AEC_STAIR_WINDER_TYPE_SINGLE_POINT",                       /* 2013 */
  "AEC_STDSIZE_OPENINGS",                                     /* 2014 */
  "AEC_TEXT_NOTE",                                            /* 2015 */
  "AEC_VARS",                                                 /* 2016 */
  "AEC_VARS_AECBBLDSRV",                                      /* 2017 */
  "AEC_VARS_ARCHBASE",                                        /* 2018 */
  "AEC_VARS_DWG_SETUP",                                       /* 2019 */
  "AEC_VARS_MUNICH",                                          /* 2020 */
  "AEC_VARS_STRUCTUREBASE",                                   /* 2021 */
  "AEC_VOLUME_LAYOUT_TOOL",                                   /* 2022 */
  "AEC_WALL",                                                 /* 2023 */
  "AEC_WALLMOD_STYLE",                                        /* 2024 */
  "AEC_WALL_STYLE",                                           /* 2025 */
  "AEC_WINDOW",                                               /* 2026 */
  "AEC_WINDOW_ASSEMBLY",                                      /* 2027 */
  "AEC_WINDOW_ASSEMBLY_STYLE",                                /* 2028 */
  "AEC_WINDOW_STYLE",                                         /* 2029 */
  "AEC_ZONE",                                                 /* 2030 */
  "ALIGNMENTGRIPENTITY",                                      /* 2031 */
  "AMCONTEXTMGR",                                             /* 2032 */
  "AMDTACMWBLOCKBOMENTITY",                                   /* 2033 */
  "AMDTADMENUSTATE",                                          /* 2034 */
  "AMDTAMMENUSTATE",                                          /* 2035 */
  "AMDTANNOTATIONLABEL",                                      /* 2036 */
  "AMDTBROWSERDBTAB",                                         /* 2037 */
  "AMDTDETAILSYM",                                            /* 2038 */
  "AMDTDETAILSYMLABEL",                                       /* 2039 */
  "AMDTDMMENUSTATE",                                          /* 2040 */
  "AMDTEDGELIBOBJECT",                                        /* 2041 */
  "AMDTEDGELIBRARY",                                          /* 2042 */
  "AMDTEDGESTANDARDDIN",                                      /* 2043 */
  "AMDTEDGESTANDARDDIN13715",                                 /* 2044 */
  "AMDTEDGESTANDARDGB",                                       /* 2045 */
  "AMDTEDGESTANDARDGOST",                                     /* 2046 */
  "AMDTEDGESTANDARDGOST13715",                                /* 2047 */
  "AMDTEDGESTANDARDISO",                                      /* 2048 */
  "AMDTEDGESTANDARDISO13715",                                 /* 2049 */
  "AMDTEDGESTANDARDJIS",                                      /* 2050 */
  "AMDTEDGESYM",                                              /* 2051 */
  "AMDTFCFLIBOBJECT",                                         /* 2052 */
  "AMDTFCFLIBRARY",                                           /* 2053 */
  "AMDTFORMULAUPDATEDISPATCHER",                              /* 2054 */
  "AMDTGROUPOBJECT",                                          /* 2055 */
  "AMDTINTERNALREACTOR",                                      /* 2056 */
  "AMDTITEMFILTER",                                           /* 2057 */
  "AMDTITEMFILTERBALLOONEDONLY",                              /* 2058 */
  "AMDTITEMFILTERCUSTOM",                                     /* 2059 */
  "AMDTITEMFILTERPARTS",                                      /* 2060 */
  "AMDTITEMFILTERSTDPARTS",                                   /* 2061 */
  "AMDTJOINTLIBOBJECT",                                       /* 2062 */
  "AMDTJOINTLIBRARY",                                         /* 2063 */
  "AMDTMCOMMENUSTATE",                                        /* 2064 */
  "AMDTMENUSTATEMGR",                                         /* 2065 */
  "AMDTNAMEDATTR",                                            /* 2066 */
  "AMDTNOTE",                                                 /* 2067 */
  "AMDTNOTETEMPLATEDB",                                       /* 2068 */
  "AMDTRANGEFLTR",                                            /* 2069 */
  "AMDTSECTIONSYM",                                           /* 2070 */
  "AMDTSECTIONSYMLABEL",                                      /* 2071 */
  "AMDTSHEETFLTR",                                            /* 2072 */
  "AMDTSURFPROCESS",                                          /* 2073 */
  "AMDTSURFTEXTLIBOBJECT",                                    /* 2074 */
  "AMDTSURFTEXTLIBRARY",                                      /* 2075 */
  "AMDTSYSATTR",                                              /* 2076 */
  "AMDTVIEWFLTR",                                             /* 2077 */
  "AMDTWELDINGLIBOBJECT",                                     /* 2078 */
  "AMDTWELDINGLIBRARY",                                       /* 2079 */
  "AMGCAMSYMDIAGRAM",                                         /* 2080 */
  "AMGCAMSYMFLATCAM",                                         /* 2081 */
  "AMGCAMSYMFOLLOWER",                                        /* 2082 */
  "AMGCAMSYMTABLE",                                           /* 2083 */
  "AMGOBJPROPCFG",                                            /* 2084 */
  "AMGSETTINGSOBJ",                                           /* 2085 */
  "AMIMASTER",                                                /* 2086 */
  "AM_ADCIRCTRLINE",                                          /* 2087 */
  "AM_ADLINCTRLINE",                                          /* 2088 */
  "AM_BASE_VIEW",                                             /* 2089 */
  "AM_BASE_VIEW_ORIENT",                                      /* 2090 */
  "AM_CLDFLTS",                                               /* 2091 */
  "AM_DRAWING_MGR",                                           /* 2092 */
  "AM_DWGMGR_NAME",                                           /* 2093 */
  "AM_DWG_DOCUMENT",                                          /* 2094 */
  "AM_DWG_SHEET",                                             /* 2095 */
  "AM_DWG_VIEWPORT",                                          /* 2096 */
  "AM_GREF_AXIS",                                             /* 2097 */
  "AM_GREF_PLANE",                                            /* 2098 */
  "AM_ORTHO_VIEW",                                            /* 2099 */
  "AM_ORTHO_VIEW_ORIENT",                                     /* 2100 */
  "AM_VIEWDIMDIAMETER",                                       /* 2101 */
  "AM_VIEWDIMLINEAR",                                         /* 2102 */
  "AM_VIEWDIMPARMAP",                                         /* 2103 */
  "BINRECORD",                                                /* 2104 */
  "CAMSCATALOGAPPOBJECT",                                     /* 2105 */
  "CAMSSTRUCTBTNSTATE",                                       /* 2106 */
  "CATALOGSTATE",                                             /* 2107 */
  "CBROWSERAPPOBJECT",                                        /* 2108 */
  "DEPMGR",                                                   /* 2109 */
  "DMBASEELEMENT",                                            /* 2110 */
  "DMDEFAULTSTYLE",                                           /* 2111 */
  "DMLEGEND",                                                 /* 2112 */
  "DMMAP",                                                    /* 2113 */
  "DMMAPMANAGER",                                             /* 2114 */
  "DMSTYLECATEGORY",                                          /* 2115 */
  "DMSTYLELIBRARY",                                           /* 2116 */
  "DMSTYLEREFERENCE",                                         /* 2117 */
  "DMSTYLIZEDENTITIESTABLE",                                  /* 2118 */
  "DMSURROGATESTYLESETS",                                     /* 2119 */
  "DM_PLACEHOLDER",                                           /* 2120 */
  "EXACTERMXREFMAP",                                          /* 2121 */
  "EXACXREFPANELOBJECT",                                      /* 2122 */
  "EXPO_NOTIFYBLOCK",                                         /* 2123 */
  "EXPO_NOTIFYHALL",                                          /* 2124 */
  "EXPO_NOTIFYPILLAR",                                        /* 2125 */
  "EXPO_NOTIFYSTAND",                                         /* 2126 */
  "EXPO_NOTIFYSTANDNOPOLY",                                   /* 2127 */
  "GSMANAGER",                                                /* 2128 */
  "IRD_DSC_DICT",                                             /* 2129 */
  "IRD_DSC_RECORD",                                           /* 2130 */
  "IRD_OBJ_RECORD",                                           /* 2131 */
  "MAPFSMRVOBJECT",                                           /* 2132 */
  "MAPGWSUNDOOBJECT",                                         /* 2133 */
  "MAPIAMMOUDLE",                                             /* 2134 */
  "MAPIAMMOUDLE",                                             /* 2135 */
  "MAPMETADATAOBJECT",                                        /* 2136 */
  "MAPRESOURCEMANAGEROBJECT",                                 /* 2137 */
  "McDbContainer2",                                           /* 2138 */
  "McDbMarker",                                               /* 2139 */
  "NAMEDAPPL",                                                /* 2140 */
  "NEWSTDPARTPARLIST",                                        /* 2141 */
  "NOTEPOSITION",                                             /* 2142 */
  "OBJCLONER",                                                /* 2143 */
  "PARAMMGR",                                                 /* 2144 */
  "PARAMSCOPE",                                               /* 2145 */
  "PILLAR",                                                   /* 2146 */
  "STDPART2D",                                                /* 2147 */
  "TCH_ARROW",                                                /* 2148 */
  "TCH_AXIS_LABEL",                                           /* 2149 */
  "TCH_BLOCK_INSERT",                                         /* 2150 */
  "TCH_COLUMN",                                               /* 2151 */
  "TCH_DBCONFIG",                                             /* 2152 */
  "TCH_DIMENSION2",                                           /* 2153 */
  "TCH_DRAWINGINDEX",                                         /* 2154 */
  "TCH_HANDRAIL",                                             /* 2155 */
  "TCH_LINESTAIR",                                            /* 2156 */
  "TCH_OPENING",                                              /* 2157 */
  "TCH_RECTSTAIR",                                            /* 2158 */
  "TCH_SLAB",                                                 /* 2159 */
  "TCH_SPACE",                                                /* 2160 */
  "TCH_TEXT",                                                 /* 2161 */
  "TCH_WALL",                                                 /* 2162 */
  "TGrupoPuntos",                                             /* 2163 */
  "VAACIMAGEINVENTORY",                                       /* 2164 */
  "VAACXREFPANELOBJECT",                                      /* 2165 */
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
