// Functions of Scaleform/gfx/GFx_StaticText in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422ff830  Scaleform/gfx/GFx_StaticText.h:120
namespace ns_Scaleform_GFx_StaticTextCharacter_GetBounds {
// src: PC_PDB_2019 0x1422ff830
// Scaleform::GFx::StaticTextCharacter::GetBounds

namespace Scaleform
{
namespace Render
{

template <class T>
class Rect
{
public:
    T x1;   // +0x00
    T y1;   // +0x04
    T x2;   // +0x08
    T y2;   // +0x0C
};

template <class T>
class Matrix2x4
{
public:
    void EncloseTransform(Rect<T>* pResult, const Rect<T>& arRect) const;

    T m_afEntry[8];   // +0x00
};

}

namespace GFx
{

using Scaleform::Render::Matrix2x4;
using Scaleform::Render::Rect;

class TextFieldObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual Rect<float>& GetObjectBounds(Rect<float>* pBounds, float afValue);
};

class StaticTextCharacter
{
public:
    virtual Rect<float> GetBounds(const Matrix2x4<float>& transform) const;

    unsigned char m_pad[0x88];     // +0x08
    TextFieldObject* m_pText;      // +0x90
};

Rect<float> StaticTextCharacter::GetBounds(const Matrix2x4<float>& transform) const
{
    Rect<float> kBounds;
    Rect<float>& rObjectBounds = m_pText->GetObjectBounds(&kBounds, 0.0f);

    Rect<float> kResult;
    transform.EncloseTransform(&kResult, rObjectBounds);
    return kResult;
}

}
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_GetBounds

// @f4 0x1422ff9d0  Scaleform/gfx/GFx_StaticText.h:125
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x90];
    Object2* m90; // +0x90
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, float);
};

void* Scaleform_Render_Matrix2x4_float_EncloseTransform(void*, void*, void*);

void* Scaleform_GFx_StaticTextCharacter_GetRectBounds(Object* apArg1, void* apArg2, void* apArg3)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x30]: a local array sits below it
    unsigned char tmp[16];
    void* result = apArg1->m90->vf8(tmp, 0.0f);
    Scaleform_Render_Matrix2x4_float_EncloseTransform(apArg3, apArg2, result);
    return apArg2;
}

// @f4 0x142301120  Scaleform/gfx/GFx_StaticText.cpp:438
// src: PC_PDB_2019 0x142301120 (declaration types; members are read and written at byte offsets)

extern float real_3f800000;
extern uint8_t Scaleform_Render_Text_TextFilter_vftable[];
uint64_t Scaleform_Render_FilterSet_GetFilterCount(uint8_t*);
uint8_t* Scaleform_Render_FilterSet_GetFilter(uint8_t*, uint64_t);
void Scaleform_RefCountNTSImplCore_dtor(uint8_t*);
void Scaleform_Render_Text_TextFilter_LoadFilterDesc(uint8_t*, uint8_t*);
void Scaleform_Render_Text_TextFilter_SetDefaultShadow(uint8_t*);

void Scaleform_GFx_StaticTextCharacter_SetFilters(uint8_t* self, uint8_t* filters)
{
    uint8_t l68[80];
    uint32_t v0;
    uint32_t v1;
    uint64_t v2;
    float t0;
    uint64_t filterCount;
    uint8_t* filter;
    uint64_t filterCount2;
    if (((uint64_t)filters != (uint64_t)0)) {
        t0 = real_3f800000;
        *(uint32_t*)(l68 + 0x8) = 1;
        *(uint64_t*)(l68) = (uint64_t)Scaleform_Render_Text_TextFilter_vftable;
        *(uint32_t*)(l68 + 0x20) = 1;
        *(uint32_t*)(l68 + 0x24) = 0x42c80000;
        *(uint32_t*)(l68 + 0x1c) = 0;
        *(uint64_t*)(l68 + 0x28) = (uint64_t)0x42c80000;
        *(float*)(l68 + 0x34) = t0;
        *(uint32_t*)(l68 + 0x30) = 0;
        *(uint32_t*)(l68 + 0x39) = 0xff0000;
        *(uint8_t*)(l68 + 0x38) = (uint8_t)0x0;
        *(uint16_t*)(l68 + 0x3d) = (uint16_t)0x0;
        *(uint8_t*)(l68 + 0x3f) = (uint8_t)0x0;
        Scaleform_Render_Text_TextFilter_SetDefaultShadow((l68));
        filterCount = Scaleform_Render_FilterSet_GetFilterCount(filters);
        if (((uint32_t)filterCount != 0)) {
            v0 = 0;
            do {
                filter = Scaleform_Render_FilterSet_GetFilter(filters, (uint64_t)v0);
                Scaleform_Render_Text_TextFilter_LoadFilterDesc((l68), filter);
                filterCount2 = Scaleform_Render_FilterSet_GetFilterCount(filters);
                v0 = (v0 + 1);
            } while ((v0 < (uint32_t)filterCount2));
            v1 = v0;
            v2 = filterCount2;
        } else {
            v1 = 0;
            v2 = (uint64_t)0;
        }
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x2a8))(self, (l68));
        Scaleform_RefCountNTSImplCore_dtor((l68));
    }
}

// @f4 0x142301240  Scaleform/gfx/GFx_StaticText.cpp:425
namespace ns_Scaleform_GFx_StaticTextCharacter_SetMatrix {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextCharacter::SetMatrix
// src: PC_PDB_2019 0x142301240

namespace Scaleform {

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

namespace Render {

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    const Matrix2x4& operator = (const Matrix2x4& m) { SetMatrix(m); return *this; }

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
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

typedef Render::Matrix2F Matrix;

class StaticTextDef
{
public:
    char    pad[0x30];
    Matrix  MatrixPriv;
};

class DisplayObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void SetMatrix(const Matrix& m);
    char    pad[0x90 - 8];
};

class StaticTextCharacter : public DisplayObject
{
public:
    Ptr<StaticTextDef>  pDef;
    Matrix              OrigMatrix;

    virtual void SetMatrix(const Matrix& m);
};

void StaticTextCharacter::SetMatrix(const Matrix& m)
{
    OrigMatrix = m;
    Matrix mtx(m);
    mtx.Prepend(pDef->MatrixPriv);
    DisplayObject::SetMatrix(mtx);
}

}}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_SetMatrix
