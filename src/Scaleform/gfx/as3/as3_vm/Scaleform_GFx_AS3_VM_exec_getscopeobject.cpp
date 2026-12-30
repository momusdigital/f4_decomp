#include "f4_common.h"

inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    __forceinline void AddRef() { ++RefCount; }
};
namespace AS3 {

struct RefCountBaseGC
{
    void* vptr;
    char pad08[0x18];
    unsigned int RefCount;
    __forceinline void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
};

struct WeakProxy
{
    int RefCount;
    __forceinline void AddRef() { ++RefCount; }
};

class Value
{
public:
    enum KindType { kNamespace = 9, kString = 10, kLastObj = 15, kLastClosure = 17 };
    __forceinline Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), V1(other.V1), V2(other.V2)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }
    __forceinline int GetKind() const { return (int)(Flags & 0x1f); }
    __forceinline bool IsRefCounted() const { return GetKind() > kNamespace; }
    __forceinline bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    __forceinline void SetWith(bool) { Flags &= ~0x100u; }
    __forceinline void AddRef() const
    {
        if (IsWeakRef())
        {
            Bonus->AddRef();
            return;
        }
        AddRefInternal();
    }
    __forceinline void AddRefInternal() const
    {
        RefCountBaseGC* o;
        switch (GetKind())
        {
        case 10: ((ASStringNode*)V1)->AddRef(); return;
        case 11: case 12: case 13: case 14: case 15: o = (RefCountBaseGC*)V1; break;
        case 16: case 17: o = (RefCountBaseGC*)V2; break;
        default: return;
        }
        if (o)
            o->AddRef();
    }
    unsigned int Flags;
    WeakProxy* Bonus;
    void* V1;
    void* V2;
};

struct ValueStack
{
    Value* pCurrent;
    __forceinline void PushBack(const Value& v) { ++pCurrent; ::new (pCurrent) Value(v); }
    __forceinline Value& Top0() { return *pCurrent; }
};

class VM
{
public:
    void exec_getscopeobject(unsigned long index);

    char pad00[0x40];
    ValueStack OpStack;
    char pad48[0x88 - 0x48];
    Value* ScopeStack;
};

// src: PC_PDB_2019 0x1420e5420
void VM::exec_getscopeobject(unsigned long index)
{
    OpStack.PushBack(ScopeStack[index]);
    OpStack.Top0().SetWith(false);
}

}}}
