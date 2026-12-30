// src: PC_PDB_2019 0x14289f860 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts; the renderer's constant lookup and
//      the shadow state's context as brief 021's verified texts have them)
#include "f4_common.h"

// The game is a release build: its units were compiled with NDEBUG, so the SDK's inline asserts are not in its code.
#ifndef NDEBUG
#define NDEBUG
#endif

#include <DirectXMath.h>
#include "NiPoint3.h"

// Private stand-ins until include/ has the types.



// src: PDB 1.10.155 (base, the conversion to __m128, the constructor from __m128, operator-): the point as an SSE
// vector (the fourth lane is not used)
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& v) { _mm_store_ps(&x, v); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (members)
    class ConstantGroup
    {
    public:
        void* pBuffer;  // 00
        float* pData;   // 08
    };

    // src: PDB 1.10.155 (member)
    class VertexShader
    {
    public:
        uint8_t unknown000[0x68];
        unsigned char ConstantTable[32];  // 68
    };

    // src: PDB 1.10.155 (member)
    struct RendererShadowState
    {
        uint8_t unknown000[0x6B0];
        NiPoint3A PosAdjust;  // 6B0
    };

    // src: PDB 1.10.155 (member)
    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };
}

// the static array `tmp` inside Renderer::GetShaderConstantPointer for vertex shaders (src: PDB 1.10.155)
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }

    // src: PDB 1.10.155 (GetShaderConstantPointer and its parameters)
    class Renderer
    {
    public:
        // Where a constant of the shader lives in the group's data; a constant the shader does not use lands in a
        // scratch array. The last parameter has no name and is not used, so the call below passes 1 for it, as brief
        // 021's verified text does.
        float* GetShaderConstantPointer(VertexShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            unsigned char offset = apShader->ConstantTable[auiConstantIndex];
            if (offset != 0xFF)
                return apConstantGroup->pData + offset;
            return BSGraphics_Renderer_GetShaderConstantPointer_tmp;
        }
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;       // BSGraphics::gRenderer (src: PDB 1.10.155)
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;  // BSShader::pCurrentVertexShader (src: PDB 1.10.155)

// src: PDB 1.10.155 (member)
class BSShaderAccumulator
{
public:
    uint8_t unknown000[0x570];
    NiPoint3A kEyePosition;  // 570
};

// BSShaderManager::GetCurrentAccumulator (src: PDB 1.10.155), which the shared map does not name
BSShaderAccumulator* BSShaderManager_GetCurrentAccumulator();

// src: PDB 1.10.155 (Space, GeometrySetupConstantEyePosition and its parameters)
class BSLightingShader
{
public:
    enum Space
    {
        WORLDSPACE = 0,
        MODELSPACE = 1
    };

    static void GeometrySetupConstantEyePosition(BSGraphics::ConstantGroup* apPerGeometryVS,
                                                 DirectX::XMMATRIX& aInvworld, Space aeSpace);
};

// The eye position constant of a geometry: the current accumulator's eye, taken into the model's space through its
// inverse world matrix, or, in world space, relative to the renderer's position adjustment.
void BSLightingShader::GeometrySetupConstantEyePosition(BSGraphics::ConstantGroup* apPerGeometryVS,
                                                        DirectX::XMMATRIX& aInvworld, Space aeSpace)
{
    if (aeSpace == MODELSPACE)
    {
        float* pconstant = BSGraphics_gRenderer.GetShaderConstantPointer(BSShader_pCurrentVertexShader, apPerGeometryVS, 3, 1);
        DirectX::XMVECTOR eye = DirectX::XMVector3TransformCoord(BSShaderManager_GetCurrentAccumulator()->kEyePosition, aInvworld);
        DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3*>(pconstant), eye);
    }
    else
    {
        float* pconstant = BSGraphics_gRenderer.GetShaderConstantPointer(BSShader_pCurrentVertexShader, apPerGeometryVS, 3, 1);
        NiPoint3A eye = BSShaderManager_GetCurrentAccumulator()->kEyePosition - BSGraphics::GetRendererShadowState().PosAdjust;
        pconstant[0] = eye.x;
        pconstant[1] = eye.y;
        pconstant[2] = eye.z;
    }
}
