// Functions of game/interface/PipboyManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Actor.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "BSTEventSink.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140c1fd20  game/interface/PipboyManager.cpp:639
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_PipboyManager_OnPipboyClosed {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PDB 1.10.155 (BSShaderDataEmptyPath)
extern const char str_empty[]; // shared empty string
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(str_empty);
    return empty;
}

// src: PDB 1.10.155 (enum UI_MESSAGE_TYPE)
enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 0
};

// src: PDB 1.10.155 (namespace InterfaceStrings: QSitWaitMenu)
namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204c270
    const BSFixedString& QSitWaitMenu();
}

class UIMessageQueue;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// src: PDB 1.10.155 (class UIMessageQueue: AddMessage)
class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 0x14204cb90
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

class BGSSaveLoadManager;
extern BGSSaveLoadManager* pSaveLoadManager;

// src: PDB 1.10.155 (class BGSSaveLoadManager: QUEUED_TASK, QueueSaveLoadTask)
class BGSSaveLoadManager : public BSTSingletonSDM<BGSSaveLoadManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    enum QUEUED_TASK
    {
        QT_SAVE = 1
    };

    // src: PC_PDB_2019 0x140cf1220
    void QueueSaveLoadTask(QUEUED_TASK aeTask);
};


template <class THandleObj, class THandleBits>
class BSPointerHandle : public THandleBits
{
public:
    // Non-trivial copy: the handle passed by value to QueueFastTravel.
    BSPointerHandle() {}
    BSPointerHandle(const THandleBits& arOther) : THandleBits(arOther) {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandleBits(arOther) {}
};

// src: PDB 1.10.155 (class PlayerCharacter: QueueFastTravel)
class PlayerCharacter
{
public:
    // src: PC_PDB_2019 0x140e9d2c0
    void QueueFastTravel(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aMarker, bool abForce);
};

class TESCameraState
{
public:
    unsigned int QID() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20);
    }
};
class PlayerCamera
{
public:
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
    const TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};

// Engine singletons, timer counters, and invalid handle with no shared-map names (src: PDB 1.10.155)
extern unsigned __int64 appTimer_uiLastTime;
extern unsigned __int64 uiAutoSaveTime;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;
extern PlayerCharacter* pPlayer_2;

class BGSNote;
class BGSTerminal;

// src: PC_PDB_2019 0x140c1fd20. PDB offsets while Inventory3DManager and the active event source are opaque.
class PipboyManager
{
public:
    void OnPipboyClosed();
    void PlayItemAnimOnClose();

protected:
    void ClosedownPipboy();

private:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > LocationHandle;
    // The contiguous close-time fields at offsets 0x180 through 0x1A7.
    struct PendingMenu
    {
        BGSNote* pHolotapeToLoad;
        BGSTerminal* pTerminalToLoad;
        BSFixedString strMenuToOpen;
        BSFixedString strOpenAnimEvent;
        BSFixedString strCloseAnimEvent;
    };
    PendingMenu& Pending()
    {
        return *reinterpret_cast<PendingMenu*>(reinterpret_cast<char*>(this) + 0x180);
    }
    LocationHandle& FastTravelLocation() { return *reinterpret_cast<LocationHandle*>(reinterpret_cast<char*>(this) + 0x1B8); }
    bool& PipboyClosing() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x1C7); }
    bool& AutoSaveOnClose() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x1E1); }
};

// src: PC_PDB_2019 0x140c1fd20
void PipboyManager::OnPipboyClosed()
{
    ClosedownPipboy();
    Pending().pHolotapeToLoad = 0;
    Pending().pTerminalToLoad = 0;
    Pending().strMenuToOpen = BSShaderDataEmptyPath();
    Pending().strOpenAnimEvent = BSShaderDataEmptyPath();
    Pending().strCloseAnimEvent = BSShaderDataEmptyPath();
    PipboyClosing() = false;

    UIMessageQueue& messages = *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    messages.AddMessage(InterfaceStrings::QSitWaitMenu(), UI_MESSAGE_SHOW);

    if (AutoSaveOnClose())
    {
        pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QT_SAVE);
        uiAutoSaveTime = appTimer_uiLastTime;
        AutoSaveOnClose() = false;
    }

    if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsFreeRotation())
    {
        PlayItemAnimOnClose();
    }

    if (!(FastTravelLocation() == BSUntypedPointerHandle_21_5_hNull))
    {
        pPlayer_2->QueueFastTravel(FastTravelLocation(), true);
        FastTravelLocation() = BSUntypedPointerHandle_21_5_hNull;
    }
}
}   // namespace ns_PipboyManager_OnPipboyClosed
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140c20a20  game/interface/PipboyManager.cpp:1182
namespace ns_PipboyManager_RefreshPipboyRenderSurface {

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->get3D(this); }

private:
    struct VTable {
        void* precedingMethods[0x460 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };
    const VTable* vtable;
    unsigned char referenceState[0x108];
};

class MagicTarget {
public:
    bool IsInvisible() const { return (ucFlags >> 1) & 1; }

private:
    unsigned char dispelState[0x10];
    unsigned char ucFlags;
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget {};
extern PlayerCharacter* pPlayer_2;

struct UpdatePipboyGeometry {
    bool& invisible;
    bool& hasStealthScreen;
};

extern "C" int BSVisit_TraverseScenegraphGeometries_lambda_500049ae(NiAVObject* object, const UpdatePipboyGeometry& update);
extern const BSFixedString standardScreenGeomName;
extern const BSFixedString stealthScreenGeomName;
extern const BSFixedString strPipboyIMod;

namespace InterfaceStrings {
const BSFixedString& QPipboyMenu();
}

namespace Interface3D {
enum ScreenMode {
    kRenderOnGeometry = 1
};

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);
    void Offscreen_SetDisplayMode(ScreenMode mode, const char* surface, const char* mask);
};
}

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(const BSFixedString& name);
    static void Stop(const BSFixedString& name);
};

class PipboyManager {
public:
    void RefreshPipboyRenderSurface();
};

// src: PC_PDB_2019 0x140c20a20
void PipboyManager::RefreshPipboyRenderSurface() {
    bool isInvisible = pPlayer_2->IsInvisible();
    bool stealthSurfaceFound = false;
    const UpdatePipboyGeometry update = {isInvisible, stealthSurfaceFound};
    BSVisit_TraverseScenegraphGeometries_lambda_500049ae(pPlayer_2->Get3D(), update);

    const BSFixedString screenGeomName(isInvisible && stealthSurfaceFound ? stealthScreenGeomName : standardScreenGeomName);
    const char* surface = screenGeomName.QString();
    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    renderer->Offscreen_SetDisplayMode(Interface3D::kRenderOnGeometry, surface, nullptr);

    if (isInvisible)
        ImageSpaceModifierInstanceForm::Stop(strPipboyIMod);
    else
        ImageSpaceModifierInstanceForm::Trigger(strPipboyIMod);
}
}   // namespace ns_PipboyManager_RefreshPipboyRenderSurface

// @f4 0x140c20e80  game/interface/PipboyManager.cpp:614
namespace ns_PipboyManager_ClosedownPipboy {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

extern "C" {
    bool __fastcall BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent(void* src, const bool& val);
    void __fastcall PlayerCamera_StopPipboyMode(void* cam);
    void __fastcall PipboyManager_DisablePipboyShader(void* self);
    void __fastcall PipboyManager_StopAnimationGraphListening(void* self);
    uint16_t __fastcall BSAudioUtil_ClampFadeTimeSeconds(float sec);
    bool __fastcall BSSoundHandle_FadeOutAndRelease(void* sound, uint16_t ms);
    bool __fastcall AIProcess_SetWeaponBonesCulled(void* proc, const Actor& actor, bool cull, int type);
    bool __fastcall PowerArmor_QActorInPowerArmor(const Actor& actor);
    void __fastcall UIUtils_PlayPipboySound(const char* name);

    extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    extern float fPipboyLoopFadeTimeSeconds_uValue_str;
    extern Actor* pPlayer_2;
}

class PipboyManager {
public:
    void ClosedownPipboy();

    uint8_t unk0[0x1c];
    uint32_t hPipboyHumSound_iSoundID;
    uint8_t unk1[0x1a8];
    uint8_t m_1c8[8];
    uint8_t bPipboyActive_OptionalValue_AlignedBuffer;
    uint8_t unk2[3];
    BSSpinLock m_1d4;
};

// src: PC_PDB_2019 0x140c20e80
void PipboyManager::ClosedownPipboy() {
    TLSAutoTag tag(0x42);
    uint8_t active;
    {
        BSAutoLock<BSSpinLock> guard(m_1d4);
        active = bPipboyActive_OptionalValue_AlignedBuffer;
    }
    if (active) {
        bool val = false;
        BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent(m_1c8, val);
        PlayerCamera_StopPipboyMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
        PipboyManager_DisablePipboyShader(this);
        PipboyManager_StopAnimationGraphListening(this);
        uint16_t ms = BSAudioUtil_ClampFadeTimeSeconds(fPipboyLoopFadeTimeSeconds_uValue_str);
        BSSoundHandle_FadeOutAndRelease(&hPipboyHumSound_iSoundID, ms);
        Actor* player = pPlayer_2;
        if (player->pCurrentProcess) {
            AIProcess_SetWeaponBonesCulled(player->pCurrentProcess, *player, false, 0);
        }
        if (PowerArmor_QActorInPowerArmor(*pPlayer_2)) {
            UIUtils_PlayPipboySound("UIPipBoyAccessPowerArmorDown");
        }
    }
}
}   // namespace ns_PipboyManager_ClosedownPipboy

// @f4 0x140c220c0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_PipboyListeningFunctor {

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS; etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// src: RTTI (class key and template parameter)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

struct BSAnimationGraphEvent;


// src: PC_PDB_2019 (RegisterSink 0x1404338f0, UnregisterSink 0x140433d30)
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
    void UnregisterSink(BSTEventSink<Event>* sink);
};

// An animation graph whose event source sits at 0x68.  src: reasoned name
struct AnimationGraph
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSTEventSource<BSAnimationGraphEvent> animationGraphEventSource;  // 68  src: reasoned name
};

// A request to add or remove one animation event sink on every graph.  src: reasoned name
struct PipboyListeningFunctor
{
    BSTEventSink<BSAnimationGraphEvent>* rPipboySink;  // 00
    bool bListen;                          // 08
    bool bThird;                                  // 09
};

// The owner of the graphs: a list of graphs guarded by a spin lock.  src: reasoned name
struct BSAnimationGraphManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    BSTSmallArrayHeapAllocator<8> graphsAllocator;  // 40
    BSTArrayBase graphs;                            // 50
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock graphsLock;                          // C8
    void ForEachAnimationGraph(PipboyListeningFunctor* request);
};

void BSAnimationGraphManager::ForEachAnimationGraph(PipboyListeningFunctor* arFunctor)
{
    ScopedMemoryContext context(0x73);
    BSAutoLock<BSSpinLock> guard(graphsLock);

    for (uint32_t i = 0; i < graphs.size; ++i) {
        AnimationGraph* graph = static_cast<AnimationGraph**>(graphsAllocator.QBuffer())[i];
        if (graph && !arFunctor->bThird) {
            if (arFunctor->bListen) {
                graph->animationGraphEventSource.RegisterSink(arFunctor->rPipboySink);
            } else {
                graph->animationGraphEventSource.UnregisterSink(arFunctor->rPipboySink);
            }
        }
        arFunctor->bThird = false;
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_PipboyListeningFunctor

// @f4 0x140c22910  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_IsPipboyActiveEvent_ClearValue {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(Owner* self);

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSTValueEventSource_IsPipboyActiveEvent_ClearValue(Owner* self)
{
    Locker locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(self);
}
}   // namespace ns_BSTValueEventSource_IsPipboyActiveEvent_ClearValue

// @f4 0x140c22d40  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_IsPipboyActiveEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent {
    uint8_t value;
    bool valid;

    ValueEvent() : valid(false) {}
    explicit ValueEvent(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink {
    virtual ~ValueSink();
    virtual int ProcessEvent(const ValueEvent& event, void* source);
};

struct ValueSource {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int BSTValueEventSource_IsPipboyActiveEvent_ProcessEvent(ValueSource* self, ValueSink** arEvent)
{
    LockScope guard(&self->lock);
    ValueSink* target = *arEvent;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_IsPipboyActiveEvent_ProcessEvent

// @f4 0x140c23040  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_IsPipboyActiveEvent_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_IsPipboyActiveEvent_SetValueIfDifferent

// @f4 0x142a8fe50  game/interface/PipboyManager.cpp:75
namespace ns_init_bPipboyDisableFX {
// src: PC_PDB_2019 0x142a8fe50: bPipboyDisableFX. One definition, two functions: its dynamic initializer 0x142a8fe50 and its atexit
// destructor 0x142bd2c20.
SettingT<INISettingCollection> bPipboyDisableFX("bPipboyDisableFX:Pipboy", false);
}   // namespace ns_init_bPipboyDisableFX

// @f4 0x142a903e0  game/interface/PipboyManager.cpp:87
namespace ns_init_fPipboyFlickerFrequency {
// src: PC_PDB_2019 0x142a903e0: fPipboyFlickerFrequency. One definition, two functions: its dynamic initializer 0x142a903e0 and its atexit
// destructor 0x142bd2f20.
SettingT<INISettingCollection> fPipboyFlickerFrequency("fPipboyFlickerFrequency:Pipboy", 22.0f);
}   // namespace ns_init_fPipboyFlickerFrequency

// @f4 0x142a90680  game/interface/PipboyManager.cpp:85
namespace ns_init_fPipboyPulseIntensity {
// src: PC_PDB_2019 0x142a90680: fPipboyPulseIntensity. One definition, two functions: its dynamic initializer 0x142a90680 and its atexit
// destructor 0x142bd30a0.
SettingT<INISettingCollection> fPipboyPulseIntensity("fPipboyPulseIntensity:Pipboy", 0.5f);
}   // namespace ns_init_fPipboyPulseIntensity

// @f4 0x142a90b50  game/interface/PipboyManager.cpp:84
namespace ns_init_fPipboySmallBurstFadeRate {
// src: PC_PDB_2019 0x142a90b50: fPipboySmallBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90b50 and its atexit
// destructor 0x142bd3360.
SettingT<INISettingCollection> fPipboySmallBurstFadeRate("fPipboySmallBurstFadeRate:Pipboy", 2.0f);
}   // namespace ns_init_fPipboySmallBurstFadeRate

// @f4 0x142a91110  game/interface/PipboyManager.cpp:110
namespace ns_init_uPipboyConstraintHeight {
// src: PC_PDB_2019 0x142a91110: uPipboyConstraintHeight. One definition, two functions: its dynamic initializer 0x142a91110 and its atexit
// destructor 0x142bd3630.
SettingT<INISettingCollection> uPipboyConstraintHeight("uPipboyConstraintHeight:Pipboy", 510u);
}   // namespace ns_init_uPipboyConstraintHeight

// @f4 0x142a91170  game/interface/PipboyManager.cpp:115
namespace ns_init_uPipboyConstraintHeight_PowerArmor {
// src: PC_PDB_2019 0x142a91170: uPipboyConstraintHeight_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91170 and its atexit
// destructor 0x142bd3670.
SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor("uPipboyConstraintHeight_PowerArmor:Pipboy", 380u);
}   // namespace ns_init_uPipboyConstraintHeight_PowerArmor

// @f4 0x142a911d0  game/interface/PipboyManager.cpp:107
namespace ns_init_uPipboyConstraintTLX {
// src: PC_PDB_2019 0x142a911d0: uPipboyConstraintTLX. One definition, two functions: its dynamic initializer 0x142a911d0 and its atexit
// destructor 0x142bd36b0.
SettingT<INISettingCollection> uPipboyConstraintTLX("uPipboyConstraintTLX:Pipboy", 75u);
}   // namespace ns_init_uPipboyConstraintTLX

// @f4 0x142a91230  game/interface/PipboyManager.cpp:112
// src: PC_PDB_2019 0x142a91230: uPipboyConstraintTLX_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91230 and its atexit
// destructor 0x142bd36f0.
SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor("uPipboyConstraintTLX_PowerArmor:Pipboy", 160u);

// @f4 0x142a91290  game/interface/PipboyManager.cpp:108
namespace ns_init_uPipboyConstraintTLY {
// src: PC_PDB_2019 0x142a91290: uPipboyConstraintTLY. One definition, two functions: its dynamic initializer 0x142a91290 and its atexit
// destructor 0x142bd3730.
SettingT<INISettingCollection> uPipboyConstraintTLY("uPipboyConstraintTLY:Pipboy", 95u);
}   // namespace ns_init_uPipboyConstraintTLY

// @f4 0x142a912f0  game/interface/PipboyManager.cpp:113
namespace ns_init_uPipboyConstraintTLY_PowerArmor {
// src: PC_PDB_2019 0x142a912f0: uPipboyConstraintTLY_PowerArmor. One definition, two functions: its dynamic initializer 0x142a912f0 and its atexit
// destructor 0x142bd3770.
SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor("uPipboyConstraintTLY_PowerArmor:Pipboy", 160u);
}   // namespace ns_init_uPipboyConstraintTLY_PowerArmor

// @f4 0x142a91350  game/interface/PipboyManager.cpp:109
namespace ns_init_uPipboyConstraintWidth {
// src: PC_PDB_2019 0x142a91350: uPipboyConstraintWidth. One definition, two functions: its dynamic initializer 0x142a91350 and its atexit
// destructor 0x142bd37b0.
SettingT<INISettingCollection> uPipboyConstraintWidth("uPipboyConstraintWidth:Pipboy", 725u);
}   // namespace ns_init_uPipboyConstraintWidth

// @f4 0x142a913b0  game/interface/PipboyManager.cpp:114
namespace ns_init_uPipboyConstraintWidth_PowerArmor {
// src: PC_PDB_2019 0x142a913b0: uPipboyConstraintWidth_PowerArmor. One definition, two functions: its dynamic initializer 0x142a913b0 and its atexit
// destructor 0x142bd37f0.
SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor("uPipboyConstraintWidth_PowerArmor:Pipboy", 555u);
}   // namespace ns_init_uPipboyConstraintWidth_PowerArmor

// @f4 0x142bd2c20
namespace ns_atexit_bPipboyDisableFX {
// src: PC_PDB_2019 0x142a8fe50: bPipboyDisableFX. One definition, two functions: its dynamic initializer 0x142a8fe50 and its atexit
// destructor 0x142bd2c20.
SettingT<INISettingCollection> bPipboyDisableFX("bPipboyDisableFX:Pipboy", false);
}   // namespace ns_atexit_bPipboyDisableFX

// @f4 0x142bd2c60
// src: PC_PDB_2019 0x142a8ff10: fPipboy3DItemPAScale. One definition, two functions: its dynamic initializer 0x142a8ff10 and its atexit
// destructor 0x142bd2c60.
SettingT<INISettingCollection> fPipboy3DItemPAScale("fPipboy3DItemScreenScale:Interface", 0.5f);

// @f4 0x142bd2ca0
// src: PC_PDB_2019 0x142a8ff80: fPipboy3DItemPAScreenPosX. One definition, two functions: its dynamic initializer 0x142a8ff80 and its atexit
// destructor 0x142bd2ca0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.7f);

// @f4 0x142bd2ce0
// src: PC_PDB_2019 0x142a8fff0: fPipboy3DItemPAScreenPosY. One definition, two functions: its dynamic initializer 0x142a8fff0 and its atexit
// destructor 0x142bd2ce0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.4f);

// @f4 0x142bd2d20
// src: PC_PDB_2019 0x142a90060: fPipboy3DItemScale. One definition, two functions: its dynamic initializer 0x142a90060 and its atexit
// destructor 0x142bd2d20.
SettingT<INISettingCollection> fPipboy3DItemScale("fPipboy3DItemScreenScale:Interface", 0.6f);

// @f4 0x142bd2d60
// src: PC_PDB_2019 0x142a900d0: fPipboy3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a900d0 and its atexit
// destructor 0x142bd2d60.
SettingT<INISettingCollection> fPipboy3DItemScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.72f);

// @f4 0x142bd2da0
// src: PC_PDB_2019 0x142a90140: fPipboy3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a90140 and its atexit
// destructor 0x142bd2da0.
SettingT<INISettingCollection> fPipboy3DItemScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.35f);

// @f4 0x142bd2de0
// src: PC_PDB_2019 0x142a901b0: fPipboyFlickerBrightness. One definition, two functions: its dynamic initializer 0x142a901b0 and its atexit
// destructor 0x142bd2de0.
SettingT<INISettingCollection> fPipboyFlickerBrightness("fPipboyFlickerBrightness:Pipboy", -0.1f);

// @f4 0x142bd2e20
// src: PC_PDB_2019 0x142a90220: fPipboyFlickerDelayMax. One definition, two functions: its dynamic initializer 0x142a90220 and its atexit
// destructor 0x142bd2e20.
SettingT<INISettingCollection> fPipboyFlickerDelayMax("fPipboyFlickerDelayMax:Pipboy", 25.0f);

// @f4 0x142bd2e60
// src: PC_PDB_2019 0x142a90290: fPipboyFlickerDelayMin. One definition, two functions: its dynamic initializer 0x142a90290 and its atexit
// destructor 0x142bd2e60.
SettingT<INISettingCollection> fPipboyFlickerDelayMin("fPipboyFlickerDelayMin:Pipboy", 15.0f);

// @f4 0x142bd2ea0
// src: PC_PDB_2019 0x142a90300: fPipboyFlickerDurationMax. One definition, two functions: its dynamic initializer 0x142a90300 and its atexit
// destructor 0x142bd2ea0.
SettingT<INISettingCollection> fPipboyFlickerDurationMax("fPipboyFlickerDurationMax:Pipboy", 0.6f);

// @f4 0x142bd2ee0
// src: PC_PDB_2019 0x142a90370: fPipboyFlickerDurationMin. One definition, two functions: its dynamic initializer 0x142a90370 and its atexit
// destructor 0x142bd2ee0.
SettingT<INISettingCollection> fPipboyFlickerDurationMin("fPipboyFlickerDurationMin:Pipboy", 0.1f);

// @f4 0x142bd2f20
namespace ns_atexit_fPipboyFlickerFrequency {
// src: PC_PDB_2019 0x142a903e0: fPipboyFlickerFrequency. One definition, two functions: its dynamic initializer 0x142a903e0 and its atexit
// destructor 0x142bd2f20.
SettingT<INISettingCollection> fPipboyFlickerFrequency("fPipboyFlickerFrequency:Pipboy", 22.0f);
}   // namespace ns_atexit_fPipboyFlickerFrequency

// @f4 0x142bd2f60
// src: PC_PDB_2019 0x142a90450: fPipboyLargeBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90450 and its atexit
// destructor 0x142bd2f60.
SettingT<INISettingCollection> fPipboyLargeBurstFadeRate("fPipboyLargeBurstFadeRate:Pipboy", 4.0f);

// @f4 0x142bd2fa0
// src: PC_PDB_2019 0x142a904c0: fPipboyLargeBurstIntensity. One definition, two functions: its dynamic initializer 0x142a904c0 and its atexit
// destructor 0x142bd2fa0.
SettingT<INISettingCollection> fPipboyLargeBurstIntensity("fPipboyLargeBurstIntensity:Pipboy", 1.0f);

// @f4 0x142bd2fe0
// src: PC_PDB_2019 0x142a90530: fPipboyLoopFadeTimeSeconds. One definition, two functions: its dynamic initializer 0x142a90530 and its atexit
// destructor 0x142bd2fe0.
SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds("fPipboyLoopFadeTimeSeconds:Pipboy", 0.5f);

// @f4 0x142bd3020
// src: PC_PDB_2019 0x142a905a0: fPipboyMouseAdjust. One definition, two functions: its dynamic initializer 0x142a905a0 and its atexit
// destructor 0x142bd3020.
SettingT<INISettingCollection> fPipboyMouseAdjust("fPipboyMouseAdjust:Pipboy", 0.1f);

// @f4 0x142bd3060
// src: PC_PDB_2019 0x142a90610: fPipboyMouseRotateSpeed. One definition, two functions: its dynamic initializer 0x142a90610 and its atexit
// destructor 0x142bd3060.
SettingT<INISettingCollection> fPipboyMouseRotateSpeed("fPipboyMouseRotateSpeed:Pipboy", 0.000125f);

// @f4 0x142bd30a0
namespace ns_atexit_fPipboyPulseIntensity {
// src: PC_PDB_2019 0x142a90680: fPipboyPulseIntensity. One definition, two functions: its dynamic initializer 0x142a90680 and its atexit
// destructor 0x142bd30a0.
SettingT<INISettingCollection> fPipboyPulseIntensity("fPipboyPulseIntensity:Pipboy", 0.5f);
}   // namespace ns_atexit_fPipboyPulseIntensity

// @f4 0x142bd30e0
// src: PC_PDB_2019 0x142a906f0: fPipboyPulseRate. One definition, two functions: its dynamic initializer 0x142a906f0 and its atexit
// destructor 0x142bd30e0.
SettingT<INISettingCollection> fPipboyPulseRate("fPipboyPulseRate:Pipboy", 0.5f);

// @f4 0x142bd3120
// src: PC_PDB_2019 0x142a90760: fPipboyRotateFollowSpeed. One definition, two functions: its dynamic initializer 0x142a90760 and its atexit
// destructor 0x142bd3120.
SettingT<INISettingCollection> fPipboyRotateFollowSpeed("fPipboyRotateFollowSpeed:Pipboy", 1.1f);

// @f4 0x142bd3160
// src: PC_PDB_2019 0x142a907d0: fPipboyRotateSpeed. One definition, two functions: its dynamic initializer 0x142a907d0 and its atexit
// destructor 0x142bd3160.
SettingT<INISettingCollection> fPipboyRotateSpeed("fPipboyRotateSpeed:Pipboy", 0.5f);

// @f4 0x142bd31a0
// src: PC_PDB_2019 0x142a90840: fPipboyScanlineFrequency. One definition, two functions: its dynamic initializer 0x142a90840 and its atexit
// destructor 0x142bd31a0.
SettingT<INISettingCollection> fPipboyScanlineFrequency("fScanlineFrequency:Pipboy", 200.0f);

// @f4 0x142bd31e0
// src: PC_PDB_2019 0x142a908b0: fPipboyScreenDiffuseIntensity. One definition, two functions: its dynamic initializer 0x142a908b0 and its atexit
// destructor 0x142bd31e0.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensity("fPipboyScreenDiffuseIntensity:Display", 0.15f);

// @f4 0x142bd3220
// src: PC_PDB_2019 0x142a90920: fPipboyScreenDiffuseIntensityPA. One definition, two functions: its dynamic initializer 0x142a90920 and its atexit
// destructor 0x142bd3220.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensityPA("fPipboyScreenDiffuseIntensityPA:Display", 1.0f);

// @f4 0x142bd3260
// src: PC_PDB_2019 0x142a90990: fPipboyScreenEmitIntensity. One definition, two functions: its dynamic initializer 0x142a90990 and its atexit
// destructor 0x142bd3260.
SettingT<INISettingCollection> fPipboyScreenEmitIntensity("fPipboyScreenEmitIntensity:Display", 1.25f);

// @f4 0x142bd32a0
// src: PC_PDB_2019 0x142a90a00: fPipboyScreenEmitIntensityPA. One definition, two functions: its dynamic initializer 0x142a90a00 and its atexit
// destructor 0x142bd32a0.
SettingT<INISettingCollection> fPipboyScreenEmitIntensityPA("fPipboyScreenEmitIntensityPA:Display", 3.0f);

// @f4 0x142bd32e0
// src: PC_PDB_2019 0x142a90a70: fPipboyShudderDuration. One definition, two functions: its dynamic initializer 0x142a90a70 and its atexit
// destructor 0x142bd32e0.
SettingT<INISettingCollection> fPipboyShudderDuration("fPipboyShudderDuration:Pipboy", 16.0f);

// @f4 0x142bd3320
// src: PC_PDB_2019 0x142a90ae0: fPipboyShudderIntensity. One definition, two functions: its dynamic initializer 0x142a90ae0 and its atexit
// destructor 0x142bd3320.
SettingT<INISettingCollection> fPipboyShudderIntensity("fPipboyShudderIntensity:Pipboy", 0.2f);

// @f4 0x142bd3360
namespace ns_atexit_fPipboySmallBurstFadeRate {
// src: PC_PDB_2019 0x142a90b50: fPipboySmallBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90b50 and its atexit
// destructor 0x142bd3360.
SettingT<INISettingCollection> fPipboySmallBurstFadeRate("fPipboySmallBurstFadeRate:Pipboy", 2.0f);
}   // namespace ns_atexit_fPipboySmallBurstFadeRate

// @f4 0x142bd33a0
// src: PC_PDB_2019 0x142a90bc0: fPipboySmallBurstIntensity. One definition, two functions: its dynamic initializer 0x142a90bc0 and its atexit
// destructor 0x142bd33a0.
SettingT<INISettingCollection> fPipboySmallBurstIntensity("fPipboySmallBurstIntensity:Pipboy", 0.25f);

// @f4 0x142bd33e0
// src: PC_PDB_2019 0x142a90c30: fPipboyVerticalHoldCount. One definition, two functions: its dynamic initializer 0x142a90c30 and its atexit
// destructor 0x142bd33e0.
SettingT<INISettingCollection> fPipboyVerticalHoldCount("fPipboyVerticalHoldCount:Pipboy", 3.0f);

// @f4 0x142bd3420
// src: PC_PDB_2019 0x142a90ca0: fPipboyVerticalHoldRate. One definition, two functions: its dynamic initializer 0x142a90ca0 and its atexit
// destructor 0x142bd3420.
SettingT<INISettingCollection> fPipboyVerticalHoldRate("fPipboyVerticalHoldRate:Pipboy", 8.0f);

// @f4 0x142bd3460
// src: PC_PDB_2019 0x142a90d10: fPipboyVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x142a90d10 and its atexit
// destructor 0x142bd3460.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMax("fPipboyVerticalScanDelayMax:Pipboy", 10.0f);

// @f4 0x142bd34a0
// src: PC_PDB_2019 0x142a90d80: fPipboyVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x142a90d80 and its atexit
// destructor 0x142bd34a0.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMin("fPipboyVerticalScanDelayMin:Pipboy", 3.0f);

// @f4 0x142bd34e0
// src: PC_PDB_2019 0x142a90df0: fPipboyVerticalScanRate. One definition, two functions: its dynamic initializer 0x142a90df0 and its atexit
// destructor 0x142bd34e0.
SettingT<INISettingCollection> fPipboyVerticalScanRate("fPipboyVerticalScanRate:Pipboy", 0.5f);

// @f4 0x142bd3630
namespace ns_atexit_uPipboyConstraintHeight {
// src: PC_PDB_2019 0x142a91110: uPipboyConstraintHeight. One definition, two functions: its dynamic initializer 0x142a91110 and its atexit
// destructor 0x142bd3630.
SettingT<INISettingCollection> uPipboyConstraintHeight("uPipboyConstraintHeight:Pipboy", 510u);
}   // namespace ns_atexit_uPipboyConstraintHeight

// @f4 0x142bd3670
namespace ns_atexit_uPipboyConstraintHeight_PowerArmor {
// src: PC_PDB_2019 0x142a91170: uPipboyConstraintHeight_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91170 and its atexit
// destructor 0x142bd3670.
SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor("uPipboyConstraintHeight_PowerArmor:Pipboy", 380u);
}   // namespace ns_atexit_uPipboyConstraintHeight_PowerArmor

// @f4 0x142bd36b0
namespace ns_atexit_uPipboyConstraintTLX {
// src: PC_PDB_2019 0x142a911d0: uPipboyConstraintTLX. One definition, two functions: its dynamic initializer 0x142a911d0 and its atexit
// destructor 0x142bd36b0.
SettingT<INISettingCollection> uPipboyConstraintTLX("uPipboyConstraintTLX:Pipboy", 75u);
}   // namespace ns_atexit_uPipboyConstraintTLX

// @f4 0x142bd36f0
namespace ns_atexit_uPipboyConstraintTLX_PowerArmor {
// src: PC_PDB_2019 0x142a91230: uPipboyConstraintTLX_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91230 and its atexit
// destructor 0x142bd36f0.
SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor("uPipboyConstraintTLX_PowerArmor:Pipboy", 160u);
}   // namespace ns_atexit_uPipboyConstraintTLX_PowerArmor

// @f4 0x142bd3730
namespace ns_atexit_uPipboyConstraintTLY {
// src: PC_PDB_2019 0x142a91290: uPipboyConstraintTLY. One definition, two functions: its dynamic initializer 0x142a91290 and its atexit
// destructor 0x142bd3730.
SettingT<INISettingCollection> uPipboyConstraintTLY("uPipboyConstraintTLY:Pipboy", 95u);
}   // namespace ns_atexit_uPipboyConstraintTLY

// @f4 0x142bd3770
namespace ns_atexit_uPipboyConstraintTLY_PowerArmor {
// src: PC_PDB_2019 0x142a912f0: uPipboyConstraintTLY_PowerArmor. One definition, two functions: its dynamic initializer 0x142a912f0 and its atexit
// destructor 0x142bd3770.
SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor("uPipboyConstraintTLY_PowerArmor:Pipboy", 160u);
}   // namespace ns_atexit_uPipboyConstraintTLY_PowerArmor

// @f4 0x142bd37b0
namespace ns_atexit_uPipboyConstraintWidth {
// src: PC_PDB_2019 0x142a91350: uPipboyConstraintWidth. One definition, two functions: its dynamic initializer 0x142a91350 and its atexit
// destructor 0x142bd37b0.
SettingT<INISettingCollection> uPipboyConstraintWidth("uPipboyConstraintWidth:Pipboy", 725u);
}   // namespace ns_atexit_uPipboyConstraintWidth

// @f4 0x142bd37f0
// src: PC_PDB_2019 0x142a913b0: uPipboyConstraintWidth_PowerArmor. One definition, two functions: its dynamic initializer 0x142a913b0 and its atexit
// destructor 0x142bd37f0.
SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor("uPipboyConstraintWidth_PowerArmor:Pipboy", 555u);
