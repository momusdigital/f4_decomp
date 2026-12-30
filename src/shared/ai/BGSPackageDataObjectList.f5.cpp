// Functions of shared/ai/BGSPackageDataObjectList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/IAIWorldLocation.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "types/IAITarget.h"

// @f4 0x1406ae590  shared/ai/BGSPackageDataObjectList.cpp:141
namespace ns_ObjectListItem_AllocateLocation {
class TESBoundObject;

// src: reasoned name (switches the thread's memory context for its scope and restores the previous one)
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t auiContext)
    {
        uiPrevious = etMemContextS;
        etMemContextS = auiContext;
    }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetRadius() const;   // src: PC_PDB_2019 0x14047e610
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference: one taken over from a handle lookup, or one it adds to a plain pointer;
// drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    explicit BSScopedHandleRef(T* apObject)
    {
        this->m_pObject = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: PC_PDB_2019 (AIWorldLocationContext; the package data and quest that follow are not needed here)
class AIWorldLocationContext
{
public:
    TESObjectREFR& rUser;       // 00
};

// src: PC_PDB_2019 (BGSAIWorldLocationRefRadius)
class BGSAIWorldLocationRefRadius : public IAIWorldLocation
{
public:
    // src: PC_PDB_2019 0x14000be80
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& aspRef, float afRadius);
};



// src: PC_PDB_2019 (ObjectListItem: its IAITarget base is at 0)
class ObjectListItem : public IAITarget
{
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;

    BSPointerHandle<TESObjectREFR> hRef;    // 10
    TESBoundObject* pObject;                // 18
    int iAmount;                            // 20
    unsigned int uiAcquireType;             // 24
    float fSortDist;                        // 28
    float fRadius;                          // 2c
};

// src: PC_PDB_2019 0x14371b430
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;

// src: PC_PDB_2019 0x1406ae590
const IAIWorldLocation* ObjectListItem::AllocateLocation(AIWorldLocationContext& arContext) const
{
    // The location is allocated under the AI memory context.
    ScopedMemoryContext context(112);

    // Hold the user and the item's reference while the location is built.
    BSScopedHandleRef<TESObjectREFR> spUser(&arContext.rUser);
    BSScopedHandleRef<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);

    // Without a radius of its own, use the minimum radius, widened by the size of an actor reference.
    float radius = fRadius;
    if (radius <= 0.0f)
    {
        radius = fAIDistanceRadiusMinLocation.uValue.f;
        // Q14: the actor test is a local cleared first and set only when the reference was found; testing the
        // type inside 'if (spRef)' alone tests the type in place and drops the selected actor pointer.
        Actor* pActor = 0;
        if (spRef)
            pActor = spRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spRef)) : 0;
        if (pActor)
            radius += spRef->GetRadius();
    }

    // Around the reference if it was found, otherwise around the user.
    return BGSAIWorldLocationRefRadius::Allocate(spRef ? spRef : spUser, radius);
}
}   // namespace ns_ObjectListItem_AllocateLocation

// @f4 0x1406aea40  shared/ai/BGSPackageDataObjectList.cpp:105
namespace ns_ObjectListItem_operator_eq {

class TESFileArray;



class TESBoundObject;

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}
    ~NiPointer() { if (pointer) pointer->DecRefCount(); }
    bool operator==(const NiPointer& other) const { return pointer == other.pointer; }

private:
    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    NiPointer<T> Get() const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::Get() const
{
    NiPointer<T> pointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, pointer);
    return pointer;
}


class ObjectListItem : public IAITarget {
public:
    bool operator==(const ObjectListItem& other) const;

private:
    BSPointerHandle<TESObjectREFR> hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

// src: PC_PDB_2019 0x1406aea40
bool ObjectListItem::operator==(const ObjectListItem& other) const
{
    return hRef.Get() == other.hRef.Get() && pObject == other.pObject &&
           uiAcquireType == other.uiAcquireType && iAmount == other.iAmount &&
           fSortDist == other.fSortDist && fRadius == other.fRadius;
}
}   // namespace ns_ObjectListItem_operator_eq
