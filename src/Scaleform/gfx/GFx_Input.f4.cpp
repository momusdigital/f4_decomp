// Functions of Scaleform/gfx/GFx_Input in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14220b340  Scaleform/gfx/GFx_Input.cpp:114
namespace Scaleform {

typedef size_t UPInt;

// src: Scaleform (MemoryHeap, reduced to Free: vtable slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// src: Scaleform (RefCountNTSImpl: non-thread-safe reference count)
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { RefCount++; }
    void Release() const;

    mutable int RefCount;  // 08
};

// src: Scaleform (WeakPtrProxy)
class WeakPtrProxy
{
public:
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    RefCountNTSImpl* GetObject() const { return pObject; }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    int              RefCount;  // 00
    RefCountNTSImpl* pObject;   // 08
};

// src: Scaleform (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr(C* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(C& robj) { pObject = &robj; }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }

    C* pObject;
};

// src: Scaleform (WeakPtr<C>)
template <class C>
class WeakPtr
{
public:
    operator Ptr<C>() const
    {
        C* p = 0;
        if (pProxy)
        {
            if (pProxy->GetObject())
            {
                p = static_cast<C*>(pProxy->GetObject());
                if (p->RefCount == 0)
                    p = 0;
                else
                    p->AddRef();
            }
            else
            {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return Ptr<C>(*p);
    }

    mutable WeakPtrProxy* pProxy;
};

// src: Scaleform (ArrayLH<T, SID, Policy>, reduced)
template <class T>
class ArrayLH
{
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T*    Data;    // 00
    UPInt Size;    // 08
    UPInt Policy;  // 10
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
};

// src: PC_PDB_2019 (Scaleform::GFx::MouseState, the fields used here)
class MouseState
{
public:
    Ptr<InteractiveObject> GetMouseButtonDownEntity(unsigned buttonIdx) const;

    WeakPtr<InteractiveObject>          TopmostEntity;            // 00
    WeakPtr<InteractiveObject>          PrevTopmostEntity;        // 08
    WeakPtr<InteractiveObject>          ActiveEntity;             // 10
    ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;  // 18
};

// src: PC_PDB_2019 0x14220b340
Ptr<InteractiveObject> MouseState::GetMouseButtonDownEntity(unsigned buttonIdx) const
{
    if (buttonIdx >= MouseButtonDownEntities.GetSize())
        return 0;
    return MouseButtonDownEntities[buttonIdx];
}

} // namespace GFx
} // namespace Scaleform
