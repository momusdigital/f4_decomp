// Functions of game/ai/movement/MovementControllerNPC in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include "IMovementInterface.h"
#include "TESForm.h"
#include "types/BGSAction.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/IMovementMotionDrivenControl.h"
#include "types/MovementMessage.h"
#include "types/IMovementControllerDataTracker.h"

// @f4 0x140f27f00  game/ai/movement/MovementControllerNPC.cpp:803
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerNPC_RetrieveIdleData {
// src: PC_PDB_2019 0x140f27f00
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aFormID);
    uint8_t pad08[0x1a];
    uint8_t formType;
};
class TESIdleForm : public TESForm {};
struct IdleMovementData;

class BSFixedString
{
public:
    void* pData;
    ~BSFixedString();
};

class IMovementSelectIdle
{
public:
    enum MOVEMENT_IDLE_TYPE
    {
        kPrimary
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor, count, sizeof(T));
    }
    __forceinline ~BSTArray()
    {
        T* data = (T*)this->QBuffer();
        if (data)
        {
            uint32_t n = size;
            T* p = data;
            for (uint32_t i = 0; i < n; ++i, ++p)
                p->~T();
            this->Deallocate();
            size = 0;
        }
    }
};


namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData();
        uint8_t data[0x20];
    };
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator> clips;
        uint64_t interaction;
        BSFixedString name;
        uint32_t flags;
    };
}

bool InteractionUtils_GetInteractionDataForIdle(TESObjectREFR* apRef, const TESIdleForm& arIdle, const BSFixedString& arName, BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>& arData);

bool MovementTweenerAnimationUtils_GetAnimationMovementData_IdleMovementData(TESObjectREFR* apRef, const InteractionUtils::InteractionData* apData, IdleMovementData& arResult, bool abSecondary);

class MovementControllerNPC
{
public:
    virtual bool RetrieveIdleData(uint32_t aIdleFormIDC, BSFixedString const& arDynamicIdleNameC, IMovementSelectIdle::MOVEMENT_IDLE_TYPE const& arMovementType, IdleMovementData& arResultData) const;
    uint8_t pad08[0x58];
    TESObjectREFR* pActor;
};

bool MovementControllerNPC::RetrieveIdleData(uint32_t aIdleFormIDC, BSFixedString const& arDynamicIdleNameC, IMovementSelectIdle::MOVEMENT_IDLE_TYPE const& arMovementType, IdleMovementData& arResultData) const
{
    bool result = false;
    TESForm* form = TESForm::GetFormByNumericID(aIdleFormIDC);
    TESIdleForm* idle = (form && form->formType == 0x51) ? (TESIdleForm*)form : 0;
    BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator> interactionData(32);
    if (idle && InteractionUtils_GetInteractionDataForIdle(pActor, *idle, arDynamicIdleNameC, interactionData) && interactionData.size)
        result = MovementTweenerAnimationUtils_GetAnimationMovementData_IdleMovementData(pActor, (InteractionUtils::InteractionData*)interactionData.QBuffer(), arResultData, arMovementType != IMovementSelectIdle::kPrimary);
    return result;
}
}   // namespace ns_MovementControllerNPC_RetrieveIdleData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f28150  game/ai/movement/MovementControllerNPC.cpp:874
namespace ns_MovementControllerNPC_StopIdle {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};
class TESIdleForm;
class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 2 };
    struct Data { float fData; Data(float value) : fData(value) {} };
protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
public:
    virtual ~ActionInput();
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data actionData;
};
class ActionOutput {
public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(TESObjectREFR* ref, BGSAction* action, const Data& data)
        : ActionInput(kNormal, ref, action, 0, data), uiFlags(0) {}
    virtual ~BGSActionData() {}
    unsigned int uiFlags;
};
class TESActionData : public BGSActionData {
public:
    TESActionData(TESObjectREFR* ref, BGSAction* action, const Data& data) : BGSActionData(ref, action, data) {}
    virtual bool DoIt();
};
class IAnimationGraphManagerHolder {
public:
    bool SetGraphVariable(const BSFixedString&, float);
};
class TESFileArray;
class BGSDefaultObjectManager {
public:
    void* unk00;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    BGSAction* pObjectArray[394];
};
class MovementControllerNPC {
public:
    virtual bool StopIdle(float afIdleStopTime) const;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    TESObjectREFR* actor;
};
extern BSFixedString FixedStrings_strIdleStopTime;

// src: PC_PDB_2019 0x140f28150
bool MovementControllerNPC::StopIdle(float afIdleStopTime) const
{
    if (actor) {
        IAnimationGraphManagerHolder* holder = (IAnimationGraphManagerHolder*)((char*)actor + 0x48);
        holder->SetGraphVariable(FixedStrings_strIdleStopTime, afIdleStopTime);
        TESActionData actionData(actor, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[70], ActionInput::Data(0.0f));
        return actionData.DoIt();
    }
    return false;
}
}   // namespace ns_MovementControllerNPC_StopIdle

// @f4 0x140f28620  game/ai/movement/MovementControllerNPC.cpp:171
namespace ns_MovementControllerNPC_GetSprinting {
class BSFixedString {
    const char* value;
public:
    BSFixedString(const char*);
    ~BSFixedString();
};


class IMovementSetSprinting : public IMovementInterface {
public:
    virtual void SetSprinting(bool) = 0;
    virtual bool GetSprinting() const = 0;
};

extern BSFixedString IMovementSetSprinting_QClassType_typeString;
extern unsigned int IMovementSetSprinting_QClassType_local_static_guard;
void atexit_IMovementSetSprinting_QClassType_typeString();

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void UnknownMovementSlot1();
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI {
public:
    bool GetSprinting() const;
};

// src: PC_PDB_2019 0x140f28620
bool MovementControllerNPC::GetSprinting() const {
    if (!(IMovementSetSprinting_QClassType_local_static_guard & 1)) {
        IMovementSetSprinting_QClassType_local_static_guard |= 1;
        new (&IMovementSetSprinting_QClassType_typeString) BSFixedString("IMovementSetSprinting");
        atexit(atexit_IMovementSetSprinting_QClassType_typeString);
    }
    bool bResult = false;
    const IMovementSetSprinting* sprinting = static_cast<const IMovementSetSprinting*>(GetInterface(IMovementSetSprinting_QClassType_typeString));
    if (sprinting) {
        bResult = sprinting->GetSprinting();
    }
    return bResult;
}
}   // namespace ns_MovementControllerNPC_GetSprinting

// @f4 0x140f28c40  game/ai/movement/MovementControllerNPC.cpp:380
namespace ns_MovementControllerNPC_SetAIDriven {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetAIDriven();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28c40
void MovementControllerNPC::SetAIDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x0;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace ns_MovementControllerNPC_SetAIDriven

// @f4 0x140f28ce0  game/ai/movement/MovementControllerNPC.cpp:388
namespace ns_MovementControllerNPC_SetControlsDriven {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetControlsDriven();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28ce0
void MovementControllerNPC::SetControlsDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x1) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x1;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace ns_MovementControllerNPC_SetControlsDriven

// @f4 0x140f28e20  game/ai/movement/MovementControllerNPC.cpp:337
namespace ns_MovementControllerNPC_SetFlying {
// src: PC_PDB_2019 0x140f28e20 (MovementControllerNPC::SetFlying, Game/AI/Movement/MovementControllerNPC.cpp)
// Runs in the AI memory context (0x4c). When the flying flag changes and the controller is motion driven, the
// motion-driven controls are set up again.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: RTTI (IMovementMotionDrivenControl); slot names from the MovementControllerNPC vtable for this interface
class IMovementMotionDrivenControl
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();   // 01
    virtual void SetMotionDriven();      // 02
    virtual void SetAnimationDrivenAllowRotation();                // 03
    virtual bool IsMotionDriven();       // 04  reasoned: true for the motion-driven movement types
};

// src: PC_PDB_2019 (MovementControllerNPC: MovementControllerAI at 0, interfaces from 0x120)
class MovementControllerNPC
{
public:
    void SetFlying(bool abFlying);

    char MovementControllerAIBase[0x128];                     // 000 MovementControllerAI + IMovementMessageInterface
    IMovementMotionDrivenControl MotionDrivenControl;         // 128
    char OtherInterfaces[0x1a0 - 0x130];
    bool bFlying;                                             // 1a0
};

void MovementControllerNPC::SetFlying(bool abFlying)
{
    MemoryContextScope scope(0x4c);
    if (abFlying != bFlying)
    {
        bFlying = abFlying;
        if (MotionDrivenControl.IsMotionDriven())
            MotionDrivenControl.SetMotionDriven();
    }
}
}   // namespace ns_MovementControllerNPC_SetFlying

// @f4 0x140f28eb0  game/ai/movement/MovementControllerNPC.cpp:1219
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementControllerNPC_SaveGame {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The animation test takes the actor returned by the buffer as its only argument.
extern bool Actor_ShouldSaveAnimationData(const Actor *self);


namespace BSPathingStream { template <class T> struct Trait; }
class BSPathingStreamWrite {
public:
  virtual ~BSPathingStreamWrite();
  template <class T> bool Write(const T &arValue) { return BSPathingStream::Trait<T>::Write(*this, arValue); }
  virtual bool WriteFloat(float afValue);
  virtual void Reserved02();
  virtual void Reserved03();
  virtual bool WriteUInt(unsigned auiValue);
  virtual void Reserved05();
  virtual void Reserved06();
  virtual void Reserved07();
  virtual void Reserved08();
  virtual void Reserved09();
  virtual bool WriteBool(bool abValue);
};

namespace BSPathingStream {
template <> struct Trait<float> {
  static bool Write(BSPathingStreamWrite &arStream, const float &arValue) {
    return arStream.WriteFloat(arValue);
  }
};
template <> struct Trait<bool> {
  static bool Write(BSPathingStreamWrite &arStream, const bool &arValue) {
    return arStream.WriteBool(arValue);
  }
};
template <> struct Trait<unsigned> {
  static bool Write(BSPathingStreamWrite &arStream, const unsigned &arValue) {
    return arStream.WriteUInt(arValue);
  }
};
template <> struct Trait<NiPoint3> {
  static bool Write(BSPathingStreamWrite &arStream, const NiPoint3 &arValue) {
    arStream.Write(arValue.x);
    arStream.Write(arValue.y);
    return arStream.Write(arValue.z);
  }
};
}

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
  PathingStreamSaveGame(BGSSaveGameBuffer *apBuffer);
  virtual ~PathingStreamSaveGame();
  BGSSaveGameBuffer *pBuffer;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
  virtual ~MovementMessage();
  virtual unsigned GetMessageType() const;
  virtual unsigned GetClassType() const;
  virtual void Save(BSPathingStreamWrite &arStream) const;
};
class MovementMessagePlayIdle : public MovementMessage {};

extern unsigned MovementMessagePlayIdle_GetClassType();
extern unsigned MovementMessageWarpToLocation_GetClassType();

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  ~BSTSmartPointer() {
    T *pOld = pPtr;
    if (pOld) {
      if (_InterlockedDecrement(reinterpret_cast<long *>(&pOld->uiRefCount)) == 0)
        delete pOld;
    }
  }
  operator bool() const { return pPtr != 0; }
  T *get() const { return pPtr; }
  T *operator->() const { return get(); }
  T *pPtr;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  template <class T2, class Allocator2> BSTArray(const BSTArray<T2, Allocator2> &aOther);
  ~BSTArray() {
    if (QData()) {
      Destruct(QData(), size);
      this->Deallocate();
      size = 0;
    }
  }
  static void Destruct(T *apItems, unsigned auiCount) {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  T *QData() { return static_cast<T *>(this->QBuffer()); }
  const T *QData() const { return const_cast<BSTArray *>(this)->QData(); }
  unsigned QSize() const { return size; }
  bool QEmpty() const { return QSize() == 0; }
  T &operator[](unsigned auiIndex) { return QData()[auiIndex]; }
  const T &operator[](unsigned auiIndex) const { return QData()[auiIndex]; }
  const T *begin() const { return QEmpty() ? 0 : QData(); }
  const T *end() const { return QEmpty() ? 0 : QData() + QSize(); }
  void Clear() {
    if (QData()) {
      Destruct(QData(), size);
      size = 0;
    }
  }
  bool Reserve(unsigned auiCount) { return InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T)); }
  static void Construct(T *apDst, const T &arSrc) {
    new (apDst) T(arSrc);
  }
  unsigned Add(const T &aValue) {
    unsigned uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    if (uiIndex != 0xffffffff)
      Construct(&QData()[uiIndex], aValue);
    return uiIndex;
  }
  void Remove(unsigned auiIndex) {
    if (size == 1) {
      Clear();
    } else {
      QData()[auiIndex].~T();
      MoveItems(QData(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
      --size;
    }
  }
};

// The location copy and destruction calls receive the embedded location as their first argument.
extern void BSPathingLocation_ctor_2(BSPathingLocation *self, const BSPathingLocation &aRhs);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern void BSPathingLocation_Write(const BSPathingLocation *self, BSPathingStreamWrite &aStream);

struct OptWarpToMessage {
  BSPathingLocation Location;
  NiPoint3 Angle;
  unsigned uiMessageCount;
  OptWarpToMessage(const OptWarpToMessage &aRhs) {
    BSPathingLocation_ctor_2(&Location, aRhs.Location);
    Angle = aRhs.Angle;
    uiMessageCount = aRhs.uiMessageCount;
  }
  ~OptWarpToMessage() { BSPathingLocation_dtor(&Location); }
};

namespace {
struct SaveArbiter {
  BSPathingStreamWrite *pStream;
};
struct SaveAgent {
  BSPathingStreamWrite *pStream;
};
}

class MovementControllerAI : public BSIntrusiveRefCounted {
public:
  class ActiveArbiterSmartPtr;
  class ActiveAgentSmartPtr;
  typedef BSTArray<ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> > ActiveArbiterArray;
  typedef BSTArray<ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> > ActiveAgentArray;

  virtual ~MovementControllerAI();
  ActiveArbiterArray spArbitersA;
  ActiveAgentArray spAgentsA;
  char Interfaces[0x120 - 0x48];
};

// Each call takes the active array and the address of its stream visitor.
extern int BSTArray_ForEach_ActiveArbiterSmartPtr(const MovementControllerAI::ActiveArbiterArray *self, SaveArbiter &functor);
extern int BSTArray_ForEach_SaveAgent(const MovementControllerAI::ActiveAgentArray *self, const SaveAgent &functor);

template <class MessageArray>
__forceinline void SaveMessages(BSPathingStreamWrite &arStream, const MessageArray &arMessages) {
  unsigned uiMessageCount = arMessages.QSize();
  arStream.Write(uiMessageCount);
  for (unsigned i = 0; i < uiMessageCount; ++i) {
    const BSTSmartPointer<MovementMessage> &rspMessage = arMessages[i];
    if (rspMessage) {
      arStream.Write(rspMessage->GetClassType());
      rspMessage->Save(arStream);
    } else {
      arStream.Write(0u);
    }
  }
}

template <class WarpArray>
__forceinline void SaveWarpMessages(BSPathingStreamWrite &arStream, const WarpArray &arWarpToMessages) {
  unsigned uiWarpCount = arWarpToMessages.QSize();
  arStream.Write(uiWarpCount);
  for (unsigned i = 0; i < uiWarpCount; ++i) {
    const OptWarpToMessage &rMessage = arWarpToMessages[i];
    BSPathingLocation_Write(&rMessage.Location, arStream);
    arStream.Write(rMessage.Angle);
    arStream.Write(rMessage.uiMessageCount);
  }
}

class MovementControllerNPC : public MovementControllerAI {
public:
  char aInterfaces[0x150 - 0x120];
  BSSpinLock MessageLock;
  BSTArray<BSTSmartPointer<MovementMessage>, BSTArrayHeapAllocator> spMessagesA;
  BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
  BSTSmartPointer<MovementMessagePlayIdle> spIdleMessage;
  Actor *pActor;
  unsigned eMovementType;
  unsigned eQueuedChange;
  bool bFlying;
  bool bControlsDriven;
  bool bDirectControl;
  bool bPlannerDirectControl;
  bool bSetLoaded;
  bool bFullSetLoaded;
  bool bStaticPath;
  bool bCurrentlyInSmallDeltaUpdate;

  void SaveGame(BGSSaveFormBuffer &arStream) const;
};

// src: PC_PDB_2019 0x140f28eb0
void MovementControllerNPC::SaveGame(BGSSaveFormBuffer &arStream) const {
  PathingStreamSaveGame saveStream(&arStream);
  Actor *pSavedActor = arStream.GetActor();
  if (pSavedActor && Actor_ShouldSaveAnimationData(pSavedActor)) {
    SaveMessages(saveStream, spMessagesA);
    SaveWarpMessages(saveStream, WarpToMessagesA);
  } else {
    BSTArray<BSTSmartPointer<MovementMessage>, BSScrapArrayAllocator> messagesToSave(spMessagesA);
    BSTArray<OptWarpToMessage, BSScrapArrayAllocator> warpToMessagesToSave;
    warpToMessagesToSave.Reserve(WarpToMessagesA.QSize());
    const OptWarpToMessage *pBegin = WarpToMessagesA.begin(), *pEnd = WarpToMessagesA.end();
    for (const OptWarpToMessage *pMessage = pBegin; pMessage != pEnd; ++pMessage)
      warpToMessagesToSave.Add(*pMessage);

    unsigned uiClassType = MovementMessagePlayIdle_GetClassType();
    for (unsigned i = 0; i < messagesToSave.QSize(); ++i) {
      if (messagesToSave[i] && messagesToSave[i]->GetClassType() == uiClassType) {
        messagesToSave.Remove(i);
        for (unsigned j = 0; j < warpToMessagesToSave.QSize(); ++j) {
          if (warpToMessagesToSave[j].uiMessageCount > i)
            --warpToMessagesToSave[j].uiMessageCount;
        }
        --i;
      }
    }
    if (uiClassType == MovementMessageWarpToLocation_GetClassType())
      warpToMessagesToSave.Clear();
    SaveMessages(saveStream, messagesToSave);
    SaveWarpMessages(saveStream, warpToMessagesToSave);
  }

  saveStream.Write(eMovementType);
  saveStream.Write(bFlying);
  saveStream.Write(bControlsDriven);
  saveStream.Write(bDirectControl);
  saveStream.Write(bPlannerDirectControl);
  saveStream.Write(bSetLoaded);
  saveStream.Write(bFullSetLoaded);
  saveStream.Write(bStaticPath);

  saveStream.Write(spArbitersA.size);
  SaveArbiter saveArbiters;
  saveArbiters.pStream = &saveStream;
  BSTArray_ForEach_ActiveArbiterSmartPtr(&spArbitersA, saveArbiters);
  saveStream.Write(spAgentsA.size);
  SaveAgent saveAgents;
  saveAgents.pStream = &saveStream;
  BSTArray_ForEach_SaveAgent(&spAgentsA, saveAgents);

  if (pSavedActor && Actor_ShouldSaveAnimationData(pSavedActor)) {
    saveStream.Write(true);
    if (spIdleMessage) {
      saveStream.Write(true);
      spIdleMessage->Save(saveStream);
    } else {
      saveStream.Write(false);
    }
  } else {
    saveStream.Write(false);
  }
}
}   // namespace ns_MovementControllerNPC_SaveGame
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140f29510  game/ai/movement/MovementControllerNPC.cpp:1274
namespace ns_MovementControllerNPC_LoadGame {
class BSPathingStreamRead {
public:
  void Read(unsigned &value) { DoRead(value); }
  void Read(bool &value) { DoRead(value); }
  void Read(float &value) { DoRead(value); }
  void Read(NiPoint3 &value) {
    Read(value.x);
    Read(value.y);
    Read(value.z);
  }
  virtual bool DoRead(bool &);
  virtual bool DoRead(char &);
  virtual bool DoRead(unsigned char &);
  virtual bool DoRead(short &);
  virtual bool DoRead(unsigned short &);
  virtual bool DoRead(int &);
  virtual bool DoRead(unsigned &);
  virtual bool DoRead(__int64 &);
  virtual bool DoRead(unsigned __int64 &);
  virtual bool DoRead(float &);
  virtual bool DoRead(BSFixedString &);
  virtual ~BSPathingStreamRead();
};
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *);
  virtual ~PathingStreamLoadGame();
  virtual unsigned GetDynamicDataVersionNumber() const;
  BGSLoadGameBuffer *apLoadGameBuffer;
};
class MovementMessage {
public:
  virtual ~MovementMessage();
  virtual unsigned GetMessageType() const;
  virtual unsigned GetClassType() const;
  virtual void Write(class BSPathingStreamWrite &) const;
  virtual void Read(BSPathingStreamRead &);
  volatile long uiRefCount;
};
class MovementMessagePlayIdle : public MovementMessage {
public:
  MovementMessagePlayIdle();
  char idleData[0xb8 - 0x10];
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPointer;
  void Set(T *next) {
    T *old = pPointer;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      pPointer = next;
      if (old && !_InterlockedDecrement(&old->uiRefCount))
        delete old;
    }
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool SetSize(unsigned count);
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  BSNavmeshInfo* pNavMesh;
  void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void Read(BSPathingStreamRead &);
};
struct OptWarpToMessage {
  BSPathingLocation Location;
  NiPoint3 Angle;
  unsigned uiMessageCount;
  void Read(BSPathingStreamRead &stream) {
    Location.Read(stream);
    stream.Read(Angle);
    stream.Read(uiMessageCount);
  }
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual bool RegisterInterface(const BSFixedString &,
                                 struct IMovementInterface &);
  virtual IMovementInterface *GetInterface(const BSFixedString &);
  virtual const IMovementInterface *GetInterface(const BSFixedString &) const;
  char controllerData[0x150 - 8];
  BSSpinLock MessageLock;
  BSTArray<BSTSmartPointer<MovementMessage>> spMessagesA;
  BSTArray<OptWarpToMessage> WarpToMessagesA;
  BSTSmartPointer<MovementMessagePlayIdle> spIdleMessage;
  Actor *pActor;
  enum MOVEMENT_TYPE { MOTION_DRIVEN = 1 };
  MOVEMENT_TYPE eMovementType;
  unsigned eQueuedChange;
  bool bFlying, bControlsDriven, bDirectControl, bPlannerDirectControl,
      bSetLoaded, bFullSetLoaded, bStaticPath;
  void LoadGame(BGSLoadFormBuffer &arStream);

private:
  void ForceCurrentMovementType(MOVEMENT_TYPE);
};
struct LoadAgent {
  MovementControllerNPC *pController;
};
struct LoadArbiter {
  MovementControllerNPC *pController;
};
template <class T, template <class> class Policy, unsigned N>
class BSTPathingFactoryManager {
public:
  static bool Read(BSPathingStreamRead &, BSTSmartPointer<T, Policy> &);
};
extern void ForEachArbiterInPathingStream_LoadArbiter(LoadArbiter &, BSPathingStreamRead &);
extern void ForEachAgentInPathingStream_LoadAgent(LoadAgent &, BSPathingStreamRead &);
extern BSFixedString IMovementSetTweener_TypeString;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned value) : saved(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x140f29510
void MovementControllerNPC::LoadGame(BGSLoadFormBuffer &arStream) {
  MemoryContext context(76);
  PathingStreamLoadGame loadStream(&arStream);
  unsigned messageCount;
  loadStream.Read(messageCount);
  spMessagesA.SetSize(messageCount);
  for (unsigned i = 0; i < messageCount; ++i)
    BSTPathingFactoryManager<MovementMessage, BSTSmartPointerIntrusiveRefCount,
                             64>::Read(loadStream, spMessagesA[i]);

  unsigned warpCount;
  loadStream.Read(warpCount);
  WarpToMessagesA.SetSize(warpCount);
  for (unsigned i = 0; i < warpCount; ++i)
    WarpToMessagesA[i].Read(loadStream);
  unsigned temp;
  loadStream.Read(temp);
  eMovementType = static_cast<MOVEMENT_TYPE>(temp);
  loadStream.Read(bFlying);
  loadStream.Read(bControlsDriven);
  loadStream.Read(bDirectControl);
  loadStream.Read(bPlannerDirectControl);
  loadStream.Read(bSetLoaded);
  loadStream.Read(bFullSetLoaded);
  loadStream.Read(bStaticPath);
  ForceCurrentMovementType(eMovementType);
  LoadArbiter loadArbiters = {this};
  ForEachArbiterInPathingStream_LoadArbiter(loadArbiters, loadStream);
  LoadAgent loadAgents = {this};
  ForEachAgentInPathingStream_LoadAgent(loadAgents, loadStream);
  bool bshouldLoad = true;
  loadStream.Read(bshouldLoad);
  if (bshouldLoad) {
    spIdleMessage.Set(0);
    bool breadIdleMessage = false;
    loadStream.Read(breadIdleMessage);
    if (breadIdleMessage) {
      spIdleMessage.Set(new MovementMessagePlayIdle());
      spIdleMessage.pPointer->Read(loadStream);
    }
  }
  if (eMovementType == MOTION_DRIVEN) {
    IMovementMotionDrivenControl *control =
        static_cast<IMovementMotionDrivenControl *>(
            GetInterface(IMovementSetTweener_TypeString));
    if (control)
      control->SetMotionDriven();
  }
  if (loadStream.GetDynamicDataVersionNumber() >= 2 &&
      loadStream.GetDynamicDataVersionNumber() < 4) {
    bool temp = false;
    loadStream.Read(temp);
  }
}
}   // namespace ns_MovementControllerNPC_LoadGame

// @f4 0x140f29c90  game/ai/movement/MovementControllerNPC.cpp:1716
namespace ns_MovementControllerNPC_HasNewPathMessage {
// src: PC_PDB_2019 0x140f29c90

namespace BSCRC32 {
enum ForceCaseMode { FCM_NONE = 0 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, unsigned int auiStart);
}

// MovementMessageNewPath::GetClassType's lazily computed type CRC (bss, runtime-initialized).
extern unsigned int MovementMessageNewPath_GetClassType_icrc;


class MovementMessageNewPath : public MovementMessage {
public:
    static unsigned int GetClassType() {
        if (MovementMessageNewPath_GetClassType_icrc == 0) {
            BSCRC32::GenerateCRC(MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", BSCRC32::FCM_NONE, 0);
        }
        return MovementMessageNewPath_GetClassType_icrc;
    }
};

template <class T>
struct BSTSmartPointer {
    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return this->data[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class MovementControllerNPC {
public:
    bool HasNewPathMessage() const;

    // MovementControllerAI and the six interface bases (0x000-0x150) are not modelled.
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
    IMovementControllerDataTracker* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    mutable BSSpinLock MessageLock;
    BSTArray<BSTSmartPointer<MovementMessage>, BSTArrayHeapAllocator> spMessagesA;
};

bool MovementControllerNPC::HasNewPathMessage() const
{
    BSAutoLock<BSSpinLock> lock(MessageLock);
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < spMessagesA.size; ++i) {
        MovementMessage* pMessage = spMessagesA[i].pObject;
        bFound = pMessage && pMessage->GetType() == MovementMessageNewPath::GetClassType();
    }
    return bFound;
}
}   // namespace ns_MovementControllerNPC_HasNewPathMessage

// @f4 0x140f2b8f0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_OptWarpToMessage {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};



// A point on a navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    NiPoint3 Position;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A request to warp to a location.  src: PC_PDB_2019 OptWarpToMessage
struct OptWarpToMessage {
    OptWarpToMessage(const BSPathingLocation& arLocation, const NiPoint3& arAngle, uint32_t auiMessageCount)
        : Location(arLocation), Angle(arAngle), uiMessageCount(auiMessageCount)
    {
    }

    BSPathingLocation Location;
    NiPoint3 Angle;
    uint32_t uiMessageCount;
};

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f2b8f0
class Unknown : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add<const BSPathingLocation&, const NiPoint3&, unsigned int>: appends a message and returns its index.
    // src: PC_PDB_2019 0x140f2b8f0
    uint32_t BSTArray_Add_OptWarpToMessage(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2);
};

uint32_t Unknown::BSTArray_Add_OptWarpToMessage(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(OptWarpToMessage));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<OptWarpToMessage*>(data) + index) OptWarpToMessage(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_OptWarpToMessage

// @f4 0x140f2baa0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_OptWarpToMessage_BSPathingLocation {
class BSPathingLocation;
extern void BSPathingLocation_ctor_2(BSPathingLocation*, const BSPathingLocation*);
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation& rhs) { BSPathingLocation_ctor_2(this, &rhs); }
};
struct OptWarpToMessage {
    BSPathingLocation Location;
    NiPoint3 Angle;
    unsigned uiMessageCount;
    OptWarpToMessage(const BSPathingLocation& location, const NiPoint3& angle, unsigned count)
        : Location(location), Angle(angle), uiMessageCount(count) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned, unsigned, P0, P1, P2);
};
template<> template<>
// src: PC_PDB_2019 0x140f2baa0
void BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::ConstructItems<
    const BSPathingLocation&, const NiPoint3&, unsigned>(
    unsigned aiStartIndex, unsigned aiCount, const BSPathingLocation& aP0,
    const NiPoint3& aP1, unsigned aP2)
{
    OptWarpToMessage* next = static_cast<OptWarpToMessage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) OptWarpToMessage(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_OptWarpToMessage_BSPathingLocation

// @f4 0x140f2de20  game/ai/movement/MovementControllerNPC.cpp:1134
namespace ns_LoadArbiter_operator_call {

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

void BSFixedString_ctor(BSFixedString* string);

class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40(bool* value);
};

void MovementArbiter_GetTypeFromSaveType(bool value, BSFixedString* string);

// A reference-counted object whose count sits at 0x08.
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual void GetPipelineStage();
    virtual void GetArbiterType();
    virtual void GetArbiterSaveType();
    virtual void RegisterWithController();
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init();
    virtual void UpdateSmallDelta();
    virtual void UpdateLargeDelta();
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame();
    virtual void LoadGame(BSPathingStreamRead* arg);

    uint32_t uiRefCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ptr {
public:
    Unknown_Ptr() : object(nullptr) {}
    ~Unknown_Ptr()
    {
        MovementArbiter* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount))) {
            delete held;
        }
    }
    Unknown_Ptr& operator=(MovementArbiter* other)
    {
        if (other != object) {
            MovementArbiter* old = object;
            if (other) {
                _InterlockedIncrement(reinterpret_cast<long*>(&other->uiRefCount));
            }
            object = other;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->uiRefCount))) {
                delete old;
            }
        }
        return *this;
    }

    MovementArbiter* object;
};

class Unknown_Value {
public:
    virtual void Unk00();
    virtual MovementArbiter* Create();
};

struct Unknown_Entry {
    const char* key;
    Unknown_Value* value;
    Unknown_Entry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

// A manager holding a hash table of values keyed by name, its entries in a buffer of its own.
class LocalUnknown {
public:
    Unknown_Entry* Find(const BSFixedString& key) const
    {
        Unknown_Entry* result = nullptr;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        if (entries) {
            Unknown_Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk14;
    Unknown_Entry* sentinel;
    Unknown_Entry buffer[32];
    Unknown_Entry* entries;
};

LocalUnknown* BSTSingletonImplicit_QInstance_MovementArbiter();

class UnknownCopy;
bool MovementControllerAI_GetMovementArbiter(UnknownCopy* owner, BSFixedString* name, Unknown_Ptr* out);

class Unknown {
public:
    UnknownCopy* unk00;

    int LoadArbiter_operator_call(BSPathingStreamRead* arg);
};

// Reads a flag from the argument and builds a name from it, then looks the object up by that name, first through the
// owner and then through the manager's table, and lets the object found read the argument.
int Unknown::LoadArbiter_operator_call(BSPathingStreamRead* arReadBuffer)
{
    int result = 1;
    BSFixedString arbiterType;
    BSFixedString_ctor(&arbiterType);
    bool ucarbiterType;
    arReadBuffer->Unk40(&ucarbiterType);
    MovementArbiter_GetTypeFromSaveType(ucarbiterType, &arbiterType);
    Unknown_Ptr sparbiter;
    if (!MovementControllerAI_GetMovementArbiter(unk00, &arbiterType, &sparbiter)) {
        MovementArbiter* found = nullptr;
        Unknown_Entry* entry = BSTSingletonImplicit_QInstance_MovementArbiter()->Find(arbiterType);
        if (entry) {
            Unknown_Value* value = entry->value;
            if (value) {
                found = value->Create();
            }
        }
        sparbiter = found;
    }
    if (sparbiter.object) {
        sparbiter.object->LoadGame(arReadBuffer);
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_LoadArbiter_operator_call
