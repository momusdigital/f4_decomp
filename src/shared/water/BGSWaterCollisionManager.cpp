// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/RemovedEntry.h"
#include "shared/SourceStruct.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "types/TESObjectCELL.h"
#include "types/BSTempEffectParticle.h"
#include "types/TaskQueueInterface.h"
#include "types/TESWaterForm.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "BSHandleRefObject.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "enums/BSContainer.h"
#include "types/hknpEventType.h"

// @f4 0x1407d66c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSWaterCollisionManager_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSWaterCollisionManager_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_3917b636_operator_call

// @f4 0x1407d6710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterCollisionManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSWaterCollisionManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_4b841932_operator_call

// @f4 0x1407d6760  shared/water/BGSWaterCollisionManager.cpp:115
namespace ns_BGSWaterCollisionManager_PlaySplashEffects_NiPoint3 {
class NiMatrix3 {
public:
  __m128 axes[3];
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  unsigned char bAssumeSuccess, eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(0), eState(0) {}
};
class TESWaterForm {
public:
  bool SuppressesSplashParticles() {
    typedef bool (*Predicate)(TESWaterForm *);
    return (*reinterpret_cast<Predicate **>(this))[32](this);
  }
};
struct PlayerCharacter {
  char actorData[0xb8];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
extern PlayerCharacter *pPlayer_2;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern const char *sSplashParticles_uValue_str;
extern const float fSplashSoundHeavy_uValue_str, fSplashSoundMedium_uValue_str, fSplashSoundLight_uValue_str, fSplashScale1_uValue_str,
    fSplashScale2_uValue_str, fSplashScale3_uValue_str, real_3f800000, real_3c23d70a;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
extern class BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition);
extern void BSAudioManager_GetSoundHandleByName(BSAudioManager *self, class BSSoundHandle &arHandle,
                          char const *apSoundName, float afDistance,
                          unsigned int auiUsageFlags, void *apData);
extern unsigned int BSSoundHandle_IsValid(BSSoundHandle const *self);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
extern class TESWaterForm *TESObjectCELL_GetWaterType(TESObjectCELL const *self);
extern float BSRandom_FloatTwoPi();
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern class BSTempEffectParticle *
BSTempEffectParticle_Spawn_NiMatrix3(class TESObjectCELL *apCell, float afLifetime,
              char const *apParticleFilename, class NiMatrix3 const &aRotation,
              class NiPoint3 const &aPosition, float afScale,
              unsigned int auiFlags, class NiAVObject *apFollowObject);
extern void TaskQueueInterface_QueueAddRipple(TaskQueueInterface *self, float afSize,
                          class NiPoint3 const &aLocation);
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

namespace BGSWaterCollisionManager {
// src: PC_PDB_2019 0x1407d6760
void PlaySplashEffects(float afSplashingBodySize,
                       const NiPoint3 &arSplashLocation) {
  BSSoundHandle waterSound;
  float scale = real_3f800000;
  float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), arSplashLocation);
  if (afSplashingBodySize > fSplashSoundHeavy_uValue_str) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterLarge", distance, 17, 0);
    scale = fSplashScale1_uValue_str;
  } else if (afSplashingBodySize > fSplashSoundMedium_uValue_str) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterMedium", distance, 17,
                  0);
    scale = fSplashScale2_uValue_str;
  } else if (afSplashingBodySize > fSplashSoundLight_uValue_str) {
    BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), waterSound, "CWaterSmall", distance, 17, 0);
    scale = fSplashScale3_uValue_str;
  }

  if (static_cast<unsigned char>(BSSoundHandle_IsValid(&waterSound))) {
    BSSoundHandle_SetPosition(&waterSound, arSplashLocation);
    BSSoundHandle_Play(&waterSound);
  }
  if (scale > 0 && pPlayer_2->GetParentCell() &&
      TESObjectCELL_GetWaterType(pPlayer_2->GetParentCell()) &&
      !TESObjectCELL_GetWaterType(pPlayer_2->GetParentCell())
           ->SuppressesSplashParticles()) {
    RotationMatrix result = RotationMatrix::aroundZ(-BSRandom_FloatTwoPi());
    NiMatrix3 rotation;
    rotation.axes[0] = result.x;
    rotation.axes[1] = result.y;
    rotation.axes[2] = result.z;
    BSTempEffectParticle_Spawn_NiMatrix3(pPlayer_2->GetParentCell(), real_3f800000, sSplashParticles_uValue_str,
                  rotation, arSplashLocation, scale, 1, 0);
  }
  TaskQueueInterface_QueueAddRipple(TaskQueueInterface_pInstance, real_3c23d70a, arSplashLocation);
}
} // namespace BGSWaterCollisionManager
}   // namespace ns_BGSWaterCollisionManager_PlaySplashEffects_NiPoint3

// @f4 0x1407d6c80  shared/water/BGSWaterCollisionManager.cpp:1518
namespace ns_BGSWaterCollisionManager_SetAllEnabled {
class BGSWaterUpdateI
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

class Node : public BGSWaterUpdateI
{
public:
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x18];
    Node* next;
};

extern Node* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BGSWaterCollisionManager_SetAllEnabled(bool abEnabled)
{
    Node* node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node)
    {
        if (!abEnabled)
        {
            node->unknown00c |= 1;
            node->unknown028();
        }
        else
            node->unknown00c &= 0xfffffffe;
        node = node->next;
    }
}
}   // namespace ns_BGSWaterCollisionManager_SetAllEnabled

// @f4 0x1407d77f0  shared/water/BGSWaterCollisionManager.cpp:106
void BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll();

void BGSWaterCollisionManager_Update(void)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll();
    return;
}

// @f4 0x1407d7800  shared/water/BGSWaterCollisionManager.cpp:784
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor_bhkNPCollisionObject {
void BSTArrayBase_ctor(BSTArrayBase* pArray);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);

extern const char BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy[];

namespace BSCurrent { class ActionArray; }




template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class Entry>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase()
        : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy), pEntries(0)
    {
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

template <class Key>
class BSTSet
{
public:
    struct Entry
    {
        Key key;
        Entry* pNext;
    };

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;
};

namespace BGSWaterCollisionManager {

class RefInWater;

class BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);
    virtual ~BGSWaterUpdateI();

    unsigned int uiFlags;                        // 0c
    BSTArray<RefInWater*> ObjectA;               // 10
    BGSWaterUpdateI* pNext;                      // 28
    TESWaterForm* pWaterType;                    // 30
    BSCurrent::ActionArray* pCurrents;           // 38
    NiPointer<bhkNPCollisionObject> spColObj;    // 40
    BSTSet<hknpBodyId*> RemovePostUpdate;        // 48
};

extern BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

// src: PC_PDB_2019 0x1407d7800
BGSWaterUpdateI::BGSWaterUpdateI(bhkNPCollisionObject* apColObj)
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(apColObj)
{
    BGSWaterUpdateI* pHead = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    bool bFound = false;
    for (BGSWaterUpdateI* p = pHead; p && !bFound; )
    {
        if (p == this)
            bFound = true;
        else
            p = p->pNext;
    }
    if (!bFound)
    {
        pNext = pHead;
        BGSWaterCollisionManager_BGSWaterUpdateI_pHead = this;
    }
}

}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor_bhkNPCollisionObject

// @f4 0x1407d78d0  shared/water/BGSWaterCollisionManager.cpp:790
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_dtor {
namespace BSCurrent {
class ActionArray;
}


class bhkNPCollisionObject {  // src: PC_PDB_2019 0x1407d78d0
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();  // src: reasoned name from the final reference release

    long refCount;
};

template <class T>
struct NiPointer {  // src: PC_PDB_2019 0x1407d78d0
    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    T* pointer;
};

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: PC_PDB_2019 0x1407d78d0
    struct Iterator {  // src: reasoned name for the array iterator
        explicit Iterator(T* item) : entry(item) {}

        T* entry;

        T& operator*() const { return *entry; }
        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        Iterator& operator++()
        {
            ++entry;
            return *this;
        }
    };

    Iterator Begin() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data));
    }

    Iterator End() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data) + base.size);
    }

    template <class Visitor>
    void ForEach(const Visitor& visitor) const
    {
        Iterator entry = Begin();
        Iterator& cursor = *std::addressof(entry);
        Iterator end = End();
        for (; cursor != end; ++cursor) {
            if (visitor(*cursor) != 1) {
                break;
            }
        }
    }

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};


template <class T>
struct BSTScatterTableBase {  // src: PC_PDB_2019 0x1407d78d0
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const T* sentinel;
    void* entries;
    void* allocator;
};

void BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(BSTScatterTableBase<hknpBodyId>*);

template <class T>
struct BSTSet {  // src: PC_PDB_2019 0x1407d78d0
    const void* emptyEntry;
    BSTScatterTableBase<T> table;
};

class BGSWaterCollisionManager {  // src: PC_PDB_2019 0x1407d78d0
public:
    class RefInWater;

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();

    protected:
        virtual void ResetAllWaterRefData() const;

        uint32_t uiFlags;
        BSTArray<RefInWater*> ObjectA;
        BGSWaterUpdateI* pNext;
        TESWaterForm* pWaterType;
        BSCurrent::ActionArray* pCurrents;
        NiPointer<bhkNPCollisionObject> spColObj;
        BSTSet<hknpBodyId> RemovePostUpdate;
    };
};

struct WaterRefVisitor {  // src: reasoned name for the array visitation callback
    int operator()(BGSWaterCollisionManager::RefInWater* ref) const;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
int BGSWaterCollisionManager_lambda_7caa45bb_operator_call(const WaterRefVisitor*, BGSWaterCollisionManager::RefInWater*);

inline int WaterRefVisitor::operator()(BGSWaterCollisionManager::RefInWater* ref) const
{
    return BGSWaterCollisionManager_lambda_7caa45bb_operator_call(this, ref);
}

// src: PC_PDB_2019 0x1407d78d0
BGSWaterCollisionManager::BGSWaterUpdateI::~BGSWaterUpdateI()
{
    ResetAllWaterRefData();

    BGSWaterUpdateI* previous = nullptr;
    for (BGSWaterUpdateI* update = BGSWaterCollisionManager_BGSWaterUpdateI_pHead; update; update = update->pNext) {
        if (update == this) {
            if (previous) {
                previous->pNext = pNext;
            } else {
                BGSWaterCollisionManager_BGSWaterUpdateI_pHead = pNext;
            }
            pNext = nullptr;
            break;
        }
        previous = update;
    }

    {
        WaterRefVisitor visitor;
        ObjectA.ForEach(visitor);
    }

    BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(&RemovePostUpdate.table);
    spColObj.Release();
    ObjectA.Clear();
    BSTArrayBase_dtor(&ObjectA.base);
    BSTArrayHeapAllocator_dtor(&ObjectA.allocator);
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_dtor

// @f4 0x1407d79e0  shared/water/BGSWaterCollisionManager.cpp:1022
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_BGSWaterUpdateI_RefreshCameraInWater() {}

// @f4 0x1407d79f0  shared/water/BGSWaterCollisionManager.cpp:836
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent(UnkObject* self, void* value) {
    self->unk38 = value;
}

// @f4 0x1407d7a00  shared/water/BGSWaterCollisionManager.cpp:818
// Reasoned: flag 1 at 0x0c; turning it on also notifies (virtual 0x28).
class BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual void OnEnabled(); // 0x28

    void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(bool on);

    uint32_t unk08;
    uint32_t flags; // 0x0c
};

void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled_Object::BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(bool on)
{
    if (on)
    {
        flags |= 1;
        OnEnabled();
    }
    else
        flags &= ~1u;
}

// @f4 0x1407d7a20  shared/water/BGSWaterCollisionManager.cpp:1291
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled {
struct Data
{
    uint8_t unk00[0x6c];
    int32_t index; // 0x6c, -1 when unset
};

Data* bhkNPCollisionObject_GetBody(void* source);

struct BGSWaterUpdateI
{
    bool BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled();

    uint8_t unk00[0xc];
    uint8_t flags;  // 0x0c
    uint8_t unk0D[0x33];
    void*   source; // 0x40
};

bool BGSWaterUpdateI::BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled()
{
    return !(flags & 1) && bhkNPCollisionObject_GetBody(source) && bhkNPCollisionObject_GetBody(source)->index + 1 != 0;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled

// @f4 0x1407d7a70  shared/water/BGSWaterCollisionManager.cpp:873
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList {
extern void* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;


class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        uint32_t uiFlags;
        uint8_t pad14[4];
        uint8_t ObjectA[24];
        BGSWaterUpdateI* pNext;
        void* pWaterType;
        void* pCurrents;
        uint8_t spColObj[8];
        uint8_t RemovePostUpdate[48];

        void RemoveFromList();
    };
};

// src: PC_PDB_2019 0x1407d7a70
void BGSWaterCollisionManager::BGSWaterUpdateI::RemoveFromList()
{
    BGSWaterUpdateI* prev = nullptr;
    BGSWaterUpdateI* cur = (BGSWaterUpdateI*)BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (cur)
    {
        if (cur == this)
        {
            BGSWaterUpdateI* next = pNext;
            if (prev)
                prev->pNext = next;
            else
                BGSWaterCollisionManager_BGSWaterUpdateI_pHead = next;
            pNext = nullptr;
            return;
        }
        prev = cur;
        cur = cur->pNext;
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList

// @f4 0x1407d7ac0  shared/water/BGSWaterCollisionManager.cpp:1107
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent {
// The data object: a qword at 0x00 and a count/index dword at 0x20.
struct hknpEventHandlerInput {
    uint64_t m_world;  // 0x00
    uint64_t m_solverData;  // 0x08
    uint64_t m_commandWriter;  // 0x10
    uint64_t m_simulationThreadContext;  // 0x18
    uint32_t m_bodiesAreReversed;  // 0x20
};

// The item: a qword, two dwords at 0x08 and a kind byte at 0x11.
struct Entry {
    uint64_t field00;    // 0x00
    uint32_t values[2];  // 0x08
    uint8_t field10;     // 0x10
    uint8_t mode;        // 0x11
};

void BGSWaterCollisionManager_BGSWaterUpdateI_Add(void* self, uint32_t value, uint64_t ptr);
void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(void* self, uint32_t value, uint64_t ptr);

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent(void* self, const hknpEventHandlerInput& arInput, Entry* arEvent)
{
    if (arEvent->mode == 0) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Add(self, arEvent->values[1 - arInput.m_bodiesAreReversed], arInput.m_world);
    } else if (arEvent->mode == 1) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Remove(self, arEvent->values[1 - arInput.m_bodiesAreReversed], arInput.m_world);
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent

// @f4 0x1407d7b10  shared/water/BGSWaterCollisionManager.cpp:904
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetAllEnabled {
extern "C" void* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

struct Node {
    void** vtable;
    uint32_t unk08;
    uint32_t flags;
    uint8_t unk10[0x18];
    Node* next;
};

extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_SetAllEnabled(bool abEnabled)
{
    Node* node = static_cast<Node*>(BGSWaterCollisionManager_BGSWaterUpdateI_pHead);
    if (node != nullptr) {
        do {
            if (abEnabled == 0) {
                void** vt = node->vtable;
                node->flags |= 1;
                typedef void (*Fn)(Node*);
                reinterpret_cast<Fn>(vt[5])(node);
            } else {
                node->flags &= 0xFFFFFFFE;
            }
            node = node->next;
        } while (node != nullptr);
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetAllEnabled

// @f4 0x1407d7b70  shared/water/BGSWaterCollisionManager.cpp:978
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll {
// src: PC_PDB_2019 0x1407d7b70

struct BGSWaterCollisionManager {
    struct BGSWaterUpdateI {
        static void UpdateAll(float afDeltaTime);
    };
};


struct Entry {
    uint64_t unk00;
    void* unk08;
};

struct Node {
    virtual void unk00() = 0;
    virtual void GetWaterHeight() = 0;
    virtual void RefreshCameraInWater() = 0;
    virtual bool IsEnabled() = 0;
    virtual void Update(float value) = 0;
    virtual void ResetAllWaterRefData() = 0;

    uint64_t data08;
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    Node* next;
};

struct State {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    __m128 unk0d0;
};

extern uint32_t BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;
extern uint32_t BGSWaterCollisionManager_FrameProcessedBodySet_uiFree;
extern uint32_t BGSWaterCollisionManager_FrameProcessedBodySet_uiLastFree;
extern Entry* BGSWaterCollisionManager_FrameProcessedBodySet_pTable;
extern float fSubmergedLODDistance_uValue_str;
extern float fBS2HkScaleSC_BGSWaterCollisionManager;
extern float fDistanceLODSquared;
extern float fSplashTimer;
extern __m128 vBS2HkScaleSC_BGSWaterCollisionManager;
extern __m128 DirectX_g_XMMask3;
extern __m128 PlayerPosition;
extern State* pPlayer_2;
extern Node* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(Entry* entry, Entry* other);

void BGSWaterCollisionManager::BGSWaterUpdateI::UpdateAll(float afDeltaTime)
{
    Entry* entries = BGSWaterCollisionManager_FrameProcessedBodySet_pTable;
    if (entries != 0) {
        uint32_t remaining = BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;
        while (remaining--) {
            if (entries->unk08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(entries, entries);
                entries->unk08 = 0;
            }
            ++entries;
        }
    } else {
        BGSWaterCollisionManager_FrameProcessedBodySet_uiSize = 0;
    }

    BGSWaterCollisionManager_FrameProcessedBodySet_uiFree = BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;
    BGSWaterCollisionManager_FrameProcessedBodySet_uiLastFree = BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;

    State* pState = pPlayer_2;
    float scale = fSubmergedLODDistance_uValue_str;
    float lod = scale * scale * fBS2HkScaleSC_BGSWaterCollisionManager;
    __m128 vec = _mm_mul_ps(pState->unk0d0, vBS2HkScaleSC_BGSWaterCollisionManager);
    PlayerPosition = _mm_and_ps(vec, DirectX_g_XMMask3);
    fDistanceLODSquared = lod;
    fSplashTimer = fSplashTimer - afDeltaTime;

    Node* node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node != 0) {
        if (node->IsEnabled())
            node->ResetAllWaterRefData();
        node = node->next;
    }

    node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node != 0) {
        if (node->IsEnabled())
            node->Update(afDeltaTime);
        node = node->next;
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll

// @f4 0x1407d7cb0  shared/water/BGSWaterCollisionManager.cpp:1031
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateCameraInWater {
class BGSWaterUpdateI {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t RefreshCameraInWater() = 0;
};

extern uint64_t BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BGSWaterCollisionManager_BGSWaterUpdateI_UpdateCameraInWater()
{
    const uint64_t value61 = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value61;
        for (;;) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(loopValue1);
            const uint64_t callResult241 = reinterpret_cast<BGSWaterUpdateI*>(loopValue1)->Invoke();
            if (!(static_cast<uint8_t>(callResult241) == 0)) {
                const uint64_t value311 = *reinterpret_cast<const uint64_t*>(loopValue1);
                reinterpret_cast<DispatchInterface_25*>(loopValue1)->RefreshCameraInWater();
            }
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x28);
            loopValue1 = value401;
            if (loopValue1 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateCameraInWater

// @f4 0x1407d7d30  shared/water/BGSWaterCollisionManager.cpp:918
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_Update {
class TESObjectCELL;
class hknpBSWorld;


namespace BSCurrent {
    class ActionArray;
}

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}


struct BSTScatterTableDefaultHashPolicy;

extern void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(const hknpBodyId &arKey, const hknpBodyId &arValue) throw();

template <class Key, class HashPolicy> class BSTSet {
public:
    struct Entry {
        Key kKey;
        Entry *pNext;
    };

    static bool AtOccupiedOrEnd(const Entry *apEntry, const Entry *apLast) { return apEntry >= apLast || apEntry->pNext; }

    class iterator {
    public:
        iterator(Entry *apEntry, Entry *apLast) : pCurrent(apEntry), pLast(apLast) {}
        Key operator*() const { return pCurrent->kKey; }
        void operator++() {
            do {
                ++pCurrent;
            } while (pCurrent < pLast && !pCurrent->pNext);
        }
        bool operator!=(const iterator &arRight) const { return pCurrent != arRight.pCurrent; }

    private:
        Entry *pCurrent;
        Entry *pLast;
    };

    iterator begin() {
        Entry *pentry = 0;
        Entry *plast = 0;
        if (pTable) {
            plast = pTable + uiSize;
            pentry = pTable;
            while (!AtOccupiedOrEnd(pentry, plast))
                ++pentry;
        }
        return iterator(pentry, plast);
    }

    iterator end() {
        Entry *plast = pTable ? pTable + uiSize : 0;
        return iterator(plast, plast);
    }

    template <class Functor> void ForEach(Functor aFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::kContinue;
        for (iterator it = begin(), last = end(); it != last && eresult == BSContainer::kContinue; ++it)
            eresult = aFunctor(*it);
    }

    void clear() {
        if (pTable) {
            Entry *pentry = pTable;
            unsigned int uicount = uiSize;
            while (uicount--) {
                if (pentry->pNext) {
                    BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(pentry->kKey, pentry->kKey);
                    pentry->pNext = 0;
                }
                ++pentry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char cPolicy[12];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pTerminator;
    void *pAllocator;
    Entry *pTable;
};

class bhkWorld {
public:
    char cData[0x60];
    hknpBSWorld *spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld *GetbhkWorld() const throw();
};

class TES {
public:
    TESObjectCELL *GetCurrentCell() throw();
};

extern TES *tes_2;

namespace BGSWaterCollisionManager {
    class RefInWater {
    public:
        bool Update(float afDeltaTime, float afWaterHeight, TESWaterForm *apWaterType, const BSCurrent::ActionArray *apCurrents,
                    bool abSwimmable, BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> &arBodyToRemoveSet) const throw();
    };

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();
        virtual float GetWaterHeight() const;
        virtual void RefreshCameraInWater();
        virtual bool IsEnabled() const;

    protected:
        virtual void Update(float afDeltaTime);
        virtual void ResetAllWaterRefData() const;
        virtual bool GetIsSwimmable() const;
        bool Remove(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld) throw();

    public:
        unsigned int uiFlags;
        BSTArray<RefInWater *, BSTArrayHeapAllocator> ObjectA;
        BGSWaterUpdateI *pNext;
        TESWaterForm *pWaterType;
        BSCurrent::ActionArray *pCurrents;
        void *spColObj;
        BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> RemovePostUpdate;
    };
}

// src: PC_PDB_2019 0x1407d7d30
void BGSWaterCollisionManager::BGSWaterUpdateI::Update(float afDeltaTime)
{
    float fwaterHeight = GetWaterHeight();
    unsigned int uicount = ObjectA.size;
    for (unsigned int i = 0; i < uicount; ++i) {
        RefInWater *pref = static_cast<RefInWater **>(ObjectA.data)[i];
        TESWaterForm *pwater = pWaterType;
        pref->Update(afDeltaTime, fwaterHeight, pwater, pCurrents, GetIsSwimmable(), RemovePostUpdate);
    }
    TESObjectCELL *pcell = tes_2->GetCurrentCell();
    hknpBSWorld *pworld = pcell ? pcell->GetbhkWorld()->spWorldNP : 0;
    RemovePostUpdate.ForEach([&](hknpBodyId aBodyId) -> BSContainer::ForEachResult {
        Remove(aBodyId, pworld);
        return BSContainer::kContinue;
    });
    RemovePostUpdate.clear();
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_Update

// @f4 0x1407d7f80  shared/water/BGSWaterCollisionManager.cpp:1024
// Returns a fixed byte-sized constant.
unsigned char BGSWaterCollisionManager_BGSWaterUpdateI_GetIsSwimmable() { return 1; }

// @f4 0x1407d8500  shared/water/BGSWaterCollisionManager.cpp:1299
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_ctor {
// src: PC_PDB_2019 0x1414c1bb0

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};


// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};


hknpWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* collisionObject);
hknpWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collisionObject);


// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkPlaceableWater : public BGSWaterUpdateI {
public:
    bhkPlaceableWater(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && bhkNPCollisionObject_GetWorld(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        bhkNPCollisionObject_AccessWorld(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkPlaceableWater");
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_ctor

// @f4 0x1407d85b0  shared/water/BGSWaterCollisionManager.cpp:1309
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_dtor {
namespace BGSWaterCollisionManager
{
class bhkPlaceableWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent();
void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(void* self);
void* bhkNPCollisionObject_GetWorld(void* p);
int* bhkNPCollisionObject_GetBodyId(void* p, int* out);
void* bhkNPCollisionObject_AccessWorld(void* p);
void* hknpWorld_getEventSignal_hknpBodyId(void* z, int zero, int index);
void* hkSignal2_unsubscribe_bhkPlaceableWater(void* set, bool* found, void* key, WaterCallback cb);

void BGSWaterCollisionManager_bhkPlaceableWater_dtor(BGSWaterCollisionManager::bhkPlaceableWater* self)
{
    self->BGSWaterCollisionManager::bhkPlaceableWater::bhkPlaceableWater();
    if (self->unk40 != 0)
    {
        if (bhkNPCollisionObject_GetWorld(self->unk40) != 0)
        {
            WaterCallback cb = { &BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            hkSignal2_unsubscribe_bhkPlaceableWater(
                hknpWorld_getEventSignal_hknpBodyId(bhkNPCollisionObject_AccessWorld(p), hknpEventType::TRIGGER, *bhkNPCollisionObject_GetBodyId(p, &out48)),
                &out40, self, cb);
        }
    }
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(self);
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_dtor

// @f4 0x1407d8660  shared/water/BGSWaterCollisionManager.cpp:1322
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_GetWaterHeight {
// Returns the node that owns the water plane.  src: traced callee
extern "C" void* bhkNPCollisionObject_GetBody(void* pObject);

// The component mask for the water plane's third lane.  src: data in the
// executable (0, 0, -1, 0)
extern "C" __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager[4];

// The placeable water object.  src: RTTI
// (BGSWaterCollisionManager::bhkPlaceableWater)
struct bhkPlaceableWater {
    uint8_t m_pad00[0x40];
    void* m_pField40;   // +0x40
};

// Returns the masked plane vector with its third lane broadcast.
// src: RTTI (bhkPlaceableWater, virtual function slot 1)
//
// `_mm_load_ps` on the aligned mask forces the mask into xmm0 first and leaves
// the plane vector as the `andps` memory operand, which is the game's order.
__m128 BGSWaterCollisionManager_bhkPlaceableWater_GetWaterHeight(bhkPlaceableWater* self)
{
    void* pNode = bhkNPCollisionObject_GetBody(self->m_pField40);

    __m128 kMask = _mm_load_ps(hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager);
    __m128 kValue = _mm_and_ps(kMask, *(const __m128*)((char*)pNode + 0x30));

    __m128 kPairs = _mm_or_ps(kValue, _mm_shuffle_ps(kValue, kValue, 0x4e));
    return _mm_or_ps(kPairs, _mm_shuffle_ps(kPairs, kPairs, 0xb1));
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_GetWaterHeight

// @f4 0x1407d86a0  shared/water/BGSWaterCollisionManager.cpp:1375
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_bhkPlaceableWater_RefreshCameraInWater() {}

// @f4 0x1407d86b0  shared/water/BGSWaterCollisionManager.cpp:1395
namespace ns_BGSWaterCollisionManager_bhkWaterfall_ctor {
// src: PC_PDB_2019 0x1414c1bb0

struct hknpEventType {
    enum Enum {
        TRIGGER_VOLUME // src: reasoned name from the event handler
    };
};


// src: PC_PDB_2019 0x1407d9cd0
template <class Input, class Event>
class hkSignal2 {
public:
    struct Slot;

    template <class Object, class Method>
    Slot* subscribe(Object* object, Method method, const char* name);
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};


hknpWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* collisionObject);
hknpWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collisionObject);


// src: PC_PDB_2019 0x1407d7800
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);

    void onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

protected:
    virtual void Update(float deltaTime);

    std::aligned_storage<48, 8>::type waterUpdateState;
    bhkNPCollisionObject* collisionObject; // src: reasoned name from the stored constructor argument
    std::aligned_storage<48, 8>::type waterUpdateStateTail;
};

class bhkWaterfall : public BGSWaterUpdateI {
public:
    bhkWaterfall(bhkNPCollisionObject* apColObj);
};
} // namespace BGSWaterCollisionManager

// src: PC_PDB_2019 0x1407d8500
BGSWaterCollisionManager::bhkWaterfall::bhkWaterfall(bhkNPCollisionObject* apColObj)
    : BGSWaterUpdateI(apColObj)
{
    if (collisionObject && bhkNPCollisionObject_GetWorld(collisionObject)) {
        bhkNPCollisionObject* waterCollision = collisionObject;
        bhkNPCollisionObject_AccessWorld(waterCollision)
            ->getEventSignal(hknpEventType::TRIGGER_VOLUME, waterCollision->GetBodyId())
            .subscribe(this, &BGSWaterUpdateI::onTriggerEvent, "bhkWaterfall");
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_ctor

// @f4 0x1407d8810  shared/water/BGSWaterCollisionManager.cpp:1416
// Clears the vector result and returns zero.
float BGSWaterCollisionManager_bhkWaterfall_GetWaterHeight()
{
    return 0.0f;
}

// @f4 0x1407d8820  shared/water/BGSWaterCollisionManager.cpp:1424
namespace ns_BGSWaterCollisionManager_bhkWaterfall_Update {
class ActionArray;
struct hknpBodyId {
    uint32_t value;
};

// Reference-counted handle target; its vtable and count live in the subobject at +0x20.
class NiRefObject {
public:
    virtual void Release();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;  // +8
};

class TESObjectREFR {
public:
    void* vtable;              // +0
    uint64_t SourceFiles_pArray;            // +8
    uint64_t unk10;            // +0x10
    uint64_t unk18;            // +0x18
    NiRefObject handleRef;    // +0x20
};

struct SmartPtr {
    TESObjectREFR* object;
};

class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI {
    public:
        virtual ~BGSWaterUpdateI();
        virtual void Update(float afDeltaTime) = 0;
        uint64_t unk08;
    };

    class bhkWaterfall : public BGSWaterUpdateI {
    public:
        virtual void Update(float afDeltaTime);  // src: PC_PDB_2019 0x1407d8820

        struct WaterBodyList {
            uint32_t capacityAndFlags;  // +0
            union {
                hknpBodyId inlineBody;
                hknpBodyId* bodyIds;
            };  // +8
            uint32_t bodyCount;  // +0x10
        };

        struct WaterUpdate {
            WaterBodyList bodies;  // +0
            uint32_t objectHandle; // +0x18
        };

        WaterUpdate** updates;      // +0x10
        uint64_t unk18;             // +0x18
        uint32_t updateCount;       // +0x20
        uint32_t unk24;             // +0x24
        uint64_t unk28;             // +0x28
        uint64_t unk30;             // +0x30
        const ActionArray* current; // +0x38
    };
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SmartPtr* out);
extern "C" void BGSWaterCollisionManager_ApplyCurrent(float delta, TESObjectREFR* target, hknpBodyId bodyId, const ActionArray& current);

void BGSWaterCollisionManager::bhkWaterfall::Update(float afDeltaTime) {
    uint32_t iSize = updateCount;
    if (iSize != 0) {
        int64_t remaining = iSize;
        uint64_t byteOffset = 0;
        do {
            WaterUpdate* update = *(WaterUpdate**)((char*)updates + byteOffset);
            const ActionArray* current = this->current;
            if (current != nullptr) {
                SmartPtr smart;
                smart.object = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&update->objectHandle, &smart);
                SmartPtr held = smart;
                if (held.object != nullptr) {
                    for (uint32_t bodyIndex = 0; bodyIndex < update->bodies.bodyCount; ++bodyIndex) {
                        const hknpBodyId* ids = (update->bodies.capacityAndFlags & 0x80000000u) != 0
                                                    ? &update->bodies.inlineBody
                                                    : update->bodies.bodyIds;
                        BGSWaterCollisionManager_ApplyCurrent(afDeltaTime, held.object, ids[bodyIndex], *current);
                    }

                    NiRefObject* ref = &held.object->handleRef;
                    if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0) {
                        ref->DeleteThis();
                    }
                }
            }
            byteOffset += 8;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_Update

// @f4 0x1407d8930  shared/water/BGSWaterCollisionManager.cpp:1414
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_bhkWaterfall_ResetAllWaterRefData() {}

// @f4 0x1407d8940  shared/water/BGSWaterCollisionManager.cpp:1415
// Returns false.
bool BGSWaterCollisionManager_bhkWaterfall_GetIsSwimmable() { return false; }

// @f4 0x1407d8d80  shared/water/BGSWaterCollisionManager.cpp:1488
namespace ns_BGSWaterCollisionManager_AutoWater_dtor {
namespace BGSWaterCollisionManager
{
class AutoWater
{
public:
    virtual void vm00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};
}

struct WaterCallback
{
    void (*fn)();
    int zero;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent();
void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(void* self);
void* bhkNPCollisionObject_GetWorld(void* p);
int* bhkNPCollisionObject_GetBodyId(void* p, int* out);
void* bhkNPCollisionObject_AccessWorld(void* p);
void* hknpWorld_getEventSignal_hknpBodyId(void* z, int zero, int index);
void* hkSignal2_unsubscribe_AutoWater(void* set, bool* found, void* key, WaterCallback cb);

void BGSWaterCollisionManager_AutoWater_dtor(BGSWaterCollisionManager::AutoWater* self)
{
    self->BGSWaterCollisionManager::AutoWater::AutoWater();
    if (self->unk40 != 0)
    {
        if (bhkNPCollisionObject_GetWorld(self->unk40) != 0)
        {
            WaterCallback cb = { &BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent, 0 };
            void* p = self->unk40;
            int out48;
            bool out40;
            hkSignal2_unsubscribe_AutoWater(
                hknpWorld_getEventSignal_hknpBodyId(bhkNPCollisionObject_AccessWorld(p), hknpEventType::TRIGGER, *bhkNPCollisionObject_GetBodyId(p, &out48)),
                &out40, self, cb);
        }
    }
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(self);
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_dtor

// @f4 0x1407d8e30  shared/water/BGSWaterCollisionManager.cpp:1505
namespace ns_BGSWaterCollisionManager_AutoWater_GetWaterHeight {
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager[4];

struct AutoWater {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t ObjectA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pNext;
    uint64_t pWaterType;
    uint64_t pCurrents;
    uint64_t spColObj;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t RemovePostUpdate_pTerminator;
    uint64_t unk68;
    uint64_t RemovePostUpdate_pTable;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    __m128 mask;
};

__m128 BGSWaterCollisionManager_AutoWater_GetWaterHeight(const AutoWater* state)
{
    const __m128 constant = _mm_load_ps(hkVector4fComparison_maskToComparison_16_BGSWaterCollisionManager);
    __m128 result = _mm_and_ps(constant, state->mask);
    __m128 shifted = _mm_shuffle_ps(result, result, 0x4e);
    result = _mm_or_ps(shifted, result);
    shifted = _mm_shuffle_ps(result, result, 0xb1);
    result = _mm_or_ps(shifted, result);
    return result;
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_GetWaterHeight

// @f4 0x1407d8e60  shared/water/BGSWaterCollisionManager.cpp:1496
namespace ns_BGSWaterCollisionManager_AutoWater_IsEnabled {
// src: reasoned name
struct AutoWater {
    char unknown000[0xc];
    uint8_t flags;
    char unknown00d[0x33];
    void* spColObj;

    bool BGSWaterCollisionManager_AutoWater_IsEnabled() const;
};

// True when flag 1 is clear and there is data.
bool AutoWater::BGSWaterCollisionManager_AutoWater_IsEnabled() const
{
    return !(flags & 1) && spColObj != 0;
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_IsEnabled

// @f4 0x1407d9320  shared/water/BGSWaterCollisionManager.cpp:764
// src: REASONED compares the selected object field with the supplied field.
bool CompareDwordAt18WithArgumentField0E(const uint32_t* fields, const uint32_t* expected) {
    return fields[6] == expected[0];
}

// @f4 0x1407d9330  shared/water/BGSWaterCollisionManager.cpp:770
namespace ns_BGSWaterCollisionManager_FindByBodyId {
struct hknpBodyId {
    uint32_t value;
};

struct BGSWaterCollisionManager {
    class RefInWater {
    public:
        struct BodyIdArray {
            uint32_t capacityAndFlags;
            uint32_t pad04;
            union {
                hknpBodyId* heapEntries;
                hknpBodyId localEntries[1];
            };
            uint32_t size;
        };

        BodyIdArray BodyIdA;
        uint32_t hRef;
        hknpBodyId CameraBodyId;
    };

    static bool FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x1407d9330
bool BGSWaterCollisionManager::FindByBodyId(RefInWater const* apObject1, hknpBodyId aBodyId)
{
    int index = -1;
    for (uint32_t i = 0; i < apObject1->BodyIdA.size && index == -1; ++i) {
        hknpBodyId const* entries = (apObject1->BodyIdA.capacityAndFlags & 0x80000000)
            ? apObject1->BodyIdA.localEntries
            : apObject1->BodyIdA.heapEntries;
        if (entries[i].value == aBodyId.value)
            index = static_cast<int>(i);
    }
    return index != -1;
}
}   // namespace ns_BGSWaterCollisionManager_FindByBodyId

// @f4 0x1407d94c0  shared/water/BGSWaterCollisionManager.cpp:940
namespace ns_BGSWaterCollisionManager_lambda_88d50a50_operator_call {
struct First;
struct Second;
struct Item;
void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(First* first, Item* item, Second* second);

// A callback's captured state.  src: reasoned name
struct Capture {
    First* first;
    Second** second;
};

// Hands each item to the captured state; always continues.
int BGSWaterCollisionManager_lambda_88d50a50_operator_call(const Capture* capture, Item* aBodyId)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_Remove(capture->first, aBodyId, *capture->second);
    return BSContainer::Continue;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_88d50a50_operator_call

// @f4 0x1407d9500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSWaterCollisionManager_lambda_8863b402_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSWaterCollisionManager_lambda_8863b402_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_8863b402_operator_call

// @f4 0x1407d9580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSWaterCollisionManager_lambda_4cca1c7e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSWaterCollisionManager_lambda_4cca1c7e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_4cca1c7e_operator_call

// @f4 0x1407d9610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterCollisionManager_lambda_f94e63a8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSWaterCollisionManager_lambda_f94e63a8_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_f94e63a8_operator_call

// @f4 0x1407d9660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterCollisionManager_lambda_f94e63a8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSWaterCollisionManager_lambda_f94e63a8_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_f94e63a8_helper_func_cdecl

// @f4 0x1407d96e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterCollisionManager_lambda_32451c1f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSWaterCollisionManager_lambda_32451c1f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_32451c1f_operator_call

// @f4 0x1407d9700  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSWaterCollisionManager_lambda_32451c1f_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1407d9830  bscore/BSTScatterTable.h:606
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1407d9920  bscore/bstarrayalg.h:197
namespace ns_Find_BGSWaterCollisionManager_RefInWater_hknpBodyId {
// Finds, from a start index on, the first element of an array that a test function accepts for a given value, and
// answers its index (-1 when there is none). Here: the water collision manager's references in water, tested
// against a physics body id.
// Names from the PDB (src: PDB 1.10.155): the Find template, QBuffer, BGSWaterCollisionManager::RefInWater, hknpBodyId and its
// handle value; the array is a private stand-in over include/ BSTArray.h until the BSTArray template arrives.


// src: PDB 1.10.155
class BGSWaterCollisionManager
{
public:
    class RefInWater;
};

// BSTArray<T, Allocator>: only what this function reads.
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Function, class Allocator, class Key>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Key& arValue, uint32_t aiStartIndex, Function* arFunctor)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = arArray.QSize();
    for (uint32_t i = aiStartIndex; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            index = i;
    }
    return index;
}

template uint32_t Find<BGSWaterCollisionManager::RefInWater*,
                       bool(const BGSWaterCollisionManager::RefInWater*, hknpBodyId), BSTArrayHeapAllocator,
                       hknpBodyId>(const BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>& array,
                                   const hknpBodyId& value, uint32_t startIndex,
                                   bool (*test)(const BGSWaterCollisionManager::RefInWater*, hknpBodyId));
}   // namespace ns_Find_BGSWaterCollisionManager_RefInWater_hknpBodyId

// @f4 0x1407d99b0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSWaterCollisionManager_RefInWater_bool {
template<class T> struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* items() const { return static_cast<T*>(data); }
};
uint32_t Find_BGSWaterCollisionManager(PointerArray<void*>* arArray, const uint32_t* arValue, uint32_t start,
    bool (*arFunctor)(void* item, uint32_t* arValue))
{
    uint32_t size = arArray->size;
    uint32_t result = 0xffffffff;
    for (uint32_t i = start; i < size && result == 0xffffffff; ++i)
    {
        uint32_t current = *arValue;
        if (arFunctor(arArray->items()[i], &current))
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BGSWaterCollisionManager_RefInWater_bool

// @f4 0x1407d9a30  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_BGSWaterCollisionManager {
struct Item;
struct Context;

uint32_t BGSWaterCollisionManager_lambda_7caa45bb_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_BGSWaterCollisionManager(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSWaterCollisionManager_lambda_7caa45bb_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSWaterCollisionManager

// @f4 0x1407d9aa0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_88d50a50 {
extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(void* ctx, uint32_t key, void* extra);
struct Ctx {
    void* p0;
    void** p8;
};
struct Entry {
    uint32_t key;
    uint32_t pad04;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x1407d9aa0
void TraverseEntries(Table* table, Ctx* arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Remove(arFunctor->p0, it.cur->key, *arFunctor->p8);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_88d50a50

// @f4 0x1407d9b40  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_88d50a50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}



// The physics world.  src: RTTI
class hknpBSWorld;

// The water collision manager.  src: modding community (Buffout 4 PDB, name)
class BGSWaterCollisionManager {
public:
    // One update of the water collision.  src: modding community (Buffout 4 PDB, name)
    class BGSWaterUpdateI {
    public:
        // BGSWaterCollisionManager::BGSWaterUpdateI::Remove  // src: modding community (Buffout 4 PDB)
        void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(hknpBodyId body, hknpBSWorld* world);
    };
};

// A hash table: a set of physics body ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BodySet {
public:
    struct Entry {
        hknpBodyId key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatter  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_88d50a50(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_88d50a503d50315095209e347da75963_: removes each body from the update (its type has no name in C++).
struct RemoveBodies {
    void operator()(hknpBodyId body) const
    {
        update->BGSWaterCollisionManager_BGSWaterUpdateI_Remove(body, world);
    }

    BGSWaterCollisionManager::BGSWaterUpdateI* update;
    hknpBSWorld*& world;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BodySet::BSTScatterTableBase_ForEachImpl_lambda_88d50a50<SetForEachConstShimFunctor<RemoveBodies>>(SetForEachConstShimFunctor<RemoveBodies>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_88d50a50

// @f4 0x1407d9c40  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_AutoWater {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_MemberSlot_vftable_AutoWater[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_AutoWater(void* owner, hkUptr object, hkUptr2 const& method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&method));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_AutoWater);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_AutoWater

// @f4 0x1407d9cd0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_bhkPlaceableWater {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_MemberSlot_vftable_bhkPlaceableWater[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_bhkPlaceableWater(void* owner, hkUptr object, hkUptr2 const& method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&method));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_bhkPlaceableWater);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_bhkPlaceableWater

// @f4 0x1407d9d60  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_bhkWaterfall {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(int32_t bytes);
};

struct MemoryRouter
{
    std::aligned_storage<0x58, 8>::type routerState;
    hkMemoryAllocator* heap;
};

struct Waterfall;

struct MemberCallback
{
    uintptr_t method;
    int32_t thisAdjustment;
};

struct WaterfallSlot;
extern const void* const hkSlot_vftable[];

struct SlotLink
{
    const void* const* dispatch;
    WaterfallSlot* next;

    SlotLink(const uintptr_t& head) : dispatch(hkSlot_vftable)
    {
        next = reinterpret_cast<WaterfallSlot*>(head & ~uintptr_t(3));
    }
};

struct WaterfallSignal;

struct WaterfallSlot : SlotLink
{
    struct Receiver
    {
        Waterfall* target;
        explicit Receiver(Waterfall* waterfall) : target(waterfall) {}
    } receiver;
    MemberCallback callback;

    WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler);
};

struct WaterfallSignal
{
    uintptr_t taggedHead;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern const void* const hkSlot_vftable[];
extern const void* const hkSignal2_MemberSlot_vftable_bhkWaterfall[];

inline WaterfallSlot::WaterfallSlot(WaterfallSignal* signal, Waterfall* target, __m128 handler)
    : SlotLink(signal->taggedHead), receiver(target)
{
    signal->taggedHead = (static_cast<uint32_t>(signal->taggedHead) & 3) |
                         reinterpret_cast<uintptr_t>(this);
    dispatch = hkSignal2_MemberSlot_vftable_bhkWaterfall;
    _mm_storeu_ps(reinterpret_cast<float*>(&callback), handler);
}

WaterfallSlot* hkSignal2_subscribe_bhkWaterfall(WaterfallSignal* signal, Waterfall* object,
                            const MemberCallback& method)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    WaterfallSlot* slot = static_cast<WaterfallSlot*>(router->heap->Allocate(sizeof(WaterfallSlot)));
    return slot ? new (slot) WaterfallSlot(signal, object,
        _mm_loadu_ps(reinterpret_cast<const float*>(&method))) : 0;
}
}   // namespace ns_hkSignal2_subscribe_bhkWaterfall

// @f4 0x1407d9df0  Havok/common/base/types/hkSignalSlots.hxx:110
namespace ns_hkSignal2_unsubscribe_AutoWater {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_AutoWater(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 object, unsigned __int64 method)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, object, method, 0x10);
	return auiArg1;
}
}   // namespace ns_hkSignal2_unsubscribe_AutoWater

// @f4 0x1407d9e10  Havok/common/base/types/hkSignalSlots.hxx:110
namespace ns_hkSignal2_unsubscribe_bhkPlaceableWater {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_bhkPlaceableWater(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 object, unsigned __int64 method)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, object, method, 0x10);
	return auiArg1;
}
}   // namespace ns_hkSignal2_unsubscribe_bhkPlaceableWater

// @f4 0x1407d9e30  Havok/common/base/types/hkSignalSlots.hxx:110
namespace ns_hkSignal2_unsubscribe_bhkWaterfall {
void hkSignal_unsubscribeInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSignal2_unsubscribe_bhkWaterfall(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 object, unsigned __int64 method)
{
	hkSignal_unsubscribeInternal(auiArg0, auiArg1, object, method, 0x10);
	return auiArg1;
}
}   // namespace ns_hkSignal2_unsubscribe_bhkWaterfall

// @f4 0x1407d9e50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_ctor

// @f4 0x1407d9f90  shared/water/BGSWaterCollisionManager.h:95
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor {
extern char BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);
void BSTArrayBase_ctor(BSTArrayBase* a);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

struct ObjectArray
{
    ObjectArray() throw() { BSTArrayHeapAllocator_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct RemoveSet
{
    RemoveSet() throw() : uiSize(0), uiFreeCount(0), uiFreeIdx(0), pEol(&BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy), pTable(0) {}
    char pad[12];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    void* pEol;
    void* pPad;
    void* pTable;
};

class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI;
    static BGSWaterUpdateI* spListHead;
};

class BGSWaterCollisionManager::BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI();
    virtual ~BGSWaterUpdateI();

    uint32_t uiFlags;                       // 0x0c
    ObjectArray ObjectA;                    // 0x10
    BGSWaterUpdateI* pNext;                 // 0x28
    void* pWaterType;                       // 0x30
    void* pCurrents;                        // 0x38
    void* spColObj;                         // 0x40
    RemoveSet RemovePostUpdate;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

// src: PC_PDB_2019 0x1407d9f90
BGSWaterCollisionManager::BGSWaterUpdateI::BGSWaterUpdateI()
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(0)
{
    BGSWaterUpdateI* head = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    BGSWaterUpdateI* p = head;
    bool found = false;
    while (p) {
        if (found)
            break;
        if (p == this)
            found = true;
        else
            p = p->pNext;
    }
    if (!found) {
        pNext = head;
        BGSWaterCollisionManager_BGSWaterUpdateI_pHead = this;
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor

// @f4 0x1407da040  shared/water/BGSWaterCollisionManager.cpp:596
namespace ns_BGSWaterCollisionManager_RefInWater_ctor {
struct hknpBodyId { unsigned int value; hknpBodyId() : value(0x7fffffff) {} };
template<int Size> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int capacity;
    union { void* heap; unsigned char local[Size]; } buffer;
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}
    unsigned int GetCapacity() const { return capacity & 0x7fffffff; }
    void* GetData() {return (capacity & 0x80000000) ? buffer.local : buffer.heap;}
};
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedArrayBase : BSTArrayBase {ConstructedArrayBase() {BSTArrayBase_ctor(this);}};
template<class T,int Count> class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T)*Count>, public ConstructedArrayBase
{
public:
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<sizeof(T)*Count> > allocator(this);
        unsigned int index=this->AddUninitialized(allocator,this->GetCapacity(),sizeof(T));
        if(index != 0xffffffff) new (static_cast<T*>(this->GetData())+index) T(value);
    }
};
template<int Bits,int GenerationBits> class BSUntypedPointerHandle {public: unsigned int value;};
class BGSWaterCollisionManager
{
public:
    class RefInWater
    {
        BSTSmallArray<hknpBodyId,1> BodyIdA;
        BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hRef;
        hknpBodyId CameraBodyId;
    public:
        RefInWater(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahRef,hknpBodyId aBodyId,bool aIsCamera);
    };
};
// src: PC_PDB_2019 0x1407da040
BGSWaterCollisionManager::RefInWater::RefInWater(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahRef,hknpBodyId aBodyId,bool aIsCamera) : hRef(ahRef), CameraBodyId(aIsCamera ? aBodyId : hknpBodyId()) { BodyIdA.push_back(aBodyId); }
}   // namespace ns_BGSWaterCollisionManager_RefInWater_ctor

// @f4 0x1407da100  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSWaterCollisionManager_RefInWaterPtrArray::BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor

// @f4 0x1407da190
namespace ns_BGSWaterCollisionManager_RefInWater_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct RefInWater {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BGSWaterCollisionManager_RefInWater_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(RefInWater* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void RefInWater::BGSWaterCollisionManager_RefInWater_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_dtor

// @f4 0x1407da1d0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_AutoWater {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(int32_t size);
};

struct MemoryRouter
{
    uint8_t routerState[0x58];
    hkMemoryAllocator* heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void* hkSignal2_MemberSlot_operator_new_AutoWater()
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t allocationSize = 0x28;
    return router->heap->Allocate(allocationSize);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_AutoWater

// @f4 0x1407da200  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_bhkPlaceableWater {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkPlaceableWater()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkPlaceableWater

// @f4 0x1407da230  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_bhkWaterfall {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkWaterfall()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkWaterfall

// @f4 0x1407da260  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_AutoWater {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_AutoWater(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_AutoWater

// @f4 0x1407da2a0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkPlaceableWater {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkPlaceableWater(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkPlaceableWater

// @f4 0x1407da2e0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWaterfall {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_bhkWaterfall(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkWaterfall

// @f4 0x1407da320  shared/water/BGSWaterCollisionManager.h:208
namespace ns_BGSWaterCollisionManager_AutoWater_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BGSWaterCollisionManager_AutoWater_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_operator_delete

// @f4 0x1407da420  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_88d50a50_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_8;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned int u0;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	unsigned __int64 u0;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(unsigned __int64, unsigned int, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_88d50a50_operator_call(Object* apThis, Arg1* akKey)
{
	BGSWaterCollisionManager_BGSWaterUpdateI_Remove(apThis->p0->u0, akKey->u0, apThis->p0->p8->u0);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_88d50a50_operator_call

// @f4 0x1407da460
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_AutoWater {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfAutoWater; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfAutoWater(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_AutoWater

// @f4 0x1407da4a0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkPlaceableWater {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkPlaceableWater; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkPlaceableWater(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkPlaceableWater

// @f4 0x1407da4e0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWaterfall {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkWaterfall; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkWaterfall(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkWaterfall

// @f4 0x1407da520
namespace ns_BGSWaterCollisionManager_AutoWater_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSWaterCollisionManager_AutoWater_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSWaterCollisionManager_AutoWater_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSWaterCollisionManager_AutoWater_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_scalar_deleting_dtor

// @f4 0x1407da580
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_scalar_deleting_dtor {
// Forward declarations

struct BGSWaterUpdateI { // src: PDB 1.10.155
    // BSIntrusiveRefCounted base (vtable pointer at offset 0)
};

extern void *MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(BGSWaterUpdateI *this_ptr);
void MemoryManager_UpdateInitState(void *a1, unsigned int *a2);
void MemoryManager_Deallocate(void *a1, void *a2, int a3);

BGSWaterUpdateI *BGSWaterCollisionManager_BGSWaterUpdateI_scalar_deleting_dtor(
    BGSWaterUpdateI *this_ptr, int flags)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(this_ptr);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this_ptr, 0);
    }
    return this_ptr;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_scalar_deleting_dtor

// @f4 0x1407da5e0
namespace ns_BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor {
struct OwnedObject;

struct InnerArray
{
    uint32_t size;
    uint32_t unk04;
    void* data;
};

struct RefInWater
{
    uint32_t flags;
    uint32_t unk04;
    void* data;
    InnerArray array;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void BSTSmallArrayHeapAllocatorCore_Deallocate(RefInWater*);
void BSTArrayBase_dtor(InnerArray*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

RefInWater* BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor(RefInWater* object, uint32_t flags)
{
    void* data = (object->flags & 0x80000000u) ? (void*)&object->data : object->data;
    if (data != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->array.size = 0;
    }
    BSTArrayBase_dtor(&object->array);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)(&MemoryManager_Instance_cbuffer), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor

// @f4 0x1407da660
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class bhkPlaceableWater;

void BGSWaterCollisionManager_bhkPlaceableWater_dtor(bhkPlaceableWater* object);

// Placeable water collision object (BGSWaterCollisionManager::bhkPlaceableWater).
class bhkPlaceableWater
{
public:
    bhkPlaceableWater* BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
bhkPlaceableWater* bhkPlaceableWater::BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor(uint32_t flags)
{
    BGSWaterCollisionManager_bhkPlaceableWater_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor

// @f4 0x1407da6c0
namespace ns_BGSWaterCollisionManager_bhkWaterfall_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSWaterCollisionManager_bhkWaterfall_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSWaterCollisionManager_bhkWaterfall_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSWaterCollisionManager_bhkWaterfall_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_scalar_deleting_dtor

// @f4 0x1407da720  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Add

// @f4 0x1407da780  shared/water/BGSWaterCollisionManager.cpp:605
namespace ns_BGSWaterCollisionManager_RefInWater_AddIfNew {
template <uint32_t N>
class BSTSmallArrayHeapAllocator;

struct hknpBodyId
{
    uint32_t value;
};

uint32_t BSTArrayBase_AddUninitialized(void* arrayBase, void* functor, uint32_t capacity, uint32_t elemSize);

namespace BGSWaterCollisionManager {

struct RefInWater
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        uint32_t local[2];
        uint32_t* heap;
    } data;
    uint32_t size;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t cameraBodyId;

    uint32_t* GetData()
    {
        return (capacity & 0x80000000U) ? data.local : data.heap;
    }

    // src: PC_PDB_2019 0x1407da780
    bool AddIfNew(hknpBodyId aBodyId, bool aIsCamera);
};

bool RefInWater::AddIfNew(hknpBodyId aBodyId, bool aIsCamera)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        uint32_t* buf = (capacity & 0x80000000U) ? data.local : data.heap;
        if (buf[i] == aBodyId.value)
        {
            found = i;
        }
    }

    bool isNew = (found == 0xFFFFFFFF);
    if (isNew)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(reinterpret_cast<BSTSmallArrayHeapAllocator<4>*>(this));
        uint32_t idx = BSTArrayBase_AddUninitialized(&size, &functor, capacity & 0x7FFFFFFFU, sizeof(uint32_t));
        if (idx != 0xFFFFFFFF)
        {
            uint32_t* buf = (capacity & 0x80000000U) ? data.local : data.heap;
            uint32_t* slot = buf + idx;
            if (slot)
            {
                *slot = aBodyId.value;
            }
        }
        if (aIsCamera)
        {
            cameraBodyId = aBodyId.value;
        }
    }
    return isNew;
}

} // namespace BGSWaterCollisionManager
}   // namespace ns_BGSWaterCollisionManager_RefInWater_AddIfNew

// @f4 0x1407da870  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSWaterCollisionManager {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSWaterCollisionManager_RefInWaterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSWaterCollisionManager

// @f4 0x1407da8b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Clear {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSWaterCollisionManager_RefInWaterPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Clear

// @f4 0x1407da8e0  shared/water/BGSWaterCollisionManager.cpp:627
namespace ns_BGSWaterCollisionManager_RefInWater_ContainsBody {
struct hknpBodyId
{
    uint32_t value;
};

namespace BGSWaterCollisionManager
{
    class RefInWater
    {
    public:
        bool ContainsBody(hknpBodyId aBodyId) const;

        uint32_t capacity;          // 0x00 (top bit: inline storage in use)
        char pad04[4];
        union
        {
            hknpBodyId* heapData;   // 0x08
            hknpBodyId inlineData[1];
        };
        uint32_t size;              // 0x10
    };
}

// src: PC_PDB_2019 0x1407da8e0
bool BGSWaterCollisionManager::RefInWater::ContainsBody(hknpBodyId aBodyId) const
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i)
    {
        if (((capacity & 0x80000000) ? inlineData : heapData)[i].value == aBodyId.value)
            found = i;
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_ContainsBody

// @f4 0x1407da990  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_BSTSetKeyValuePolicy {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_hknpBodyId_BSTSetKeyValuePolicy(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_BSTSetKeyValuePolicy

// @f4 0x1407daa20  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_hknpBodyId {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& arElem)
{
    return table->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_hknpBodyId

// @f4 0x1407daae0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSWaterCollisionManager {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSWaterCollisionManager_RefInWaterPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace ns_BSTArray_MoveItems_BGSWaterCollisionManager

// @f4 0x1407dabb0  bscore/BSTScatterTable.h:691
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_hknpBodyId(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_hknpBodyId(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_hknpBodyId(table, entries, count, key, &removed);
}

// @f4 0x1407dabd0  shared/water/BGSWaterCollisionManager.cpp:635
namespace ns_BGSWaterCollisionManager_RefInWater_Remove {
// src: PC_PDB_2019 0x1407dabd0


template <class T, class Handle>
class BSPointerHandle {
public:
    unsigned int bits;
};

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle;

template <uint32_t NBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    };

    __forceinline void* Data() const {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T* QData() { return (T*)Allocator::Data(); }
    __forceinline const T* QData() const { return (const T*)Allocator::Data(); }

    __forceinline uint32_t Find(const T& val) const {
        uint32_t found = (uint32_t)-1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && found == (uint32_t)-1; ++i) {
            if (QData()[i] == val) {
                found = i;
            }
        }
        return found;
    }

    __forceinline void RemoveFast(uint32_t index, uint32_t count = 1) {
        uint32_t tail = size - index - count;
        uint32_t moveCount = (tail < count) ? tail : count;
        uint32_t srcIndex = size - moveCount;
        MoveItems(QData(), index, srcIndex, moveCount, sizeof(T));
        size -= count;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

namespace BGSWaterCollisionManager {
class RefInWater {
public:
    BSTSmallArray<hknpBodyId, 1> BodyIdA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    hknpBodyId CameraBodyId;

    unsigned int Remove(hknpBodyId aBodyId);
};
}

unsigned int BGSWaterCollisionManager::RefInWater::Remove(hknpBodyId aBodyId) {
    uint32_t idx = BodyIdA.Find(aBodyId);
    if (idx != (uint32_t)-1) {
        BodyIdA.RemoveFast(idx, 1);
        if (aBodyId == CameraBodyId) {
            CameraBodyId = hknpBodyId::invalid();
        }
    }
    return BodyIdA.QSize();
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_Remove

// @f4 0x1407daca0  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_hknpBodyId {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_hknpBodyId(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_hknpBodyId(UnkOwner* a_this, const uint32_t* arElem)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *arElem, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_hknpBodyId(map, map->entries, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_hknpBodyId

// @f4 0x1407dacf0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BGSWaterCollisionManager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1407dad50  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_hknpBodyId {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_hknpBodyId(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_hknpBodyId(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_hknpBodyId(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_hknpBodyId

// @f4 0x1407db0e0  shared/water/BGSWaterCollisionManager.cpp:723
namespace ns_BGSWaterCollisionManager_RefInWater_UpdateCurrents {
// addr: 0x1407db0e0
// src: reasoned, PC_PDB_2019 0x1407db0e0 RefInWater::UpdateCurrents



struct hknpBodyId
{
    uint32_t value;
};

struct ActionArray
{
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiEffectiveSize;
    uint32_t uiCount;
};

struct BSTSmallArray
{
    uint32_t uiAllocSize;
    union
    {
        hknpBodyId* pData;
        hknpBodyId Local[1];
    };
    uint32_t uiSize;

    hknpBodyId* GetData() throw()
    {
        return (uiAllocSize & 0x80000000) ? Local : pData;
    }
};

struct RefInWater
{
    void BGSWaterCollisionManager_RefInWater_UpdateCurrents(float afDeltaTime, const ActionArray* apCurrents);

    BSTSmallArray BodyIdA;
    uint32_t hRef;
    hknpBodyId CameraBodyId;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out) throw();
void BGSWaterCollisionManager_ApplyCurrent(float afDeltaTime, TESObjectREFR* apRef, hknpBodyId aBodyId, const ActionArray& apCurrents) throw();

struct RefHolder
{
    TESObjectREFR* m_pObject;
    RefHolder(TESObjectREFR* p) throw() : m_pObject(p) {}
    ~RefHolder() throw() { m_pObject->DecRefCount(); }
};

void RefInWater::BGSWaterCollisionManager_RefInWater_UpdateCurrents(float afDeltaTime, const ActionArray* apCurrents)
{
    if (apCurrents)
    {
        TESObjectREFR* spref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&hRef, &spref);
        if (spref)
        {
            RefHolder ref(spref);
            for (uint32_t i = 0; i < BodyIdA.uiSize; ++i)
                BGSWaterCollisionManager_ApplyCurrent(afDeltaTime, ref.m_pObject, BodyIdA.GetData()[i], *apCurrents);
        }
    }
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_UpdateCurrents

// @f4 0x1407db1a0  Havok/physics/physics/dynamics/world/hknpWorld.inl:392
namespace ns_hknpWorld_accessMotionPropertiesLibrary {
// The first sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(void* sub);

// The second sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* sub);

// The third sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* sub);

// The fourth sub-object reset.  src: traced callee
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(void* sub);

// The sub-object reset four times in turn.  src: reasoned name
struct hknpThreadSafetyCheck
{
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
struct hknpWorld
{
    uint8_t m_pad000[0x5d0];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // +0x5d0
    uint8_t m_pad5d8[0xb8];
    hknpThreadSafetyCheck m_threadSafetyCheck;        // +0x690
    void* accessMotionPropertiesLibrary();
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle
{
    hknpThreadSafetyCheck* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* hknpWorld::accessMotionPropertiesLibrary()
{
    SubHandle handle;
    handle.m_pSub = &m_threadSafetyCheck;

    hknpThreadSafetyCheck_acquireWriteAccess(handle.m_pSub);
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);

    void* r = m_motionPropertiesLibrary;

    hknpThreadSafetyCheck_releaseWriteAccess(handle.m_pSub);
    return r;
}
}   // namespace ns_hknpWorld_accessMotionPropertiesLibrary

// @f4 0x1407db210  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_AutoWater {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_AutoWater(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_AutoWater

// @f4 0x1407db220  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_bhkPlaceableWater {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_bhkPlaceableWater(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_bhkPlaceableWater

// @f4 0x1407db230  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_bhkWaterfall {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void hkSignal2_MemberSlot_call_bhkWaterfall(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace ns_hkSignal2_MemberSlot_call_bhkWaterfall

// @f4 0x1407db240  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x1407db270  Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary.inl:21
struct hknpMotionPropertiesLibrary_getEntry_Entry
{
    uint8_t data[0x40];
};

// Reasoned: the entry at a 16-bit index (entries at 0x28).
struct hknpMotionPropertiesLibrary_getEntry_Table
{
    hknpMotionPropertiesLibrary_getEntry_Entry* hknpMotionPropertiesLibrary_getEntry(uint16_t index);

    uint8_t              unk00[0x28];
    hknpMotionPropertiesLibrary_getEntry_Entry* entries; // 0x28
};

hknpMotionPropertiesLibrary_getEntry_Entry* hknpMotionPropertiesLibrary_getEntry_Table::hknpMotionPropertiesLibrary_getEntry(uint16_t index)
{
    return &entries[index];
}

// @f4 0x1407db280  Havok/physics/physics/dynamics/world/hknpWorld.inl:10
namespace ns_hknpWorld_getGravity {
class hknpWorld;
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* self);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* self);

extern "C" void* hknpWorld_getGravity(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    hknpThreadSafetyCheck_acquireReadAccess(p + 0x690);
    hknpThreadSafetyCheck_releaseReadAccess(p + 0x690);
    return p + 0x5B0;
}
}   // namespace ns_hknpWorld_getGravity

// @f4 0x1407db2c0  Havok/physics/physics/dynamics/world/hknpWorld.inl:383
namespace ns_hknpWorld_getMotionPropertiesLibrary {
struct hknpThreadSafetyCheck
{
    void hknpThreadSafetyCheck_acquireReadAccess() throw();     // Lock
    void hknpThreadSafetyCheck_releaseReadAccess() throw();     // Unlock
};

struct AutoLock
{
    explicit AutoLock(hknpThreadSafetyCheck* l) throw() : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~AutoLock() throw() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }

    hknpThreadSafetyCheck* lock;
};

class hknpMotionPropertiesLibrary;
struct hknpWorld
{
    char pad00[0x5d0];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;                      // 0x5d0
    char pad5d8[0x690 - 0x5d8];
    hknpThreadSafetyCheck m_threadSafetyCheck;              // 0x690

    const hknpMotionPropertiesLibrary* hknpWorld_getMotionPropertiesLibrary();
};

const hknpMotionPropertiesLibrary* hknpWorld::hknpWorld_getMotionPropertiesLibrary()
{
    AutoLock guard(&m_threadSafetyCheck);
    return m_motionPropertiesLibrary;
}
}   // namespace ns_hknpWorld_getMotionPropertiesLibrary

// @f4 0x1407db330  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_AutoWater {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_AutoWater(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_AutoWater

// @f4 0x1407db370  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkPlaceableWater {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_bhkPlaceableWater(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkPlaceableWater

// @f4 0x1407db3b0  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWaterfall {
struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod_bhkWaterfall(hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Self* self, hkSignal2_MemberSlot_matchMethod_FOCollisionListener_Arg2* methodData, uint32_t methodLength)
{
    uint8_t typeMatch = (methodLength == 0x10);
    uint64_t value = methodData->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || methodData->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWaterfall

// @f4 0x1407db3f0  Havok/common/base/math/vector/hkVector4f.inl:861
// A four-component float vector stored as one SSE register.
struct Vec4f
{
    __m128 m;
    void hkVector4f_mul4(const Vec4f* factor);
};

// Component-wise multiply of this vector by another, in place.
void Vec4f::hkVector4f_mul4(const Vec4f* factor)
{
    m = _mm_mul_ps(factor->m, m);
}

// @f4 0x1407db400  Havok/common/base/math/vector/hkVector4f.inl:910
// src: Havok hkVector4
struct LocalHkVector4
{
    void hkVector4f_setSub4(const LocalHkVector4& a, const LocalHkVector4& b); // setSub
    __m128 quad;
};

void LocalHkVector4::hkVector4f_setSub4(const LocalHkVector4& a, const LocalHkVector4& b)
{
    quad = _mm_sub_ps(a.quad, b.quad);
}

// @f4 0x1407db410  Havok/common/base/math/vector/sse/hkssevector4.inl:681
// hkVector4f_setW: recombine the four-float vector at [rcx], taking the high
// pair of the unpack of [rcx] with [rdx] and the low pair of [rcx] itself.
// src: reasoned name (SSE shuffle/unpack sequence on a four-float vector)
void hkVector4f_setW(float* dst, const float* src)
{
    __m128 a = _mm_load_ps(dst);
    __m128 hi = _mm_unpackhi_ps(a, _mm_load_ps(src));
    __m128 result = _mm_shuffle_ps(a, hi, 0xC4);
    _mm_store_ps(dst, result);
}

// @f4 0x1407db430  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_val {
// Holds the pointer this accessor returns.
struct Holder
{
    void* value; // 00
};

// Returns the held pointer.
void* hkRefPtr_hknpMotionPropertiesLibrary_val(Holder* self)
{
    return self->value;
}
}   // namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_val

// @f4 0x1407db440  Havok/common/base/types/hkhandle.h:67
namespace ns_hkHandle_value_hknpMotionPropertiesIdBaseDiscriminant {
// Holds the word this accessor returns.
struct Holder
{
    uint16_t value; // 00
};

// Returns the held word.
uint16_t hkHandle_value_hknpMotionPropertiesIdBaseDiscriminant(Holder* self)
{
    return self->value;
}
}   // namespace ns_hkHandle_value_hknpMotionPropertiesIdBaseDiscriminant

// @f4 0x142a68260  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSWaterCollisionManager {
extern float DEG_1_BGSWaterCollisionManager;
extern float DEG_15_BGSWaterCollisionManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSWaterCollisionManager()
{
    DEG_15_BGSWaterCollisionManager = DEG_1_BGSWaterCollisionManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSWaterCollisionManager

// @f4 0x142a68280  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSWaterCollisionManager {
extern float DEG_TO_RAD_BGSWaterCollisionManager;
extern float DEG_1_BGSWaterCollisionManager;

void init_DEG_1_BGSWaterCollisionManager()
{
    DEG_1_BGSWaterCollisionManager = DEG_TO_RAD_BGSWaterCollisionManager;
}
}   // namespace ns_init_DEG_1_BGSWaterCollisionManager

// @f4 0x142a682a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSWaterCollisionManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSWaterCollisionManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSWaterCollisionManager, 0);
}

// @f4 0x142a682b0  shared/water/BGSWaterCollisionManager.cpp:103
extern uint8_t atexit_BGSWaterCollisionManager_FrameProcessedBodySet;
void* atexit_atonexit(void*);

void* init_BGSWaterCollisionManager_FrameProcessedBodySet(void) {
    return atexit_atonexit(&atexit_BGSWaterCollisionManager_FrameProcessedBodySet);
}

// @f4 0x142a682c0  shared/water/BGSWaterCollisionManager.cpp:104
namespace ns_init_BGSWaterCollisionManager_UnderwaterBodySet {
extern uint8_t atexit_BGSWaterCollisionManager_UnderwaterBodySet;
void* atexit_atonexit(void*);

void* init_BGSWaterCollisionManager_UnderwaterBodySet(void) {
    return atexit_atonexit(&atexit_BGSWaterCollisionManager_UnderwaterBodySet);
}
}   // namespace ns_init_BGSWaterCollisionManager_UnderwaterBodySet

// @f4 0x142a682d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSWaterCollisionManager {
extern float fHk2BSScaleSC_BGSWaterCollisionManager;
extern float fBS2HkScaleSC_BGSWaterCollisionManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSWaterCollisionManager()
{
    fBS2HkScaleSC_BGSWaterCollisionManager = 1.0f / fHk2BSScaleSC_BGSWaterCollisionManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSWaterCollisionManager

// @f4 0x142a684b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSWaterCollisionManager {
extern float DEG_15_BGSWaterCollisionManager;
extern float fMaxAngleToConsiderForwardC_BGSWaterCollisionManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSWaterCollisionManager()
{
    fMaxAngleToConsiderForwardC_BGSWaterCollisionManager = DEG_15_BGSWaterCollisionManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSWaterCollisionManager

// @f4 0x142a684d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSWaterCollisionManager {
extern float DEG_1_BGSWaterCollisionManager;
extern float fSmallAngleS_BGSWaterCollisionManager;

void init_Movement_Constants_fSmallAngleS_BGSWaterCollisionManager()
{
    fSmallAngleS_BGSWaterCollisionManager = DEG_1_BGSWaterCollisionManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSWaterCollisionManager

// @f4 0x142a684f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSWaterCollisionManager {
extern float DEG_1_BGSWaterCollisionManager;
extern float fSmallAngleSpeedS_BGSWaterCollisionManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSWaterCollisionManager()
{
    fSmallAngleSpeedS_BGSWaterCollisionManager = DEG_1_BGSWaterCollisionManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSWaterCollisionManager

// @f4 0x142a68580  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSWaterCollisionManager {
extern float fBS2HkScaleSC_BGSWaterCollisionManager;
extern float vBS2HkScaleSC_BGSWaterCollisionManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSWaterCollisionManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSWaterCollisionManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSWaterCollisionManager()
{
    vBS2HkScaleSC_BGSWaterCollisionManager = fBS2HkScaleSC_BGSWaterCollisionManager;
    vBS2HkScaleSC_m128_f32_1_BGSWaterCollisionManager = fBS2HkScaleSC_BGSWaterCollisionManager;
    vBS2HkScaleSC_m128_f32_2_BGSWaterCollisionManager = fBS2HkScaleSC_BGSWaterCollisionManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSWaterCollisionManager

// @f4 0x142a685b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSWaterCollisionManager {
extern float fHk2BSScaleSC_BGSWaterCollisionManager;
extern float vHk2BSScaleSC_BGSWaterCollisionManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSWaterCollisionManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSWaterCollisionManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSWaterCollisionManager()
{
    vHk2BSScaleSC_BGSWaterCollisionManager = fHk2BSScaleSC_BGSWaterCollisionManager;
    vHk2BSScaleSC_m128_f32_1_BGSWaterCollisionManager = fHk2BSScaleSC_BGSWaterCollisionManager;
    vHk2BSScaleSC_m128_f32_2_BGSWaterCollisionManager = fHk2BSScaleSC_BGSWaterCollisionManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSWaterCollisionManager

// @f4 0x142bbf4e0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bbf590
namespace ns_atexit_BGSWaterCollisionManager_FrameProcessedBodySet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSWaterCollisionManager_FrameProcessedBodySet_at_8;
void BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(void *object);

void atexit_BGSWaterCollisionManager_FrameProcessedBodySet() { BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(&BGSWaterCollisionManager_FrameProcessedBodySet_at_8); }
}   // namespace ns_atexit_BGSWaterCollisionManager_FrameProcessedBodySet

// @f4 0x142bbf5a0
namespace ns_atexit_BGSWaterCollisionManager_UnderwaterBodySet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSWaterCollisionManager_UnderwaterBodySet_at_8;
void BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(void *object);

void atexit_BGSWaterCollisionManager_UnderwaterBodySet() { BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(&BGSWaterCollisionManager_UnderwaterBodySet_at_8); }
}   // namespace ns_atexit_BGSWaterCollisionManager_UnderwaterBodySet
