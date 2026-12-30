#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/HandleManager.h"

class TESObjectREFR;
class Actor;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    unsigned int QRefCount() const
    {
        return m_uiRefCount & 0x3ff;
    }
};

struct BSHandleEntry
{
    unsigned int uiHandleInfo;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <unsigned int ID_BITS, unsigned int COUNT_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(unsigned int auiHandle) : Handle(auiHandle) {}

    NiPointer<T> get()
    {
        NiPointer<T> sp;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, sp);
        return sp;
    }

    NiPointer<T> get() const
    {
        NiPointer<T> sp;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, sp);
        return sp;
    }

    Handle Handle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnkSlot66();
    virtual void UnkSlot67();
    virtual void UnkSlot68();
    virtual void UnkSlot69();
    virtual void UnkSlot70();
    virtual void UnkSlot71();
    virtual void UnkSlot72();
    virtual void UnkSlot73();
    virtual void UnkSlot74();
    virtual void UnkSlot75();
    virtual void UnkSlot76();
    virtual void UnkSlot77();
    virtual void UnkSlot78();
    virtual void UnkSlot79();
    virtual void UnkSlot80();
    virtual void UnkSlot81();
    virtual void UnkSlot82();
    virtual void UnkSlot83();
    virtual void UnkSlot84();
    virtual void UnkSlot85();
    virtual void UnkSlot86();
    virtual void UnkSlot87();
    virtual void UnkSlot88();
    virtual void UnkSlot89();
    virtual void UnkSlot90();
    virtual void UnkSlot91();
    virtual void UnkSlot92();
    virtual void UnkSlot93();
    virtual void UnkSlot94();
    virtual void UnkSlot95();
    virtual void UnkSlot96();
    virtual void UnkSlot97();
    virtual void UnkSlot98();
    virtual void UnkSlot99();
    virtual void UnkSlot100();
    virtual void UnkSlot101();
    virtual void UnkSlot102();
    virtual void UnkSlot103();
    virtual void UnkSlot104();
    virtual void UnkSlot105();
    virtual void UnkSlot106();
    virtual void UnkSlot107();
    virtual void UnkSlot108();
    virtual void UnkSlot109();
    virtual void UnkSlot110();
    virtual void UnkSlot111();
    virtual void UnkSlot112();
    virtual void UnkSlot113();
    virtual void UnkSlot114();
    virtual void UnkSlot115();
    virtual void UnkSlot116();
    virtual void UnkSlot117();
    virtual void UnkSlot118();
    virtual void UnkSlot119();
    virtual void UnkSlot120();
    virtual void UnkSlot121();
    virtual void UnkSlot122();
    virtual void UnkSlot123();
    virtual void UnkSlot124();
    virtual void UnkSlot125();
    virtual void UnkSlot126();
    virtual void UnkSlot127();
    virtual void UnkSlot128();
    virtual void UnkSlot129();
    virtual void UnkSlot130();
    virtual void UnkSlot131();
    virtual void UnkSlot132();
    virtual void UnkSlot133();
    virtual void UnkSlot134();
    virtual void UnkSlot135();
    virtual void UnkSlot136();
    virtual void UnkSlot137();
    virtual void UnkSlot138();
    virtual void UnkSlot139();
    virtual void UnkSlot140();
    virtual void UnkSlot141();
    virtual void UnkSlot142();
    virtual void UnkSlot143();
    virtual void UnkSlot144();
    virtual void UnkSlot145();
    virtual void UnkSlot146();
    virtual void UnkSlot147();
    virtual void UnkSlot148();
    virtual void UnkSlot149();
    virtual void UnkSlot150();
    virtual void UnkSlot151();
    virtual void UnkSlot152();
    virtual void UnkSlot153();
    virtual void UnkSlot154();
    virtual void UnkSlot155();
    virtual void UnkSlot156();
    virtual void UnkSlot157();
    virtual void UnkSlot158();
    virtual void UnkSlot159();
    virtual void UnkSlot160();
    virtual void UnkSlot161();
    virtual void UnkSlot162();
    virtual void UnkSlot163();
    virtual void UnkSlot164();
    virtual void UnkSlot165();
    virtual void UnkSlot166();
    virtual void UnkSlot167();
    virtual void UnkSlot168();
    virtual void UnkSlot169();
    virtual void UnkSlot170();
    virtual void UnkSlot171();
    virtual void UnkSlot172();
    virtual void UnkSlot173();
    virtual void UnkSlot174();
    virtual void UnkSlot175();
    virtual void UnkSlot176();
    virtual void UnkSlot177();
    virtual void UnkSlot178();
    virtual void UnkSlot179();
    virtual void UnkSlot180();
    virtual void UnkSlot181();
    virtual void UnkSlot182();
    virtual void UnkSlot183();
    virtual void UnkSlot184();
    virtual void UnkSlot185();
    virtual void UnkSlot186();
    virtual void UnkSlot187();
    virtual void UnkSlot188();
    virtual void UnkSlot189();
    virtual void UnkSlot190();
    virtual void UnkSlot191();
    virtual void UnkSlot192();
    virtual void UnkSlot193();
    virtual void UnkSlot194();
    virtual void UnkSlot195();
    virtual void UnkSlot196();
    virtual void UnkSlot197();
    virtual void UnkSlot198();
    virtual void UnkSlot199();
    virtual void UnkSlot200();
    virtual void UnkSlot201();
    virtual void UnkSlot202();
    virtual void UnkSlot203();
    virtual void UnkSlot204();
    virtual void UnkSlot205();
    virtual void UnkSlot206();
    virtual void UnkSlot207();
    virtual void UnkSlot208();
    virtual void UnkSlot209();
    virtual void UnkSlot210();
    virtual void UnkSlot211();
    virtual void UnkSlot212();
    virtual void UnkSlot213();
    virtual void UnkSlot214();
    virtual void UnkSlot215();
    virtual void UnkSlot216();
    virtual void UnkSlot217();
    virtual void UnkSlot218();
    virtual void UnkSlot219();
    virtual void UnkSlot220();
    virtual void UnkSlot221();
    virtual void UnkSlot222();
    virtual void UnkSlot223();
    virtual void UnkSlot224();
    virtual void UnkSlot225();
    virtual void UnkSlot226();
    virtual void UnkSlot227();
    virtual void UnkSlot228();
    virtual void UnkSlot229();
    virtual void UnkSlot230();
    virtual void UnkSlot231();
    virtual void UnkSlot232();
    virtual void UnkSlot233();
    virtual void UnkSlot234();
    virtual void UnkSlot235();
    virtual void UnkSlot236();
    virtual void UnkSlot237();
    virtual void UnkSlot238();
    virtual void UnkSlot239();
    virtual void UnkSlot240();
    virtual void UnkSlot241();
    virtual void UnkSlot242();
    virtual void UnkSlot243();
    virtual void UnkSlot244();
    virtual void UnkSlot245();
    virtual void UnkSlot246();
    virtual void UnkSlot247();
    virtual void UnkSlot248();
    virtual void UnkSlot249();
    virtual void UnkSlot250();
    virtual void UnkSlot251();
    virtual void UnkSlot252();
    virtual void UnkSlot253();
    virtual void UnkSlot254();
    virtual void UnkSlot255();
    virtual void UnkSlot256();
    virtual void UnkSlot257();
    virtual void UnkSlot258();
    virtual void UnkSlot259();
    virtual void UnkSlot260();
    virtual void UnkSlot261();
    virtual void UnkSlot262();
    virtual void UnkSlot263();
    virtual void UnkSlot264();
    virtual void UnkSlot265();
    virtual void UnkSlot266();
    virtual void UnkSlot267();
    virtual void UnkSlot268();
    virtual void UnkSlot269();
    virtual void UnkSlot270();
    virtual void UnkSlot271();
    virtual void UnkSlot272();
    virtual void UnkSlot273();
    virtual void UnkSlot274();
    virtual void UnkSlot275();
    virtual void UnkSlot276();
    virtual const BSPointerHandle<Actor> GetMountHandle();

    BSPointerHandle<TESObjectREFR> CreateRefHandle()
    {
        if (QRefCount() == 0)
        {
            return BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
};

class Actor : public TESObjectREFR
{
public:
    bool PlaceMountAtClosestMountMarker(Actor* apMount);

    uint8_t unk030[0x100];
    uint32_t uiActorFlags;
    uint8_t unk134[0x924];
    BSPointerHandle<TESObjectREFR> hAutoDoor;
};

extern Actor* pPlayer_2;

// @f4-second-body 0x14000ab60
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.Handle.uiHandle;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        TESObjectREFR* pObj = pRef ? static_cast<TESObjectREFR*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
        {
            arHandle.Handle.uiHandle = 0;
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

// @f4-second-body 0x140023870
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(const BSPointerHandle<Actor>& arHandle, NiPointer<Actor>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.Handle.uiHandle;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        Actor* pObj = pRef ? static_cast<Actor*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
        {
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

namespace
{
    class AutoDoorFadeCallback
    {
    public:
        virtual ~AutoDoorFadeCallback();
        virtual void OnFadeComplete();

        uint64_t unk08;
        BSPointerHandle<TESObjectREFR> hDoorRef;
    };

    // src: PC_PDB_2019 0x140343840
    void AutoDoorFadeCallback::OnFadeComplete()
    {
        NiPointer<TESObjectREFR> spdoorref = hDoorRef.get();
        if (spdoorref)
        {
            if ((pPlayer_2->uiActorFlags & 0x1e0000) == 0)
            {
                NiPointer<Actor> spmount = pPlayer_2->GetMountHandle().get();
                pPlayer_2->PlaceMountAtClosestMountMarker(spmount);
                Actor* pPlayer = pPlayer_2;
                pPlayer->hAutoDoor = spdoorref->CreateRefHandle();
            }
        }
    }
}
