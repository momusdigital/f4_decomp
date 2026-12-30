// Functions of game/interface/menus/FavoritesMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include "BSFixedString.h"
#include <intrin.h>
#include <memory>
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/PipboyValue.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BGSEquipIndex.h"
#include "TESObjectREFR.h"
#include "shared/NiColor.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "shared/BSGFxDisplayObject.h"
#include "shared/NiColorA.h"
#include "shared/UIShaderColors.h"
#include "types/BGSEquipSlot.h"
#include "types/TBO_InstanceData.h"
#include "types/BSCloneReserver.h"
#include "types/BGSConstructibleObject.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/BSInputDeviceManager.h"
#include "types/BSGFxFunctionBase.h"
#include "types/IUIMessageData.h"
#include "types/BSUIMessageData.h"

// @f4 0x14126f6c0  game/interface/menus/FavoritesMenu.cpp:91
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FavoritesManager_ShouldHandleEvent {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14126f6c0 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class ButtonEvent;
class InputEvent;
struct QuickContainerStateEvent;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString and its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// The symbol information lists no equality operator for this class; the comparison the game
// makes is on the interned entry pointers, written here as a free inline operator.
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class BSFixedStringCS and its member)
class BSFixedStringCS
{
public:
    BSFixedStringCS();
    ~BSFixedStringCS();

    BSStringPool::Entry* pData;
};

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204b250
    const BSFixedString& QFavoritesMenu();
}

namespace UserEvents
{
    // src: PC_PDB_2019 0x141275d90
    const BSFixedString& QQuickkeys();
    // src: PC_PDB_2019 0x141275d30
    const BSFixedString& QQuickkeyUp();
    // src: PC_PDB_2019 0x141275c10
    const BSFixedString& QQuickkeyDown();
    // src: PC_PDB_2019 0x141275c70
    const BSFixedString& QQuickkeyLeft();
    // src: PC_PDB_2019 0x141275cd0
    const BSFixedString& QQuickkeyRight();
}

namespace Workshop
{
    // src: PC_PDB_2019 0x1401ef270
    bool QEnabled();
}

// src: PDB 1.10.155 (enumeration ACTOR_LIFE_STATE)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// src: PDB 1.10.155 (class ActorState: the state fields)
class ActorState
{
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};


// src: PDB 1.10.155 (class, the first base; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

// src: PDB 1.10.155 (class, bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PDB 1.10.155 (class PlayerCharacter: its base Actor)
class PlayerCharacter : public Actor
{
};

// src: PDB 1.10.155 (class template BSUntypedPointerHandle: its member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: its base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (class InventoryItemDisplayData: the first member; the size, 0x18)
class InventoryItemDisplayData
{
public:
    BSFixedStringCS ItemName;

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the destructor)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: the two counts' bit fields, the buffer
// union, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, QAllocSize and
// QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: its base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (enumeration QuickContainerMode; no enumerator is used here)
enum QuickContainerMode
{
    LOOT = 0,
    TEAMMATE = 1,
    POWER_ARMOR = 2,
    TURRET = 3,
    WORKSHOP = 4,
    CRAFTING = 5,
    STEALING = 6,
    STEALING_POWER_ARMOR = 7
};

// src: PC_PDB_2019 0x140a8f960 (the copy constructor); src: PDB 1.10.155 (struct, members)
struct QuickContainerStateData
{
    QuickContainerStateData(const QuickContainerStateData& arOther);

    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;              // 00
    BSPointerHandle<TESObjectREFR> hContainerRef;                      // 88
    BSPointerHandle<TESObjectREFR> hInventoryRef;                      // 8c
    BSFixedStringCS AButtonText;                                       // 90
    BSFixedString ContainerName;                                       // 98
    BSFixedStringCS PerkButtonText;                                    // a0
    int SelectedClipIndex;                                             // a8
    QuickContainerMode eMode;                                          // ac
    bool PerkButtonEnabled;                                            // b0
    bool IsNewContainer;                                               // b1
    bool AddedDroppedItems;                                            // b2
    bool IsLocked;                                                     // b3
    bool ButtonAEnabled;                                               // b4
    bool ButtonXEnabled;                                               // b5
    bool RefreshContainerSize;                                         // b6
    bool ContainerActivated;                                           // b7
};

// src: PDB 1.10.155 (class template BSTOptional: aligned buffer, hasValue and members)
template <class TOptVal>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            Create(arOther.QValue());
        }
    }
    ~BSTOptional()
    {
        if (hasValue)
        {
            DestructValue();
        }
    }

    void ClearValue() { DestructValue(); }
    TOptVal& QValue() { return *static_cast<TOptVal*>(QBuffer()); }
    const TOptVal& QValue() const { return *static_cast<const TOptVal*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

    void Create(const TOptVal& arValue)
    {
        new (QBuffer()) TOptVal(arValue);
        OnCreated();
    }
    void DestructValue()
    {
        QValue().~TOptVal();
        OnDestructed();
    }
    const void* QBuffer() const { return &AlignedBuffer; }
    void* QBuffer() { return &AlignedBuffer; }
    void OnCreated() { hasValue = true; }
    void OnDestructed() { hasValue = false; }

    typename std::aligned_storage<sizeof(TOptVal), std::alignment_of<TOptVal>::value>::type AlignedBuffer;
    bool hasValue;
};

// src: PDB 1.10.155 (class template BSTValueEventSink over the kit's BSTEventSink, with
// BSTEventValueData, CopyEventData and DataLock)
template <class TEvent>
class BSTValueEventSink : public BSTEventSink<TEvent>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<QuickContainerStateData> OptionalValue;
        bool EventReceived;
    };

    // src: PDB 1.10.155 (BSTEventValueData CopyEventData(void) const); the game inlines it into its
    // callers.
    BSTEventValueData CopyEventData() const
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return EventDataStruct;
    }

    BSTEventValueData EventDataStruct;
    mutable BSSpinLock DataLock;
};

// src: PDB 1.10.155 (class template, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class UI: the member at 0x1e0, QMenuModeCount and GetMenuOpen)
class UI
{
public:
    unsigned int QMenuModeCount() const { return uiMenuMode; }
    bool GetMenuOpen(const BSFixedString& arMenuName);

    uint8_t unknown000[0x1e0];
    unsigned int uiMenuMode;  // 1e0
    uint8_t unknown1e4[0x6c];
};

// src: PC_PDB_2019 0x141b20d70 (OtherEventEnabled); src: PDB 1.10.155 (class)
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const;
};

// src: PC_PDB_2019 0x140f42a90 (QAllowChangePOV); src: PDB 1.10.155 (class)
class PlayerControls
{
public:
    bool QAllowChangePOV() const;
};

// src: PC_PDB_2019 0x14124e7f0 (QCameraEquals); src: PDB 1.10.155 (class, QCameraEquals; its
// private access and this function's call imply the friend line below)
class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int auiState) const;

    friend class FavoritesManager;
};

// src: PDB 1.10.155 (class InputEvent: virtual slots 0 to 2)
class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (class BSInputEventReceiver: virtual slot 0; the size, 0x10)
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent) = 0;

    unsigned int uiCurrInputTimeCount;  // 08
    uint8_t unknown00c[0x4];
};

// src: PDB 1.10.155 (class BSInputEventUser: virtual slots 0 to 2; the member at 0x08; the size,
// 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool InputEventHandlingEnabled;     // 08
    uint8_t unknown009[0x7];
};

// src: PDB 1.10.155 (class BSInputEventSingleUser: bases)
class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser
{
};

// src: PDB 1.10.155 (class FavoritesManager: base and the members at their offsets; the
// intermediate bases and untouched members are one gap)
class FavoritesManager : public BSInputEventSingleUser
{
public:
    // src: PDB 1.10.155 (enumeration FAVORITE_SLOT)
    enum FAVORITE_SLOT
    {
        FS_LEFT_3 = 0,
        FS_LEFT_2 = 1,
        FS_LEFT_1 = 2,
        FS_RIGHT_1 = 3,
        FS_RIGHT_2 = 4,
        FS_RIGHT_3 = 5,
        FS_UP_3 = 6,
        FS_UP_2 = 7,
        FS_UP_1 = 8,
        FS_DOWN_1 = 9,
        FS_DOWN_2 = 10,
        FS_DOWN_3 = 11,
        FS_COUNT = 12
    };

    virtual bool ShouldHandleEvent(const InputEvent* apEvent);

private:
    FAVORITE_SLOT GetQuickkeyIndexFromString(const BSFixedString&);

public:
    uint8_t unknown020[0x1d0];
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;  // 1f0
    uint8_t unknown2c8[0x8];
};

// The singletons' instance pointers, each read at its use through its placeholder: the
// zero-initialised static pinstanceS of each singleton base (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                      // UI's pinstanceS (src: PDB 1.10.155)
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;    // BSInputEnableManager's pinstanceS (src: PDB 1.10.155)
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;         // PlayerControls's pinstanceS (src: PDB 1.10.155)
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;           // PlayerCamera's pinstanceS (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;  // the player (pPlayer, src: PDB 1.10.155)

bool FavoritesManager::ShouldHandleEvent(const InputEvent* apEvent)
{
    UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    const bool bCanHandleEvent = !(pUI->QMenuModeCount() > 0) &&
        !pUI->GetMenuOpen(InterfaceStrings::QFavoritesMenu()) &&
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->OtherEventEnabled(0x20) && BSTSingletonSDMBase_pinstanceS_PlayerControls->QAllowChangePOV() &&
        !BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0xc);
    const bool bPlayerDyingOrDead = pPlayer_2 &&
        (pPlayer_2->GetLifeState() == ACTOR_LIFE_STATE_DYING ||
         pPlayer_2->GetLifeState() == ACTOR_LIFE_STATE_DEAD);
    const bool bWorkshopEnabled = Workshop::QEnabled();
    bool bHasQuickContainerEvent = false;
    {
        BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData quickContainerEvent =
            QuickContainerMode.CopyEventData();
        bHasQuickContainerEvent = quickContainerEvent.OptionalValue.QHasValue();
    }

    return bCanHandleEvent && !bPlayerDyingOrDead && !bWorkshopEnabled && !bHasQuickContainerEvent &&
        (apEvent->QUserEvent() == UserEvents::QQuickkeys() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyUp() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyDown() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyLeft() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyRight() ||
         GetQuickkeyIndexFromString(apEvent->QUserEvent()) != FS_COUNT);
}
}   // namespace ns_FavoritesManager_ShouldHandleEvent
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14126fcb0  game/interface/menus/FavoritesMenu.cpp:173
namespace ns_FavoritesManager_UseQuickkeyItem {
class ActorValueInfo;
class Actor;


class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

public:
    enum FormType { kWeapon = 0x2b };
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class TESObjectWEAP : public TESBoundObject {
    unsigned char WeaponState[0x2cf - 0x20];

public:
    enum WeaponType { kGun = 7, kLauncher = 9 };
    unsigned char weaponType;
};


template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyArray : public PipboyValue {
public:
    const PipboyValue* operator[](unsigned int index) const { return pValues[index]; }

private:
    PipboyValue** pValues;
};

class PipboyObject : public PipboyValue {
public:
    template <class T> const T* GetMember(const BSFixedString& name) const;
    template <class T> const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};


class AIProcess {
public:
    void Update3dModel(Actor* actor, bool force);
};

class Actor {
    unsigned char ActorState[0x300];

public:
    AIProcess* currentProcess;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex index);
};

class PlayerCharacter : public Actor {
    unsigned char PlayerState[0xd88 - 0x308];

public:
    class ScopedInventoryChangeMessageContext {
        bool suppressChangeMessages;
        bool suppressEquipMessages;

    public:
        ScopedInventoryChangeMessageContext(bool suppressChangeMessages, bool suppressEquipMessages);
        ~ScopedInventoryChangeMessageContext();
    };

    int queuedWeaponAmmo;
    void SetStimpakTarget(const ActorValueInfo* target);
};

namespace InventoryInterface {
class Handle {
    unsigned int id;

public:
    explicit Handle(const unsigned int& id);
    ~Handle();
};
}

extern "C" InventoryInterface::Handle* InventoryInterface_Handle_ctor_uint(InventoryInterface::Handle* handle, const unsigned int& id);
inline InventoryInterface::Handle::Handle(const unsigned int& id) { InventoryInterface_Handle_ctor_uint(this, id); }

class BGSInventoryInterface {
public:
    TESBoundObject* GetObjectA(const unsigned int& handleID) const;
};

class ActorEquipManager {
public:
    bool ToggleEquipItem(Actor* actor, const InventoryInterface::Handle& handle, unsigned int stackIndex,
                         const BGSEquipSlot* slot, bool queue, bool force);
};

extern "C" unsigned int GetCurrentWeaponQuickkey();
extern "C" const BGSEquipIndex BGSEquipIndex_DEFAULT;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern "C" ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern "C" TESBoundObject* SuperStimpakObject_pForm;
extern "C" TESBoundObject* StimpakObject_pForm;
extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC;

class FavoritesManager {
    enum { kQuickkeyCount = 12 };

    class QuickkeyAmmoArray {
        uint32_t capacity;
        union {
            int inlineData[kQuickkeyCount];
            int* heapData;
        };

    public:
        int& operator[](unsigned int index) { return (capacity >> 31 ? inlineData : heapData)[index]; }
    };

    unsigned char FavoritesState[0x1b0];
    QuickkeyAmmoArray QuickkeyAmmo;
    unsigned char QuickkeyState[0x2c8 - 0x1b0 - sizeof(QuickkeyAmmoArray)];
    bool allowStimpak;

    const PipboyObject* GetQuickkeyInvEntry(int index);

public:
    bool UseQuickkeyItem(int index);
};

// src: PC_PDB_2019 0x14126fcb0
bool FavoritesManager::UseQuickkeyItem(int aQuickkeyIndex) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const PipboyObject* entry = GetQuickkeyInvEntry(aQuickkeyIndex);
    bool equipped = false;
    if (entry) {
        const unsigned int currentQuickkey = GetCurrentWeaponQuickkey();
        if (currentQuickkey <= kQuickkeyCount - 1) {
            const unsigned int ammo = pPlayer_2->GetCurrentAmmoCount(BGSEquipIndex_DEFAULT);
            QuickkeyAmmo[currentQuickkey] = static_cast<int>(ammo);
        }

        const unsigned int handleID = entry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->Value;
        const PipboyArray* stacks = entry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        const unsigned int stackIndex = static_cast<const PipboyPrimitiveValue<unsigned int>*>((*stacks)[0])->Value;
        const TESBoundObject* object = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(handleID);
        const bool isStimpak = object == SuperStimpakObject_pForm || object == StimpakObject_pForm;
        if (!allowStimpak) {
            if (isStimpak)
                goto done;
        } else if (isStimpak) {
            pPlayer_2->SetStimpakTarget(nullptr);
        }

        if (object && object->formType == TESForm::kWeapon) {
            const TESObjectWEAP* weapon = static_cast<const TESObjectWEAP*>(object);
            if ((weapon->weaponType == TESObjectWEAP::kGun || weapon->weaponType == TESObjectWEAP::kLauncher) &&
                QuickkeyAmmo[aQuickkeyIndex] >= 0) {
                pPlayer_2->queuedWeaponAmmo = QuickkeyAmmo[aQuickkeyIndex];
                QuickkeyAmmo[aQuickkeyIndex] = -1;
            }
        }
        {
            const InventoryInterface::Handle handle(handleID);
            equipped = BSTSingletonSDMBase_pinstanceS_ActorEquipManager->ToggleEquipItem(pPlayer_2, handle, stackIndex, nullptr, false, false);
        }
        PlayerCharacter* player = pPlayer_2;
        if (AIProcess* process = player->currentProcess)
            process->Update3dModel(player, true);
    }
done:
    return equipped;
}
}   // namespace ns_FavoritesManager_UseQuickkeyItem

// @f4 0x141270140  game/interface/menus/FavoritesMenu.cpp:830
namespace ns_FavoritesManager_QueueBufferedGeometry {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

template <class T> class NiPointer {
public:
  NiPointer &operator=(T *apObject) {
    T *old = m_pObject;
    if (old != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      m_pObject = apObject;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils


class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class TESBoundObject {
public:
  char formHeader[26];
  unsigned char formType;
  char formData[229];
  BGSPreloadable preloadable;
};


template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};

class PipboyArray : public PipboyValue {
public:
  BSTArray<PipboyValue *> Elements;
};

class PipboyObject : public PipboyValue {
public:
  template <class T> const PipboyPrimitiveValue<T> *GetPrimitiveMember(const BSFixedString &arName) const;
  template <class T> const T *GetMember(const BSFixedString &arName) const;
};

class BGSInventoryInterface {
public:
  TESBoundObject *GetObjectA(const unsigned &arHandleID) const;
};

class TESObjectREFR {
public:
  TBO_InstanceData *GetInventoryItemInstanceData(TESBoundObject *apObject, unsigned auiStackID) const;
};

extern void DeferredDeleter_Add_QueuedFile(const NiPointer<BSCloneReserver> &aspCloneReserver);  // DeferredDeleter::Add

extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString PipboyInventoryData_StackIDKeySC;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESObjectREFR *pPlayer_2;

class FavoritesManager {
  char favoriteState[240];
  NiPointer<QueuedFile> spBufferedFavGeometryA[12];

  const PipboyObject *GetQuickkeyInvEntry(int aQuickkeyIndex);

public:
  void QueueBufferedGeometry(int aStoredSlot);
};

// src: PC_PDB_2019 0x141270140
void FavoritesManager::QueueBufferedGeometry(int aStoredSlot) {
  if (static_cast<unsigned>(aStoredSlot) > 11)
    return;
  const PipboyObject *entry = GetQuickkeyInvEntry(aStoredSlot);
  if (spBufferedFavGeometryA[aStoredSlot]) {
    DeferredDeleter_Add_QueuedFile(reinterpret_cast<const NiPointer<BSCloneReserver> &>(spBufferedFavGeometryA[aStoredSlot]));
    spBufferedFavGeometryA[aStoredSlot] = 0;
  }
  if (entry) {
    unsigned handleID = entry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->value;
    const PipboyArray *stackIDs = entry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    unsigned stackID = static_cast<const PipboyPrimitiveValue<unsigned int> *>(stackIDs->Elements[0])->value;
    TESBoundObject *object = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(handleID);
    if (object && object->formType == 43) {
      TBO_InstanceData *instance = pPlayer_2->GetInventoryItemInstanceData(object, stackID);
      spBufferedFavGeometryA[aStoredSlot] = new QueuedFile(IO_TASK_PRIORITY_DEFAULT, 0, true);
      BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(
          IO_TASK_PRIORITY_DEFAULT, spBufferedFavGeometryA[aStoredSlot]);
      object->preloadable.QueueModelsImpl(queued, IO_TASK_PRIORITY_DEFAULT, spBufferedFavGeometryA[aStoredSlot],
                                          instance);
    }
  }
}
}   // namespace ns_FavoritesManager_QueueBufferedGeometry

// @f4 0x141270f30  game/interface/menus/FavoritesMenu.cpp:567
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FavoritesManager_Revert {
// src: PC_PDB_2019 0x141270f30 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class TESBoundObject;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the constructible-object set, the static member that does nothing; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BSTSetKeyValuePolicy(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the favorited-components map, the static member that does nothing; no map name)
    static void BSTScatterTableKernel_NoOpFunctor_FavoritesMenu(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and Clear)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// The favorite mods set's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_BGSConstructibleObject_BSTSetKeyValuePolicy,
              abFreeMemory);
}

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and Clear)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// The favorited components map's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<const TESBoundObject*>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<const TESBoundObject*>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::BSTScatterTableKernel_NoOpFunctor_FavoritesMenu,
              abFreeMemory);
}

// src: PDB 1.10.155 (the virtual destructor; the count at 0x30)
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (!uiCount)
            delete this;
    }

private:
    uint8_t unknown008[0x28];
    int iRefCount; // 30
    uint8_t unknown034[0xc];
};

// src: PDB 1.10.155 (base, the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion, the dereference, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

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

namespace DeferredDeleter
{
    // src: PDB 1.10.155 (DeferredDeleter::Add, the NiPointer<QueuedFile> overload: its name and its parameter's type, the PDB gives no parameter name; no map name)
    void DeferredDeleter_Add_QueuedFile(const NiPointer<QueuedFile>&);
}

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the base, the protected constructor the array uses, the
// destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size); }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: the two counts' bit fields, the buffer union, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, QAllocSize and QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: its base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (class FavoritesManager: the members at their offsets)
class FavoritesManager
{
public:
    void Revert(BGSLoadGameBuffer*);

    uint8_t unknown000[0x90];
    TESBoundObject* StoredFavTypes[12];                                  // 90
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];                    // f0
    BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy> FavoriteModsA; // 150
    BSTHashMap<const TESBoundObject*, unsigned int, BSTDefaultScatterTable> FavoritedComponents; // 180
    BSTSmallArray<int, 12> WeaponLoadedAmmo;                             // 1b0
};

void FavoritesManager::Revert(BGSLoadGameBuffer*)
{
    FavoriteModsA.Clear(false);
    FavoritedComponents.Clear(false);
    memset(StoredFavTypes, 0, sizeof(StoredFavTypes));
    for (unsigned int uiIndex = 0; uiIndex < 12; ++uiIndex)
    {
        DeferredDeleter::DeferredDeleter_Add_QueuedFile(spBufferedFavGeometryA[uiIndex]);
        spBufferedFavGeometryA[uiIndex] = 0;
    }
    for (BSTArrayIterator<int> iter = WeaponLoadedAmmo.begin(), iterEnd = WeaponLoadedAmmo.end(); iter != iterEnd; ++iter)
        *iter = -1;
}
}   // namespace ns_FavoritesManager_Revert
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1412710d0  game/interface/menus/FavoritesMenu.cpp:584
namespace ns_FavoritesManager_FinishLoadGame {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class PlayerCharacter
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

extern PlayerCharacter* pPlayer_2;   // the player

TESContainer* TESObjectREFR_HasContainer(PlayerCharacter* apRef);   // TESObjectREFR::HasContainer

class FavoritesManager;

// The lambda in FavoritesMenu.cpp that restores the quick keys of one item: what it captures, in order.
class lambda_917479537c31b15b443b66a1869088ef
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return FavoritesMenu_lambda_91747953_operator_call(arItem); }
    BSContainer::ForEachResult FavoritesMenu_lambda_91747953_operator_call(const BGSInventoryItem& arItem) const;   // operator(), out of line

    unsigned int& ruiQuickkeyFoundBitfield;
    FavoritesManager* pThis;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    lambda_917479537c31b15b443b66a1869088ef& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_11cf885d(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (FavoritesManager, 720 bytes)
class FavoritesManager
{
public:
    void FinishLoadGame(BGSLoadGameBuffer* apBuffer);
};

// After a load, re-checks the quick keys against the player's inventory.
// src: PC_PDB_2019 0x1412710d0
void FavoritesManager::FinishLoadGame(BGSLoadGameBuffer*)
{
    unsigned int quickkeyFoundBitfield = 0;
    lambda_917479537c31b15b443b66a1869088ef func = { quickkeyFoundBitfield, this };
    PlayerCharacter* pPlayer = pPlayer_2;
    BGSInventoryList* pList = pPlayer->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pPlayer);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_lambda_11cf885d(pContainer, kVisitor);
        }
    }
}
}   // namespace ns_FavoritesManager_FinishLoadGame

// @f4 0x1412711c0  game/interface/menus/FavoritesMenu.cpp:822
namespace ns_FavoritesManager_PreloadFavoritesGeometry {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  void assign(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils
typedef BSAutoQueuedResourceCollection<
    AnimationSystemUtils::TESModelAndAnimationHandles>
    ModelCollection;
class FavoritesManager;
class BGSInventoryInterface;
struct ModelPart;
struct ModelMethods {
  void *operations[7];
  void (*queue)(ModelPart *, ModelCollection &, unsigned, QueuedFile *,
                TBO_InstanceData *);
};
struct ModelPart {
  ModelMethods *methods;
};
class TESBoundObject {
public:
  char formHeader[26];
  unsigned char type;
  char formData[229];
  ModelPart model;
};
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
void BSCRC32_GenerateCRC_uint64(unsigned &, const char *, unsigned);
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct PipboyArray : PipboyValue {
  BSTArray<PipboyValue *> Elements;
};
extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString PipboyInventoryData_StackIDKeySC;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESObjectREFR *pPlayer_2;
extern const PipboyObject *FavoritesManager_GetQuickkeyInvEntry(FavoritesManager *, int);
extern void DeferredDeleter_Add_QueuedFile(void *);
extern TESBoundObject *BGSInventoryInterface_GetObjectA(const BGSInventoryInterface *,
                                     const unsigned &);
extern TBO_InstanceData *TESObjectREFR_GetInventoryItemInstanceData(const TESObjectREFR *, TESBoundObject *,
                                       unsigned);
class FavoritesManager {
  char favoriteState[240];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>
      spBufferedFavGeometryA[12];

public:
  void PreloadFavoritesGeometry();
};
// src: PC_PDB_2019 0x1412711c0
void FavoritesManager::PreloadFavoritesGeometry() {
  for (int i = 0; i < 12; ++i) {
    if (static_cast<unsigned>(i) > 11)
      continue;
    const PipboyObject *entry = FavoritesManager_GetQuickkeyInvEntry(this, i);
    if (spBufferedFavGeometryA[i].ptr) {
      DeferredDeleter_Add_QueuedFile(&spBufferedFavGeometryA[i]);
      spBufferedFavGeometryA[i].assign(0);
    }
    if (entry) {
      unsigned handle = entry->Get<PipboyUInt>(PipboyInventoryData_HandleIDKeySC)->value;
      unsigned stackID =
          static_cast<PipboyUInt *>(
              entry->Get<PipboyArray>(PipboyInventoryData_StackIDKeySC)->Elements[0])
              ->value;
      TESBoundObject *object = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, handle);
      if (object && object->type == 43) {
        TBO_InstanceData *instance =
            TESObjectREFR_GetInventoryItemInstanceData(pPlayer_2, object, stackID);
        spBufferedFavGeometryA[i].assign(
            new QueuedFile(IO_TASK_PRIORITY_DEFAULT, 0, true));
        QueuedFile *parent = spBufferedFavGeometryA[i].ptr;
        ModelCollection collection(parent, 3);
        object->model.methods->queue(&object->model, collection, 3, parent,
                                     instance);
      }
    }
  }
}
}   // namespace ns_FavoritesManager_PreloadFavoritesGeometry

// @f4 0x141271790  game/interface/menus/FavoritesMenu.cpp:629
namespace ns_FavoritesMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFavoritesMenu();
}

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // Who asks for a change of the input.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum SENDER_ID {
        kSender_Menu = 2,
    };
}

// One layer of switched-off input.  src: PC_PDB_2019 (class name); layout src: reasoned (its index +0)
class BSInputEnableLayer {
public:
    unsigned int layerIndex;
};

// The layers of switched-off input.  src: PC_PDB_2019 (class name)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& layer, const char* debugName);
    // Switches kinds of input on or off in a layer.  src: reasoned
    void EnableUserEvent(const BSTSmartPointer<BSInputEnableLayer>& layer, unsigned int userEvents, bool enable,
        UserEvents::SENDER_ID sender)
    {
        EnableUserEvent(layer->layerIndex, userEvents, enable, sender);
    }

private:
    // src: PC_PDB_2019 (bound name)
    void EnableUserEvent(unsigned int layerIndex, unsigned int userEvents, bool enable, UserEvents::SENDER_ID sender);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// The input device manager singleton.  src: PC_PDB_2019 (BSInputDeviceManager* pinstanceS)
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

// The favorites menu's input layer.  src: PC_PDB_2019 (spInputLayer)
extern BSTSmartPointer<BSInputEnableLayer> spInputLayer_3;

// The favorites menu (the quick keys).  src: PC_PDB_2019 (class name and field names)
class FavoritesMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    FavoritesMenu(const UIMessage& arMessage);
    virtual ~FavoritesMenu();

    std::unique_ptr<BSGFxShaderFXTarget> FavEntryClipTargets[12];   // +E0
    bool PreviousMovementToDirectionalValue;                        // +140
};

// Builds the favorites menu: its movie, the shaded filter holder and an input layer that switches off all input but
// the menu's own; with no gamepad connected, the menu also keeps the cursor and switches off one more kind of input.
// src: PC_PDB_2019 0x141271790
FavoritesMenu::FavoritesMenu(const UIMessage&)
    : PreviousMovementToDirectionalValue(false)
{
    menuFlags |= 0x1a000;
    inputContext = 1;
    const char* name = InterfaceStrings::QFavoritesMenu().QString();
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, name, "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f)) {
        BSGFxObject::make_unique_ptr(filterHolder, menuObj);
        filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
        shaderFXObjects.push_back(filterHolder.get());
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(spInputLayer_3, "Favorites Menu Input Layer");
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(spInputLayer_3, 0xffffffff, false, UserEvents::kSender_Menu);
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(spInputLayer_3, 0x44b, true, UserEvents::kSender_Menu);
    }
    if (!BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->QUsingGamepad()) {
        menuFlags |= 0x8000000;
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(spInputLayer_3, 0x41, false, UserEvents::kSender_Menu);
    }
}
}   // namespace ns_FavoritesMenu_ctor

// @f4 0x141271950  game/interface/menus/FavoritesMenu.cpp:655
namespace ns_FavoritesMenu_dtor {
extern "C" {
extern const unsigned char FavoritesMenu_vftable_SWFToCodeFunctionHandler[];
extern const unsigned char FavoritesMenu_vftable_BSInputEventUser[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 spInputLayer_3;

int BSInputEnableLayer_DecRef(void* apLayer);  // BSInputEnableLayer::DecRef
void MemoryManager_UpdateInitState(void* apBuffer, unsigned* apInitState);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void* apBuffer, void* apMemory, bool aDeallocate);  // MemoryManager::Deallocate
void GameMenuBase_dtor(void* apThis);  // GameMenuBase::~GameMenuBase
}


struct ClipArray
{
    std::unique_ptr<BSGFxShaderFXTarget> clips[12];
};

struct FavoritesMenu
{
    const void* vftableCodeHandler;  // 0x00
    unsigned char pad08[8];          // 0x08
    const void* vftableInputUser;    // 0x10
    unsigned char pad18[0xC8];       // 0x18
    ClipArray favEntryClipTargets;   // 0xE0
    bool previousMovementToDirectionalValue;  // 0x140
};

// FavoritesMenu::~FavoritesMenu  // src: PDB 1.10.155
void FavoritesMenu_dtor(FavoritesMenu* apThis)
{
    apThis->vftableCodeHandler = FavoritesMenu_vftable_SWFToCodeFunctionHandler;
    apThis->vftableInputUser = FavoritesMenu_vftable_BSInputEventUser;

    unsigned __int64 layer = spInputLayer_3;
    if (layer)
    {
        spInputLayer_3 = 0;
        if (BSInputEnableLayer_DecRef((void*)layer) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)layer, false);
        }
    }

    apThis->favEntryClipTargets.~ClipArray();

    GameMenuBase_dtor(apThis);
}
}   // namespace ns_FavoritesMenu_dtor

// @f4 0x141271a20  game/interface/menus/FavoritesMenu.cpp:664
namespace ns_FavoritesMenu_ProcessMessage {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
    static void GlobalDeallocate(void* apMemory);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

inline void MemoryManager::GlobalDeallocate(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& aItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        T* slot = static_cast<T*>(data) + index;
        if (slot) {
            *slot = aItem;
        }
    }
};

namespace Scaleform {
namespace GFx {
class Movie;

// The base of the Flash callback handlers.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler
class FunctionHandler {
public:
    virtual ~FunctionHandler();

    void* pRefCountImpl;
};

// A user-interface value.  src: PC_PDB_2019 Scaleform::GFx::Value; f4decomp_symbols.json (ObjectInterface members)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    enum ValueType {
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { UInt = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    Value& operator=(uint32_t v)
    {
        SetUInt(v);
        return *this;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }
    void SetUInt(uint32_t v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        UInt = v;
    }

    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(pData, name, val, IsDisplayObject()); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        uint32_t UInt;
    };
    uint64_t DataAux;
};
}
}

class ButtonHintBar;


// src: PC_PDB_2019 BSGFxObject (bases)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
};


// src: PC_PDB_2019 BSTEventSink<ApplyColorUpdateEvent>
class Unknown_ColorSink {
public:
    virtual ~Unknown_ColorSink();
};

// src: PC_PDB_2019 NiRect<float>
struct Unknown_Rect {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};



// A display object whose colors follow the HUD colors.  src: PC_PDB_2019 BSGFxShaderFXTarget (layout)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public Unknown_ColorSink {
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);

    static void* operator new(size_t auiSize) { return MemoryManager::GlobalAllocate(auiSize); }
    static void operator delete(void* apMemory) { MemoryManager::GlobalDeallocate(apMemory); }

    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    uint32_t eHUDColorType;
    uint32_t eBackgroundColorType;
};

static_assert(sizeof(BSGFxShaderFXTarget) == 176, "BSGFxShaderFXTarget");

// The data some user-interface messages carry.  src: PC_PDB_2019 IUIMessageData

// What a user-interface message asks of a menu.  src: PC_PDB_2019 UI_MESSAGE_TYPE
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_RESET = 2,
    UI_MESSAGE_HIDE = 3,
    UI_MESSAGE_USER_EVENT = 7
};

// How a menu handled a message.  src: PC_PDB_2019 UI_MESSAGE_RESULTS
enum UI_MESSAGE_RESULTS {
    UI_MESSAGE_RESULT_HANDLED = 0
};

// A message to a menu.  src: PC_PDB_2019 UIMessage (layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unk08();
    virtual IUIMessageData* QData();

    const char* Menu;
    UI_MESSAGE_TYPE eType;
};



// The data of a user event message: the event's ID.
class Unknown_EventData : public IUIMessageData {
public:
    uint32_t uiEventID;
};

// The user event that refreshes the favorites.
extern uint32_t hPlayer_2;



// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    const char* CustomRendererName;
    const char* MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// src: PC_PDB_2019 UIShaderFXInfo
struct UIShaderFXInfo;


// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown_HUDMode {
    double AlignedBuffer;
    bool hasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    BSTArray<UIShaderFXInfo*> CachedColorFXInfosA;
    BSTArray<UIShaderFXInfo*> CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown_HUDMode MenuHUDMode;
};

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

// The favorites wheel.  src: PC_PDB_2019 FavoritesMenu (layout)
class FavoritesMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    void PopulateFavorites();

public:
    std::unique_ptr<BSGFxShaderFXTarget> FavEntryClipTargets[12];
    bool PreviousMovementToDirectionalValue;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(FavoritesMenu) == 328, "FavoritesMenu");

// src: PC_PDB_2019 0x141271a20
UI_MESSAGE_RESULTS FavoritesMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = UI_MESSAGE_RESULT_HANDLED;
    switch (arMessage.eType) {
    case UI_MESSAGE_SHOW: {
        Scaleform::GFx::Value favCross;
        MenuObj.GetMember("Cross_mc", &favCross);
        for (uint32_t i = 0; i < 12; ++i) {
            Scaleform::GFx::Value entryClip;
            Scaleform::GFx::Value entryIdxVal(i);
            favCross.Invoke("GetEntryClip", &entryClip, &entryIdxVal, 1);
            if (entryClip.IsDisplayObject()) {
                std::unique_ptr<BSGFxShaderFXTarget>& rTarget = FavEntryClipTargets[i];
                rTarget = std::unique_ptr<BSGFxShaderFXTarget>(new BSGFxShaderFXTarget(entryClip));
                ShaderFXObjectsA.Add(rTarget.get());
            }
        }
        PopulateFavorites();
        if (arMessage.QData()) {
            Scaleform::GFx::Value startingSelectionVal;
            startingSelectionVal = static_cast<BSUIMessageData*>(arMessage.QData())->uiData;
            MenuObj.SetMember("selectedIndex", startingSelectionVal);
        }
        UIUtils::PlayMenuSound("UIPipBoyFavoriteMenuUp");
        break;
    }
    case UI_MESSAGE_HIDE:
        UIUtils::PlayMenuSound("UIPipBoyFavoriteMenuDown");
        break;
    case UI_MESSAGE_USER_EVENT:
        if (arMessage.QData() && static_cast<Unknown_EventData*>(arMessage.QData())->uiEventID == hPlayer_2) {
            PopulateFavorites();
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_FavoritesMenu_ProcessMessage

// @f4 0x141271f10  game/interface/menus/FavoritesMenu.cpp:767
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FavoritesMenu_PopulateFavorites {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141271f10 (function name and local)
// src: PDB 1.10.155 (class, member, layout, and names of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template, member, conversion and dereference)
template <class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value;

        // src: PDB 1.10.155 (class Movie: CreateArray); src: PC_PDB_2019 (the base is a gap here)
        class Movie
        {
        public:
            void CreateArray(Value* apValue);
        };

        // src: PDB 1.10.155 (class Value: the script value; the members; the destructor releases a managed object)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool SetArraySize(void*, unsigned int);
                void ObjectRelease(Value*, void*);

                unsigned char unknown008[0x8];  // the PDB's leading base is a gap here
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Null = 1,
                VT_Boolean = 2,
                VT_Int = 3,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetArraySize(unsigned int auiSize) { return pObjectInterface->SetArraySize(mValue.pData, auiSize); }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : QBuffer(); }
    T* end() { return size == 0 ? 0 : QBuffer() + size; }
    const T* begin() const { return size == 0 ? 0 : QBuffer(); }
    const T* end() const { return size == 0 ? 0 : QBuffer() + size; }
    T* QBuffer() { return TAllocator::QBuffer(); }
    const T* QBuffer() const { return static_cast<const T*>(TAllocator::QBuffer()); }
};

// src: PDB 1.10.155 (class PipboyObject)
struct PipboyObject
{
    uint8_t unknown000[0x98];
};

// src: PDB 1.10.155 (class PipboyInventoryData: SortedItems at +0x150; the size, 0x198)
class PipboyInventoryData
{
public:
    // src: PDB 1.10.155 (member template)
    template <class TFunctor>
    void ForEachItem(const TFunctor& arFunc) const;

    uint8_t unknown000[0x150];
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;  // 150
};

// src: PDB 1.10.155 (class PipboyDataManager: InventoryData at +0x358; the size, 0xd48)
class PipboyDataManager
{
public:
    uint8_t unknown000[0x358];
    PipboyInventoryData InventoryData;  // 358
};

// The data manager singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base (src: PDB 1.10.155), which the
// game reads where the code asks for the data manager.
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

class FavoritesMenu;

// The lambda of this function, written out as the closure the compiler generates (its constructor, its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the constructor, the captured locals' names; the closure named as the shared map names it)
class lambda_eaef85d283fa556c9c45e047921135dd
{
public:
    lambda_eaef85d283fa556c9c45e047921135dd(FavoritesMenu* _This, Scaleform::GFx::Value& _FavInfoArray)
        : __this(_This), favInfoArray(_FavInfoArray) {}
    int operator()(PipboyObject* apItem) const;

    class FavoritesMenu* __this;
    Scaleform::GFx::Value& favInfoArray;
};

// src: PDB 1.10.155 (PipboyInventoryData::ForEachItem, the instance for this function's lambda; the game inlines it here)
template <>
inline void PipboyInventoryData::ForEachItem<lambda_eaef85d283fa556c9c45e047921135dd>(
    const lambda_eaef85d283fa556c9c45e047921135dd& arFunc) const
{
    for (PipboyObject* pItem : SortedItems)
    {
        if (arFunc(pItem) != BSContainer::Continue)
            break;
    }
}

// src: PDB 1.10.155 (class, member, base; the size, 0x148)
class FavoritesMenu
{
public:
    void PopulateFavorites();

    // base GameMenuBase is a gap; MenuObj at +0x20, pUIMovie at +0x40 (src: PDB 1.10.155)
    uint8_t unknown000[0x20];
    Scaleform::GFx::Value MenuObj;                 // 20
    Ptr<Scaleform::GFx::Movie> pUIMovie;           // 40
};

void FavoritesMenu::PopulateFavorites()
{
    Scaleform::GFx::Value favInfoArray;
    pUIMovie->CreateArray(&favInfoArray);
    favInfoArray.SetArraySize(12);
    BSTSingletonSDMBase_pinstanceS_PipboyDataManager->InventoryData.ForEachItem(lambda_eaef85d283fa556c9c45e047921135dd(this, favInfoArray));
    MenuObj.SetMember("favInfoArray", favInfoArray);
}
}   // namespace ns_FavoritesMenu_PopulateFavorites
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1412725e0  game/interface/menus/FavoritesMenu.cpp:773
namespace ns_FavoritesMenu_lambda_eaef85d2_operator_call {
void BSCRC32_GenerateCRC_uint64(unsigned &hash, unsigned __int64 data, unsigned seed);

struct BSFixedStringCS {
  const char *data;
  BSFixedStringCS *BSFixedStringCS_ctor_2(const BSFixedStringCS &source);
  BSFixedStringCS *BSFixedStringCS_ctor_3(BSFixedStringCS &source);
  void BSFixedStringCS_dtor();
  const char *QString() const;
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
extern BSFixedString PipboyInventoryData_FavoriteKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_CountKeySC,
    PipboyInventoryData_FavoriteIconTypeKeySC, PipboyInventoryData_ValueTypeKeySC, PipboyInventoryData_ValueKeySC, PipboyInventoryData_DamageTypeKeySC, PipboyInventoryData_FilterFlagKeySC,
    PipboyInventoryData_ItemCardInfoKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformTextKeySC, PipboyInventoryMenu_ScaleformCountKeySC, PipboyInventoryMenu_ScaleformFavIconTypeKeySC,
    PipboyInventoryMenu_ScaleformAmmoTextKeySC, PipboyInventoryMenu_ScaleformAmmoCountKeySC;

namespace Scaleform {
namespace GFx {
class Movie;
class Value;
class ObjectInterface {
public:
  virtual ~ObjectInterface();
  Movie *pMovieRoot;
};
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetElement(ObjectInterface *self, void *data, unsigned index,
                   const Value &value);
void Scaleform_GFx_Movie_CreateObject(Movie *movie, Value *value, const char *className,
                   const Value *args, unsigned argCount);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_UInt = 4,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    unsigned UValue;
    const char *pString;
    void *pData;
  };
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(unsigned value) : pObjectInterface(0), Type(VT_UInt) {
    mValue.UValue = value;
  }
  Value(const char *value) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<unsigned>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool SetMember(const char *name, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetElement(unsigned index, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetElement(pObjectInterface, mValue.pData, index, value);
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.pData, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct ObjectWithValue28;
struct PipboyArray : PipboyValue {
  PipboyObject **items;
};
struct LocalOwner;
struct Owner;
void *LocalScatterTableFindValue(LocalOwner *owner,
                                      const unsigned __int64 &key);
void *ScatterTableFindValue(Owner *owner,
                                      const unsigned __int64 &key);
unsigned ReadValue28(const ObjectWithValue28 *object);
void PipboySubMenu_UpdateCSStringDataEntry(const PipboyObject *source, const BSFixedString &key,
                   const BSFixedStringCS &scaleformKey, Value &target);
void PipboyInventoryMenu_UpdateConditionalDataEntry(const PipboyObject *source, const BSFixedString &typeKey,
                   const BSFixedString &key,
                   const BSFixedStringCS &scaleformKey, Value &target);

struct FavoritesMenu {
  char pad[0x40];
  Scaleform::GFx::Movie *movie;
};
struct lambda_eaef85d283fa556c9c45e047921135dd {
  FavoritesMenu *menu;
  Value *array;
  int operator()(PipboyObject *pEntry) const;
};

// src: PC_PDB_2019 0x1412725e0
int lambda_eaef85d283fa556c9c45e047921135dd::operator()(
    PipboyObject *pEntry) const {
  PipboyUInt *indexValue = pEntry->Get<PipboyUInt>(PipboyInventoryData_FavoriteKeySC);
  if (!indexValue)
    return 1;
  int index = indexValue->value;
  if (index >= 0) {
  Value favFlashEntry;
  Scaleform_GFx_Movie_CreateObject(menu->movie, &favFlashEntry, 0, 0, 0);
  {
    BSFixedStringCS copy;
    copy.BSFixedStringCS_ctor_2(pEntry->Get<PipboyString>(PipboyInventoryData_TextKeySC)->value);
    BSFixedStringCS moved;
    Value nameValue(moved.BSFixedStringCS_ctor_3(copy)->QString());
    favFlashEntry.SetMember(PipboyInventoryMenu_ScaleformTextKeySC.QString(), nameValue);
  }
  favFlashEntry.SetMember(PipboyInventoryMenu_ScaleformCountKeySC.QString(),
                          Value(pEntry->Get<PipboyUInt>(PipboyInventoryData_CountKeySC)->value));
  favFlashEntry.SetMember(PipboyInventoryMenu_ScaleformFavIconTypeKeySC.QString(),
                          Value(pEntry->Get<PipboyUInt>(PipboyInventoryData_FavoriteIconTypeKeySC)->value));
  if (static_cast<PipboyUInt *>(LocalScatterTableFindValue(
          (LocalOwner *)pEntry, (const unsigned __int64 &)PipboyInventoryData_FilterFlagKeySC))
          ->value &
      2) {
    PipboyArray *inventory = (PipboyArray *)ScatterTableFindValue(
        (Owner *)pEntry, (const unsigned __int64 &)PipboyInventoryData_ItemCardInfoKeySC);
    bool found = false;
    for (unsigned i = 0; !found && i < ReadValue28((ObjectWithValue28 *)inventory);
         ++i) {
      PipboyObject *item = inventory->items[i];
      PipboyUInt *kind = (PipboyUInt *)LocalScatterTableFindValue(
          (LocalOwner *)item, (const unsigned __int64 &)PipboyInventoryData_DamageTypeKeySC);
      if (kind && kind->value == Value::VT_DisplayObject) {
        PipboySubMenu_UpdateCSStringDataEntry(item, PipboyInventoryData_TextKeySC, PipboyInventoryMenu_ScaleformAmmoTextKeySC, favFlashEntry);
        PipboyInventoryMenu_UpdateConditionalDataEntry(item, PipboyInventoryData_ValueTypeKeySC, PipboyInventoryData_ValueKeySC, PipboyInventoryMenu_ScaleformAmmoCountKeySC,
                      favFlashEntry);
        found = true;
      }
    }
  }
  array->SetElement(index, favFlashEntry);
  }
  return 1;
}
}   // namespace ns_FavoritesMenu_lambda_eaef85d2_operator_call

// @f4 0x141273680  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_91747953 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_11cf885d(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_11cf885d(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_91747953

// @f4 0x141274d90  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class FavoritesMenu : public IMenu {
public:
    // FavoritesMenu::FavoritesMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    FavoritesMenu* FavoritesMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pFavoritesMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a FavoritesMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<FavoritesMenu, &g_pFavoritesMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x148);  // sizeof(FavoritesMenu)
    if (memory) {
        return static_cast<FavoritesMenu*>(memory)->FavoritesMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu
