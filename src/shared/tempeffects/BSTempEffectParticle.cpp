// Functions of shared/tempeffects/BSTempEffectParticle in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stddef.h>
#include "NiAVObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include <DirectXMath.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/BlockTree.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/TreeBlock.h"
#include "shared/XMMATRIX.h"
#include "shared/ProcessLists.h"
#include "BSSoundHandle.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiMatrix3.h"
#include "shared/NiTObjectArray.h"
#include "types/NiNode.h"
#include "types/BGSImpactData.h"
#include "types/BGSDecalEmitter.h"
#include "types/TESFullName.h"
#include "types/TESObjectCELL.h"
#include "types/BSTempEffect.h"
#include "types/TaskQueueInterface.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/NiRTTI.h"
#include "types/BSTempEffectParticle.h"
#include "types/BGSParticleObjectCloneTask.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "enums/BSContainer.h"
#include "enums/TEMP_EFFECT_TYPE.h"

// @f4 0x140734370  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectParticle_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectParticle_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectParticle_lambda_3917b636_operator_call

// @f4 0x1407343c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectParticle_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectParticle_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSTempEffectParticle_lambda_4b841932_operator_call

// @f4 0x140734560  shared/tempeffects/BSTempEffectParticle.cpp:192
namespace ns_BSTempEffectParticle_Spawn {
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
namespace BSRandom {
float FloatTwoPi();
}
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
struct RotationAxes {
  __m128 rows[4];
  static RotationAxes aroundZ(float radians) {
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, radians);
    __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationAxes a;
    a.rows[0] = x;
    a.rows[1] = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX);
    a.rows[2] = DirectX_g_XMIdentityR2;
    a.rows[3] = _mm_setr_ps(0, 0, 0, 1);
    return a;
  }
};
struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};
class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  NiMatrix3 operator*(NiMatrix3 const &rhs) const {
    NiMatrix3 product;
    AxisValue xAxis = AxisValue(static_cast<__m128>(row[0]));
    AxisValue yAxis = AxisValue(static_cast<__m128>(row[1]));
    AxisValue zAxis = AxisValue(static_cast<__m128>(row[2]));
    AxisValue first(static_cast<__m128>(rhs.row[0]));
    AxisValue firstX = first.splat<0>() * xAxis;
    product.row[0] =
        (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
    AxisValue second(static_cast<__m128>(rhs.row[1]));
    product.row[1] = (second.splat<1>() * yAxis + second.splat<0>() * xAxis) +
                     second.splat<2>() * zAxis;
    AxisValue third(static_cast<__m128>(rhs.row[2]));
    product.row[2] = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) +
                     third.splat<2>() * zAxis;
    return product;
  }
};

class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z;
  NiPoint3A(const NiPoint3 &point) : x(point.x), y(point.y), z(point.z) {}
};
class BSUtilities {
public:
  static void GetRotationZToVectorTranspose(const NiPoint3A &apVector,
                                            NiMatrix3 &arResult);
};
class BSTempEffectParticle {
public:
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiMatrix3 &aRotation,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int auiFlags,
                                     NiAVObject *apFollowObject);
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiPoint3 &aVector,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int aiFlags,
                                     NiAVObject *apFollowObject);
};
// src: PC_PDB_2019 0x140734560
BSTempEffectParticle *
BSTempEffectParticle::Spawn(TESObjectCELL *apCell, float afLifetime,
                            const char *apParticleFilename,
                            const NiPoint3 &aVector, const NiPoint3 &aPosition,
                            float afScale, unsigned int aiFlags,
                            NiAVObject *apFollowObject) {
  RotationAxes spin = RotationAxes::aroundZ(-BSRandom::FloatTwoPi());
  NiMatrix3 rotation;
  rotation.row[0] = spin.rows[0];
  rotation.row[1] = spin.rows[1];
  rotation.row[2] = spin.rows[2];
  NiPoint3A aligned(aVector);
  NiMatrix3 particleRot;
  BSUtilities::GetRotationZToVectorTranspose(aligned, particleRot);
  particleRot = particleRot * rotation;
  return Spawn(apCell, afLifetime, apParticleFilename, particleRot, aPosition,
               afScale, aiFlags, apFollowObject);
}
}   // namespace ns_BSTempEffectParticle_Spawn

// @f4 0x140734770  shared/tempeffects/BSTempEffectParticle.cpp:215
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BSTempEffectParticle_Spawn_NiMatrix3 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


namespace BSModelDB
{
    struct DBTraits
    {
        // src: inferred from model request arguments
        struct ArgsType
        {
            void* processor;
            unsigned char flags : 6;

            ArgsType() : processor(0), flags(0x3d) {}
        };
    };
}

namespace BSResource
{
    enum ErrorCode { kNone = 0, kBusy = 6 };

    struct EntryBase {};
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase*);
    };

    template<class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs;
    };

    template<class T, class Args> class Entry : public EntryBase {};
    template<class T> class EntryQueue
    {
    public:
        void Push(T*);
        BSSpinLock lock;
        T* head;
        T* tail;
    };

    template<class Traits> class EntryDB;
    typedef EntryDB<BSModelDB::DBTraits> ModelDB;
    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

    // src: inferred from the stream queue capacities and the model release queue layout
    template<class Traits> class EntryDB
    {
    public:
        struct StreamRequest
        {
            StreamRequest* parent;
            StreamRequest* left;
            StreamRequest* right;
            ModelEntry* entry;
            BSFixedString name;
            typename Traits::ArgsType args;
            uint64_t priority;
            uint64_t key;
            void* stream;
            void* callback;
            void* context;
            StreamRequest* next;
        };
        struct RequestQueue
        {
            __declspec(align(64)) uint64_t head;
            __declspec(align(64)) uint64_t tail;
            __declspec(align(64)) StreamRequest* slots[8192];
        };

        EntryQueue<ModelEntry> cache[64];
        RequestQueue pending;
        RequestQueue available;
        StreamRequest requests[4096];
        EntryQueue<ModelEntry> releaseQueue[512];
        // Q14: Shared release queue index. The producer updates it with an interlocked operation.
        volatile unsigned int releaseIndex;

        __forceinline void Release(ModelEntry*& entry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            {
                const unsigned int index = releaseIndex + 511u;
                releaseQueue[static_cast<size_t>(index) & 511].Push(entry);
            }
        }
    };

    extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

    template<class T, class DB> class RHandleType
    {
    public:
        __forceinline void Release()
        {
            if (entry)
                BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(entry);
        }
        T* entry;
    };

    template<class T, class DB>
    void Replicate(RHandleType<T, DB>& dest, const RHandleType<T, DB>& source);
}

namespace BSModelDB
{
    typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
    BSResource::ErrorCode Request(const char*, ModelHandle&, const DBTraits::ArgsType&, unsigned int);
}

// src: inferred from the task constructor, reference counting and virtual destructor
enum IO_TASK_PRIORITY { kParticlePriority = 1 };
class IOTask;
struct IOTaskVirtuals
{
    void (*Destroy)(IOTask*, unsigned int);
};

extern "C" const IOTaskVirtuals BGSParticleObjectCloneTask_vftable;
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY, bool) throw(); // Q14: nonthrowing allocation path
    const IOTaskVirtuals* virtuals;
    __forceinline void IncRefCount() { _InterlockedIncrement(&refCount); }
    __forceinline void DecRefCount()
    {
        unsigned int count = _InterlockedDecrement(&refCount);
        if (!count)
            virtuals->Destroy(this, 1);
    }

    IOTask* next;
    IOTask* previous;
    IOTask* owner;
    uint64_t key;
    uint64_t queueTime;
    long refCount;
    unsigned int state;
    IO_TASK_PRIORITY priority;
    bool queued;
};

class BGSParticleObjectCloneTask : public IOTask
{
public:
    // Q14: Keep the handle transfer and clone initialization in construction order.
    __forceinline BGSParticleObjectCloneTask(BSModelDB::ModelHandle& handle, unsigned int flags) throw()
        : IOTask(kParticlePriority, true)
    {
        BSResource::ModelEntry* entry = handle.entry;
        IOTask* task = this;
        task->virtuals = &BGSParticleObjectCloneTask_vftable;
        BSModelDB::ModelHandle& destination = model;
        destination.entry = entry;
        uiFlags = flags;
        pClone = 0;
        handle.entry = 0;
        status = 0;
    }

    BSModelDB::ModelHandle model;
    unsigned int uiFlags;
    NiAVObject* pClone;
    unsigned int status;
};


// src: PC_PDB_2019 0x140734770
class BSTempEffectParticle : public BSTempEffect
{
protected:
    BSTempEffectParticle(TESObjectCELL*, float, BSModelDB::ModelHandle&, NiAVObject*,
                         const NiMatrix3&, const NiPoint3&, float, unsigned int) throw(); // Q14: nonthrowing allocation path
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime,
        const char* apParticleFilename, const NiMatrix3& aRotation, const NiPoint3& aPosition,
        float afScale, unsigned int auiFlags, NiAVObject* apFollowObject);
    bool CheckAttachParticleObject();

    __forceinline void CreateCloneTask(BSModelDB::ModelHandle& hrpl, unsigned int flags)
    {
        spCloneTask = new BGSParticleObjectCloneTask(hrpl, flags);
    }

    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    BSModelDB::ModelHandle ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned int uiFlags;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
    BGSImpactData* pDecalImpactData;
    BGSDecalEmitter* pDecalEmitter;
    BSSoundHandle Sound1;
    BSSoundHandle Sound2;
};

static_assert(sizeof(BSTempEffect) == 0x30, "base effect layout");
static_assert(offsetof(BSTempEffect, fLifetime) == 0x10, "effect lifetime");
static_assert(offsetof(BSTempEffect, pCell) == 0x18, "effect cell");
static_assert(offsetof(BSTempEffect, fAge) == 0x20, "effect age");
static_assert(offsetof(BSTempEffect, uiEffectID) == 0x28, "effect id");
static_assert(sizeof(BSTempEffectParticle) == 0x100, "particle allocation");
static_assert(offsetof(BSTempEffectParticle, Rotation) == 0x50, "particle rotation");
static_assert(offsetof(BSTempEffectParticle, Position) == 0x80, "particle position");
static_assert(offsetof(BSTempEffectParticle, fScale) == 0x8c, "particle scale");
static_assert(offsetof(BSTempEffectParticle, kFollowOffset) == 0xa0, "follow offset");
static_assert(offsetof(TESObjectCELL, cCellState) == 0x44, "cell state");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "world transform");
static_assert(offsetof(BSResource::ModelDB, releaseIndex) == 0x8b700, "model release index");

extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
// src: tail call to TaskQueueInterface::QueueAddTempEffect at 0x140d5d4b0
extern "C" void ProcessLists_AddTempEffect(ProcessLists*, BSTempEffect*);
extern "C" __declspec(thread) unsigned int etMemContextS;

// src: inferred from the scoped change of memory context
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(unsigned int context) : saved(etMemContextS)
    {
        etMemContextS = context;
    }
    void Restore() { etMemContextS = saved; }
    unsigned int saved;
};


static inline __m128 TransformOffset(__m128 x, __m128 y, __m128 z, __m128 v)
{
    // Q14: Bind the Y and X broadcasts and compute the Z product before combining the three terms.
    const __m128& ny = _mm_shuffle_ps(v, v, 0x55);
    const __m128& nx = _mm_shuffle_ps(v, v, 0);
    const __m128 nz = _mm_shuffle_ps(v, v, 0xaa);
    const __m128& zProduct = _mm_mul_ps(z, nz);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(y, ny), _mm_mul_ps(x, nx)), zProduct);
}

// src: PC_PDB_2019 0x14000ae10 NiTransform::Invert as inlined in Spawn
static inline void InvertFollowTransform(const NiTransform& world, NiTransform& kDest)
{
    // Q14: Keep the inverse translation and reciprocal scale in the same vector.
    const __m128 row0 = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    const __m128 row1 = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    const __m128 row2 = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    const __m128 zxy = _mm_shuffle_ps(row2, DirectX::g_XMIdentityR3.v, 0x44);
    const __m128 xy = _mm_shuffle_ps(row0, row1, 0x44);
    // Q14: Hold the high pair by reference and form X before Y.
    const __m128& zw = _mm_shuffle_ps(row0, row1, 0xee);
    const __m128 zzw = _mm_shuffle_ps(row2, DirectX::g_XMIdentityR3.v, 0xee);
    const __m128 translate = _mm_load_ps(&world.m_Translate.x);
    const __m128 x = _mm_shuffle_ps(xy, zxy, 0x88);
    const __m128 y = _mm_shuffle_ps(xy, zxy, 0xdd);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[0].m_pt, x);
    const __m128 z = _mm_shuffle_ps(zw, zzw, 0x88);
    const __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translate, translate, 0xff));
    const __m128 neg = _mm_sub_ps(_mm_setzero_ps(), translate);
    // Q14: Store Z before the offset calculation and Y immediately after it.
    _mm_store_ps(kDest.m_Rotate.m_pEntry[2].m_pt, z);
    const __m128 transformed = TransformOffset(x, y, z, neg);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[1].m_pt, y);
    __m128 offset = _mm_mul_ps(transformed, scale);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, scale);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    _mm_store_ps(&kDest.m_Translate.x, offset);
}

// src: PC_PDB_2019 0x140734770
BSTempEffectParticle* BSTempEffectParticle::Spawn(TESObjectCELL* apCell, float afLifetime,
    const char* apParticleFilename, const NiMatrix3& aRotation, const NiPoint3& aPosition,
    float afScale, unsigned int auiFlags, NiAVObject* apFollowObject)
{
    BSTempEffectParticle* particle = 0;
    if (apCell && apCell->cCellState == 8 && apParticleFilename && *apParticleFilename)
    {
        ScopedMemoryContext context(0x3e);
        BSModelDB::ModelHandle hrpl;
        BSModelDB::ModelHandle hmodel;
        hmodel.entry = 0;
        BSModelDB::DBTraits::ArgsType argstype;
        BSResource::ErrorCode result = BSModelDB::Request(apParticleFilename, hmodel, argstype, 1);
        // A pending request can still start a clone task.
        if (result == BSResource::kBusy || result == BSResource::kNone)
        {
            hrpl.entry = 0;
            BSResource::Replicate(hrpl, hmodel);
            particle = new BSTempEffectParticle(apCell, afLifetime, hmodel, apFollowObject,
                aRotation, aPosition, afScale, auiFlags);
            particle->CreateCloneTask(hrpl, auiFlags);
            // Queue the effect even when immediate attachment fails.
            particle->CheckAttachParticleObject();
            ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, particle);
            hrpl.Release();
            if (apFollowObject)
            {
                // Q14: Keep all four position and scale values live across the row copies.
                NiTransform followTransform;
                followTransform.m_fScale = 1.0f;
                NiTransform particleTransform;
                NiTransform pose;
                pose.m_fScale = particle->fScale;
                pose.m_Translate = particle->Position;
                _mm_store_ps(particleTransform.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(particle->Rotation.m_pEntry[0].m_pt));
                _mm_store_ps(particleTransform.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(particle->Rotation.m_pEntry[1].m_pt));
                _mm_store_ps(particleTransform.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(particle->Rotation.m_pEntry[2].m_pt));
                particleTransform.m_Translate = pose.m_Translate;
                particleTransform.m_fScale = pose.m_fScale;
                NiTransform followTransInvert;
                followTransInvert.m_fScale = 1.0f;
                _mm_store_ps(followTransform.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(apFollowObject->m_kWorld.m_Rotate.m_pEntry[0].m_pt));
                _mm_store_ps(followTransform.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(apFollowObject->m_kWorld.m_Rotate.m_pEntry[1].m_pt));
                _mm_store_ps(followTransform.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(apFollowObject->m_kWorld.m_Rotate.m_pEntry[2].m_pt));
                _mm_store_ps(&followTransform.m_Translate.x, _mm_load_ps(&apFollowObject->m_kWorld.m_Translate.x));
                InvertFollowTransform(followTransform, followTransInvert);
                particle->kFollowOffset = followTransInvert * particleTransform;
            }
        }
        BSResource::ModelEntry* entry = hmodel.entry;
        if (entry)
            BSResource::BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(entry);
        context.Restore();
    }
    return particle;
}
}   // namespace ns_BSTempEffectParticle_Spawn_NiMatrix3
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x140734cc0  shared/tempeffects/BSTempEffectParticle.cpp:519
namespace ns_BSTempEffectParticle_SetDecalImpactData {
class BGSImpactData;
class BSTempEffectParticle;
void BSTempEffectParticle_StartSounds(void *object);

void BSTempEffectParticle_SetDecalImpactData(void *object, void *apObject) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<void **>(bytes + 0xe0) = apObject;
  BSTempEffectParticle_StartSounds(object);
}
}   // namespace ns_BSTempEffectParticle_SetDecalImpactData

// @f4 0x140734ce0  shared/tempeffects/BSTempEffectParticle.cpp:477
namespace ns_BSTempEffectParticle_StartSounds {
struct NiAVObject {
    uint8_t unk00[0xa0];
    uint8_t unkA0[8];
};

struct BSTempEffectParticle {
    uint8_t unk00[0x30];
    NiAVObject* inner;
    uint8_t unk38[0xa8];
    BGSImpactData* pDecalImpactData;
    uint8_t unkE8[8];
    uint8_t unkF0[8];
    uint8_t unkF8[8];
    void StartSounds();
};

struct ImpactSoundData {
    void* rImpactData;
    void* innerData;
    NiAVObject* inner;
    void* pSoundHandle1;
    void* pSoundHandle2;
    bool bPlaySound1;
    bool bPlaySound2;
    bool bLowPriority;
    uint64_t pPool;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;

void BSTempEffectParticle_StopSounds(BSTempEffectParticle* owner);
void BGSImpactManager_PlayImpactDataSounds(Manager* manager, ImpactSoundData* request, uint32_t* result);

void BSTempEffectParticle::StartSounds()
{
    uint32_t debugData;
    BSTempEffectParticle_StopSounds(this);
    NiAVObject* inner = this->inner;
    if (inner && pDecalImpactData)
    {
        ImpactSoundData soundData;
        soundData.rImpactData = pDecalImpactData;
        soundData.innerData = inner->unkA0;
        soundData.inner = inner;
        soundData.pSoundHandle1 = unkF0;
        soundData.pSoundHandle2 = unkF8;
        soundData.bPlaySound1 = true;
        soundData.bPlaySound2 = true;
        soundData.bLowPriority = false;
        soundData.pPool = 0;
        BGSImpactManager_PlayImpactDataSounds(BSTSingletonSDMBase_pinstanceS_BGSImpactManager, &soundData, &debugData);
    }
}
}   // namespace ns_BSTempEffectParticle_StartSounds

// @f4 0x140734d70  shared/tempeffects/BSTempEffectParticle.cpp:494
namespace ns_BSTempEffectParticle_StopSounds {
struct BSTempEffectParticle;

struct BSSoundHandle
{
	char data[0x8];
};

struct Memberf8_Object
{
	char data[0x8];
};

struct BSTempEffectParticle
{
	char pad00[0xf0];
	BSSoundHandle Sound1;
	Memberf8_Object Sound2;
    void StopSounds();
};

unsigned char BSSoundHandle_IsValid(void*);
void BSSoundHandle_Stop(void*);
void BSSoundHandle_Release(void*, unsigned char);

void BSTempEffectParticle::StopSounds()
{
	unsigned char kf02 = BSSoundHandle_IsValid(&Sound1);
	if ((unsigned char)kf02)
	{
	BSSoundHandle_Stop(&Sound1);
	unsigned char kf03 = BSSoundHandle_IsValid(&Sound1);
	if ((unsigned char)kf03)
	{
	BSSoundHandle_Release(&Sound1, 1);
	}
	}
	unsigned char kf82 = BSSoundHandle_IsValid(&Sound2);
	if ((unsigned char)kf82)
	{
	BSSoundHandle_Stop(&Sound2);
	unsigned char kf83 = BSSoundHandle_IsValid(&Sound2);
	if ((unsigned char)kf83)
	{
	BSSoundHandle_Release(&Sound2, 1);
	}
	}
}
}   // namespace ns_BSTempEffectParticle_StopSounds

// @f4 0x140734e10  shared/tempeffects/BSTempEffectParticle.cpp:356
class ParticleEffectNode;
struct ParticleSystem;
struct ParticleEffectRegistry;

class ParticleEffectParent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Detach(ParticleEffectNode* child);
};

class ParticleEffectNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ParticleSystem* AsParticleSystem();

    char base[0x20];
    ParticleEffectParent* parent;
};

struct TempParticleEffect {
    char base[0x30];
    ParticleEffectNode* node;
};

extern ParticleEffectRegistry* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(ParticleEffectRegistry*, ParticleEffectNode*);
extern void TESObjectREFR_RemoveMasterParticleAddonNodes(ParticleSystem*);

void BSTempEffectParticle_Detach(TempParticleEffect* effect)
{
    if (!effect->node)
        return;

    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, effect->node);
    if (effect->node->parent)
        effect->node->parent->Detach(effect->node);

    ParticleSystem* particles = effect->node->AsParticleSystem();
    if (particles)
        TESObjectREFR_RemoveMasterParticleAddonNodes(particles);
}

// @f4 0x140734e70  shared/tempeffects/BSTempEffectParticle.cpp:444
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSTempEffectParticle_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline float AbsFloat(float fVal)
{
    return fVal < 0.0f ? -fVal : fVal;
}

class NiMatrix3
{
public:
    struct Row
    {
        float cells[4];
        Row& operator=(const Row& rhs)
        {
            cells[0] = rhs.cells[0];
            cells[1] = rhs.cells[1];
            cells[2] = rhs.cells[2];
            cells[3] = rhs.cells[3];
            return *this;
        }
        operator __m128() const { return _mm_load_ps(cells); }
        Row& operator=(__m128 v)
        {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];
};

class NiTransform
{
public:
    NiTransform(const NiTransform& a) : m_Rotate(a.m_Rotate) { _mm_storeu_ps(packed, _mm_loadu_ps(a.packed)); }
    NiMatrix3 m_Rotate;
    union
    {
        float packed[4];
        struct
        {
            NiPoint3 m_Translate;
            float m_fScale;
        };
    };

    NiTransform() : m_fScale(1.0f) {}

    NiTransform operator*(const NiTransform& rhs) const
    {
        NiTransform res;
        for (int r = 0; r < 3; ++r)
        {
            __m128 v = rhs.m_Rotate.row[r];
            __m128 p0 = _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(v, v, 0x00));
            __m128 p1 = _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(v, v, 0x55));
            __m128 p2 = _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(v, v, 0xaa));
            res.m_Rotate.row[r] = _mm_add_ps(_mm_add_ps(p0, p1), p2);
        }
        __m128 tv = _mm_load_ps(rhs.packed);
        __m128 tp = _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(tv, tv, 0x00)),
                _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(tv, tv, 0x55))),
            _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(tv, tv, 0xaa)));
        __m128 selfV = _mm_load_ps(packed);
        _mm_store_ps(res.packed, _mm_add_ps(_mm_mul_ps(tp, _mm_shuffle_ps(selfV, selfV, 0xff)), selfV));
        res.m_fScale = m_fScale * rhs.m_fScale;
        return res;
    }
};

struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), f08(0), f10(0), f18(0) {}

    float fTime;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
};

class NiAVObject : public NiRefObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52();
    virtual void Update(NiUpdateData& arData);

    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    NiTransform m_local;
    NiTransform m_world;
};


class NiNode;


class BSTempEffectParticle : public BSTempEffect
{
public:
    virtual bool Update(float afTimeDelta);
    bool CheckAttachParticleObject();

    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    uint64_t ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned int uiFlags;
    uint32_t uiUnused94;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
};

bool BSTempEffectParticle::Update(float afTimeDelta)
{
    if (CheckAttachParticleObject())
    {
        bool bResult = BSTempEffect::Update(afTimeDelta);

        if (spFollowObject && spFollowObject->m_uiRefCount == 1)
            spFollowObject = 0;

        if (spParticleObject && spFollowObject)
        {
            NiTransform newTransform = spFollowObject->m_world * kFollowOffset;
            spParticleObject->m_local.m_Translate = newTransform.m_Translate;
            spParticleObject->m_local.m_Rotate = newTransform.m_Rotate;
            spParticleObject->m_local.m_fScale = AbsFloat(newTransform.m_fScale);

            NiUpdateData updateData;
            spParticleObject->Update(updateData);
        }

        return bResult;
    }
    return true;
}
}   // namespace ns_BSTempEffectParticle_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140735040  shared/tempeffects/BSTempEffectParticle.cpp:316
namespace ns_BSTempEffectParticle_CheckAttachParticleObject {
// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        T* pNew = arOther.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    // Lets go of the object.
    void Clear()
    {
        T* pOld = m_pObject;
        if (pOld)
        {
            m_pObject = 0;
            pOld->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};


namespace BSResource
{
    // What a resource handle points at. The top bits of the control word hold the load state.
    struct EntryBase
    {
        enum
        {
            STATE_MASK   = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY  = 0x40000000
        };

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a volatile; with a plain
        // member the task pointer is not read again after the state test.
        volatile unsigned int uiCtrl;   // 0x0c
    };
}

// Handle to a model in the model database.
class ModelDBHandle
{
public:
    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }

    BSResource::EntryBase* pEntry;   // 0x0
};

// A background task. Its holders count it, and the last one to let go deletes it.
class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned char pad_08[0x28];
    unsigned int  uiRefCount;   // 0x30
    int           eState;       // 0x34
};

// Clones a particle object from its model on a background thread once the model is loaded.
class BGSParticleObjectCloneTask : public IOTask
{
public:
    enum
    {
        STATE_DONE = 5
    };

    unsigned char         pad_38[0x8];
    ModelDBHandle         hModel;     // 0x40
    unsigned char         pad_48[0x8];
    NiPointer<NiAVObject> spClone;    // 0x50
    int                   iQueued;    // 0x58
};

class BackgroundProcessThread
{
public:
    void AddTask(IOTask* apTask);
};

class ModelLoader
{
public:
    unsigned char            pad_0000[0x1300];
    BackgroundProcessThread* pBackgroundThread;   // 0x1300
};

// ModelLoader* pinstanceS
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;


// The task queue interface singleton.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class BSTempEffectParticle
{
public:
    bool CheckAttachParticleObject();

protected:
    void Init();

public:
    unsigned char                         pad_00[0x30];       // BSTempEffect
    NiPointer<NiAVObject>                 spParticleObject;   // 0x30
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;        // 0x38
    ModelDBHandle                         ModelHandle;        // 0x40
    NiPointer<NiNode>                     spParentNode;       // 0x48
    unsigned char                         pad_50[0x98];
    BGSDecalEmitter*                      pDecalEmitter;      // 0xe8
};

// src: PC_PDB_2019 0x140735040
// Answers whether the effect has its particle object. While a clone task is outstanding it first queues the
// task once the model has loaded, then waits for it to finish, takes the clone, initialises the effect and
// drops the task and the parent node.
bool BSTempEffectParticle::CheckAttachParticleObject()
{
    bool bResult = false;
    if (spCloneTask)
    {
        if (spCloneTask->iQueued == 0)
        {
            if (spCloneTask->hModel.IsLoaded())
            {
                spCloneTask->iQueued = 1;
                BSTSingletonSDMBase_pinstanceS_ModelLoader->pBackgroundThread->AddTask(spCloneTask);
            }
        }
        else if (spCloneTask->eState == BGSParticleObjectCloneTask::STATE_DONE)
        {
            spParticleObject = spCloneTask->spClone;
            Init();
            if (pDecalEmitter)
                TaskQueueInterface_pInstance->QueueAddDecalEmitter(pDecalEmitter);
            spCloneTask.Clear();
            spParentNode.Clear();
            bResult = true;
        }
    }
    else
        bResult = true;
    return bResult;
}
}   // namespace ns_BSTempEffectParticle_CheckAttachParticleObject

// @f4 0x140735160  shared/tempeffects/BSTempEffectParticle.cpp:184
namespace ns_BSTempEffectParticle_ctor {
struct BSTempEffectParticle;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiMatrix3;

struct NiMatrix3
{
    float m0[4];
    float m10[4];
    float m20[4];
};


struct BSTempEffectParticle
{
    void* m0;
    uint8_t pad8[0x28];
    NiAVObject* spParticleObject_m_pObject;
    BGSParticleObjectCloneTask* spCloneTask_m_pObject;
    void* ModelHandle_pEntry;
    void* spParentNode_m_pObject;
    float m50[4];
    float m60[4];
    float m70[4];
    NiPoint3 Position;
    float fScale;
    unsigned int uiFlags;
    uint8_t pad94[0x4];
    NiAVObject* spFollowObject_m_pObject;
    unsigned char ma0;
    uint8_t pada1[0x3b];
    int kFollowOffset_m_fScale;
    BGSImpactData* pDecalImpactData;
    BGSDecalEmitter* pDecalEmitter;
    unsigned int Sound1_iSoundID;
    unsigned short mf4;
    uint8_t padf6[0x2];
    unsigned int Sound2_iSoundID;
    unsigned short mfc;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x128];
    Object4* m128;
    uint8_t pad130[0x2];
    unsigned short m132;
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};


extern unsigned char BSTempEffectParticle_vftable[];
Object3* TESObjectCELL_Get3D(void*);
void* BSTempEffect_ctor_TESObjectCELL(void*, void*, float);
void* NiTransform_MakeIdentity(void*);

void* BSTempEffectParticle_ctor(BSTempEffectParticle* apThis, TESObjectCELL* apCell, float afLifetime, Object2* arModelHandle, NiAVObject* apFollowObject, const NiMatrix3& arRotation, const NiPoint3& arPosition, float afScale, unsigned int auiFlags)
{
    BSTempEffect_ctor_TESObjectCELL(apThis, apCell, afLifetime);
    apThis->m0 = BSTempEffectParticle_vftable;
    (&apThis->spParticleObject_m_pObject)[0] = 0;
    apThis->spCloneTask_m_pObject = 0;
    void* value2 = arModelHandle->m0;
    arModelHandle->m0 = 0;
    apThis->ModelHandle_pEntry = value2;
    Object3* result2 = TESObjectCELL_Get3D(apCell);
    Object5* value5;
    if (result2 != 0 && 4 < result2->m132)
    {
        value5 = (Object5*)result2->m128->m20;
    }
    else
    {
        value5 = 0;
    }
    apThis->spParentNode_m_pObject = value5;
    if (value5 != 0)
    {
        _InterlockedIncrement((long*)&value5->m8);
    }
    _mm_store_ps(apThis->m50, _mm_load_ps(arRotation.m0));
    _mm_store_ps(apThis->m60, _mm_load_ps(arRotation.m10));
    _mm_store_ps(apThis->m70, _mm_load_ps(arRotation.m20));
    apThis->Position = arPosition;
    apThis->fScale = afScale;
    apThis->uiFlags = auiFlags;
    apThis->spFollowObject_m_pObject = apFollowObject;
    if (apFollowObject != 0)
    {
        _InterlockedIncrement((long*)&apFollowObject->m_uiRefCount);
    }
    apThis->kFollowOffset_m_fScale = 0x3f800000;
    apThis->pDecalImpactData = 0;
    apThis->pDecalEmitter = 0;
    apThis->Sound1_iSoundID = 0xffffffff;
    (&apThis->mf4)[0] = 0;
    apThis->Sound2_iSoundID = 0xffffffff;
    apThis->mfc = 0;
    NiTransform_MakeIdentity(&apThis->ma0);
    return apThis;
}
}   // namespace ns_BSTempEffectParticle_ctor

// @f4 0x1407354c0  shared/tempeffects/BSTempEffectParticle.cpp:563
namespace ns_BSTempEffectParticle_ResetGravity {
extern __declspec(thread) unsigned int etMemContextS;
extern const __m128 DirectX_g_XMNegateZ, DirectX_g_XMIdentityR1;
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value) throw();

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  unsigned int saved;
};

static __forceinline XMMATRIX XMMatrixRotationY(float Angle) {
  float SinAngle, CosAngle;
  DirectX_XMScalarSinCos(&SinAngle, &CosAngle, Angle);
  __m128 vSin = _mm_set_ss(SinAngle);
  __m128 vCos = _mm_set_ss(CosAngle);
  vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
  XMMATRIX M;
  M.r[2] = vSin;
  M.r[1] = DirectX_g_XMIdentityR1;
  vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
  vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
  M.r[0] = vSin;
  M.r[3] = _mm_set_ps(1, 0, 0, 0);
  return M;
}

struct NiMatrix3 {
  __m128 entry[3];
  void MakeYRotation(float fAngle) throw() {
    XMMATRIX m = XMMatrixRotationY(-fAngle);
    entry[0] = m.r[0];
    entry[1] = m.r[1];
    entry[2] = m.r[2];
  }
};


struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned int auiSize) const throw();
};

template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<NiAVObject *>::Entry Entry;
  enum { Capacity = 6 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() throw() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy() throw();

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapSet;

struct GravityFunctor {
  NiMatrix3 *pMat;
  NiMatrix3 *pMatPI;
  int BSTempEffectParticle_lambda_1b931a86_operator_call(NiAVObject *apObject) const throw();
};

struct GravityVisitor {
  GravityFunctor *pFunctor;
};

extern int BSTBTreePolicy_IterateNode_NiAVObject(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) throw();
extern void ResetGravityRecursive_NiAVObject_BSTScrapSet(NiAVObject *apObject, NiAVObjectScrapSet &arSet) throw();

static __forceinline int VisitNode(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) {
  unsigned int n = apNode->size;
  if (!n)
    return 1;
  NiAVObjectScrapSet::Entry *pEntry = apNode->keys;
  NiAVObjectScrapSet::Node **ppChild = apNode->children;
  do {
    if (*ppChild && BSTBTreePolicy_IterateNode_NiAVObject(*ppChild, arVisitor) != 1)
      return 0;
    if (arVisitor.pFunctor->BSTempEffectParticle_lambda_1b931a86_operator_call(pEntry->key) != 1)
      return 0;
    ++pEntry;
    ++ppChild;
  } while (--n);
  if (*ppChild)
    return BSTBTreePolicy_IterateNode_NiAVObject(*ppChild, arVisitor);
  return 1;
}

static __forceinline void ForEach(NiAVObjectScrapSet &arSet, GravityFunctor &arFunctor) {
  GravityVisitor visitor = {&arFunctor};
  if (arSet.pRoot)
    VisitNode(arSet.pRoot, visitor);
}

class BSTempEffectParticle {
protected:
  static void ResetGravity(NiAVObject *apObject);
};

// src: PC_PDB_2019 0x1407354c0
void BSTempEffectParticle::ResetGravity(NiAVObject *apObject) {
  ScopedMemoryContext context(0x3e);
  NiAVObjectScrapSet set;
  ResetGravityRecursive_NiAVObject_BSTScrapSet(apObject, set);
  NiMatrix3 matPI;
  matPI.MakeYRotation(3.1415927f);
  NiMatrix3 mat;
  GravityFunctor functor = {&mat, &matPI};
  ForEach(set, functor);
}
}   // namespace ns_BSTempEffectParticle_ResetGravity

// @f4 0x140735650  shared/tempeffects/BSTempEffectParticle.cpp:65
namespace ns_CloneFromModelHandle {
extern "C" unsigned char appMain[];
extern "C" unsigned char str_Resource[];
extern "C" unsigned char str_urce[];
extern "C" unsigned char NiExtraData_ms_RTTI[];
extern "C" unsigned char str_A0x6f4c581a[];



struct IntrusivePtr
{
    NiAVObject* object;
};

struct Holder
{
    uint8_t unk00[0x20];
    NiAVObject* object;
};

struct Source
{
    Holder* holder;
};

uint32_t TES_GetUnusedCachedParticleObject(void* tes, NiAVObject* object, IntrusivePtr* ptr);

struct MapTable
{
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    uint8_t unk28[8];
};

struct SetTable
{
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d[3];
};

struct NiCloningProcess
{
    uint8_t unk00[8];
    MapTable mapTable;
    SetTable setTable;
    float Scale_x;
    float Scale_y;
    float Scale_z;
};

NiAVObject* NiObject_Clone_NiCloningProcess(NiAVObject* object, NiCloningProcess* process);
extern "C" IntrusivePtr* NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra(IntrusivePtr* self, NiAVObject* object);
void BSTScatterTableBase_dtor_NiObject_bool_256(SetTable* table);
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(MapTable* table);

// src: PC_PDB_2019 0x140735650
// `anonymous namespace'::CloneFromModelHandle (PDB name; defined at file scope so the checker can bind it)
void CloneFromModelHandle(IntrusivePtr* arspResult, Source* arHandle, uint32_t auiFlags)
{
    NiAVObject* object = arHandle->holder->object;
    if (!object) return;

    object->IncRefCount();

    if ((auiFlags & 1) == 0 || (*(void**)(appMain + 0x10)) == 0 ||
        TES_GetUnusedCachedParticleObject((*(void**)(appMain + 0x10)), object, arspResult) == 0)
    {
        long previous = _InterlockedExchangeAdd((long*)&object->m_uiRefCount, 1);
        bool assignDirectly = static_cast<uint32_t>(previous + 1) <= 3;
        if (assignDirectly)
        {
            NiAVObject* old = arspResult->object;
            if (old != object)
            {
                object->IncRefCount();
                arspResult->object = object;
                if (old)
                    old->DecRefCount();
            }
        }
        if (!assignDirectly && (auiFlags & 2) != 0)
        {
            NiCloningProcess cloneProcess;
            cloneProcess.mapTable.unk10 = (str_Resource + 0x10);
            cloneProcess.mapTable.unk04 = 0;
            cloneProcess.mapTable.unk08 = 0;
            cloneProcess.setTable.unk10 = (str_urce + 0x10);
            cloneProcess.mapTable.unk0c = 0;
            cloneProcess.setTable.unk28 = (*(uint32_t*)(NiExtraData_ms_RTTI + 0x10));
            cloneProcess.mapTable.unk20 = 0;
            cloneProcess.setTable.unk04 = 0;
            cloneProcess.setTable.unk08 = 0;
            cloneProcess.setTable.unk0c = 0;
            cloneProcess.setTable.unk20 = 0;
            cloneProcess.setTable.unk2c = (*(uint8_t*)(str_A0x6f4c581a + 0x10));
            cloneProcess.Scale_z = 1.0f;
            cloneProcess.Scale_y = 1.0f;
            cloneProcess.Scale_x = 1.0f;

            NiAVObject* clone = NiObject_Clone_NiCloningProcess(object, &cloneProcess);
            NiPointer_NiAVObject_operator_assign_BGSObjectInstanceExtra(arspResult, clone);
            BSTScatterTableBase_dtor_NiObject_bool_256(&cloneProcess.setTable);
            BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&cloneProcess.mapTable);
        }
        object->DecRefCount();
    }
    object->DecRefCount();
}
}   // namespace ns_CloneFromModelHandle

// @f4 0x1407357e0  shared/tempeffects/BSTempEffectParticle.cpp:531
namespace ns_ResetGravityRecursive {
class NiNode;
struct NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI NiParticleSystem_ms_RTTI; // NiParticleSystem
extern const NiRTTI NiPSysGravityModifier_ms_RTTI; // NiPSysGravityModifier
class NiTimeController;


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkType) const
    {
        for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
            if (pkRTTI == pkType)
                return true;
        return false;
    }
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Shader and alpha properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData; // Inferred renderer data pointer.
    uint64_t vertexDesc;
    uint16_t uiUnknown158; // meaning unknown
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<class NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin, sFarFadeEnd, sNearFadeBegin, sNearFadeEnd;
};

class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysGravityModifier : public NiPSysModifier
{
public:
    NiAVObject* m_pkGravityObj;
    NiAVObject* GetGravityObject() const { return m_pkGravityObj; }
};

template<class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class T> class NiTPointerList
{
public:
    typedef NiTListItem<T> Node;

    Node* m_pkHead;
    Node* m_pkTail;
    unsigned int m_uiCount;

    const T& GetNext(Node*& pos) const
    {
        const T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiParticleSystem : public NiParticles
{
public:
    typedef NiTPointerList<NiPointer<NiPSysModifier> > ModifierList;
    ModifierList m_kModifierList;
    NiPSysModifier* GetModifierAt(unsigned int index) const
    {
        if (index < m_kModifierList.m_uiCount)
        {
            unsigned int i = 0;
            for (ModifierList::Node* pos = m_kModifierList.m_pkHead; pos;)
            {
                NiPSysModifier* modifier = m_kModifierList.GetNext(pos);
                if (i++ == index)
                    return modifier;
            }
        }
        return 0;
    }
};

template<class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const K&, const V&);
};
template<class T> class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree; // Inferred member name.
    void SetAt(const T& value) { kTree.SetAtImpl(value, value); }
};

namespace
{
// src: PC_PDB_2019 0x1407357e0
void ResetGravityRecursive(NiAVObject* apObject, BSTScrapSet<NiAVObject*>& arSet)
{
    if (!apObject)
        return;
    NiParticleSystem* particles = apObject->IsKindOf(&NiParticleSystem_ms_RTTI) ?
        static_cast<NiParticleSystem*>(apObject) : 0;
    if (particles)
    {
        for (unsigned int i = 0; i < particles->m_kModifierList.m_uiCount; ++i)
        {
            NiPSysModifier* modifier = particles->GetModifierAt(i);
            if (modifier)
            {
                NiPSysGravityModifier* gravity = modifier->IsKindOf(&NiPSysGravityModifier_ms_RTTI) ?
                    static_cast<NiPSysGravityModifier*>(modifier) : 0;
                if (gravity)
                    arSet.SetAt(gravity->GetGravityObject());
            }
        }
    }
    else if (NiNode* node = apObject->IsNode())
    {
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
            ResetGravityRecursive(node->m_kChildren.m_pBase[i], arSet);
    }
}
}
}   // namespace ns_ResetGravityRecursive

// @f4 0x140735b00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectParticle_lambda_a1a55597_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectParticle_lambda_a1a55597_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectParticle_lambda_a1a55597_operator_call

// @f4 0x140735b80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectParticle_lambda_12f2ec80_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectParticle_lambda_12f2ec80_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectParticle_lambda_12f2ec80_operator_call

// @f4 0x140735c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectParticle_lambda_459409f5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectParticle_lambda_459409f5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSTempEffectParticle_lambda_459409f5_operator_call

// @f4 0x140735c60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectParticle_lambda_459409f5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectParticle_lambda_459409f5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSTempEffectParticle_lambda_459409f5_helper_func_cdecl

// @f4 0x140735ce0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectParticle_lambda_b7085680_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSTempEffectParticle_lambda_b7085680_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTempEffectParticle_lambda_b7085680_operator_call

// @f4 0x140735d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectParticle_lambda_b7085680_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSTempEffectParticle_lambda_b7085680_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTempEffectParticle_lambda_b7085680_helper_func_cdecl

// @f4 0x140735d70  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_NiAVObject {
// Stand-in for the linked-list node owned by the container.  src: reasoned name
struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode* next;  // +0x30
};

struct Owner {  // src: reasoned name
    uint64_t unk00;
    uint32_t count;  // +0x08
    uint32_t unk0c;
    void* slot;      // +0x10
    ListNode* head;  // +0x18
};

void BSTBTreePolicy_ClearNode_NiAVObject(Owner* owner, void** slot, void* data, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(Owner* owner, ListNode* node);

// Clears the owner's storage, optionally releasing every node in its list.  src: reasoned name
void ClearOwnerContents(Owner* owner, void* arFunctor, bool abFreeMemory) {
    BSTBTreePolicy_ClearNode_NiAVObject(owner, &owner->slot, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        ListNode* node = owner->head;
        while (node) {
            ListNode* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(owner, current);
        }
    }
    owner->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_NiAVObject

// @f4 0x140735dd0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_NiAVObject {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_NiAVObject(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_NiAVObject(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_NiAVObject(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_NiAVObject

// @f4 0x140735eb0  bscore/bstscrapset.h:82
namespace ns_BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86 {
// BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86: in-order walk of a B-tree root: visits each child subtree and key in turn,
// stopping as soon as a visit asks to stop (returns anything but 1), then the last child.

struct TreeVisitor;

struct TreeNode
{
    int BSTBTreePolicy_IterateNode_NiAVObject(TreeVisitor** a_visitor);

    void* keys[6];
    TreeNode* children[7];
    unsigned int count;
};

int BSTempEffectParticle_lambda_1b931a86_operator_call(TreeVisitor* a_visitor, void* a_key);

struct KeyTree
{
    void BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86(TreeVisitor* a_visitor);

    unsigned char pad00[0x10];
    TreeNode* root;
};

void KeyTree::BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86(TreeVisitor* arFunctor)
{
    TreeVisitor* visitor = arFunctor;
    TreeNode* node = root;
    if (node) {
        unsigned int count = node->count;
        if (count) {
            TreeNode** child = node->children;
            void** key = node->keys;
            do {
                if (*child && (*child)->BSTBTreePolicy_IterateNode_NiAVObject(&visitor) != 1) {
                    return;
                }
                if (BSTempEffectParticle_lambda_1b931a86_operator_call(visitor, *key) != 1) {
                    return;
                }
                ++child;
                ++key;
            } while (--count);
            TreeNode* last = *child;
            if (last) {
                last->BSTBTreePolicy_IterateNode_NiAVObject(&visitor);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86

// @f4 0x140735f60  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_NiAVObject_PreviousValueInvokedDetect {
class NiAVObject;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *,
                       BSTScrapSet<NiAVObject *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapTree;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *,
                     BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc,
                     128, false> {
  typedef NiAVObject *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_NiAVObject(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_NiAVObject(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the NiAVObject * scrap set.
template <>
bool NiAVObjectScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *child = apNode->children[hi];
  if (child) {
    bool ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_NiAVObject(hi, size);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    arAccum.AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_NiAVObject(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_NiAVObject(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_NiAVObject_PreviousValueInvokedDetect

// @f4 0x140736240  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_NiAVObject_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_NiAVObject_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_NiAVObject_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_NiAVObject_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_NiAVObject_BSTScrapSet

// @f4 0x140736320  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_NiAVObject {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_NiAVObject_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_NiAVObject(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_NiAVObject_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_NiAVObject

// @f4 0x1407363c0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_NiAVObject {
struct Visitor;

int BSTempEffectParticle_lambda_1b931a86_operator_call(Visitor* v, void* key);

struct Node
{
    void* keys[6];
    Node* children[7];
    uint32_t count;

    int BSTBTreePolicy_IterateNode_NiAVObject(Visitor** v);
};

int Node::BSTBTreePolicy_IterateNode_NiAVObject(Visitor** arFunctor)
{
    uint32_t n = count;
    int result;
    if (n != 0)
    {
    void** k = keys;
    Node** c = children;
    do
    {
        if (*c)
        {
            result = (*c)->BSTBTreePolicy_IterateNode_NiAVObject(arFunctor);
            if (result != 1) return result;
        }
        result = BSTempEffectParticle_lambda_1b931a86_operator_call(*arFunctor, *k);
        if (result != 1) return result;
        ++c; ++k;
    } while (--n);
    if (*c)
        result = (*c)->BSTBTreePolicy_IterateNode_NiAVObject(arFunctor);
    return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_NiAVObject

// @f4 0x140736550  bscore/bstbtree.h:251
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_NiAVObject(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_NiAVObject_NoOpFunctor(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_NiAVObject(a, b, c, d, false);
}

// @f4 0x140736570  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_NiAVObject {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_NiAVObject(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_NiAVObject

// @f4 0x1407365c0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_NiAVObject {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_NiAVObject(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_NiAVObject

// @f4 0x140736610  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_NiAVObject_BSTScrapSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_NiAVObject_BSTScrapSet(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_NiAVObject_BSTScrapSet

// @f4 0x140736660  bscore/bstscrapset.h:48
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_NiAVObject_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}

// @f4 0x1407366e0  shared/tempeffects/BSTempEffectParticle.cpp:110
namespace ns_BGSParticleObjectCloneTask_ctor {
extern uint8_t BGSParticleObjectCloneTask_vftable[];
void IOTask_ctor(uint64_t, uint64_t, uint8_t);

uint64_t * BGSParticleObjectCloneTask_ctor(uint64_t *self,uint64_t *arHandle,uint32_t auiFlags)

{
  uint64_t value1;

  IOTask_ctor((uint64_t)(self),(uint64_t)(1),(uint8_t)(1));
  *self = (uint64_t)BGSParticleObjectCloneTask_vftable;
  value1 = *arHandle;
  *arHandle = 0;
  self[8] = value1;
  *(uint32_t *)(self + 9) = auiFlags;
  self[10] = 0;
  *(uint32_t *)(self + 0xb) = 0;
  return self;
}
}   // namespace ns_BGSParticleObjectCloneTask_ctor

// @f4 0x1407367e0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_NiAVObject {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t count;
};

struct ReleaseVisitor {
};

struct NodeTree {
    void* unk00;
    uint32_t size;
    int32_t nodeBudget;
    TreeNode* root;
    TreeNode* freeNodes;

    void BSTBTreePolicy_ClearNode_NiAVObject(TreeNode** slot, ReleaseVisitor& visitor, bool release);
    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTObjectArenaScrapAllocBase_dtor();
    void BSTBTreePolicy_dtor_NiAVObject();
};

// Releases every node of the tree and of the free list, then resets the tree.
void NodeTree::BSTBTreePolicy_dtor_NiAVObject()
{
    TreeNode* node = root;
    if (node) {
        ReleaseVisitor visitor;
        uint32_t count = node->count;
        if (count) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_NiAVObject(child, visitor, true);
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode_NiAVObject(child, visitor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(node);
        nodeBudget -= 6;
    }
    TreeNode** slot = &root;
    *slot = 0;
    TreeNode* entry = freeNodes;
    while (entry) {
        TreeNode* current = entry;
        entry = entry->children[0];
        BSTObjectArenaScrapAlloc_Deallocate(current);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTBTreePolicy_dtor_NiAVObject

// @f4 0x140736990  gamebryo/corelibs/nimain/nismartpointer.h:155
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_BGSParticleObjectCloneTask_operator_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}

// @f4 0x140736a60
namespace ns_BGSParticleObjectCloneTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSParticleObjectCloneTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSParticleObjectCloneTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSParticleObjectCloneTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSParticleObjectCloneTask_scalar_deleting_dtor

// @f4 0x140736ac0
namespace ns_BSTempEffectParticle_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTempEffectParticle_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectParticle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTempEffectParticle_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTempEffectParticle_scalar_deleting_dtor

// @f4 0x140736b20
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_NiAVObject(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140736b90  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiAVObject {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiAVObject(Output* output, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->unknown000[auiIndex], 8);
    output->unknown008 = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiAVObject

// @f4 0x140736be0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_NiAVObject {
extern void BSTBTreePolicy_ClearNode_NiAVObject(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_NiAVObject(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_NiAVObject(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_NiAVObject

// @f4 0x140736c40  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_NiAVObject {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_NiAVObject(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_NiAVObject

// @f4 0x140736c80  shared/tempeffects/BSTempEffectParticle.cpp:128

// Does nothing in this class.
void BGSParticleObjectCloneTask::Finish()
{
}

// @f4 0x140736c90  gamebryo/corelibs/nimain/NiTimeController.inl:84
// src: reasoned name - the owner of the float this accessor returns.
class RateHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
    float unk1C;
};

float NiTimeController_GetBeginKeyTime(RateHolder* object)
{
    return object->unk1C;
}

// @f4 0x140736ca0  gamebryo/corelibs/nimain/NiTimeController.inl:94
// Returns the float at offset 0x20 of the object, the ninth float slot.
float NiTimeController_GetEndKeyTime(float* fields)
{
    return fields[8];
}

// @f4 0x140736cb0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.inl:16
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* NiPSysGravityModifier_GetGravityObj(UnkObject* self) {
    return self->unk30;
}

// @f4 0x140736cc0  gamebryo/corelibs/niparticle/NiParticleSystem.inl:59
namespace ns_NiParticleSystem_GetModifierAt {
struct Node {
    Node* next;
    void* prev;
    void* item;
};

struct NiParticleSystem {
    char unk000[0x170];
    Node* m_kModifierList_m_pkHead;
    Node* m_kModifierList_m_pkTail;
    uint32_t m_kModifierList_m_kAllocator;
    void* GetModifierAt(uint32_t index);
};

// Returns the item at the given position in the owner's list, or null.
void* NiParticleSystem::GetModifierAt(uint32_t uiIndex)
{
    if (uiIndex >= m_kModifierList_m_kAllocator) {
        return 0;
    }
    uint32_t i = 0;
    for (Node* node = m_kModifierList_m_pkHead; node;) {
        void* const& item = (&node->item)[0];
        node = node->next;
        void* value = item;
        if (i++ == uiIndex) {
            return value;
        }
    }
    return 0;
}
}   // namespace ns_NiParticleSystem_GetModifierAt

// @f4 0x140736d00  gamebryo/corelibs/niparticle/NiParticleSystem.inl:54
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    unsigned int unk180;
};

unsigned int NiParticleSystem_GetModifierCount(C* self)
{
    return self->unk180;
}

// @f4 0x140736d10  shared/tempeffects/BSTempEffectParticle.h:62
extern const NiRTTI BSTempEffectParticle_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectParticle::GetRTTI() const
{
    return &BSTempEffectParticle_ms_RTTI;
}

// @f4 0x140736d20  gamebryo/corelibs/nimain/nitlistbase.inl:36
struct Object
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t NiTListBase_GetSize(const Object* object)
{
    return object->value;
}

// @f4 0x140736d30  shared/tempeffects/BSTempEffectParticle.h:87
namespace ns_BSTempEffectParticle_GetType {
// src: RTTI .?AVBSTempEffectParticle@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectParticle {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 4 for this class.
uint32_t BSTempEffectParticle::GetType()
{
    return TEMP_EFFECT_PARTICLE;
}
}   // namespace ns_BSTempEffectParticle_GetType

// @f4 0x140736d40  shared/tempeffects/BSTempEffectParticle.cpp:146
namespace ns_BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess {
struct BGSParticleObjectCloneTask
{
    void BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess();

    uint8_t unk00[0x58];
    uint32_t uiAdded; // 0x58
};

// Sets the field at 0x58 to 1.
void BGSParticleObjectCloneTask::BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess()
{
    uiAdded = 1;
}
}   // namespace ns_BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess

// @f4 0x140736d50  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_NiAVObject(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x140736dd0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_NiAVObject {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_NiAVObject(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_NiAVObject

// @f4 0x140736e20  shared/tempeffects/BSTempEffectParticle.cpp:119
namespace ns_BGSParticleObjectCloneTask_Process {
// src: reasoned name
struct Source {
    char unknown000[1];
};

struct Target {
    char unknown000[1];
};

struct BGSParticleObjectCloneTask {
    char unknown000[0x40];
    Source ModelHandle;
    char unknown041[7];
    uint32_t uiFlags;
    char unknown04c[4];
    Target spClone;

    bool BGSParticleObjectCloneTask_Process();
};

void CloneFromModelHandle(Target* target, Source* source, uint32_t count);

// Copies the source into the target; reports false.
bool BGSParticleObjectCloneTask::BGSParticleObjectCloneTask_Process()
{
    CloneFromModelHandle(&spClone, &ModelHandle, uiFlags);
    return false;
}
}   // namespace ns_BGSParticleObjectCloneTask_Process

// @f4 0x140736ef0  shared/tempeffects/BSTempEffectParticle.cpp:125

// Does nothing in this class.
void BGSParticleObjectCloneTask::Run()
{
}

// @f4 0x140736f00  bscore/bstscrapset.h:35
// Copies the leading pointer-sized value from src into dst.
void BSTScrapSet_Entry_Set_NiAVObject(void** dst, void** src) {
    *dst = *src;
}

// @f4 0x140736f10  bscore/bsthashmap.h:182
namespace ns_BSTHashMapBase_SetAt_BSTBTreePolicy {
void BSTBTreePolicy_SetAtImpl_NiAVObject_BSTScrapSet();

void BSTHashMapBase_SetAt_BSTBTreePolicy(void)
{
    BSTBTreePolicy_SetAtImpl_NiAVObject_BSTScrapSet();
    return;
}
}   // namespace ns_BSTHashMapBase_SetAt_BSTBTreePolicy

// @f4 0x140736f20  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_NiAVObject_BSTScrapSet {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_NiAVObject_PreviousValueInvokedDetect(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_NiAVObject_BSTScrapSet(BTree* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_NiAVObject_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_NiAVObject_BSTScrapSet

// @f4 0x140737090  bscore/bstbtree.h:883
struct Slot;

void BSTBTreePolicy_ShiftRight_NiAVObject(Slot** slots, uint32_t first, uint32_t last)
{
    const uint32_t count = last - first;
    if (count != 0)
    {
        const size_t index = first;
        const size_t bytes = count * sizeof(*slots);
        Slot** source = slots + index;
        memmove_s(source + 1, bytes, source, bytes);
        memmove_s(slots + (index + 8), bytes, slots + (index + 7), bytes);
    }
}

// @f4 0x142a64070  shared/tempeffects/BSTempEffectParticle.cpp:56
namespace ns_init_BSTempEffectParticle_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectParticle_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectParticle type by name.  src: STRING "BSTempEffectParticle"
void init_BSTempEffectParticle_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectParticle_ms_RTTI, "BSTempEffectParticle", &BSTempEffect_ms_RTTI);
}
}   // namespace ns_init_BSTempEffectParticle_ms_RTTI

// @f4 0x142a64090  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSTempEffectParticle[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectParticle()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSTempEffectParticle, 0);
}
