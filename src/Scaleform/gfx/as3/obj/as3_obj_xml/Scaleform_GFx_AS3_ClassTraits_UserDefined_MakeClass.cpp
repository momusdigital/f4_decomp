#include "f4_common.h"

// src: PC_PDB_2019 0x142196c30 (Scaleform GFx, AS3_Obj_All.cpp). The stand-ins below carry only what this function
// reads; every offset comes from the image (Traits::Alloc 0x142080150, Classes::UserDefined::UserDefined 0x142167bf0,
// Traits::StoreScopeStack 0x1420d61f0, VM::GetCurrCallFrame 0x1420a3cd0, VM::aot_newclass 0x1420dc210) and the 2019
// PDB layouts in the pack.

// The standard placement new; no library header is needed for it.
inline void* operator new(unsigned __int64, void* ptr) { return ptr; }
inline void operator delete(void*, void*) {}

namespace Scaleform
{
typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {};

// Scaleform::ArrayDH<T, HeapSize, Policy>: the array base of ArrayDH<Value, 2, ArrayDefaultPolicy> (Traits +0xa8,
// VM +0x88): data, size, capacity, heap.
template <class T, unsigned HeapSize, class Policy>
class ArrayDH
{
public:
    T*     Data;
    UPInt  Size;
    UPInt  Capacity;
    void*  Heap;
};

// Scaleform::Pickable<T>: a plain pointer wrapper (non-POD, so it travels through a hidden return buffer).
template <class T>
class Pickable
{
public:
    Pickable() : pV(0) {}
    Pickable(T* pv) : pV(pv) {}
    Pickable(const Pickable<T>& src) : pV(src.pV) {}
    Pickable<T>& operator=(const Pickable<T>& src) { pV = src.pV; return *this; }
    T*   operator->() const { return pV; }
    T*   GetPtr() const { return pV; }
    T* pV;
};

namespace GFx { namespace AS3 {

class Object;
class VM;
namespace Classes { class UserDefined; }
namespace ClassTraits { class UserDefined; }

// Scaleform::GFx::AS3::Value (32 bytes): Flags (value type in bits 0-4, a weak-reference bit at bit 9), the value.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Null      = 1,
        VT_Boolean   = 2,
        VT_Int       = 3,
        VT_UInt      = 4,
        VT_Number    = 5,
        VT_String    = 10,
        VT_Object    = 13
    };

    ValueType GetType() const { return (ValueType)(Flags & 0x1f); }

    unsigned int Flags;
    unsigned int Bonus;
    void*        value;        // +0x10: the object, namespace, class...
    void*        valueWeak;    // +0x18

    ~Value()
    {
        // Only the reference types (string and above) own something.
        if (GetType() > 9)
        {
            // Q14: the weak bit is read through a byte, as the SDK's flag accessor does.
            if ((unsigned char)(Flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

// Value::Value(Object*) is not in the shared map: the constructor body at 0x142065d20.
Value* Scaleform_GFx_AS3_Value_ctor_Class(Value* result, Object* object);

// Scaleform::GFx::AS3::Object: refcount at +0x20.
class Object
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    void* vtable;
    uint8_t unk08[0x18];
    long RefCount;             // +0x20
};

namespace Classes {

// Scaleform::GFx::AS3::Classes::UserDefined: the class object of a user-defined class.
class UserDefined : public Object
{
public:
    UserDefined(ClassTraits::UserDefined& classTraits);

private:
    void CallStaticConstructor();
    friend class ClassTraits::UserDefined;
};

} // namespace Classes

// Scaleform::GFx::AS3::Traits: pVM at +0x80, the linked traits (class <-> instance) at +0xc8.
class Traits
{
public:
    void* Alloc() const;

private:
    void StoreScopeStack(UPInt offset, const ArrayDH<Value, 2, ArrayDefaultPolicy>& scopeStack);
    friend class ClassTraits::UserDefined;

protected:
    void* vtable;
    uint8_t unk08[0x78];
    VM* pVM;                   // +0x80
    uint8_t unk88[0x40];
    Traits* pLinkedTraits;     // +0xc8
};

// Traits::Add2StoredScopeStack is not in the shared map: 0x1420795e0.
void Scaleform_GFx_AS3_Traits_Add2StoredScopeStack(Traits* self, const Value& v);

namespace ClassTraits {

class UserDefined : public Traits
{
public:
    Pickable<Classes::UserDefined> MakeClass();
};

} // namespace ClassTraits

// One call frame in the VM's paged frame stack: 0x88 bytes, 64 frames to a page; +8 is where the frame's scope stack
// begins in the VM's scope stack value array.
class CallFrame
{
public:
    UPInt unk00;
    UPInt ScopeStackOffset;    // +0x08
    uint8_t unk10[0x78];
};

// The paged frame stack itself (VM +0xf0): frame count at +0, the page pointers at +0x18.
class CallFrameTable
{
public:
    UPInt Size;                // +0x00
    UPInt unk08;
    UPInt unk10;
    CallFrame** Pages;         // +0x18

    bool IsEmpty() const { return Size == 0; }
    const CallFrame& operator[](UPInt index) const { return Pages[index >> 6][index & 63]; }
    const CallFrame& Back() const { return (*this)[Size - 1]; }
};

// Scaleform::GFx::AS3::VM: the scope stack value array at +0x88, the call frames at +0xf0.
class VM
{
public:
    uint8_t unk00[0x88];
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackValues;    // +0x88
    uint8_t unka8[0x48];
    CallFrameTable CallFrames;                                 // +0xf0
};

}}} // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

// src: PC_PDB_2019 0x142196c30
Pickable<Classes::UserDefined> UserDefined::MakeClass()
{
    void* pmem = Alloc();
    Classes::UserDefined* pClass = pmem ? new (pmem) Classes::UserDefined(*this) : 0;
    pClass->AddRef();
    Pickable<Classes::UserDefined> result(pClass);

    Traits* pLinked = pLinkedTraits;
    // The scope stack to store starts where the innermost call frame's scope stack starts.
    UPInt scopeOffset = pVM->CallFrames.IsEmpty() ? 0 : pVM->CallFrames.Back().ScopeStackOffset;
    pLinked->StoreScopeStack(scopeOffset, pVM->ScopeStackValues);

    {
        // Q14: the class as a Value is a temporary of the Add2StoredScopeStack call; its destructor runs at the end
        // of that statement, before the static constructor is called.
        Value classValue;
        Scaleform_GFx_AS3_Traits_Add2StoredScopeStack(pLinked, *Scaleform_GFx_AS3_Value_ctor_Class(&classValue, result.GetPtr()));
    }

    result->CallStaticConstructor();
    return result;
}

}}}} // namespace Scaleform::GFx::AS3::ClassTraits
