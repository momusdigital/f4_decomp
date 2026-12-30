// Functions of game/ai/combat/CombatDefs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include <intrin.h>
#include "shared/HandleManager.h"

// @f4 0x1408aab30  game/ai/combat/CombatDefs.cpp:68
// src: PC_PDB_2019 0x1408aab30 (function name, parameter)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases and layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

class Actor;
class TESObjectREFR;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low
// ten bits of the count are the references, the bits from eleven up the object's handle entry; a private
// stand-in because the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (class template, member, the default and copy constructors, the pointer constructor, the
// destructor, the assignments, the dereference, getPtr, Acquire and Release, as the game's own copies have them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge); the bodies as the game's
// own copies of the 21 / 5 instance have them; a private stand-in because the shared header's instance declares
// none of the three
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor, the assignment from its parameter aiBits)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the handle manager's interface: GetSmartPointer with its parameters aHandle and
// spSmartPointerOut); GetSmartPointer as the engine's header defines it, with the bodies of the game's own
// copies: the handle's entry gives the object, kept only while the entry is in use, of the handle's age, and
// still names that entry; the non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry =
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry =
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, the constructors with their parameters, the members at their offsets; the
// size, 0x10)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject);
    CombatHandlePtrProxy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject);
    CombatHandlePtrProxy(T* apObject);

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// src: PDB 1.10.155 (class, bases, the constructors with their parameters; the size, 0x20)
class CombatTargetPtrProxy : public CombatHandlePtrProxy<Actor>, public CombatHandlePtrProxy<TESObjectREFR>
{
public:
    CombatTargetPtrProxy(const CombatHandlePtrProxy<Actor>& arActorProxy);
    CombatTargetPtrProxy(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    CombatTargetPtrProxy();
};

// src: PDB 1.10.155 (class, base, the destructor, IsActor, the members at their offsets; the size, 0x20): the
// shared header's TESForm declares no IsActor, so this private stand-in carries it; the form type 0x41 is the
// PDB's ACHR_ID
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    Actor* IsActor();
    const Actor* IsActor() const;

private:
    TESFileContainer SourceFiles;    // 08
    unsigned int iFormFlags;         // 10
    unsigned int iFormID;            // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;         // 1a
};

// src: PDB 1.10.155 (bases up to the counted base at 0x20 in the PDB's order; the size, 0x110): the shared
// header's TESObjectREFR declares no counted base in its own bases, so this private stand-in carries it
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (the member's body, as its game's own copies have it)
inline Actor* TESForm::IsActor() { return (cFormType == 0x41) ? static_cast<Actor*>(this) : 0; }

// src: PDB 1.10.155 (class template, the constructors, members at their offsets; the size, 0x10)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy);
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject);
    CombatHandlePtr() : spObject() {}

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (base, the constructor with its parameter, member at 0x10; the size, 0x18)
class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR>
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    Actor* pActor;
};

// src: PC_PDB_2019 0x1408aab30
CombatTargetPtr::CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
{
    pObject = 0;
    pActor = 0;
    const CombatHandlePtrProxy<Actor>& arActorProxy = static_cast<const CombatHandlePtrProxy<Actor>&>(arProxy);
    if (arActorProxy.hObject.iBits)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = arActorProxy.hObject;
        CombatHandlePtr<Actor> kActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, kActor.spObject);
        pActor = kActor.spObject;
        pObject = kActor.spObject;
        spObject = kActor.spObject;
        return;
    }
    else if (arActorProxy.pObject)
    {
        pActor = arActorProxy.pObject;
        pObject = pActor;
        return;
    }
    else
    {
        const CombatHandlePtrProxy<TESObjectREFR>& arTESProxy =
            static_cast<const CombatHandlePtrProxy<TESObjectREFR>&>(arProxy);
        if (arTESProxy.hObject.iBits)
        {
            NiPointer<TESObjectREFR> spObjectTemp;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arTESProxy.hObject,
                                                                                              spObjectTemp);
            pObject = spObjectTemp;
            spObject = pObject;
        }
        else if (arTESProxy.pObject)
        {
            pObject = arTESProxy.pObject;
        }

        pActor = pObject ? pObject->IsActor() : 0;
    }
}
