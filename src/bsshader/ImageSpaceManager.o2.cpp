// Functions of bsshader/ImageSpaceManager in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include <math.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstring>
#include "shared/RenderTargetManager.h"
#include "shared/ShaderMacro.h"
#include "shared/BSShader.h"
#include "shared/ImageSpaceEffectParam.h"
#include "fields/BSImagespaceShaderCopyScaleBias.h"
#include "fields/BSImagespaceShaderCopyVisAlpha.h"
#include "types/BSImagespaceShader.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSShaderProperty.h"
#include "types/BSLight.h"
#include "types/BSRenderPass.h"
#include "types/BSImagespaceShaderLocalMap.h"
#include "types/BSImagespaceShaderMap.h"
#include "types/BSImagespaceShaderModMenuEffect.h"
#include "types/BSImagespaceShaderModMenuGlowComposite.h"
#include "types/BSImagespaceShaderMotionBlur.h"
#include "types/BSImagespaceShaderPipboyScreen.h"
#include "types/BSImagespaceShaderRainSplash.h"
#include "types/BSImagespaceShaderRainSplashDraw.h"
#include "types/BSImagespaceShaderRainSplashUpdate.h"
#include "types/BSImagespaceShaderRefraction.h"
#include "types/BSImagespaceShaderSAOCameraAndMipsZCS.h"
#include "types/BSImagespaceShaderSAOCameraZ.h"
#include "types/BSImagespaceShaderSAOCameraZCS.h"
#include "types/BSImagespaceShaderSAOMinify.h"
#include "types/BSImagespaceShaderSAOMinifyCS.h"
#include "types/BSImagespaceShaderSAOMipsZCS.h"
#include "types/BSImagespaceShaderSunbeams.h"
#include "types/BSImagespaceShaderUpsampleDynamicResolution.h"
#include "shared/NiColorA.h"
#include "types/BSImagespaceShaderVatsTarget.h"
#include "types/ImageSpaceLUTData.h"
#include "enums/BSGraphics.h"

// @f4 0x142803280  bsshader/shaders/BSImagespaceShaderHUDGlass.h:223
namespace ns_BSImagespaceShaderHUDGlassCopy_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY" entry.  src: STRING "COPY"
Descriptor* BSImagespaceShaderHUDGlassCopy_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "COPY";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHUDGlassCopy_GetImagespaceFXMacros

// @f4 0x1428032b0  bsshader/shaders/BSImagespaceShaderHUDGlass.h:68
namespace ns_BSImagespaceShaderHUDGlassDropShadow_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DROPSHADOW" entry.  src: STRING "DROPSHADOW"
Descriptor* BSImagespaceShaderHUDGlassDropShadow_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "DROPSHADOW";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHUDGlassDropShadow_GetImagespaceFXMacros

// @f4 0x1428032e0  bsshader/shaders/BSImagespaceShaderHUDGlass.h:147
namespace ns_BSImagespaceShaderHUDGlassMarkers_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MARKERS" entry.  src: STRING "MARKERS"
Descriptor* BSImagespaceShaderHUDGlassMarkers_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "MARKERS";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderHUDGlassMarkers_GetImagespaceFXMacros

// @f4 0x142803310  bsshader/shaders/BSImagespaceShaderLocalMap.h:46
void* BSImagespaceShaderLocalMap_GetImagespaceFXMacros(BSImagespaceShaderLocalMap* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803320  bsshader/shaders/BSImagespaceShaderLocalMap.h:75
namespace ns_BSImagespaceShaderLocalMapCompanion_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SINGLE_CHANNEL" entry.  src: STRING "SINGLE_CHANNEL"
Descriptor* BSImagespaceShaderLocalMapCompanion_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "SINGLE_CHANNEL";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderLocalMapCompanion_GetImagespaceFXMacros

// @f4 0x142803350  bsshader/shaders/BSImagespaceShaderMap.h:45
void* BSImagespaceShaderMap_GetImagespaceFXMacros(BSImagespaceShaderMap* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803360  bsshader/shaders/bsimagespaceshadermodmenu.h:53
void* BSImagespaceShaderModMenuEffect_GetImagespaceFXMacros(BSImagespaceShaderModMenuEffect* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803370  bsshader/shaders/bsimagespaceshadermodmenu.h:86
void* BSImagespaceShaderModMenuGlowComposite_GetImagespaceFXMacros(BSImagespaceShaderModMenuGlowComposite* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803380  bsshader/shaders/BSImagespaceShaderMotionBlur.h:49
void* BSImagespaceShaderMotionBlur_GetImagespaceFXMacros(BSImagespaceShaderMotionBlur* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803390  bsshader/shaders/bsimagespaceshadernoise.h:108
namespace ns_BSImagespaceShaderNoiseNormalmap_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NORMALMAP" entry.  src: STRING "NORMALMAP"
Descriptor* BSImagespaceShaderNoiseNormalmap_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "NORMALMAP";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNoiseNormalmap_GetImagespaceFXMacros

// @f4 0x1428033c0  bsshader/shaders/bsimagespaceshadernoise.h:67
namespace ns_BSImagespaceShaderNoiseScrollAndBlend_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SCROLL_AND_BLEND" entry.  src: STRING "SCROLL_AND_BLEND"
Descriptor* BSImagespaceShaderNoiseScrollAndBlend_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "SCROLL_AND_BLEND";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNoiseScrollAndBlend_GetImagespaceFXMacros

// @f4 0x1428033f0  bsshader/shaders/bsimagespaceshaderblur.h:500
namespace ns_BSImagespaceShaderNonHDRBlur11_GetImagespaceFXMacros {
struct Table;
extern const Table str_11;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur11_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_11;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur11_GetImagespaceFXMacros

// @f4 0x142803420  bsshader/shaders/bsimagespaceshaderblur.h:544
namespace ns_BSImagespaceShaderNonHDRBlur13_GetImagespaceFXMacros {
struct Table;
extern const Table str_13;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur13_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_13;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur13_GetImagespaceFXMacros

// @f4 0x142803450  bsshader/shaders/bsimagespaceshaderblur.h:590
namespace ns_BSImagespaceShaderNonHDRBlur15_GetImagespaceFXMacros {
struct Table;
extern const Table str_15;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur15_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_15;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur15_GetImagespaceFXMacros

// @f4 0x142803480  bsshader/shaders/bsimagespaceshaderblur.h:343
namespace ns_BSImagespaceShaderNonHDRBlur3_GetImagespaceFXMacros {
struct Table;
extern const Table str_3;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur3_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_3;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur3_GetImagespaceFXMacros

// @f4 0x1428034b0  bsshader/shaders/bsimagespaceshaderblur.h:380
namespace ns_BSImagespaceShaderNonHDRBlur5_GetImagespaceFXMacros {
struct Table;
extern const Table str_5;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur5_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_5;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur5_GetImagespaceFXMacros

// @f4 0x1428034e0  bsshader/shaders/bsimagespaceshaderblur.h:418
namespace ns_BSImagespaceShaderNonHDRBlur7_GetImagespaceFXMacros {
struct Table;
extern const Table str_7;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur7_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_7;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur7_GetImagespaceFXMacros

// @f4 0x142803510  bsshader/shaders/bsimagespaceshaderblur.h:458
namespace ns_BSImagespaceShaderNonHDRBlur9_GetImagespaceFXMacros {
struct Table;
extern const Table str_9;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur9_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXTAP";
    apMacros->table = &str_9;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderNonHDRBlur9_GetImagespaceFXMacros

// @f4 0x142803540  bsshader/shaders/BSImagespaceShaderPipboyScreen.h:53
void* BSImagespaceShaderPipboyScreen_GetImagespaceFXMacros(BSImagespaceShaderPipboyScreen* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803550  bsshader/shaders/BSImagespaceShaderRadialBlur.h:48
namespace ns_BSImagespaceShaderRadialBlur_GetImagespaceFXMacros {
struct Table;
extern const Table str_2;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* BSImagespaceShaderRadialBlur_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "NUM_STEPS";
    apMacros->table = &str_2;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderRadialBlur_GetImagespaceFXMacros

// @f4 0x142803580  bsshader/shaders/BSImagespaceShaderRadialBlur.h:102
namespace ns_BSImagespaceShaderRadialBlurHigh_GetImagespaceFXMacros {
struct Table;
extern const Table str_10;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* BSImagespaceShaderRadialBlurHigh_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "NUM_STEPS";
    apMacros->table = &str_10;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderRadialBlurHigh_GetImagespaceFXMacros

// @f4 0x1428035b0  bsshader/shaders/BSImagespaceShaderRadialBlur.h:75
namespace ns_BSImagespaceShaderRadialBlurMedium_GetImagespaceFXMacros {
struct Table;
extern const Table str_6;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* BSImagespaceShaderRadialBlurMedium_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "NUM_STEPS";
    apMacros->table = &str_6;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderRadialBlurMedium_GetImagespaceFXMacros

// @f4 0x1428035e0  bsshader/shaders/BSImagespaceShaderRainSplash.h:78
void* BSImagespaceShaderRainSplash_GetImagespaceFXMacros(BSImagespaceShaderRainSplash* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x1428035f0  bsshader/shaders/BSImagespaceShaderRainSplash.h:167
void* BSImagespaceShaderRainSplashDraw_GetImagespaceFXMacros(BSImagespaceShaderRainSplashDraw* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803600  bsshader/shaders/BSImagespaceShaderRainSplash.h:106
void* BSImagespaceShaderRainSplashUpdate_GetImagespaceFXMacros(BSImagespaceShaderRainSplashUpdate* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803610  bsshader/shaders/BSImagespaceShaderRefraction.h:49
void* BSImagespaceShaderRefraction_GetImagespaceFXMacros(BSImagespaceShaderRefraction* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803620  bsshader/shaders/bsimagespaceshadersaoblur.h:46
namespace ns_BSImagespaceShaderSAOBlurH_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "AXIS_H" entry.  src: STRING "AXIS_H"
Descriptor* BSImagespaceShaderSAOBlurH_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "AXIS_H";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderSAOBlurH_GetImagespaceFXMacros

// @f4 0x142803650  bsshader/shaders/bsimagespaceshadersaoblurcs.h:47
namespace ns_BSImagespaceShaderSAOBlurHCS_GetImagespaceFXMacros {
extern const char str_AXIS_H[];
extern const char str_empty[];
extern const char str_GRID_SIZE[];
extern const char str_972[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** apMacros) {
    apMacros[0] = str_AXIS_H;
    apMacros[1] = str_empty;
    apMacros[2] = str_GRID_SIZE;
    apMacros[3] = str_972;
    apMacros[4] = nullptr;
    apMacros[5] = nullptr;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderSAOBlurHCS_GetImagespaceFXMacros

// @f4 0x142803690  bsshader/shaders/bsimagespaceshadersaoblur.h:73
namespace ns_BSImagespaceShaderSAOBlurV_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "AXIS_V" entry.  src: STRING "AXIS_V"
Descriptor* BSImagespaceShaderSAOBlurV_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "AXIS_V";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderSAOBlurV_GetImagespaceFXMacros

// @f4 0x1428036c0  bsshader/shaders/bsimagespaceshadersaoblurcs.h:75
extern const char str_AXIS_V[];
extern const char str_empty[];
extern const char str_GRID_SIZE[];
extern const char str_552[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor(const void*, const char** fields) {
    fields[0] = str_AXIS_V;
    fields[1] = str_empty;
    fields[2] = str_GRID_SIZE;
    fields[3] = str_552;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}

// @f4 0x142803700  bsshader/shaders/bsimagespaceshadersaocamerazandmipscs.h:45
void* BSImagespaceShaderSAOCameraAndMipsZCS_GetImagespaceFXMacros(BSImagespaceShaderSAOCameraAndMipsZCS* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803710  bsshader/shaders/BSImagespaceShaderSAOCameraZ.h:46
void* BSImagespaceShaderSAOCameraZ_GetImagespaceFXMacros(BSImagespaceShaderSAOCameraZ* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803720  bsshader/shaders/BSImagespaceShaderSAOCameraZCS.h:44
void* BSImagespaceShaderSAOCameraZCS_GetImagespaceFXMacros(BSImagespaceShaderSAOCameraZCS* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803730  bsshader/shaders/BSImagespaceShaderSAOMinify.h:44
void* BSImagespaceShaderSAOMinify_GetImagespaceFXMacros(BSImagespaceShaderSAOMinify* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803740  bsshader/shaders/BSImagespaceShaderSAOMinifyCS.h:38
void* BSImagespaceShaderSAOMinifyCS_GetImagespaceFXMacros(BSImagespaceShaderSAOMinifyCS* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803750  bsshader/shaders/bsimagespaceshadersaomipscs.h:44
void* BSImagespaceShaderSAOMipsZCS_GetImagespaceFXMacros(BSImagespaceShaderSAOMipsZCS* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803760  bsshader/shaders/BSImagespaceShaderSAORawAO.h:59
namespace ns_BSImagespaceShaderSAORawAO_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MOTION_VECTORS" entry.  src: STRING "MOTION_VECTORS"
Descriptor* BSImagespaceShaderSAORawAO_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "MOTION_VECTORS";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderSAORawAO_GetImagespaceFXMacros

// @f4 0x142803790  bsshader/shaders/BSImagespaceShaderSAORawAOCS.h:57
namespace ns_BSImagespaceShaderSAORawAOCS_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MOTION_VECTORS" entry.  src: STRING "MOTION_VECTORS"
Descriptor* BSImagespaceShaderSAORawAOCS_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "MOTION_VECTORS";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderSAORawAOCS_GetImagespaceFXMacros

// @f4 0x1428037c0  bsshader/shaders/BSImagespaceShaderSAORawAOEditor.h:52
namespace ns_BSImagespaceShaderSAORawAOEditor_GetImagespaceFXMacros {
struct ShaderMacroTable {
    ShaderMacro entries[3];
};

extern const char str_MOTION_VECTORS[];   // "MOTION_VECTORS"
extern const char str_empty[];   // ""
extern const char str_EDITOR[];   // "EDITOR"

struct BSImagespaceShaderSAORawAOEditor {
    ShaderMacroTable GetImagespaceFXMacros();
};

ShaderMacroTable BSImagespaceShaderSAORawAOEditor::GetImagespaceFXMacros()
{
    ShaderMacroTable defines = { {
        ShaderMacro(str_MOTION_VECTORS, str_empty),
        ShaderMacro(str_EDITOR, str_empty),
        ShaderMacro(0, 0)
    } };
    return defines;
}
}   // namespace ns_BSImagespaceShaderSAORawAOEditor_GetImagespaceFXMacros

// @f4 0x142803800  bsshader/shaders/bsimagespaceshadersslrblur.h:133
namespace ns_BSImagespaceShaderSSLRBlurH_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HORIZONTAL" entry.  src: STRING "HORIZONTAL"
Descriptor* BSImagespaceShaderSSLRBlurH_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "HORIZONTAL";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderSSLRBlurH_GetImagespaceFXMacros

// @f4 0x142803830  bsshader/shaders/bsimagespaceshadersslrblur.h:212
namespace ns_BSImagespaceShaderSSLRBlurV_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VERTICAL" entry.  src: STRING "VERTICAL"
Descriptor* BSImagespaceShaderSSLRBlurV_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "VERTICAL";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderSSLRBlurV_GetImagespaceFXMacros

// @f4 0x142803860  bsshader/shaders/BSImagespaceShaderSunbeams.h:48
void* BSImagespaceShaderSunbeams_GetImagespaceFXMacros(BSImagespaceShaderSunbeams* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803870  bsshader/shaders/BSImagespaceShaderTemporalAAPipboy.h:91
namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "POWERARMOR_PIPBOY" entry.  src: STRING "POWERARMOR_PIPBOY"
Descriptor* BSImagespaceShaderTemporalAAPowerArmorPipboy_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "POWERARMOR_PIPBOY";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderTemporalAAPowerArmorPipboy_GetImagespaceFXMacros

// @f4 0x1428038a0  bsshader/shaders/BSImagespaceShaderCopy.h:170
namespace ns_BSImagespaceShaderTextureMask_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MASK" entry.  src: STRING "MASK"
Descriptor* BSImagespaceShaderTextureMask_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "MASK";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderTextureMask_GetImagespaceFXMacros

// @f4 0x1428038d0  bsshader/shaders/BSImagespaceShaderUpsampleDynamicResolution.h:47
void* BSImagespaceShaderUpsampleDynamicResolution_GetImagespaceFXMacros(BSImagespaceShaderUpsampleDynamicResolution* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x1428038e0  bsshader/shaders/bsimagespaceshadervls.h:1414
namespace ns_BSImagespaceShaderVLSApplication_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "APPLICATION" entry.  src: STRING "APPLICATION"
Descriptor* BSImagespaceShaderVLSApplication_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "APPLICATION";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderVLSApplication_GetImagespaceFXMacros

// @f4 0x142803910  bsshader/shaders/bsimagespaceshadervls.h:1443
namespace ns_BSImagespaceShaderVLSComposite_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COMPOSITE" entry.  src: STRING "COMPOSITE"
Descriptor* BSImagespaceShaderVLSComposite_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "COMPOSITE";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderVLSComposite_GetImagespaceFXMacros

// @f4 0x142803940  bsshader/shaders/bsimagespaceshadervls.h:884
struct ShaderVariant
{
    const char* name;
    const char* options;
    const void* vertexShader;
    const void* pixelShader;
};

struct Shader;

ShaderVariant* BSImagespaceShaderVLSScatterAccum_GetImagespaceFXMacros(const Shader*, ShaderVariant* variant)
{
    variant->name = "VLS_SCATTER_ACCUM";
    variant->options = "";
    variant->vertexShader = 0;
    variant->pixelShader = 0;
    return variant;
}

// @f4 0x142803970  bsshader/shaders/bsimagespaceshadervls.h:71
namespace ns_BSImagespaceShaderVLSSliceCoord_GetImagespaceFXMacros {
struct BSImagespaceShaderVLSSliceCoord {
    char m_pad[1];
};
void* BSImagespaceShaderVLSSliceCoord_GetImagespaceFXMacros(BSImagespaceShaderVLSSliceCoord* self, void** apMacros) { apMacros[0] = 0; apMacros[1] = 0; return apMacros; }
}   // namespace ns_BSImagespaceShaderVLSSliceCoord_GetImagespaceFXMacros

// @f4 0x142803980  bsshader/shaders/bsimagespaceshadervls.h:175
namespace ns_BSImagespaceShaderVLSSliceInterp_GetImagespaceFXMacros {
struct ShaderDefines {
    const char* defineName;
    const char* defineValue;
    const char* terminatorName;
    const char* terminatorValue;
};

extern const char str_empty[];
extern const char str_SLICE_INTERP[];

struct BSImagespaceShaderVLSSliceInterp {
    ShaderDefines GetImagespaceFXMacros();
};

ShaderDefines BSImagespaceShaderVLSSliceInterp::GetImagespaceFXMacros()
{
    ShaderDefines defines = {
        str_SLICE_INTERP, str_empty, 0, 0
    };
    return defines;
}
}   // namespace ns_BSImagespaceShaderVLSSliceInterp_GetImagespaceFXMacros

// @f4 0x1428039b0  bsshader/shaders/bsimagespaceshadervls.h:683
namespace ns_BSImagespaceShaderVLSSliceScatterInterp_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VLS_SLICE_SCATTER_INTERP" entry.  src: STRING "VLS_SLICE_SCATTER_INTERP"
Descriptor* BSImagespaceShaderVLSSliceScatterInterp_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "VLS_SLICE_SCATTER_INTERP";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderVLSSliceScatterInterp_GetImagespaceFXMacros

// @f4 0x1428039e0  bsshader/shaders/bsimagespaceshadervls.h:388
namespace ns_BSImagespaceShaderVLSSliceScatterRay_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VLS_SLICE_SCATTER_RAY" entry.  src: STRING "VLS_SLICE_SCATTER_RAY"
Descriptor* BSImagespaceShaderVLSSliceScatterRay_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "VLS_SLICE_SCATTER_RAY";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderVLSSliceScatterRay_GetImagespaceFXMacros

// @f4 0x142803a10  bsshader/shaders/bsimagespaceshadervls.h:275
namespace ns_BSImagespaceShaderVLSSliceStencil_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SLICE_STENCIL" entry.  src: STRING "SLICE_STENCIL"
Descriptor* BSImagespaceShaderVLSSliceStencil_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "SLICE_STENCIL";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderVLSSliceStencil_GetImagespaceFXMacros

// @f4 0x142803a40  bsshader/shaders/bsimagespaceshadervls.h:1318
namespace ns_BSImagespaceShaderVLSSpotLight_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VLS_LIGHT" entry.  src: STRING "VLS_LIGHT"
Descriptor* BSImagespaceShaderVLSSpotLight_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "VLS_LIGHT";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderVLSSpotLight_GetImagespaceFXMacros

// @f4 0x142803a70  bsshader/shaders/BSImagespaceShaderVatsTarget.h:89
void* BSImagespaceShaderVatsTarget_GetImagespaceFXMacros(BSImagespaceShaderVatsTarget* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }

// @f4 0x142803a80  bsshader/shaders/BSImagespaceShaderVatsTarget.h:57
namespace ns_BSImagespaceShaderVatsTargetDebug_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VATS_DEBUG_COLOR" entry.  src: STRING "VATS_DEBUG_COLOR"
Descriptor* BSImagespaceShaderVatsTargetDebug_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "VATS_DEBUG_COLOR";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderVatsTargetDebug_GetImagespaceFXMacros

// @f4 0x142803ab0  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:225
namespace ns_BSImagespaceShaderWaterBlendHeightmaps_GetImagespaceFXMacros {
struct ShaderTechnique
{
    const char* name;
    const char* defines;
    const char* vertexEntry;
    const char* pixelEntry;
};

struct BSImagespaceShaderWaterBlendHeightmaps
{
    ShaderTechnique GetImagespaceFXMacros() const;
};

ShaderTechnique BSImagespaceShaderWaterBlendHeightmaps::GetImagespaceFXMacros() const
{
    ShaderTechnique technique = { "BLEND_HEIGHTMAPS", "", 0, 0 };
    return technique;
}
}   // namespace ns_BSImagespaceShaderWaterBlendHeightmaps_GetImagespaceFXMacros

// @f4 0x142803ae0  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:57
namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "CLEAR_SIMULATION" entry.  src: STRING "CLEAR_SIMULATION"
Descriptor* BSImagespaceShaderWaterDisplacementClearSimulation_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "CLEAR_SIMULATION";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementClearSimulation_GetImagespaceFXMacros

// @f4 0x142803b10  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:285
namespace ns_BSImagespaceShaderWaterDisplacementNormals_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NORMALS" entry.  src: STRING "NORMALS"
Descriptor* BSImagespaceShaderWaterDisplacementNormals_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "NORMALS";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementNormals_GetImagespaceFXMacros

// @f4 0x142803b40  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:134
namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "RIPPLE_MAKER_RAIN" entry.  src: STRING "RIPPLE_MAKER_RAIN"
Descriptor* BSImagespaceShaderWaterDisplacementRainRipple_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "RIPPLE_MAKER_RAIN";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementRainRipple_GetImagespaceFXMacros

// @f4 0x142803b70  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:87
namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXCOORD_OFFSET" entry.  src: STRING "TEXCOORD_OFFSET"
Descriptor* BSImagespaceShaderWaterDisplacementTexOffset_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "TEXCOORD_OFFSET";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementTexOffset_GetImagespaceFXMacros

// @f4 0x142803ba0  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:112
namespace ns_BSImagespaceShaderWaterDisplacementWadingRipple_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "RIPPLE_MAKER_WADING" entry.  src: STRING "RIPPLE_MAKER_WADING"
Descriptor* BSImagespaceShaderWaterDisplacementWadingRipple_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "RIPPLE_MAKER_WADING";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterDisplacementWadingRipple_GetImagespaceFXMacros

// @f4 0x142803bd0  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:194
namespace ns_BSImagespaceShaderWaterRainHeightmap_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HEIGHTMAP_RAIN" entry.  src: STRING "HEIGHTMAP_RAIN"
Descriptor* BSImagespaceShaderWaterRainHeightmap_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "HEIGHTMAP_RAIN";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterRainHeightmap_GetImagespaceFXMacros

// @f4 0x142803c00  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:255
namespace ns_BSImagespaceShaderWaterSmoothHeightmap_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HEIGHTMAP_SMOOTH" entry.  src: STRING "HEIGHTMAP_SMOOTH"
Descriptor* BSImagespaceShaderWaterSmoothHeightmap_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "HEIGHTMAP_SMOOTH";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterSmoothHeightmap_GetImagespaceFXMacros

// @f4 0x142803c30  bsshader/shaders/bsimagespaceshaderwaterdisplacement.h:164
namespace ns_BSImagespaceShaderWaterWadingHeightmap_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HEIGHTMAP_WADING" entry.  src: STRING "HEIGHTMAP_WADING"
Descriptor* BSImagespaceShaderWaterWadingHeightmap_GetImagespaceFXMacros(Describer* describer, Descriptor* apMacros)
{
    apMacros->name = "HEIGHTMAP_WADING";
    apMacros->table = &str_empty;
    apMacros->first = 0;
    apMacros->second = 0;
    return apMacros;
}
}   // namespace ns_BSImagespaceShaderWaterWadingHeightmap_GetImagespaceFXMacros

// @f4 0x142803c60  bsshader/ImageSpaceManager.h:510
struct ImageSpaceManager {
    char pad00[0x130];
    char inlineData[0x70];  // 130
    ImageSpaceLUTData* pOverrideLUTData;             // 1A0
    void* GetLUTData();
};

// The data pointer at +0x1a0, or the inline storage at +0x130 when it is null.
void* ImageSpaceManager::GetLUTData()
{
    void* data = pOverrideLUTData;
    if (!data) {
        data = inlineData;
    }
    return data;
}

// @f4 0x142803c80  bsgraphics/win32/BSGraphicsRenderer.inl:1574
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_PixelShader {
// The lookup result.  src: reasoned name
struct ConstantGroup {
    void* source;   // +0x00
    void* value;    // +0x08
};

// The per-thread context objects, at TLS offsets 0xB18 and 0xB20.  src: reasoned name
extern "C" __declspec(thread) void* BSGraphics_pContext;
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The context's virtual table; slot 0x70 builds a value.  src: reasoned name
struct ContextVtable {
    void* unknown00[0x0E];
    void (*build)(void* self, void* source, uint32_t first, uint32_t second,
                  uint32_t reserved, void** out);  // +0x70
};

// The value the context writes; the first word is what the caller keeps.
// src: reasoned name
struct ValueSlot {
    void* value;   // +0x00
    void* unused;  // +0x08
};

struct Context {
    ContextVtable* vtable;  // +0x00
};

// Initialises the request's base part.  src: reasoned name
extern "C" void BSGraphics_CheckCurrentThread(void* self);

// Looks the request up in the thread's context.  src: reasoned name
extern "C" ConstantGroup* BSGraphics_Context_GetConstantBuffer_PixelShader(void* context, void* key, uint32_t flags);

// Resolves the request and fills in the value the context builds for it.
// src: reasoned name
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(void* self, void* apShader, uint32_t aeLevel)
{
    BSGraphics_CheckCurrentThread(self);

    ConstantGroup* result = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, apShader, aeLevel);

    if (result->source != NULL)
    {
        Context* context = static_cast<Context*>(BSGraphics_pContext);
        ValueSlot mappedData;
        context->vtable->build(context, result->source, 0, 4, 0, &mappedData.value);
        result->value = mappedData.value;
    }

    return result;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_PixelShader

// @f4 0x142803d20  bsgraphics/win32/BSGraphicsRenderer.inl:1507
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_VertexShader {
struct ConstantGroup;
struct Localm18;
class ID3D11DeviceContext;

struct ConstantGroup
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
ConstantGroup* BSGraphics_Context_GetConstantBuffer_VertexShader(unsigned __int64, unsigned __int64, unsigned int);

ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void*, unsigned __int64 apShader, unsigned int aeLevel)
{
	Localm18 mappedData;
	BSGraphics_CheckCurrentThread();
	ConstantGroup* vertexShader = BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, apShader, (unsigned int)aeLevel);
	unsigned __int64 v0 = vertexShader->u0;
	if (v0)
	{
	BSGraphics_pContext->Map(v0, 0, 4, 0, &mappedData);
	vertexShader->u8 = mappedData.u0;
	}
	return vertexShader;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_VertexShader

// @f4 0x142803e60  bsshader/ImageSpaceEffect.h:73
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int ImageSpaceEffect_IsActive(UnkObject* self) {
    return self->unk08;
}

// @f4 0x142803e70  bsshader/shaders/BSImagespaceShader.h:71
namespace ns_BSImagespaceShader_PostRender {
class BSImagespaceShaderVatsTargetDebug;

void BSImagespaceShader_PostRender(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace ns_BSImagespaceShader_PostRender

// @f4 0x142803e80  bsshader/shaders/BSImagespaceShaderAlphaBlend.h:96
class BSImagespaceShaderAlphaBlend;

void BSImagespaceShaderAlphaBlend_PostRender(BSImagespaceShaderAlphaBlend*)
{
}

// @f4 0x142803e90  bsshader/shaders/BSImagespaceShaderMap.h:55
namespace ns_BSImagespaceShaderMap_PostRender {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
struct BSImagespaceShaderMap
{
    void PostRender();
};

// src: PC_PDB_2019 0x142803e90
void BSImagespaceShaderMap::PostRender()
{
    BSGraphicsRendererShadowState* shadowState;
    if (BSGraphics_pCurContext != nullptr)
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace ns_BSImagespaceShaderMap_PostRender

// @f4 0x142803ee0  bsshader/shaders/bsimagespaceshadernoise.h:120
namespace ns_BSImagespaceShaderNoiseNormalmap_PostRender {
class BSImagespaceShaderNoiseNormalmap;
extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
void BSImagespaceShaderNoiseNormalmap_PostRender(BSImagespaceShaderNoiseNormalmap* thisPtr)
{
    BSGraphicsRendererShadowState* shadowState;
    if (BSGraphics_pCurContext != nullptr)
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace ns_BSImagespaceShaderNoiseNormalmap_PostRender

// @f4 0x142803f30  bsshader/shaders/bsimagespaceshadernoise.h:79
namespace ns_BSImagespaceShaderNoiseScrollAndBlend_PostRender {
struct ShaderSamplerState {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext {
    char unknown[0x1b70];
    ShaderSamplerState samplerState;
};

extern __declspec(thread) ShaderRenderContext* BSGraphics_pCurContext;
extern ShaderRenderContext* BSGraphics_pDefaultContext;

struct BSImagespaceShaderNoiseScrollAndBlend {
    void PostRender();
};

void BSImagespaceShaderNoiseScrollAndBlend::PostRender()
{
    ShaderRenderContext* local = BSGraphics_pCurContext;
    ShaderSamplerState& state = local ? local->samplerState : BSGraphics_pDefaultContext->samplerState;
    state.SetSamplerMode(1);
}
}   // namespace ns_BSImagespaceShaderNoiseScrollAndBlend_PostRender

// @f4 0x142803f80  bsshader/shaders/BSImagespaceShader.h:70
namespace ns_BSImagespaceShader_PreRender {
class BSImagespaceShaderVatsTargetDebug;

void BSImagespaceShader_PreRender(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace ns_BSImagespaceShader_PreRender

// @f4 0x142803f90  bsshader/shaders/BSImagespaceShaderAlphaBlend.h:93
class BSImagespaceShaderAlphaBlend;

void BSImagespaceShaderAlphaBlend_PreRender(BSImagespaceShaderAlphaBlend*)
{
}

// @f4 0x142803fa0  bsshader/shaders/BSImagespaceShaderCopy.h:115
namespace ns_BSImagespaceShaderCopyScaleBias_PreRender {
class BSImagespaceShaderCopyScaleBias;
extern "C" void ImageSpaceTexture_SetClampMode(void* rcx, uint32_t edx);

void BSImagespaceShaderCopyScaleBias_PreRender(BSImagespaceShaderCopyScaleBias* rcx) {
    void* ptr_160 = *(void* *)&((fields::BSImagespaceShaderCopyScaleBias *)rcx)->pTextures_m_pBase;
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    ImageSpaceTexture_SetClampMode(ptr_8, edx);
}
}   // namespace ns_BSImagespaceShaderCopyScaleBias_PreRender

// @f4 0x142803fc0  bsshader/shaders/BSImagespaceShaderCopy.h:146
extern "C" void ImageSpaceTexture_SetClampMode(void* rcx, uint32_t edx);

void BSImagespaceShaderCopyVisAlpha_PreRender(void* rcx) {
    void* ptr_160 = *(void* *)&((fields::BSImagespaceShaderCopyVisAlpha *)rcx)->pTextures_m_pBase;
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    ImageSpaceTexture_SetClampMode(ptr_8, edx);
}

// @f4 0x142803fe0  bsshader/shaders/BSImagespaceShaderMap.h:51
namespace ns_BSImagespaceShaderMap_PreRender {
struct ShaderSamplerState {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext {
    char unknown[0x1b70];
    ShaderSamplerState samplerState;
};

extern __declspec(thread) ShaderRenderContext* BSGraphics_pCurContext;
extern ShaderRenderContext* BSGraphics_pDefaultContext;

struct BSImagespaceShaderMap {
    void PreRender();
};

void BSImagespaceShaderMap::PreRender()
{
    ShaderRenderContext* local = BSGraphics_pCurContext;
    ShaderSamplerState& state = local ? local->samplerState : BSGraphics_pDefaultContext->samplerState;
    state.SetSamplerMode(2);
}
}   // namespace ns_BSImagespaceShaderMap_PreRender

// @f4 0x142804030  bsshader/shaders/bsimagespaceshadernoise.h:116
namespace ns_BSImagespaceShaderNoiseNormalmap_PreRender {
struct ImageSpacePreRenderStateBlock
{
    uint32_t flags;
    char pad04[0xcc];
    uint32_t mode;
};

struct ImageSpacePreRenderContext
{
    char pad0000[0x1b70];
    ImageSpacePreRenderStateBlock state;
};

extern __declspec(thread) ImageSpacePreRenderContext* BSGraphics_pCurContext;
extern ImageSpacePreRenderContext* BSGraphics_pDefaultContext;


class BSImagespaceShaderNoiseNormalmap : public BSImagespaceShader
{
public:
    // src: PC_PDB_2019 0x142804030
    virtual void PreRender();
};

void BSImagespaceShaderNoiseNormalmap::PreRender()
{
    ImageSpacePreRenderContext* context = BSGraphics_pCurContext;
    ImageSpacePreRenderStateBlock* state;
    if (context)
        state = &context->state;
    else
        state = &BSGraphics_pDefaultContext->state;
    if (state->mode != 2) {
        state->flags |= 0x10;
        state->mode = 2;
    }
}
}   // namespace ns_BSImagespaceShaderNoiseNormalmap_PreRender

// @f4 0x142804080  bsshader/shaders/bsimagespaceshadernoise.h:75
namespace ns_BSImagespaceShaderNoiseScrollAndBlend_PreRender {
struct ImageSpaceStateBlock
{
    uint32_t dirtyFlags;
    char pad04[0xcc];
    uint32_t blendMode;
};

struct ImageSpaceContext
{
    char pad0000[0x1b70];
    ImageSpaceStateBlock state;
};

extern __declspec(thread) ImageSpaceContext* BSGraphics_pCurContext;
extern ImageSpaceContext* BSGraphics_pDefaultContext;


struct BSImagespaceShaderNoiseScrollAndBlend : BSImagespaceShader
{
    virtual void PreRender();
};

// src: PC_PDB_2019 0x142804080
void BSImagespaceShaderNoiseScrollAndBlend::PreRender()
{
    ImageSpaceContext* context = BSGraphics_pCurContext;
    ImageSpaceStateBlock* state;
    if (context)
        state = &context->state;
    else
        state = &BSGraphics_pDefaultContext->state;
    if (state->blendMode != 2) {
        state->dirtyFlags |= 0x10;
        state->blendMode = 2;
    }
}
}   // namespace ns_BSImagespaceShaderNoiseScrollAndBlend_PreRender

// @f4 0x1428040d0  bscore/BSTArray.inl:367
namespace ns_BSTArray_char_BSTArrayHeapAllocator_QAllocSize_ImageSpaceManager {
// Reader of a 32-bit field at offset 8 of the object in rcx.
class Object
{
public:
    int32_t unk00;
    int32_t unk04;
    int32_t value;
};

int32_t BSTArray_char_BSTArrayHeapAllocator_QAllocSize_ImageSpaceManager(Object *self)
{
    return self->value;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_QAllocSize_ImageSpaceManager

// @f4 0x1428040e0  bsshader/BSShadowLight.h:170
namespace ns_BSShadowLight_QClipPlanes {
// src: PC_PDB_2019 0x1428040e0

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    NiPlane& operator=(const NiPlane& other)
    {
        m_kNormal.x = other.m_kNormal.x;
        m_kNormal.y = other.m_kNormal.y;
        m_kNormal.z = other.m_kNormal.z;
        m_fConstant = other.m_fConstant;
        return *this;
    }
};

class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];      // 0x00
    unsigned int m_uiActivePlanes;     // 0x60
    unsigned int m_uiBasePlaneStates;  // 0x64
    unsigned int m_Pad[2];             // 0x68
};

struct ShadowMapData
{
    unsigned char pad_00[0x58];   // 0x00
    NiFrustumPlanes kPlanes;      // 0x58
    unsigned char pad_c8[0x28];   // 0xc8
};

class BSShadowLight
{
public:
    void QClipPlanes(unsigned int auiMapIndex, NiFrustumPlanes& akPlanes) const;

    unsigned char pad_00[0x198];     // 0x000
    ShadowMapData* m_pShadowMapData; // 0x198
};

void BSShadowLight::QClipPlanes(unsigned int auiMapIndex, NiFrustumPlanes& akPlanes) const
{
    akPlanes = m_pShadowMapData[auiMapIndex].kPlanes;
}
}   // namespace ns_BSShadowLight_QClipPlanes

// @f4 0x142804230  bsshader/BSLight.h:453
float BSLight_QCosSpotlightAngle(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}

// @f4 0x142804240  gamebryo/corelibs/nimain/NiColor.h:186
void* NiColor_QFloatPtr(void* self) {
    return self;
}

// @f4 0x142804250  bsshader/BSShadowFrustumLight.h:62
struct BSShadowFrustumLight {
    char pad00[0x200];
    uint32_t fNearClip;   // 200
    uint32_t fFarClip;  // 204
    void QNearAndFarClip(uint32_t* width, uint32_t* height);
};

// Reads the two values at +0x200 and +0x204.
void BSShadowFrustumLight::QNearAndFarClip(uint32_t* width, uint32_t* height)
{
    *width = fNearClip;
    *height = fFarClip;
}

// @f4 0x142804270  bsshader/ImageSpaceManager.h:555
// Stand-in for the object whose pointer field at +0x28 is handed back.
struct SlotRef28 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* ptr28;    // +0x28
};

void* ImageSpaceManager_QScreenTriShape(SlotRef28* self)
{
    return self->ptr28;
}

// @f4 0x142804280  gamebryo/corelibs/nimain/NiTArray.inl:362
struct EntryArray
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x2];
    uint16_t count;
    uint16_t unknown014;
};

void NiTArray_ImageSpaceEffect_NiTMallocInterface_ImageSpaceEffect_RemoveAll(EntryArray* object)
{
    for (uint16_t index = 0; index < object->count; ++index)
    {
        object->entries[index] = 0;
    }
    object->count = 0;
    object->unknown014 = 0;
}

// @f4 0x1428042b0  bsshader/shaders/BSImagespaceShaderCopy.h:465
namespace ns_BSImagespaceShaderCopyShadowMapToArray_Render {
struct RenderPipeline;
struct RenderGeometry;
class BSImagespaceShader;
struct RenderPass {
    unsigned char state[0x60];
};

struct RenderState {
    uint32_t dirty;
    unsigned char gap04[0x10];
    uint32_t dirtyResources;
    uint32_t dirtySamplers;
    unsigned char gap1c[0xc];
    bool resourcesApplied;
    unsigned char gap29[0x7f];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t stencilWriteMask;
    uint32_t stencilReadMask;
    unsigned char gapB8[0x2a8];
    uint32_t samplerFilter[2];
    unsigned char gap368[0x38];
    uint32_t samplerAddressMode[2];
    unsigned char gap3a8[0x38];
    void* texture;

    void SetSampler(unsigned slot, unsigned filter, unsigned addressing) {
        const unsigned bit = 1u << slot;
        if (samplerFilter[slot] != filter) {
            dirtySamplers |= bit;
            samplerFilter[slot] = filter;
        }
        if (samplerAddressMode[slot] != addressing) {
            dirtySamplers |= bit;
            samplerAddressMode[slot] = addressing;
        }
    }

    void SetDepthMode(unsigned mode) {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }

    void SetStencilMode(unsigned mode, unsigned readMask) {
        if (stencilMode != mode || stencilReadMask != readMask) {
            dirty |= 4;
            stencilMode = mode;
            stencilReadMask = readMask;
        }
    }

    void ClearTexture() {
        if (texture) {
            dirtyResources |= 1;
            dirty |= 1;
            texture = 0;
            resourcesApplied = false;
        }
    }
};

struct RenderContext {
    unsigned char context[0x1b70];
    RenderState state;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern RenderPipeline BSGraphics_gRenderTargetManager;

void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(RenderPipeline*, unsigned, unsigned);
unsigned BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(RenderPipeline*);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderPipeline*, unsigned, unsigned, unsigned, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderPipeline*);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderPipeline*, unsigned, int, unsigned);
void BSRenderPass_ctor_BSShader(RenderPass*, BSImagespaceShader*, void*, RenderGeometry*, unsigned, bool, void*);
void BSBatchRenderer_RenderPassImmediately(RenderPass*, unsigned, unsigned);
void BSRenderPass_dtor(RenderPass*);

static RenderState& ActiveState()
{
    RenderContext* context = BSGraphics_pCurContext;
    return context ? context->state : BSGraphics_pDefaultContext->state;
}

struct ShadowArrayDestination {
    unsigned char setup[0x88];
    unsigned slice;
};

class CopyShadowMapEffect {
public:
    void CopyShadowMapToArray(RenderGeometry*, const ShadowArrayDestination*);
};

struct CopyShadowMapShaderView {
    unsigned char shader[0x118];
    CopyShadowMapEffect effect;
};

// src: RTTI (BSImagespaceShaderCopyShadowMapToArray), selected slice and render-state bindings.
void CopyShadowMapEffect::CopyShadowMapToArray(RenderGeometry* apGeometry,
                                       const ShadowArrayDestination* apParam)
{
    BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 5);
    ActiveState().SetSampler(0, 0, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, BSGraphics::SRTM_NO_CLEAR);
    unsigned slice = 0;
    if (apParam)
        slice = apParam->slice;
    const unsigned target = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, target, BSGraphics::SRTM_INIT, slice, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    ActiveState().SetDepthMode(2);
    ActiveState().SetStencilMode(0, 255);

    CopyShadowMapShaderView* owner = reinterpret_cast<CopyShadowMapShaderView*>(
        reinterpret_cast<unsigned char*>(this) - offsetof(CopyShadowMapShaderView, effect));
    RenderPass pass;
    BSRenderPass_ctor_BSShader(&pass, reinterpret_cast<BSImagespaceShader*>(owner), 0, apGeometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, 0);
    ActiveState().ClearTexture();
    ActiveState().SetDepthMode(3);
    ActiveState().SetStencilMode(0, 255);
    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShaderCopyShadowMapToArray_Render

// @f4 0x142804530  bsshader/shaders/BSImagespaceShaderCopy.h:307
namespace ns_BSImagespaceShaderCopyStencil_Render {
struct RenderPipeline;
struct RenderGeometry;
class BSImagespaceShader;
struct RenderPass {
    unsigned char state[0x60];
};

struct RenderState {
    uint32_t dirty;
    unsigned char gap04[0x10];
    uint32_t dirtyResources;
    uint32_t dirtySamplers;
    unsigned char gap1c[0xd];
    bool resourcesApplied;
    unsigned char gap2a[0x7e];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t stencilWriteMask;
    uint32_t stencilReadMask;
    unsigned char gapB8[0x2a8];
    uint32_t samplerFilter[2];
    unsigned char gap368[0x38];
    uint32_t samplerAddressMode[2];
    unsigned char gap3a8[0x40];
    void* texture;

    void SetSampler(unsigned slot, unsigned filter, unsigned addressing) {
        const unsigned bit = 1u << slot;
        if (samplerFilter[slot] != filter) {
            dirtySamplers |= bit;
            samplerFilter[slot] = filter;
        }
        if (samplerAddressMode[slot] != addressing) {
            dirtySamplers |= bit;
            samplerAddressMode[slot] = addressing;
        }
    }

    void SetDepthMode(unsigned mode) {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }

    void SetStencilMode(unsigned mode, unsigned readMask) {
        if (stencilMode != mode || stencilReadMask != readMask) {
            dirty |= 4;
            stencilMode = mode;
            stencilReadMask = readMask;
        }
    }

    void ClearTexture() {
        if (texture) {
            dirtyResources |= 2;
            dirty |= 1;
            texture = 0;
            resourcesApplied = false;
        }
    }
};

struct RenderContext {
    unsigned char context[0x1b70];
    RenderState state;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern RenderPipeline BSGraphics_gRenderTargetManager;

void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(RenderPipeline*, unsigned, unsigned, unsigned);
void BSGraphics_RenderTargetManager_SetTextureStencil(RenderPipeline*, unsigned, unsigned);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderPipeline*, unsigned, unsigned, unsigned, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderPipeline*);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderPipeline*, unsigned, int, unsigned);
void BSRenderPass_ctor_BSShader(RenderPass*, BSImagespaceShader*, void*, RenderGeometry*, unsigned, bool, void*);
void BSBatchRenderer_RenderPassImmediately(RenderPass*, unsigned, unsigned);
void BSRenderPass_dtor(RenderPass*);

static inline RenderState& ActiveState() {
    RenderContext* local = BSGraphics_pCurContext;
    return local ? local->state : BSGraphics_pDefaultContext->state;
}

class BSImagespaceShaderCopyStencil {
public:
    void BSImagespaceShaderCopyStencil_Render(RenderGeometry*);
};

struct CopyStencilShaderView {
    unsigned char shader[0x118];
    BSImagespaceShaderCopyStencil effect;
};

// src: RTTI (BSImagespaceShaderCopyStencil effect virtual function)
void BSImagespaceShaderCopyStencil::BSImagespaceShaderCopyStencil_Render(RenderGeometry* apGeometry) {
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 1, 0);
    BSGraphics_RenderTargetManager_SetTextureStencil(&BSGraphics_gRenderTargetManager, 1, 1);
    ActiveState().SetSampler(0, 0, 1);
    ActiveState().SetSampler(1, 0, 0);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    ActiveState().SetDepthMode(0);
    ActiveState().SetStencilMode(0, 255);

    CopyStencilShaderView* owner = reinterpret_cast<CopyStencilShaderView*>(
        this - offsetof(CopyStencilShaderView, effect));
    RenderPass pass;
    BSRenderPass_ctor_BSShader(&pass, reinterpret_cast<BSImagespaceShader*>(owner), 0, apGeometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, 0);
    ActiveState().ClearTexture();
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, BSGraphics::SRTM_NO_CLEAR);
    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShaderCopyStencil_Render

// @f4 0x142804750  bsshader/shaders/BSImagespaceShaderCopy.h:385
namespace ns_BSImagespaceShaderCopyWaterMask_Render {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xd];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x2a];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned char rasterBindings[0x360 - 0xb8];
    unsigned addressMode[16];
    unsigned filterMode[16];
    void* vertexViews[16];
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern void BSGraphics_RenderTargetManager_SetTextureStencil(void* self, unsigned int aStage, int aStencilTarget);
extern void BSGraphics_Renderer_SetClearColor(void* self, float r, float g, float b, float a);
extern void BSGraphics_Renderer_RestorePreviousClearColor(void* self);
extern char BSGraphics_gRenderer;
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* self);

struct BSTriShape;
struct ImageSpaceEffect {
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};
struct BSRenderPass {
    unsigned char passData[0x60];
    void BSRenderPass_ctor_BSShader(void* shader, void* property, BSTriShape* geometry, unsigned technique,
                       unsigned char numLights, void* lights);
    void BSRenderPass_dtor();
};
extern bool BSBatchRenderer_RenderPassImmediately(BSRenderPass* apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);

struct BSImagespaceShaderCopyWaterMask : BSShader, ImageSpaceEffect {
    void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x142804750
void BSImagespaceShaderCopyWaterMask::Render(BSTriShape* apGeometry, ImageSpaceEffectParam*)
{
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 1, false);
    BSGraphics_RenderTargetManager_SetTextureStencil(&BSGraphics_gRenderTargetManager, 1, 1);
    {
        RenderPassState& state = CurrentPassState();
        if (state.addressMode[0] != 0) {
            state.samplerDirty |= 1;
            state.addressMode[0] = 0;
        }
        if (state.filterMode[0] != 1) {
            state.samplerDirty |= 1;
            state.filterMode[0] = 1;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.addressMode[1] != 0) {
            state.samplerDirty |= 2;
            state.addressMode[1] = 0;
        }
        if (state.filterMode[1] != 0) {
            state.samplerDirty |= 2;
            state.filterMode[1] = 0;
        }
    }
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0, 0, 0, 0);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 30, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 0) {
            state.dirty |= 4;
            state.depthMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    BSRenderPass pass;
    pass.BSRenderPass_ctor_BSShader(this, 0, apGeometry, 0, 0, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, false);
    {
        RenderPassState& state = CurrentPassState();
        if (state.vertexViews[1]) {
            state.vertexViewsDirty |= 2;
            state.dirty |= 1;
            state.vertexViews[1] = 0;
            state.useTexture = false;
        }
    }
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_Renderer_RestorePreviousClearColor(&BSGraphics_gRenderer);
    pass.BSRenderPass_dtor();
}
}   // namespace ns_BSImagespaceShaderCopyWaterMask_Render

// @f4 0x1428049d0  bsshader/shaders/BSImagespaceShaderCopy.h:245
namespace ns_BSImagespaceShaderDownsampleDepth_Render {
// src: PC_PDB_2019 0x1428049d0



struct RenderTargetState
{
    unsigned int flags2;         // +0x00
    unsigned char pad04[0x14];
    unsigned int flags;          // +0x18
    unsigned char pad1c[0x8c];
    unsigned int mode;           // +0xa8
    unsigned char padac[0x2b4];
    unsigned int field360;       // +0x360
    unsigned char pad364[0x3c];
    unsigned int field3a0;       // +0x3a0
};


extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern RenderTargetState* BSGraphics_pDefaultContext;
extern "C" __declspec(thread) unsigned char BSGraphics_pCurContext[8];

void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargetManager*, int, int, int, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderTargetManager*);
void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(RenderTargetManager*, unsigned int, int);
void BSRenderPass_ctor_BSShader(BSRenderPass*, BSShader*, BSShaderProperty*, BSGeometry*, unsigned int, bool, BSLight**);
void BSRenderPass_dtor(BSRenderPass*);
bool BSBatchRenderer_RenderPassImmediately(BSRenderPass*, unsigned int, bool);

class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader
{
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam*);
};

void BSImagespaceShaderDownsampleDepth::Render(BSTriShape* apGeometry, ImageSpaceEffectParam*)
{
    BSRenderPass pass;
    BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 1);

    unsigned char* p = *(unsigned char**)BSGraphics_pCurContext;
    RenderTargetState* state;
    if (p)
        state = (RenderTargetState*)(p + 0x1b70);
    else
        state = (RenderTargetState*)((unsigned char*)BSGraphics_pDefaultContext + 0x1b70);
    if (state->field360) { state->flags |= 1; state->field360 = 0; }
    if (state->field3a0 != 1) { state->flags |= 1; state->field3a0 = 1; }

    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 2, BSGraphics::SRTM_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

    p = *(unsigned char**)BSGraphics_pCurContext;
    if (p)
        state = (RenderTargetState*)(p + 0x1b70);
    else
        state = (RenderTargetState*)((unsigned char*)BSGraphics_pDefaultContext + 0x1b70);
    if (state->mode != 2) { state->flags2 |= 4; state->mode = 2; }

    BSRenderPass_ctor_BSShader(&pass, (BSShader*)((unsigned char*)this - 0x118), 0, apGeometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, false);
    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShaderDownsampleDepth_Render

// @f4 0x142804b10  bsshader/shaders/BSImagespaceShaderFXAA.h:59
extern uint32_t BSGraphics_gState_uiBackBufferWidth;
extern uint32_t BSGraphics_gState_uiBackBufferHeight;

struct Unknown_Point2 {
    Unknown_Point2(float x, float y) : x(x), y(y) {}

    float x;
    float y;
};

class Unknown_Arg;
class Unknown_Target;

// A set of shader constants.
class Unknown_Constants {
public:
    void ImageSpaceShaderParam_SetPixelConstant_2(uint32_t index, float x, float y, float z, float w);

    uint64_t unk00;
};

struct Unknown_Pass {
    uint64_t unk00;
    Unknown_Target* unk08;
};

void ImageSpaceTexture_SetFilterMode(Unknown_Target* target, uint32_t value);

// The pass being set up; the class is not identified yet.
class Unknown {
public:
    void ImageSpaceEffect_SetTexture(uint32_t slot, Unknown_Target* target, uint32_t value);
    void BSImagespaceShader_Render(Unknown_Arg* arg, Unknown_Constants* constants);
    void BSImagespaceShaderFXAA_Render(Unknown_Arg* arg);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Unknown_Pass* unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    Unknown_Constants constants;
};

// Binds the targets, then sets the texel size and three scaled offsets from the screen size.
void Unknown::BSImagespaceShaderFXAA_Render(Unknown_Arg* arg)
{
    ImageSpaceTexture_SetFilterMode(unk48->unk08, 1);
    ImageSpaceEffect_SetTexture(2, unk48->unk08, 1);
    ImageSpaceEffect_SetTexture(3, unk48->unk08, 1);
    Unknown_Point2 size(static_cast<float>(BSGraphics_gState_uiBackBufferWidth), static_cast<float>(BSGraphics_gState_uiBackBufferHeight));
    float texelY = 1.0f / size.y;
    float texelX = 1.0f / size.x;
    constants.ImageSpaceShaderParam_SetPixelConstant_2(0, texelX, texelY, 0.0f, 0.0f);
    constants.ImageSpaceShaderParam_SetPixelConstant_2(1, texelX * -0.5f, texelY * -0.5f, texelX * 0.5f, texelY * 0.5f);
    constants.ImageSpaceShaderParam_SetPixelConstant_2(2, texelX * -2.0f, texelY * -2.0f, texelX * 2.0f, texelY * 2.0f);
    constants.ImageSpaceShaderParam_SetPixelConstant_2(3, texelX * 8.0f, texelY * 8.0f, texelX * -4.0f, texelY * -4.0f);
    BSImagespaceShader_Render(arg, &constants);
}

// @f4 0x142804cd0  bsshader/shaders/bsimagespaceshadersslrblur.h:121
namespace ns_BSImagespaceShaderSSLRBlurH_Render {
struct ShaderState;
struct ShaderArgument;
struct ShaderObject;

extern ShaderState BSGraphics_gRenderTargetManager;
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(ShaderState*, unsigned, unsigned, unsigned);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(ShaderState*);
extern void BSRenderPass_ctor_BSShader(void*, ShaderObject*, unsigned, ShaderArgument*, unsigned, bool, void*);
extern void BSBatchRenderer_RenderPassImmediately(void*, unsigned, unsigned);
extern void BSRenderPass_dtor(void*);

class BSImagespaceShaderSSLRBlurH {
public:
    void Render(ShaderArgument* argument);
};

void BSImagespaceShaderSSLRBlurH::Render(ShaderArgument* apGeometry)
{
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 6, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

    ShaderObject* shader = reinterpret_cast<ShaderObject*>(reinterpret_cast<char*>(this) - 0x118);
    __declspec(align(16)) unsigned char pass[0x60];
    BSRenderPass_ctor_BSShader(pass, shader, 0, apGeometry, 0, false, nullptr);
    BSBatchRenderer_RenderPassImmediately(pass, 0, 0);
    BSRenderPass_dtor(pass);
}
}   // namespace ns_BSImagespaceShaderSSLRBlurH_Render

// @f4 0x142804d60  bsshader/shaders/bsimagespaceshadersslrblur.h:200
namespace ns_BSImagespaceShaderSSLRBlurV_Render {
extern "C" void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* self);
extern "C" void BSRenderPass_ctor_BSShader(void* self, void* a, uint32_t b, void* c, uint32_t d, uint8_t e, void* f);
extern "C" void BSBatchRenderer_RenderPassImmediately(void* self, uint32_t a, uint32_t b);
extern "C" void BSRenderPass_dtor(void* self);

extern "C" uint8_t BSGraphics_gRenderTargetManager;

extern "C" void BSImagespaceShaderSSLRBlurV_Render(uint8_t* self, void* apGeometry)
{
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 7, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    uint8_t pass[0x60];
    BSRenderPass_ctor_BSShader(pass, self - 0x118, 0, apGeometry, 0, 0, nullptr);
    BSBatchRenderer_RenderPassImmediately(pass, 0, 0);
    BSRenderPass_dtor(pass);
}
}   // namespace ns_BSImagespaceShaderSSLRBlurV_Render

// @f4 0x142804df0  bsshader/shaders/BSImagespaceShaderSSLRPrepass.h:176
namespace ns_BSImagespaceShaderSSLRPrepass_Render {
struct Request {
    char data[0x58];
};
void BSRenderPass_ctor_BSShader(Request* request, void* owner, void* a, void* b, uint32_t c, bool d, void* e);
void BSBatchRenderer_RenderPassImmediately(Request* request, void* a, void* b);
void BSRenderPass_dtor(Request* request);

// Builds a request for the owning object (0x118 before this part) and target, runs it, then destroys it.
void BSImagespaceShaderSSLRPrepass_Render(char* part, void* apGeometry)
{
    Request pass;
    BSRenderPass_ctor_BSShader(&pass, part - 0x118, 0, apGeometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, 0);
    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShaderSSLRPrepass_Render

// @f4 0x142804e40  bsshader/shaders/BSImagespaceShaderSSLRRaytracing.h:172
namespace ns_BSImagespaceShaderSSLRRaytracing_Render {
struct RenderPipeline;
struct RenderGeometry;
class BSImagespaceShader;
struct RenderPass {
    unsigned char state[0x60];
};

extern RenderPipeline BSGraphics_gRenderTargetManager;

void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderPipeline*);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderPipeline*, unsigned, int, unsigned);
void BSRenderPass_ctor_BSShader(RenderPass*, BSImagespaceShader*, void*, RenderGeometry*, unsigned, bool, void*);
void BSBatchRenderer_RenderPassImmediately(RenderPass*, unsigned, unsigned);
void BSRenderPass_dtor(RenderPass*);

class BSImagespaceShaderSSLRRaytracing {
public:
    void BSImagespaceShaderSSLRRaytracing_Render(RenderGeometry*);
};

struct SSLRShaderView {
    unsigned char shader[0x118];
    BSImagespaceShaderSSLRRaytracing effect;
};

void BSImagespaceShaderSSLRRaytracing::BSImagespaceShaderSSLRRaytracing_Render(RenderGeometry* apGeometry) {
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 5, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

    SSLRShaderView* owner = reinterpret_cast<SSLRShaderView*>(
        this - offsetof(SSLRShaderView, effect));
    RenderPass pass;
    BSRenderPass_ctor_BSShader(&pass, reinterpret_cast<BSImagespaceShader*>(owner), 0, apGeometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, 0);
    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShaderSSLRRaytracing_Render

// @f4 0x142804ee0  bsshader/shaders/bsimagespaceshadervls.h:1121
class BSImagespaceShaderVLSScatterAccum;

void BSImagespaceShaderVLSScatterAccum_Render(BSImagespaceShaderVLSScatterAccum*)
{
}

// @f4 0x142804ef0  bsshader/shaders/bsimagespaceshadervls.h:130
namespace ns_BSImagespaceShaderVLSSliceCoord_Render {
// Render state block inside the per-thread renderer context; flags at +0 record which fields changed.
struct RenderStateBlock {
    uint32_t dirty;
    uint8_t pad04[0x10];
    uint32_t textureFlags;
    uint8_t pad18[0x10];
    uint8_t textureSlotSet;
    uint8_t pad29[0x3b7];
    void* textures[4];
};

struct RenderContext {
    uint8_t pad0000[0x1b70];
    RenderStateBlock state;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

// The calling thread's render state, or the default context's when the thread has none.
inline RenderStateBlock* CurrentState()
{
    RenderContext* context = BSGraphics_pCurContext;
    return context ? &context->state : &BSGraphics_pDefaultContext->state;
}

// Unbinds the texture in one slot, marking the slot changed.
inline void ClearTexture(uint32_t slot)
{
    RenderStateBlock* state = CurrentState();
    if (state->textures[slot]) {
        state->textureFlags |= 1 << slot;
        state->dirty |= 1;
        state->textures[slot] = 0;
        state->textureSlotSet = 0;
    }
}

struct ClearColorTarget {
    void BSGraphics_Renderer_SetClearColor(float red, float green, float blue, float alpha);
};

struct RenderStateManager {
    void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(uint32_t a, uint32_t mode, uint32_t b, bool c);
    void BSGraphics_RenderTargetManager_SetCurrentViewportDefault();
    void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(uint32_t a, uint32_t b);
};

extern ClearColorTarget BSGraphics_gRenderer;
extern RenderStateManager BSGraphics_gRenderTargetManager;

struct BSImagespaceShaderVLSSliceCoord;

// Scoped draw helper the pass builds on the stack.
struct DrawScope {
    uint8_t data[0x60];

    void BSRenderPass_ctor_BSShader(BSImagespaceShaderVLSSliceCoord* pass, void* target, void* source, int flags, bool option, void* extra);
    void BSBatchRenderer_RenderPassImmediately(void* a, void* b);
    void BSRenderPass_dtor();
};

struct PassBase {
    virtual void BSImagespaceShaderVLSSliceCoord_Render(void* source);
};

struct PassPrimary {
    virtual ~PassPrimary();
    uint8_t pad08[0x110];
};

struct BSImagespaceShaderVLSSliceCoord : PassPrimary, PassBase {
    void BSImagespaceShaderVLSSliceCoord_Render(void* source);
};

// Clears colour, resets the render state, draws the source through a scoped helper and unbinds texture slot 1.
void BSImagespaceShaderVLSSliceCoord::BSImagespaceShaderVLSSliceCoord_Render(void* apGeometry)
{
    BSGraphics_gRenderer.BSGraphics_Renderer_SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_gRenderTargetManager.BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_gRenderTargetManager.BSGraphics_RenderTargetManager_SetCurrentViewportDefault();
    BSGraphics_gRenderTargetManager.BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(1, 1);
    DrawScope pass;
    pass.BSRenderPass_ctor_BSShader(this, 0, apGeometry, 0, false, 0);
    pass.BSBatchRenderer_RenderPassImmediately(0, 0);
    ClearTexture(1);
    pass.BSRenderPass_dtor();
}
}   // namespace ns_BSImagespaceShaderVLSSliceCoord_Render

// @f4 0x142804ff0  bsshader/shaders/bsimagespaceshadervls.h:233
namespace ns_BSImagespaceShaderVLSSliceInterp_Render {
// The engine heap and a global render-state block.
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;

extern "C" {
void BSGraphics_Renderer_SetClearColor(void* heap, float a, float b, float c, float d);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* block, uint32_t a, uint32_t b, uint32_t c);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* block);
void* BSRenderPass_ctor_BSShader(void* object, void* data, void* owner, void* param, int a5, bool a6, void* a7);
void BSBatchRenderer_RenderPassImmediately(void* object, void* a, void* b);
void BSRenderPass_dtor(void* object);
}

// BSImagespaceShaderVLSSliceInterp_Render: temporary shader setup for the VLS slice interpolation shader.
void BSImagespaceShaderVLSSliceInterp_Render(char* self, void* apGeometry)
{
    float zero = 0.0f;
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, zero, zero, zero, zero);

    uint32_t count = 3;
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, count - 2, (uint32_t)-1, count);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

    char pass[0x60];
    BSRenderPass_ctor_BSShader(pass, self - 0x118, nullptr, apGeometry, 0, false, nullptr);
    BSBatchRenderer_RenderPassImmediately(pass, nullptr, nullptr);
    BSRenderPass_dtor(pass);
}
}   // namespace ns_BSImagespaceShaderVLSSliceInterp_Render

// @f4 0x1428050a0  bsshader/shaders/bsimagespaceshadervls.h:717
// src: PC_PDB_2019 0x1428050a0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint8_t BSGraphics_gRenderer[];
bool BSBatchRenderer_RenderPassImmediately(uint8_t*, uint32_t, bool);
void BSGraphics_Renderer_SetClearColor(uint8_t*, float, float, float, float);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(uint8_t*, int32_t, int32_t, int32_t, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(uint8_t*);
void BSRenderPass_ctor_BSShader(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint32_t, uint8_t, uint8_t*);
void BSRenderPass_dtor(uint8_t*);

void BSImagespaceShaderVLSSliceScatterInterp_Render(uint8_t* self, uint8_t* apGeometry, uint8_t* a2)
{
    uint64_t l68[12];
    uint64_t v0;
    uint64_t v1;
    uint32_t t0;
    BSGraphics_Renderer_SetClearColor(BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics_gRenderTargetManager, 0, (int32_t)3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics_gRenderTargetManager);
    if ((BSGraphics_pCurContext != (uint64_t)0)) {
        v0 = (BSGraphics_pCurContext + (uint64_t)0x1b70);
    } else {
        v0 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) != 0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) = 0;
    }
    if ((BSGraphics_pCurContext != (uint64_t)0)) {
        v1 = (BSGraphics_pCurContext + (uint64_t)0x1b70);
    } else {
        v1 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) == 0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) != 0xff)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) = 0xff;
        }
    } else {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
        t0 = *(uint32_t*)((uint8_t*)(uint8_t*)v1);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
        ((uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4))[0] = 0xff;
    }
    BSRenderPass_ctor_BSShader(((uint8_t*)l68), (self - 0x118), 0, apGeometry, 0, (uint8_t)0x0, 0);
    BSBatchRenderer_RenderPassImmediately(((uint8_t*)l68), 0, false);
    BSRenderPass_dtor(((uint8_t*)l68));
}

// @f4 0x1428051e0  bsshader/shaders/bsimagespaceshadervls.h:625
namespace ns_BSImagespaceShaderVLSSliceScatterRay_Render {
// The per-thread render context type the unit already declares.
struct RenderContext;

// The renderer's cached pipeline state: which parts are dirty and which
// resources the last pass left bound.
struct ShadowState
{
    uint32_t dirtyFlags;        // 0x000
    uint32_t unk004[4];         // 0x004
    uint32_t unk014;            // 0x014
    uint32_t unk018[4];         // 0x018
    uint8_t unk028;             // 0x028
    uint8_t unk029[0x7f];       // 0x029
    uint32_t unk0a8;            // 0x0a8
    uint32_t unk0ac;            // 0x0ac
    uint32_t unk0b0;            // 0x0b0
    uint32_t unk0b4;            // 0x0b4
    uint32_t unk0b8[0xcc];      // 0x0b8
    void* unk3e8;               // 0x3e8
    void* unk3f0;               // 0x3f0
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct Context
{
    uint8_t unk0000[0x1b70];
    ShadowState shadowState;   // 0x1b70
};

// A scoped render pass set up on the stack.
struct RenderPass
{
    uint64_t unk00;             // 0x00
    uint64_t unk08;             // 0x08
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t unk40;             // 0x40
    uint32_t unk48;             // 0x48
    uint32_t unk4c;             // 0x4c
    uint8_t unk50;              // 0x50
    uint8_t unk51[0x0f];        // 0x51
};

extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern RenderContext* BSGraphics_pDefaultContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;

void BSGraphics_Renderer_SetClearColor(void* lock, float first, float second, float third, float fourth);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* bindings, int index, int slot, int flags, bool apply);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* bindings);
uint32_t BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(void* bindings);
void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(void* bindings, int index, uint32_t value);
void BSRenderPass_ctor_BSShader(RenderPass* pass, void* shader, void* geometry, void* depth,
                   int flags, bool lights, void* alphaProperty);
void BSBatchRenderer_RenderPassImmediately(RenderPass* pass, uint32_t target, uint32_t flags);
void BSRenderPass_dtor(RenderPass* pass);

static inline ShadowState* GetShadowState()
{
    Context* context = reinterpret_cast<Context*>(BSGraphics_pCurContext);
    return context != NULL ? &context->shadowState
                           : &reinterpret_cast<Context*>(BSGraphics_pDefaultContext)->shadowState;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

// Sets the two rasterizer values the pass needs together.
static inline void SetShadowStateACB4()
{
    ShadowState* state = GetShadowState();
    if (state->unk0ac != 12 || state->unk0b4 != 255)
    {
        state->dirtyFlags |= 4;
        state->unk0ac = 12;
        state->unk0b4 = 255;
    }
}

// Releases the first resource the previous pass left bound.
static inline void ClearShadowState3E8()
{
    ShadowState* state = GetShadowState();
    if (state->unk3e8 != NULL)
    {
        state->unk014 |= 2;
        state->dirtyFlags |= 1;
        state->unk3e8 = NULL;
        state->unk028 = 0;
    }
}

// Releases the second resource the previous pass left bound.
static inline void ClearShadowState3F0()
{
    ShadowState* state = GetShadowState();
    if (state->unk3f0 != NULL)
    {
        state->unk014 |= 4;
        state->dirtyFlags |= 1;
        state->unk3f0 = NULL;
        state->unk028 = 0;
    }
}

// Sets up and runs the slice-scatter ray imagespace pass (RTTI: slot 1 of
// BSImagespaceShaderVLSSliceScatterRay): the shader state, the two bound
// resources and the pass's own targets.
void BSImagespaceShaderVLSSliceScatterRay_Render(uint8_t* owner, void* apGeometry)
{
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 9, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

    SetShadowStateA8(0);
    SetShadowStateACB4();

    const uint32_t value = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
    BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 1, value);
    BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 2, 1);

    RenderPass pass;
    BSRenderPass_ctor_BSShader(&pass, owner - 0x118, 0, apGeometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, 0);

    ClearShadowState3E8();
    ClearShadowState3F0();

    BSRenderPass_dtor(&pass);
}
}   // namespace ns_BSImagespaceShaderVLSSliceScatterRay_Render

// @f4 0x1428053f0  bsshader/shaders/bsimagespaceshadervls.h:303
namespace ns_BSImagespaceShaderVLSSliceStencil_Render {
class BSBatchRenderer;
class BSImagespaceShaderVLSSliceStencil;
class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics {
class RenderTargetManager;
class Renderer;
enum SetRenderTargetMode {};
}
namespace BSGraphics {
class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int, int, BSGraphics::SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, BSGraphics::SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
};
class Renderer {
public:
    void SetClearColor(float, float, float, float);
    void SetClearStencil(unsigned int);
};
}
class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass *, unsigned int, bool);
};
class BSImagespaceShaderVLSSliceStencil {
public:
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal);
};

extern uint8_t BSGraphics_gRenderTargetManager;
extern int64_t BSGraphics_pDefaultContext;
extern uint8_t BSGraphics_gRenderer;
extern __declspec(thread) int64_t BSGraphics_pCurContext;

uint8_t BSRenderPass_ctor_BSShader(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);
void BSRenderPass_dtor(uint8_t *);

// src: PC_PDB_2019 0x1428053f0
void BSImagespaceShaderVLSSliceStencil::Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apGeometry;
    uint8_t * a2 = (uint8_t *)__formal;
    int64_t v2;
    uint8_t pass[96];

    ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->SetClearStencil(0);
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentRenderTarget(0, -1, (BSGraphics::SetRenderTargetMode)(3));
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentDepthStencilTarget(9, (BSGraphics::SetRenderTargetMode)(2), 0, false);
        v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    if (*(int *)(v2 + 0xa8) != 0) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xa8) = 0;
    }
    v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    if ((*(int *)(v2 + 0xac) != 1) || (*(int *)(v2 + 0xb4) != 0xff)) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xac) = 1;
        *(uint32_t *)(v2 + 0xb4) = 0xff;
    }
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentViewportDefault();
    v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    *(uint32_t *)(v2) = *(uint32_t *)(v2) | 2;
    *(uint64_t *)(v2 + 0x90) = 0;
    *(uint32_t *)(v2 + 0x98) = 0x43000000;
    *(uint64_t *)(v2 + 0x9c) = 0x44000000;
    *(uint32_t *)(v2 + 0xa4) = 0x3f800000;
    BSRenderPass_ctor_BSShader(pass,(uint8_t *)(self + -0x118),(uint8_t *)0x0,a1,0, '\0',(uint8_t **)0x0);
    BSBatchRenderer::RenderPassImmediately((BSRenderPass *)(pass), 0, false);
    BSRenderPass_dtor(pass);
    return;
}
}   // namespace ns_BSImagespaceShaderVLSSliceStencil_Render

// @f4 0x1428055b0  bsshader/shaders/BSImagespaceShaderCopy.h:461
namespace ns_BSImagespaceShaderCopyShadowMapToArray_RestoreGeometry {
class BSImagespaceShaderCopyShadowMapToArray;

void BSImagespaceShaderCopyShadowMapToArray_RestoreGeometry(BSImagespaceShaderCopyShadowMapToArray*)
{
}
}   // namespace ns_BSImagespaceShaderCopyShadowMapToArray_RestoreGeometry

// @f4 0x1428055c0  bsshader/shaders/BSImagespaceShaderCopy.h:303
class BSImagespaceShaderCopyStencil;

void BSImagespaceShaderCopyStencil_RestoreGeometry(BSImagespaceShaderCopyStencil*)
{
}

// @f4 0x1428055d0  bsshader/shaders/BSImagespaceShaderCopy.h:381
namespace ns_BSImagespaceShaderCopyWaterMask_RestoreGeometry {
class BSImagespaceShaderCopyWaterMask;

void BSImagespaceShaderCopyWaterMask_RestoreGeometry(BSImagespaceShaderCopyWaterMask*)
{
}
}   // namespace ns_BSImagespaceShaderCopyWaterMask_RestoreGeometry

// @f4 0x1428055e0  bsshader/shaders/BSImagespaceShaderCopy.h:241
class BSImagespaceShaderDownsampleDepth;

void BSImagespaceShaderDownsampleDepth_RestoreGeometry(BSImagespaceShaderDownsampleDepth*)
{
}

// @f4 0x1428055f0  bsshader/shaders/bsimagespaceshadersslrblur.h:118
namespace ns_BSImagespaceShaderSSLRBlurH_RestoreGeometry {
class BSImagespaceShaderSSLRBlurH;

void BSImagespaceShaderSSLRBlurH_RestoreGeometry(BSImagespaceShaderSSLRBlurH*)
{
}
}   // namespace ns_BSImagespaceShaderSSLRBlurH_RestoreGeometry

// @f4 0x142805600  bsshader/shaders/bsimagespaceshadersslrblur.h:197
class BSImagespaceShaderSSLRBlurV;

void BSImagespaceShaderSSLRBlurV_RestoreGeometry(BSImagespaceShaderSSLRBlurV*)
{
}

// @f4 0x142805610  bsshader/shaders/BSImagespaceShaderSSLRPrepass.h:172
namespace ns_BSImagespaceShaderSSLRPrepass_RestoreGeometry {
class BSImagespaceShaderSSLRPrepass;

void BSImagespaceShaderSSLRPrepass_RestoreGeometry(BSImagespaceShaderSSLRPrepass*)
{
}
}   // namespace ns_BSImagespaceShaderSSLRPrepass_RestoreGeometry

// @f4 0x142805620  bsshader/shaders/BSImagespaceShaderSSLRRaytracing.h:168
class BSImagespaceShaderSSLRRaytracing;

void BSImagespaceShaderSSLRRaytracing_RestoreGeometry(BSImagespaceShaderSSLRRaytracing*)
{
}

// @f4 0x142805630  bsshader/shaders/bsimagespaceshadervls.h:1118
namespace ns_BSImagespaceShaderVLSScatterAccum_RestoreGeometry {
class BSImagespaceShaderVLSScatterAccum;

void BSImagespaceShaderVLSScatterAccum_RestoreGeometry(BSImagespaceShaderVLSScatterAccum*)
{
}
}   // namespace ns_BSImagespaceShaderVLSScatterAccum_RestoreGeometry

// @f4 0x142805640  bsshader/shaders/bsimagespaceshadervls.h:127
class BSImagespaceShaderVLSSliceCoord;

void BSImagespaceShaderVLSSliceCoord_RestoreGeometry(BSImagespaceShaderVLSSliceCoord*)
{
}

// @f4 0x142805650  bsshader/shaders/bsimagespaceshadervls.h:230
namespace ns_BSImagespaceShaderVLSSliceInterp_RestoreGeometry {
class BSImagespaceShaderVLSSliceInterp;

void BSImagespaceShaderVLSSliceInterp_RestoreGeometry(BSImagespaceShaderVLSSliceInterp*)
{
}
}   // namespace ns_BSImagespaceShaderVLSSliceInterp_RestoreGeometry

// @f4 0x142805660  bsshader/shaders/bsimagespaceshadervls.h:714
class BSImagespaceShaderVLSSliceScatterInterp;

void BSImagespaceShaderVLSSliceScatterInterp_RestoreGeometry(BSImagespaceShaderVLSSliceScatterInterp*)
{
}

// @f4 0x142805670  bsshader/shaders/bsimagespaceshadervls.h:622
namespace ns_BSImagespaceShaderVLSSliceScatterRay_RestoreGeometry {
class BSImagespaceShaderVLSSliceScatterRay;

void BSImagespaceShaderVLSSliceScatterRay_RestoreGeometry(BSImagespaceShaderVLSSliceScatterRay*)
{
}
}   // namespace ns_BSImagespaceShaderVLSSliceScatterRay_RestoreGeometry

// @f4 0x142805680  bsshader/shaders/bsimagespaceshadervls.h:300
class BSImagespaceShaderVLSSliceStencil;

void BSImagespaceShaderVLSSliceStencil_RestoreGeometry(BSImagespaceShaderVLSSliceStencil*)
{
}

// @f4 0x142805690  bsshader/ImageSpaceEffect.h:187
namespace ns_ImageSpaceEffect_RestoreRenderStates {
class BSImagespaceShaderVatsTargetDebug;

bool ImageSpaceEffect_RestoreRenderStates(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace ns_ImageSpaceEffect_RestoreRenderStates

// @f4 0x1428056a0  bsshader/shaders/BSImagespaceShaderCopy.h:450
namespace ns_BSImagespaceShaderCopyShadowMapToArray_RestoreTechnique {
struct ShadowMapShaderState {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext {
    char unknown[0x1b70];
    ShadowMapShaderState state;
};

extern __declspec(thread) ShadowMapShaderContext* BSGraphics_pCurContext;
extern ShadowMapShaderContext* BSGraphics_pDefaultContext;

struct BSImagespaceShaderCopyShadowMapToArray {
    void RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderCopyShadowMapToArray* shader);

void BSImagespaceShaderCopyShadowMapToArray::RestoreTechnique()
{
    ShadowMapShaderContext* context = BSGraphics_pCurContext;
    ShadowMapShaderState& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShadowMapShaderState& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0xff);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSImagespaceShaderCopyShadowMapToArray_RestoreTechnique

// @f4 0x142805740  bsshader/shaders/BSImagespaceShaderCopy.h:292
namespace ns_BSImagespaceShaderCopyStencil_RestoreTechnique {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct ShadowMapShaderState {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext {
    char unknown[0x1b70];
    ShadowMapShaderState state;
};

extern __declspec(thread) ShadowMapShaderContext* BSGraphics_pCurContext;
extern ShadowMapShaderContext* BSGraphics_pDefaultContext;

struct BSImagespaceShaderCopyShadowMapToArray {
    void BSImagespaceShaderCopyStencil_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderCopyShadowMapToArray* shader);

// BSImagespaceShaderCopyStencil::RestoreTechnique in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void BSImagespaceShaderCopyShadowMapToArray::BSImagespaceShaderCopyStencil_RestoreTechnique()
{
    ShadowMapShaderContext* context = BSGraphics_pCurContext;
    ShadowMapShaderState& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShadowMapShaderState& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0xff);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSImagespaceShaderCopyStencil_RestoreTechnique

// @f4 0x1428057e0  bsshader/shaders/BSImagespaceShaderCopy.h:370
namespace ns_BSImagespaceShaderCopyWaterMask_RestoreTechnique {
extern "C" __declspec(thread) void* BSGraphics_pCurContext;   // the thread's render context (TLS + 0xb20)
extern "C" char* BSGraphics_pDefaultContext;                       // the main-thread fallback

// The render-context flags the technique touches.  src: reasoned
struct RenderFlags
{
    uint32_t m_u0000;   // 0x000
    char m_pad004[0xa4];
    uint32_t m_u00a8;   // 0x0a8
    uint32_t m_u00ac;   // 0x0ac
    uint32_t m_u00b0;   // 0x0b0
    uint32_t m_u00b4;   // 0x0b4
};

inline RenderFlags* GetRenderFlags()
{
    void* pContext = BSGraphics_pCurContext;
    if (pContext != NULL)
        return (RenderFlags*)((char*)pContext + 0x1b70);
    return (RenderFlags*)(BSGraphics_pDefaultContext + 0x1b70);
}


class BSImagespaceShaderCopyWaterMask : public BSShader
{
public:
    virtual void RestoreTechnique(unsigned int auiFormal);
};

// src: PC_PDB_2019 0x1428057e0
void BSImagespaceShaderCopyWaterMask::RestoreTechnique(unsigned int)
{
    RenderFlags* pFlags = GetRenderFlags();
    if (pFlags->m_u00a8 != 3)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00a8 = 3;
    }

    pFlags = GetRenderFlags();
    if (pFlags->m_u00ac != 0 || pFlags->m_u00b4 != 0xff)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00ac = 0;
        pFlags->m_u00b4 = 0xff;
    }

    BSShader::EndTechnique();
}
}   // namespace ns_BSImagespaceShaderCopyWaterMask_RestoreTechnique

// @f4 0x142805880  bsshader/shaders/BSImagespaceShaderCopy.h:230
namespace ns_BSImagespaceShaderDownsampleDepth_RestoreTechnique {
struct ShaderState {
    unsigned int dirtyFlags;
    char reserved04[0xA4];
    unsigned int blendMode;
    char reservedAC[0x24];
    unsigned int samplerMode;
};

struct ShaderContext {
    char reserved[0x1B70];
    ShaderState state;
};

struct BSImagespaceShaderDownsampleDepth;
extern __declspec(thread) ShaderContext* BSGraphics_pCurContext;
extern ShaderContext* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(BSImagespaceShaderDownsampleDepth* shader);

inline ShaderState& GetShaderState() {
    ShaderContext* context = BSGraphics_pCurContext;
    if (context) {
        return context->state;
    }
    return BSGraphics_pDefaultContext->state;
}

void BSImagespaceShaderDownsampleDepth_RestoreTechnique(BSImagespaceShaderDownsampleDepth* shader) {
    ShaderState& samplerState = GetShaderState();
    if (samplerState.samplerMode != 1) {
        samplerState.dirtyFlags |= 0x10;
        samplerState.samplerMode = 1;
    }

    ShaderState& blendState = GetShaderState();
    if (blendState.blendMode != 3) {
        blendState.dirtyFlags |= 4;
        blendState.blendMode = 3;
    }
    BSShader_EndTechnique(shader);
}
}   // namespace ns_BSImagespaceShaderDownsampleDepth_RestoreTechnique

// @f4 0x142805910  bsshader/shaders/bsimagespaceshadersslrblur.h:106
namespace ns_BSImagespaceShaderSSLRBlurH_RestoreTechnique {
struct ShaderRenderState {
    uint32_t dirtyFlags;
    char pad04[0xa4];
    int blendMode;          // 0xa8
    char pad_ac[0x24];
    int depthMode;          // 0xd0
};

struct RendererData {
    char pad[0x1b70];
    ShaderRenderState state;
};

extern __declspec(thread) RendererData* BSGraphics_pCurContext;
extern RendererData* BSGraphics_pDefaultContext;

class BSShader {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void SetupTechnique();
    virtual void RestoreTechnique(uint32_t);
protected:
    void EndTechnique() const throw();
};

class BSImagespaceShaderSSLRBlurH : public BSShader {
public:
    virtual void RestoreTechnique(uint32_t);
};

static inline ShaderRenderState& GetState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

// src: PC_PDB_2019 0x142805910
void BSImagespaceShaderSSLRBlurH::RestoreTechnique(uint32_t)
{
    EndTechnique();
    ShaderRenderState& a = GetState();
    if (a.depthMode != 1) {
        a.dirtyFlags |= 0x10;
        a.depthMode = 1;
    }
    ShaderRenderState& b = GetState();
    if (b.blendMode != 3) {
        b.dirtyFlags |= 4;
        b.blendMode = 3;
    }
}
}   // namespace ns_BSImagespaceShaderSSLRBlurH_RestoreTechnique

// @f4 0x1428059b0  bsshader/shaders/bsimagespaceshadersslrblur.h:185
namespace ns_BSImagespaceShaderSSLRBlurV_RestoreTechnique {
struct RenderState {
    uint32_t dirty;             // 0x00
    char pad04[0xa8 - 4];
    uint32_t value_a8;          // 0xa8
    char pada[0xd0 - 0xac];
    uint32_t value_d0;          // 0xd0
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(void* self);

void BSImagespaceShaderSSLRBlurV_RestoreTechnique(void* self)
{
    BSShader_EndTechnique(self);
    RenderState& a = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (a.value_d0 != 1) {
        a.dirty |= 0x10;
        a.value_d0 = 1;
    }
    RenderState& b = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (b.value_a8 != 3) {
        b.dirty |= 4;
        b.value_a8 = 3;
    }
}
}   // namespace ns_BSImagespaceShaderSSLRBlurV_RestoreTechnique

// @f4 0x142805a50  bsshader/shaders/BSImagespaceShaderSSLRPrepass.h:160
namespace ns_BSImagespaceShaderSSLRPrepass_RestoreTechnique {
struct ShaderState {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;
    char unknown2[0x18];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            arrayMode = mode;
            arraySlice = slice;
            dirtyFlags |= 4;
        }
    }
};

struct ShaderContext {
    char unknown[0x1b70];
    ShaderState state;
};

extern __declspec(thread) ShaderContext* BSGraphics_pCurContext;
extern ShaderContext* BSGraphics_pDefaultContext;

struct BSImagespaceShaderSSLRPrepass {
    void RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderSSLRPrepass* shader);

void BSImagespaceShaderSSLRPrepass::RestoreTechnique()
{
    ShaderContext* context = BSGraphics_pCurContext;
    ShaderState& samplerState = context ? context->state : BSGraphics_pDefaultContext->state;
    samplerState.SetSamplerMode(1);

    context = BSGraphics_pCurContext;
    ShaderState& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShaderState& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSImagespaceShaderSSLRPrepass_RestoreTechnique

// @f4 0x142805b20  bsshader/shaders/BSImagespaceShaderSSLRRaytracing.h:156
namespace ns_BSImagespaceShaderSSLRRaytracing_RestoreTechnique {
extern __declspec(thread) char* BSGraphics_pCurContext;

struct State
{
    uint32_t dirty;         // 0x00
    char pad04[0x10];
    uint32_t dirty2;        // 0x14
    char pad18[0x10];
    uint8_t enabled;        // 0x28
    char pad29[0x7f];
    uint32_t mode;          // 0xa8
    char pad_ac[0x24];
    uint32_t sampler;       // 0xd0
    char pad_d4[0x30c];
    void* target;           // 0x3e0
};

extern char* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(void* self);

struct BSImagespaceShaderSSLRRaytracing
{
    void BSImagespaceShaderSSLRRaytracing_RestoreTechnique();
};

void BSImagespaceShaderSSLRRaytracing::BSImagespaceShaderSSLRRaytracing_RestoreTechnique()
{
    char* ctx = BSGraphics_pCurContext;
    State* s = (State*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->target) {
        s->dirty2 |= 1;
        s->dirty |= 1;
        s->target = 0;
        s->enabled = 0;
    }
    ctx = BSGraphics_pCurContext;
    s = (State*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->sampler != 1) {
        s->dirty |= 0x10;
        s->sampler = 1;
    }
    ctx = BSGraphics_pCurContext;
    s = (State*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->mode != 3) {
        s->dirty |= 4;
        s->mode = 3;
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSImagespaceShaderSSLRRaytracing_RestoreTechnique

// @f4 0x142805bf0  bsshader/ImageSpaceEffect.h:60
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_ReturnTextures(BSImagespaceShaderVatsTargetDebug*)
{
}

// @f4 0x142805c00  bsgraphics/bsgraphicstypes.h:665
namespace ns_BSGraphics_ShaderMacro_Set {
struct ShaderMacro
{
    void BSGraphics_ShaderMacro_Set(void* first, void* second);

    void* Name; // 0x00
    void* Definition; // 0x08
};

// Sets both values.
void ShaderMacro::BSGraphics_ShaderMacro_Set(void* apName, void* apDef)
{
    this->Name = apName;
    this->Definition = apDef;
}
}   // namespace ns_BSGraphics_ShaderMacro_Set

// @f4 0x142805c10  bscore/BSTArray.inl:451
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_ImageSpaceManager(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_ImageSpaceManager(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}

// @f4 0x142805cf0  bsshader/ImageSpaceEffect.h:186
namespace ns_ImageSpaceEffect_SetRenderStates {
class BSImagespaceShaderVatsTargetDebug;

bool ImageSpaceEffect_SetRenderStates(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace ns_ImageSpaceEffect_SetRenderStates

// @f4 0x142805d00  gamebryo/corelibs/nimain/NiTArray.inl:77
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}

// @f4 0x142805df0  bsgraphics/win32/BSGraphicsRenderer.inl:1001
namespace ns_BSGraphics_Renderer_SetTexture_TextureAddressMode {
struct RenderState {
    uint32_t dirty;
    unsigned char gap04[0x10];
    uint32_t dirtyResources;
    uint32_t dirtySamplers;
    unsigned char gap1c[0x344];
    uint32_t samplerFilter[2];

    void SetSamplerFilter(unsigned slot, unsigned filter) {
        if (samplerFilter[slot] != filter) {
            samplerFilter[slot] = filter;
            dirtySamplers |= 1u << slot;
        }
    }
};

struct RenderContext {
    unsigned char context[0x1b70];
    RenderState state;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_SetTexture_Interface3DRenderer(void* self, unsigned slot, unsigned mode);
void BSGraphics_Renderer_SetTexture_TextureAddressMode(void* self, unsigned auiStage, unsigned apTexture, unsigned aeMode) {
    BSGraphics_Renderer_SetTexture_Interface3DRenderer(self, auiStage, apTexture);
    RenderContext* local = BSGraphics_pCurContext;
    RenderState& state = local ? local->state : BSGraphics_pDefaultContext->state;
    state.SetSamplerFilter(auiStage, aeMode);
}
}   // namespace ns_BSGraphics_Renderer_SetTexture_TextureAddressMode

// @f4 0x142805e90  bsshader/ImageSpaceEffect.h:57
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_Setup(BSImagespaceShaderVatsTargetDebug*)
{
}

// @f4 0x142805ea0  bsshader/shaders/BSImagespaceShaderCopy.h:457
namespace ns_BSImagespaceShaderCopyShadowMapToArray_SetupGeometry {
class BSImagespaceShaderCopyShadowMapToArray;

void BSImagespaceShaderCopyShadowMapToArray_SetupGeometry(BSImagespaceShaderCopyShadowMapToArray*)
{
}
}   // namespace ns_BSImagespaceShaderCopyShadowMapToArray_SetupGeometry

// @f4 0x142805eb0  bsshader/shaders/BSImagespaceShaderCopy.h:299
class BSImagespaceShaderCopyStencil;

void BSImagespaceShaderCopyStencil_SetupGeometry(BSImagespaceShaderCopyStencil*)
{
}

// @f4 0x142805ec0  bsshader/shaders/BSImagespaceShaderCopy.h:377
namespace ns_BSImagespaceShaderCopyWaterMask_SetupGeometry {
class BSImagespaceShaderCopyWaterMask;

void BSImagespaceShaderCopyWaterMask_SetupGeometry(BSImagespaceShaderCopyWaterMask*)
{
}
}   // namespace ns_BSImagespaceShaderCopyWaterMask_SetupGeometry

// @f4 0x142805ed0  bsshader/shaders/BSImagespaceShaderCopy.h:237
class BSImagespaceShaderDownsampleDepth;

void BSImagespaceShaderDownsampleDepth_SetupGeometry(BSImagespaceShaderDownsampleDepth*)
{
}

// @f4 0x142805ee0  bsshader/shaders/BSImagespaceShaderGammaCorrect.h:151
namespace ns_BSImagespaceShaderGammaCorrectLUT_SetupGeometry {
struct ImageResource;
struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureBinding {
    TextureView* view;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct LutInputs {
    TextureBinding* GetTexture(uint32_t index)
    {
        const size_t textureOffset = 0x50;
        return RenderField<TextureBinding*>(this, textureOffset + index * sizeof(TextureBinding*));
    }

    const Float4& GetBlendWeights()
    {
        const size_t weightOffset = 0x20;
        return RenderField<Float4>(this, weightOffset);
    }
};

struct LutManager {
    LutInputs& GetInputs()
    {
        const size_t activeInputsOffset = 0x1a0;
        const size_t defaultInputsOffset = 0x130;
        LutInputs* active = RenderField<LutInputs*>(this, activeInputsOffset);
        if (!active)
            active = &RenderField<LutInputs>(this, defaultInputsOffset);
        return *active;
    }

    LutInputs* GetTextureInputs()
    {
        LutInputs* active = RenderField<LutInputs*>(this, 0x1a0);
        return active ? active : &RenderField<LutInputs>(this, 0x130);
    }
};

struct TextureStage {
    void BindTexture(uint32_t slot, TextureBinding* binding, TextureView* view)
    {
        const size_t viewOffset = 0x3e0;
        const size_t formatOffset = 0x460;
        const size_t dirtyViewsOffset = 0x14;
        const size_t dirtySamplersOffset = 0x18;
        TextureView*& currentView = RenderField<TextureView*>(this, viewOffset + slot * sizeof(view));
        const uint32_t slotMask = 1u << slot;
        if (currentView != view) {
            RenderField<uint32_t>(this, dirtyViewsOffset) |= slotMask;
            currentView = view;
            if (binding) {
                const uint32_t format = binding->GetFormat();
                uint32_t& currentFormat = RenderField<uint32_t>(this, formatOffset + slot * sizeof(format));
                if (currentFormat != format) {
                    currentFormat = format;
                    RenderField<uint32_t>(this, dirtySamplersOffset) |= slotMask;
                }
            }
        }
    }

    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        const size_t addressModesOffset = 0x360;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, addressModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct BSImagespaceShaderGammaCorrectLUT {
    void SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern LutManager* ImageSpaceManager_pInstance;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();
void ImageSpaceTexture_GetDimensions(ImageResource* image, int32_t& width, int32_t& height);
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);

void BSImagespaceShaderGammaCorrectLUT::SetupGeometry(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        ImageSpaceTexture_SetToDevice(source, 0);

    TextureBinding* first = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(0);
    TextureView* firstView = first ? first->view : 0;
    GetTextureStage().BindTexture(3, first, firstView);
    GetTextureStage().SetAddressMode(3, 0);
    GetTextureStage().SetFilterMode(3, 1);

    TextureBinding* second = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(1);
    TextureView* secondView = second ? second->view : 0;
    GetTextureStage().BindTexture(4, second, secondView);
    GetTextureStage().SetAddressMode(4, 0);
    GetTextureStage().SetFilterMode(4, 1);

    TextureBinding* third = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(2);
    TextureView* thirdView = third ? third->view : 0;
    GetTextureStage().BindTexture(5, third, thirdView);
    GetTextureStage().SetAddressMode(5, 0);
    GetTextureStage().SetFilterMode(5, 1);

    TextureBinding* fourth = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(3);
    TextureView* fourthView = fourth ? fourth->view : 0;
    GetTextureStage().BindTexture(6, fourth, fourthView);
    GetTextureStage().SetAddressMode(6, 0);
    GetTextureStage().SetFilterMode(6, 1);

    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    int32_t iwidth;
    int32_t iheight;
    ImageSpaceTexture_GetDimensions(RenderField<ShaderImages*>(this, imagesOffset)->dimensionsSource, iwidth, iheight);
    float* fallback = &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2.x;
    float* dimensions = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    dimensions[0] = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
    dimensions[1] = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
    dimensions[2] = 2.0f / (static_cast<float>(iwidth) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
    dimensions[3] = 2.0f / (static_cast<float>(iheight) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);

    float* weights = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(1), fallback);
    const Float4& blend = ImageSpaceManager_pInstance->GetInputs().GetBlendWeights();
    weights[0] = blend.x;
    weights[1] = blend.y;
    weights[2] = blend.z;
    weights[3] = blend.w;

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace ns_BSImagespaceShaderGammaCorrectLUT_SetupGeometry

// @f4 0x142806410  bsshader/shaders/BSImagespaceShaderGammaCorrect.h:74
namespace ns_BSImagespaceShaderGammaCorrectResize_SetupGeometry {

struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderGammaCorrectResize {
    void SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

struct ImageResource;

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderGammaCorrectResize::SetupGeometry(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        ImageSpaceTexture_SetToDevice(source, 0);

    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    float* fallback = &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2.x;
    float* scale = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    scale[0] = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
    scale[1] = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace ns_BSImagespaceShaderGammaCorrectResize_SetupGeometry

// @f4 0x142806570  bsshader/shaders/BSImagespaceShaderHUDGlass.h:202
class BSImagespaceShaderHUDGlassClear;

void BSImagespaceShaderHUDGlassClear_SetupGeometry(BSImagespaceShaderHUDGlassClear*)
{
}

// @f4 0x142806580  bsshader/shaders/BSImagespaceShaderHUDGlass.h:159
namespace ns_BSImagespaceShaderHUDGlassMarkers_SetupGeometry {
struct MarkerLayout {
  unsigned char shaderData[0x58];
  unsigned char offsets[0x18];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  NiColorA &at(unsigned char offset) {
    return *reinterpret_cast<NiColorA *>(data + offset);
  }
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct DirtyMask {
  unsigned bits;
  void set(unsigned slot) { bits |= 1u << slot; }
};
struct MarkerBindings {
  char header[0x14];
  unsigned textureDirty;
  DirtyMask stateDirty;
  char rasterState[0x3a0 - 0x1c];
  unsigned textureMode[16];

  void *textures[16];
  unsigned minMip[16];
  char otherBindings[0x630 - 0x4a0];
  void *vertex;
  void *otherVertexBuffers[2];
  void *pixel;
};
struct MarkerRenderer {
  char rendererData[0x1b70];
  MarkerBindings bindings;
};

extern MarkerRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) MarkerRenderer *BSGraphics_pCurContext;
extern MarkerLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern NiColorA BSGraphics_Renderer_GetShaderConstantPointer_tmp_2, BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_VertexShader(MarkerRenderer *, MarkerLayout *, unsigned);
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_PixelShader(MarkerRenderer *, MarkerLayout *, unsigned);

static inline MarkerBindings &currentBindings() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}

static inline void mapConstants(ConstantGroup &group) {
  if (group.buffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }
}
static inline void unmapConstants(ConstantGroup &group) {
  if (group.buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.buffer, 0);
}

struct Texture {
  void *pSRView;
  char resource[0x34];
  unsigned char uiMinLOD;
};
struct BSImagespaceShaderHUDGlassMarkers {
  char shaderState[0x240];
  Texture *texture;
  float scale[2];
  NiColorA color;
  void SetupGeometry(BSRenderPass *pass);
};

// src: RTTI BSImagespaceShaderHUDGlassMarkers, geometry setup virtual.
void BSImagespaceShaderHUDGlassMarkers::SetupGeometry(BSRenderPass *pass) {
  MarkerLayout *layout = BSShader_pCurrentVertexShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  mapConstants(vertex);
  layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &pixel = *BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  mapConstants(pixel);
  unsigned char slot = BSShader_pCurrentVertexShader->offsets[16];
  NiColorA &uv = slot != 255 ? vertex.at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
  uv.r = scale[0];
  uv.g = scale[1];
  slot = BSShader_pCurrentPixelShader->offsets[0];
  NiColorA &color = slot != 255 ? pixel.at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
  color.r = this->color.r;
  color.g = this->color.g;
  color.b = this->color.b;
  color.a = this->color.a;
  BSGraphics_CheckCurrentThread();
  unmapConstants(vertex);
  unmapConstants(pixel);
  BSGraphics_CheckCurrentThread();
  MarkerBindings &state = currentBindings();
  if (vertex.buffer != state.vertex) {
    BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &vertex.buffer);
    state.vertex = vertex.buffer;
  }
  if (pixel.buffer != state.pixel) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &pixel.buffer);
    state.pixel = pixel.buffer;
  }
  MarkerBindings &mode = currentBindings();
  if (mode.textureMode[0] != 1) {
    mode.stateDirty.set(0);
    mode.textureMode[0] = 1;
  }
  Texture *value = texture;
  const unsigned slotIndex = 0;
  void *resource = value ? value->pSRView : 0;
  MarkerBindings &pipeline = currentBindings();
  if (pipeline.textures[slotIndex] != resource) {
    pipeline.textureDirty |= 1u << slotIndex;
    pipeline.textures[slotIndex] = resource;
    if (value && pipeline.minMip[slotIndex] != value->uiMinLOD) {
      pipeline.minMip[slotIndex] = value->uiMinLOD;
      pipeline.stateDirty.set(slotIndex);
    }
  }
}
}   // namespace ns_BSImagespaceShaderHUDGlassMarkers_SetupGeometry

// @f4 0x142806840  bsshader/shaders/bsimagespaceshadersslrblur.h:114
class BSImagespaceShaderSSLRBlurH;

void BSImagespaceShaderSSLRBlurH_SetupGeometry(BSImagespaceShaderSSLRBlurH*)
{
}

// @f4 0x142806850  bsshader/shaders/bsimagespaceshadersslrblur.h:193
namespace ns_BSImagespaceShaderSSLRBlurV_SetupGeometry {
class BSImagespaceShaderSSLRBlurV;

void BSImagespaceShaderSSLRBlurV_SetupGeometry(BSImagespaceShaderSSLRBlurV*)
{
}
}   // namespace ns_BSImagespaceShaderSSLRBlurV_SetupGeometry

// @f4 0x142806860  bsshader/shaders/BSImagespaceShaderSSLRPrepass.h:168
class BSImagespaceShaderSSLRPrepass;

void BSImagespaceShaderSSLRPrepass_SetupGeometry(BSImagespaceShaderSSLRPrepass*)
{
}

// @f4 0x142806870  bsshader/shaders/BSImagespaceShaderSSLRRaytracing.h:164
namespace ns_BSImagespaceShaderSSLRRaytracing_SetupGeometry {
class BSImagespaceShaderSSLRRaytracing;

void BSImagespaceShaderSSLRRaytracing_SetupGeometry(BSImagespaceShaderSSLRRaytracing*)
{
}
}   // namespace ns_BSImagespaceShaderSSLRRaytracing_SetupGeometry

// @f4 0x142806880  bsshader/shaders/bsimagespaceshadervls.h:893
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_BSImagespaceShaderVLSScatterAccum_SetupGeometry {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const float real_400ccccd;
extern const float BSImagespaceShaderVLSScatterAccum_SetupGeometry_vlsshadowpower;

typedef NiPoint4::NiPoint4Struct ShaderVector;

struct NiTransform {
    __m128 rows[4];

    NiTransform transpose() const {
        __m128 a = _mm_shuffle_ps(rows[0], rows[1], 0x44);
        __m128 b = _mm_shuffle_ps(rows[0], rows[1], 0xee);
        __m128 c = _mm_shuffle_ps(rows[2], rows[3], 0x44);
        __m128 d = _mm_shuffle_ps(rows[2], rows[3], 0xee);
        NiTransform transposed = {{_mm_shuffle_ps(a, c, 0x88), _mm_shuffle_ps(a, c, 0xdd),
                                    _mm_shuffle_ps(b, d, 0x88), _mm_shuffle_ps(b, d, 0xdd)}};
        return transposed;
    }
    __m128 apply(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), rows[3]);
        return _mm_add_ps(_mm_add_ps(w, y), _mm_add_ps(z, x));
    }
    __m128 point(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        return _mm_add_ps(_mm_add_ps(y, x), _mm_add_ps(z, rows[3]));
    }
};

struct __declspec(align(16)) StoredMatrix {
    ShaderVector rows[4];
    void storeProduct(const NiTransform &left, NiTransform right) {
        __m128 r0 = right.apply(left.rows[0]);
        __m128 r1 = right.apply(left.rows[1]);
        __m128 r2 = right.apply(left.rows[2]);
        __m128 r3 = right.apply(left.rows[3]);
        __m128 a = _mm_shuffle_ps(r0, r1, 0x44);
        __m128 b = _mm_shuffle_ps(r0, r1, 0xee);
        __m128 c = _mm_shuffle_ps(r2, r3, 0x44);
        __m128 d = _mm_shuffle_ps(r2, r3, 0xee);
        _mm_store_ps(&rows[0].x, _mm_shuffle_ps(a, c, 0x88));
        _mm_store_ps(&rows[1].x, _mm_shuffle_ps(a, c, 0xdd));
        _mm_store_ps(&rows[2].x, _mm_shuffle_ps(b, d, 0x88));
        _mm_store_ps(&rows[3].x, _mm_shuffle_ps(b, d, 0xdd));
    }
};

struct NiColor {
    float red, green, blue;
};
struct NiLight {
    char header[0x30];
    NiTransform projection;
    ShaderVector direction, coefficients;
    char settings[0x12c - 0x90];
    NiColor m_kDiff, m_kSpec;
    float m_fDimmer;
};

struct BSShadowFrustumLight;
struct LightMethods {
    void *baseMethods[4];
    void (*getTransform)(BSShadowFrustumLight *, unsigned, NiTransform *);
};

struct BSShadowLight {
    const LightMethods *methods;
    char sceneData[0x88];
    __declspec(align(16)) NiPoint3A bPointPosition;
    float fSpotParam[2];
    char geometry[0x10];
    NiLight *spLight;
    char lightData[0x1d8 - 0xc0];
    float fVolumetricLightIntensity;
    char falloff[0x200 - 0x1dc];
};
struct BSShadowFrustumLight {
    BSShadowLight base;
    float fNearClip, fFarClip;
};

struct BSImagespaceShaderVLSScatterAccum {
    virtual void SetupGeometry(BSRenderPass *__formal);
    char shaderState[0x238];
    BSShadowFrustumLight *pLight;
};

namespace BSGraphics {
enum ConstantGroupLevel { Geometry = 2 };
struct PixelShader {
    char header[0x58];
    unsigned char ConstantTable[32];
};
struct ConstantGroup {
    void *pBuffer;
    float *pData;
    bool DataIsCpuWorkBuffer;
};
union CameraPosition {
    __m128 simd;
    ShaderVector values;
};
struct DrawState {
    char previousBindings[0x648];
    void *pixelConstants;
    char cameraState[0x6b0 - 0x650];
    CameraPosition eye;
    char cameraMatrices[0x720 - 0x6c0];
    NiTransform view;
};
struct Context {
    char renderer[0x1b70];
    DrawState state;
};
}

using BSGraphics::Context;
using BSGraphics::PixelShader;
using BSGraphics::ConstantGroup;
using BSGraphics::DrawState;

struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct GraphicsContext;
struct GraphicsMethods {
    void *baseMethods[14];
    long (*Map)(GraphicsContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(GraphicsContext *, void *, unsigned);
    void (*PSSetConstantBuffers)(GraphicsContext *, unsigned, unsigned, void *const *);
};
struct GraphicsContext {
    const GraphicsMethods *methods;
};
extern __declspec(thread) GraphicsContext *BSGraphics_pContext;
extern __declspec(thread) Context *BSGraphics_pCurContext;
extern Context *BSGraphics_pDefaultContext;
extern PixelShader *BSShader_pCurrentPixelShader;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup &BSGraphics_Context_GetConstantBuffer_PixelShader(Context *self, PixelShader *apShader, BSGraphics::ConstantGroupLevel aeLevel);

struct NiPlane;
extern void NiPlane_ctor(NiPlane *);
struct NiPlane {
    float x, y, z, distance;
    NiPlane() {
        NiPlane_ctor(this);
    }
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned m_Pad[2];
};
extern void BSShadowLight_QClipPlanes(const BSShadowLight *self, unsigned auiMapIndex, NiFrustumPlanes &akPlanes);

static inline DrawState &drawState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void setConstant(ConstantGroup &group, unsigned slot, const ShaderVector &value) {
    unsigned char at = BSShader_pCurrentPixelShader->ConstantTable[slot];
    if (at != 0xff) {
        ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
        out->x = value.x;
        out->y = value.y;
        out->z = value.z;
        out->w = value.w;
    }
}
static inline void setConstant(ConstantGroup &group, unsigned slot, const __m128 &value) {
    unsigned char at = BSShader_pCurrentPixelShader->ConstantTable[slot];
    if (at != 0xff) {
        ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
        out->x = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[0]));
        out->y = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[1]));
        out->z = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[2]));
        out->w = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[3]));
    }
}

// src: PC_PDB_2019 0x142806880
void BSImagespaceShaderVLSScatterAccum::SetupGeometry(BSRenderPass *__formal) {
    PixelShader *layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup &group = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::Geometry);
    if (group.pBuffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.pBuffer, 0, 4, 0, &mapped);
        group.pData = static_cast<float *>(mapped.data);
    }
    NiTransform trans;
    this->pLight->base.methods->getTransform(this->pLight, 0, &trans);
    BSShadowFrustumLight *light = this->pLight;
    NiLight *shape = light->base.spLight;
    StoredMatrix proj;
    _mm_store_ps(&proj.rows[0].x, shape->projection.rows[0]);
    _mm_store_ps(&proj.rows[1].x, shape->projection.rows[1]);
    _mm_store_ps(&proj.rows[2].x, shape->projection.rows[2]);
    _mm_store_ps(&proj.rows[3].x, shape->projection.rows[3]);
    __m128 position = light->base.bPointPosition;
    NiTransform view = drawState().view.transpose();
    NiTransform pmat;
    const __m128 eye = drawState().eye.simd;
    pmat.rows[0] = _mm_load_ps(trans.rows[0].m128_f32);
    pmat.rows[1] = trans.rows[1];
    pmat.rows[2] = trans.rows[2];
    pmat.rows[3] = trans.rows[3];
    pmat.rows[3] = pmat.point(eye);
    proj.storeProduct(view, pmat);
    const ShaderVector &GlobalViewOrigin = drawState().eye.values;
    ShaderVector relative = {position.m128_f32[0] - GlobalViewOrigin.x, position.m128_f32[1] - GlobalViewOrigin.y,
                             position.m128_f32[2] - GlobalViewOrigin.z, shape->m_kSpec.red};
    ShaderVector positionType = {relative.x, relative.y, relative.z, 2.0f};
    ShaderVector coefficients = {shape->coefficients.x, shape->coefficients.y,
                                 shape->coefficients.z, light->base.fSpotParam[1]};
    ShaderVector direction = {shape->direction.x, shape->direction.y, shape->direction.z, 1.0f};
    ShaderVector projectX = {proj.rows[0].x, proj.rows[0].y, proj.rows[0].z, proj.rows[0].w};
    ShaderVector projectY = {proj.rows[1].x, proj.rows[1].y, proj.rows[1].z, proj.rows[1].w};
    NiTransform transposed = pmat.transpose();
    _mm_store_ps(&proj.rows[0].x, transposed.rows[0]);
    _mm_store_ps(&proj.rows[1].x, transposed.rows[1]);
    NiFrustumPlanes planes;
    planes.m_uiActivePlanes = 63;
    planes.m_uiBasePlaneStates = 63;
    BSShadowLight_QClipPlanes(&this->pLight->base, 0, planes);
    ShaderVector sampling = {0.01f, BSImagespaceShaderVLSScatterAccum_SetupGeometry_vlsshadowpower, 0.0f, 0.0f};
    light = this->pLight;
    shape = light->base.spLight;
    ShaderVector range = {32.0f, light->fFarClip, light->fNearClip, 1250000.0f};
    ShaderVector color;
    color.x = shape->m_kDiff.red;
    const float intensity = shape->m_fDimmer;
    color.x = powf(color.x, real_400ccccd);
    color.y = powf(shape->m_kDiff.green, real_400ccccd);
    color.z = powf(shape->m_kDiff.blue, real_400ccccd);
    color.w = light->base.fVolumetricLightIntensity;
    ShaderVector scaled;
    scaled.z = color.z * intensity;
    scaled.x = color.x * intensity;
    scaled.y = color.y * intensity;
    scaled.w = color.w;
    ShaderVector ones = {1.0f, 1.0f, 0.0f, 2.0f};
    ShaderVector dimensions = {512.0f, 128.0f, 0.0f, 0.0f};
    position.m128_f32[0] = color.x;
    setConstant(group, 0, relative);
    setConstant(group, 1, positionType);
    setConstant(group, 2, position);
    setConstant(group, 3, coefficients);
    setConstant(group, 4, ones);
    setConstant(group, 5, direction);
    setConstant(group, 6, range);
    setConstant(group, 7, projectX);
    setConstant(group, 8, projectY);
    setConstant(group, 9, proj.rows[2]);
    setConstant(group, 10, proj.rows[3]);
    setConstant(group, 11, sampling);
    setConstant(group, 12, proj.rows[0]);
    setConstant(group, 13, proj.rows[1]);
    setConstant(group, 14, dimensions);
    setConstant(group, 15, scaled);
    BSGraphics_CheckCurrentThread();
    if (group.pBuffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.pBuffer, 0);
    BSGraphics_CheckCurrentThread();
    DrawState &state = drawState();
    if (group.pBuffer != state.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &group.pBuffer);
        state.pixelConstants = group.pBuffer;
    }
}
}   // namespace ns_BSImagespaceShaderVLSScatterAccum_SetupGeometry
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x142807740  bsshader/shaders/bsimagespaceshadervls.h:692
namespace ns_BSImagespaceShaderVLSSliceScatterInterp_SetupGeometry {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderVLSSliceScatterInterp {
    void SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderVLSSliceScatterInterp::SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(0);
    if (index != UINT8_MAX) {
        float* size = slot->constants + index;
        size[0] = 512.0f;
        size[1] = 128.0f;
    }

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace ns_BSImagespaceShaderVLSSliceScatterInterp_SetupGeometry

// @f4 0x142807870  bsshader/shaders/bsimagespaceshadervls.h:397
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_BSImagespaceShaderVLSSliceScatterRay_SetupGeometry {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const float real_400ccccd;

typedef NiPoint4::NiPoint4Struct ShaderVector;

struct NiTransform {
    __m128 rows[4];

    NiTransform transpose() const {
        __m128 a = _mm_shuffle_ps(rows[0], rows[1], 0x44);
        __m128 b = _mm_shuffle_ps(rows[0], rows[1], 0xee);
        __m128 c = _mm_shuffle_ps(rows[2], rows[3], 0x44);
        __m128 d = _mm_shuffle_ps(rows[2], rows[3], 0xee);
        NiTransform transposed = {{_mm_shuffle_ps(a, c, 0x88), _mm_shuffle_ps(a, c, 0xdd),
                                    _mm_shuffle_ps(b, d, 0x88), _mm_shuffle_ps(b, d, 0xdd)}};
        return transposed;
    }
    __m128 apply(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), rows[3]);
        return _mm_add_ps(_mm_add_ps(w, y), _mm_add_ps(z, x));
    }
    __m128 point(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        return _mm_add_ps(_mm_add_ps(y, x), _mm_add_ps(z, rows[3]));
    }
};

struct __declspec(align(16)) StoredMatrix {
    ShaderVector rows[4];
    void storeProduct(const NiTransform &left, NiTransform right) {
        __m128 r0 = right.apply(left.rows[0]);
        __m128 r1 = right.apply(left.rows[1]);
        __m128 r2 = right.apply(left.rows[2]);
        __m128 r3 = right.apply(left.rows[3]);
        __m128 a = _mm_shuffle_ps(r0, r1, 0x44);
        __m128 b = _mm_shuffle_ps(r0, r1, 0xee);
        __m128 c = _mm_shuffle_ps(r2, r3, 0x44);
        __m128 d = _mm_shuffle_ps(r2, r3, 0xee);
        _mm_store_ps(&rows[0].x, _mm_shuffle_ps(a, c, 0x88));
        _mm_store_ps(&rows[1].x, _mm_shuffle_ps(a, c, 0xdd));
        _mm_store_ps(&rows[2].x, _mm_shuffle_ps(b, d, 0x88));
        _mm_store_ps(&rows[3].x, _mm_shuffle_ps(b, d, 0xdd));
    }
};

struct NiColor {
    float red, green, blue;
};
struct NiLight {
    char header[0x30];
    NiTransform projection;
    ShaderVector direction, coefficients;
    char settings[0x12c - 0x90];
    NiColor m_kDiff, m_kSpec;
    float m_fDimmer;
};

struct BSShadowFrustumLight;
struct LightMethods {
    void *baseMethods[4];
    void (*getTransform)(BSShadowFrustumLight *, unsigned, NiTransform *);
};

struct BSShadowLight {
    const LightMethods *methods;
    char sceneData[0x88];
    __declspec(align(16)) NiPoint3A bPointPosition;
    float fSpotParam[2];
    char geometry[0x10];
    NiLight *spLight;
    char lightData[0x1d8 - 0xc0];
    float fVolumetricLightIntensity;
    char falloff[0x200 - 0x1dc];
};
struct BSShadowFrustumLight {
    BSShadowLight base;
    float fNearClip, fFarClip;
};

struct BSImagespaceShaderVLSSliceScatterRay {
    virtual void SetupGeometry(BSRenderPass *__formal);
    char shaderState[0x238];
    BSShadowFrustumLight *pLight;
};

namespace BSGraphics {
enum ConstantGroupLevel { Geometry = 2 };
struct PixelShader {
    char header[0x58];
    unsigned char ConstantTable[32];
};
struct ConstantGroup {
    void *pBuffer;
    float *pData;
    bool DataIsCpuWorkBuffer;
};
union CameraPosition {
    __m128 simd;
    ShaderVector values;
};
struct DrawState {
    char previousBindings[0x648];
    void *pixelConstants;
    char cameraState[0x6b0 - 0x650];
    CameraPosition eye;
    char cameraMatrices[0x720 - 0x6c0];
    NiTransform view;
};
struct Context {
    char renderer[0x1b70];
    DrawState state;
};
}

using BSGraphics::Context;
using BSGraphics::PixelShader;
using BSGraphics::ConstantGroup;
using BSGraphics::DrawState;

struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct GraphicsContext;
struct GraphicsMethods {
    void *baseMethods[14];
    long (*Map)(GraphicsContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(GraphicsContext *, void *, unsigned);
    void (*PSSetConstantBuffers)(GraphicsContext *, unsigned, unsigned, void *const *);
};
struct GraphicsContext {
    const GraphicsMethods *methods;
};
extern __declspec(thread) GraphicsContext *BSGraphics_pContext;
extern __declspec(thread) Context *BSGraphics_pCurContext;
extern Context *BSGraphics_pDefaultContext;
extern PixelShader *BSShader_pCurrentPixelShader;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup &BSGraphics_Context_GetConstantBuffer_PixelShader(Context *self, PixelShader *apShader, BSGraphics::ConstantGroupLevel aeLevel);

struct NiPlane;
extern void NiPlane_ctor(NiPlane *);
struct NiPlane {
    float x, y, z, distance;
    NiPlane() {
        NiPlane_ctor(this);
    }
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned m_Pad[2];
};
extern void BSShadowLight_QClipPlanes(const BSShadowLight *self, unsigned auiMapIndex, NiFrustumPlanes &akPlanes);

static inline DrawState &drawState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void setConstant(ConstantGroup &group, unsigned slot, const ShaderVector &value) {
    unsigned char at = BSShader_pCurrentPixelShader->ConstantTable[slot];
    if (at != 0xff) {
        ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
        out->x = value.x;
        out->y = value.y;
        out->z = value.z;
        out->w = value.w;
    }
}
static inline void setConstant(ConstantGroup &group, unsigned slot, const __m128 &value) {
    unsigned char at = BSShader_pCurrentPixelShader->ConstantTable[slot];
    if (at != 0xff) {
        ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
        out->x = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[0]));
        out->y = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[1]));
        out->z = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[2]));
        out->w = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[3]));
    }
}

// src: PC_PDB_2019 0x142807870
void BSImagespaceShaderVLSSliceScatterRay::SetupGeometry(BSRenderPass *__formal) {
    PixelShader *layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup &group = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::Geometry);
    if (group.pBuffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.pBuffer, 0, 4, 0, &mapped);
        group.pData = static_cast<float *>(mapped.data);
    }
    NiTransform trans;
    this->pLight->base.methods->getTransform(this->pLight, 0, &trans);
    BSShadowFrustumLight *light = this->pLight;
    NiLight *shape = light->base.spLight;
    StoredMatrix proj;
    _mm_store_ps(&proj.rows[0].x, shape->projection.rows[0]);
    _mm_store_ps(&proj.rows[1].x, shape->projection.rows[1]);
    _mm_store_ps(&proj.rows[2].x, shape->projection.rows[2]);
    _mm_store_ps(&proj.rows[3].x, shape->projection.rows[3]);
    __m128 position = light->base.bPointPosition;
    NiTransform view = drawState().view.transpose();
    NiTransform pmat;
    const __m128 eye = drawState().eye.simd;
    pmat.rows[0] = _mm_load_ps(trans.rows[0].m128_f32);
    pmat.rows[1] = trans.rows[1];
    pmat.rows[2] = trans.rows[2];
    pmat.rows[3] = trans.rows[3];
    pmat.rows[3] = pmat.point(eye);
    proj.storeProduct(view, pmat);
    const ShaderVector &GlobalViewOrigin = drawState().eye.values;
    ShaderVector relative = {position.m128_f32[0] - GlobalViewOrigin.x, position.m128_f32[1] - GlobalViewOrigin.y,
                             position.m128_f32[2] - GlobalViewOrigin.z, shape->m_kSpec.red};
    ShaderVector positionType = {relative.x, relative.y, relative.z, 2.0f};
    ShaderVector coefficients = {shape->coefficients.x, shape->coefficients.y,
                                 shape->coefficients.z, light->base.fSpotParam[1]};
    ShaderVector direction = {shape->direction.x, shape->direction.y, shape->direction.z, 1.0f};
    ShaderVector projectX = {proj.rows[0].x, proj.rows[0].y, proj.rows[0].z, proj.rows[0].w};
    ShaderVector projectY = {proj.rows[1].x, proj.rows[1].y, proj.rows[1].z, proj.rows[1].w};
    NiTransform transposed = pmat.transpose();
    _mm_store_ps(&proj.rows[0].x, transposed.rows[0]);
    _mm_store_ps(&proj.rows[1].x, transposed.rows[1]);
    NiFrustumPlanes planes;
    planes.m_uiActivePlanes = 63;
    planes.m_uiBasePlaneStates = 63;
    BSShadowLight_QClipPlanes(&this->pLight->base, 0, planes);
    light = this->pLight;
    shape = light->base.spLight;
    ShaderVector range = {32.0f, light->fFarClip, light->fNearClip, 1250000.0f};
    ShaderVector color;
    color.x = shape->m_kDiff.red;
    const float intensity = shape->m_fDimmer;
    color.x = powf(color.x, real_400ccccd);
    color.y = powf(shape->m_kDiff.green, real_400ccccd);
    color.z = powf(shape->m_kDiff.blue, real_400ccccd);
    color.w = light->base.fVolumetricLightIntensity;
    ShaderVector scaled;
    scaled.z = color.z * intensity;
    scaled.x = color.x * intensity;
    scaled.y = color.y * intensity;
    scaled.w = color.w;
    ShaderVector ones = {1.0f, 1.0f, 0.0f, 2.0f};
    ShaderVector sampling = {0.01f, 4.0f, 666.0f, 555.0f};
    ShaderVector dimensions = {512.0f, 128.0f, 0.0f, 0.0f};
    position.m128_f32[0] = color.x;
    setConstant(group, 0, relative);
    setConstant(group, 1, positionType);
    setConstant(group, 2, position);
    setConstant(group, 3, coefficients);
    setConstant(group, 4, ones);
    setConstant(group, 5, direction);
    setConstant(group, 6, range);
    setConstant(group, 7, projectX);
    setConstant(group, 8, projectY);
    setConstant(group, 9, proj.rows[2]);
    setConstant(group, 10, proj.rows[3]);
    setConstant(group, 11, sampling);
    setConstant(group, 12, proj.rows[0]);
    setConstant(group, 13, proj.rows[1]);
    setConstant(group, 14, dimensions);
    setConstant(group, 15, scaled);
    BSGraphics_CheckCurrentThread();
    if (group.pBuffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.pBuffer, 0);
    BSGraphics_CheckCurrentThread();
    DrawState &state = drawState();
    if (group.pBuffer != state.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &group.pBuffer);
        state.pixelConstants = group.pBuffer;
    }
}
}   // namespace ns_BSImagespaceShaderVLSSliceScatterRay_SetupGeometry
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x1428081e0  bsshader/shaders/bsimagespaceshadervls.h:283
namespace ns_BSImagespaceShaderVLSSliceStencil_SetupGeometry {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderVLSSliceStencil {
    void SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_PixelShader(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderVLSSliceStencil::SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(0);
    if (index != UINT8_MAX) {
        float* size = slot->constants + index;
        size[0] = 0.0f;
        size[1] = 0.0f;
        size[2] = 512.0f;
        size[3] = 128.0f;
    }

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace ns_BSImagespaceShaderVLSSliceStencil_SetupGeometry

// @f4 0x142808320  bsshader/shaders/BSImagespaceShaderCopy.h:444
void* BSShader_BeginTechnique(void* object, void* a, void* b, void* c, uint32_t d);

// Calls BSShader_BeginTechnique with every other argument zero.
void* BSImagespaceShaderCopyShadowMapToArray_SetupTechnique(void* object)
{
    return BSShader_BeginTechnique(object, 0, 0, 0, 0);
}

// @f4 0x142808340  bsshader/shaders/BSImagespaceShaderCopy.h:286
namespace ns_BSImagespaceShaderCopyStencil_SetupTechnique {
void* BSShader_BeginTechnique(void* object, void* a, void* b, void* c, uint32_t d);

// Calls BSShader_BeginTechnique with every other argument zero.
void* BSImagespaceShaderCopyStencil_SetupTechnique(void* object)
{
    return BSShader_BeginTechnique(object, 0, 0, 0, 0);
}
}   // namespace ns_BSImagespaceShaderCopyStencil_SetupTechnique

// @f4 0x142808360  bsshader/shaders/BSImagespaceShaderCopy.h:364
void* BSShader_BeginTechnique(void* object, void* a, void* b, void* c, uint32_t d);

// Calls BSShader_BeginTechnique with every other argument zero.
void* BSImagespaceShaderCopyWaterMask_SetupTechnique(void* object)
{
    return BSShader_BeginTechnique(object, 0, 0, 0, 0);
}

// @f4 0x142808380  bsshader/shaders/BSImagespaceShaderCopy.h:222
namespace ns_BSImagespaceShaderDownsampleDepth_SetupTechnique {
struct ShaderState {
    unsigned dirtyFlags;
    char unknown[0xcc];
    unsigned samplerMode;
};

struct ShaderContext {
    char unknown[0x1b70];
    ShaderState state;
};

struct BSImagespaceShaderDownsampleDepth;
bool BSShader_BeginTechnique(BSImagespaceShaderDownsampleDepth*, unsigned, unsigned, unsigned, unsigned);
extern __declspec(thread) ShaderContext* BSGraphics_pCurContext;
extern ShaderContext* BSGraphics_pDefaultContext;
extern unsigned BSImagespaceShader_kAlphaBlendWriteMode;

struct BSImagespaceShaderDownsampleDepth {
    bool SetupTechnique();
};

bool BSImagespaceShaderDownsampleDepth::SetupTechnique()
{
    const bool active = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (active) {
        ShaderState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        const unsigned mode = BSImagespaceShader_kAlphaBlendWriteMode;
        if (state.samplerMode != mode) {
            state.dirtyFlags |= 0x10;
            state.samplerMode = mode;
        }
    }
    return active;
}
}   // namespace ns_BSImagespaceShaderDownsampleDepth_SetupTechnique

// @f4 0x1428083f0  bsshader/shaders/bsimagespaceshadersslrblur.h:69
namespace ns_BSImagespaceShaderSSLRBlurH_SetupTechnique {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

struct ContextMethods {
    void* deviceMethods[7];
    void (*VSSetConstantBuffers)(void*, unsigned, unsigned, void**);
    void* shaderMethods[7];
    void (*Unmap)(void*, void*, unsigned);
};
struct DeviceContext {
    ContextMethods* methods;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};
struct VertexShaderInfo {
    unsigned char shaderData[0x69];
    unsigned char constantIndex;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern RenderPassContext* BSGraphics_pDefaultContext;
extern VertexShaderInfo* BSShader_pCurrentVertexShader;
extern void* BSShader_pCurrentPixelShader;
extern char BSGraphics_gRenderer;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

extern RenderTargetManager BSGraphics_gRenderTargetManager;

extern bool BSShader_BeginTechnique(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void* self, void* apShader, int aeLevel);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* self);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* self);
extern void BSGraphics_CheckCurrentThread();

class BSImagespaceShaderSSLRBlurH : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428083f0
bool BSImagespaceShaderSSLRBlurH::SetupTechnique(unsigned int)
{
    bool success = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (!BSShader_pCurrentPixelShader)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 5, false);
        if (BSShader_pCurrentVertexShader->constantIndex != 0xff) {
            ConstantGroup* group = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
            unsigned char index = BSShader_pCurrentVertexShader->constantIndex;
            float* constants = index != 0xff ? group->data + index : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
            constants[0] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
            constants[1] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
            BSGraphics_CheckCurrentThread();
            if (group->buffer)
                BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
            BSGraphics_CheckCurrentThread();
            RenderPassState& state = CurrentPassState();
            if (group->buffer != state.geometryConstantBuffer) {
                BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 0, 1, &group->buffer);
                state.geometryConstantBuffer = group->buffer;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 1, 5, false);
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[0] != 0) {
                state.samplerDirty |= 1;
                state.addressMode[0] = 0;
            }
            if (state.filterMode[0] != 1) {
                state.samplerDirty |= 1;
                state.filterMode[0] = 1;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[1] != 0) {
                state.samplerDirty |= 2;
                state.addressMode[1] = 0;
            }
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace ns_BSImagespaceShaderSSLRBlurH_SetupTechnique

// @f4 0x1428086a0  bsshader/shaders/bsimagespaceshadersslrblur.h:162
namespace ns_BSImagespaceShaderSSLRBlurV_SetupTechnique {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;
extern void* BSShader_pCurrentPixelShader;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

extern RenderTargetManager BSGraphics_gRenderTargetManager;

extern bool BSShader_BeginTechnique(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);

class BSImagespaceShaderSSLRBlurV : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428086a0
bool BSImagespaceShaderSSLRBlurV::SetupTechnique(unsigned int)
{
    bool success = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (!BSShader_pCurrentPixelShader)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 6, false);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 1, 5, false);
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[0] != 0) {
                state.samplerDirty |= 1;
                state.addressMode[0] = 0;
            }
            if (state.filterMode[0] != 1) {
                state.samplerDirty |= 1;
                state.filterMode[0] = 1;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[1] != 0) {
                state.samplerDirty |= 2;
                state.addressMode[1] = 0;
            }
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace ns_BSImagespaceShaderSSLRBlurV_SetupTechnique

// @f4 0x142808840  bsshader/shaders/BSImagespaceShaderSSLRPrepass.h:84
namespace ns_BSImagespaceShaderSSLRPrepass_SetupTechnique {
// Sets up the render state for an image-space pass: fills the pass's pixel constants
// (target size, a screen value and three fixed colour rows), binds the constant buffer
// and sets the depth, stencil, raster and sampler states the pass needs.

struct ShaderLayout {
    uint8_t header[0x58];
    uint8_t sizeSlot;
    uint8_t colorSlotA;
    uint8_t colorSlotB;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Device;
struct DeviceOps {
    void* methods[15];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x14];
    uint32_t samplersDirty;
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t unkB0;
    uint32_t stencilRef;
    uint8_t unkB8[0x10];
    uint32_t alphaBlend;
    uint32_t unkCC;
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    uint8_t unk3E0[0x258];
    void* pixelBuffers[3];

    void SetDepthMode(uint32_t mode)
    {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }
    void SetStencil(uint32_t mode, uint32_t ref)
    {
        if (stencilMode != mode || stencilRef != ref) {
            dirty |= 4;
            stencilMode = mode;
            stencilRef = ref;
        }
    }
    void SetAlphaBlend(uint32_t mode)
    {
        if (alphaBlend != mode) {
            dirty |= 0x10;
            alphaBlend = mode;
        }
    }
    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void SetSampler(uint32_t slot, uint32_t address, uint32_t filter)
    {
        SetAddressMode(slot, address);
        SetFilterMode(slot, filter);
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

struct Float2 {
    float x;
    float y;
};

struct ScreenInfo {
    uint8_t unk000[0x170];
    Float2 value;
};

extern __declspec(thread) Renderer* BSGraphics_pCurContext;
extern __declspec(thread) Device* BSGraphics_pContext;
extern Renderer* BSGraphics_pDefaultContext;
extern ShaderLayout* BSShader_pCurrentPixelShader;
extern ScreenInfo* BSShaderManager_spCamera;
extern uint32_t BSImagespaceShader_kAlphaBlendWriteMode;
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;
extern float fSSLRIntensity_uValue_str;
extern float fSSLRAngleThreshold_uValue_str;
extern float fSSLREdgeFadeFactor_uValue_str;
extern float fSSLRVerticalBlurPower_uValue_str;
extern float fSSLRVerticalAlignmentPower_uValue_str;
extern float fSSLRRayStepScale_uValue_str;
extern float fSSLRBlendingPower_uValue_str;
extern float fSSLRVerticalStretchingPower_uValue_str;

bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(void* owner, ShaderLayout* layout, uint32_t index);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* target);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* target);
void BSGraphics_CheckCurrentThread();
void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(void* target, uint32_t a, uint32_t b);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* target);

static inline RenderState& State()
{
    if (BSGraphics_pCurContext)
        return BSGraphics_pCurContext->state;
    return BSGraphics_pDefaultContext->state;
}

bool BSImagespaceShaderSSLRPrepass_SetupTechnique(void* pass)
{
    bool ready = BSShader_BeginTechnique(pass, 0, 0, 0, 0);
    if (ready)
        State().SetRasterMode(BSImagespaceShader_kAlphaBlendWriteMode);
    if (BSShader_pCurrentPixelShader) {
        ConstantGroup* group = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
        if (BSShader_pCurrentPixelShader->sizeSlot != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->sizeSlot];
            c[0] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
            c[1] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
            float y = BSShaderManager_spCamera->value.y;
            c[2] = BSShaderManager_spCamera->value.x;
            c[3] = y;
        }
        if (BSShader_pCurrentPixelShader->colorSlotA != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->colorSlotA];
            c[0] = fSSLRIntensity_uValue_str;
            c[1] = fSSLRAngleThreshold_uValue_str;
            c[2] = fSSLREdgeFadeFactor_uValue_str;
            c[3] = fSSLRVerticalBlurPower_uValue_str;
        }
        if (BSShader_pCurrentPixelShader->colorSlotB != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->colorSlotB];
            c[0] = fSSLRVerticalAlignmentPower_uValue_str;
            c[1] = fSSLRRayStepScale_uValue_str;
            c[2] = fSSLRBlendingPower_uValue_str;
            c[3] = fSSLRVerticalStretchingPower_uValue_str;
        }
        BSGraphics_CheckCurrentThread();
        if (group->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, group->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState& state = State();
        if (group->buffer != state.pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, group);
            state.pixelBuffers[0] = group->buffer;
        }
        State().SetDepthMode(0);
        State().SetAlphaBlend(0);
        State().SetRasterMode(2);
        BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 1);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 1, 0x1b, 0);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 2, 0x1d, 0);
        State().SetSampler(0, 0, 0);
        State().SetSampler(1, 0, 0);
        State().SetSampler(2, 0, 2);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        State().SetDepthMode(0);
        State().SetStencil(0xc, 0);
    }
    return ready;
}
}   // namespace ns_BSImagespaceShaderSSLRPrepass_SetupTechnique

// @f4 0x142808cd0  bsshader/shaders/BSImagespaceShaderSSLRRaytracing.h:82
namespace ns_BSImagespaceShaderSSLRRaytracing_SetupTechnique {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState
{
    uint32_t dirtyFlags;           // 0x000
    uint32_t unk004[5];                  // 0x004
    uint32_t samplerChangedMask;           // 0x018
    uint8_t unk01c[0xa8 - 0x1c];
    uint32_t unk0a8;                     // 0x0a8 (flag 4)
    uint8_t unk0ac[0xc8 - 0xac];
    uint32_t unk0c8;                     // 0x0c8 (flag 0x10)
    uint32_t unk0cc;                     // 0x0cc
    uint32_t unk0d0;                     // 0x0d0 (flag 0x10)
    uint8_t unk0d4[0x360 - 0xd4];
    uint32_t samplerWrapModes[16];    // 0x360
    uint32_t samplerFilters[16];     // 0x3a0
    uint8_t unk3e0[0x638 - 0x3e0];
    void* activeShader;                 // 0x638
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext
{
    uint8_t unk0000[0x1b70];
    ShadowState stateBlock;     // 0x1b70
};

// A compiled shader with its constant buffer.
struct ShaderProgram
{
    void* shader;                        // 0x00
    float* constants;                    // 0x08
};

// The device context the renderer issues its calls through.
class ID3D11DeviceContext
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void SetShader(void* shader, void* classInstances);              // 0x78
    virtual void SetConstants(int start, int count, ShaderProgram* program); // 0x80
};

// The pass's shader description: the constant slot of each parameter group.
struct PassShaderInfo
{
    uint8_t unk00[0x58];
    uint8_t viewportSlot;                // 0x58
    uint8_t colorScaleSlot;              // 0x59
    uint8_t colorBiasSlot;               // 0x5a
};

// The camera's near and far planes.
struct RenderCameraState
{
    uint8_t unk000[0x170];
    float nearPlane;                     // 0x170
    float farPlane;                      // 0x174
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern const uint32_t BSImagespaceShader_kAlphaBlendWriteMode;
extern PassShaderInfo* BSShader_pCurrentPixelShader;
extern RenderCameraState* BSShaderManager_spCamera;
extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern const float fSSLRIntensity_uValue_str;
extern const float fSSLRAngleThreshold_uValue_str;
extern const float fSSLREdgeFadeFactor_uValue_str;
extern const float fSSLRVerticalBlurPower_uValue_str;
extern const float fSSLRVerticalAlignmentPower_uValue_str;
extern const float fSSLRRayStepScale_uValue_str;
extern const float fSSLRBlendingPower_uValue_str;
extern const float fSSLRVerticalStretchingPower_uValue_str;

bool BSShader_BeginTechnique(void* pass, void* arg1, void* arg2, void* arg3, int flags);
ShaderProgram* BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(void* cache, PassShaderInfo* info, int flags);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* state);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* state);
void BSGraphics_CheckCurrentThread();
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* state, int slot, int mode, int flags);

static inline ShadowState* GetShadowState()
{
    RenderContext* context = BSGraphics_pCurContext;
    return context != NULL ? &context->stateBlock : &BSGraphics_pDefaultContext->stateBlock;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

static inline void SetShadowStateC8(uint32_t value)
{
    ShadowState* state = GetShadowState();
    if (state->unk0c8 != value)
    {
        state->dirtyFlags |= 0x10;
        state->unk0c8 = value;
    }
}

static inline void SetShadowStateD0(const uint32_t& value)
{
    ShadowState* state = GetShadowState();
    const uint32_t mode = value;
    if (state->unk0d0 != mode)
    {
        state->dirtyFlags |= 0x10;
        state->unk0d0 = mode;
    }
}

static inline void SetSampler(uint32_t slot, uint32_t addressMode, uint32_t filterMode)
{
    ShadowState* state = GetShadowState();
    if (state->samplerWrapModes[slot] != addressMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerWrapModes[slot] = addressMode;
    }
    if (state->samplerFilters[slot] != filterMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerFilters[slot] = filterMode;
    }
}

// Sets up the pass: its rasterizer state, the shader and its constants
// (viewport size, camera planes, color scale and bias), and the samplers.
bool BSImagespaceShaderSSLRRaytracing_SetupTechnique(void* pass)
{
    const bool ready = BSShader_BeginTechnique(pass, NULL, NULL, NULL, 0);
    if (ready)
        SetShadowStateD0(BSImagespaceShader_kAlphaBlendWriteMode);

    if (BSShader_pCurrentPixelShader == NULL)
        return ready;

    ShaderProgram* program = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
    const uint8_t viewportSlot = BSShader_pCurrentPixelShader->viewportSlot;
    if (viewportSlot != 0xff)
    {
        float* values = &program->constants[viewportSlot];
        values[0] = static_cast<float>(BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager));
        values[1] = static_cast<float>(BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager));
        const RenderCameraState* camera = BSShaderManager_spCamera;
        const float nearPlane = camera->nearPlane;
        const float farPlane = camera->farPlane;
        values[2] = nearPlane;
        values[3] = farPlane;
    }
    const uint8_t colorScaleSlot = BSShader_pCurrentPixelShader->colorScaleSlot;
    if (colorScaleSlot != 0xff)
    {
        float* values = &program->constants[colorScaleSlot];
        values[0] = fSSLRIntensity_uValue_str;
        values[1] = fSSLRAngleThreshold_uValue_str;
        values[2] = fSSLREdgeFadeFactor_uValue_str;
        values[3] = fSSLRVerticalBlurPower_uValue_str;
    }
    const uint8_t colorBiasSlot = BSShader_pCurrentPixelShader->colorBiasSlot;
    if (colorBiasSlot != 0xff)
    {
        float* values = &program->constants[colorBiasSlot];
        values[0] = fSSLRVerticalAlignmentPower_uValue_str;
        values[1] = fSSLRRayStepScale_uValue_str;
        values[2] = fSSLRBlendingPower_uValue_str;
        values[3] = fSSLRVerticalStretchingPower_uValue_str;
    }

    BSGraphics_CheckCurrentThread();
    if (program->shader != NULL)
        BSGraphics_pContext->SetShader(program->shader, NULL);
    BSGraphics_CheckCurrentThread();

    ShadowState* state = GetShadowState();
    if (program->shader != state->activeShader)
    {
        BSGraphics_pContext->SetConstants(0, 1, program);
        state->activeShader = program->shader;
    }

    SetShadowStateA8(0);
    SetShadowStateC8(0);
    SetShadowStateD0(2);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 40, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 1, 4, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 2, 8, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 3, 2, 0);
    SetSampler(0, 0, 0);
    SetSampler(1, 0, 2);
    SetSampler(2, 0, 0);
    SetSampler(3, 0, 2);
    return ready;
}
}   // namespace ns_BSImagespaceShaderSSLRRaytracing_SetupTechnique

// @f4 0x142809130  bsshader/ImageSpaceEffect.h:65
namespace ns_ImageSpaceEffect_UpdateComputeShaderParam {
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_UpdateComputeShaderParam(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace ns_ImageSpaceEffect_UpdateComputeShaderParam

// @f4 0x142809140  bsshader/ImageSpaceEffect.h:185
class BSImagespaceShaderVatsTargetDebug;

bool ImageSpaceEffect_UpdateParams(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}

// @f4 0x142809150  bsshader/ImageSpaceEffect.h:101
uint32_t ImageSpaceEffect_UseDynamicResolution(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0xa8);
}

// @f4 0x142b4b290  bsshader/ImageSpaceManager.cpp:131
extern char ImageSpaceManager_kBaseDataLock;
void BSReadWriteLock_ctor(void *object);

void init_ImageSpaceManager_kBaseDataLock() { BSReadWriteLock_ctor(&ImageSpaceManager_kBaseDataLock); }

// @f4 0x142b4b2a0  bsshader/ImageSpaceManager.cpp:130
namespace ns_init_ImageSpaceManager_kInitBaseData {
extern unsigned char ImageSpaceManager_kInitBaseData[];
void ImageSpaceBaseData_ctor(void*);

void init_ImageSpaceManager_kInitBaseData()
{
    ImageSpaceBaseData_ctor(ImageSpaceManager_kInitBaseData);
}
}   // namespace ns_init_ImageSpaceManager_kInitBaseData

// @f4 0x142b4b2b0  bsshader/ImageSpaceManager.cpp:1450
extern unsigned char PushedData[];
void ImageSpaceBaseData_ctor(void*);

void init_PushedData()
{
    ImageSpaceBaseData_ctor(PushedData);
}
