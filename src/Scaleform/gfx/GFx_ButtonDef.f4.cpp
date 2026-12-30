// Functions of Scaleform/gfx/GFx_ButtonDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14231e7f0  Scaleform/kernel/sf_allocator.h:321
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_Construct {
namespace Scaleform {
namespace Render {

struct Cxform {
    Cxform();
    unsigned char reserved[0x20];
};

struct Matrix {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;

    Matrix() {
        m00 = 1.0f;
        m11 = 1.0f;
        m12 = 0.0f;
        m01 = 0.0f;
        m02 = 0.0f;
        m03 = 0.0f;
        m10 = 0.0f;
        m13 = 0.0f;
    }
};

} // namespace Render

namespace GFx {

struct Info {
    unsigned __int64 field40;
    unsigned int field48;
    Info() : field40(0), field48(0x40000) {}
};

class ButtonRecord {
public:
    Scaleform::Render::Matrix matrix;
    Scaleform::Render::Cxform cxform;
    Info info;
    unsigned char pad4c[4];
    unsigned char field54;
    unsigned char pad55[3];

    ButtonRecord() : field54(0) {}
};

} // namespace GFx

template <class T> struct ConstructorMov {
    static void Construct(void* p);
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14231e7f0
void Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::Construct(void* p)
{
    ::new (p) Scaleform::GFx::ButtonRecord();
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_Construct

// @f4 0x14231e860  Scaleform/kernel/sf_allocator.h:338
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_ConstructArray {
namespace Scaleform {

namespace Render {

template <class T>
class Matrix2x4
{
public:
    Matrix2x4() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class Cxform
{
public:
    Cxform();
    float M[2][4];
};

class FilterSet;

} // namespace Render

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    C* pObject;
};

namespace GFx {

class ResourceId
{
public:
    enum { InvalidId = 1 << 18 };
    ResourceId() : Id(InvalidId) {}
    unsigned Id;
};

class ButtonRecord
{
public:
    ButtonRecord() : Flags(0) {}

    Render::Matrix2F ButtonMatrix;          // 0x00
    Render::Cxform ButtonCxform;            // 0x20
    Ptr<Render::FilterSet> pFilters;        // 0x40
    ResourceId CharacterId;                 // 0x48
    uint16_t Depth;                         // 0x4c
    unsigned BlendMode;                     // 0x50
    uint8_t Flags;                          // 0x54
    void* pUnknown58;                       // 0x58 (not set by the ctor)
};

} // namespace GFx

template <class T>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) T; }
    static void ConstructArray(void* p, size_t count);
};

// src: PC_PDB_2019 0x14231e860
template <class T>
void ConstructorMov<T>::ConstructArray(void* p, size_t count)
{
    uint8_t* pdata = (uint8_t*)p;
    for (size_t i = 0; i < count; ++i, pdata += sizeof(T))
        Construct(pdata);
}

template class ConstructorMov<GFx::ButtonRecord>;

} // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_ConstructArray

// @f4 0x14231ea00  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_ButtonRecord {
extern "C" void* memmove(void* dst, const void* src, unsigned __int64 size);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {
namespace GFx {
class ButtonRecord {
public:
    char data[0x60];
    ButtonRecord(const ButtonRecord& o);
};
}

template<class T, int SID>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template<class T>
struct ConstructorMov {
    static void ConstructArray(void* p, unsigned __int64 count);
};

template<class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
};

struct ButtonArray : ArrayDataBase<GFx::ButtonRecord, AllocatorLH<GFx::ButtonRecord, 258>, ArrayDefaultPolicy> {
    void Resize(unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        ResizeNoConstruct(this, newSize);
        if (newSize > oldSize) {
            ConstructorMov<GFx::ButtonRecord>::ConstructArray(Data + oldSize, newSize - oldSize);
        }
    }

    void InsertAt(unsigned __int64 index, const GFx::ButtonRecord& val);
};

void ButtonArray::InsertAt(unsigned __int64 index, const GFx::ButtonRecord& val) {
    Resize(Size + 1);
    if (index < Size - 1) {
        memmove(Data + index + 1, Data + index, (Size - index - 1) * sizeof(GFx::ButtonRecord));
    }
    ::new (Data + index) GFx::ButtonRecord(val);
}

}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_ButtonRecord
