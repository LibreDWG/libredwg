cmake_minimum_required(VERSION 2.8...3.27)
project(libredwg C)
# Supported options -DLIBREDWG_LIBONLY=On
#                   -DLIBREDWG_DISABLE_WRITE=On
#                   -DLIBREDWG_DISABLE_JSON=On
#                   -DLIBREDWG_DISABLE_PLUGINS=On
#                   -DLIBREDWG_DISABLE_DXF=On
#                   -DLIBREDWG_DISABLE_IGNORE_INVALID_DXF=On
#                   -DENABLE_MIMALLOC=On
#                   -DENABLE_LTO=Off
#                   -DDXF_PRECISION=6
#                   -DGEOMJSON_PRECISION=6
# for smaller builds and lib.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
  set(redwg libredwg)
  # Disable some overly strict MSVC warnings.
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -wd4244 -wd4800 -wd4805 -wd4101 -D_CRT_NONSTDC_NO_WARNINGS -D_CRT_SECURE_NO_WARNINGS")
else()
  set(redwg redwg)
endif()

if (EXISTS ".version")
  file(READ .version NL_PACKAGE_VERSION)
else()
  find_package(Git)
  set(PACKAGE_VERSION "")
  execute_process(COMMAND ${GIT_EXECUTABLE} describe --long --tags --always
                  OUTPUT_VARIABLE NL_PACKAGE_VERSION)
endif()
string(STRIP "${NL_PACKAGE_VERSION}" PACKAGE_VERSION)
message(STATUS "PACKAGE_VERSION: ${PACKAGE_VERSION}")

# for @PERL@ in the test scripts, as with autotools
find_package(Perl)
if(PERL_FOUND)
  set(PERL "${PERL_EXECUTABLE}")
else()
  set(PERL "perl")
endif()

set(LIBREDWG_SO_VERSION "1:0:0")
execute_process(COMMAND ${PERL} -an "${CMAKE_CURRENT_SOURCE_DIR}/build-aux/get-so-version.pl"
                        "${CMAKE_CURRENT_SOURCE_DIR}/configure.ac"
                OUTPUT_VARIABLE LIBREDWG_SO_VERSION
                OUTPUT_STRIP_TRAILING_WHITESPACE)
message(STATUS "LIBREDWG_SO_VERSION: ${LIBREDWG_SO_VERSION}")
# libtool current:revision:age => soname current-age, file suffix
# (current-age).age.revision
string(REPLACE ":" ";" _so_version "${LIBREDWG_SO_VERSION}")
list(GET _so_version 0 _so_current)
list(GET _so_version 1 _so_revision)
list(GET _so_version 2 _so_age)
math(EXPR LIBREDWG_SOVERSION "${_so_current} - ${_so_age}")

option(BUILD_SHARED_LIBS "shared libredwg library" ON)
option(LIBREDWG_LIBONLY "only the libredwg library" OFF)
option(LIBREDWG_DISABLE_WRITE "no libredwg write support" OFF)
option(DISABLE_WERROR "no -Werror" OFF)
option(ENABLE_LTO "IPO/LTO Link Time Optimizations (default ON)" ON)
# FIXME enable
# option(LIBREDWG_DISABLE_BINDINGS "no libredwg perl and python bindings" ON)
option(LIBREDWG_DISABLE_JSON "no libredwg json support" OFF)
option(LIBREDWG_DISABLE_DXF "no libredwg dxf support" OFF)
option(LIBREDWG_DISABLE_IGNORE_INVALID_DXF "stop when invalid DXF object/entity encountered (don't skip)" OFF)
# Rather disable installing a crippled shared lib.
# Only use these for static in-tree libs.
if (LIBREDWG_DISABLE_JSON)
  set(BUILD_SHARED_LIBS OFF)
endif()
if (LIBREDWG_DISABLE_WRITE)
  set(BUILD_SHARED_LIBS OFF)
endif()
# With a shared library the classes of the verticals are in plugins, the
# shared libraries libredwg-aec, -aecc, -am and -acid beneath libredwg, which
# loads them with the first object of them. Else they are built in.
# See src/plugin.c
option(LIBREDWG_DISABLE_PLUGINS "the classes of the verticals built in, not in plugins" OFF)
option(DXF_PRECISION "number of DXF after-comma places" 16)
option(GEOJSON_PRECISION "number of GeoJSON after-comma places (6 recoomended by RFC)" 16)

include(CheckIncludeFile)
CHECK_INCLUDE_FILE("stddef.h" HAVE_STDDEF_H)
CHECK_INCLUDE_FILE("stdlib.h" HAVE_STDLIB_H)
CHECK_INCLUDE_FILE("string.h" HAVE_STRING_H)
CHECK_INCLUDE_FILE("strings.h" HAVE_STRINGS_H)
CHECK_INCLUDE_FILE("libgen.h" HAVE_LIBGEN_H)
# use a system jsmn over the bundled one
CHECK_INCLUDE_FILE("jsmn/jsmn.h" HAVE_JSMN_JSMN_H)
if(NOT HAVE_JSMN_JSMN_H)
  CHECK_INCLUDE_FILE("jsmn.h" HAVE_JSMN_H)
endif()
CHECK_INCLUDE_FILE("unistd.h" HAVE_UNISTD_H)
CHECK_INCLUDE_FILE("float.h" HAVE_FLOAT_H)
CHECK_INCLUDE_FILE("ctype.h" HAVE_CTYPE_H)
CHECK_INCLUDE_FILE("wchar.h" HAVE_WCHAR_H)
CHECK_INCLUDE_FILE("wctype.h" HAVE_WCTYPE_H)
CHECK_INCLUDE_FILE("alloca.h" HAVE_ALLOCA_H)
CHECK_INCLUDE_FILE("getopt.h" HAVE_GETOPT_H)
CHECK_INCLUDE_FILE("stdint.h" HAVE_STDINT_H)
CHECK_INCLUDE_FILE("inttypes.h" HAVE_INTTYPES_H)
CHECK_INCLUDE_FILE("limits.h" HAVE_LIMITS_H)
CHECK_INCLUDE_FILE("malloc.h" HAVE_MALLOC_H)
CHECK_INCLUDE_FILE("memory.h" HAVE_MEMORY_H)
CHECK_INCLUDE_FILE("dirent.h" HAVE_DIRENT_H)
CHECK_INCLUDE_FILE("endian.h" HAVE_ENDIAN_H)
CHECK_INCLUDE_FILE("sys/endian.h" HAVE_SYS_ENDIAN_H)
CHECK_INCLUDE_FILE("byteorder.h" HAVE_BYTEORDER_H)
CHECK_INCLUDE_FILE("sys/byteorder.h" HAVE_SYS_BYTEORDER_H)
CHECK_INCLUDE_FILE("byteswap.h" HAVE_BYTESWAP_H)
if (WIN32)
  CHECK_INCLUDE_FILE("winsock2.h" HAVE_WINSOCK2_H)
elseif (APPLE)
  CHECK_INCLUDE_FILE("machine/endian.h" HAVE_MACHINE_ENDIAN_H)
endif()
CHECK_INCLUDE_FILE("iconv.h" HAVE_ICONV_H)
CHECK_INCLUDE_FILE("pcre2.h" HAVE_PCRE2_H)
# GNU plotutils libplot for dwgplot
find_path(PLOT_INCLUDE_DIR plot.h)
find_library(PLOT_LIBRARY plot)
CHECK_INCLUDE_FILE("sys/stat.h" HAVE_SYS_STAT_H)
CHECK_INCLUDE_FILE("sys/mman.h" HAVE_SYS_MMAN_H)
CHECK_INCLUDE_FILE("direct.h" HAVE_DIRECT_H)
CHECK_INCLUDE_FILE("sys/param.h" HAVE_SYS_PARAM_H)
CHECK_INCLUDE_FILE("sys/time.h" HAVE_SYS_TIME_H)
CHECK_INCLUDE_FILE("sys/types.h" HAVE_SYS_TYPES_H)
CHECK_INCLUDE_FILE("libps/pslib.h" HAVE_LIBPS_PSLIB_H)
CHECK_INCLUDE_FILE("mimalloc-override.h" HAVE_MIMALLOC_OVERRIDE_H)
include(CheckSymbolExists)
check_symbol_exists("floor" "math.h" HAVE_FLOOR)
check_symbol_exists("gettimeofday" "sys/time.h" HAVE_GETTIMEOFDAY)
check_symbol_exists("memchr" "string.h" HAVE_MEMCHR)
check_symbol_exists("memmem" "string.h" HAVE_MEMMEM)
check_symbol_exists("memmove" "string.h" HAVE_MEMMOVE)
check_symbol_exists("realloc" "stdlib.h" HAVE_REALLOC)
check_symbol_exists("scandir" "dirent.h" HAVE_SCANDIR)
check_symbol_exists("setenv" "stdlib.h" HAVE_SETENV)
check_symbol_exists("strcasecmp" "strings.h" HAVE_STRCASECMP)
check_symbol_exists("strcasestr" "string.h" HAVE_STRCASESTR)
check_symbol_exists("strchr" "string.h" HAVE_STRCHR)
check_symbol_exists("strnlen" "string.h" HAVE_STRNLEN)
check_symbol_exists("strrchr" "string.h" HAVE_STRRCHR)
check_symbol_exists("strtol" "stdlib.h" HAVE_STRTOL)
check_symbol_exists("strtoul" "stdlib.h" HAVE_STRTOUL)
check_symbol_exists("strtoull" "stdlib.h" HAVE_STRTOULL)
check_symbol_exists("wcscmp" "wchar.h" HAVE_WCSCMP)
check_symbol_exists("wcscpy" "wchar.h" HAVE_WCSCPY)
check_symbol_exists("wcslen" "wchar.h" HAVE_WCSLEN)
check_symbol_exists("wcsnlen" "wchar.h" HAVE_WCSNLEN)
include(CheckTypeSize)
check_type_size(size_t SIZE_T)
check_type_size(wchar_t WCHAR_T)
if (NOT SIZE_T)
  message(WARNING "SIZE_T detection failed, assuming 8")
  set(SIZE_T 8)
endif()
if (NOT WCHAR_T)
  message(WARNING "WCHAR_T detection failed, assuming 2")
  set(WCHAR_T 2)
endif()
if (WCHAR_T EQUAL 2)
  set(HAVE_PCRE2_16 1)
endif()

if (NOT HAVE_MIMALLOC_OVERRIDE_H)
  if (ENABLE_MIMALLOC)
    message(WARNING "Should not ENABLE_MIMALLOC without mimalloc-override.h")
  endif()
endif()
if (NOT MSVC)
  SET(LIBS "-lm")
endif()
if (ENABLE_MIMALLOC)
  SET(LIBS "${LIBS} -lmimalloc")
endif()
set(USE_PLUGINS OFF)
if (BUILD_SHARED_LIBS AND NOT LIBREDWG_DISABLE_PLUGINS)
  if (WIN32 OR CYGWIN OR MSYS)
    set(USE_PLUGINS ON)
  else()
    set(CMAKE_REQUIRED_LIBRARIES ${CMAKE_DL_LIBS})
    set(CMAKE_REQUIRED_DEFINITIONS -D_GNU_SOURCE -D_DARWIN_C_SOURCE)
    check_symbol_exists("dlopen" "dlfcn.h" HAVE_DLOPEN)
    check_symbol_exists("dladdr" "dlfcn.h" HAVE_DLADDR)
    unset(CMAKE_REQUIRED_LIBRARIES)
    unset(CMAKE_REQUIRED_DEFINITIONS)
    if (HAVE_DLOPEN)
      set(USE_PLUGINS ON)
    endif()
  endif()
endif()
message(STATUS "USE_PLUGINS: ${USE_PLUGINS}")
FIND_PACKAGE(Iconv)
if (Iconv_FOUND)
  SET(HAVE_ICONV TRUE)
  SET(HAVE_ICONV_H TRUE)
  if (NOT "${Iconv_LIBRARY}" STREQUAL "")
    message(STATUS "add ${Iconv_LIBRARY}")
    link_libraries(${Iconv_LIBRARY})
  endif()
  if (NOT "${Iconv_INCLUDE_DIR}" STREQUAL "")
    message(STATUS "add -I\"${Iconv_INCLUDE_DIR}\"")
    include_directories(${Iconv_INCLUDE_DIR})
  endif()
else()
  message(STATUS "iconv not used")
endif()
if(CMAKE_MAJOR_VERSION GREATER 2)
  if (NOT MSVC)
    include(TestBigEndian)
    test_big_endian(IS_BIG_ENDIAN)
    if(IS_BIG_ENDIAN)
      message(ERROR "Big Endian not supported: <${error}>")
      add_definitions(-DWORDS_BIGENDIAN)
    endif()
  endif()
endif()

if (MSVC)
  add_compile_options(/W3 /utf-8)
else()
  add_compile_options(-W -Wall -Wextra -Wno-unused-variable -Wno-unused-parameter
      -Wno-unused-but-set-variable -Wcast-align -Wmissing-field-initializers)
  if (CMAKE_COMPILER_IS_GNUC)
    add_compile_options(-fno-semantic-interposition -fwrapv -fno-common
                        -fvisibility=hidden -fno-strict-aliasing)
  endif()
  if (${CMAKE_VERSION} VERSION_GREATER "3.18.0")
    include(CheckCompilerFlag)
    check_compiler_flag(C -ftrivial-auto-var-init=zero HAVE_C_FTRIVIAL_AUTO_VAR_INIT)
    check_compiler_flag(C -fstack-protector-strong HAVE_C_FSTACK_PROTECTOR_STRONG)
    check_compiler_flag(C -fstack-clash-protection HAVE_C_FSTACK_CLASH_PROTECTION)
    check_compiler_flag(C -fcf-protection=full HAVE_C_FCF_PROTECTION)
    check_compiler_flag(C -fno-delete-null-pointer-checks HAVE_C_FNO_DELETE_NULL_POINTER_CHECKS)
    check_compiler_flag(C -Warray-bounds HAVE_C_WARRAY_BOUNDS)
    check_compiler_flag(C -Walloc-size HAVE_C_WALLOC_SIZE)
    if (HAVE_C_FTRIVIAL_AUTO_VAR_INIT)
      add_compile_options(-ftrivial-auto-var-init=zero)
      add_link_options(-ftrivial-auto-var-init=zero)
    endif()
    if (HAVE_C_FSTACK_PROTECTOR_STRONG)
      add_compile_options(-fstack-protector-strong)
      add_link_options(-fstack-protector-strong)
    endif()
    if (HAVE_C_FSTACK_CLASH_PROTECTION)
      add_compile_options(-fstack-clash-protection)
      add_link_options(-fstack-clash-protection)
    endif()
    if (HAVE_C_FCF_PROTECTION)
      add_compile_options(-fcf-protection=full)
      add_link_options(-fcf-protection=full)
    endif()
    if (HAVE_C_FNO_DELETE_NULL_POINTER_CHECKS)
      add_compile_options(-fno-delete-null-pointer-checks)
      add_link_options(-fno-delete-null-pointer-checks)
    endif()
    if (HAVE_C_WARRAY_BOUNDS)
      add_compile_options(-Wno-error=array-bounds)
    endif()
    if (HAVE_C_WALLOC_SIZE)
      add_compile_options(-Wno-alloc-size)
    endif()
  endif()
endif()
if (NOT DISABLE_WERROR)
  if (MSVC)
    add_compile_options(/WX)
  else()
    add_compile_options(-Werror -Wno-error=cast-align)
  endif()
endif()

configure_file(src/cmakeconfig.h.in src/config.h)
configure_file(src/version.c.in src/version.c @ONLY)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "Release"
      CACHE STRING "Choose the type of build, options are: Debug Release
  RelWithDebInfo MinSizeRel Asan." FORCE)
endif()

if((CMAKE_MAJOR_VERSION EQUAL 3 AND CMAKE_MINOR_VERSION GREATER_EQUAL 9)
   AND (CMAKE_BUILD_TYPE STREQUAL "Release") AND (NOT MSVC) AND (ENABLE_LTO))
  cmake_policy(SET CMP0069 NEW)
  include(CheckIPOSupported)
  check_ipo_supported(RESULT ipo_supported OUTPUT error)
endif()

set(libredwg_HEADERS
    include/dwg.h
    include/dwg-aec.h
    include/dwg-aecc.h
    include/dwg-am.h
    include/dwg-acid.h
    include/dwg_api.h)

if(NOT LIBREDWG_DISABLE_JSON)
  set(outjson_SOURCES
    src/out_json.c
    src/out_geojson.c)
  set(injson_SOURCES
    src/in_json.c)
endif()

if(NOT LIBREDWG_DISABLE_WRITE)
 set(write_SOURCES
    src/encode.c
    src/encode2.c
    src/encode_acds.c
    src/encode_r2007.c
    src/in_dxf.c
    ${injson_SOURCES}
    src/reedsolomon.c)
endif()

set(libredwg_SOURCES
    src/bits.c
    src/mman.c
    src/plugin.c
    src/codepages.c
    src/common.c
    src/logging.c
    src/acds.c
    src/classes.c
    src/objects.c
    src/decode.c
    src/decode2.c
    src/decode_r11.c
    src/decode_r2007.c
    src/downconvert.c
    src/dwg.c
    src/hash.c
    src/dwg_api.c
    ${CMAKE_CURRENT_BINARY_DIR}/src/version.c
    src/dynapi.c
    src/dxfclasses.c
    src/free.c
    src/geom.c
    src/acis.c
    src/out_dxf.c
    ${outjson_SOURCES}
    src/out_dxfb.c
    ${write_SOURCES}
    src/print.c)

add_library(${redwg}
    ${libredwg_HEADERS}
    ${libredwg_SOURCES})

set_property(TARGET ${redwg} PROPERTY C_STANDARD 99)
set_property(TARGET ${redwg} PROPERTY C_STANDARD_REQUIRED ON)

set_target_properties(${redwg} PROPERTIES
  PUBLIC_HEADER "${libredwg_HEADERS}"
  VERSION "${LIBREDWG_SOVERSION}.${_so_age}.${_so_revision}"
  SOVERSION "${LIBREDWG_SOVERSION}")
if (BUILD_SHARED_LIBS)
  target_compile_definitions(${redwg} PUBLIC DLL_EXPORT;ENABLE_SHARED)
endif()
if (USE_PLUGINS)
  # as libtool does for the shared objects. See src/common.h
  target_compile_definitions(${redwg} PRIVATE PIC)
  target_link_libraries(${redwg} ${CMAKE_DL_LIBS})
endif()
target_include_directories(${redwg} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}/src)
target_include_directories(${redwg} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include)

link_libraries(${redwg} ${LIBS} ${CMAKE_THREAD_LIBS_INIT})

if (USE_PLUGINS)
  # The sources with the specs again, which only compile src/NAME.c then.
  # A shared library has always JSON and write support.
  set(plugin_SOURCES
      src/decode2.c
      src/encode2.c
      src/free.c
      src/print.c
      src/out_dxf.c
      src/out_dxfb.c
      src/out_json.c)
  foreach (plugin aec aecc am acid)
    string(TOUPPER ${plugin} PLUGIN)
    # libredwg-aec.so, .dylib or .dll, without a version
    add_library(${redwg}-${plugin} SHARED ${plugin_SOURCES})
    set_property(TARGET ${redwg}-${plugin} PROPERTY C_STANDARD 99)
    set_property(TARGET ${redwg}-${plugin} PROPERTY C_STANDARD_REQUIRED ON)
    target_compile_definitions(${redwg}-${plugin} PRIVATE ${PLUGIN}_PLUGIN)
    target_include_directories(${redwg}-${plugin} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_BINARY_DIR}/src)
    list(APPEND plugins_TARGETS ${redwg}-${plugin})
  endforeach()
endif()

if(NOT LIBREDWG_LIBONLY)
  if(NOT HAVE_GETOPT_H)
    set(getopt_c programs/getopt.c)
  endif(NOT HAVE_GETOPT_H)
  set(executables_TARGETS dwgread dwg2dxf dwggrep dwglayers dwgbmp dwg2SVG)
  add_executable(dwgread programs/dwgread.c ${getopt_c})
  add_executable(dwg2dxf programs/dwg2dxf.c ${getopt_c})
  if(NOT LIBREDWG_DISABLE_WRITE)
    add_executable(dwgrewrite programs/dwgrewrite.c ${getopt_c})
    add_executable(dwgwrite programs/dwgwrite.c ${getopt_c})
    add_executable(dxf2dwg programs/dxf2dwg.c ${getopt_c})
    add_executable(dxfwrite programs/dxfwrite.c ${getopt_c})
    set(executables_TARGETS ${executables_TARGETS} dwgrewrite dwgwrite dxf2dwg
                            dxfwrite)
  endif(NOT LIBREDWG_DISABLE_WRITE)
  add_executable(dwggrep programs/dwggrep.c ${getopt_c})
  add_executable(dwglayers programs/dwglayers.c ${getopt_c})
  add_executable(dwgbmp programs/dwgbmp.c ${getopt_c})
  add_executable(dwg2SVG programs/dwg2SVG.c
                         programs/escape.c ${getopt_c})

  # the examples of examples/Makefile.am. They need POSIX unistd.h and getopt.h
  if (NOT MSVC)
    add_executable(dwgadd examples/dwgadd.c ${getopt_c})
    add_executable(dwg2svg2 examples/dwg2svg2.c ${getopt_c})
    add_executable(load_dwg examples/load_dwg.c ${getopt_c})
    add_executable(dwgfuzz examples/dwgfuzz.c ${getopt_c})
    target_include_directories(load_dwg PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_BINARY_DIR}/src)
    target_include_directories(dwgfuzz PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_BINARY_DIR}/src)
  endif()

  if (PLOT_INCLUDE_DIR AND PLOT_LIBRARY)
    add_executable(dwgplot programs/dwgplot.c programs/escape.c ${getopt_c})
    target_include_directories(dwgplot PRIVATE ${PLOT_INCLUDE_DIR})
    target_link_libraries(dwgplot ${redwg} ${PLOT_LIBRARY})
    set(executables_TARGETS ${executables_TARGETS} dwgplot)
  endif()

  if (HAVE_PCRE2_H)
    if(HAVE_PCRE2_16)
      target_link_libraries(dwggrep ${redwg} -lpcre2-8 -lpcre2-16)
    else()
      target_link_libraries(dwggrep ${redwg} -lpcre2-8)
    endif(HAVE_PCRE2_16)
    #target_include_directories(dwggrep PUBLIC pcre2)
  endif(HAVE_PCRE2_H)

endif(NOT LIBREDWG_LIBONLY)

if(ipo_supported)
  message(STATUS "IPO / LTO enabled")
  set_property(GLOBAL PROPERTY INTERPROCEDURAL_OPTIMIZATION True)
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DLTO")
else()
  message(STATUS "IPO / LTO not supported: <${error}>")
endif()

include_directories(BEFORE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/src
  ${CMAKE_CURRENT_BINARY_DIR}/src)

# no tests if included elsewhere
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    include(CTest)
endif()
# nor turned off with -DBUILD_TESTING=OFF
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME AND BUILD_TESTING)
  set(CAN_SH_TEST OFF cache bool "can shell test")
  if(NOT CMAKE_CROSSCOMPILING)
    set(CAN_SH_TEST ON FORCE)
  endif(NOT CMAKE_CROSSCOMPILING)
  if(CMAKE_HOST_WIN32)
    set(CAN_SH_TEST OFF FORCE)
  endif(CMAKE_HOST_WIN32)
  if(CAN_SH_TEST)
    if(NOT LIBREDWG_LIBONLY)
      set(top_builddir ${CMAKE_CURRENT_BINARY_DIR})
      set(top_srcdir ${CMAKE_CURRENT_SOURCE_DIR})
      set(CFLAGS ${CMAKE_C_FLAGS})
      set(SED "sed")
      set(JSON_SED_NAN "true")
      set(JQ "jq")
      set(RUN_JING "true")
      if (LIBREDWG_DISABLE_JSON)
        set(DISABLE_JSON 1)
      else()
        set(DISABLE_JSON )
      endif()
      if(UNIX)
        configure_file(programs/alive.test.in alive.test @ONLY)
        add_test(alive.test alive.test)
        if(NOT LIBREDWG_DISABLE_DXF)
          configure_file(programs/dxf.test.in dxf.test @ONLY)
          add_test(dxf.test dxf.test)
          if(NOT LIBREDWG_DISABLE_JSON)
            configure_file(programs/json.test.in json.test @ONLY)
            add_test(json.test json.test)
            # the script of the test
            set(prefix ${CMAKE_INSTALL_PREFIX})
            set(exec_prefix ${CMAKE_INSTALL_PREFIX})
            set(bindir ${CMAKE_INSTALL_PREFIX}/bin)
            set(EXEEXT ${CMAKE_EXECUTABLE_SUFFIX})
            configure_file(programs/dwgfilter.in dwgfilter @ONLY
                           FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                           GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
            configure_file(programs/dwgfilter.test.in dwgfilter.test @ONLY)
            add_test(NAME dwgfilter.test COMMAND sh dwgfilter.test)
          endif(NOT LIBREDWG_DISABLE_JSON)
        endif(NOT LIBREDWG_DISABLE_DXF)
        configure_file(programs/svg.test.in svg.test @ONLY)
        add_test(svg.test svg.test)
      endif(UNIX)
    endif(NOT LIBREDWG_LIBONLY)
  endif(CAN_SH_TEST)

  add_subdirectory(test/unit-testing)
endif()

add_custom_target(
  regen-dynapi
  COMMAND ${PERL} src/gen-dynapi.pl
  DEPENDS src/gen-dynapi.pl include/dwg.h)

add_custom_target(
  regen-gperf
  COMMAND gperf --output-file src/dxfclasses.c src/dxfclasses.in
  DEPENDS src/dxfclasses.in
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

add_custom_target(
  TAGS
  COMMAND etags --language=c++ *.c *.h
  DEPENDS ${SRCS}
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

if(MSVC)
  install(TARGETS ${redwg} RUNTIME PUBLIC_HEADER
          DESTINATION libredwg-${PACKAGE_VERSION})
  if(NOT LIBREDWG_LIBONLY)
    install(TARGETS ${executables_TARGETS}
          DESTINATION libredwg-${PACKAGE_VERSION})
  endif()
  if (USE_PLUGINS)
    install(TARGETS ${plugins_TARGETS} RUNTIME
            DESTINATION libredwg-${PACKAGE_VERSION})
  endif()
  install(TARGETS ${redwg}
          LIBRARY
          COMPONENT ${redwg}
          DESTINATION libredwg-${PACKAGE_VERSION})
else()
  include(GNUInstallDirs)
  install(TARGETS ${redwg} PUBLIC_HEADER
          DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
  if(NOT LIBREDWG_LIBONLY)
    install(TARGETS ${executables_TARGETS}
            DESTINATION "${CMAKE_INSTALL_BINDIR}")
  endif()
  if (USE_PLUGINS)
    # beneath libredwg
    install(TARGETS ${plugins_TARGETS}
            LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
            RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
  endif()
endif()
install(TARGETS RUNTIME)

if(WIN32)
  add_custom_target(dist
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/README README
    COMMAND zip libredwg-${PACKAGE_VERSION}.zip dwg*.exe dxf*.exe *.lib *.dll
                README doc/LibreDWG.pdf
    DEPENDS ${redwg})
endif()
