// Functions of game/ai/VATSEmotions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/NiTFlags.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3A.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "OBJ_REFR.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSLocation.h"
#include "types/ProjectileBeginUpdateEvent.h"
#include "types/Projectile.h"
#include "types/TESDeathEvent.h"

// @f4 0x1409dd880  game/ai/VATSEmotions.cpp:42
namespace ns_VATSFaceEmotionManager_ProcessEvent_VATSCommand {
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

enum SEX {
    kMale = 0,
    kFemale = 1
};

namespace ActionPoints {
enum Action {
    kAction_Sighting = 11
};
}

class BSStringPool { public: class Entry; };

class BSFixedString {
public:
    explicit BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

int BSsprintf(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);




class Actor;

class AIProcess {
public:
    bool TransitionToExpression(Actor& arActor, const BSFixedString& arExpression);
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // Member name inferred.
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};






class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class BGSInventoryList;


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};




class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;   // +300
    SEX GetSex() const;
};


class VATSCommand : public BSIntrusiveRefCounted {
public:
    ActionPoints::Action eAction;
};

class WeaponFiredEvent;
class TESHitEvent;
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class VATSCameraContext;

class VATS : public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent>,
             public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer> {
public:
    enum VATS_MODE_ENUM : int;
    // Member names inferred from the camera, command and actor routines.
    BSTArray<BSTSmartPointer<VATSCommand> > commands;
    VATS_MODE_ENUM mode;
    VATSCameraContext* cameraContext;
    uint32_t uiUnknown50;  // meaning unknown
    NiPointer<Projectile> firstProjectile;
    NiPointer<Projectile> lastProjectile;
    uint32_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint32_t uiUnknown88;  // meaning unknown
    NiPointer<Actor> spUnknown90;  // meaning unknown
    NiPointer<Actor> spAttacker;
};

extern "C" {
    extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
    extern const BSFixedString sSighting;  // sSighting
    extern const BSFixedString sShooting;  // sShooting
    extern const char* sexName_1;
}

namespace {

class VATSFaceEmotionManager : public BSTEventSink<VATSCommand> {
public:
    virtual BSEventNotifyControl ProcessEvent(const VATSCommand& arEvt, BSTEventSource<VATSCommand>* apEventSource);
};

// src: PC_PDB_2019 0x1409dd880
BSEventNotifyControl VATSFaceEmotionManager::ProcessEvent(const VATSCommand& arEvt, BSTEventSource<VATSCommand>*) {
    Actor* actor = BSTSingletonSDMBase_pinstanceS_VATS->spAttacker;
    NiPointer<Actor> spActor(actor);
    if (actor) {
        AIProcess* pProcess = actor->pCurrentProcess;
        if (pProcess) {
            if (arEvt.eAction == ActionPoints::kAction_Sighting) {
                bool transitioned = false;
                if (actor->GetSex() == kFemale) {
                    char buffer[256];  // Holds the prefixed expression name.
                    BSsprintf(buffer, sizeof(buffer), "%s%s", sexName_1, sSighting.QString());
                    transitioned = pProcess->TransitionToExpression(*actor, BSFixedString(buffer));
                }
                if (!transitioned)
                    pProcess->TransitionToExpression(*actor, sSighting);
            } else {
                bool transitioned = false;
                if (actor->GetSex() == kFemale) {
                    char buffer[256];  // Holds the prefixed expression name.
                    BSsprintf(buffer, sizeof(buffer), "%s%s", sexName_1, sShooting.QString());
                    transitioned = pProcess->TransitionToExpression(*actor, BSFixedString(buffer));
                }
                if (!transitioned)
                    pProcess->TransitionToExpression(*actor, sShooting);
            }
        }
    }
    return kContinue;
}

}
}   // namespace ns_VATSFaceEmotionManager_ProcessEvent_VATSCommand
