#include "f4_common.h"

namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N, class P>
class ArrayDH {};

namespace GFx {
namespace AS3 {

template <unsigned HeapId>
class RefCountBaseGC {};

template <unsigned HeapId>
class RefCountCollector {};

class Value {};
class Class {};
class Traits;

template <class T>
class SPtr {
public:
    operator T*() const { return p; }
    T* p;
};

typedef void (*GcOp)(RefCountCollector<328>*, RefCountBaseGC<328> const**);

void ForEachChild_GC(RefCountCollector<328>*, ::Scaleform::ArrayDH<Value, 2, ::Scaleform::ArrayDefaultPolicy> const&, GcOp);

class GASRefCountBase {
public:
    virtual void AddRef() = 0;
    uint64_t Reserved[4];
};

class Slots {
public:
    void ForEachChild_GC(RefCountCollector<328>*, GcOp) const;
    unsigned char Reserved[48];
};

class VTable {
public:
    void ForEachChild_GC(RefCountCollector<328>*, GcOp) const;
};

class Traits : public GASRefCountBase, public Slots {
public:
    virtual void ForEachChild_GC(RefCountCollector<328>*, GcOp) const;

    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint32_t MemSize;
    uint32_t Reserved0;
    int64_t Flags;
    uint32_t TraitsType;
    uint32_t Reserved1;
    void* pVM;
    SPtr<Class> pConstructor;
    SPtr<Traits const> pParent;
    VTable* pVTable;
    uint64_t Reserved2;
    ::Scaleform::ArrayDH<Value, 2, ::Scaleform::ArrayDefaultPolicy> InitScope;
};

// src: PC_PDB_2019 0x14209da00
// Collect the trait's slots, its constructor and parent pointers, its vtable
// and the objects held by its initializer scope.
void Traits::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
{
    Slots::ForEachChild_GC(prcc, op);
    if (pConstructor)
        op(prcc, (RefCountBaseGC<328> const**)&pConstructor);
    if (pParent)
        op(prcc, (RefCountBaseGC<328> const**)&pParent);
    if (pVTable)
        pVTable->ForEachChild_GC(prcc, op);
    Scaleform::GFx::AS3::ForEachChild_GC(prcc, InitScope, op);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
