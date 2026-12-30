// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include <string.h>
#include <d3d11_1.h>
#include <math.h>
#include <d3d11.h>
#include "shared/RefCounted.h"

// @f4 0x142149550  Scaleform/render/Render_Matrix2x4.h:321
namespace ns_Scaleform_Render_operator_mul_Matrix2x4 {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4Data { public: T M[2][4]; };
template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0]; M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2]; M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0]; M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2]; M[1][3] = other.M[1][3];
    }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        const Matrix2x4 old(*this);
        M[0][0] = old.M[0][0] * m.M[0][0] + old.M[0][1] * m.M[1][0];
        M[1][0] = old.M[1][0] * m.M[0][0] + old.M[1][1] * m.M[1][0];
        M[0][1] = old.M[0][0] * m.M[0][1] + old.M[0][1] * m.M[1][1];
        M[1][1] = old.M[1][0] * m.M[0][1] + old.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] += old.M[0][0] * m.M[0][3] + old.M[0][1] * m.M[1][3];
        M[1][3] += old.M[1][0] * m.M[0][3] + old.M[1][1] * m.M[1][3];
        return *this;
    }
};

// src: PC_PDB_2019 0x142149550
const Matrix2x4<float> operator*(const Matrix2x4<float>& m1, const Matrix2x4<float>& m2)
{
    return Matrix2x4<float>(m1).Prepend(m2);
}
}}
}   // namespace ns_Scaleform_Render_operator_mul_Matrix2x4

// @f4 0x14214b960  Scaleform/render/render_shaderhal.h:1047
namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyback {
struct ID3D11InputLayout;
struct ID3D11VertexShader;
struct ID3D11PixelShader;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

namespace Scaleform
{
// src: Reasoned names for the heap interface and tagged string storage.
class MemoryHeap
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* allocation);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    String(const char* text);
    String(const String& other);
    void Release()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(TaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

private:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
    };

    uintptr_t TaggedData;
};

namespace Render
{
class Texture;
struct VertexFormat;

// src: PC_PDB_2019 0x14214b960
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4]; // src: Reasoned name for the row-major coefficients.
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

// src: Reasoned names for the default image sampler mode.
struct ImageFillMode
{
    ImageFillMode() : Mode(0) {}
    ImageFillMode(const ImageFillMode& other) : Mode(other.Mode) {}

    unsigned char Mode;
};

enum EventType
{
    Event_DrawableCopyback = 22 // src: "HAL::DrawableCopyback"
};

class RenderEvent
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void Begin(String label); // src: Reasoned from the scoped render event.
    virtual void End(); // src: Reasoned from the scoped render event.
};

class ScopedRenderEvent
{
public:
    ScopedRenderEvent(RenderEvent& event, String label) : Event(event)
    {
        Event.Begin(label);
        label.Release();
    }

    void End()
    {
        Event.End();
    }

private:
    RenderEvent& Event;
};

namespace D3D1x
{
struct Uniform;
struct VertexShaderDesc;
struct ShaderDesc
{
    enum ShaderType
    {
        ST_Copyback = 3 // src: Reasoned from the copyback shader selection.
    };
};
class VertexShader;
class PixelShader;
class HAL;

// src: Reasoned names for the shader and input layout bindings.
struct ShaderPair
{
    const VertexShaderDesc* VertexDesc;
    const ShaderDesc* PixelDesc;
    VertexShader* Vertex;
    PixelShader* Pixel;
    ID3D11InputLayout* Layout;
};

class ShaderManager
{
    // src: PC_PDB_2019 0x14214b960. The shader manager occupies this subobject.
    std::aligned_storage<225648, 8>::type ManagerState;
};
}

// src: PC_PDB_2019 0x142152070
template <class UniformType, class ShaderPairType>
class ShaderInterfaceBase
{
public:
    void SetUniform(const ShaderPairType& shaders, unsigned index, const float* values,
                    unsigned count, unsigned batch, unsigned arrayOffset);

protected:
    // src: Reasoned names for the constant and resource state used by the shader interface.
    float UniformData[1024];
    bool UniformSet[256];
    struct ShaderBindings
    {
        ID3D11VertexShader* VertexShader;
        ID3D11PixelShader* PixelShader;
        ID3D11InputLayout* InputLayout;
    };
    ShaderBindings AppliedShaders;
    bool HasAppliedShaders;
    ID3D11ShaderResourceView* AppliedTextures[4];
    bool PrimitiveOpen;
};

namespace D3D1x
{
// src: PC_PDB_2019 0x14233c6a0
class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType type, const VertexFormat* format);
    void SetTexture(ShaderPair shaders, unsigned index, Texture* texture,
                    ImageFillMode fillMode, unsigned stage);
    void Finish(unsigned meshCount);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;

        PrimitiveOpen = true;
        memset(&AppliedShaders, 0, sizeof(AppliedShaders));
        HasAppliedShaders = false;
        memset(AppliedTextures, 0, sizeof(AppliedTextures));
    }

    const ShaderPair& GetCurrentShaders() const { return CurrentShaders; }

private:
    HAL* RenderHAL;
    ShaderPair CurrentShaders;
    ID3D11SamplerState* AppliedSamplers[3];
};
}

// src: PC_PDB_2019 0x142332fd0
class HAL
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual RenderEvent& GetEvent(EventType event);
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual void ReservedSlot65();
    virtual void ReservedSlot66();
    virtual void ReservedSlot67();
    virtual void ReservedSlot68();
    virtual void ReservedSlot69();
    virtual void ReservedSlot70();
    virtual void ReservedSlot71();
    virtual void ReservedSlot72();
    virtual void ReservedSlot73();
    virtual void ReservedSlot74();
    virtual void drawScreenQuad(); // src: PC_PDB_2019 0x142154900

private:
    // src: PC_PDB_2019 0x14214b960. The base subobject ends at Shader.
    std::aligned_storage<808, 8>::type RenderState;
};

// src: PC_PDB_2019 0x14214b960
template <class Manager, class Interface>
class ShaderHAL : public HAL
{
public:
    virtual void DrawableCopyback(Texture* source, const Matrix2x4<float>& mvpOriginal,
                                  const Matrix2x4<float>& texgen, unsigned int flagMask);

private:
    const D3D1x::ShaderPair Shader;
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

enum CopybackUniform
{
    Uniform_MVP = 12,     // src: Reasoned from the transformed quad.
    Uniform_Texture = 19, // src: Reasoned from the source texture binding.
    Uniform_Texgen = 20   // src: Reasoned from the texture coordinate matrix.
};

// src: PC_PDB_2019 0x14214b960
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableCopyback(
    Texture* source, const Matrix2x4<float>& mvpOriginal, const Matrix2x4<float>& texgen,
    unsigned int)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableCopyback), String("HAL::DrawableCopyback"));

    D3D1x::ShaderInterface& shaderData = ShaderData;
    shaderData.SetStaticShader(D3D1x::ShaderDesc::ST_Copyback, MappedXY16iAlphaTexture[1]);
    shaderData.BeginPrimitive();

    Matrix2x4Data<float> mvp = {{
        { mvpOriginal.M[0][0], mvpOriginal.M[0][1], mvpOriginal.M[0][2], mvpOriginal.M[0][3] },
        { mvpOriginal.M[1][0], mvpOriginal.M[1][1], mvpOriginal.M[1][2], mvpOriginal.M[1][3] }
    }};
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_MVP, mvp.M[0], 8, 0, 0);
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_Texgen, texgen.M[0], 8, 0, 0);
    shaderData.SetTexture(shaderData.GetCurrentShaders(), Uniform_Texture, source, ImageFillMode(), 0);
    shaderData.Finish(1);
    drawScreenQuad();
    event.End();
}
}
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyback

// @f4 0x14214bce0  Scaleform/render/render_shader.h:1235
namespace ns_Scaleform_Render_StaticShaderManager_DrawableFinish {
// src: PC_PDB_2019 0x14214bce0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            static const unsigned Rows = 2;
            T M[Rows][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            static const unsigned Rows = 2;
            __declspec(align(16)) float M[Rows][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;
            Matrix2x4() {}
            Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
            {
                M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
                M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
            }
            Matrix2x4(const Matrix2x4& src) { *this = src; }

            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            T& Tx() { return M[0][3]; }
            T& Ty() { return M[1][3]; }

            static Matrix2x4 Translation(T dx, T dy) { return Matrix2x4(1, 0, 0, dx, 0, 1, 0, dy); }
            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, 0, sy, 0, 0); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t = *this;
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            Matrix2x4& PrependScaling(T sx, T sy) { return Prepend(Scaling(sx, sy)); }
            Matrix2x4& PrependTranslation(T dx, T dy)
            {
                M[0][3] += M[0][0] * dx + M[0][1] * dy;
                M[1][3] += M[1][0] * dx + M[1][1] * dy;
                return *this;
            }
        };

        // src: PDB 1.10.155 (class and struct stand-ins: only named)
        class Cxform;
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (enums of the image fill mode, written after the Scaleform GFx 4.3 source)
        enum WrapMode
        {
            Wrap_Repeat = 0x00,
            Wrap_Clamp = 0x01
        };
        enum SampleMode
        {
            Sample_Point = 0x00,
            Sample_Linear = 0x02
        };

        // src: PDB 1.10.155 (struct ImageFillMode)
        struct ImageFillMode
        {
            unsigned char Fill;
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}
        };

        namespace D3D1x
        {
            struct Uniform;
            struct ShaderDesc;
            class Texture;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct BatchVar)
            struct BatchVar
            {
                signed char Array;
                signed char Offset;
                unsigned char Size;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform tables are used here)
            struct VertexShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
                unsigned char unknown030[0x88];
            };
            struct FragShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (uniform slot numbers, the ones used here)
        namespace Uniforms
        {
            enum
            {
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            // src: PC_PDB_2019 0x142151fa0 (function name, parameter names)
            // @f4-second-body 0x142151fa0
            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

            // src: PC_PDB_2019 0x142152070 (function name, parameter names)
            // @f4-second-body 0x142152070
            void SetUniform(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pVDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pVDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pVDesc->Uniforms[arrayVar].BatchSize + sd.pVDesc->BatchUniforms[var].Offset + index);
                }
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pFDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pFDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pFDesc->Uniforms[arrayVar].BatchSize + sd.pFDesc->BatchUniforms[var].Offset + index);
                }
                else
                    SetUniform0(sd, var, v, n, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* rows = &m.M[0][0];
                SetUniform(sd, var, rows, 8, index * 2, batch);
            }

            const ShaderPairT& GetCurrentShaders() const { return CurShaders; }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
            unsigned char unknown141[0xf];
            ShaderPairT CurShaders;             // +0x1150
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void SetTexture(ShaderPair pso, unsigned stage, Render::Texture* ptexture, Render::ImageFillMode fm, unsigned index = 0);
                void Finish(unsigned meshCount);
            };
        }

        // src: PDB 1.10.155 (class template; only the drawable finish entry is written here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            enum DrawableImageFlags
            {
                CPF_HalfPixelOffset = 0x1,
                CPF_InvertedViewport = 0x2
            };

            bool DrawableFinish(unsigned srcCount, Render::Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                const Matrix2x4<float>& mvpOriginal, SI* psi, unsigned flags);
        };

        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::DrawableFinish(unsigned srcCount, Render::Texture** tex,
                                                                 const Matrix2x4<float>* texgen, Size<int> texsize,
                                                                 const Matrix2x4<float>& mvpOriginal,
                                                                 D3D1x::ShaderInterface* psi, unsigned flags)
        {
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            Matrix2x4<float> mvp = mvpOriginal;

            if (flags & CPF_InvertedViewport)
            {
                mvp.PrependTranslation(0.0f, 1.0f);
                mvp.PrependScaling(1.0f, -1.0f);
            }
            if (flags & CPF_HalfPixelOffset)
            {
                mvp.Tx() -= 1.0f / texsize.Width;
                mvp.Ty() += 1.0f / texsize.Height;
            }

            psi->SetMatrix(pso, Uniforms::SU_mvp, mvp);

            for (unsigned i = 0; i < srcCount; ++i)
            {
                psi->SetTexture(pso, Uniforms::SU_tex, tex[i], ImageFillMode(Wrap_Clamp, Sample_Point), i);
                psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[i], i);
            }
            psi->Finish(1);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_DrawableFinish

// @f4 0x142150780  Scaleform/render/render_shader.h:805
namespace ns_Scaleform_Render_StaticShaderManager_SetFilterFill {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Shader.h:785 (StaticShaderManager::SetFilterFill) via Src/Render/D3D1x/D3D1x_HAL.cpp, preprocessed text
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
//      reduced by tools/sfreduce-style delta reduction (library text, Shipping x64; GFX_MAX_KEYBOARD_SUPPORTED 1 / one mouse config).
// src: PC_PDB_2019 0x142150780 (module D3D1x_HAL.obj)
// Game changes versus 4.3.28 (found by diffing the game listing against the SDK build, ready/scaleform_oracle size_differs 2810 vs 2741):
//  1. D3D1x Uniform enum has no SU_gradtex (25 uniforms: UniformSet[] is 25 bytes, every SU_ id after it is one lower);
//  2. no gradient glow/bevel: ShaderDesc has no SGrad/SGrad2 shaders (shadow range ends at start+0x10201, not +0x19801) and the
//     GradientFilter branch is gone; SetUniform(SU_scolor) is unconditional and comes before SetUniform(SU_offset);
//  3. the srctex block is also skipped when shaders[pass] has bit 14 or bit 10 set (inferred from bt ecx,0xe / bt ecx,0xa);
//  4. ShaderInterfaceBase has one out-of-line SetUniform (body = the SDK's SetUniform0, Render_Shader.h:104) and no batch-uniform
//     wrapper, so every uniform store is a call to ?SetUniform@ and the SDK's inline SetUniform wrapper is absent.
// Checker: MATCH under the pack's own set /O2 /GS /MD /EHsc /GR (the unit flags set is not needed).
// Library devices (all copied from the SDK text, none invented): ListNode and Color unions (SF_List.h:37-44, Render_Color.h:154-158);
//  RefCountImplCore volatile RefCount (SF_RefCount.h:70); __forceinline = SF_INLINE on Ptr::operator-> / operator C* (SF_RefCount.h:528,530)
//  and Alg::Max (SF_Alg.h:40); __declspec(align(16)) on Matrix2x4Data<float>::M = SF_SIMD_ALIGN (Render_Matrix2x4.h:1157).
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
protected:
public:
protected:
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
};
template<int Stat>
class NewOverrideBase
{
public:
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
public:
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    __forceinline C* operator -> ()  const        { return pObject; }
    __forceinline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Alg {
template <typename T> __forceinline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline void            GetRGBFloat  (float *pr, float *pg, float *pb) const;
    inline void            GetRGBAFloat (float *pr, float *pg, float *pb, float *pa) const;
    inline void            GetRGBAFloat (float *prgba) const;
    inline void            GetAlphaFloat(float *pa) const;
    inline UByte           GetAlpha() const        ;
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
};
inline void        Color::GetRGBAFloat(float *pr, float *pg, float *pb, float *pa) const
{
    GetRGBFloat(pr, pg, pb);
    GetAlphaFloat(pa);
}
inline void        Color::GetRGBAFloat(float *prgba) const
{
    GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]);
}
inline void        Color::GetRGBFloat(float *pr, float *pg, float *pb) const
{
    *pr = GetRed()==0   ? 0 : GetRed()   / float(255);
    *pg = GetGreen()==0 ? 0 : GetGreen() / float(255);
    *pb = GetBlue()==0  ? 0 : GetBlue()  / float(255);
}
inline void        Color::GetAlphaFloat(float *pa) const
{
    *pa = GetAlpha()==0 ? 0 : GetAlpha() / float(255);
}
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
     void     SetIdentity();
    inline Matrix2x4&  AppendScaling (T sx, T sy);
    inline Matrix2x4&  AppendTranslation (T sx, T sy);
private:
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T sx, T sy)
{
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendTranslation (T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
    return *this;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render {
class TextureManager;
}}
namespace Scaleform { namespace Render {
class RenderTargetData;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
typedef Rect<UInt32> ImageRect;
class Palette
{
protected:
public:
};
class ImageData
{
public:
private:
public:
};
class TextureManagerLocks : public RefCountBase<TextureManagerLocks, StatRender_TextureManager_Mem>
{
public:
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    inline  ImageSize       GetSize() const              { return ImgSize; }
protected:
    Ptr<TextureManagerLocks> pManagerLocks;
public:
    ImageBase*               pImage;
    ImageSize                ImgSize;
};
class ImageUpdate;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const
    ;
    virtual Image* GetAsImage() = 0;
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
protected:
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const     = 0;
    virtual ImageRect       GetRect() const ;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0)
    ;
    virtual bool            Unmap() ;
    virtual bool    Update()
    ;
    virtual bool   Update(ImageUpdate* pupdate)
    ;
    virtual Texture*        GetTexture(TextureManager* pmanager)
    ;
};
enum WrapMode
{
    Wrap_Repeat  = 0x00,
    Wrap_Clamp   = 0x01,
    Wrap_Mask    = 0x01,
    Wrap_Count   = 2
};
enum SampleMode
{
    Sample_Point = 0x00,
    Sample_Linear= 0x02,
    Sample_Mask  = 0x02,
    Sample_Count = 2,
    Sample_Shift = 1
};
struct ImageFillMode
{
    UByte Fill;
    ImageFillMode(WrapMode wrap, SampleMode sample) : Fill ((UByte)(wrap|sample)) { }
    ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) { }
};
}}
namespace Scaleform { namespace Render {
enum FilterType
{
    Filter_Blur             = 0,
    Filter_Shadow           = 1,
    Filter_Glow             = 2,
    Filter_Bevel            = 3,
    Filter_GradientGlow     = 4,
    Filter_GradientBevel    = 5,
    Filter_Blur_End         = Filter_GradientBevel,
    Filter_ColorMatrix      = 8,
    Filter_Convolution      = 9,
    Filter_DisplacementMap  = 10,
    Filter_CacheAsBitmap,
};
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform { namespace Render {
enum RenderBufferType
{
    RBuffer_None,
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_DepthStencil,
    RBuffer_UserDepthStencil
};
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
    friend class RenderBufferManager;
public:
protected:
    const RenderBufferType Type;
    RenderBufferManager*   pManager;
    RenderTargetData*               pRenderTargetData;
    ImageSize              BufferSize;
};
class RenderTarget : public RenderBuffer
{
public:
    const Rect<int>& GetRect() const { return ViewRect; }
    virtual Texture*    GetTexture() const  ;
protected:
    Rect<int>       ViewRect;
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    enum ChannelBits
    {
        Channel_Red     = 1,
        Channel_Green   = 2,
        Channel_Blue    = 4,
        Channel_Alpha   = 8,
        Channel_RGB     = Channel_Red | Channel_Green | Channel_Blue
    };
protected:
private:
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
public:
    FilterType GetFilterType() const { return Type; }
protected:
    FilterType Type;
};
class BlurFilterImpl : public Filter
{
public:
    const BlurFilterParams& GetParams() const { return Params; }
protected:
    BlurFilterParams Params;
};
class BlurFilter : public BlurFilterImpl
{
public:
};
class ColorMatrixFilter : public Filter
{
public:
    static const unsigned ColorMatrixEntries = 20;
    float& operator [] (unsigned i)
    {
        ((void)0);
        ((void)0);
        return MatrixData[i];
    }
protected:
    float MatrixData[ColorMatrixEntries];
};
class DisplacementMapFilter : public Filter
{
public:
    enum DisplacementMode
    {
        DisplacementMode_Wrap,
        DisplacementMode_Clamp,
        DisplacementMode_Ignore,
        DisplacementMode_Color,
        DisplacementMode_Count
    };
    Ptr<Image>                  DisplacementMap;
    PointF                      MapPoint;
    DrawableImage::ChannelBits  ComponentX;
    DrawableImage::ChannelBits  ComponentY;
    DisplacementMode            Mode;
    float                       ScaleX, ScaleY;
    Color                       ColorValue;
};
}}
namespace Scaleform { namespace Render {
enum FilterTargets
{
    Target_Source,
    Target_Destination,
    Target_Original,
    Target_Alpha = Target_Original,
    Target_Count
};
}}
namespace Scaleform { namespace Render {
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
protected:
public:
protected:
public:
public:
protected:
public:
protected:
public:
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct Uniform
{
    enum UniformType
    {
        SU_alphatex,
        SU_boundColor,
        SU_compx,
        SU_compy,
        SU_cxadd,
        SU_cxmul,
        SU_cxmul1,
        SU_dsttex,
        SU_fsize,
        SU_mapScale,
        SU_maptex,
        SU_mipLevels,
        SU_mvp,
        SU_offset,
        SU_scale,
        SU_scolor,
        SU_scolor2,
        SU_srctex,
        SU_srctexscale,
        SU_tex,
        SU_texgen,
        SU_texscale,
        SU_textureDims,
        SU_vfmuniforms,
        SU_vfuniforms,
        SU_Count,
        SU_VertexSize = 1036,
        SU_FragSize = 52,
        SU_GeometrySize = 0,
        SU_HullSize = 0,
        SU_DomainSize = 0,
        SU_ComputeSize = 0,
        SU_TotalSize = SU_VertexSize + SU_FragSize + SU_GeometrySize + SU_HullSize + SU_DomainSize + SU_ComputeSize,
    };
};
struct UniformVar
{
    short         ShadowOffset;
    unsigned char ElementSize;
    short         Size;
};
struct ShaderDesc
{
    enum ShaderType
    {
        ST_Box1Blur = 524288,
        ST_Box1BlurMul,
        ST_start_shadows = 655360,
        ST_end_shadows = 655360 + 0x10201, // game: no SGrad shaders (see header)
    };
};
struct VertexShaderDesc
{
    const UniformVar*          Uniforms;
};
struct FragShaderDesc
{
    const UniformVar*          Uniforms;
};
}}}
namespace Scaleform { namespace Render {
template<typename Uniforms, typename Shader>
class ShaderInterfaceBase
{
protected:
    float    UniformData[Uniforms::SU_TotalSize];
    bool     UniformSet[Uniforms::SU_Count];
    Texture* Textures[4];
    bool     PrimitiveOpen;
public:
    void BeginPrimitive()
    {
        ((void)0);
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
    	memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }
    void SetUniform(const Shader& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->Uniforms[var].Size)
        {
    	    memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
                   sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        if (sd->pFDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
                   sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
	    UniformSet[var] = 1;
    }
    void SetMatrix(const Shader& sd, unsigned var, const Matrix2F &m, unsigned index = 0, unsigned batch = 0)
    {
        const float *rows = &m.M[0][0];
	    SetUniform(sd, var, rows, 8, index*2, batch);
    }
    void SetCxform(const Shader& sd, const Cxform & cx, unsigned index = 0, unsigned batch = 0)
    ;
};
template<typename ShaderDesc, typename VShaderDesc,
         class Uniforms, class ShaderInterface, class NativeTexture>
class StaticShaderManager
{
public:
    typedef typename ShaderDesc::ShaderType         ShaderType;
    typedef typename ShaderInterface::Shader        Shader;
protected:
public:
    bool SetFilterFill(const Matrix2F& mvp, const Cxform & cx, const Filter* filter, Ptr<RenderTarget> * targets,
                       unsigned* shaders, unsigned pass, unsigned passCount, const VertexFormat* pvf,
                       ShaderInterface* psi)
    {
        if ( !psi->SetStaticShader( (ShaderType)shaders[pass], pvf ) )
            return false;
        psi->BeginPrimitive();
        const Shader& pso = psi->GetCurrentShaders();
        psi->SetMatrix(pso, Uniforms::SU_mvp, mvp );
        bool shadowPass = shaders[pass] >= ShaderDesc::ST_start_shadows && shaders[pass] <= ShaderDesc::ST_end_shadows;
        NativeTexture* ptexture = (NativeTexture*)targets[Target_Source]->GetTexture();
        psi->SetTexture(pso, Uniforms::SU_tex, ptexture, ImageFillMode(Wrap_Clamp, Sample_Linear));
        Matrix2F texgen;
        const Rect<int>& srect = targets[Target_Source]->GetRect();
        texgen.AppendTranslation((float)srect.x1, (float)srect.y1);
        texgen.AppendScaling((float)srect.Width() / ptexture->GetSize().Width, (float)srect.Height() / ptexture->GetSize().Height);
        psi->SetUniform(pso, Uniforms::SU_texgen, &(texgen.M[0][0]), 8);
        if ( filter->GetFilterType() <= Filter_Blur_End )
        {
            BlurFilter* blurFilter = (BlurFilter*)filter;
            const BlurFilterParams& params = blurFilter->GetParams();
            psi->SetCxform(pso, cx);
            float texscale[2];
            texscale[0] = 1.0f / ptexture->GetSize().Width;
            texscale[1] = 1.0f / ptexture->GetSize().Height;
            float fsize[4];
            float blurx = Alg::Max( 1.0f, floorf(TwipsToPixels(params.BlurX)));
            float blury = Alg::Max( 1.0f, floorf(TwipsToPixels(params.BlurY)));
            if ( shaders[pass] == ShaderDesc::ST_Box1Blur || shaders[pass] == ShaderDesc::ST_Box1BlurMul)
            {
                if ( (pass & 1) == 0 )
                {
                    fsize[0] = (blurx-1)*0.5f;
                    fsize[1] = 0;
                    fsize[3] = 1.0f / (blurx);
                    texscale[1] = 0;
                }
                else
                {
                    fsize[0] = (blury-1)*0.5f;
                    fsize[1] = 0;
                    fsize[3] = 1.0f / (blury);
                    texscale[0] = 0;
                }
            }
            else if ( pass == passCount-1 && pass != 0)
            {
                fsize[0] = 0.0f;
                fsize[1] = (blury-1)*0.5f;
                fsize[3] = 1.0f / (blury);
            }
            else
            {
                fsize[0] = (blurx-1)*0.5f;
                fsize[1] = (blury-1)*0.5f;
                fsize[3] = 1.0f / (blurx * blury);
            }
            fsize[2] = (pass == passCount-1) ? params.Strength : 1.0f;
            fsize[0] = Alg::Max<float>((float)(double(1.0e-12)), fsize[0]);
            fsize[1] = Alg::Max<float>((float)(double(1.0e-12)), fsize[1]);
            psi->SetUniform(pso, Uniforms::SU_fsize, fsize, 4 );
            psi->SetUniform(pso, Uniforms::SU_texscale, texscale, 2 );
            if ( shadowPass )
            {
                float scolors[2][4];
                float srctexscale[2];
                float offset[2];
                params.Colors[0].GetRGBAFloat(scolors[0]);
                params.Colors[1].GetRGBAFloat(scolors[1]);
                offset[0] = -TwipsToPixels(params.Offset.x);
                offset[1] = -TwipsToPixels(params.Offset.y);
                if ( !(shaders[pass] & 0x4000) && !(shaders[pass] & 0x400) && targets[Target_Original] )
                {
                    NativeTexture* psrctex = (NativeTexture*)targets[Target_Original]->GetTexture();
                    srctexscale[0] = 1.0f / (psrctex->GetSize().Width * texscale[0] );
                    srctexscale[1] = 1.0f / (psrctex->GetSize().Height * texscale[1] );
                    psi->SetUniform(pso, Uniforms::SU_srctexscale, srctexscale, 2 );
                    psi->SetTexture(pso, Uniforms::SU_srctex, psrctex, ImageFillMode(Wrap_Clamp, Sample_Linear));
                }
                psi->SetUniform(pso, Uniforms::SU_scolor, scolors[0], 4 );
                psi->SetUniform(pso, Uniforms::SU_offset, offset, 2 );
                if (filter->GetFilterType() == Filter_Bevel)
                    psi->SetUniform(pso, Uniforms::SU_scolor2, scolors[1], 4 );
            }
        }
        else if (filter->GetFilterType() == Filter_ColorMatrix)
        {
            ColorMatrixFilter& matrixFilter = *(ColorMatrixFilter*)filter;
            float matrixData[ColorMatrixFilter::ColorMatrixEntries];
            memcpy(matrixData, &matrixFilter[0], sizeof(matrixData));
            typedef char assertion_failed___FILE___911[2*!!(ColorMatrixFilter::ColorMatrixEntries == 20)-1] ;;
            for (unsigned i = 0; i < 5; i++)
            {
                matrixData[i*4+0] = matrixData[i*4+0] * cx.M[0][0] * cx.M[0][3];
                matrixData[i*4+1] = matrixData[i*4+1] * cx.M[0][1] * cx.M[0][3];
                matrixData[i*4+2] = matrixData[i*4+2] * cx.M[0][2] * cx.M[0][3];
                matrixData[i*4+3] = matrixData[i*4+3] * cx.M[0][3];
            }
            matrixData[16] = (matrixData[16] + cx.M[1][0] * 1.f/255.f) * cx.M[0][3];
            matrixData[17] = (matrixData[17] + cx.M[1][1] * 1.f/255.f) * cx.M[0][3];
            matrixData[18] = (matrixData[18] + cx.M[1][2] * 1.f/255.f) * cx.M[0][3];
            matrixData[19] = (matrixData[19] + cx.M[1][3] * 1.f/255.f) * cx.M[0][3];
            psi->SetUniform(pso, Uniforms::SU_cxadd, &(matrixData[16]), 4 );
            psi->SetUniform(pso, Uniforms::SU_cxmul, &(matrixData[0]), 16 );
        }
        else if (filter->GetFilterType() == Filter_DisplacementMap)
        {
            const DisplacementMapFilter* dmFilter = reinterpret_cast<const DisplacementMapFilter*>(filter);
            ImageFillMode fillMode(Wrap_Clamp, Sample_Linear);
            if (dmFilter->Mode == DisplacementMapFilter::DisplacementMode_Wrap)
                fillMode = ImageFillMode(Wrap_Repeat, Sample_Linear);
            NativeTexture* pmaptex = (NativeTexture*)dmFilter->DisplacementMap->GetTexture(0);
            psi->SetTexture(pso, Uniforms::SU_maptex, pmaptex, fillMode);
            float compx[4], compy[4], mapScale[4], scale[2];
            memset(compx, 0, sizeof(compx));
            memset(compy, 0, sizeof(compy));
            memset(mapScale, 0, sizeof(mapScale));
            memset(scale, 0, sizeof(scale));
            switch(dmFilter->ComponentX)
            {
            default: ((void)0);
            case DrawableImage::Channel_Red:    compx[0] = 1; break;
            case DrawableImage::Channel_Green:  compx[1] = 1; break;
            case DrawableImage::Channel_Blue:   compx[2] = 1; break;
            case DrawableImage::Channel_Alpha:  compx[3] = 1; break;
            }
            switch(dmFilter->ComponentY)
            {
            default: ((void)0);
            case DrawableImage::Channel_Red:    compy[0] = 1; break;
            case DrawableImage::Channel_Green:  compy[1] = 1; break;
            case DrawableImage::Channel_Blue:   compy[2] = 1; break;
            case DrawableImage::Channel_Alpha:  compy[3] = 1; break;
            }
            mapScale[0] = ((float)ptexture->GetSize().Width / pmaptex->GetSize().Width);
            mapScale[1] = ((float)ptexture->GetSize().Height / pmaptex->GetSize().Height);
            mapScale[2] = dmFilter->MapPoint.x / pmaptex->GetSize().Width;
            mapScale[3] = dmFilter->MapPoint.y / pmaptex->GetSize().Height;
            scale[0] = dmFilter->ScaleX / ptexture->GetSize().Width;
            scale[1] = dmFilter->ScaleY / ptexture->GetSize().Height;
            psi->SetUniform(pso, Uniforms::SU_compx, compx, 4);
            psi->SetUniform(pso, Uniforms::SU_compy, compy, 4);
            psi->SetUniform(pso, Uniforms::SU_mapScale, mapScale, 4);
            psi->SetUniform(pso, Uniforms::SU_scale, scale, 2);
            if (dmFilter->Mode == DisplacementMapFilter::DisplacementMode_Color)
            {
                float boundColor[4];
                dmFilter->ColorValue.GetRGBAFloat(boundColor);
                psi->SetUniform(pso, Uniforms::SU_boundColor, boundColor, 4);
            }
        }
        psi->Finish(1);
        return true;
    }
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct VertexShader
{
};
struct FragShader
{
};
struct ShaderPair
{
    const VertexShader*     pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader*       pFS;
    const FragShaderDesc*   pFDesc;
    const VertexFormat*     pVFormat;
    const ShaderPair* operator->() const ;
};
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair>
{
    HAL*                            pHal;
    ShaderPair                      CurShaders;
public:
    typedef const ShaderPair Shader;
    const Shader&       GetCurrentShaders() const { return CurShaders; }
    bool                SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
    void                SetTexture(Shader, unsigned stage, Render::Texture* ptexture, ImageFillMode fm, unsigned index = 0);
    void                Finish(unsigned meshCount);
};
}}}
namespace Scaleform { namespace Render { namespace D3D1x {
class Texture : public Render::Texture
{
public:
protected:
};
}}}
namespace Scaleform { namespace Render {
template bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface, D3D1x::Texture>::SetFilterFill(const Matrix2F& mvp, const Cxform & cx, const Filter* filter, Ptr<RenderTarget> * targets,
                       unsigned* shaders, unsigned pass, unsigned passCount, const VertexFormat* pvf,
                       D3D1x::ShaderInterface* psi);
}}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetFilterFill

// @f4 0x142151290  Scaleform/render/render_shader.h:235
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetMatrix_MatrixPoolImpl {
// src: PC_PDB_2019 0x142151290
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4 { public: T rows[2][4]; void SetToAppend(const Matrix2x4&,const Matrix2x4&,const Matrix2x4&); };
template<class T> class Matrix3x4 { public: T rows[3][4]; void MultiplyMatrix(const Matrix3x4&,const Matrix2x4<T>&); };
template<class T> class Matrix4x4 { public: T rows[4][4]; void MultiplyMatrix(const Matrix4x4&,const Matrix3x4<T>&); };
class MatrixState { public: char matrixData[0x1e0]; Matrix2x4<float> viewport; const Matrix4x4<float>& GetUVP() const; };
namespace MatrixPoolImpl {
struct DataHeader { void* owner; unsigned refs; unsigned short size; unsigned char units,format; };
class HMatrix {
public: DataHeader** handle;
    template<class M> const M& Get() const {
        DataHeader* data=*handle;
        int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[data->format&15][4]*16;
        return *reinterpret_cast<const M*>(reinterpret_cast<const char*>(data+1)+offset);
    }
    bool Has3D() const { return ((*handle)->format & 16)!=0; }
};
}
namespace D3D1x { struct Uniform; struct ShaderPair; }
template<class U,class S> class ShaderInterfaceBase {
public:
    void SetUniform(const S&,unsigned,const float*,unsigned,unsigned,unsigned);
    void SetMatrix(const S&,unsigned,const Matrix2x4<float>&,const MatrixPoolImpl::HMatrix&,const MatrixState*,unsigned,unsigned);
};
template<> void ShaderInterfaceBase<D3D1x::Uniform,D3D1x::ShaderPair>::SetMatrix(const D3D1x::ShaderPair& sd,unsigned var,const Matrix2x4<float>& m1,const MatrixPoolImpl::HMatrix& m2,const MatrixState* Matrices,unsigned index,unsigned batch) {
    if (m2.Has3D()) {
        __declspec(align(16)) Matrix3x4<float> model;
        model.MultiplyMatrix(m2.Get<Matrix3x4<float> >(),m1);
        __declspec(align(16)) Matrix4x4<float> m;
        m.MultiplyMatrix(Matrices->GetUVP(),model);
        SetUniform(sd,var,m.rows[0],16,index,batch);
    } else {
        __declspec(align(16)) Matrix2x4<float> m;
        m.SetToAppend(m1,m2.Get<Matrix2x4<float> >(),Matrices->viewport);
        SetUniform(sd,var,m.rows[0],8,index*2,batch);
    }
}
}}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetMatrix_MatrixPoolImpl

// @f4 0x1421513e0  Scaleform/render/render_shader.h:712
namespace ns_Scaleform_Render_StaticShaderManager_SetPrimitiveFill {
// src: PC_PDB_2019 0x1421513e0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template Ptr: the smart pointer, only the conversion to the pointer is used here)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum WrapMode and SampleMode, the values used here)
        enum WrapMode
        {
            Wrap_Clamp = 1
        };
        enum SampleMode
        {
            Sample_Linear = 2
        };

        // src: PDB 1.10.155 (enum PrimitiveFillType)
        enum PrimitiveFillType
        {
            PrimFill_None = 0,
            PrimFill_Mask = 1,
            PrimFill_SolidColor = 2,
            PrimFill_VColor = 3,
            PrimFill_VColor_EAlpha = 4,
            PrimFill_Texture = 5,
            PrimFill_Texture_EAlpha = 6,
            PrimFill_Texture_VColor = 7,
            PrimFill_Texture_VColor_EAlpha = 8,
            PrimFill_2Texture = 9,
            PrimFill_2Texture_EAlpha = 10,
            PrimFill_UVTexture = 11,
            PrimFill_UVTextureAlpha_VColor = 12,
            PrimFill_UVTextureDFAlpha_VColor = 13
        };

        // src: PDB 1.10.155 (enum PrimitiveFillFlags)
        enum PrimitiveFillFlags
        {
            FF_Multiply = 1,
            FF_Invert = 2,
            FF_AlphaWrite = 4,
            FF_Cxform = 8,
            FF_3DProjection = 0x10,
            FF_Blending = 0x20
        };

        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& src) { *this = src; }
            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            void SetIdentity()
            {
                M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
            }

            Matrix2x4& Append(const Matrix2x4& m);
        };

        // The library's static identity matrix has no name in the shared map.
        extern const Matrix2x4<float> Scaleform_Render_Matrix2x4_float_Identity;

        // src: PDB 1.10.155 (class Color: the four 8-bit channels share the 32-bit value; the copy constructor is user-declared)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(const Color& c) { Channels = c.Channels; }
            Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char a8 = 0)
            {
                Channels.Red = red;
                Channels.Green = green;
                Channels.Blue = blue;
                Channels.Alpha = a8;
            }

            unsigned char GetAlpha() const { return Channels.Alpha; }
            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            Rgb32 Channels;
        };

        // src: PDB 1.10.155 (class Cxform: two rows of four floats; the comparison stays in the library)
        class Cxform
        {
        public:
            bool operator!=(const Cxform& cx) const;
            bool RequiresBlend() const { return M[0][3] < 1.0f; }

            float M[2][4];
        };

        // The library's static identity transform has no name in the shared map.
        extern const Cxform Scaleform_Render_Cxform_Identity;

        // src: PDB 1.10.155 (struct ImageFillMode: one byte of wrap and sample bits; the copy constructor is user-declared)
        struct ImageFillMode
        {
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}

            unsigned char Fill;
        };

        // src: PDB 1.10.155 (class Texture: the stage count sits at +0x3d)
        class Texture
        {
        public:
            unsigned GetTextureStageCount() const { return TextureCount; }

            unsigned char unknown000[0x30];
            ImageSize ImgSize;                      // +0x30
            unsigned char unknown038[5];
            unsigned char TextureCount;             // +0x3d
        };

        // src: PDB 1.10.155 (class Mesh: the vertex matrix sits at +0xc0)
        class Mesh
        {
        public:
            unsigned char unknown000[0xc0];
            Matrix2x4<float> VertexMatrix;          // +0xc0
        };

        // src: PDB 1.10.155 (class MatrixState: only passed on here)
        class MatrixState;

        // src: PDB 1.10.155 (the matrix pool: handles to matrix data blocks; the element table has no name in the shared map)
        namespace MatrixPoolImpl
        {
            enum
            {
                Pool_DataUnitSize = 16
            };

            struct HMatrixConstants
            {
                enum ElementIndex
                {
                    Element_Cxform = 0,
                    Element_T0 = 1,
                    Element_T1 = 2,
                    Element_UserData = 3,
                    Element_Matrix = 4
                };

                enum FormatBits
                {
                    Has_TableMask = 15
                };

                struct ElementsInfo
                {
                    unsigned char Offsets[5];
                };
            };

            extern const HMatrixConstants::ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

            // src: PDB 1.10.155 (class DataHeader: sits in memory before every matrix data set; the format byte is at +0xf)
            class DataHeader : public HMatrixConstants
            {
            public:
                unsigned char* GetDataStart() { return (unsigned char*)this + Pool_DataUnitSize; }
                void* GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize; }
                Matrix2x4<float>* GetTextureMatrixPtr(ElementIndex e) { return (Matrix2x4<float>*)GetData(e); }
                Cxform* GetCxformPtr() { return (Cxform*)GetData(Element_Cxform); }
                const ElementsInfo& GetElementInfo() const { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
                bool FormatHasElement(ElementIndex index) { return (Format & (1 << index)) != 0; }

                void* pHandle;                      // +0x0
                unsigned long RefCount;             // +0x8
                short DataPageOffset;               // +0xc
                unsigned char UnitSize;             // +0xe
                unsigned char Format;               // +0xf
            };

            // src: PDB 1.10.155 (struct EntryHandle: points to the data header)
            struct EntryHandle
            {
                Matrix2x4<float>* GetTextureMatrixPtr(HMatrixConstants::ElementIndex e) { return pHeader->GetTextureMatrixPtr(e); }
                Cxform* GetCxformPtr() { return pHeader->GetCxformPtr(); }
                bool FormatHasElement(HMatrixConstants::ElementIndex index) const { return pHeader->FormatHasElement(index); }

                DataHeader* pHeader;
            };

            // src: PDB 1.10.155 (class HMatrix: a handle to the matrix data, the null handle points at the identity)
            class HMatrix : public HMatrixConstants
            {
            public:


                const Cxform& GetCxform() const
                {
                    if (!pHandle->FormatHasElement(Element_Cxform))
                        return Scaleform_Render_Cxform_Identity;
                    return *pHandle->GetCxformPtr();
                }

                const Matrix2x4<float>& GetTextureMatrix(unsigned index) const
                {
                    ElementIndex element = (ElementIndex)(Element_T0 + index);
                    if (!pHandle->FormatHasElement(element))
                        return Scaleform_Render_Matrix2x4_float_Identity;
                    return *pHandle->GetTextureMatrixPtr(element);
                }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (struct: the fill's data)
        struct PrimitiveFillData
        {
            PrimitiveFillType Type;                 // +0x0
            Color SolidColor;                       // +0x4
            ImageFillMode FillModes[2];             // +0x8
            Ptr<Texture> Textures[2];               // +0x10
            const void* pFormat;                    // +0x20
        };

        // The library's blend test on the fill data has no name in the shared map.
        bool Scaleform_Render_PrimitiveFillData_RequiresBlend(const PrimitiveFillData* data);
        // The library's solid test on a fill type has no name in the shared map.
        bool Scaleform_Render_PrimitiveFill_IsSolid(unsigned type);

        // src: PDB 1.10.155 (class PrimitiveFill: the fill data sits at +0x10)
        class PrimitiveFill
        {
        public:
            PrimitiveFillType GetType() const { return Data.Type; }
            Color GetSolidColor() const { return Data.SolidColor; }
            Texture* GetTexture(unsigned index) const { return Data.Textures[index]; }
            ImageFillMode GetFillMode(unsigned index) const { return Data.FillModes[index]; }

            unsigned char unknown000[0x10];
            PrimitiveFillData Data;                 // +0x10
            unsigned char unknown038[8];
        };

        // src: PDB 1.10.155 (class Primitive: only the mesh entry is used here)
        class Primitive
        {
        public:
            struct MeshEntry
            {
                MatrixPoolImpl::HMatrix M;          // +0x0
                Ptr<Mesh> pMesh;                    // +0x8
            };
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler; the slots this function calls are named, the others by their offset)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual PrimitiveFillType GetFillType(PrimitiveFillType type) const;
            virtual Color GetColor(Color c) const;
            virtual void unknown058();
            virtual Cxform GetCxform(const Cxform& cx) const;
            virtual void SetFillFlags(unsigned flags);
        };

        // src: PDB 1.10.155 (struct VertexFormat: only named)
        struct VertexFormat;

        namespace D3D1x
        {
            struct Uniform;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (class Texture: the renderer's texture)
            class Texture : public Render::Texture
            {
            };

            // src: PDB 1.10.155 (struct, the shader type values used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_None = 0
                };
            };

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct BatchVar)
            struct BatchVar
            {
                signed char Array;
                signed char Offset;
                unsigned char Size;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform tables are used here)
            struct VertexShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
                unsigned char unknown030[0x88];
            };
            struct FragShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (uniform slot numbers, the ones used here)
        namespace Uniforms
        {
            enum
            {
                SU_cxmul = 5,
                SU_cxadd = 4,
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform bookkeeping; SetUniform0, SetUniform, SetColor, SetCxform and
        // GetParameterStage written in the class after the Scaleform GFx 4.3 source)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            unsigned GetParameterStage(const ShaderPairT& sd, unsigned var, int index = 0) const
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0 && index < sd.pVDesc->BatchUniforms[var].Size)
                    return 0x10000 | sd.pVDesc->BatchUniforms[var].Size;
                else if (sd.pVDesc->Uniforms[var].Location >= 0 && index < sd.pVDesc->Uniforms[var].Size)
                    return 0x10000 | sd.pVDesc->Uniforms[var].Size / sd.pVDesc->Uniforms[var].ElementSize;
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0 && index < sd.pFDesc->BatchUniforms[var].Size)
                    return 0x20000 | sd.pFDesc->BatchUniforms[var].Size;
                else if (sd.pFDesc->Uniforms[var].Location >= 0 && index < sd.pFDesc->Uniforms[var].Size)
                    return 0x20000 | sd.pFDesc->Uniforms[var].Size / sd.pVDesc->Uniforms[var].ElementSize;
                else
                    return 0;
            }

            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

            void SetUniform(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pVDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pVDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pVDesc->Uniforms[arrayVar].BatchSize + sd.pVDesc->BatchUniforms[var].Offset + index);
                }
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pFDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pFDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pFDesc->Uniforms[arrayVar].BatchSize + sd.pFDesc->BatchUniforms[var].Offset + index);
                }
                else
                    SetUniform0(sd, var, v, n, index, batch);
            }

            void SetColor(const ShaderPairT& sd, unsigned var, Color c, unsigned index = 0, unsigned batch = 0)
            {
                const float scale = 1.0f / 255.0f;
                float rgba[4] =
                {
                    c.GetRed() * scale, c.GetGreen() * scale,
                    c.GetBlue() * scale, c.GetAlpha() * scale
                };
                SetUniform(sd, var, rgba, 4, index, batch);
            }

            void SetCxform(const ShaderPairT& sd, const Cxform& cx, unsigned index = 0, unsigned batch = 0)
            {
                const float (*channels)[4] = &cx.M[0];

                SetUniform(sd, Uniforms::SU_cxmul, channels[0], 4, index, batch);
                SetUniform(sd, Uniforms::SU_cxadd, channels[1], 4, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* elements = &m.M[0][0];
                SetUniform(sd, var, elements, 8, index * 2, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m1, const MatrixPoolImpl::HMatrix& m2,
                           const MatrixState* Matrices, unsigned index = 0, unsigned batch = 0);

            void SetUserUniforms(const ShaderPairT& sd, const MatrixPoolImpl::HMatrix& m, int batch = 0);

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                const ShaderPair& GetCurrentShaders() const { return CurShaders; }
                bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
                void SetTexture(const ShaderPair sd, unsigned var, Render::Texture* ptexture, ImageFillMode fm, unsigned index = 0);

                void* pHal;                     // +0x1148
                ShaderPair CurShaders;          // +0x1150
                unsigned char unknown1178[0x18];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: the shader choice for a fill, written after the Scaleform GFx 4.3 source)
        template <class Q1, class Q2, class Q3, class Q4, class Q5>
        class StaticShaderManager
        {
        public:
            typedef typename Q1::ShaderType ShaderType;
            typedef Q5 NativeTexture;

            virtual ~StaticShaderManager();

            ShaderType StaticShaderForFill(PrimitiveFill* pfill, unsigned& fillflags, unsigned batchType);

            const D3D1x::ShaderPair& SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType, const VertexFormat* pvf,
                                                      unsigned meshCount, const MatrixState* Matrices, const Primitive::MeshEntry* pmeshes,
                                                      Q4* psi);

            unsigned char unknown008[0x20];
            ProfileViews* Profiler;                 // +0x28
            unsigned char unknown030[0x37138];
        };


        // src: PC_PDB_2019 0x1421513e0 (function name, parameter names, local names)
        template <>
        const D3D1x::ShaderPair& StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                                     D3D1x::Texture>::SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType,
                                                                                       const VertexFormat* pvf, unsigned meshCount,
                                                                                       const MatrixState* Matrices, const Primitive::MeshEntry* pmeshes,
                                                                                       D3D1x::ShaderInterface* psi)
        {
            PrimitiveFillType kind = Profiler->GetFillType(pfill->GetType());

            if ((fillFlags & FF_Blending) == 0 && Scaleform_Render_PrimitiveFillData_RequiresBlend(&pfill->Data))
                fillFlags |= FF_Blending;

            if ((fillFlags & (FF_Blending | FF_Cxform)) != (FF_Blending | FF_Cxform))
            {
                for (unsigned i = 0; i < meshCount; i++)
                {
                    Cxform finalCx = Profiler->GetCxform(pmeshes[i].M.GetCxform());
                    if (finalCx != Scaleform_Render_Cxform_Identity)
                    {
                        fillFlags |= FF_Cxform;
                        if (finalCx.RequiresBlend())
                            fillFlags |= FF_Blending;
                        break;
                    }
                }
            }

            ShaderType shaderType = StaticShaderForFill(pfill, fillFlags, batchType);

            Profiler->SetFillFlags(fillFlags);

            psi->SetStaticShader(shaderType, pvf);
            const D3D1x::ShaderPair& current = psi->GetCurrentShaders();
            bool isSolid = Scaleform_Render_PrimitiveFill_IsSolid(kind);

            if (isSolid)
                psi->SetColor(current, Uniforms::SU_cxmul, Profiler->GetColor(pfill->GetSolidColor()));
            else if (kind >= PrimFill_Texture)
            {
                NativeTexture* texture0 = (NativeTexture*)pfill->GetTexture(0);

                ImageFillMode mode0 = pfill->GetFillMode(0);

                psi->SetTexture(current, Uniforms::SU_tex, texture0, mode0);
                if ((kind == PrimFill_2Texture) || (kind == PrimFill_2Texture_EAlpha))
                {
                    NativeTexture* texture1 = (NativeTexture*)pfill->GetTexture(1);
                    ImageFillMode mode1 = pfill->GetFillMode(1);

                    psi->SetTexture(current, Uniforms::SU_tex, texture1, mode1, texture0->GetTextureStageCount());
                }
            }

            if (kind == PrimFill_UVTextureDFAlpha_VColor)
            {
                for (unsigned i = 0; i < meshCount; i++)
                {
                    psi->SetUserUniforms(current, pmeshes[i].M, i);
                }
            }

            unsigned texgenCount = (psi->GetParameterStage(current, Uniforms::SU_texgen) & 0xffff) >> 1;

            for (unsigned i = 0; i < meshCount; i++)
            {
                psi->SetMatrix(current, Uniforms::SU_mvp, pmeshes[i].pMesh->VertexMatrix, pmeshes[i].M, Matrices, 0, i);

                if (kind == PrimFill_Mask)
                    psi->SetColor(current, Uniforms::SU_cxmul, Profiler->GetColor(Color(128, 0, 0, 128)));
                else if (fillFlags & FF_Cxform)
                    psi->SetCxform(current, Profiler->GetCxform(pmeshes[i].M.GetCxform()), 0, i);

                for (unsigned stage = 0; stage < texgenCount; stage++)
                {
                    Matrix2x4<float> m(pmeshes[i].pMesh->VertexMatrix);
                    m.Append(pmeshes[i].M.GetTextureMatrix(stage));
                    psi->SetMatrix(current, Uniforms::SU_texgen, m, stage, i);
                }
            }

            return current;
        }


    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetPrimitiveFill

// @f4 0x142151cf0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:789
namespace ns_Scaleform_Render_D3D1x_HAL_SetRenderTarget {
struct MatrixState;
struct RefCountImpl;
struct RenderTargetEntry;
struct RenderTargetArray;
struct ID3D11DeviceContext;
struct HAL;

void Scaleform_Render_MatrixState_ctor_Render_HAL(MatrixState* state);
void Scaleform_RefCountImplCore_dtor(MatrixState* state);
void Scaleform_RefCountImpl_Release(RefCountImpl* object);
void Scaleform_Render_HAL_RenderTargetEntry_operator_assign(RenderTargetEntry* destination, const RenderTargetEntry* source);
void Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(RenderTargetArray* array, const void* source, uint64_t count);
void Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL(RenderTargetEntry* destination, const RenderTargetEntry* source);


struct RenderTargetState {
    uint8_t unk00[0x20];
    void* object;
    void* unk28;
};

struct RenderTarget {
    virtual void unk00() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;

    uint8_t unk08[0x18];
    RenderTargetState* state;
};

struct ID3D11DeviceContext {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDevice() = 0;
    virtual void GetPrivateData() = 0;
    virtual void SetPrivateData() = 0;
    virtual void SetPrivateDataInterface() = 0;
    virtual void VSSetConstantBuffers() = 0;
    virtual void PSSetShaderResources() = 0;
    virtual void PSSetShader() = 0;
    virtual void PSSetSamplers() = 0;
    virtual void VSSetShader() = 0;
    virtual void DrawIndexed() = 0;
    virtual void Draw() = 0;
    virtual void Map() = 0;
    virtual void Unmap() = 0;
    virtual void PSSetConstantBuffers() = 0;
    virtual void IASetInputLayout() = 0;
    virtual void IASetVertexBuffers() = 0;
    virtual void IASetIndexBuffer() = 0;
    virtual void DrawIndexedInstanced() = 0;
    virtual void DrawInstanced() = 0;
    virtual void GSSetConstantBuffers() = 0;
    virtual void GSSetShader() = 0;
    virtual void IASetPrimitiveTopology() = 0;
    virtual void VSSetShaderResources() = 0;
    virtual void VSSetSamplers() = 0;
    virtual void Begin() = 0;
    virtual void End() = 0;
    virtual void GetData() = 0;
    virtual void SetPredication() = 0;
    virtual void GSSetShaderResources() = 0;
    virtual void GSSetSamplers() = 0;
    virtual void OMSetRenderTargets(uint32_t flags, void* data, void* extra) = 0;
};

struct RefCountImpl {
    virtual void unk00() = 0;
};

struct MatrixState {
    uint8_t unk00[0x288];
    RefCountImpl* refCount;
};

struct RenderTargetEntry {
    RenderTargetEntry()
    {
        target = 0;
        Scaleform_Render_MatrixState_ctor_Render_HAL(&matrixState);
    }

    RenderTarget* target;
    uint64_t unk08;
    MatrixState matrixState;
    uint8_t unk2a0[0x30];
    __m128i unk2d0;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint32_t unk2f0;
    uint32_t unk2f4;
    uint64_t unk2f8;
    uint64_t unk300;
    uint32_t unk308;
    uint8_t unk30c[4];
};

struct RenderTargetArray {
    RenderTargetEntry* data;
    uint64_t size;
};

struct HAL {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void prepare() = 0;

    uint8_t unk08Data[8];
    uint8_t flags;
    uint8_t unk11[0x267];
    RenderTargetArray renderTargets;
    uint8_t unk288[0x38408];
    ID3D11DeviceContext* context;
};

// src: PC_PDB_2019 0x142151cf0
bool Scaleform_Render_D3D1x_HAL_SetRenderTarget(HAL* hal, RenderTarget* ptarget, bool setState)
{
    if (hal->flags & 4)
        hal->prepare();

    if (hal->flags & 8)
        return false;

    RenderTargetEntry entry;

    RenderTargetState* state = ptarget->state;

    entry.unk2d0 = _mm_setzero_si128();
    entry.unk2e0 = 0;
    entry.unk2e8 = 0;
    entry.unk300 = 0;
    entry.unk2f8 = 0;
    entry.unk308 = 0;
    entry.unk2f4 = 1;
    entry.unk2f0 = 1;

    void* prtView = state->object;

    if (setState) {
        void* extra = state->unk28;
        hal->context->OMSetRenderTargets(1, &prtView, extra);
    }

    ptarget->addRef();

    if (entry.target)
        entry.target->release();

    entry.target = ptarget;

    if (hal->renderTargets.size > 0) {
        Scaleform_Render_HAL_RenderTargetEntry_operator_assign(&hal->renderTargets.data[0], &entry);
    } else {
        RenderTargetArray& array = hal->renderTargets;
        Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(&array, &array, array.size + 1);
        RenderTargetEntry* dst = &array.data[array.size - 1];
        if (dst)
            Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL(dst, &entry);
    }

    if (entry.matrixState.refCount)
        Scaleform_RefCountImpl_Release(entry.matrixState.refCount);

    Scaleform_RefCountImplCore_dtor(&entry.matrixState);

    if (entry.target)
        entry.target->release();

    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_SetRenderTarget

// @f4 0x142152f90  Scaleform/render/d3d1x/D3D1x_HAL.cpp:467
#pragma push_macro("FAILED")
namespace ns_Scaleform_Render_D3D1x_HAL_createBlendStates {
// src: Scaleform GFx 4.3.28, Src/Render/D3D1x/D3D1x_HAL.cpp, HAL::createBlendStates (D3D11 instantiation)
// src: PC_PDB_2019 0x142152f90

extern "C" void* memset(void*, int, size_t);

struct D3D11_RENDER_TARGET_BLEND_DESC
{
    int           BlendEnable;
    unsigned      SrcBlend;
    unsigned      DestBlend;
    unsigned      BlendOp;
    unsigned      SrcBlendAlpha;
    unsigned      DestBlendAlpha;
    unsigned      BlendOpAlpha;
    unsigned char RenderTargetWriteMask;
};

struct D3D11_BLEND_DESC
{
    int AlphaToCoverageEnable;
    int IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
};

class ID3D11BlendState;

class ID3D11Device
{
public:
    virtual long QueryInterface();
    virtual long AddRef();
    virtual long Release();
    virtual long s3();
    virtual long s4();
    virtual long s5();
    virtual long s6();
    virtual long s7();
    virtual long s8();
    virtual long s9();
    virtual long s10();
    virtual long s11();
    virtual long s12();
    virtual long s13();
    virtual long s14();
    virtual long s15();
    virtual long s16();
    virtual long s17();
    virtual long s18();
    virtual long s19();
    virtual long CreateBlendState(const D3D11_BLEND_DESC* pBlendStateDesc, ID3D11BlendState** ppBlendState);
};

#define FAILED(hr) (((long)(hr)) < 0)

namespace Scaleform { namespace Render {

enum { Blend_Count = 20, BlendTypeCount = 41 };

struct BlendModeDescriptor
{
    int Operator;
    int SourceColor;
    int DestColor;
    int AlphaOperator;
    int SourceAlpha;
    int DestAlpha;
};

extern const BlendModeDescriptor Scaleform_Render_HAL_BlendModeTable[Blend_Count];
extern const unsigned BlendOps[4];
extern const unsigned BlendFactors[6];

namespace D3D1x {

class HAL
{
public:
    bool createBlendStates();
private:
    char pad0[0x38688];
    ID3D11Device* pDevice;
    char pad1[0x389c8 - 0x38690];
    ID3D11BlendState* BlendStates[BlendTypeCount];
};

bool HAL::createBlendStates()
{
    memset(BlendStates, 0, sizeof BlendStates);
    for (unsigned i = 0; i < BlendTypeCount; ++i)
    {
        D3D11_BLEND_DESC desc;

        memset(&desc, 0, sizeof desc);
        unsigned mode = i;
        bool sourceAc = false;

        D3D11_RENDER_TARGET_BLEND_DESC& rt0 = desc.RenderTarget[0];

        if (i >= Blend_Count * 2)
        {
            rt0.BlendEnable = 0;
            rt0.RenderTargetWriteMask = 0;
        }
        else
        {
            rt0.BlendEnable = 1;
            rt0.RenderTargetWriteMask = 0xf;

            if (i >= Blend_Count)
            {
                mode -= Blend_Count;
                sourceAc = true;
            }
        }
        mode %= Blend_Count;

        rt0.BlendOp        = BlendOps[Scaleform_Render_HAL_BlendModeTable[mode].Operator];
        rt0.SrcBlend       = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].SourceColor];
        rt0.DestBlend      = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].DestColor];
        rt0.BlendOpAlpha   = BlendOps[Scaleform_Render_HAL_BlendModeTable[mode].AlphaOperator];
        rt0.SrcBlendAlpha  = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].SourceAlpha];
        rt0.DestBlendAlpha = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].DestAlpha];

        if (sourceAc && rt0.SrcBlend == 5)
            rt0.SrcBlend = 2;

        if (FAILED(pDevice->CreateBlendState(&desc, &BlendStates[i])))
            return false;
    }
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_createBlendStates
#pragma pop_macro("FAILED")

// @f4 0x142153120  Scaleform/render/d3d1x/D3D1x_HAL.cpp:652
namespace ns_Scaleform_Render_D3D1x_HAL_createConstantBuffers {
namespace Scaleform {
namespace Render {
namespace D3D1x {
class HAL {
    unsigned char renderState[0x38688];
    ID3D11Device* pDevice;
    unsigned char shaderState[0x4d8];
    ID3D11Buffer* pConstantBuffers[8];

public:
    bool createConstantBuffers();
};

// src: PC_PDB_2019 0x142153120
bool HAL::createConstantBuffers() {
    // CreateBuffer stores its owned references directly in the slots used by teardown.
    memset(pConstantBuffers, 0, sizeof(pConstantBuffers));
    D3D11_BUFFER_DESC desc = {};
    for (unsigned index = 0; index < 8; ++index) {
        desc.ByteWidth = 0x40c0;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(pDevice->CreateBuffer(&desc, nullptr, &pConstantBuffers[index])))
            return false;
    }
    return true;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_createConstantBuffers

// @f4 0x142153200  Scaleform/render/d3d1x/D3D1x_HAL.cpp:929
namespace ns_Scaleform_Render_D3D1x_HAL_createDefaultRenderBuffer {
namespace Scaleform
{
template <class T>
class Ptr
{
public:
    Ptr() : pObject(nullptr) {}
    explicit Ptr(T* object) : pObject(object) {}
    void Release()
    {
        if (pObject)
            pObject->Release();
    }

    void Pick(T* object)
    {
        Release();
        pObject = object;
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    T*& GetRawRef() { return pObject; }

private:
    T* pObject;
};

struct AllocInfo
{
    unsigned StatId;
};

// src: reasoned name for the allocation category shared by both buffers.
enum { StatRender_RenderBuffer_Mem = 72 };

struct MemoryHeap;
struct MemoryHeapVTable
{
    typedef void (*Slot)(MemoryHeap*);
    Slot precedingMethods[14];
    void* (*AllocAutoHeap)(MemoryHeap*, const void*, size_t, const AllocInfo*);
};

struct MemoryHeap
{
    const MemoryHeapVTable* Methods;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
    RefCountImplCore() : RefCount(1) {}

private:
    volatile int RefCount;
};

namespace Render
{
template <class T>
struct Size
{
    T Width;
    T Height;

    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}

    Size& operator=(const Size& other)
    {
        Width = other.Width;
        Height = other.Height;
        return *this;
    }
};

struct RenderBufferManager;
class TextureManager;

enum RenderBufferType
{
    RBuffer_Default = 1,
    RBuffer_DepthStencil = 5
};

class RenderBuffer;
struct RenderBufferVTable
{
    void* (*DeletingDestructor)(RenderBuffer*, unsigned);
    void (*AddRef)(RenderBuffer*);
    void (*Release)(RenderBuffer*);
};

// src: reasoned identification of the RenderBuffer, RenderTarget, and DepthStencilBuffer tables.
extern "C" const RenderBufferVTable Scaleform_Render_RenderBuffer_vftable;
extern "C" const RenderBufferVTable Scaleform_Render_RenderTarget_vftable;
extern "C" const RenderBufferVTable Scaleform_Render_DepthStencilBuffer_vftable;

class RenderBuffer : public RefCountImplCore
{
public:
    virtual ~RenderBuffer();
    virtual void AddRef();

    virtual void Release();

protected:
    RenderBuffer(const RenderBufferVTable& methods, RenderBufferType type, RenderBufferManager* manager,
                 const Size<unsigned long>& size)
    {
        SetMethods(methods);
        Type = type;
        pManager = manager;
        pData = nullptr;
        BufferSize = Size<unsigned long>(size.Width, size.Height);
    }

    RenderBuffer(RenderBufferType type, unsigned long width, unsigned long height)
        : Type(type), pManager(nullptr), pData(nullptr), BufferSize(width, height)
    {
    }

    void SetMethods(const RenderBufferVTable& methods)
    {
        // These constructors install the external class tables on the refcount base.
        const RenderBufferVTable* table = &methods;
        memcpy(this, &table, sizeof(table));
    }

    void* operator new(size_t size, const void* owner) throw()
    {
        const AllocInfo info = {StatRender_RenderBuffer_Mem};
        MemoryHeap* heap = Scaleform_Memory_pGlobalHeap;
        return heap->Methods->AllocAutoHeap(heap, owner, size, &info);
    }

    void operator delete(void* object);
    void operator delete(void* object, const void* owner);

    RenderBufferType Type;
    RenderBufferManager* pManager;
    class RenderTargetData* pData;
    Size<unsigned long> BufferSize;
};

struct ViewRect
{
    int x1;
    int y1;
    int x2;
    int y2;

    void SetSize(unsigned long width, unsigned long height)
    {
        x2 = width;
        y2 = height;
        x1 = y1 = 0;
    }

    int Width() const { return x2 - x1; }
    int Height() const { return y2 - y1; }
};

class RenderTarget : public RenderBuffer
{
public:
    RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& size)
        : RenderBuffer(Scaleform_Render_RenderBuffer_vftable, type, manager, size)
    {
        SetMethods(Scaleform_Render_RenderTarget_vftable);
        Rect.SetSize(size.Width, size.Height);
    }

    const Size<unsigned long> GetSize() const
    {
        Size<unsigned long> size;
        size.Height = Rect.Height();
        size.Width = Rect.Width();
        return size;
    }

    using RenderBuffer::operator new;
    using RenderBuffer::operator delete;
    ViewRect Rect;
};

class DepthStencilBuffer : public RenderBuffer
{
public:
    DepthStencilBuffer(unsigned long width, unsigned long height)
        : RenderBuffer(RBuffer_DepthStencil, width, height)
    {
        SetMethods(Scaleform_Render_DepthStencilBuffer_vftable);
    }

    using RenderBuffer::operator new;
    using RenderBuffer::operator delete;
};

static_assert(sizeof(RenderTarget) == 0x40, "RenderTarget layout");
static_assert(sizeof(DepthStencilBuffer) == 0x30, "DepthStencilBuffer layout");

// src: reasoned name for the default RGBA texture format.
enum ImageFormat { Image_R8G8B8A8 = 1 };

struct RenderBufferManager
{
    virtual ~RenderBufferManager();
    virtual bool Initialize(TextureManager*, ImageFormat, const Size<unsigned long>&);
};

namespace D3D1x
{
class TextureManager;

class RenderTargetData
{
public:
    static void UpdateData(RenderBuffer*, ID3D11View*, DepthStencilBuffer*, ID3D11View*);
};

class HAL;
struct HALVTable
{
    typedef void (*Slot)(HAL*);
    Slot precedingMethods[20];
    RenderTarget* (*GetRenderTarget)(HAL*);
    Slot renderTargetMethods[2];
    bool (*SetRenderTarget)(HAL*, RenderTarget*, bool);
};

class HAL
{
public:
    virtual bool createDefaultRenderBuffer();

private:
    std::aligned_storage<0x98, 8>::type RenderHALState;
    Ptr<RenderBufferManager> pRenderBufferManager;
    std::aligned_storage<0x385e0, 8>::type ShaderHALState;
    ID3D11Device* pDevice;
    ID3D11DeviceContext* pDeviceContext;
    Ptr<ID3D11RenderTargetView> pRenderTargetView;
    Ptr<ID3D11DepthStencilView> pDepthStencilView;
    std::aligned_storage<544, 8>::type Cache;
    std::aligned_storage<240, 8>::type RSync;
    Ptr<D3D1x::TextureManager> pTextureManager;

    const HALVTable* GetMethods() const { return *reinterpret_cast<const HALVTable* const*>(this); }
};

// src: PC_PDB_2019 0x142153200
bool HAL::createDefaultRenderBuffer()
{
    Size<unsigned long> rtSize;
    if (GetMethods()->GetRenderTarget(this))
    {
        rtSize = GetMethods()->GetRenderTarget(this)->GetSize();
    }
    else
    {
        Ptr<ID3D11RenderTargetView> prtView;
        Ptr<ID3D11DepthStencilView> pdsView;
        Ptr<ID3D11Resource> prenderTarget;
        Ptr<ID3D11Resource> pdepthStencilTarget;

        pDeviceContext->OMGetRenderTargets(1, &prtView.GetRawRef(), &pdsView.GetRawRef());
        prtView->GetResource(&prenderTarget.GetRawRef());
        D3D11_TEXTURE2D_DESC rtDesc;
        static_cast<ID3D11Texture2D*>(prenderTarget.GetPtr())->GetDesc(&rtDesc);
        rtSize = Size<unsigned long>(rtDesc.Width, rtDesc.Height);
        Ptr<DepthStencilBuffer> depthStencil;
        Ptr<RenderTarget> renderTarget(new (this) RenderTarget(nullptr, RBuffer_Default, rtSize));

        if (pdsView.GetPtr())
        {
            prtView->GetResource(&pdepthStencilTarget.GetRawRef());
            D3D11_TEXTURE2D_DESC dsDesc;
            static_cast<ID3D11Texture2D*>(pdepthStencilTarget.GetPtr())->GetDesc(&dsDesc);
            const unsigned long width = dsDesc.Width;
            const unsigned long height = dsDesc.Height;
            depthStencil.Pick(new (this) DepthStencilBuffer(width, height));
        }

        RenderTargetData::UpdateData(renderTarget.GetPtr(), prtView.GetPtr(), depthStencil.GetPtr(),
                                     pdsView.GetPtr());
        if (!GetMethods()->SetRenderTarget(this, renderTarget.GetPtr(), true))
        {
            depthStencil.Release();
            renderTarget.Release();
            pdepthStencilTarget.Release();
            prenderTarget.Release();
            pdsView.Release();
            prtView.Release();
            return false;
        }
        depthStencil.Release();
        renderTarget.Release();
        pdepthStencilTarget.Release();
        prenderTarget.Release();
        pdsView.Release();
        prtView.Release();
    }
    return pRenderBufferManager->Initialize(reinterpret_cast<Render::TextureManager*>(pTextureManager.GetPtr()),
                                            Image_R8G8B8A8, rtSize);
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_createDefaultRenderBuffer

// @f4 0x1421534f0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:558
namespace ns_Scaleform_Render_D3D1x_HAL_createDepthStencilStates {
typedef int BOOL;
typedef long HRESULT;
typedef unsigned char UINT8;

enum D3D11_DEPTH_WRITE_MASK
{
    D3D11_DEPTH_WRITE_MASK_ZERO = 0,
    D3D11_DEPTH_WRITE_MASK_ALL = 1
};

enum D3D11_COMPARISON_FUNC
{
    D3D11_COMPARISON_NEVER = 1
};

enum D3D11_STENCIL_OP
{
    D3D11_STENCIL_OP_KEEP = 1
};

struct D3D11_DEPTH_STENCILOP_DESC
{
    D3D11_STENCIL_OP StencilFailOp;
    D3D11_STENCIL_OP StencilDepthFailOp;
    D3D11_STENCIL_OP StencilPassOp;
    D3D11_COMPARISON_FUNC StencilFunc;
};

struct D3D11_DEPTH_STENCIL_DESC
{
    BOOL DepthEnable;
    D3D11_DEPTH_WRITE_MASK DepthWriteMask;
    D3D11_COMPARISON_FUNC DepthFunc;
    BOOL StencilEnable;
    UINT8 StencilReadMask;
    UINT8 StencilWriteMask;
    D3D11_DEPTH_STENCILOP_DESC FrontFace;
    D3D11_DEPTH_STENCILOP_DESC BackFace;
};

struct ID3D11DepthStencilState;

struct ID3D11Device
{
    virtual HRESULT __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual HRESULT __stdcall CreateBuffer();
    virtual HRESULT __stdcall CreateTexture1D();
    virtual HRESULT __stdcall CreateTexture2D();
    virtual HRESULT __stdcall CreateTexture3D();
    virtual HRESULT __stdcall CreateShaderResourceView();
    virtual HRESULT __stdcall CreateUnorderedAccessView();
    virtual HRESULT __stdcall CreateRenderTargetView();
    virtual HRESULT __stdcall CreateDepthStencilView();
    virtual HRESULT __stdcall CreateInputLayout();
    virtual HRESULT __stdcall CreateVertexShader();
    virtual HRESULT __stdcall CreateGeometryShader();
    virtual HRESULT __stdcall CreateGeometryShaderWithStreamOutput();
    virtual HRESULT __stdcall CreatePixelShader();
    virtual HRESULT __stdcall CreateHullShader();
    virtual HRESULT __stdcall CreateDomainShader();
    virtual HRESULT __stdcall CreateComputeShader();
    virtual HRESULT __stdcall CreateClassLinkage();
    virtual HRESULT __stdcall CreateBlendState();
    virtual HRESULT __stdcall CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC* pDepthStencilDesc, ID3D11DepthStencilState** ppDepthStencilState);
};

namespace Scaleform
{
    namespace Render
    {
        enum DepthStencilFunction
        {
            DepthStencilFunction_Ignore
        };

        enum StencilOp
        {
            StencilOp_Ignore
        };

        struct HALDepthStencilDescriptor
        {
            BOOL DepthTestEnable;
            BOOL DepthWriteEnable;
            BOOL StencilEnable;
            BOOL unk0C;
            DepthStencilFunction DepthFunction;
            DepthStencilFunction StencilFunction;
            StencilOp StencilPassOp;
            StencilOp StencilFailOp;
            StencilOp StencilZFailOp;
        };
    }
}

// Scaleform::Render::HAL::DepthStencilDescriptors
extern const Scaleform::Render::HALDepthStencilDescriptor Scaleform_Render_HAL_DepthStencilModeTable[];
// DepthStencilFunctionToD3D1x
extern const D3D11_COMPARISON_FUNC ComparisonFunctions[];
// StencilOpToD3D1x
extern const D3D11_STENCIL_OP StencilOperations[];

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            class HAL
            {
            public:
                enum
                {
                    DepthStencil_Count = 8
                };

                bool createDepthStencilStates();

                char pad0[0x38688];
                ID3D11Device* pDevice;
                char pad38690[0x38b10 - 0x38690];
                ID3D11DepthStencilState* DepthStencilStates[DepthStencil_Count];
            };

            // src: PC_PDB_2019 0x1421534f0
            bool HAL::createDepthStencilStates()
            {
                memset(DepthStencilStates, 0, sizeof(DepthStencilStates));
                for (unsigned state = 0; state < DepthStencil_Count; ++state)
                {
                    D3D11_DEPTH_STENCIL_DESC desc;
                    memset(&desc, 0, sizeof desc);
                    const HALDepthStencilDescriptor& halDesc = Scaleform_Render_HAL_DepthStencilModeTable[state];
                    desc.StencilEnable = halDesc.StencilEnable ? 1 : 0;
                    desc.DepthEnable = (halDesc.DepthTestEnable || halDesc.DepthWriteEnable) ? 1 : 0;
                    desc.DepthWriteMask = halDesc.DepthWriteEnable ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
                    desc.DepthFunc = ComparisonFunctions[halDesc.DepthFunction];
                    desc.StencilReadMask = 0xFF;
                    desc.StencilWriteMask = 0xFF;
                    desc.FrontFace.StencilFunc = ComparisonFunctions[halDesc.StencilFunction];
                    desc.FrontFace.StencilPassOp = StencilOperations[halDesc.StencilPassOp];
                    desc.FrontFace.StencilFailOp = StencilOperations[halDesc.StencilFailOp];
                    desc.FrontFace.StencilDepthFailOp = StencilOperations[halDesc.StencilZFailOp];
                    desc.BackFace = desc.FrontFace;
                    if (pDevice->CreateDepthStencilState(&desc, &DepthStencilStates[state]) < 0)
                        return false;
                }
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_createDepthStencilStates

// @f4 0x142153670  Scaleform/render/d3d1x/D3D1x_HAL.cpp:622
namespace ns_Scaleform_Render_D3D1x_HAL_createRasterStates {
// src: PC_PDB_2019 0x142153670
namespace Scaleform {
namespace Render {
namespace D3D1x {

class HAL {
public:
    char pad0[0x38688];
    ID3D11Device* pDevice;
    char pad1[0x38b50 - 0x38690];
    ID3D11RasterizerState* RasterStates[3];

    bool createRasterStates();
};

bool HAL::createRasterStates() {
    memset(RasterStates, 0, sizeof(RasterStates));

    for (unsigned int i = 0; i < 3; ++i) {
        D3D11_RASTERIZER_DESC rsdesc;
        memset(&rsdesc, 0, sizeof(rsdesc));
        rsdesc.CullMode = D3D11_CULL_NONE;
        rsdesc.DepthClipEnable = TRUE;
        rsdesc.FillMode = D3D11_FILL_SOLID;

        switch (i) {
        case 1:
            rsdesc.FillMode = D3D11_FILL_WIREFRAME;
            break;
        }

        if (FAILED(pDevice->CreateRasterizerState(&rsdesc, &RasterStates[i])))
            return false;
    }
    return true;
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_HAL_createRasterStates

// @f4 0x1421554a0  Scaleform/render/render_shaderhal.h:1204
namespace ns_Scaleform_Render_ShaderHAL_profilerDrawCacheablePrimArea {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShaderHAL.h:1175 (ShaderHAL::profilerDrawCacheablePrimArea) via Src/Render/D3D1x/D3D1x_HAL.cpp, preprocessed text reduced by tools/sfreduce (framework adapted from the verified clearSolidRectangle donor 0x142152b70 in the same TU)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70), DataDesc::RefCount (Kernel/SF_String.h:82), InterlockTPtr (Kernel/SF_Atomic.h:166), PT (Kernel/SF_Atomic.h:699); parameters volatile T* / volatile C* as SF_Atomic.h:171, 713.
// src: PC_PDB_2019 0x1421554a0 (module D3D1x_HAL.obj); layout sizes from the PDB (FragShader 0x80 x 1287, VertexShader 0x78 x 507, HAL without FullSceneBlendTarget/CacheablePrepStart)
// Game changes versus 4.3.28: no SU_gradtex (25 uniforms); RenderEvent::Begin and ScopedRenderEvent take Scaleform::String by value (Kernel/SF_String.h:60-181).
//  String::DataDesc::Release is inline in the SDK (Kernel/SF_String.h:99-103) and calls AtomicOps<SInt32>::ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171 raw Win32 impl, :713 AtomicOps wrapper);
//  it frees through the global heap pointer Scaleform_Memory_pGlobalHeap (Memory::Free, SF_Memory.h:~140; MemoryHeap virtual order SF_MemoryHeap.h:301-414). SetUniform/SetUniform0/SetMatrix as in Render_Shader.h:104-182.
//  Only device left: explicit template instantiation at the end (owner-approved 2026-12-05). Scaleform_Memory_pGlobalHeap name is ours.
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
  StatGroup_Default              = 0,
  StatGroup_Core                 = 16,
  Stat_Mem                       = StatGroup_Default + 1,
  Stat_Default_Mem               = Stat_Mem + 1,
  StatHeap_Start                 =  StatGroup_Core,
  Stat_MaxId         = 64 << 6,
  Stat_EntryCount    = 512,
  HeapId_Default     = 1
};
enum StatGroup
{
  StatGroup_Renderer             = 1 << 6,
  StatGroup_RenderGen            = 2 << 6,
  StatGroup_GFxFontCache         = 3 << 6,
  StatGroup_GFxMovieData         = 4 << 6,
  StatGroup_GFxMovieView         = 5 << 6,
  StatGroup_GFxRenderCache       = 6 << 6,
  StatGroup_GFxPlayer            = 7 << 6,
  StatGroup_GFxIME               = 8 << 6,
  StatGroup_GFxAmp               = 9 << 6,
  Stat_Image_Mem = Stat_Default_Mem + 1,
  Stat_String_Mem,
  Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
  union {
    T*    pPrev;
  };
  union {
  };
};
template<class T, class B = T> class List
{
public:
private:
  ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
  struct AllocInfo;
  struct LimitHandler;
  struct SysAllocPaged;
  virtual ~MemoryHeap() ;
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name, UPInt minGranularity, UPInt limit) = 0;
  virtual void    SetLimitHandler(LimitHandler* handler) = 0;
  virtual void    SetLimit(UPInt newLimit) = 0;
  virtual void    AddRef() = 0;
  virtual void    Release() = 0;
  virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
  virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
  virtual void    Free(void* ptr) = 0;
protected:
public:
protected:
};
}
namespace Scaleform {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
class Memory
{
public:
  static void __stdcall Free(void *p)           { Scaleform_Memory_pGlobalHeap->Free(p); }
};
template<int Stat>
class NewOverrideBase
{
public:
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
  volatile int    RefCount;
public:
  virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
public:
};
class RefCountImpl : public RefCountImplCore
{
public:
};
class RefCountVImpl : public RefCountImplCore
{
public:
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
public:
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
};
template<class C>
class Ptr
{
protected:
  C   *pObject;
public:
  __forceinline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
};
template<class T>
class ConstructorPOD
{
public:
};
template<class T>
class ConstructorMov
{
public:
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
private:
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
  typedef T                                           ValueType;
  ValueType*  Data;
  UPInt       Size;
  SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
protected:
  ArrayData   Data;
};
struct ArrayDefaultPolicy
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
  const T& operator[](UPInt index) const { return this->Data.Data[index]; }
};
}
namespace Scaleform {
typedef void* ThreadId;
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
public:
private:
  struct PageType
  {
  };
  struct NodeType
  {
  };
protected:
public:
private:
  PageType*   FirstPage;
  PageType*   LastPage;
  unsigned    NumElementsInPage;
  NodeType*   FirstEmptySlot;
  void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
  public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
public:
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
};
template <class T>
class RectData
{
public:
  T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
  inline T Width() const     { return x2-x1; }
  inline T Height() const    { return y2-y1; }
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
  struct Rgb32
  {
    UByte   Blue;
    UByte   Green;
    UByte   Red;
  };
  union
  {
    Rgb32   Channels;
    UInt32  Raw;
  };
  inline Color(const Color &c)                                              { SetColor(c); }
  inline Color(UInt32 raw32)                                                ;
  inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
  inline void            GetRGBFloat  (float *pr, float *pg, float *pb) const;
  inline void            GetRGBAFloat (float *pr, float *pg, float *pb, float *pa) const;
  inline void            GetRGBAFloat (float *prgba) const;
  inline void            GetAlphaFloat(float *pa) const;
  inline UByte           GetAlpha() const        ;
  inline UByte           GetRed  () const        { return Channels.Red;  }
  inline UByte           GetGreen() const        { return Channels.Green; }
  inline UByte           GetBlue () const        { return Channels.Blue; }
};
inline Color::Color(UInt32 raw32) { Raw = raw32; }
inline void        Color::GetRGBAFloat(float *pr, float *pg, float *pb, float *pa) const
{
  GetRGBFloat(pr, pg, pb);
  GetAlphaFloat(pa);
}
inline void        Color::GetRGBAFloat(float *prgba) const
{
  GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]);
}
inline void        Color::GetRGBFloat(float *pr, float *pg, float *pb) const
{
  *pr = GetRed()==0   ? 0 : GetRed()   / float(255);
  *pg = GetGreen()==0 ? 0 : GetGreen() / float(255);
  *pb = GetBlue()==0  ? 0 : GetBlue()  / float(255);
}
inline void        Color::GetAlphaFloat(float *pa) const
{
  *pa = GetAlpha()==0 ? 0 : GetAlpha() / float(255);
}
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
  inline Matrix2x4(const Matrix2x4 &m0, const Matrix2x4 &m1) { SetToAppend(m0, m1); }
  inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
  inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
  void     SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1);
private:
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5)
{
  SetMatrix(v0,v1,v2,v3,v4,v5);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
{
  M[0][0] = v0_Sx;
  M[0][1] = v1_ShX;
  M[0][2] = 0;
  M[0][3] = v2_Tx;
  M[1][0] = v3_Shy;
  M[1][1] = v4_Sy;
  M[1][2] = 0;
  M[1][3] = v5_Ty;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
  static const unsigned Rows = 2;
  __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
struct VertexElement
{
};
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
template<class C, int ItemsPerPage>
class PagedItemBuffer
{
public:
  struct Page
  {
  };
private:
  Page*   pPages;
  Page*   pLast;
public:
};
template<class C>
class StrideArray
{
public:
};
template<class KeyElement, class T,
int KeyPageCount = 8, int ValuePageCount = 8>
class MultiKeyCollection
{
  struct ValueItem
  {
  };
  typedef PagedItemBuffer<KeyElement, KeyPageCount>  KeyBufferType;
  typedef PagedItemBuffer<ValueItem, ValuePageCount> ValueBufferType;
  KeyBufferType   KeyBuffer;
  ValueBufferType ValueBuffer;
public:
};
}}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
};
template<class C, class HashF = FixedSizeHash<C>,
    class AltHashF = HashF,
    class Allocator = AllocatorGH<C>,
    class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
private:
};
template<class C, class HashF = FixedSizeHash<C>,
    class AltHashF = HashF,
    class Allocator = AllocatorGH<C>,
    class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
};
template<class C, class U, class HashF>
struct HashNode
{
  struct NodeHashF
  {
  };
  struct NodeAltHashF
  {
  };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
};
template<class C, class U,
    class HashF = FixedSizeHash<C>,
    class Allocator = AllocatorGH<C>,
    class HashNode = Scaleform::HashNode<C,U,HashF>,
    class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
    class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
      typename HashNode::NodeAltHashF, Allocator,
      Entry> >
class Hash
{
public:
public:
};
template<class C, class U,
    class HashF = FixedSizeHash<C>,
    int SID = Stat_Default_Mem,
    class HashNode = Scaleform::HashNode<C,U,HashF>,
    class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
public:
};
}
namespace Scaleform {
enum GStatRenderer
{
  StatRender_Default = StatGroup_Renderer,
  StatRender_Mem,
    StatRender_MeshStaging_Mem,
    StatRender_RenderPipeline_Mem,
    StatRender_MeshCacheMgmt_Mem,
    StatRender_Context_Mem,
    StatRender_NodeData_Mem,
    StatRender_TreeCache_Mem,
    StatRender_TextureManager_Mem,
    StatRender_MatrixPool_Mem,
    StatRender_Text_Mem,
    StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
  template <typename T>
  class Matrix3x4Data
  {
  public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
  };
  template <typename T>
  class Matrix3x4 : public Matrix3x4Data<T>
  {
  public:
  private:
  };
  typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
  static const unsigned Rows = 4;
  T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
private:
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
  class HMatrix;
}
  using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
class ThreadCommandQueue
{
public:
};
}}
namespace Scaleform { namespace Render {
typedef Size<UInt32> ImageSize;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
protected:
public:
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
};
class Image : public ImageBase
{
protected:
public:
};
}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
  int      BufferWidth, BufferHeight;
  int      Left, Top;
  int      Width, Height;
  int      ScissorLeft,  ScissorTop;
  int      ScissorWidth, ScissorHeight;
  unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class StateData
{
public:
protected:
};
class State : public StateData
{
public:
};
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
  Blend_None          = 0,
  Blend_Normal        = 1,
  Blend_Layer         = 2,
  Blend_Multiply      = 3,
  Blend_Screen        = 4,
  Blend_Lighten       = 5,
  Blend_Darken        = 6,
  Blend_Difference    = 7,
  Blend_Add           = 8,
  Blend_Subtract      = 9,
  Blend_Invert        = 10,
  Blend_Alpha         = 11,
  Blend_Erase         = 12,
  Blend_Overlay       = 13,
  Blend_HardLight     = 14,
  Blend_Overwrite,
  Blend_OverwriteAll,
  Blend_FullAdditive,
  Blend_FilterBlend,
  Blend_Ignore,
  Blend_Count,
  Blend_Invalid,
};
class UserDataState : public State
{
public:
  struct Data : RefCountBase<Data, Stat_Default_Mem>
  {
  };
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
public:
protected:
};
class RenderTarget : public RenderBuffer
{
public:
protected:
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
public:
};
}}
namespace Scaleform { namespace Render {
class FenceImpl
{
  friend class RenderSync;
public:
protected:
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
  friend struct DICommand;
public:
protected:
private:
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
public:
};
enum PrimitiveFillType
{
  PrimFill_None,
  PrimFill_Mask,
  PrimFill_SolidColor,
  PrimFill_VColor,
  PrimFill_VColor_EAlpha,
  PrimFill_Texture,
  PrimFill_Texture_EAlpha,
  PrimFill_Texture_VColor,
  PrimFill_Texture_VColor_EAlpha,
  PrimFill_2Texture,
  PrimFill_2Texture_EAlpha,
  PrimFill_UVTexture,
  PrimFill_UVTextureAlpha_VColor,
  PrimFill_UVTextureDFAlpha_VColor,
  PrimFill_Type_Count
};
enum PrimitiveFillFlags
{
  FF_Multiply     = 0x01,
  FF_Invert       = 0x02,
  FF_AlphaWrite   = 0x04,
  FF_Cxform       = 0x08,
  FF_3DProjection = 0x10,
  FF_Blending     = 0x20,
  FF_BlendMask    = FF_Multiply | FF_Invert,
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
protected:
public:
  static bool         HasTexture(PrimitiveFillType type);
};
class CacheBase
{
public:
};
enum CacheType
{
  Cache_Mesh  = 0,
  Cache_Glyph = 1,
  Cache_Count
};
class RQCacheInterface
{
public:
private:
  CacheBase*  pCaches[Cache_Count];
  unsigned    LockFlags;
};
class RenderQueueItem
{
public:
  class Interface
  {
  public:
  };
protected:
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
         public RenderQueueItem::Interface
{
public:
protected:
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
public:
  enum BatchType
  {
    DP_Single,
    DP_Batch,
    DP_Instanced,
    DP_Virtual,
    DP_Failed,
    DP_None,
    DP_DrawableCount = DP_Instanced+1,
  };
protected:
public:
};
class ComplexMesh : public MeshBase
{
public:
  struct FillRecord
  {
  };
private:
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
           public RenderQueueItem::Interface
{
public:
private:
};
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[];
class DataHeader;
struct EntryHandle
{
  union
  {
    DataHeader*  pHeader;
    EntryHandle* pNext;
  };
  Matrix2F* GetMatrixPtr();
};
class DataHeader
{
public:
  EntryHandle* pHandle;
  UInt32       RefCount;
  short        DataPageOffset;
  UByte        UnitSize;
  UByte        Format;
  Matrix2F*    GetMatrixPtr()
  {
    return (Matrix2F*)(((UByte*)this + 16) + Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_4[(Format & 15) * 5] * 16);
  }
};
inline Matrix2F* EntryHandle::GetMatrixPtr() { return pHeader->GetMatrixPtr(); }
class HMatrix
{
  EntryHandle* pHandle;
public:
  const Matrix2F& GetMatrix2D() const { return *pHandle->GetMatrixPtr(); }
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
             public RenderQueueItem::Interface
{
public:
  const HMatrix& GetAreaMatrix(unsigned index = 0) const { return PrimitiveArea[index]; }
protected:
  unsigned char pad_010[0x20];
  ArrayLH<HMatrix> PrimitiveArea;
};
class FilterPrimitive : public CacheablePrimitive
{
public:
protected:
private:
};
class BlendPrimitive : public CacheablePrimitive
{
public:
private:
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
class MeshCacheConfig
{
public:
};
}}
namespace Scaleform { namespace Render {
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
  enum QueueMode
  {
    QM_WaitForFences,
    QM_ExtendLocks
  };
protected:
};
}}
namespace Scaleform { namespace Render {
class RenderQueue
{
  unsigned          QueueSize;
  RenderQueueItem*  pQueue;
  unsigned          QueueHead, QueueTail;
  bool              HeadReserved;
public:
  class Iterator
  {
    RenderQueue *pQueue;
    unsigned    QueuePos;
  public:
  };
};
struct RQPrepareBuffer
{
  enum { BufferSize = sizeof(void*) * 24 };
private:
};
struct RQEmitBuffer
{
  enum { BufferSize = sizeof(void*) * 8 };
private:
};
class RenderQueueProcessor
{
public:
  enum QueueProcessFilter
  {
    QPF_All,
    QPF_CacheableOnly,
  };
private:
  HAL*                    pHAL;
  RQCacheInterface        Caches;
  RenderQueue&            Queue;
  MeshCache::QueueMode    QueueMode;
	QueueProcessFilter      QueuePrepareFilter;
	QueueProcessFilter      QueueEmitFilter;
  RenderQueue::Iterator   CurrentItem;
  union {
    UByte           PrepareItemBufferBytes[RQPrepareBuffer::BufferSize];
  };
  union {
    UByte         EmitItemBufferBytes[RQEmitBuffer::BufferSize];
  };
};
}}
namespace Scaleform { namespace Render {
enum EventType
{
  Event_InitHAL,
  Event_Frame,
  Event_Scene,
  Event_BeginScene,
  Event_Display,
  Event_Clear,
  Event_Mask,
  Event_PopMask,
  Event_MaskClear,
  Event_DrawPrimitive,
  Event_DrawComplex,
  Event_RenderTarget,
  Event_Filter,
  Event_ApplyBlend,
  Event_ApplyDepthStencil,
  Event_DrawableImage,
  Event_DICxform,
  Event_DICompare,
  Event_DICopyPixels,
  Event_DIMerge,
  Event_DIPaletteMap,
  Event_DIThreshold,
  Event_DICopyback,
  Event_Count
};
}}
namespace Scaleform {
typedef int SInt32;
struct AtomicOpsRaw_4ByteImpl
{
  typedef LONG T;
  typedef volatile T* InterlockTPtr;
  inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<int size>
struct AtomicOpsRaw { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_4ByteImpl { };
template<class C>
class AtomicOps
{
  typedef AtomicOpsRaw<sizeof(C)>       Ops;
  typedef typename Ops::T               T;
  typedef volatile typename Ops::T*     PT;
  union C2T_union { C c; T t; };
public:
  inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
class String
{
protected:
  struct DataDesc
  {
    UPInt   Size;
    volatile SInt32 RefCount;
    void    Release()
    {
      if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
        Memory::Free(this);
    }
  };
  union {
    DataDesc* pData;
  };
  typedef union {
    DataDesc* pData;
    UPInt     HeapTypeBits;
  } DataDescUnion;
  inline DataDesc*   GetData() const
  {
    DataDescUnion u;
    u.pData    = pData;
    u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)3);
    return u.pData;
  }
public:
  String(const char* data);
  String(const String& src);
  ~String()
  {
    GetData()->Release();
  }
};
}
namespace Scaleform { namespace Render {
class RenderEvent
{
public:
  virtual ~RenderEvent()                 ;
  virtual bool GetListenerStatus() const ;
  virtual void Begin( String eventName );
  virtual void End()            ;
};
class ScopedRenderEvent
{
public:
  ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
  {
    if ( trigger )
      EventObj.Begin(eventName);
  }
  ~ScopedRenderEvent()
  {
    EventObj.End();
  }
private:
  RenderEvent& EventObj;
};
}}
namespace Scaleform { namespace Render {
enum DrawModeType
{
  DrawMode_Fill,
  DrawMode_Mask,
  DrawMode_CachedPrim,
  DrawMode_Clear,
  DrawMode_Count
};
enum ProfilerUniform
{
  ProfileUniform_TextureSize,
  ProfileUniform_TextureMips
};
enum ProfilerModes
{
  Profile_None,
  Profile_Overdraw,
  Profile_Batch,
  Profile_Blending,
  Profile_TextureDensity,
  Profile_Count,
  Profile_All = 0xFFFFFFFF,
};
class ProfileModifier : public NewOverrideBase<StatRender_Mem>
{
public:
  virtual BlendMode           GetBlendMode(DrawModeType, BlendMode mode) const                     ;
protected:
  unsigned FillFlags;
};
class ProfileViews : public NewOverrideBase<StatRender_Mem>
{
public:
  virtual ~ProfileViews()
  ;
  ProfilerModes        GetProfileMode() const                        { return Profile_None; }
  virtual DrawModeType GetDrawMode() const                           ;
  virtual void         SetDrawMode(DrawModeType mode)                ;
  virtual bool         IsFilterCachingEnabled() const                ;
  virtual bool         IsBlendCachingEnabled() const                 ;
  virtual const ProfileModifier&  GetCurrentProfileModifier() const                       ;
  virtual ProfileModifier&        GetCurrentProfileModifier()                             ;
  virtual Color                   GetClearColor(Color c) const                   ;
  virtual void                    vf_008()                                       ;
  virtual void                    vf_009()                                       ;
  virtual Color                   GetColor(Color color) const                    ;
protected:
  ProfileModifier         PMDefault;
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
  Display_Prepass =   0x0001,
  Display_Final   =   0x0002,
  Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
enum StereoDisplay
{
  StereoCenter,
  StereoLeft,
  StereoRight
};
struct StereoParams
{
};
class StereoImplBase : public RefCountBase<StereoImplBase, Stat_Default_Mem>
{
protected:
public:
};
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
  Matrix2F            View2D;
  Matrix3F            View3D;
  Matrix4F            Proj3D;
  mutable Matrix4F    Proj3DLeft;
  mutable Matrix4F    Proj3DRight;
  Matrix2F            User;
  Matrix2F            User3D;
  Matrix2F            Orient2D;
  Matrix4F            Orient3D;
  Rect<int>           ViewRectOriginal;
  mutable Rect<int>   ViewRect;
  mutable Matrix2F    UserView;
protected:
};
class HALNotify : public ListNode<HALNotify>
{
public:
};
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
public:
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
  struct Stats
  {
    unsigned Primitives;
    unsigned Meshes;
    unsigned Triangles;
    unsigned Masks;
    unsigned RTChanges;
    unsigned Filters;
  };
protected:
  virtual bool initHAL(const HALInitParams& params);
  virtual void initMatrices();
  virtual bool shutdownHAL();
public:
  virtual bool        IsInitialized() const ;
  virtual bool        BeginFrame();
  virtual void        EndFrame();
  virtual void        FinishFrame();
  virtual void        Flush();
  virtual bool        BeginScene();
  virtual bool        EndScene();
  virtual void        beginDisplay(BeginDisplayData* data);
  virtual void        endDisplay();
  virtual void        SetUserMatrix(const Matrix& m) ;
  virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
  virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
  virtual Matrix2F    GetOrientationMatrix() const ;
  virtual void        updateViewport() = 0;
  virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
  virtual RenderBufferManager* GetRenderBufferManager() const ;
  virtual RenderTarget* GetDefaultRenderTarget();
  virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
  virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
  virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
  virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
  virtual void    PopRenderTarget(unsigned flags = 0) = 0;
  virtual bool    createDefaultRenderBuffer() = 0;
  virtual void    destroyRenderBuffers();
  virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
  virtual bool        IsPrepassRequired() const ;
  virtual void        SetDisplayPass(DisplayPass pass) ;
  virtual DisplayPass GetDisplayPass() const ;
  virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
  virtual void        Draw(const RenderQueueItem& item);
  virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                       PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
  virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                         const StrideArray<HMatrix> &matrices) = 0;
  virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
  virtual void        EndMaskSubmit();
  virtual void        PopMask();
  struct HALBlendState
  {
    BlendMode Mode;
    bool      SourceAc;
  };
  virtual void          PushBlendMode(BlendPrimitive* prim);
  virtual void          PopBlendMode();
  void                  applyBlendMode(BlendMode mode, bool sourceAc = false, bool forceAc = false);
  void                  applyBlendMode(const HALBlendState& state);
  virtual void          applyBlendModeEnable(bool enabled);
protected:
  virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
  virtual void          applyBlendModeEnableImpl(bool enabled) ;
  virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
  enum DepthStencilMode
  {
    DepthStencil_Invalid,
    DepthStencil_Disabled,
    DepthStencil_StencilClear,
    DepthStencil_StencilClearHigher,
    DepthStencil_StencilIncrementEqual,
    DepthStencil_StencilTestLessEqual,
    DepthStencil_DepthWrite,
    DepthStencil_DepthTestEqual,
    DepthStencil_Count
  };
  enum RasterModeType
  {
    RasterMode_Solid,
    RasterMode_Wireframe,
    RasterMode_Point,
    RasterMode_Count,
    RasterMode_Default = RasterMode_Solid
  };
  virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
  virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
  struct FilterStackEntry;
  virtual void        PushFilters(FilterPrimitive*);
  virtual void        PopFilters();
  virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
  virtual void        drawCachedFilter(FilterPrimitive*)           ;
  virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
  virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx)
            ;
  virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen)
            ;
  virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul )
            ;
  virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul )
            ;
  virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                      bool mergeAlpha, bool destAlpha )
            ;
  virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                      unsigned channelMask, const UInt32* values)
            ;
  virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF )
            ;
  virtual void        GetStats(Stats* pstats, bool clear = true);
  virtual RenderEvent& GetEvent(EventType);
  virtual TextureManager*           GetTextureManager() const = 0;
  virtual class MeshCache&          GetMeshCache() = 0;
  virtual RQCacheInterface&         GetRQCacheInterface() ;
  virtual RenderQueueProcessor&     GetRQProcessor()      ;
  virtual RenderSync*               GetRenderSync() ;
  virtual void     MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat,
                  const VertexFormat** single,
                  const VertexFormat** batch, const VertexFormat** instanced, unsigned meshType) = 0;
  virtual unsigned GetMaximumBatchCount(Primitive* prim) = 0;
  virtual void SetStereoImpl(StereoImplBase* simpl)
  ;
  virtual void SetStereoParams(StereoParams sParams)
  ;
  virtual void SetStereoDisplay(StereoDisplay sDisplay, bool setstate = 0)
  ;
  virtual float GetViewportScaling() const ;
  virtual void PushUserData(const UserDataState::Data* data);
  virtual void PopUserData();
protected:
public:
  virtual bool shouldRenderFilters(const FilterPrimitive*) const ;
protected:
  virtual void vf_075();
  virtual void vf_076();
  virtual void vf_077();
  virtual void vf_078();
  virtual void vf_079();
  virtual void vf_080();
  virtual void vf_081();
  virtual void vf_082();
  virtual void vf_083();
  virtual void drawScreenQuad() = 0;
  virtual void profilerApplyUniform(ProfilerUniform uniform, unsigned components, float* values);
  virtual void profilerDrawCacheablePrimArea(const CacheablePrimitive* prim);
  unsigned                 HALState;
  List<HALNotify>          NotifyList;
  Ptr<MatrixState>         Matrices;
  ProfileViews             Profiler;
  Stats                    AccumulatedStats;
  UInt32                   VMCFlags;
  ThreadId                 RenderThreadID;
  MemoryHeap*              pHeap;
  ThreadCommandQueue*      pRTCommandQueue;
  RenderQueue              Queue;
  Ptr<RenderBufferManager> pRenderBufferManager;
  RenderQueueProcessor     QueueProcessor;
  typedef ArrayConstPolicy<0, 8, true> NeverShrinkPolicy;
  typedef ArrayLH<Matrix3F, Stat_Default_Mem, NeverShrinkPolicy> ViewMatrix3DStackType;
  ViewMatrix3DStackType ViewMatrix3DStack;
  typedef ArrayLH<Matrix4F, Stat_Default_Mem, NeverShrinkPolicy> ProjectionMatrix3DStackType;
  ProjectionMatrix3DStackType ProjectionMatrix3DStack;
  HALBlendState CurrentBlendState;
  DepthStencilMode            CurrentDepthStencilState;
  unsigned                    CurrentStencilRef;
  bool                        StencilChecked;
  void applyRasterMode(RasterModeType mode);
  RasterModeType NextSceneRasterMode;
  RasterModeType CurrentSceneRasterMode;
public:
  struct BlendStackEntry
  {
  };
  typedef ArrayLH<BlendStackEntry, Stat_Default_Mem, NeverShrinkPolicy> BlendStackType;
  BlendStackType  BlendModeStack;
  struct MaskStackEntry
  {
  };
  typedef ArrayLH<MaskStackEntry, Stat_Default_Mem, NeverShrinkPolicy> MaskStackType;
  MaskStackType   MaskStack;
  unsigned        MaskStackTop;
  struct RenderTargetEntry
  {
  };
  typedef ArrayLH<RenderTargetEntry, Stat_Default_Mem, NeverShrinkPolicy> RenderTargetStackType;
  RenderTargetStackType RenderTargetStack;
  typedef ArrayLH<FilterStackEntry, Stat_Default_Mem, NeverShrinkPolicy> FilterStackType;
  FilterStackType FilterStack;
  int CacheableIndex;
  typedef ListAllocLH_POD<BeginDisplayData> BeginDisplayDataType;
  BeginDisplayDataType BeginDisplayDataList;
  typedef ArrayLH<const UserDataState::Data*, Stat_Default_Mem, NeverShrinkPolicy> UserDataStackType;
  UserDataStackType UserDataStack;
  Viewport                 VP;
  Rect<int>                ViewRect;
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct Uniform
{
  enum UniformType
  {
    SU_alphatex,
    SU_boundColor,
    SU_compx,
    SU_compy,
    SU_cxadd,
    SU_cxmul,
    SU_cxmul1,
    SU_dsttex,
    SU_fsize,
    SU_mapScale,
    SU_maptex,
    SU_mipLevels,
    SU_mvp,
    SU_offset,
    SU_scale,
    SU_scolor,
    SU_scolor2,
    SU_srctex,
    SU_srctexscale,
    SU_tex,
    SU_texgen,
    SU_texscale,
    SU_textureDims,
    SU_vfmuniforms,
    SU_vfuniforms,
    SU_Count,
    SU_VertexSize = 1036,
    SU_FragSize = 52,
    SU_GeometrySize = 0,
    SU_HullSize = 0,
    SU_DomainSize = 0,
    SU_ComputeSize = 0,
    SU_TotalSize = SU_VertexSize + SU_FragSize + SU_GeometrySize + SU_HullSize + SU_DomainSize + SU_ComputeSize,
  };
};
struct UniformVar
{
  short         Location;
  short         ShadowOffset;
  unsigned char ElementSize;
  short         Size;
  unsigned char BatchSize;
};
struct BatchVar
{
  signed char   Array;
  signed char   Offset;
  unsigned char Size;
};
struct ShaderDesc
{
  enum ShaderVersion
  {
    ShaderVersion_D3D1xFL91,
    ShaderVersion_D3D1xFL93,
    ShaderVersion_D3D1xFL10X,
    ShaderVersion_D3D1xFL11X,
    ShaderVersion_Count,
    ShaderVersion_Default = ShaderVersion_D3D1xFL91
  };
  enum ShaderType
  {
    ST_None = 0,
    ST_base_Batch = 2,
    ST_base_Instanced = 4,
    ST_base_Position3d = 8,
    ST_base_Cxform = 16,
    ST_base_CxformAc = 256,
    ST_base_Mul = 1,
    ST_base_Inv = 64,
    ST_base_TexDensity = 128,
    ST_TexTG = 1,
    ST_TexTGEAlpha = 33,
    ST_TexTGTexTG = 513,
    ST_TexTGTexTGEAlpha = 545,
    ST_TexTGVertex = 1025,
    ST_TexTGVertexEAlpha = 1057,
    ST_Vertex = 65537,
    ST_VertexEAlpha = 65569,
    ST_Solid = 131072,
    ST_Text = 133120,
    ST_TexUV = 135168
  };
};
struct VertexShaderDesc
{
  enum ShaderIndex
  {
    VSI_Count = 507
  };
  ShaderDesc::ShaderType      Type;
  ShaderDesc::ShaderVersion   Version;
  unsigned                    Flags;
  const BYTE *     pBinary;
  int              BinarySize;
  const UniformVar*          Uniforms;
  const BatchVar*            BatchUniforms;
};
struct FragShaderDesc
{
  enum ShaderIndex
  {
    FSI_Count = 1287
  };
  ShaderDesc::ShaderType      Type;
  ShaderDesc::ShaderVersion   Version;
  unsigned                    Flags;
  const BYTE *     pBinary;
  int              BinarySize;
  const UniformVar*          Uniforms;
  const BatchVar*            BatchUniforms;
};
}}}
namespace Scaleform { namespace Render {
template<typename Uniforms, typename Shader>
class ShaderInterfaceBase
{
protected:
  float    UniformData[Uniforms::SU_TotalSize];
  bool     UniformSet[Uniforms::SU_Count];
  Texture* Textures[4];
  bool     PrimitiveOpen;
public:
  void BeginPrimitive()
  {
    ((void)0);
    if (PrimitiveOpen)
      return;
    PrimitiveOpen = true;
  	memset(UniformSet, 0, sizeof(UniformSet));
    memset(Textures, 0, sizeof(Textures));
  }
  void SetUniform0(const Shader& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
  {
	    ((void)0); (batch);
    if (sd->pVDesc->Uniforms[var].Size)
    {
      ((void)0);
  	    memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
         sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
    }
    if (sd->pFDesc->Uniforms[var].Size)
    {
      ((void)0);
      memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
         sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
    }
	    UniformSet[var] = 1;
  }
  void SetUniform(const Shader& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
  {
    if (sd->pVDesc->BatchUniforms[var].Offset >= 0)
	    {
	        unsigned bvar = sd->pVDesc->BatchUniforms[var].Array;
	        SetUniform0(sd, sd->pVDesc->BatchUniforms[var].Array, v, n,
			    batch * sd->pVDesc->Uniforms[bvar].BatchSize + sd->pVDesc->BatchUniforms[var].Offset + index);
	    }
    else if (sd->pFDesc->BatchUniforms[var].Offset >= 0)
    {
      unsigned bvar = sd->pFDesc->BatchUniforms[var].Array;
      SetUniform0(sd, sd->pFDesc->BatchUniforms[var].Array, v, n,
        batch * sd->pFDesc->Uniforms[bvar].BatchSize + sd->pFDesc->BatchUniforms[var].Offset + index);
    }
	    else
	        SetUniform0(sd, var, v, n, index, batch);
  }
  void SetMatrix(const Shader& sd, unsigned var, const Matrix2F &m, unsigned index = 0, unsigned batch = 0)
  {
    const float *rows = &m.M[0][0];
	    SetUniform(sd, var, rows, 8, index*2, batch);
  }
};
struct SourceFormatHash
{
};
struct ResultFormat
{
};
template<typename ShaderDesc, typename VShaderDesc,
    class Uniforms, class ShaderInterface, class NativeTexture>
class StaticShaderManager
{
public:
  typedef typename ShaderDesc::ShaderType         ShaderType;
  typedef typename ShaderInterface::Shader        Shader;
protected:
  MultiKeyCollection<VertexElement, VertexFormat, 32>    VFormats;
  ProfileViews*                                          Profiler;
public:
  virtual ~StaticShaderManager() ;
  ShaderType StaticShaderForFill (PrimitiveFillType fill, unsigned& fillflags, unsigned batchType)
  {
    unsigned shader = ShaderDesc::ST_None;
    switch (fill)
    {
    default:
    case PrimFill_None:
    case PrimFill_Mask:
    case PrimFill_SolidColor:
      shader = ShaderDesc::ST_Solid;
      fillflags &= ~FF_Cxform;
      break;
    case PrimFill_VColor:
      shader = ShaderDesc::ST_Vertex;
      break;
    case PrimFill_VColor_EAlpha:
      shader = ShaderDesc::ST_VertexEAlpha;
      break;
    case PrimFill_Texture:
      shader = ShaderDesc::ST_TexTG;
      break;
    case PrimFill_Texture_EAlpha:
      shader = ShaderDesc::ST_TexTGEAlpha;
      break;
    case PrimFill_Texture_VColor:
      shader = ShaderDesc::ST_TexTGVertex;
      break;
    case PrimFill_Texture_VColor_EAlpha:
      shader = ShaderDesc::ST_TexTGVertexEAlpha;
      break;
    case PrimFill_2Texture:
      shader = ShaderDesc::ST_TexTGTexTG;
      break;
    case PrimFill_2Texture_EAlpha:
      shader = ShaderDesc::ST_TexTGTexTGEAlpha;
      break;
    case PrimFill_UVTexture:
      shader = ShaderDesc::ST_TexUV;
      break;
    case PrimFill_UVTextureAlpha_VColor:
      shader = ShaderDesc::ST_Text;
      fillflags |= FF_Cxform;
      break;
    }
    if (Profiler->GetProfileMode() == Profile_TextureDensity)
    {
      if (PrimitiveFill::HasTexture(fill))
      {
        fillflags &= ~(FF_Cxform|FF_BlendMask);
        shader += ShaderDesc::ST_base_TexDensity;
      }
    }
    if (shader != ShaderDesc::ST_Text)
    {
      if ((fillflags & (FF_AlphaWrite|FF_Cxform)) == (FF_AlphaWrite|FF_Cxform))
        shader += ShaderDesc::ST_base_CxformAc;
      else if ((fillflags & FF_Cxform))
        shader += ShaderDesc::ST_base_Cxform;
    }
    switch(batchType)
    {
    case PrimitiveBatch::DP_Batch:
      shader += ShaderDesc::ST_base_Batch;
      break;
    case PrimitiveBatch::DP_Instanced:
      shader += ShaderDesc::ST_base_Instanced;
      break;
    default: break;
    }
    if (fillflags & FF_Multiply)
      shader += ShaderDesc::ST_base_Mul;
    if (fillflags & FF_Invert)
      shader += ShaderDesc::ST_base_Inv;
    if (fillflags & FF_3DProjection)
      shader += ShaderDesc::ST_base_Position3d;
    return (ShaderType)shader;
  }
  HashLH<SourceFormatHash, ResultFormat>  VertexFormatComputedHash;
  const Shader& SetFill(PrimitiveFillType fillType, unsigned& fillFlags, unsigned batchType, const VertexFormat* pvf, ShaderInterface* psi)
  {
    ShaderType shader = StaticShaderForFill(fillType, fillFlags, batchType);
    psi->SetStaticShader(shader, pvf);
    psi->BeginPrimitive();
    return psi->GetCurrentShaders();
  }
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct VertexShader
{
  const VertexShaderDesc*             pDesc;
  Ptr<ID3D11VertexShader>           pProg;
  int                                 UniformOffset[Uniform::SU_Count];
};
struct FragShader
{
  const FragShaderDesc*       pDesc;
  Ptr<ID3D11PixelShader>    pProg;
  UPInt                       Offset;
  int                         UniformOffset[Uniform::SU_Count];
};
struct ShaderPair
{
  const VertexShader*     pVS;
  const VertexShaderDesc* pVDesc;
  const FragShader*       pFS;
  const FragShaderDesc*   pFDesc;
  const VertexFormat*     pVFormat;
  const ShaderPair* operator->() const { return this; }
};
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair>
{
  HAL*                            pHal;
  ShaderPair                      CurShaders;
  ID3D11VertexShader*           pLastVS;
  ID3D11PixelShader*            pLastFS;
  ID3D11InputLayout*            pLastDecl;
public:
  typedef const ShaderPair Shader;
  const Shader&       GetCurrentShaders() const { return CurShaders; }
  bool                SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
  void                Finish(unsigned meshCount);
};
class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
{
public:
  typedef Uniform UniformType;
private:
  FragShader                      StaticFShaders[FragShaderDesc::FSI_Count];
  VertexShader                    StaticVShaders[VertexShaderDesc::VSI_Count];
  Ptr<ID3D11Device>             pDevice;
  ShaderDesc::ShaderVersion       ShaderModel;
};
}}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
template <class ShaderManagerType, class ShaderInterfaceType>
class ShaderHAL : public HAL
{
public:
  typename ShaderManagerType::Shader Shader;
  ShaderManagerType            SManager;
  ShaderInterfaceType          ShaderData;
protected:
  virtual void setBatchUnitSquareVertexStream() = 0;
  virtual void setBatchUnitSquareVertexStreamPerDraw() { }
  virtual UPInt setVertexArray(PrimitiveBatch* pbatch, MeshCacheItem* pmesh) = 0;
  virtual UPInt setVertexArray(const ComplexMesh::FillRecord& fr, unsigned formatIndex, MeshCacheItem* pmesh) = 0;
  virtual void setVertexArrayPerDraw(PrimitiveBatch* pbatch, MeshCacheItem* pmesh) { }
  virtual void setVertexArrayPerDraw(const ComplexMesh::FillRecord& fr, unsigned formatIndex, MeshCacheItem* pmesh) { }
  virtual void drawPrimitive(unsigned indexCount, unsigned meshCount) = 0;
  virtual void clearSolidRectangle(const Rect<int>& r, Color color, bool blend);
  virtual void profilerDrawCacheablePrimArea(const CacheablePrimitive* prim);
  virtual void profilerApplyUniform(ProfilerUniform uniform, unsigned components, float* values);
  VertexFormat* MappedXY16iAlphaTexture[PrimitiveBatch::DP_DrawableCount];
  VertexFormat* MappedXY16iAlphaSolid[PrimitiveBatch::DP_DrawableCount];
};
template<class ShaderManagerType, class ShaderInterfaceType>
inline void ShaderHAL<ShaderManagerType, ShaderInterfaceType>::profilerDrawCacheablePrimArea(const CacheablePrimitive* prim)
{
  Profiler.SetDrawMode(DrawMode_CachedPrim);
  unsigned fillflags = 0;
  float colorf[4];
  Profiler.GetColor(0xFFFFFFFF).GetRGBAFloat(colorf);
  const typename ShaderManagerType::Shader& pso = SManager.SetFill(PrimFill_SolidColor, fillflags, PrimitiveBatch::DP_Batch,
    MappedXY16iAlphaSolid[PrimitiveBatch::DP_Batch], &ShaderData);
  Matrix2F mvp(prim->GetAreaMatrix().GetMatrix2D(), Matrices->UserView);
  ShaderData.SetMatrix(pso, ShaderManagerType::UniformType::SU_mvp, mvp);
  ShaderData.SetUniform(pso, ShaderManagerType::UniformType::SU_cxmul, colorf, 4);
  ShaderData.Finish(1);
  setBatchUnitSquareVertexStream();
  drawPrimitive(6,1);
}
}}
template void Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager, Scaleform::Render::D3D1x::ShaderInterface>::profilerDrawCacheablePrimArea(const Scaleform::Render::CacheablePrimitive*);
}   // namespace ns_Scaleform_Render_ShaderHAL_profilerDrawCacheablePrimArea

// @f4 0x142155a90  Scaleform/render/d3d1x/D3D1x_HAL.cpp:298
namespace ns_Scaleform_Render_D3D1x_HAL_updateViewport {
// src: PC_PDB_2019 0x142155a90 (function name, class names)
// src: PDB 1.10.155 (member names, enum values, base classes, virtual slots, helpers)
// src: Microsoft Direct3D 11 API (public: D3D11_VIEWPORT, ID3D11DeviceContext::RSSetViewports)
struct D3D11_VIEWPORT
{
    float TopLeftX;
    float TopLeftY;
    float Width;
    float Height;
    float MinDepth;
    float MaxDepth;
};

// the device context: only the viewport call is used here; the earlier slots are named by their vtable offset
struct ID3D11DeviceContext
{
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
    virtual void Map();
    virtual void Unmap();
    virtual void PSSetConstantBuffers();
    virtual void IASetInputLayout();
    virtual void IASetVertexBuffers();
    virtual void IASetIndexBuffer();
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology();
    virtual void VSSetShaderResources();
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState();
    virtual void RSSetViewports(unsigned int count, const D3D11_VIEWPORT* viewports);
};

namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (helper)
        template <class T>
        inline T Max(T a, T b)
        {
            return (a > b) ? a : b;
        }
    }

    // src: PDB 1.10.155 (member)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, assignment, Width, Height)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect()
            {
                this->x1 = 0;
                this->y1 = 0;
                this->x2 = 0;
                this->y2 = 0;
            }
            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }
            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
        };

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix2x4
        {
        public:
            T M[2][4];
        };

        // src: PDB 1.10.155 (members)
        class Viewport
        {
        public:
            int BufferWidth;
            int BufferHeight;
            int Left;
            int Top;
            int Width;
            int Height;
            int ScissorLeft;
            int ScissorTop;
            int ScissorWidth;
            int ScissorHeight;
            unsigned int Flags;
        };

        // src: PDB 1.10.155 (slot 0, SetUserMatrix's slot, members)
        class MatrixState
        {
        public:
            virtual ~MatrixState();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void SetUserMatrix(const Matrix2x4<float>& user);

            uint8_t AddRef[0x8];
            Matrix2x4<float> View2D;
            uint8_t SetPrivateDataInterface[0xf0];
            Matrix2x4<float> User;
            uint8_t DrawInstancedIndirect[0x90];
            Rect<int> ViewRect;
            uint8_t unknown1e0[0xa0];
            bool UVPOChanged;
        };

        // src: PDB 1.10.155 (slot 0, CalcHWViewMatrix's slot, members, state flags)
        class HAL
        {
        public:
            enum HALStateFlags
            {
                HS_InRenderTarget = 0x10,
                HS_ViewValid = 0x20
            };

            virtual ~HAL();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void CalcHWViewMatrix(unsigned int flags, Matrix2x4<float>* matrix, const Rect<int>& viewRect,
                                          int offsetX, int offsetY);
            virtual void updateViewport();

            uint8_t AddRef[0x8];
            unsigned int HALState;
            uint8_t unknown014[0x14];
            Ptr<MatrixState> Matrices;
            uint8_t SetPrivateDataInterface[0x2c0];
            Viewport VP;
            Rect<int> ViewRect;
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (base, member)
            class HAL : public Render::HAL
            {
            public:
                virtual void updateViewport();

                uint8_t unknown330[0x38360];
                ID3D11DeviceContext* pDeviceContext;
            };

            void HAL::updateViewport()
            {
                D3D11_VIEWPORT vp;
                Rect<int> area;

                if (HALState & HS_ViewValid)
                {
                    int offsetX = ViewRect.x1 - VP.Left;
                    int offsetY = ViewRect.y1 - VP.Top;

                    // fit the view matrix to the clipped view, then refresh the user matrix and view rectangle
                    CalcHWViewMatrix(0, &Matrices->View2D, ViewRect, offsetX, offsetY);
                    Matrices->SetUserMatrix(Matrices->User);
                    Matrices->ViewRect = ViewRect;
                    Matrices->UVPOChanged = true;

                    if (!(HALState & HS_InRenderTarget))
                    {
                        area = ViewRect;
                    }
                    else
                    {
                        area.SetRect(VP.Left, VP.Top, VP.Left + VP.Width, VP.Top + VP.Height);
                    }
                }

                vp.TopLeftX = (float)area.x1;
                vp.TopLeftY = (float)area.y1;
                vp.Width = (float)area.Width();
                vp.Height = (float)area.Height();

                // the device rejects a viewport without area
                vp.Width = Alg::Max<float>(vp.Width, 1);
                vp.Height = Alg::Max<float>(vp.Height, 1);

                vp.MinDepth = 0.0f;
                vp.MaxDepth = 0.0f;
                pDeviceContext->RSSetViewports(1, &vp);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_updateViewport
