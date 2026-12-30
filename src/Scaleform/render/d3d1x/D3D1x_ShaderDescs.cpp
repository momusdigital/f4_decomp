// Functions of Scaleform/render/d3d1x/D3D1x_ShaderDescs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "enums/Scaleform_Render_D3D1x_ShaderDesc.h"

// @f4 0x142340de0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59874
namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_ComputeIndex[][4];
extern void* Scaleform_Render_D3D1x_ComputeShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return Scaleform_Render_D3D1x_ComputeShaderDesc_Descs[ShaderIndexingData_0_0_ComputeIndex[k][ver].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetDesc

// @f4 0x142340e20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59791
namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_DomainIndex[][4];
extern void* Scaleform_Render_D3D1x_DomainShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return Scaleform_Render_D3D1x_DomainShaderDesc_Descs[ShaderIndexingData_0_0_DomainIndex[k][ver].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetDesc

// @f4 0x142340e60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59542
namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_FragIndex[][4];
extern void* Scaleform_Render_D3D1x_FragShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return Scaleform_Render_D3D1x_FragShaderDesc_Descs[ShaderIndexingData_0_0_FragIndex[k][ver].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetDesc

// @f4 0x142340ea0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59625
namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_GeometryIndex[][4];
extern void* Scaleform_Render_D3D1x_GeometryShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return Scaleform_Render_D3D1x_GeometryShaderDesc_Descs[ShaderIndexingData_0_0_GeometryIndex[k][ver].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetDesc

// @f4 0x142340ee0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59708
namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_HullIndex[][4];
extern void* Scaleform_Render_D3D1x_HullShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return Scaleform_Render_D3D1x_HullShaderDesc_Descs[ShaderIndexingData_0_0_HullIndex[k][ver].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetDesc

// @f4 0x142340f20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:39531
namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetDesc {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData[][4];
extern void* Scaleform_Render_D3D1x_VertexShaderDesc_Descs[];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
void* LookupTablePointer(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return Scaleform_Render_D3D1x_VertexShaderDesc_Descs[ShaderIndexingData[k][ver].value]; }
}   // namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetDesc

// @f4 0x142340fc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59879
namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_ComputeIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return ShaderIndexingData_0_0_ComputeIndex[k][ver].value; }
}   // namespace ns_Scaleform_Render_D3D1x_ComputeShaderDesc_GetShaderIndex

// @f4 0x142340ff0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59796
namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_DomainIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return ShaderIndexingData_0_0_DomainIndex[k][ver].value; }
}   // namespace ns_Scaleform_Render_D3D1x_DomainShaderDesc_GetShaderIndex

// @f4 0x142341020  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59547
namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_FragIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return ShaderIndexingData_0_0_FragIndex[k][ver].value; }
}   // namespace ns_Scaleform_Render_D3D1x_FragShaderDesc_GetShaderIndex

// @f4 0x142341050  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59630
namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_GeometryIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return ShaderIndexingData_0_0_GeometryIndex[k][ver].value; }
}   // namespace ns_Scaleform_Render_D3D1x_GeometryShaderDesc_GetShaderIndex

// @f4 0x142341080  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:59713
namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData_0_0_HullIndex[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return ShaderIndexingData_0_0_HullIndex[k][ver].value; }
}   // namespace ns_Scaleform_Render_D3D1x_HullShaderDesc_GetShaderIndex

// @f4 0x1423410b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:125
namespace ns_Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex {
// Index into the glyph atlas records. Record zero is the fallback glyph.
int32_t Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(int32_t type)
{
    switch (type) {
    case Scaleform::Render::D3D1x::ShaderDesc::ST_base_Mul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_base_Batch: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_base_Instanced: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGEAlphaTexDensity;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGCxformAcEAlphaInv;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTG: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTG;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGEAlphaTexDensity;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGTexTGCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGTexTGCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGTexTGCxformAcEAlphaInv;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexEAlphaTexDensity;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexTGVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexTGVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexTGVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexTGVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexTGVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexTGVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexTGVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexTGVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexTGVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexTGVertexCxformAcEAlphaInv;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Vertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_Vertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertex: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertex;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformEAlphaInv;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_VertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_VertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dVertexCxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dVertexCxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dVertexCxformAcEAlphaInv;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_base_text: return Scaleform::Render::D3D1x::ShaderDesc::STI_Solid;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_SolidMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_SolidMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchSolid: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchSolid;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchSolidMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchSolidMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedSolid: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedSolid;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedSolidMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedSolidMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dSolid: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dSolid;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dSolidMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dSolidMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dSolid: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dSolid;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dSolidMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dSolidMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dSolid: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dSolid;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dSolidMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dSolidMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_SolidInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_SolidInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchSolidInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchSolidInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedSolidInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedSolidInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dSolidInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dSolidInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dSolidInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dSolidInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dSolidInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dSolidInv;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Text: return Scaleform::Render::D3D1x::ShaderDesc::STI_Text;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TextMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TextMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchText: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchText;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTextMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTextMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedText: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedText;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTextMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTextMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dText: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dText;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTextMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTextMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dText: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dText;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTextMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTextMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dText: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dText;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTextMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTextMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TextInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TextInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTextInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTextInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTextInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTextInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTextInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTextInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTextInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTextInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTextInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTextInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TextTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TextTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTextTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTextTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTextTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTextTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTextTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTextTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTextTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTextTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTextTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTextTexDensity;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexUVInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexUVInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexUVInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexUVInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexUVInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexUVInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexUVInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexUVInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexUVInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexUVInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexUVInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexUVInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexUVCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexUVCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexUVCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexUVCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexUVCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexUVCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexUVCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexUVCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexUVCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexUVCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexUVCxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexUVCxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchTexUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchTexUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedTexUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedTexUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dTexUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dTexUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dTexUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dTexUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dTexUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dTexUVTexDensity;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_base_video: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUV: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUV;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVEAlphaTexDensity;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVCxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVCxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVCxformAcEAlphaMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVA: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVA;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVAMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVAMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVA: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVA;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVAMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVAMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVA: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVA;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVAMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVAMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVA: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVA;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVAMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVAMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVA: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVA;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVAMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVAMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVA: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVA;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVAMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVAMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxform: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxform;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVAEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVAEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVAEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVAEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVAEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVAEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVAEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVAEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVAEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVAEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVAEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVAEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVAEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVAEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVAEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVAEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVAEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVAEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVAEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVAEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVAEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVAEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVAEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVAEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVAInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVAInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVAInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVAInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVAInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVAInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVAInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVAInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVAInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVAInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVAInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVAInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVAEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVAEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVAEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVAEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVAEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVAEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVAEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVAEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVAEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVAEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVAEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVAEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVATexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVATexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVATexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVATexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVATexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVATexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVATexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVATexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVATexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVATexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVATexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVATexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVAEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVAEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVAEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVAEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVAEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVAEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVAEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVAEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVAEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVAEAlphaTexDensity;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVAEAlphaTexDensity: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVAEAlphaTexDensity;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformAc: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformAcEAlphaMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformAcInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformAcInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_YUVACxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_YUVACxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchYUVACxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchYUVACxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedYUVACxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedYUVACxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Position3dYUVACxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_Position3dYUVACxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BatchPosition3dYUVACxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_BatchPosition3dYUVACxformAcEAlphaInv;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_InstancedPosition3dYUVACxformAcEAlphaInv: return Scaleform::Render::D3D1x::ShaderDesc::STI_InstancedPosition3dYUVACxformAcEAlphaInv;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_cmatrix: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCMatrixAc;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCMatrixAcMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCMatrixAcMul;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCMatrixAcEAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCMatrixAcEAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_TexTGCMatrixAcEAlphaMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_TexTGCMatrixAcEAlphaMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_blurs: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box1Blur;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box1BlurMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box1BlurMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2Blur: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2Blur;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2BlurMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2BlurMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_shadows: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2Shadow;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowKnockout: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowKnockout;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowKnockoutMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowKnockoutMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2Shadowonly: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2Shadowonly;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowonlyMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowonlyMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowonlyHighlight: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowonlyHighlight;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowonlyHighlightMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowonlyHighlightMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2FullShadowHighlight: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2FullShadowHighlight;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2FullShadowHighlightMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2FullShadowHighlightMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadowHighlight: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadowHighlight;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadowHighlightMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadowHighlightMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadowHighlightKnockout: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadowHighlightKnockout;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadowHighlightKnockoutMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadowHighlightKnockoutMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowHighlight: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowHighlight;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowHighlightMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowHighlightMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowHighlightKnockout: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowHighlightKnockout;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2ShadowHighlightKnockoutMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2ShadowHighlightKnockoutMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadow: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadow;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadowMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadowMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadowKnockout: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadowKnockout;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_Box2InnerShadowKnockoutMul: return Scaleform::Render::D3D1x::ShaderDesc::STI_Box2InnerShadowKnockoutMul;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_DisplacementMap: return Scaleform::Render::D3D1x::ShaderDesc::STI_DisplacementMap;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_DisplacementMapDMColor: return Scaleform::Render::D3D1x::ShaderDesc::STI_DisplacementMapDMColor;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_DisplacementMapDMIgnore: return Scaleform::Render::D3D1x::ShaderDesc::STI_DisplacementMapDMIgnore;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_DrawableCopyPixels: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableCopyPixels;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_DrawableCopyPixelsNoDestAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableCopyPixelsNoDestAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_DrawableCopyPixelsMergeAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableCopyPixelsMergeAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_DrawableCopyPixelsAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableCopyPixelsAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_DrawableCopyPixelsAlphaNoDestAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableCopyPixelsAlphaNoDestAlpha;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_DrawableCopyPixelsAlphaMergeAlpha: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableCopyPixelsAlphaMergeAlpha;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_DrawableMerge: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableMerge;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_DrawableCompare: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawableCompare;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_DrawablePaletteMap: return Scaleform::Render::D3D1x::ShaderDesc::STI_DrawablePaletteMap;

    case Scaleform::Render::D3D1x::ShaderDesc::ST_start_blends: return Scaleform::Render::D3D1x::ShaderDesc::STI_BlendLighten;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BlendLayer: return Scaleform::Render::D3D1x::ShaderDesc::STI_BlendLayer;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BlendDifference: return Scaleform::Render::D3D1x::ShaderDesc::STI_BlendDifference;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BlendHardlight: return Scaleform::Render::D3D1x::ShaderDesc::STI_BlendHardlight;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BlendOverlay: return Scaleform::Render::D3D1x::ShaderDesc::STI_BlendOverlay;
    case Scaleform::Render::D3D1x::ShaderDesc::ST_BlendDarken: return Scaleform::Render::D3D1x::ShaderDesc::STI_BlendDarken;
    default: return Scaleform::Render::D3D1x::ShaderDesc::STI_None;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex

// @f4 0x142343c30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:39536
namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetShaderIndex {
struct Entry24 { int value; char pad[20]; };
extern Entry24 ShaderIndexingData[][4];
int Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(void* self);
int LookupTableValue(void* shader, int ver) { int k = Scaleform_Render_D3D1x_ShaderDesc_GetShaderIndex(shader); return ShaderIndexingData[k][ver].value; }
}   // namespace ns_Scaleform_Render_D3D1x_VertexShaderDesc_GetShaderIndex

// @f4 0x142343cd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:81
// Reasoned: whether a kind is one of 0-3.
bool Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(int32_t kind)
{
    bool result = false;
    switch (kind)
    {
    case 0: result = true; break;
    case 1: result = true; break;
    case 2: result = true; break;
    case 3: result = true; break;
    }
    return result;
}

// @f4 0x142343d50
extern const char pcre_error_texts[];
extern const char str_Error_text_not_found_please_report[];

// src: PC_PDB_2019 0x142343d50
static inline void Help_1(int8_t& ch, const char*& p)
{
    ch = *p++;
}

const char* find_error_text(int errorCode)
{
    const char* p = pcre_error_texts;
    for (; errorCode > 0; --errorCode)
    {
        int8_t ch;
        do
        {
            {
                int8_t& ch_in1 = ch;
                const char*& p_in1 = p;
                ch_in1 = *p_in1++;
            }
        } while (ch != '\0');
        if (*p == '\0')
        {
            return str_Error_text_not_found_please_report;
        }
    }
    return p;
}

// @f4 0x142343d80
typedef uint64_t vfunc_t(...);

extern uint8_t * pcre_malloc;
extern uint8_t * pcre_free;

uint32_t expand_workspace(int64_t a1)
{
    int v1;
    int64_t v2;
    struct { int v; } w_v3;

    v1 = *(int *)(a1 + 0x60);
    w_v3.v = v1 * 2;
    if (0x64000 < w_v3.v) {
        w_v3.v = 0x64000;
    }
    if ((v1 < 0x64000) && (100 <= w_v3.v - v1)) {
        v2 = ((int64_t (*)(int64_t))(pcre_malloc))((int64_t)w_v3.v);
        if (v2 == 0) {
            return 0x15;
        }
        memcpy((void *)(v2),(const void *)(*(uint64_t *)(a1 + 0x20)),(int64_t)*(int *)(a1 + 0x60));
        *(int64_t *)(a1 + 0x48) = *(int64_t *)(a1 + 0x48) + (v2 - *(int64_t *)(a1 + 0x20));
        if (0x1000 < *(int *)(a1 + 0x60)) {
            ((void (*)(int64_t))(pcre_free))(*(int64_t *)(a1 + 0x20));
        }
        *(int64_t *)(a1 + 0x20) = v2;
        *(int *)(a1 + 0x60) = w_v3.v;
        return 0;
    }
    return 0x48;
}

// @f4 0x142343e30
namespace f4m_142343e30 {
// PCRE 8.21 digitab (pcre_compile.c): character class table; bit 0x04 (ctype_digit) marks the decimal digits
extern const unsigned char pcre_digitab[];

// src: PCRE 8.21 (pcre_compile.c); static there
// checks whether the text after a { is a counted repeat: {n}, {n,} or {n,m}
int is_counted_repeat(const unsigned char* p)
{
    if ((pcre_digitab[*p++] & 0x04) == 0) return 0;
    while ((pcre_digitab[*p] & 0x04) != 0) p++;
    if (*p == '}') return 1;

    if (*p++ != ',') return 0;
    if (*p == '}') return 1;

    if ((pcre_digitab[*p++] & 0x04) == 0) return 0;
    while ((pcre_digitab[*p] & 0x04) != 0) p++;

    return (*p == '}');
}
}   // namespace f4m_142343e30

// @f4 0x142345c00
namespace f4m_142345c00 {
// PCRE 8.21 (pcre_internal.h): a capturing group that is still open while compiling (only used through a pointer here)
struct open_capitem;

// PCRE 8.21 (pcre_internal.h): the state shared by the compile functions
struct compile_data {
    const unsigned char* lcc;              // lower casing table
    const unsigned char* fcc;              // case flipping table
    const unsigned char* cbits;            // character type table
    const unsigned char* ctypes;           // table of type maps
    const unsigned char* start_workspace;
    const unsigned char* start_code;
    const unsigned char* start_pattern;
    const unsigned char* end_pattern;
    open_capitem* open_caps;
    unsigned char* hwm;                    // high watermark of the workspace
    unsigned char* name_table;
    int names_found;
    int name_entry_size;
    int workspace_size;
    int bracount;
    int final_bracount;
    int top_backref;
    unsigned int backref_map;
    int assert_depth;
    int external_options;
    int external_flags;
    int req_varyopt;
    int had_accept;
    int check_lookbehind;
    int nltype;
    int nllen;
    unsigned char nl[4];
};

// src: PCRE 8.21 (pcre_compile.c); static there
// writes an automatic callout (OP_CALLOUT, number 255) with the pattern offset and a length still to be filled in
unsigned char* auto_callout(unsigned char* code, const unsigned char* ptr, compile_data* cd)
{
    *code++ = 112;  // OP_CALLOUT
    *code++ = 255;
    // PUT(code, 0, pattern offset): a 2-byte big-endian link (LINK_SIZE 2); the macro evaluates its value twice
    code[0] = (unsigned char)((int)(ptr - cd->start_pattern) >> 8);
    code[1] = (unsigned char)((int)(ptr - cd->start_pattern) & 255);
    // PUT(code, LINK_SIZE, 0): default length
    code[2] = 0 >> 8;
    code[3] = 0 & 255;
    return code + 2 * 2;
}
}   // namespace f4m_142345c00

// @f4 0x142345c30
namespace f4m_142345c30 {
// PCRE 8.21 (pcre_internal.h): a capturing group that is still open while compiling (only used through a pointer here)
struct open_capitem;

// PCRE 8.21 (pcre_internal.h): the state shared by the compile functions
struct compile_data {
    const unsigned char* lcc;              // lower casing table
    const unsigned char* fcc;              // case flipping table
    const unsigned char* cbits;            // character type table
    const unsigned char* ctypes;           // table of type maps
    const unsigned char* start_workspace;
    const unsigned char* start_code;
    const unsigned char* start_pattern;
    const unsigned char* end_pattern;
    open_capitem* open_caps;
    unsigned char* hwm;                    // high watermark of the workspace
    unsigned char* name_table;
    int names_found;
    int name_entry_size;
    int workspace_size;
    int bracount;
    int final_bracount;
    int top_backref;
    unsigned int backref_map;
    int assert_depth;
    int external_options;
    int external_flags;
    int req_varyopt;
    int had_accept;
    int check_lookbehind;
    int nltype;
    int nllen;
    unsigned char nl[4];
};

// src: PCRE 8.21 (pcre_compile.c); static there
// fills in the length of the pattern item that follows a callout, now that its end is known
void complete_callout(unsigned char* previous_callout, const unsigned char* ptr, compile_data* cd)
{
    // GET(previous_callout, 2): the 2-byte big-endian pattern offset stored by the callout
    int length = (int)(ptr - cd->start_pattern - ((previous_callout[2] << 8) | previous_callout[2 + 1]));
    // PUT(previous_callout, 2 + LINK_SIZE, length)
    previous_callout[2 + 2] = (unsigned char)(length >> 8);
    previous_callout[2 + 2 + 1] = (unsigned char)(length & 255);
}
}   // namespace f4m_142345c30

// @f4 0x142b24c10  Scaleform/kernel/sf_hash.h:1244
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_ShaderDescs()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b24c50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50618
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchSolid_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolid()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchSolid_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
}

// @f4 0x142b24c60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50642
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidInv

// @f4 0x142b24c70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50630
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchSolidMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
}

// @f4 0x142b24c80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48662
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTG

// @f4 0x142b24c90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48758
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
}

// @f4 0x142b24ca0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48830
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc() { ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size; }
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAc

// @f4 0x142b24cb0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48866
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
}

// @f4 0x142b24cc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48890
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaInv

// @f4 0x142b24cd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48878
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
}

// @f4 0x142b24ce0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48854
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcInv

// @f4 0x142b24cf0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48842
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
}

// @f4 0x142b24d00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48794
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlpha

// @f4 0x142b24d10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48818
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
}

// @f4 0x142b24d20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48806
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformEAlphaMul

// @f4 0x142b24d30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48782
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
}

// @f4 0x142b24d40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48770
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGCxformMul

// @f4 0x142b24d50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48710
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
}

// @f4 0x142b24d60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48746
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaInv

// @f4 0x142b24d70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48734
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
}

// @f4 0x142b24d80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48722
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGEAlphaTexDensity

// @f4 0x142b24d90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48698
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
}

// @f4 0x142b24da0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48686
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGMul

// @f4 0x142b24db0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48674
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
}

// @f4 0x142b24dc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49118
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTG

// @f4 0x142b24dd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49214
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
}

// @f4 0x142b24de0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49286
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAc

// @f4 0x142b24df0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49322
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
}

// @f4 0x142b24e00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49346
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaInv

// @f4 0x142b24e10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49334
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
}

// @f4 0x142b24e20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49310
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcInv

// @f4 0x142b24e30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49298
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
}

// @f4 0x142b24e40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49250
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlpha

// @f4 0x142b24e50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49274
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
}

// @f4 0x142b24e60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49262
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformEAlphaMul

// @f4 0x142b24e70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49238
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
}

// @f4 0x142b24e80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49226
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul()
{
    ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGCxformMul

// @f4 0x142b24e90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49166
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
}

// @f4 0x142b24ea0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49202
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaInv

// @f4 0x142b24eb0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49190
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
}

// @f4 0x142b24ec0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49178
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGEAlphaTexDensity

// @f4 0x142b24ed0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49154
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
}

// @f4 0x142b24ee0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49142
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGMul

// @f4 0x142b24ef0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49130
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
}

// @f4 0x142b24f00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49358
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertex

// @f4 0x142b24f10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49454
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
}

// @f4 0x142b24f20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49526
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAc

// @f4 0x142b24f30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49562
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
}

// @f4 0x142b24f40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49586
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaInv

// @f4 0x142b24f50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49574
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
}

// @f4 0x142b24f60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49550
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcInv

// @f4 0x142b24f70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49538
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
}

// @f4 0x142b24f80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49490
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlpha

// @f4 0x142b24f90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49514
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
}

// @f4 0x142b24fa0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49502
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformEAlphaMul

// @f4 0x142b24fb0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49478
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
}

// @f4 0x142b24fc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49466
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexCxformMul

// @f4 0x142b24fd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49406
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
}

// @f4 0x142b24fe0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49442
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaInv

// @f4 0x142b24ff0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49430
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
}

// @f4 0x142b25000  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49418
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexEAlphaTexDensity

// @f4 0x142b25010  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49394
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
}

// @f4 0x142b25020  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49382
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexMul

// @f4 0x142b25030  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49370
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTexTGVertexTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
}

// @f4 0x142b25040  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50654
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchText {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchText_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchText()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchText_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchText

// @f4 0x142b25050  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50690
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTextInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTextInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
}

// @f4 0x142b25060  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50678
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTextMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTextMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextMul

// @f4 0x142b25070  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50666
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchTextTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
}

// @f4 0x142b25080  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48902
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertex

// @f4 0x142b25090  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48974
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
}

// @f4 0x142b250a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49046
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAc

// @f4 0x142b250b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49082
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
}

// @f4 0x142b250c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49106
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaInv

// @f4 0x142b250d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49094
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
}

// @f4 0x142b250e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49070
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcInv

// @f4 0x142b250f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49058
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
}

// @f4 0x142b25100  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49010
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlpha

// @f4 0x142b25110  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49034
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
}

// @f4 0x142b25120  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49022
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformEAlphaMul

// @f4 0x142b25130  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48998
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
}

// @f4 0x142b25140  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48986
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexCxformMul

// @f4 0x142b25150  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48938
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
}

// @f4 0x142b25160  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48962
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaInv

// @f4 0x142b25170  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48950
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
}

// @f4 0x142b25180  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48926
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexInv

// @f4 0x142b25190  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48914
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
}

// @f4 0x142b251a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51194
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUV {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUV_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUV()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUV_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUV

// @f4 0x142b251b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51362
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVA_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVA()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVA_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
}

// @f4 0x142b251c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51458
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxform

// @f4 0x142b251d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51530
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
}

// @f4 0x142b251e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51566
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlpha

// @f4 0x142b251f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51590
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
}

// @f4 0x142b25200  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51578
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcEAlphaMul

// @f4 0x142b25210  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51554
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
}

// @f4 0x142b25220  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51542
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformAcMul

// @f4 0x142b25230  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51494
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
}

// @f4 0x142b25240  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51518
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaInv

// @f4 0x142b25250  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51506
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
}

// @f4 0x142b25260  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51482
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformInv

// @f4 0x142b25270  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51470
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVACxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
}

// @f4 0x142b25280  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51410
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlpha

// @f4 0x142b25290  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51446
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
}

// @f4 0x142b252a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51434
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaMul

// @f4 0x142b252b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51422
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
}

// @f4 0x142b252c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51398
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAInv

// @f4 0x142b252d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51386
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVAMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
}

// @f4 0x142b252e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51374
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVATexDensity

// @f4 0x142b252f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51266
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform() { ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size; }

// @f4 0x142b25300  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51314
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAc

// @f4 0x142b25310  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51338
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
}

// @f4 0x142b25320  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51350
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcEAlphaMul

// @f4 0x142b25330  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51326
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
}

// @f4 0x142b25340  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51290
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlpha

// @f4 0x142b25350  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51302
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
}

// @f4 0x142b25360  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51278
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVCxformMul

// @f4 0x142b25370  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51230
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
}

// @f4 0x142b25380  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51254
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaMul

// @f4 0x142b25390  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51242
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
}

// @f4 0x142b253a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51218
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVMul

// @f4 0x142b253b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51206
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FBatchYUVTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
}

// @f4 0x142b253c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52526
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDarken_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendDarken_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDarken()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendDarken_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDarken_size;
}

// @f4 0x142b253d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52562
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDifference_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendDifference_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendDifference()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendDifference_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendDifference_size;
}

// @f4 0x142b253e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52550
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendHardlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendHardlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendHardlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendHardlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendHardlight_size;
}

// @f4 0x142b253f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52574
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLayer_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendLayer_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLayer()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendLayer_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLayer_size;
}

// @f4 0x142b25400  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52514
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLighten_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendLighten_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendLighten()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendLighten_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendLighten_size;
}

// @f4 0x142b25410  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52538
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendOverlay_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBlendOverlay_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBlendOverlay()
{
	ShaderDesc_FS_D3D1xFL10X_FBlendOverlay_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBlendOverlay_size;
}

// @f4 0x142b25420  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52058
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1Blur_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox1Blur_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1Blur()
{
	ShaderDesc_FS_D3D1xFL10X_FBox1Blur_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1Blur_size;
}

// @f4 0x142b25430  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52070
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1BlurMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox1BlurMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox1BlurMul_size;
}

// @f4 0x142b25440  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52082
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Blur_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2Blur_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Blur()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2Blur_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Blur_size;
}

// @f4 0x142b25450  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52094
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2BlurMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2BlurMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2BlurMul_size;
}

// @f4 0x142b25460  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52322
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlight_size;
}

// @f4 0x142b25470  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52334
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2FullShadowHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2FullShadowHighlightMul_size;
}

// @f4 0x142b25480  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52154
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadow_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadow_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadow_size;
}

// @f4 0x142b25490  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52274
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlight_size;
}

// @f4 0x142b254a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52298
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockout_size;
}

// @f4 0x142b254b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52310
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightKnockoutMul_size;
}

// @f4 0x142b254c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52286
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowHighlightMul_size;
}

// @f4 0x142b254d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52178
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockout_size;
}

// @f4 0x142b254e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52190
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowKnockoutMul_size;
}

// @f4 0x142b254f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52166
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2InnerShadowMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2InnerShadowMul_size;
}

// @f4 0x142b25500  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52106
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadow_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2Shadow_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadow()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2Shadow_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadow_size;
}

// @f4 0x142b25510  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52226
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlight_size;
}

// @f4 0x142b25520  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52250
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockout_size;
}

// @f4 0x142b25530  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52262
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightKnockoutMul_size;
}

// @f4 0x142b25540  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52238
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowHighlightMul_size;
}

// @f4 0x142b25550  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52130
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockout_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockout_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockout_size;
}

// @f4 0x142b25560  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52142
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockoutMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowKnockoutMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowKnockoutMul_size;
}

// @f4 0x142b25570  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52118
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowMul_size;
}

// @f4 0x142b25580  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52202
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadowonly_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2Shadowonly_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2Shadowonly_size;
}

// @f4 0x142b25590  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52346
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlight_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlight_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlight_size;
}

// @f4 0x142b255a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52358
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlightMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyHighlightMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyHighlightMul_size;
}

// @f4 0x142b255b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52214
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul()
{
	ShaderDesc_FS_D3D1xFL10X_FBox2ShadowonlyMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FBox2ShadowonlyMul_size;
}

// @f4 0x142b255c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52370
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMap_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDisplacementMap_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMap()
{
	ShaderDesc_FS_D3D1xFL10X_FDisplacementMap_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMap_size;
}

// @f4 0x142b255d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52394
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMColor_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor()
{
	ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMColor_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMColor_size;
}

// @f4 0x142b255e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52382
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMIgnore_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore()
{
	ShaderDesc_FS_D3D1xFL10X_FDisplacementMapDMIgnore_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDisplacementMapDMIgnore_size;
}

// @f4 0x142b255f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52490
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCompare_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCompare_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCompare()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCompare_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCompare_size;
}

// @f4 0x142b25600  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52406
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixels_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixels_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixels_size;
}

// @f4 0x142b25610  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52442
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlpha_size;
}

// @f4 0x142b25620  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52454
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaMergeAlpha_size;
}

// @f4 0x142b25630  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52466
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsAlphaNoDestAlpha_size;
}

// @f4 0x142b25640  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52418
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsMergeAlpha_size;
}

// @f4 0x142b25650  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52430
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableCopyPixelsNoDestAlpha_size;
}

// @f4 0x142b25660  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52478
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableMerge_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawableMerge_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawableMerge()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawableMerge_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawableMerge_size;
}

// @f4 0x142b25670  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52502
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawablePaletteMap_size;
extern int ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap()
{
	ShaderDesc_FS_D3D1xFL10X_FDrawablePaletteMap_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FDrawablePaletteMap_size;
}

// @f4 0x142b25680  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50702
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolid {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedSolid_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolid()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedSolid_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolid

// @f4 0x142b25690  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50726
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedSolidInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
}

// @f4 0x142b256a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50714
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedSolidMul

// @f4 0x142b256b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49598
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
}

// @f4 0x142b256c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49694
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxform

// @f4 0x142b256d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49766
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
}

// @f4 0x142b256e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49802
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlpha

// @f4 0x142b256f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49826
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
}

// @f4 0x142b25700  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49814
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcEAlphaMul

// @f4 0x142b25710  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49790
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
}

// @f4 0x142b25720  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49778
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformAcMul

// @f4 0x142b25730  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49730
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
}

// @f4 0x142b25740  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49754
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaInv

// @f4 0x142b25750  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49742
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
}

// @f4 0x142b25760  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49718
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformInv

// @f4 0x142b25770  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49706
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
}

// @f4 0x142b25780  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49646
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlpha

// @f4 0x142b25790  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49682
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
}

// @f4 0x142b257a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49670
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaMul

// @f4 0x142b257b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49658
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
}

// @f4 0x142b257c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49634
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGInv

// @f4 0x142b257d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49622
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
}

// @f4 0x142b257e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49610
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexDensity

// @f4 0x142b257f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50054
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
}

// @f4 0x142b25800  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50150
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxform

// @f4 0x142b25810  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50222
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
}

// @f4 0x142b25820  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50258
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlpha

// @f4 0x142b25830  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50282
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
}

// @f4 0x142b25840  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50270
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcEAlphaMul

// @f4 0x142b25850  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50246
// init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv: 13 bytes.
// src: disasm analysis - global copy
extern "C" uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
extern "C" uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv_BinarySize;

uint32_t init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv(void)
{
    uint32_t eax = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
    ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcInv_BinarySize = eax;
    return eax;
}

// @f4 0x142b25860  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50234
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformAcMul

// @f4 0x142b25870  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50186
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
}

// @f4 0x142b25880  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50210
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaInv

// @f4 0x142b25890  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50198
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
}

// @f4 0x142b258a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50174
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformInv

// @f4 0x142b258b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50162
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
}

// @f4 0x142b258c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50102
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlpha

// @f4 0x142b258d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50138
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
}

// @f4 0x142b258e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50126
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul {
extern "C" uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
extern "C" uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaMul

// @f4 0x142b258f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50114
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
}

// @f4 0x142b25900  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50090
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGInv

// @f4 0x142b25910  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50078
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
}

// @f4 0x142b25920  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50066
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGTexTGTexDensity

// @f4 0x142b25930  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50294
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
}

// @f4 0x142b25940  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50390
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform() { ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size; }
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxform

// @f4 0x142b25950  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50462
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
}

// @f4 0x142b25960  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50498
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlpha

// @f4 0x142b25970  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50522
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
}

// @f4 0x142b25980  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50510
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcEAlphaMul

// @f4 0x142b25990  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50486
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
}

// @f4 0x142b259a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50474
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformAcMul

// @f4 0x142b259b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50426
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
}

// @f4 0x142b259c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50450
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaInv

// @f4 0x142b259d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50438
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
}

// @f4 0x142b259e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50414
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformInv

// @f4 0x142b259f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50402
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
}

// @f4 0x142b25a00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50342
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlpha

// @f4 0x142b25a10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50378
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
}

// @f4 0x142b25a20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50366
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaMul

// @f4 0x142b25a30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50354
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
}

// @f4 0x142b25a40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50330
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexInv

// @f4 0x142b25a50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50318
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
}

// @f4 0x142b25a60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50306
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTexTGVertexTexDensity

// @f4 0x142b25a70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50738
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedText_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedText()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedText_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
}

// @f4 0x142b25a80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50774
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextInv

// @f4 0x142b25a90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50762
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTextMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
}

// @f4 0x142b25aa0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50750
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedTextTexDensity

// @f4 0x142b25ab0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49838
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
}

// @f4 0x142b25ac0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49910
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxform

// @f4 0x142b25ad0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49982
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
}

// @f4 0x142b25ae0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50018
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlpha

// @f4 0x142b25af0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50042
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
}

// @f4 0x142b25b00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50030
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcEAlphaMul

// @f4 0x142b25b10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50006
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
}

// @f4 0x142b25b20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49994
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformAcMul

// @f4 0x142b25b30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49946
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
}

// @f4 0x142b25b40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49970
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv {
// Dynamic initializer: copies the embedded shader binary size into the descriptor.
// src: PDB 1.10.155
extern const unsigned Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
extern unsigned ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv_BinarySize;

unsigned init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv()
{
    return ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaInv

// @f4 0x142b25b50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49958
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
}

// @f4 0x142b25b60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49934
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv {
extern unsigned int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
extern unsigned int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv_BinarySize;
// src: reasoned name; initializes a global word from its stored default.
void InitializeGlobalWordDefault()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformInv

// @f4 0x142b25b70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49922
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
}

// @f4 0x142b25b80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49874
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlpha

// @f4 0x142b25b90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49898
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
}

// @f4 0x142b25ba0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49886
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexEAlphaMul

// @f4 0x142b25bb0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49862
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
}

// @f4 0x142b25bc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:49850
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedVertexMul

// @f4 0x142b25bd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51602
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUV_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUV()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUV_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
}

// @f4 0x142b25be0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51770
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVA

// @f4 0x142b25bf0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51866
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
}

// @f4 0x142b25c00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51938
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAc

// @f4 0x142b25c10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51974
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
}

// @f4 0x142b25c20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51998
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaInv

// @f4 0x142b25c30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51986
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
}

// @f4 0x142b25c40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51962
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcInv

// @f4 0x142b25c50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51950
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
}

// @f4 0x142b25c60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51902
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha {
// Copies the 32-bit global at 0x142f3973c into the 32-bit global at 0x14389add0.
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlpha

// @f4 0x142b25c70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51926
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaInv_size;
}

// @f4 0x142b25c80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51914
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformEAlphaMul

// @f4 0x142b25c90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51890
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformInv_size;
}

// @f4 0x142b25ca0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51878
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul()
{
    ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVACxformMul

// @f4 0x142b25cb0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51818
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlpha_size;
}

// @f4 0x142b25cc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51854
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaInv

// @f4 0x142b25cd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51842
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaMul_size;
}

// @f4 0x142b25ce0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51830
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAEAlphaTexDensity

// @f4 0x142b25cf0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51806
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAInv_size;
}

// @f4 0x142b25d00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51794
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVAMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVAMul

// @f4 0x142b25d10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51782
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVATexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVATexDensity_size;
}

// @f4 0x142b25d20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51674
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxform

// @f4 0x142b25d30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51722
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAc_size;
}

// @f4 0x142b25d40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51746
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlpha

// @f4 0x142b25d50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51758
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcEAlphaMul_size;
}

// @f4 0x142b25d60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51734
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformAcMul

// @f4 0x142b25d70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51698
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlpha_size;
}

// @f4 0x142b25d80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51710
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformEAlphaMul

// @f4 0x142b25d90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51686
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVCxformMul_size;
}

// @f4 0x142b25da0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51638
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlpha

// @f4 0x142b25db0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51662
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaMul_size;
}

// @f4 0x142b25dc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51650
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVEAlphaTexDensity

// @f4 0x142b25dd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51626
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVMul_size;
}

// @f4 0x142b25de0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51614
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FInstancedYUVTexDensity

// @f4 0x142b25df0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50534
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
extern int ShaderDesc_FS_D3D1xFL10X_FSolid_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolid()
{
	ShaderDesc_FS_D3D1xFL10X_FSolid_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolid_size;
}

// @f4 0x142b25e00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50558
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FSolidInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidInv()
{
	ShaderDesc_FS_D3D1xFL10X_FSolidInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidInv

// @f4 0x142b25e10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50546
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FSolidMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FSolidMul()
{
	ShaderDesc_FS_D3D1xFL10X_FSolidMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FSolidMul_size;
}

// @f4 0x142b25e20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47726
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTG

// @f4 0x142b25e30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52010
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAc_size;
}

// @f4 0x142b25e40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52034
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlpha_size;
}

// @f4 0x142b25e50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52046
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcEAlphaMul_size;
}

// @f4 0x142b25e60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:52022
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCMatrixAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCMatrixAcMul_size;
}

// @f4 0x142b25e70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47822
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxform_size;
}

// @f4 0x142b25e80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47894
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAc

// @f4 0x142b25e90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47930
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlpha_size;
}

// @f4 0x142b25ea0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47954
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaInv

// @f4 0x142b25eb0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47942
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcEAlphaMul_size;
}

// @f4 0x142b25ec0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47918
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcInv

// @f4 0x142b25ed0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47906
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformAcMul_size;
}

// @f4 0x142b25ee0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47858
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlpha

// @f4 0x142b25ef0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47882
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaInv_size;
}

// @f4 0x142b25f00  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47870
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformEAlphaMul

// @f4 0x142b25f10  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47846
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformInv_size;
}

// @f4 0x142b25f20  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47834
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGCxformMul

// @f4 0x142b25f30  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47774
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlpha_size;
}

// @f4 0x142b25f40  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47810
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaInv

// @f4 0x142b25f50  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47798
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaMul_size;
}

// @f4 0x142b25f60  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47786
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGEAlphaTexDensity

// @f4 0x142b25f70  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47762
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGInv_size;
}

// @f4 0x142b25f80  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47750
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGMul

// @f4 0x142b25f90  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47738
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexDensity_size;
}

// @f4 0x142b25fa0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48182
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTG_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTG

// @f4 0x142b25fb0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48278
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxform_size;
}

// @f4 0x142b25fc0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48350
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc {
extern uint32_t Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size;
extern uint32_t ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc() { ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAc_size; }
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAc

// @f4 0x142b25fd0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48386
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlpha_size;
}

// @f4 0x142b25fe0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48410
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaInv

// @f4 0x142b25ff0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48398
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcEAlphaMul_size;
}

// @f4 0x142b26000  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48374
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcInv

// @f4 0x142b26010  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48362
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformAcMul_size;
}

// @f4 0x142b26020  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48314
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlpha

// @f4 0x142b26030  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48338
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaInv_size;
}

// @f4 0x142b26040  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48326
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformEAlphaMul

// @f4 0x142b26050  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48302
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformInv_size;
}

// @f4 0x142b26060  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48290
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGCxformMul

// @f4 0x142b26070  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48230
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlpha_size;
}

// @f4 0x142b26080  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48266
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaInv

// @f4 0x142b26090  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48254
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaMul_size;
}

// @f4 0x142b260a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48242
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGEAlphaTexDensity

// @f4 0x142b260b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48218
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGInv_size;
}

// @f4 0x142b260c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48206
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGMul

// @f4 0x142b260d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48194
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGTexTGTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGTexTGTexDensity_size;
}

// @f4 0x142b260e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48422
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertex

// @f4 0x142b260f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48518
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxform_size;
}

// @f4 0x142b26100  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48590
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAc

// @f4 0x142b26110  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48626
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlpha_size;
}

// @f4 0x142b26120  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48650
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaInv

// @f4 0x142b26130  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48638
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcEAlphaMul_size;
}

// @f4 0x142b26140  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48614
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcInv

// @f4 0x142b26150  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48602
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformAcMul_size;
}

// @f4 0x142b26160  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48554
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlpha

// @f4 0x142b26170  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48578
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaInv_size;
}

// @f4 0x142b26180  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48566
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformEAlphaMul

// @f4 0x142b26190  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48542
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformInv_size;
}

// @f4 0x142b261a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48530
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexCxformMul

// @f4 0x142b261b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48470
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlpha_size;
}

// @f4 0x142b261c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48506
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaInv

// @f4 0x142b261d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48494
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaMul_size;
}

// @f4 0x142b261e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48482
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexEAlphaTexDensity_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexEAlphaTexDensity

// @f4 0x142b261f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48458
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexInv_size;
}

// @f4 0x142b26200  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48446
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexMul

// @f4 0x142b26210  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48434
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTexTGVertexTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTexTGVertexTexDensity_size;
}

// @f4 0x142b26220  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50570
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FText {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
extern int ShaderDesc_FS_D3D1xFL10X_FText_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FText()
{
	ShaderDesc_FS_D3D1xFL10X_FText_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FText_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FText

// @f4 0x142b26230  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50606
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTextInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextInv()
{
	ShaderDesc_FS_D3D1xFL10X_FTextInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextInv_size;
}

// @f4 0x142b26240  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50594
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTextMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextMul()
{
	ShaderDesc_FS_D3D1xFL10X_FTextMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextMul

// @f4 0x142b26250  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50582
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
extern int ShaderDesc_FS_D3D1xFL10X_FTextTexDensity_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FTextTexDensity()
{
	ShaderDesc_FS_D3D1xFL10X_FTextTexDensity_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FTextTexDensity_size;
}

// @f4 0x142b26260  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47966
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertex {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertex_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertex()
{
	ShaderDesc_FS_D3D1xFL10X_FVertex_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertex_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertex

// @f4 0x142b26270  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48038
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxform()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxform_size;
}

// @f4 0x142b26280  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48110
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAc_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAc

// @f4 0x142b26290  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48146
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlpha_size;
}

// @f4 0x142b262a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48170
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaInv

// @f4 0x142b262b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48158
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcEAlphaMul_size;
}

// @f4 0x142b262c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48134
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcInv

// @f4 0x142b262d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48122
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformAcMul_size;
}

// @f4 0x142b262e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48074
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlpha

// @f4 0x142b262f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48098
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaInv_size;
}

// @f4 0x142b26300  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48086
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformEAlphaMul

// @f4 0x142b26310  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48062
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformInv_size;
}

// @f4 0x142b26320  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48050
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexCxformMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexCxformMul

// @f4 0x142b26330  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48002
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlpha_size;
}

// @f4 0x142b26340  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48026
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaInv

// @f4 0x142b26350  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:48014
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexEAlphaMul_size;
}

// @f4 0x142b26360  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47990
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexInv {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexInv()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexInv_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexInv

// @f4 0x142b26370  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:47978
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FVertexMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FVertexMul()
{
	ShaderDesc_FS_D3D1xFL10X_FVertexMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FVertexMul_size;
}

// @f4 0x142b26380  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50786
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUV {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUV_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUV()
{
	ShaderDesc_FS_D3D1xFL10X_FYUV_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUV_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUV

// @f4 0x142b26390  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:50954
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVA_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVA()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVA_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVA_size;
}

// @f4 0x142b263a0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51050
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxform {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxform_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxform()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxform_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxform_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxform

// @f4 0x142b263b0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51122
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAc_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAc_size;
}

// @f4 0x142b263c0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51158
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlpha_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlpha

// @f4 0x142b263d0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51182
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaInv_size;
}

// @f4 0x142b263e0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51170
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcEAlphaMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcEAlphaMul

// @f4 0x142b263f0  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51146
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcInv_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcInv_size;
}

// @f4 0x142b26400  Scaleform/render/d3d1x/D3D1x_ShaderDescs.cpp:51134
namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul {
extern int Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
extern int ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul_BinarySize;

void init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul()
{
	ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul_BinarySize = Scaleform_Render_D3D1x_pBinary_D3D1xFL10X_FYUVACxformAcMul_size;
}
}   // namespace ns_init_Scaleform_Render_D3D1x_ShaderDesc_FS_D3D1xFL10X_FYUVACxformAcMul
