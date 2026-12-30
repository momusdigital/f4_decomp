#include "f4_common.h"

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
class Traits;
}
}
}
}

struct TraitsLink2
{
    unsigned char m_pad_0000[0x210];        // +0x00
    Scaleform::GFx::AS3::ClassTraits::Traits* m_pTraits; // +0x210
};

struct TraitsLink1
{
    unsigned char m_pad_0000[0x80];         // +0x00
    TraitsLink2* m_pLink;                   // +0x80
};

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* p;                                   // +0x00
};

namespace GFx
{
class ASStringNode;

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

namespace ClassTraits
{
class Traits
{
};
}

template <class T>
class VectorBase
{
public:
    void PushBack(unsigned int auiIndex, const Value* apValues, const ClassTraits::Traits& arTraits);

    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned __int64 m_uiSize;              // +0x20
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3unshift(Value& result, unsigned int argc, const Value* const argv);

    unsigned char m_pad_0000[0x28];         // +0x00
    ::TraitsLink1* m_pTraitsLink;           // +0x28
    unsigned char m_pad_0030[0x10];         // +0x30
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> > V; // +0x40
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_VectorBase_Unshift(void* apVector, unsigned int argc, const void* apValues, const void* apTraits);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422be660
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3unshift(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* const argv)
{
    const Scaleform::GFx::AS3::ClassTraits::Traits* pTraits = m_pTraitsLink->m_pLink->m_pTraits;
    Scaleform_GFx_AS3_VectorBase_Unshift(&V, argc, argv, pTraits);
    const unsigned __int64 uiSize = V.m_uiSize;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe3;
    result.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = static_cast<unsigned int>(uiSize);
    result.value = temp;
}
