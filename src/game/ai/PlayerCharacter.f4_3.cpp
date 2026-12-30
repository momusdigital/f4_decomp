// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "shared/BGSEquipIndex.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BGSEquipSlot.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/AnimationFileManagerSingleton.h"
#include "shared/HandleManager.h"

// @f4 0x140ea1400  game/ai/PlayerCharacter.cpp:7770
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_InitiateSitSleepPackage {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class Actor;
class TESPackage;
class TESForm;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.iHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 (TBO_InstanceData: a vtable, then the intrusive reference count at +0x8)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0)
            delete p;
    }

    T* pObject;
};

class NiRefCountedData : public NiRefObject
{
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};



class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex equipIndex;
    NiPointer<NiRefCountedData> spData;
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class PlayerCharacter;

// The closure of the lambda that walks the collected items (it captures this).
struct lambda_81847629b7d7a3e80acd239482208945
{
    PlayerCharacter* pThis;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
};

// The closure of the lambda that collects the equipped items (it captures itemArray).
struct lambda_d835c3fda7142fcfb55bbca4eac380fd
{
    BSTArray<EquippedItem, BSScrapArrayAllocator>* pItemArray;
};

// BSTArray<EquippedItem, BSScrapArrayAllocator>::ForEach<lambda_81847629b7d7a3e80acd239482208945>
BSContainer::ForEachResult BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_81847629(const BSTArray<EquippedItem, BSScrapArrayAllocator>* apArray, const lambda_81847629b7d7a3e80acd239482208945& arFunctor);

class AIProcess;

// AIProcess::ForEachEquippedItem<lambda_d835c3fda7142fcfb55bbca4eac380fd>
void AIProcess_ForEachEquippedItem_lambda_d835c3fd(AIProcess* apProcess, uint8_t aucFlags, const lambda_d835c3fda7142fcfb55bbca4eac380fd& arFunctor);

class TESForm
{
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();

    char pad08[0x12];
    uint8_t formType;
    char pad1b[5];
};

class TESFurniture : public TESForm
{
public:
    bool IsWorkbench(const TESObjectREFR* apRef) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasFreeMarker(bool abCheck);
    void DisableInputForPlayer(const char* apFunction, uint32_t auiLine);
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<Actor> GetMarkerUser(uint32_t auiMarker, bool abCheck) const;

    char pad30[0xe0 - 0x30];
    TESFurniture* pObjectReference;
    char pade8[0x110 - 0xe8];
};

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR* apRef);

    char pad08[0x20];
};

enum PTYPE { PTYPE_SIT = 6 };

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLocation);

    char pad00[0x20];
    uint32_t iPackFlags;
    char pad24[0xb8 - 0x24];
    uint32_t uiFlagsB8;

    bool GetFlag4() const { return (uiFlagsB8 >> 4) & 1; }   // src: reasoned (bit 4 of the flags at +0xB8)
    char padbc[4];
    uint32_t uiFieldC0;

};

class AIProcess
{
public:
    void SetFurnitureMarkerID(uint32_t auiID);
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR> ahFurniture);
};

// The flag word of an Actor (PDB: NiTFlags<unsigned int,Actor>).  src: reasoned
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abVal, T auiMask)
    {
        if (abVal)
            m_uFlags |= auiMask;
        else
            m_uFlags &= ~auiMask;
    }

    T m_uFlags;
};

class Actor : public TESObjectREFR
{
public:
    // the slots after TESForm's (TESObjectREFR's and Actor's); only the ones called here are named
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual91();
    virtual TESPackage* GetCurrentPackage() const;   // slot 92 (+0x2e0)  src: reasoned (the package the actor runs)
    virtual void UnknownVirtual93();
    virtual void UnknownVirtual94();
    virtual void UnknownVirtual95();
    virtual void UnknownVirtual96();
    virtual void UnknownVirtual97();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtual99();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void UnknownVirtual136();
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual139();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual141();
    virtual void UnknownVirtual142();
    virtual void UnknownVirtual143();
    virtual void UnknownVirtual144();
    virtual void UnknownVirtual145();
    virtual void UnknownVirtual146();
    virtual void UnknownVirtual147();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual149();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual151();
    virtual void UnknownVirtual152();
    virtual void UnknownVirtual153();
    virtual void UnknownVirtual154();
    virtual void UnknownVirtual155();
    virtual void UnknownVirtual156();
    virtual void UnknownVirtual157();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual159();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual161();
    virtual void UnknownVirtual162();
    virtual void UnknownVirtual163();
    virtual void UnknownVirtual164();
    virtual void UnknownVirtual165();
    virtual void UnknownVirtual166();
    virtual void UnknownVirtual167();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual169();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual171();
    virtual void UnknownVirtual172();
    virtual void UnknownVirtual173();
    virtual void UnknownVirtual174();
    virtual void UnknownVirtual175();
    virtual void UnknownVirtual176();
    virtual void UnknownVirtual177();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual179();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual181();
    virtual void UnknownVirtual182();
    virtual void UnknownVirtual183();
    virtual void UnknownVirtual184();
    virtual void UnknownVirtual185();
    virtual void UnknownVirtual186();
    virtual void UnknownVirtual187();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual189();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual191();
    virtual void UnknownVirtual192();
    virtual void UnknownVirtual193();
    virtual void UnknownVirtual194();
    virtual void UnknownVirtual195();
    virtual void UnknownVirtual196();
    virtual void UnknownVirtual197();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual199();
    virtual void SetPlayerControls(bool abEnabled);   // slot 200 (+0x640)  src: reasoned (turns the player controls on or off)
    virtual void UnknownVirtual201();
    virtual void UnknownVirtual202();
    virtual void UnknownVirtual203();
    virtual void UnknownVirtual204();
    virtual void UnknownVirtual205();
    virtual void UnknownVirtual206();
    virtual void UnknownVirtual207();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual209();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual211();
    virtual void UnknownVirtual212();
    virtual void UnknownVirtual213();
    virtual void UnknownVirtual214();
    virtual void UnknownVirtual215();
    virtual void UnknownVirtual216();
    virtual void UnknownVirtual217();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual219();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual221();
    virtual void UnknownVirtual222();
    virtual void UnknownVirtual223();
    virtual void UnknownVirtual224();
    virtual void UnknownVirtual225();
    virtual void UnknownVirtual226();
    virtual void UnknownVirtual227();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual229();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual231();
    virtual void UnknownVirtual232();
    virtual void UnknownVirtual233();
    virtual void UnknownVirtual234();
    virtual void UnknownVirtual235();
    virtual void UnknownVirtual236();
    virtual void UnknownVirtual237();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual239();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual241();
    virtual void UnknownVirtual242();
    virtual void UnknownVirtual243();
    virtual void UnknownVirtual244();
    virtual void UnknownVirtual245();
    virtual void UnknownVirtual246();
    virtual void UnknownVirtual247();
    virtual void UnknownVirtual248();
    virtual void ExitFurniture();   // slot 249 (+0x7c8)  src: reasoned (makes the actor leave its furniture)
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);   // slot 250 (+0x7d0)  src: reasoned (gives the actor a package made at run time)

    bool IsPathingComplete();   // Actor::IsPathingComplete

    char pad110[0x2d0 - 0x110];
    NiTFlags<uint32_t, Actor> m_uFlags;
    char pad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
};

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

extern const char* sObjectInUse_uValue_str;
extern const char* sFailedActivation_uValue_str;

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

class PlayerCharacter : public Actor
{
public:
    bool InitiateSitSleepPackage(TESObjectREFR* apCurrentFurniture);

    char pad308[0xd68 - 0x308];
    BSPointerHandle<TESObjectREFR> hWorkstation;
    BSPointerHandle<Actor> hWorkstationUser;
    char padd70[0xdfd - 0xd70];
    uint8_t cFlagsDFD;
    uint8_t cFlagsDFE;
};

// src: PC_PDB_2019 0x140ea1400
bool PlayerCharacter::InitiateSitSleepPackage(TESObjectREFR* apCurrentFurniture)
{
    bool bResult = false;
    if (!(cFlagsDFD & 0x80) && apCurrentFurniture) {
        if (apCurrentFurniture->HasFreeMarker(true)) {
            pPlayer_2->IsPathingComplete();
            m_uFlags.SetBit(false, 0x10000);
            cFlagsDFD |= 0x80;
            SetPlayerControls(!(cFlagsDFE & 1) && !(cFlagsDFD & 0x80) && !(cFlagsDFE & 2));
            BSTArray<EquippedItem, BSScrapArrayAllocator> itemArray;
            lambda_d835c3fda7142fcfb55bbca4eac380fd collect = { &itemArray };
            AIProcess_ForEachEquippedItem_lambda_d835c3fd(pCurrentProcess, 0x22, collect);
            lambda_81847629b7d7a3e80acd239482208945 unequip = { this };
            BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_81847629(&itemArray, unequip);
            pCurrentProcess->SetFurnitureMarkerID(0xffffffff);
            TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_SIT);
            pPackage->SetPackType(PTYPE_SIT);
            pPackage->iPackFlags &= ~2;
            pPackage->iPackFlags |= 4;
            PackageLocation loc;
            loc.SetLocReference(apCurrentFurniture);
            pPackage->SetPackageLocation(&loc);
            pPackage->uiFieldC0 = 0;
            PutCreatedPackage(pPackage, true, true, false);
            apCurrentFurniture->DisableInputForPlayer("InitiateSitSleepPackage", 0x925);
            pCurrentProcess->SetFurniture(*this, apCurrentFurniture->GetHandle());
            bResult = true;
        } else {
            NiPointer<TESObjectREFR> spworkstation;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hWorkstation, spworkstation);
            if (apCurrentFurniture == spworkstation ||
                (apCurrentFurniture->pObjectReference && (apCurrentFurniture->pObjectReference->formType == 0x37 || apCurrentFurniture->pObjectReference->IsWorkbench(apCurrentFurniture)))) {
                BSPointerHandle<Actor> hactor = apCurrentFurniture->GetMarkerUser(0, true);
                NiPointer<Actor> spactor;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
                if (spactor) {
                    if (!spactor->GetCurrentPackage() || spactor->GetCurrentPackage()->GetFlag4()) {
                        hWorkstationUser = hactor;
                        hWorkstation = apCurrentFurniture->GetHandle();
                        spactor->ExitFurniture();
                    }
                    SendHUDMessage::ShowHUDMessage(sObjectInUse_uValue_str, 0, true, true);
                } else {
                    SendHUDMessage::ShowHUDMessage(sFailedActivation_uValue_str, 0, true, true);
                }
            } else {
                SendHUDMessage::ShowHUDMessage(sFailedActivation_uValue_str, 0, true, true);
            }
        }
    }
    return bResult;
}
}   // namespace ns_PlayerCharacter_InitiateSitSleepPackage
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140ebb890  game/ai/PlayerCharacter.cpp:12415
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_SwitchBehaviorGraph {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray(uint32_t auiInitialSize) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunc(this);
        InitialReserve(kFunc, auiInitialSize, sizeof(T));
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline T& operator[](uint32_t auiIdx) { return static_cast<T*>(data)[auiIdx]; }
};




class BSAnimationGraphManager;

template <class T>
class BSTSmartPointer {
public:
    __forceinline BSTSmartPointer() : pObj(0) {}
    __forceinline ~BSTSmartPointer() {
        T* p = pObj;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0) {
            delete p;
        }
    }
    __forceinline T* operator->() const { return pObj; }
    __forceinline operator bool() const { return pObj != 0; }

    T* pObj;
};

namespace {
struct SetIsFirstPersonActiveVarFunctor {
    __forceinline SetIsFirstPersonActiveVarFunctor(bool abActive) : bActive(abActive) {}
    bool bActive;
};
} // namespace

namespace AnimationSystemUtils {

template <class T>
struct GetEventSourcePointersFunctor {
    __forceinline GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<T>*>* apSources, bool abUnk)
        : pSources(apSources), bUnk(abUnk) {}
    BSScrapArray<BSTEventSource<T>*>* pSources;
    bool bUnk;
};

template <class T>
struct VisithkbGraphFunctor {
    __forceinline VisithkbGraphFunctor(T& arFunc) : pFunc(&arFunc) {}
    T* pFunc;
};

} // namespace AnimationSystemUtils

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    bool SetActiveGraph(uint32_t auiGraph);  // 0x141608880

    long iRefCount;           // +0x08
    uint8_t pad0C[0x44];      // +0x0C
    uint32_t uiGraphCount;    // +0x50 (spGraphA.size)
    uint8_t pad54[0x84];      // +0x54
    uint32_t uiActiveGraph;   // +0xD8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(BSAnimationGraphManager* apMgr, AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent>& arFunc);
void BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent(BSAnimationGraphManager* apMgr, AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent>& arFunc);
void BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent(BSAnimationGraphManager* apMgr, AnimationSystemUtils::GetEventSourcePointersFunctor<BSTransformDeltaEvent>& arFunc);
void BSAnimationGraphManager_ForEachAnimationGraph_SetIsFirstPersonActiveVarFunctor(BSAnimationGraphManager* apMgr, AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor>& arFunc);

void BSTEventSource_BSAnimationGraphEvent_RegisterSink(BSTEventSource<BSAnimationGraphEvent>* apSrc, BSTEventSink<BSAnimationGraphEvent>* apSink);
void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(BSTEventSource<BSAnimationGraphEvent>* apSrc, BSTEventSink<BSAnimationGraphEvent>* apSink);
void BSTEventSource_BSMovementDataChangedEvent_RegisterSink(BSTEventSource<BSMovementDataChangedEvent>* apSrc, BSTEventSink<BSMovementDataChangedEvent>* apSink);
void BSTEventSource_BSMovementDataChangedEvent_UnregisterSink(BSTEventSource<BSMovementDataChangedEvent>* apSrc, BSTEventSink<BSMovementDataChangedEvent>* apSink);
void BSTEventSource_BSTransformDeltaEvent_RegisterSink(BSTEventSource<BSTransformDeltaEvent>* apSrc, BSTEventSink<BSTransformDeltaEvent>* apSink);
void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(BSTEventSource<BSTransformDeltaEvent>* apSrc, BSTEventSink<BSTransformDeltaEvent>* apSink);

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString& arEventName);  // +0x08
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arOut) const;  // +0x20
};

class Actor {
public:
    virtual ~Actor();
    void ForceUpdateCachedMovementType();  // 0x140db7dd0

    uint8_t pad08[0x40];
    IAnimationGraphManagerHolder kGraphHolder;  // +0x48
    uint8_t pad50[0xE8];
    BSTEventSink<BSMovementDataChangedEvent> kMoveSink;  // +0x138
    BSTEventSink<BSTransformDeltaEvent> kDeltaSink;      // +0x140
};

void AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager(AnimationFileManagerSingleton* apThis, const BSTSmartPointer<BSAnimationGraphManager>& arMgr);

class BGSSynchronizedAnimationManager {
public:
    bool PlayerSwitchedBehaviorGraphs(Actor& arActor);  // 0x140811920
};

namespace BGSAnimationSystemUtils {
bool InitializeActorInstant(Actor& arActor, bool abForce);  // 0x140f925f0
}

class PlayerCamera {
    friend class PlayerCharacter;
    bool QCameraEquals(uint32_t auiState) const;  // 0x14124e7f0
};

struct UnknownGlobal {
    uint8_t pad00[0x360];
    uint32_t uiFlags;
    __forceinline bool IsX() const { return ((uiFlags >> 1) & 1) != 0; }
};

extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern BSTEventSink<BSAnimationGraphEvent>* BSTSingletonSDMBase_pinstanceS_ActorMediator;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern UnknownGlobal* pSaveLoadGame;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern const BSFixedString FixedStrings_strSnapToDirectAtTarget;

extern "C" int atexit(void (*func)(void));
void BSFixedString_ctor_char(BSFixedString* apThis, const char* apStr);
extern uint32_t S101_PlayerCharacter;
extern BSFixedString SnapHeadTrack;
void atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack();

class PlayerCharacter : public Actor {
protected:
    void SwitchBehaviorGraph();

    __forceinline bool GetActiveGraphEventSource(BSTEventSource<BSAnimationGraphEvent>*& arOut) {
        BSTSmartPointer<BSAnimationGraphManager> spMgr;
        kGraphHolder.GetAnimationGraphManager(spMgr);
        uint32_t uiActive = spMgr ? spMgr->uiActiveGraph : 0;
        bool bFound = false;
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> kSources(2);
        if (spMgr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> kFunc(&kSources, false);
            BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(spMgr.pObj, kFunc);
        }
        if (uiActive < kSources.size) {
            arOut = kSources[uiActive];
            bFound = true;
        }
        return bFound;
    }

    __forceinline bool GetActiveGraphEventSource(BSTEventSource<BSMovementDataChangedEvent>*& arOut) {
        BSTSmartPointer<BSAnimationGraphManager> spMgr;
        kGraphHolder.GetAnimationGraphManager(spMgr);
        uint32_t uiActive = spMgr ? spMgr->uiActiveGraph : 0;
        bool bFound = false;
        BSScrapArray<BSTEventSource<BSMovementDataChangedEvent>*> kSources(2);
        if (spMgr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent> kFunc(&kSources, false);
            BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent(spMgr.pObj, kFunc);
        }
        if (uiActive < kSources.size) {
            arOut = kSources[uiActive];
            bFound = true;
        }
        return bFound;
    }

    __forceinline bool GetActiveGraphEventSource(BSTEventSource<BSTransformDeltaEvent>*& arOut) {
        BSTSmartPointer<BSAnimationGraphManager> spMgr;
        kGraphHolder.GetAnimationGraphManager(spMgr);
        uint32_t uiActive = spMgr ? spMgr->uiActiveGraph : 0;
        bool bFound = false;
        BSScrapArray<BSTEventSource<BSTransformDeltaEvent>*> kSources(2);
        if (spMgr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSTransformDeltaEvent> kFunc(&kSources, false);
            BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent(spMgr.pObj, kFunc);
        }
        if (uiActive < kSources.size) {
            arOut = kSources[uiActive];
            bFound = true;
        }
        return bFound;
    }
};

// src: PC_PDB_2019 0x140ebb890
void PlayerCharacter::SwitchBehaviorGraph()
{
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (!kGraphHolder.GetAnimationGraphManager(spgraphManager) || spgraphManager->uiGraphCount != 2) {
        return;
    }

    BSTEventSource<BSAnimationGraphEvent>* pAnimSrc = 0;
    if (GetActiveGraphEventSource(pAnimSrc)) {}

    BSTEventSource<BSMovementDataChangedEvent>* pMoveSrc = 0;
    if (GetActiveGraphEventSource(pMoveSrc)) {}

    BSTEventSource<BSTransformDeltaEvent>* pDeltaSrc = 0;
    if (GetActiveGraphEventSource(pDeltaSrc)) {}

    AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager(BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, spgraphManager);
    spgraphManager->SetActiveGraph((spgraphManager->uiActiveGraph - 1) & 1);

    if (pAnimSrc) {
        BSTEventSource_BSAnimationGraphEvent_UnregisterSink(pAnimSrc, BSTSingletonSDMBase_pinstanceS_ActorMediator);
    }
    if (pMoveSrc) {
        BSTEventSource_BSMovementDataChangedEvent_UnregisterSink(pMoveSrc, &kMoveSink);
    }
    if (pDeltaSrc) {
        BSTEventSource_BSTransformDeltaEvent_UnregisterSink(pDeltaSrc, &kDeltaSink);
    }

    SetIsFirstPersonActiveVarFunctor setVarFunctor(spgraphManager->uiActiveGraph == 1);
    AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor> visithkbGraphFunctor(setVarFunctor);
    BSAnimationGraphManager_ForEachAnimationGraph_SetIsFirstPersonActiveVarFunctor(spgraphManager.pObj, visithkbGraphFunctor);

    if (GetActiveGraphEventSource(pAnimSrc)) {
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(pAnimSrc, BSTSingletonSDMBase_pinstanceS_ActorMediator);
    }
    if (GetActiveGraphEventSource(pMoveSrc)) {
        BSTEventSource_BSMovementDataChangedEvent_RegisterSink(pMoveSrc, &kMoveSink);
    }

    bool bSync = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager->PlayerSwitchedBehaviorGraphs(*this);
    if (!bSync) {
        if (GetActiveGraphEventSource(pDeltaSrc)) {
            BSTEventSource_BSTransformDeltaEvent_RegisterSink(pDeltaSrc, &kDeltaSink);
        }
    }

    if ((!pSaveLoadGame || !pSaveLoadGame->IsX()) && !bSync) {
        BGSAnimationSystemUtils::InitializeActorInstant(*this, true);
    }

    ForceUpdateCachedMovementType();

    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0xC)) {
        if ((S101_PlayerCharacter & 1) == 0) {
            S101_PlayerCharacter |= 1;
            BSFixedString_ctor_char(&SnapHeadTrack, "SnapToLookAtTarget");
            atexit(atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack);
        }
        kGraphHolder.NotifyAnimationGraph(SnapHeadTrack);
    }

    kGraphHolder.NotifyAnimationGraph(FixedStrings_strSnapToDirectAtTarget);
}
}   // namespace ns_PlayerCharacter_SwitchBehaviorGraph
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
