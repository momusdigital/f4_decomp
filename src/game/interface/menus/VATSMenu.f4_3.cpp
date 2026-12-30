// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <memory>
#include "shared/NiColorA.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSConstructibleObject.h"
#include "types/BGSBodyPart.h"

// @f4 0x140bd69b0  game/interface/menus/VATSMenu.cpp:1313
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_VATSMenuPrivate_VatsMenuObj_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSFixedStringCS : public BSFixedString {
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObj);
};

class BSInputEnableLayer {
public:
    uint32_t DecRef();

    uint32_t uiLayerID;
    uint32_t uiRefCount;
};

template <>
struct BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer> {
    static void Release(BSInputEnableLayer* apObj) {
        if (apObj && apObj->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(apObj, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        RefCount<T>::Release(pObject);
    }

    T* pObject;
};

template <class T>
class BSTOptional {
public:
    ~BSTOptional() {
        if (bValid) {
            reinterpret_cast<T*>(Storage.aData)->~T();
            bValid = false;
        }
    }

    union {
        uint64_t uiAlign;
        uint8_t aData[sizeof(T)];
    } Storage;
    bool bValid;
};

template <>
class BSTOptional<bool> {
public:
    bool Value;
    bool bValid;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        uint8_t aLocal[8];
    } Buffer;
};

template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() {
        return uiUsingInternalBuffer ? static_cast<void*>(Buffer.aLocal) : Buffer.pHeap;
    }

    void Deallocate() {
        reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        uint8_t aLocal[LOCAL_SIZE];
    } Buffer;
};

inline void* GetArrayBuffer(BSTArrayHeapAllocator& aAlloc) {
    return aAlloc.data;
}

template <uint32_t LOCAL_SIZE>
inline void* GetArrayBuffer(BSTSmallArrayHeapAllocator<LOCAL_SIZE>& aAlloc) {
    return aAlloc.QBuffer();
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (GetArrayBuffer(*this)) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t, uint32_t) {}
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

template <uint32_t INDEX_BITS = 21, uint32_t AGE_BITS = 5>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

namespace Scaleform {
    template <class T>
    class Ptr {
    public:
        ~Ptr() {
            if (pObject) {
                pObject->Release();
            }
        }

        T* pObject;
    };

    namespace GFx {
        class Movie {
        public:
            void Release();
        };

        class FunctionHandler {
        public:
            virtual ~FunctionHandler();
            uint32_t uiRefCount;
        };

        class Value {
        public:
            class ObjectInterface {
            public:
                void ObjectRelease(Value* apVal, void* apData);
            };

            enum ValueType {
                VT_Undefined = 0,
                VT_ManagedBit = 0x40
            };

            union ValueUnion {
                void* pData;
                double Number;
                int32_t Int;
                uint32_t UInt;
                bool Boolean;
            };

            bool IsManagedValue() const {
                return (Type & VT_ManagedBit) != 0;
            }

            ~Value() {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;
        };
    }
}

class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    void UnregisterCodeObject(Scaleform::GFx::Value& aCodeObj);
};

class BSGFxFunctionBase;

class UsesBSGFXFunctionHandler {
public:
    ~UsesBSGFXFunctionHandler();

    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> pFunctionsA;
};

class BSGFxObject
    : public Scaleform::GFx::Value
    , public UsesBSGFXFunctionHandler {
};

struct ApplyColorUpdateEvent;
class WeaponFiredEvent;
struct TESContainerChangedEvent;
class HUDPerkVaultBoySwfDisplayEvent;
class ShowingVATSCritAnim;
class QuickContainerStateEvent;
class TESObjectREFR;
class TESBoundObject;
class QueuedFile;
class NiAVObject;
class NiNode;
class VatsEffectTarget;
class ImageSpaceModifierInstance;
class VATSCommand;

namespace BGSInventoryListEvent {
    struct Event;
}
namespace InventoryInterface {
    struct FavoriteChangedEvent;
}
namespace FavoriteMgr_Events {
    struct ComponentFavoriteEvent;
}

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class T>
class BSTEventSource {
public:
    ~BSTEventSource();
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock Lock;
    BSTArray<BSTEventSink<T>*> Sinks;
    BSTArray<BSTEventSink<T>*> PendingRegisters;
    BSTArray<BSTEventSink<T>*> PendingUnregisters;
    bool bNotifying;
};

template <class T>
class BSTSingletonSDM {
public:
    uint8_t uiSingletonByte;
};

namespace BSTGlobalEvent {
    struct KillSDMEvent;

    template <class T>
    class EventSource
        : public BSTEventSink<KillSDMEvent>
        , public BSTSingletonSDM<EventSource<T> >
        , public BSTEventSource<T> {
    };
}

class BSGFxDisplayObject : public BSGFxObject {
public:
    struct InitialDisplayState {
        float OriginalWidth;
        float OriginalHeight;
    };

    virtual ~BSGFxDisplayObject();

    BSGFxDisplayObject* pParentDisplayObject;
    InitialDisplayState InitialState;
};

template <class T>
class NiRect {
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};


class __declspec(align(16)) NiPoint4 {
public:
    float x;
    float y;
    float z;
    float w;
};


struct UIShaderColors {
    NiRect<float> BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int32_t EnabledStates;
};

class BSGFxShaderFXTarget
    : public BSGFxDisplayObject
    , public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();

    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;
    int32_t eHUDColorType;
    int32_t eBackgroundColorType;
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();

    uint32_t uiCurrInputTimeCount;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}

    bool InputEventHandlingEnabled;
};

class BSInputEventSingleUser
    : public BSInputEventReceiver
    , public BSInputEventUser {
};

struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
};

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;

template <class T>
struct BSTValueEventTraits;

template <>
struct BSTValueEventTraits<HUDPerkVaultBoySwfDisplayEvent> {
    typedef HUDPerkVaultBoyData ValueType;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename BSTValueEventTraits<T>::ValueType> OptionalValue;
        bool EventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

template <>
inline BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink() {
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent->UnregisterSink(this);
    }
}

template <class T>
class BSTValueRequestEvent;

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    virtual ~BSTValueEventSource();

    BSTOptional<bool> OptionalValue;
    BSSpinLock DataLock;
};

class ImageSpaceModifierInstance : public NiRefObject {
};

namespace VATSCamera {
    class BaseState;
    class IStateTransitionCallback;
    class CameraData;

    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    class BaseCamera {
    public:
        StateOutput CurrentStateData;
        StateOutput PrevStateData;
        BaseState* pCurrentState;
        IStateTransitionCallback* pStateTransitionCallback;
        NiNode* spRoot;
        float fTransitionDurationSec;
        float fTransitionElapsedSec;
        bool bApplyTransform;
        bool bStateFirstUpdate;
    };

    class Camera : public BaseCamera {
    public:
        ~Camera();

        CameraData* pData;
    };
}

class TaskQueueInterface {
public:
    void QueueVATSEffectDisable();
};

class VATS {
public:
    void DestroyVATSLight();
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    void* pEntries;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    void* pSentinel;
    void* pAllocator;
    void* pStorage;
};

template <class Key, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet {
public:
    uint64_t uiTableSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    void* pSentinel;
    void* pEntries;
    uint64_t uiTableHeader[2];
};

template <class Key, class Value>
class BSTHashMap {
public:
    uint64_t uiTableSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    void* pSentinel;
    void* pEntries;
    uint64_t uiTableHeader[2];
};

struct InventoryItemDisplayData {
    BSFixedString ItemName;
    uint32_t uiCount;
    uint32_t uiEquipState;
    uint32_t uiFilterFlag;
    bool bIsFavorite;
    bool bIsTaggedForSearch;
    bool bIsBetterThanEquipped;
    bool bIsLegendary;
};

struct QuickContainerStateData {
    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;
    BSPointerHandle<TESObjectREFR> hContainerRef;
    BSPointerHandle<TESObjectREFR> hInventoryRef;
    BSFixedStringCS AButtonText;
    BSFixedString ContainerName;
    BSFixedStringCS PerkButtonText;
    int32_t SelectedClipIndex;
    int32_t eMode;
    bool PerkButtonEnabled;
    bool IsNewContainer;
    bool AddedDroppedItems;
    bool IsLocked;
    bool ButtonAEnabled;
    bool ButtonXEnabled;
    bool RefreshContainerSize;
    bool ContainerActivated;
};

template <>
struct BSTValueEventTraits<QuickContainerStateEvent> {
    typedef QuickContainerStateData ValueType;
};

class FavoritesManager
    : public BSInputEventSingleUser
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public BSTEventSink<InventoryInterface::FavoriteChangedEvent>
    , public BSTSingletonSDM<FavoritesManager>
    , public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    TESBoundObject* StoredFavTypes[12];
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];
    BSTSet<const BGSConstructibleObject*> FavoriteModsA;
    BSTHashMap<const TESBoundObject*, uint32_t> FavoritedComponents;
    BSTSmallArray<int32_t, 12> WeaponLoadedAmmo;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;
    bool AllowStimpakUse;
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

namespace VATSMenuPrivate {
    class VatsMenuObj;

    class GameState {
    public:
        float fWorldFOV;
        float fActionPointRestoreMult;
        bool bCullFirstPerson;
        bool bCullBloodSplatter;
    };

    class ASFunctionHandler : public SWFToCodeFunctionHandler {
    public:
        VatsMenuObj& refVatsMenuObj;
    };

    struct TargetHeading {
        uint32_t uiTargetIndex;
        float fHeadingOffset;
    };

    class PartInfo {
    public:
        const BGSBodyPart* pPart;
        NiAVObject* spPartObj;
        VatsEffectTarget* spVatsEffectTarget;
        uint32_t OcclusionResults[2];
        uint64_t hPartRaycast;
        float fPercentVisible;
        float fChanceToHit;
        float fChanceToHitMod;
        bool bChanceUIDirty;
        bool bRaycastSuccess;
    };

    struct ActionInfo {
        TESObjectREFR* spTarget;
        const BGSBodyPart* pPart;
        NiAVObject* spAimObj;
        int32_t eAction;
        uint32_t uiNumRoundsToFire;
        uint32_t uiLoadedAmmoCount;
        float fActionPointCost;
        float fChanceToHit;
        float fDamageMult;
        bool bAttackSuccess;
        bool bCritical;
    };

    class ThumbstickInputHandler {
    public:
        NiPoint2 Input;
        float fHeldTimeSec;
        bool bInputAllowed;
    };

    enum MenuStateIndex {
        MSI_NONE = 0
    };

    class VatsMenuObj
        : public BSGFxShaderFXTarget
        , public BSInputEventUser
        , public BSTEventSink<WeaponFiredEvent>
        , public BSTEventSink<TESContainerChangedEvent> {
    public:
        class FXPartInfo;

        virtual ~VatsMenuObj();

        Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
        Scaleform::GFx::Value ASCodeObj;
        GameState GState;
        ASFunctionHandler ASHandler;
        VATSCamera::Camera Camera;
        VATSCamera::StateOutput SavedCameraState;
        BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
        BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
        BSTSmallArray<bool, 26> BodyPartTargetableA;
        BSTSmallArray<std::unique_ptr<FXPartInfo>, 16> FXPartsA;
        BSTSmallArray<PartInfo, 16> TargetBodyPartsA;
        BSTSmallArray<BSTSmallArray<ActionInfo, 3>, 16> QueuedActions;
        uint32_t uiHeadingTargetIndex;
        uint32_t uiSelectedPartIndex;
        MenuStateIndex eStateIndex;
        NiPointer<ImageSpaceModifierInstance> spMenuImagespace;
        BSGFxShaderFXTarget ResistancesInstance;
        BSGFxShaderFXTarget ResistanceBracketsInstance;
        BSGFxShaderFXTarget ApplyCriticalInstance;
        BSGFxShaderFXTarget FourLeafInstance;
        BSTSmartPointer<BSInputEnableLayer> spInputLayer;
        BSTSmartPointer<VATSCommand> spPredictionCommand;
        BSTSmartPointer<VATSCommand> spPrevPlaybackCommand;
        ThumbstickInputHandler PartSelectionInput;
        ThumbstickInputHandler TargetSelectionInput;
        BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
        BSTValueEventSource<ShowingVATSCritAnim> ShowingCritAnimation;
        float fTransitionDurationSec;
        float fTransitionElapsedSec;
        float fTransitionBeginTimeMult;
        float fTransitionEndTimeMult;
        float fPrevActionPoints;
        float fPrevCriticalCharge;
        uint32_t uiPrevCriticalCount;
        float fPartChanceUpdateTimer;
        float fOccQueryIssueTimer;
        float fTargetSelectTimer;
        float fUpdateTargetsTimer;
        float MeleeMaxStraightLineDist;
        float MeleeMaxValidDistance;
        float MeleeMinDistToApplyDmgBonus;
        float MeleeDmgMultAtMaxDist;
        bool bWantFreeLook;
        bool bExitInputPressed;
        bool bCameraFocusedOnPart;
        bool bMeleeAttacking;
        bool bPlayerCoverPeeking;
    };
}

template <>
BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::~BSTArray();

template <>
BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >::~BSTArray();

template <>
void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896> >::DestructItems(uint32_t aStart, uint32_t aCount);

template <>
void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944> >::DestructItems(uint32_t aStart, uint32_t aCount);

// src: PC_PDB_2019 0x140bd69b0
VATSMenuPrivate::VatsMenuObj::~VatsMenuObj() {
    ASHandler.UnregisterCodeObject(*this);
    TaskQueueInterface_pInstance->QueueVATSEffectDisable();
    if (BSTSingletonSDMBase_pinstanceS_VATS) {
        BSTSingletonSDMBase_pinstanceS_VATS->DestroyVATSLight();
    }
    BSTSingletonSDMBase_pinstanceS_FavoritesManager->AllowStimpakUse = true;
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
