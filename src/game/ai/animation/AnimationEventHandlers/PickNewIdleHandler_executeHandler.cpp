#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "shared/HandleManager.h"

// src: PC_PDB_2019 0x140f6ce20 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSFurnitureMarker;
class TESBoundObject;
class AIProcess;
class Actor;

// src: PDB 1.10.155 (class template NiPointer: member, the constructors, the destructor, the assignment from a pointer,
// the conversion, the dereference, getPtr, Acquire and Release with their parameters); bodies as the game's own copies
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template BSPointerHandle: base, the constructors and the assignment from a value,
// with their parameters)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiBits) { this->iBits = aiBits; }

    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, the nested class Entry with its members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155): a class template's static the
// shared map does not name, read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template BSPointerHandleManagerInterface: ObjectType, GetSmartPointer with its parameters,
// the const overload the target calls at 0x14000ac90)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry EntryType;

    // src: PC_PDB_2019 0x14000ac90 (the TESObjectREFR instance; the body compiles byte for byte to that kept copy). The
    // caller needs the body visible: the compiler then sees it keeps no pointer to the smart pointer, so the caller
    // holds the reference in a register across its later calls, as the game does.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        const unsigned int uiBits = aHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiAge) ||
                (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            {
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base and the constructor from a handle with its parameter)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (class TESObjectREFR: bases, data, GetMarkerUser and HasFreeMarker with their parameters; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int aiMarkerIndex, bool abIgnoreReservations) const;
    bool HasFreeMarker(bool abIgnoreReservations);
    // src: reasoned name (inline accessor of data.pObjectReference)
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    uint8_t unknown030[0x90];
    OBJ_REFR data;        // c0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (class AIProcess: GetCurrentFurniture and SetPickNewIdle with their parameters; the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetCurrentFurniture (src: PDB 1.10.155): the shared map's only name at this address is a placeholder.
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentFurniture() const;
    void SetPickNewIdle(bool abNew);

    uint8_t unknown000[0xe8];
};

// src: PDB 1.10.155 (base TESObjectREFR; member pCurrentProcess at +0x300; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsInSittingSleepingState(bool abIncludeMount);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    uint8_t unknown110[0x1f0];
    AIProcess* pCurrentProcess;   // 300
    uint8_t unknown308[0x188];
};

// src: PDB 1.10.155 (base TESForm; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base TESObjectACTI; members iFurnFlags at +0x17c and MarkersArray at +0x188, QPlayAnimWhenFull
// and QNumMarkers; the size, 0x1a0)
class TESFurniture : public TESBoundObject
{
public:
    bool QPlayAnimWhenFull() const { return (iFurnFlags & 0x01000000) != 0; }
    unsigned int QNumMarkers() const { return MarkersArray.size; }

    uint8_t unknown068[0x114];
    unsigned int iFurnFlags;   // 17c
    uint8_t unknown180[0x8];
    BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator> MarkersArray;   // 188
};

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x1404383a0
    void SendPickNewIdleEvent(const NiPointer<TESObjectREFR>& aspActor);
}

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), read through its placeholder at its use
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;


// src: PDB 1.10.155 (class template IHandlerFunctor: the intrusive base, the virtual destructor and executeHandler;
// the size, 0x10)
template <class TActor, class TEvent>
class IHandlerFunctor : public BSIntrusiveRefCounted
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(TActor& aActor, const TEvent& aEvent) = 0;
};

// src: PDB 1.10.155 (class PickNewIdleHandler: base IHandlerFunctor<Actor,BSFixedString>; the size, 0x10)
class PickNewIdleHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& __formal);
};

// src: PC_PDB_2019 0x140f6ce20
bool PickNewIdleHandler::executeHandler(Actor& arActor, const BSFixedString& __formal)
{
    // Q14: one exit (the process test wraps the body instead of returning early): with an early return VS2012 merges
    // the two return-true tails, the game keeps them apart.
    bool bPickNewIdle = true;
    if (arActor.pCurrentProcess)
    {
        if (arActor.IsInSittingSleepingState(false))
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurnRef(
                arActor.pCurrentProcess->GetCurrentFurniture());
            TESObjectREFR* pFurnRef = spfurnRef.getPtr();
            // Q14: the furniture is a select through the inline accessor (the game materializes it: null path zero, then tests it)
            TESFurniture* pFurniture = pFurnRef ? static_cast<TESFurniture*>(pFurnRef->GetObjectReference()) : 0;
            if (pFurniture && pFurniture->QPlayAnimWhenFull() && !pFurnRef->HasFreeMarker(true))
            {
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMarkerUser = BSUntypedPointerHandle_21_5_hNull;
                for (unsigned int uiMarkerIndex = 0;
                     uiMarkerIndex < pFurniture->QNumMarkers() && hMarkerUser.iBits == BSUntypedPointerHandle_21_5_hNull.iBits; ++uiMarkerIndex)
                    hMarkerUser = pFurnRef->GetMarkerUser(uiMarkerIndex, true);
                bPickNewIdle = arActor.GetActorHandle().iBits == hMarkerUser.iBits;
            }
        }

        if (bPickNewIdle)
        {
            arActor.pCurrentProcess->SetPickNewIdle(true);
            NiPointer<TESObjectREFR> spActorRef(&arActor);
            TESObjectREFR_Events::SendPickNewIdleEvent(spActorRef);
        }
    }
    return true;
}
