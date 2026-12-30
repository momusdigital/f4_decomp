#include "f4_common.h"
#include <new>

namespace Scaleform {
struct MemoryHeap;
namespace GFx {
struct ASStringNode;
namespace AS3 {
class VM;
class Value;
struct TypeInfo;
} } }

__declspec(noalias) void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* array, const void* pheapAddr, unsigned __int64 newSize);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* v);
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
extern "C" void _mm_prefetch(char const* p, int sel);

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* p);
};

template <class T>
struct ArrayDataDH
{
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    MemoryHeap* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) { Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, pheapAddr, newSize); }

    T& Back() { return Data[Size - 1]; }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(pHeap, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void ReleaseNode() { Scaleform_GFx_ASStringNode_ReleaseNode(this); }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

struct ASString
{
    ASStringNode* pNode;
    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class RefCountBaseGC
{
public:
    void* vtbl;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int RefCount;

    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    enum KindType { kUndefined = 0, kString = 10 };

    Value() : Flags(0), pWeakProxy(0) {}
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy)
    {
        value.VS._1 = other.value.VS._1;
        value.VS._2 = other.value.VS._2;
        int kind = other.Flags & 0x1f;
        if (kind > 9)
        {
            bool weak = ((other.Flags >> 9) & 1) != 0;
            if (weak)
                ++other.pWeakProxy->RefCount;
            else
            {
                switch (kind)
                {
                case kString:
                    ++((ASStringNode*)other.value.VS._1)->RefCount;
                    break;
                case 11: case 12: case 13: case 14: case 15:
                    if (other.value.VS._1)
                        ((RefCountBaseGC*)other.value.VS._1)->AddRef();
                    break;
                case 16: case 17:
                    if (other.value.VS._2)
                        ((RefCountBaseGC*)other.value.VS._2)->AddRef();
                    break;
                }
            }
        }
    }
    ~Value() { Release(); }

    void Release()
    {
        unsigned int f = Flags;
        if ((int)(f & 0x1f) > 9)
        {
            bool weak = ((f >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* p = pWeakProxy;
                if (--p->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(p);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }
    void ReleaseInternal() { Scaleform_GFx_AS3_Value_ReleaseInternal(this); }

    static const Value& GetUndefined();

    unsigned int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const
    {
        unsigned int k = GetKind();
        return (k - 12 <= 3 || k == kString) && value.VS._1 == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    void PickUnsafe(Value& other)
    {
        _mm_prefetch((const char*)&other, 2);
        unsigned __int64* d = (unsigned __int64*)this;
        const unsigned __int64* s = (const unsigned __int64*)&other;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        other.Flags = 0;
    }
    void SetWith() { Flags |= 0x100; }

    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        struct { void* _1; void* _2; } VS;
    } value;
};

const Value& Value::GetUndefined()
{
    static Value v;
    return v;
}

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return *pCurrent; }
    void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    enum ErrorID { eConvertNullToObjectError = 1009, eConvertUndefinedToObjectError = 1010 };

    class Error
    {
    public:
        int ID;
        ASString Message;
    };

    void exec_pushwith();

    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    void* vtbl;
    char unk08[0x38];
    ValueStack OpStack;
    char unk48[0x40];
    ArrayDataDH<Value> ScopeStack;
};

} } }

Scaleform::GFx::AS3::VM::Error* Scaleform_GFx_AS3_VM_Error_ctor(Scaleform::GFx::AS3::VM::Error* e, int id, Scaleform::GFx::AS3::VM& vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& e, const Scaleform::GFx::AS3::TypeInfo& ti);

namespace Scaleform { namespace GFx { namespace AS3 {

inline void VM::ThrowErrorInternal(const Error& e, const TypeInfo& ti) { Scaleform_GFx_AS3_VM_ThrowErrorInternal(this, e, ti); }

// src: PC_PDB_2019 0x1420ec4e0
void VM::exec_pushwith()
{
    Value& v = OpStack.Top0();
    if (v.IsNullOrUndefined())
    {
        Error err;
        ThrowErrorInternal(*Scaleform_GFx_AS3_VM_Error_ctor(&err, v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this), Scaleform_GFx_AS3_fl_TypeErrorTI);
        return;
    }

    ScopeStack.PushBack(Value::GetUndefined());
    Value& back = ScopeStack.Back();
    back.PickUnsafe(v);
    OpStack.pCurrent->~Value();
    --OpStack.pCurrent;
    back.SetWith();
}

} } }
