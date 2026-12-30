// Functions of game/ai/combat/CombatBehaviorRangedGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "AITimer.h"
#include "BaseFormComponent.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBehaviorAttacker.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/BGSEquipIndex.h"
#include "BSFixedString.h"
#include "shared/BGSPreloadable.h"
#include "shared/BGSLocalizedStringDL.h"
#include "NiPointer.h"
#include "IMovementState.h"
#include "shared/HandleManager.h"
#include "shared/CombatState.h"
#include "shared/TESObjectWEAP.h"
#include "Actor.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatStaticBlackboard.h"
#include "BSPointerHandle.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSKeyword.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/CombatGroup.h"
#include "types/CombatInventory.h"
#include "types/CombatBlackboard.h"
#include "types/TESCombatStyle.h"
#include "shared/CombatViewController.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatAIFormulas.h"
#include "types/TBO_InstanceData.h"
#include "shared/CombatBehaviorStack.h"
#include "types/BGSMessageIcon.h"

// @f4 0x14088f6e0  game/ai/combat/CombatBehaviorRangedGun.cpp:318
namespace ns_CombatBehaviorContextGun_CheckAmmo {
class HandleManager;


// Only the members this function needs.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};



template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
struct CombatBehaviorThread;
struct CombatBehaviorController;
class CombatBehaviorTreeNode;

// Member names in the combat state and behavior layouts are inferred.
struct CombatController
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;
    uint32_t uiUnknown30; // meaning unknown
    uint32_t uiUnknown34; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    class CombatGroup* group;
    class CombatState* state;
    class CombatInventory* inventory;
    class CombatBlackboard* blackboard;
    CombatBehaviorController* behavior;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint32_t uiUnknown70; // meaning unknown
    uint32_t uiUnknown74; // meaning unknown
    uint32_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    float uiUnknown88; // meaning unknown
    float uiUnknown8C; // meaning unknown
    uint32_t uiUnknown90; // meaning unknown
    BSTArray<class CombatAimController*> aimControllers;
    class CombatAimController* aimController;
    uint64_t uiUnknownB8; // meaning unknown
    BSTArray<class CombatViewController*> viewControllers;
    class CombatViewController* viewController;
    BSTArray<class CombatArea*> areas;
    class CombatArea* area;
    BSTArray<class CombatTargetSelector*> selectors;
    NiPointer<class CombatTargetSelector> targetSelector;
    uint64_t uiUnknown120; // meaning unknown
    BSTArray<class CombatObject*> objects;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> behaviorTrees;
    uint32_t uiUnknown170; // meaning unknown
    Actor* pCachedAttacker;
};

struct CombatBehaviorController
{
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> resources;
    BSTArray<CombatBehaviorThread*> threads;
    BSTArray<CombatBehaviorThread*> queuedThreads;
    uint64_t uiUnknown60; // meaning unknown
    CombatController* pCombatController;
};

struct CombatContextEntry
{
    const CombatBehaviorTreeNode* node;
    unsigned int contextOffset;
};

struct CombatBehaviorContextStack
{
    char* buffer;
    uint64_t uiUnknown08; // meaning unknown
    uint32_t entryCapacity;
    union {
        CombatContextEntry* heapEntries;
        // The small-array allocator holds 256 bytes of node/offset pairs locally.
        CombatContextEntry localEntries[16];
    };
    uint32_t entryCount;
};

struct CombatBehaviorThread
{
    CombatBehaviorContextStack stack;
    uint32_t uiUnknown120; // meaning unknown
    CombatBehaviorContextStack* contextStack;
    uint32_t contextIndex;
    const CombatBehaviorTreeNode* currentNode;
    const CombatBehaviorTreeNode* previousNode;
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint32_t uiUnknown150; // meaning unknown
    uint32_t threadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class TESObject : public TESForm
{
};

class BGSTransform;
class DestructibleObjectData;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;       // +30 guess
    float fColorRemappingIndex;       // +38 guess
};



// Component names follow the weapon's vtables. Member names below are inferred.
class TESIcon : public BaseFormComponent { BSFixedString textureName; };
class TESEnchantableForm : public BaseFormComponent
{
    class EnchantmentItem* enchantment;
    unsigned short castingType, amount;
};
class BGSPickupPutdownSounds : public BaseFormComponent
{
    class BGSSoundDescriptorForm* pickup;
    class BGSSoundDescriptorForm* putdown;
};
class TESDescription : public BaseFormComponent
{
    uint32_t uiUnknown08; // meaning unknown
    uint32_t uiUnknown0C; // meaning unknown
    BGSLocalizedStringDL description;
};
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class TESAmmo;
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESIcon, public TESEnchantableForm, public BGSDestructibleObjectForm,
                      public BGSEquipType, public BGSPreloadable, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        // Each member is individually initialized by the InstanceData constructor.
        uint64_t uiUnknown10; // meaning unknown
        uint64_t uiUnknown18; // meaning unknown
        uint64_t uiUnknown20; // meaning unknown
        uint64_t uiUnknown28; // meaning unknown
        uint64_t uiUnknown30; // meaning unknown
        uint64_t uiUnknown38; // meaning unknown
        uint64_t uiUnknown40; // meaning unknown
        uint64_t uiUnknown48; // meaning unknown
        uint64_t uiUnknown50; // meaning unknown
        uint64_t uiUnknown58; // meaning unknown
        uint64_t uiUnknown60; // meaning unknown
        TESAmmo* pAmmo; // name inferred
    };
    InstanceData Data; // name inferred
};
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    typename T::InstanceData* pInstanceData;
};


class CombatProjectileAimController;
template <class T> class CombatBehaviorContext {};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    NiPointer<CombatProjectileAimController> spAimController;
    NiPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;

    bool CheckAmmo() const;
};

// src: PC_PDB_2019 0x14088f6e0
bool CombatBehaviorContextGun::CheckAmmo() const
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
        controller->pCachedAttacker, controller->hAttacker));
    TESAmmo* ammo = Weapon.pInstanceData ? Weapon.pInstanceData->pAmmo : Weapon.pObject->Data.pAmmo;
    return !ammo || spattacker.pObject->GetCurrentAmmoCount(EquipIndex) != 0;
}
}   // namespace ns_CombatBehaviorContextGun_CheckAmmo

// @f4 0x14088f9d0  game/ai/combat/CombatBehaviorRangedGun.cpp:358
namespace ns_CombatBehaviorContextGun_CheckAim {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};








class ActorState : public IMovementState {
public:
    // Bits 25-27 of the first flags word.
    unsigned int GetFlags1Bits25() const { return (uiFlags1 >> 25) & 7; }

    // Bits 11-13 of the second flags word.
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }
    // Bits 14-17 of the second flags word (written by SetGunState).
    unsigned int GetGunState() const { return (uiFlags2 >> 14) & 0xF; }

    unsigned int uiFlags1;    // +0x08
    unsigned int uiFlags2;    // +0x0c
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};


class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pCombatState;                // +0x048
    CombatInventory* pUnknown050;
    CombatBlackboard* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    TESCombatStyle* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    CombatAimController* pUnknown0B0;
    CombatAimController* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    CombatViewController* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    CombatArea* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    CombatTargetSelector* pUnknown118;
    CombatTargetSelector* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    CombatBehaviorThread* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void Ascend();

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    CombatBehaviorThread* pUnknown128;
    void* pUnknown130;
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

extern SettingT<GameSettingCollection> fCombatRangedGunBlindFireFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc;


class CombatProjectileAimController : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual bool CheckAim(float afArc);    // slot 10
};



class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
    bool CheckAim() const;

    AITimer TargetUpdateTimer;                                             // +0x00
    AITimer GunStateUpdateTimer;                                           // +0x08
    NiPointer<CombatProjectileAimController> spAimController;              // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;   // +0x18
    CombatProjectileAimController* pCurrentAimController;                  // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                              // +0x28
    BGSEquipIndex EquipIndex;                                              // +0x38
};

// src: PC_PDB_2019 0x14088f9d0
bool CombatBehaviorContextGun::CheckAim() const
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    float fArc;
    if (spattacker->GetFlags2Bits11() >= 2 && spattacker->GetFlags2Bits11() <= 5 &&
        !(spattacker->GetGunState() == 6 || spattacker->GetGunState() == 8)) {
        fArc = fCombatRangedGunBlindFireFiringArc.uValue.f;
    } else if (pCurrentAimController != spAimController) {
        fArc = fCombatRangedGunSuppressionFiringArc.uValue.f;
    } else {
        fArc = fCombatRangedGunProjectileFiringArc.uValue.f;
    }
    return pCurrentAimController ? pCurrentAimController->CheckAim(fArc) : true;
}
}   // namespace ns_CombatBehaviorContextGun_CheckAim

// @f4 0x14088feb0  game/ai/combat/CombatBehaviorRangedGun.cpp:447
namespace ns_CombatBehaviorContextGun_CalcBurstFireTime {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};


class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;   // 68
	BSPointerHandle<Actor> hTarget;     // 6C
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;             // 178
	Actor* pCachedTarget;               // 180

	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget);
	}
};

class CombatBehaviorController
{
public:
	uint8_t pad00[0x68];
	CombatController* pCombatController;  // 68
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatProjectileAimController;

class CombatAIFormulas
{
public:
	static float CalcRangedGunBurstFireTime(Actor* apAttacker, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
	static float CalcRangedGunSuppressionBurstFireTime(Actor* apAttacker, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

namespace BSRandom
{
	float Float(float afMin, float afMax);
}

// The shortest burst the suppression path keeps firing for.
extern const float fCombatRangedGunSuppressiveFireBurstTimeMin_uValue_str;


class CombatBehaviorContextGun
{
public:
	float CalcSuppressiveFireTime() const;
	float CalcBurstFireTime() const;

	AITimer TargetUpdateTimer;                                              // 00
	AITimer GunStateUpdateTimer;                                            // 08
	NiPointer<CombatProjectileAimController> spAimController;               // 10
	NiPointer<CombatProjectileAimController> spSuppressionAimController;    // 18
	CombatProjectileAimController* pCurrentAimController;                   // 20
	BGSObjectInstanceT<TESObjectWEAP> Weapon;                               // 28
	uint32_t EquipIndex;                                                    // 38
};

// src: PC_PDB_2019 0x14088feb0
float CombatBehaviorContextGun::CalcBurstFireTime() const
{
	CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
	CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
	float fBurstTime;
	if (pCurrentAimController != spAimController)
	{
		float fMinimumTime = fCombatRangedGunSuppressiveFireBurstTimeMin_uValue_str;
		float fRandom = BSRandom::Float(0.0f, 0.5f);
		float fSuppressionTime = CalcSuppressiveFireTime() + fRandom;
		fSuppressionTime = fSuppressionTime > fMinimumTime ? fSuppressionTime : fMinimumTime;
		fBurstTime = CombatAIFormulas::CalcRangedGunSuppressionBurstFireTime(spattacker.pObject, sptarget.pObject, Weapon);
		if (fBurstTime >= fSuppressionTime)
			fBurstTime = fSuppressionTime;
	}
	else
	{
		fBurstTime = CombatAIFormulas::CalcRangedGunBurstFireTime(spattacker.pObject, sptarget.pObject, Weapon);
	}
	return fBurstTime;
}
}   // namespace ns_CombatBehaviorContextGun_CalcBurstFireTime

// @f4 0x1408900d0  game/ai/combat/CombatBehaviorRangedGun.cpp:457
namespace ns_CombatBehaviorContextGun_CalcCooldownTime {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class Actor : public TESForm, public BSHandleRefObject
{
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class CombatProjectileAimController;

class CombatAIFormulas
{
public:
	static float CalcRangedGunCooldownTime(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};


class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	float CalcCooldownTime() const;

	AITimer TargetUpdateTimer;
	AITimer GunStateUpdateTimer;
	CombatProjectileAimController* spAimController;
	CombatProjectileAimController* spSuppressionAimController;
	CombatProjectileAimController* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x1408900d0
float CombatBehaviorContextGun::CalcCooldownTime() const
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	return CombatAIFormulas::CalcRangedGunCooldownTime(spattacker, Weapon);
}
}   // namespace ns_CombatBehaviorContextGun_CalcCooldownTime

// @f4 0x1408901b0  game/ai/combat/CombatBehaviorRangedGun.cpp:466
namespace ns_CombatBehaviorContextGun_CalcFireWaitTime {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class Actor : public TESForm, public BSHandleRefObject
{
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class CombatProjectileAimController;

class CombatAIFormulas
{
public:
	static float CalcRangedGunFireWaitTime(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
	static float CalcRangedGunSuppressionFireWaitTime(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};


class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	float CalcFireWaitTime() const;

	AITimer TargetUpdateTimer;
	AITimer GunStateUpdateTimer;
	CombatProjectileAimController* spAimController;
	CombatProjectileAimController* spSuppressionAimController;
	CombatProjectileAimController* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x1408901b0
float CombatBehaviorContextGun::CalcFireWaitTime() const
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (pCurrentAimController != spAimController)
		return CombatAIFormulas::CalcRangedGunSuppressionFireWaitTime(spattacker, Weapon);
	else
		return CombatAIFormulas::CalcRangedGunFireWaitTime(spattacker, Weapon);
}
}   // namespace ns_CombatBehaviorContextGun_CalcFireWaitTime

// @f4 0x140890320  game/ai/combat/CombatBehaviorRangedGun.cpp:483
namespace ns_CombatBehaviorContextGun_CalcSuppressiveFireTime {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class Actor : public TESForm, public BSHandleRefObject
{
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class CombatGroup
{
public:
	float GetTargetLastAttackTime(Actor* apTarget) const;
};

class AITimeStamp
{
public:
	float fTime;
};

extern float AITimer_fTimer;   // the current AI time
extern float fCombatRangedGunSuppressiveFireLastAttackedTime_uValue_str;
extern float fCombatRangedGunSuppressiveFireLastSeenTime_uValue_str;

class CombatState
{
public:
	uint8_t pad00[0x21];
	bool bTargetUnreachable21;
	uint8_t pad22[0x48 - 0x22];
	AITimeStamp kTimeStamp48;
};

struct CombatController
{
	uint8_t pad00[0x40];
	CombatGroup* pCombatGroup;
	CombatState* pCombatState;
	uint8_t pad50[0x68 - 0x50];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class CombatProjectileAimController;



class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	float CalcSuppressiveFireTime() const;

	AITimer TargetUpdateTimer;
	AITimer GunStateUpdateTimer;
	CombatProjectileAimController* spAimController;
	CombatProjectileAimController* spSuppressionAimController;
	CombatProjectileAimController* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x140890320
float CombatBehaviorContextGun::CalcSuppressiveFireTime() const
{
	CombatController* pController = CombatBehaviorController_pCurrentThread->pTree->pController;
	CombatState* pState = pController->pCombatState;
	float fTime;
	if (pState->bTargetUnreachable21)
	{
		float fDelay = fCombatRangedGunSuppressiveFireLastAttackedTime_uValue_str;
		Actor* pTarget = ActorSmartPtr<Actor>(pController->GetTarget());
		CombatGroup* pGroup = CombatBehaviorController_pCurrentThread->pTree->pController->pCombatGroup;
		fTime = fDelay - pGroup->GetTargetLastAttackTime(pTarget);
	}
	else
		fTime = 0.0f;
	AITimeStamp kStamp = pState->kTimeStamp48;
	float fRemaining = fCombatRangedGunSuppressiveFireLastSeenTime_uValue_str - (AITimer_fTimer - kStamp.fTime);
	if (!(fRemaining > fTime))
		fRemaining = fTime;
	return fRemaining > 0.0f ? fRemaining : 0.0f;
}
}   // namespace ns_CombatBehaviorContextGun_CalcSuppressiveFireTime

// @f4 0x140891690  game/ai/combat/CombatBehaviorRangedGun.cpp:851
namespace ns_CombatBehaviorGunReload_Enter {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class Actor : public TESForm, public BSHandleRefObject
{
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class ActionInput
{
public:
	struct Data
	{
		float fValue;
		Data(float afValue = 0.0f) : fValue(afValue) {}
	};
};

class CombatAnimation
{
public:
	enum ANIM { ANIM_RELOAD = 0x1a };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

class CombatBehaviorGunReload
{
public:
	void Enter();
};

// src: PC_PDB_2019 0x140891690
void CombatBehaviorGunReload::Enter()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (!CombatAnimation::Execute(spattacker, CombatAnimation::ANIM_RELOAD, ActionInput::Data()))
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorGunReload_Enter

// @f4 0x140891790  game/ai/combat/CombatBehaviorRangedGun.cpp:859
namespace ns_CombatBehaviorGunReload_Update {
class Actor;

template <uint32_t T_BITS, uint32_t T_GEN>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
    operator bool() const { return m_uiHandle != 0; }
};

template <class T, class T_HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public T_HANDLE
{
};

typedef BSPointerHandle<Actor> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;




class Actor : public TESObjectREFR
{
public:
    uint64_t m_unk110, m_unk118, m_unk120, m_unk128;
    uint32_t m_unk130;
    uint32_t m_uiWeaponStateFlags;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

struct HandleEntry
{
    uint32_t m_uiNextFreeEntry;
    uint32_t m_uiPad;
    BSHandleRefObject* m_pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class T_MANAGER>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(pEntry->m_pObject));
            uint32_t uiEntryMeta = pEntry->m_uiNextFreeEntry;
            if (((uiEntryMeta >> 26) & 1) == 0 ||
                (uiEntryMeta & 0x3e00000) != uiAge ||
                (static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};

struct CombatHandlePtrProxy
{
    Actor* m_pCached;
    ActorHandle m_hActor;

    CombatHandlePtrProxy(Actor* apCached, const ActorHandle& ahHandle)
        : m_pCached(apCached)
        , m_hActor(apCached ? BSUntypedPointerHandle_21_5_hNull : ahHandle)
    {
    }
};

class CombatHandlePtr
{
public:
    NiPointer<Actor> m_spActor;
    Actor* m_pActor;

    CombatHandlePtr(const CombatHandlePtrProxy& arProxy)
        : m_spActor(0)
    {
        if (arProxy.m_hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.m_hActor, m_spActor);
            m_pActor = m_spActor.m_pObject;
        }
        else
        {
            m_pActor = arProxy.m_pCached;
        }
    }

    Actor* const& GetPtr() const { return m_pActor; }
};

class CombatController
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58, m_unk60;
    ActorHandle m_hAttacker;
    uint32_t m_unk6c;
    uint64_t m_unk70, m_unk78, m_unk80, m_unk88;
    uint64_t m_unk90, m_unk98, m_unkA0, m_unkA8;
    uint64_t m_unkB0, m_unkB8, m_unkC0, m_unkC8;
    uint64_t m_unkD0, m_unkD8, m_unkE0, m_unkE8;
    uint64_t m_unkF0, m_unkF8, m_unk100, m_unk108;
    uint64_t m_unk110, m_unk118, m_unk120, m_unk128;
    uint64_t m_unk130, m_unk138, m_unk140, m_unk148;
    uint64_t m_unk150, m_unk158, m_unk160, m_unk168, m_unk170;
    Actor* m_pCachedAttacker;

    ActorHandle GetAttackerHandle() const { return m_hAttacker; }
    CombatHandlePtrProxy GetAttacker() const
    {
        return CombatHandlePtrProxy(m_pCachedAttacker, GetAttackerHandle());
    }
};

class CombatBehaviorController
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58, m_unk60;
    CombatController* m_pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80, m_unk88, m_unk90, m_unk98;
    uint64_t m_unkA0, m_unkA8, m_unkB0, m_unkB8;
    uint64_t m_unkC0, m_unkC8, m_unkD0, m_unkD8;
    uint64_t m_unkE0, m_unkE8, m_unkF0, m_unkF8;
    uint64_t m_unk100, m_unk108, m_unk110, m_unk118;
    uint64_t m_unk120, m_unk128, m_unk130, m_unk138;
    uint64_t m_unk140, m_unk148, m_unk150;
    CombatBehaviorController* m_pController;

    bool GetInitialUpdate() const;
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorGunReload
{
public:
    void Update();
};

// src: PC_PDB_2019 0x140891790
void CombatBehaviorGunReload::Update()
{
    CombatHandlePtr spattacker(CombatBehaviorController_pCurrentThread->m_pController->m_pCombatController->GetAttacker());

    if (!CombatBehaviorController_pCurrentThread->GetInitialUpdate())
    {
        if ((spattacker.GetPtr()->m_uiWeaponStateFlags & 0x3c000) != 0x10000)
        {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    }
}
}   // namespace ns_CombatBehaviorGunReload_Update

// @f4 0x140893df0  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextGun {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGun(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextGun(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGun(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextGun

// @f4 0x140893ea0  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorFunc1 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@
// @6B@
// at CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;


// The chance: an expression that calls a float function of a reference, given the attacker.
struct AttackerFunctionChanceExpression
{
	float (*m_function)(Actor*);         // 00
	CombatBehaviorAttacker m_attacker;  // 08
};

// The condition: a bool function of one float, called with the chance.
struct AttackerFunctionRandomCondition
{
	bool (*m_function)(float);                 // 00
	AttackerFunctionChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct AttackerFunctionRandomConditionalNode : CombatBehaviorTreeNode
{
	AttackerFunctionRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};

struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorFunc1(const char* apName, const AttackerFunctionChanceExpression* arChance, TreeBuilder* apNode)
{
	AttackerFunctionRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	AttackerFunctionRandomConditionalNode* node =
		static_cast<AttackerFunctionRandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(AttackerFunctionRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
		node->m_condition = condition;
		node->m_flag40 = true;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorFunc1

// @f4 0x140894160  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGun {

// A form plus the instance data that modifies it.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};




// The static blackboard members of one context type.
template <class Base>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t unk00[0x18];
    uint32_t uiSize;   // 0x18
};

typedef CombatBehaviorStaticBlackboardBase<class CombatBehaviorContextGun, CombatBehaviorContextBase> CombatBehaviorContextGunBase;

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Gun...>>::QInstance
CombatStaticBlackboardMemberArray<CombatBehaviorContextGunBase>* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun();

// The state a gun combat behaviour keeps.
class CombatProjectileAimController;
class CombatBehaviorContextGun : public CombatStaticBlackboard<CombatBehaviorContextGunBase> {
public:
    CombatBehaviorContextGun() :
        pUnk20(0), Weapon(0, 0), iEquipIndex(-1)
    {
    }

    struct Timer {
        Timer() : fStart(-FLT_MAX), fEnd(-FLT_MAX) {}
        float fStart;
        float fEnd;
    };
    Timer TimerA;                 // 0x00
    Timer TimerB;                 // 0x08
    struct Pair {
        Pair() : pFirst(0), pSecond(0) {}
        void* pFirst;
        void* pSecond;
    };
    Pair Targets;                 // 0x10
    CombatProjectileAimController* pUnk20;                 // 0x20
    BGSObjectInstance Weapon;     // 0x28
    int32_t iEquipIndex;          // 0x38
};

// A byte buffer of behaviour contexts, each with its static blackboard.
class CombatBehaviorStack {
public:
    // A context in the buffer, by position (the buffer may move).
    class ObjectPtr {
    public:
        ObjectPtr(const CombatBehaviorStack* stack, uint32_t position) : pStack(stack), uiPosition(position) {}

        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    template <class T>
    ObjectPtr Allocate();

    void CheckBuffer(uint32_t size);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <class T>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    uint32_t uiNewSize = ((((BSTSingletonImplicit_QInstance_CombatBehaviorContextGun()->uiSize + 3) & ~3u) + sizeof(T)) & ~3u) + uiSize;
    CheckBuffer(uiNewSize);
    uint32_t uiPosition = uiSize;
    uiSize = uiNewSize;
    ObjectPtr ptr(this, uiPosition);
    new (pBuffer + uiPosition) T;
    return ptr;
}

// src: PC_PDB_2019 0x140894160
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextGun>();
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGun

// @f4 0x140894420  game/ai/combat/CombatBehaviorStack.inl:74
struct QueuedCallback
{
    uint8_t unk00;

    QueuedCallback() { CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(); }

    QueuedCallback* CombatBehaviorEventSink_ctor_CombatBehaviorGunReload();
};

// One 4-byte record in the command buffer.
struct QueuedEntry
{
    uint8_t kind;
    QueuedCallback callback;
    uint16_t unk02;

    QueuedEntry() {}
};

struct CommandBuffer;

struct BufferPosition
{
    CommandBuffer* buffer;
    uint32_t offset;

    BufferPosition(CommandBuffer* owner, uint32_t start) : buffer(owner), offset(start) {}
};

struct CommandBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);

    BufferPosition CombatBehaviorStack_Allocate_CombatBehaviorGunReload();
};

// Appends one entry at the end of the buffer and returns where it was placed.
BufferPosition CommandBuffer::CombatBehaviorStack_Allocate_CombatBehaviorGunReload()
{
    uint32_t newSize = size + 4;
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferPosition position(this, size);
    size = newSize;
    new (data + position.offset) QueuedEntry();
    return position;
}

// @f4 0x140894640  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1_float_Actor_CombatBehaviorAttacker {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// src: RTTI; its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeNode_ctor_
{
public:
    CombatBehaviorTreeNode_ctor_();
    virtual ~CombatBehaviorTreeNode_ctor_();

    char pad08[0x28 - 0x8];
};

class CombatBehaviorTreeNode;

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode_ctor_
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate)
        : expression(expression), negate(negate)
    {
    }
    virtual ~CombatBehaviorTreeConditionalNode();

    static void* operator new(size_t size) { return Allocate(size); }

    Expression expression;   // 0x28
    bool negate;             // 0x40
};


class CombatBehaviorTree
{
public:
    class CombatBehaviorAttacker
    {
    };
    template <class Expression>
    static CombatBehaviorTreeNode* CreateConditionalNode(const Expression& arCondition, bool abFail);
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float),
    CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> > > >
    ChargingExpression;

// src: PC_PDB_2019 0x140894640
template <>
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode<ChargingExpression>(const ChargingExpression& arCondition, bool abFail)
{
    return (CombatBehaviorTreeNode*)new CombatBehaviorTreeConditionalNode<ChargingExpression>(arCondition, abFail);
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1_float_Actor_CombatBehaviorAttacker

// @f4 0x140896060  game/ai/combat/CombatDefs.h:148
namespace ns_CombatHandlePtrProxy_Actor_operator_arrow {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    T* operator->() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.
// src: PC_PDB_2019 0x140896060
template <class T>
T* CombatHandlePtrProxy<T>::operator->() const
{
    return CombatHandlePtr<T>(*this).pObject;
}

template class CombatHandlePtrProxy<Actor>;
}   // namespace ns_CombatHandlePtrProxy_Actor_operator_arrow

// @f4 0x1408960e0  game/ai/combat/CombatDefs.h:149
namespace ns_CombatHandlePtrProxy_Actor_operator_mul {

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    T& operator*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.
// src: PC_PDB_2019 0x1408960e0
template <class T>
T& CombatHandlePtrProxy<T>::operator*() const
{
    return *CombatHandlePtr<T>(*this).pObject;
}

template class CombatHandlePtrProxy<Actor>;
}   // namespace ns_CombatHandlePtrProxy_Actor_operator_mul

// @f4 0x1408970e0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Enter {
class CombatAimController;
class CombatBehaviorContextBase;
class CombatBehaviorContextGun;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);

private:
    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};


template <class Blackboard>
class CombatStaticBlackboardMemberArray
{
public:
    struct MemberList : BSTArrayHeapAllocator, BSTArrayBase {} Members;
    unsigned int uiMemberDataSize;
};



typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase> GunBlackboard;

struct ControllerRefs
{
    void Reset()
    {
        pPrimary = nullptr;
        pAlternate = nullptr;
    }

    CombatAimController* pPrimary;
    CombatAimController* pAlternate;
};

class CombatBehaviorContextBase : public CombatStaticBlackboard<GunBlackboard>
{
protected:
    CombatBehaviorContextBase();

    float fAimUpdateTime;
    float fAimUpdateInterval;
    float fGunStateUpdateTime;
    float fGunStateUpdateInterval;
    ControllerRefs Controllers;
};

inline CombatBehaviorContextBase::CombatBehaviorContextBase()
{
    // Q14: Initialize both controller references between the timer pairs.
    fAimUpdateTime = -FLT_MAX;
    fAimUpdateInterval = -FLT_MAX;
    Controllers.Reset();
    fGunStateUpdateTime = -FLT_MAX;
    fGunStateUpdateInterval = -FLT_MAX;
}

struct GunWeaponState
{
    GunWeaponState() : pActiveAimController(nullptr), Weapon(nullptr, nullptr), uiEquipIndex(UINT32_MAX)
    {
    }

    CombatAimController* pActiveAimController;
    BGSObjectInstance Weapon;
    unsigned int uiEquipIndex;
};

class CombatBehaviorContextGun : public CombatBehaviorContextBase
{
public:
    CombatBehaviorContextGun();
    void Update();

private:
    GunWeaponState WeaponState;
};

inline CombatBehaviorContextGun::CombatBehaviorContextGun()
{
}


template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

template <class T, size_t Count>
class BSTSmallArray
{
public:
    unsigned int uiCapacity;
    union
    {
        T* pHeap;
        __declspec(align(8)) unsigned char InlineStorage[sizeof(T) * Count];
    };
    BSTArrayBase Base;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiStackFrame)
            : pThread(apThread), uiStackFrame(auiStackFrame)
        {
        }

        CombatBehaviorThread* pThread;
        unsigned int uiStackFrame;
    };

    enum STATUS { kStopTraversal = 1 };

    void Descend(unsigned int auiChild);

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
};

template <class Context>
class CombatBehaviorTreeCreateContextNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1408970e0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Enter(CombatBehaviorThread* apThread) const
{
    typedef CombatStaticBlackboardMemberArray<GunBlackboard> Members;
    const unsigned int memberSize = BSTSingletonImplicit<Members>::QInstance().uiMemberDataSize;
    const unsigned int alignedMemberSize = (memberSize + 3) & ~3u;
    const unsigned int contextSize = (sizeof(CombatBehaviorContextGun) + alignedMemberSize) & ~3u;

    CombatBehaviorStack& stack = apThread->Stack;
    unsigned int end = stack.uiSize + contextSize;
    stack.CheckBuffer(end);
    const unsigned int contextOffset = stack.uiSize;
    stack.uiSize = end;
    new (stack.pBuffer + contextOffset) CombatBehaviorContextGun;

    end = stack.uiSize + sizeof(CombatBehaviorThread::ObjectPtr);
    stack.CheckBuffer(end);
    unsigned char* previous = stack.pBuffer + stack.uiSize;
    stack.uiSize = end;
    memcpy(previous, &apThread->ContextPtr, sizeof(apThread->ContextPtr));
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->StackFrameArray.Base.size - 1);

    reinterpret_cast<CombatBehaviorContextGun*>(stack.pBuffer + contextOffset)->Update();
    if (apThread->eStatus != CombatBehaviorThread::kStopTraversal)
        apThread->Descend(0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Enter

// @f4 0x140898720  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_LoadGame {
class TESForm;
class TBO_InstanceData;
class BGSLoadFormBuffer;

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}

        template <class T> T* Get() const { return pStack ? (T*)(pStack->pDataBuffer + uiOffset) : 0; }

        CombatBehaviorStack* pStack;
        uint32_t uiOffset;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T> ObjectPtr Allocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        uiObjectSize = (uiObjectSize + 3) & ~3u;
        uint32_t uiNewSize = uiSize + uiObjectSize;
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        new (pDataBuffer + kResult.uiOffset) T();
        return kResult;
    }

    template <class T> void Push(const T& aValue)
    {
        uint32_t uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        T* p = kResult.Get<T>();
        *p = aValue;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    uint8_t pad00[0x108];
    uint32_t uiSize;
    uint32_t pad10c;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiIndex) : pStack(apStack), uiIndex(auiIndex) {}

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStack Stack;
    CombatBehaviorStackFrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint32_t pad124;
    ObjectPtr ContextPtr; // +0x128
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase
{
};

template <class T, class B>
class CombatBehaviorStaticBlackboardBase : public B
{
};

template <class B>
class CombatStaticBlackboardMemberArray
{
public:
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class B>
class CombatStaticBlackboard : public B
{
public:
    CombatStaticBlackboard();

    static uint32_t GetBlackboardSize() { return BSTSingletonImplicit<CombatStaticBlackboardMemberArray<B> >::QInstance().uiSize; }
};

struct SingletonArray
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray* GetSingletonArray();

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};

class TESObjectWEAP;
class CombatProjectileAimController;

struct AITimer
{
    AITimer() : fStart(-3.402823466e+38F), fEnd(-3.402823466e+38F) {}
    float fStart;
    float fEnd;
};

struct BGSEquipIndex
{
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}
    uint32_t uiIndex;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    T* pPtr;
};

class CombatBehaviorContextGun : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextGun() : pCurrentAimController(0) {}

    static uint32_t GetStackSize() { return ((GetSingletonArray()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextGun); }

    void LoadGame(BGSLoadFormBuffer* apBuffer);

    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    BSTSmartPointer<CombatProjectileAimController> spAimController;
    BSTSmartPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    CombatBehaviorStack::ObjectPtr kObject = apThread->Stack.Allocate<T>();
    kObject.Get<T>()->LoadGame(apLoadGameBuffer);
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(&apThread->Stack, apThread->StackFrameArray.uiSize - 1);
}

// src: PC_PDB_2019 0x140898720
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>;
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_LoadGame

// @f4 0x140898a90  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunReloadBehindCover {
// addr: 0x140898a90
// src: public symbol name, PC_PDB_2019 0x140898a90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::LoadGame

class LocalBGSLoadGameBuffer;
class CombatBehaviorStack;

class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRef()
    {
        long lDecremented = _InterlockedDecrement(&m_uiRefCount);
        if (lDecremented == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// CombatBehaviorStack::CheckBuffer
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* apStack, uint32_t auiSize);
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::CombatBehaviorEventSink
void CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(void* apSink);
// CombatObjectT<CombatObject,...>::Load
CombatObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LocalBGSLoadGameBuffer* apBuffer);
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, uint32_t auiSize, uint32_t auiElementSize);

class CombatObjectPointer
{
public:
    CombatObjectPointer() : pObject(0) {}

    CombatObjectPointer& operator=(CombatObject* apObject)
    {
        CombatObject* old = pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    CombatObject* pObject;
};


extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class LocalCombatBehaviorEventSink
{
public:
    LocalCombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(this); }

    uint8_t unk00;
};

class LocalCombatBehaviorGunReloadBehindCover
{
public:
    LocalCombatBehaviorGunReloadBehindCover()
    {
        kPosition.x = NiPoint3_ZERO;
        kPosition.y = NiPoint3_ZERO_y;
        kPosition.z = NiPoint3_ZERO_z;
    }

    uint8_t unk00;
    LocalCombatBehaviorEventSink kEventSink;
    CombatObjectPointer spTarget;
    NiPoint3 kPosition;
    uint32_t unk1c;
};

class CombatBehaviorStack
{
public:
    char* Allocate(uint32_t auiSize)
    {
        uint32_t uiNewSize = uiSize + auiSize;
        CombatBehaviorStack_CheckBuffer(this, uiNewSize);
        uint32_t uiOffset = uiSize;
        uiSize = uiNewSize;
        return pBuffer + uiOffset;
    }

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack kStack;
    uint8_t unk10[0x110];
    uint32_t uiCurrent;
};

class LocalCombatBehaviorTreeNodeObjectBase
{
public:
    void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunReloadBehindCover(CombatBehaviorThread* apThread, LocalBGSLoadGameBuffer* apLoadGameBuffer);
};

// Pushes a fresh node object onto the thread stack, then restores its target and position from the save.
void LocalCombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunReloadBehindCover(CombatBehaviorThread* apThread, LocalBGSLoadGameBuffer* apLoadGameBuffer)
{
    new (apThread->kStack.Allocate(sizeof(LocalCombatBehaviorGunReloadBehindCover))) LocalCombatBehaviorGunReloadBehindCover;
    LocalCombatBehaviorGunReloadBehindCover* pData = reinterpret_cast<LocalCombatBehaviorGunReloadBehindCover*>(apThread->kStack.pBuffer + apThread->uiCurrent);
    pData->spTarget = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->kPosition, sizeof(NiPoint3), sizeof(float));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunReloadBehindCover
