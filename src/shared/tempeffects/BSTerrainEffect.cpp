// Functions of shared/tempeffects/BSTerrainEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <limits.h>
#include <new>
#include "BSSpinLock.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "NiMatrix3.h"
#include "shared/HandleManager.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "types/TESObjectCELL.h"
#include "shared/NiQuaternion.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "enums/BSContainer.h"
#include "enums/TEMP_EFFECT_TYPE.h"

// @f4 0x14073a900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTerrainEffect_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTerrainEffect_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTerrainEffect_lambda_3917b636_operator_call

// @f4 0x14073a950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTerrainEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTerrainEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSTerrainEffect_lambda_4b841932_operator_call

// @f4 0x14073aa40  shared/tempeffects/BSTerrainEffect.cpp:153
namespace ns_BSTerrainEffect_BoneAdjustment_SampleHeight {
extern "C" void* tes_2;
extern "C" void TES_GetLandHeight(void* a, void* b, float* out);

extern "C" void BSTerrainEffect_BoneAdjustment_SampleHeight(void* self, float value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* rdx = *reinterpret_cast<void**>(p + 0x30);
    float result;
    TES_GetLandHeight(tes_2, reinterpret_cast<uint8_t*>(rdx) + 0xA0, &result);
    *reinterpret_cast<float*>(p + 0x38) = result - value;
}
}   // namespace ns_BSTerrainEffect_BoneAdjustment_SampleHeight

// @f4 0x14073b2c0  shared/tempeffects/BSTerrainEffect.cpp:394
namespace ns_BSTerrainEffect_SetupTerrainEffect {
// src: PC_PDB_2019 0x14073b2c0

class TESObjectREFR;
class NiPoint3;
class TES;

template <unsigned int BITS, unsigned int SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class H>
class BSPointerHandle {
public:
    H m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};


class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};


class TESObjectREFR {
public:
    char m_pad00[0x20];
    BSHandleRefObject m_refObject;
    char m_pad01[0xa0];
    NiPoint3 m_position;

    NiMatrix3& GetOrientation(NiMatrix3& out) const throw();
};


class TES {
public:
    TESObjectCELL* GetCellForPoint(NiPoint3 pt) throw();
};

extern "C" { extern TES* tes_2; }

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefrHandle& handle, NiPointer<TESObjectREFR>& out) throw();
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

class BSTerrainEffect {
public:
    char m_pad00[0x10];
    TESObjectCELL* pCell;
    char m_pad01[0x24 - 0x20];
    bool bInitialized;
    char m_pad02[0x38 - 0x25];
    NiQuaternion Orientation;
    NiPoint3 Position;
    char m_pad03[0x9c - 0x54];
    RefrHandle hTarget;
    char m_pad04[0xa8 - 0xa0];
    unsigned int uiPhysGroup;

    virtual bool SetupTerrainEffect(char const* apEffectName, RefrHandle ahTarget, unsigned int auiPhysWorldCollisionGroup) throw();
    void BeginEffect() throw();
private:
    bool InitializeModel(char const* apEffectName) throw();
};

// src: PC_PDB_2019 0x14073b2c0
bool BSTerrainEffect::SetupTerrainEffect(char const* apEffectName, RefrHandle ahTarget, unsigned int auiPhysWorldCollisionGroup) throw()
{
    if (!bInitialized)
    {
        if (InitializeModel(apEffectName))
        {
            hTarget = ahTarget;

            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
            NiPointer<TESObjectREFR> localRefr(sptarget);
            if (localRefr.m_pObject)
            {
                NiMatrix3 rot;
                NiMatrix3& m = localRefr.m_pObject->GetOrientation(rot);
                Orientation.FromRotation(m);

                Position = localRefr.m_pObject->m_position;
                TESObjectCELL* cell = tes_2->GetCellForPoint(Position);
                uiPhysGroup = auiPhysWorldCollisionGroup;
                pCell = cell;
                BeginEffect();
                releaseRefr(localRefr.m_pObject);
            }
        }
    }
    return bInitialized;
}
}   // namespace ns_BSTerrainEffect_SetupTerrainEffect

// @f4 0x14073b3f0  shared/tempeffects/BSTerrainEffect.cpp:206
namespace ns_BSTerrainEffect_Update {
struct BSTerrainEffect;
struct Result0;
struct Type2_50;
struct Localm38;
class NiNode;

struct Member70_Object
{
	char data[0x18];
};

struct BSTerrainEffect
{
	char pad00[0x20];
	float fAge;
	unsigned char bInitialized;
	char pad25[0x4b];
	Member70_Object DynamicAdjustmentsA;
	NiNode* spModel;
};

struct Result0
{
	char pad00[0x50];
	Type2_50* p50;
};

struct Type2_50
{
	unsigned __int64 u0;
};

struct Localm38
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class NiNode
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers(void*);
};

extern float fCellAppTime;
Result0* NiControllerManager_GetNiControllerManager(NiNode*);
void BSTerrainEffect_SampleAdjustments(BSTerrainEffect*, void*);
void BSTerrainEffect_ApplyAdjustments(BSTerrainEffect*);

unsigned int BSTerrainEffect_Update(BSTerrainEffect* apThis, float afTimeDelta)
{
	Localm38 updateData;
	NiNode* p882 = apThis->spModel;
	if (p882)
	{
	Result0* niControllerManager = NiControllerManager_GetNiControllerManager(p882);
	if (niControllerManager)
	{
	Type2_50* p502 = niControllerManager->p50;
	if (niControllerManager->p50->u0)
	{
	NiNode* p883 = apThis->spModel;
	float f202 = afTimeDelta + apThis->fAge;
	updateData.u10 = 1;
	updateData.u8 = 0;
	updateData.u18 = 0;
	apThis->fAge = f202;
	float v4 = fCellAppTime;
	updateData.f0 = v4;
	p883->UpdateControllers(&updateData);
	BSTerrainEffect_SampleAdjustments(apThis, &apThis->DynamicAdjustmentsA);
	BSTerrainEffect_ApplyAdjustments(apThis);
	}
	}
	}
	return apThis->bInitialized;
}
}   // namespace ns_BSTerrainEffect_Update

// @f4 0x14073b800  shared/tempeffects/BSTerrainEffect.cpp:482
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int BSTerrainEffect_GetManagerHandlesSaveLoad(UnkObject* self) {
    return self->unk24;
}

// @f4 0x14073b810  shared/tempeffects/BSTerrainEffect.cpp:522
uint32_t BSTerrainEffect_ProcessEvent(uint64_t self, uint64_t arEvent)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arEvent);
    if (value1 != 0) {
        return 0;
    }
    *reinterpret_cast<uint8_t*>(self - 0xc) = static_cast<uint8_t>(0);
    return 0;
}

// @f4 0x14073b830  shared/tempeffects/BSTerrainEffect.cpp:423
namespace ns_BSTerrainEffect_SampleAdjustments {
// src: shared symbol map (class keys and member functions come from the executable's RTTI)

// src: shared symbol map (NiMatrix3 const& in BoneAdjustment::SampleOrientation)
class NiMatrix3 {
public:
    __m128 row[3];
};

class NiNode {
public:
    char pad00[0x70];
    NiMatrix3 m_kWorld;
    NiPoint3 translate;
    char padAC[4];
};

class TES {
public:
    bool GetLandHeight(const NiPoint3& point, float& height);
};


class BSTerrainEffect {
public:
    class BoneAdjustment {
    public:
        char pad00[0x30];
        NiNode* object;
        float relativeHeight;
        char pad3C[4];

        void SampleOrientation(const NiMatrix3& rotation);
    };

    typedef BSTArray<BoneAdjustment, BSTArrayHeapAllocator> BoneAdjustmentArray;

private:
    void SampleAdjustments(BoneAdjustmentArray& arAdjustmentsA);

    char pad00[0x88];
    NiNode* view;
};

extern const __m128 DirectX_g_XMIdentityR3;
extern void* tes_2;
void BSTerrainEffect::SampleAdjustments(BoneAdjustmentArray& arAdjustmentsA)
{
    NiNode* view = this->view;
    if (!view) {
        return;
    }
    BoneAdjustment* end = 0;
    BoneAdjustment* adjustment = 0;
    __m128 row0 = _mm_load_ps((const float*)&view->m_kWorld.row[0]);
    __m128 row1 = _mm_load_ps((const float*)&view->m_kWorld.row[1]);
    __m128 row2 = _mm_load_ps((const float*)&view->m_kWorld.row[2]);
    __m128 row3 = DirectX_g_XMIdentityR3;
    float viewHeight = view->translate.z;
    NiMatrix3 worldToSkin;
    NiMatrix3 rotation2 = {
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0x44), _mm_shuffle_ps(row2, row3, 0x44), 0x88),
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0x44), _mm_shuffle_ps(row2, row3, 0x44), 0xDD),
        _mm_shuffle_ps(_mm_shuffle_ps(row0, row1, 0xEE), _mm_shuffle_ps(row2, row3, 0xEE), 0x88),
    };
    worldToSkin = rotation2;

    if (arAdjustmentsA.size) {
        adjustment = static_cast<BoneAdjustment*>(arAdjustmentsA.data);
        end = adjustment + arAdjustmentsA.size;
    }
    for (BoneAdjustment* p = adjustment; p != end; ++p) {
        BoneAdjustment* adjustment = p;
        float height;
        static_cast<TES*>(tes_2)->GetLandHeight(adjustment->object->translate, height);
        adjustment->relativeHeight = height - viewHeight;
        adjustment->SampleOrientation(worldToSkin);
    }
}
}   // namespace ns_BSTerrainEffect_SampleAdjustments

// @f4 0x14073b940  shared/tempeffects/BSTerrainEffect.cpp:236
namespace ns_BSTerrainEffect_ApplyAdjustments {
struct Point4
{
    float x;
    float y;
    float z;
    float w;

    void Set(float ax, float ay, float az, float aw)
    {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }
    Point4& operator=(const Point4& o)
    {
        Set(o.x, o.y, o.z, o.w);
        return *this;
    }
};

struct Matrix3
{
    Point4 entry[3];
};

struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    Point3& operator=(const Point3& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Node
{
    char pad00[0x30];
    Matrix3 rotate;       // 0x30
    Point3 translate;     // 0x60
};

struct Placement
{
    Matrix3 rotate;       // 0x00
    Node* node;           // 0x30
    float zOffset;                  // 0x38
    char pad3c[4];
};

struct PlacementArray
{
    Placement* data;
    uint32_t capacity;
    char pad0c[4];
    uint32_t size;

    Placement* begin() { return size == 0 ? 0 : data; }
    Placement* end() { return size == 0 ? 0 : data + size; }
};

struct BSTerrainEffect
{
    char pad00[0x58];
    PlacementArray first;     // 0x58
    PlacementArray second;    // 0x70

    void BSTerrainEffect_ApplyAdjustments();
};

static inline void Apply(Placement* p)
{
    Point3 pos(p->node->translate.x, p->node->translate.y, p->node->translate.z + p->zOffset);
    p->node->translate = pos;
    p->node->rotate = p->rotate;
}

void BSTerrainEffect::BSTerrainEffect_ApplyAdjustments()
{
    for (Placement* it = first.begin(), *last = first.end(); it != last; ++it)
        Apply(it);
    for (Placement* it = second.begin(), *last = second.end(); it != last; ++it)
        Apply(it);
}
}   // namespace ns_BSTerrainEffect_ApplyAdjustments

// @f4 0x14073bf10  shared/tempeffects/BSTerrainEffect.cpp:326
extern "C" {
    void BSTArray_Add_BSTerrainEffect(void* param_rcx, void* param_rdx);
}

int32_t BSTerrainEffect_lambda_905efc90_operator_call(void* self, void* apBone)
{
    void* param_rcx_deref_1 = *(void**)self;
    void* param_rdx_deref = *(void**)apBone;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref_1;

    BSTArray_Add_BSTerrainEffect(param_rcx_deref_2, param_rdx_deref);

    return 1;
}

// @f4 0x14073bf50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTerrainEffect_lambda_8b56bc8a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTerrainEffect_lambda_8b56bc8a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTerrainEffect_lambda_8b56bc8a_operator_call

// @f4 0x14073bfd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTerrainEffect_lambda_87bcb39c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTerrainEffect_lambda_87bcb39c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTerrainEffect_lambda_87bcb39c_operator_call

// @f4 0x14073c0a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTerrainEffect_lambda_8d6cb121_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSTerrainEffect_lambda_8d6cb121_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTerrainEffect_lambda_8d6cb121_operator_call

// @f4 0x14073c0c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTerrainEffect_lambda_8d6cb121_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSTerrainEffect_lambda_8d6cb121_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTerrainEffect_lambda_8d6cb121_helper_func_cdecl

// @f4 0x14073c110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTerrainEffect_lambda_ecf20a04_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTerrainEffect_lambda_ecf20a04_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSTerrainEffect_lambda_ecf20a04_operator_call

// @f4 0x14073c160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTerrainEffect_lambda_ecf20a04_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTerrainEffect_lambda_ecf20a04_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSTerrainEffect_lambda_ecf20a04_helper_func_cdecl

// @f4 0x14073c1e0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_d0f260b9 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct CacheKey {  // src: reasoned name from the hash and reference count
    uint32_t hash;
    uint32_t keyIndex;
    uint32_t keyFlags;
    volatile long refCount;
};

struct CacheValue;
struct CacheValueHandle {  // src: reasoned name from the value pointer
    const CacheValue* value;
};

struct CacheValueSource {  // src: reasoned name from the indirect value access
    const CacheValueHandle* handle;
};

struct CacheEntry {  // src: reasoned name from the table slots
    CacheKey key;
    CacheValue* value;
    void* firstLink;
    void* secondLink;
    uint32_t flags;
};

struct CacheAccessState {  // src: reasoned name from the reader count and writer bit
    volatile long nativeValue;

    long CompareExchange(const CacheAccessState& desired, const CacheAccessState& expected)
    {
        return _InterlockedCompareExchange(&nativeValue, desired.nativeValue, expected.nativeValue);
    }

    bool TryPromote()
    {
        CacheAccessState desired = { LONG_MIN };
        CacheAccessState expected = { 1 };
        return CompareExchange(desired, expected) == 1;
    }

    void ExchangeAfterFence(long replacement)
    {
        CacheAccessState desired = { replacement };
        _mm_mfence();
        _InterlockedExchange(&nativeValue, desired.nativeValue);
    }
};

struct CacheLockBackoff {  // src: reasoned name from the spin count and sleep intervals
    uint32_t retries;

    void Wait()
    {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct EntryCache {  // src: reasoned name from the hashed slots and retained entries
    CacheAccessState access;
    CacheEntry** slots;
    uint32_t capacity;
    uint32_t deletedCount;
    uint32_t entryCount;
    uint32_t growthThreshold;
    uint32_t revision;

    CacheEntry* GetOrInsert(const CacheKey& key, const CacheValueSource& source);
};

extern CacheEntry BSResource_REntryCache_deadbeef_NiNode;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

CacheEntry* BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(EntryCache* cache, const CacheKey& key);
void BSResource_REntryCache_RemoveTombstones_NiNode(EntryCache* cache);
CacheEntry** BSResource_REntryCache_Search_NiNode(EntryCache* cache, const CacheKey& key, CacheEntry* deletedEntry);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void BSResource_EntryBase_ctor_BSResourceEntryDB(CacheKey* destination, const CacheKey& key);
void BSResource_SDirectory2_Retrieve_Stream(const CacheValue* value, CacheValue** destination);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* block);

// src: reasoned name from looking up and inserting a reference-counted entry
CacheEntry* EntryCache::GetOrInsert(const CacheKey& arID, const CacheValueSource& arFunctor)
{
    CacheEntry* const deletedEntry = &BSResource_REntryCache_deadbeef_NiNode;
    CacheEntry* entry = nullptr;
    CacheLockBackoff backoff = { 0 };
    do {
        long readers = access.nativeValue & LONG_MAX;
        CacheAccessState expected = { readers };
        CacheAccessState desired = { readers + 1 };
        long observed = access.CompareExchange(desired, expected);
        while (observed != readers) {
            if (observed < 0) {
                backoff.Wait();
                readers = access.nativeValue;
            } else {
                readers = observed;
            }
            readers &= LONG_MAX;
            expected.nativeValue = readers;
            desired.nativeValue = readers + 1;
            observed = access.CompareExchange(desired, expected);
        }

        CacheEntry** slot = BSResource_REntryCache_Search_NiNode(this, arID, deletedEntry);
        if (slot) {
            CacheEntry* current = *slot;
            unsigned int replacingDeleted = current == deletedEntry;
            if (!replacingDeleted && current) {
                _InterlockedIncrement(&current->key.refCount);
                entry = current;
                _mm_mfence();
                _InterlockedDecrement(&access.nativeValue);
                continue;
            }

            if (entryCount + 1 < growthThreshold) {
                bool promoted = access.TryPromote();
                if (!promoted) {
                    _InterlockedDecrement(&access.nativeValue);
                    backoff.Wait();
                    continue;
                }

                _mm_mfence();
                entry = BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(this, arID);
                BSResource_SDirectory2_Retrieve_Stream(arFunctor.handle->value, &entry->value);
                if (capacity > 32 && deletedCount > capacity / 2) {
                    BSResource_REntryCache_RemoveTombstones_NiNode(this);
                    uint32_t mask = capacity - 1;
                    uint32_t index = entry->key.hash & mask;
                    CacheEntry** currentSlots = slots;
                    uint32_t remaining = mask;
                    do {
                        if (!currentSlots[index]) {
                            currentSlots[index] = entry;
                            remaining = 1;
                        } else {
                            index = (index * 5 + 1) & mask;
                        }
                    } while (--remaining);
                    ++entryCount;
                    ++revision;
                } else {
                    *slot = entry;
                    deletedCount -= replacingDeleted;
                    ++entryCount;
                    ++revision;
                }
                access.ExchangeAfterFence(0);
                continue;
            }
        }

        bool promoted = access.TryPromote();
        if (!promoted) {
            _InterlockedDecrement(&access.nativeValue);
            backoff.Wait();
            continue;
        }

        _mm_mfence();
        uint32_t newCapacity = capacity << 1;
        CacheEntry** newSlots = static_cast<CacheEntry**>(BSResource_DAP_Allocate(newCapacity * 8));
        memset(newSlots, 0, newCapacity * sizeof(*newSlots));
        for (uint32_t i = 0; i < capacity; ++i) {
            CacheEntry** currentSlots = slots;
            CacheEntry* current = currentSlots[i];
            if (current && current != &BSResource_REntryCache_deadbeef_NiNode) {
                uint32_t mask = newCapacity - 1;
                uint32_t index = mask & current->key.hash;
                uint32_t remaining = mask;
                do {
                    if (!newSlots[index]) {
                        newSlots[index] = current;
                        remaining = 1;
                    } else {
                        index = (index * 5 + 1) & mask;
                    }
                } while (--remaining);
            }
        }

        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        CacheEntry* storage = static_cast<CacheEntry*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(CacheEntry), 0, false));
        if (storage) {
            BSResource_EntryBase_ctor_BSResourceEntryDB(&storage->key, arID);
            storage->firstLink = nullptr;
            storage->secondLink = nullptr;
            storage->flags = 0;
            entry = storage;
        } else {
            entry = nullptr;
        }
        BSResource_SDirectory2_Retrieve_Stream(arFunctor.handle->value, &entry->value);

        uint32_t mask = newCapacity - 1;
        uint32_t index = entry->key.hash & mask;
        uint32_t remaining = mask;
        do {
            if (!newSlots[index]) {
                newSlots[index] = entry;
                remaining = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        } while (--remaining);

        BSResource_DAP_Deallocate(slots);
        uint32_t newThreshold = (newCapacity * 2) / 3;
        capacity = newCapacity;
        slots = newSlots;
        deletedCount = 0;
        if (newThreshold < 16) {
            newThreshold = 16;
        }
        ++entryCount;
        ++revision;
        growthThreshold = newThreshold;

        access.ExchangeAfterFence(0);
    } while (!entry);

    return entry;
}
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_d0f260b9

// @f4 0x14073c590  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSTerrainEffect {
struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

struct TargetEntry
{
    NiMatrix3 rotation;
    void* target;
    uint32_t state;

    TargetEntry(void* object) : rotation(NiMatrix3_IDENTITY), target(object), state(0) {}
};

struct TargetEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add_BSTerrainEffect(void* object);
};

uint32_t TargetEntryArray::BSTArray_Add_BSTerrainEffect(void* aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(TargetEntry));
    if (index != 0xFFFFFFFF)
        new (static_cast<TargetEntry*>(data) + index) TargetEntry(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTerrainEffect

// @f4 0x14073c610  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Add_NiNode {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

struct TargetEntry
{
    NiMatrix3 rotation;
    void* target;
    uint32_t state;

    TargetEntry(void* object) : rotation(NiMatrix3_IDENTITY), target(object), state(0) {}
};

struct TargetEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Add_NiNode(void* object);
};

// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiNode * __ptr64> in the 2019 PC symbols; placeholder name kept (template: BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiNode * __ptr64>)
uint32_t TargetEntryArray::BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Add_NiNode(void* aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(TargetEntry));
    if (index != 0xFFFFFFFF)
        new (static_cast<TargetEntry*>(data) + index) TargetEntry(aP0);
    return index;
}
}   // namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Add_NiNode

// @f4 0x14073c760  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PositionPlayerEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x14073c7b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PositionPlayerEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PositionPlayerEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PositionPlayerEvent

// @f4 0x14073c800  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_905efc90 {
// src: PC_PDB_2019 0x14073c800

extern "C" const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" const void* BSTArrayBase_IAllocatorFunctor_vftable;
extern "C" const __m128 NiMatrix3_IDENTITY;
extern "C" const __m128 NiMatrix3_IDENTITY_m_pEntry_1_v_x;
extern "C" const __m128 NiMatrix3_IDENTITY_m_pEntry_2_v_x;

class NiAVObject;

struct TargetArray {
    char* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t itemSize);

struct AllocatorFunctor {
    const void* vtable;
    TargetArray* allocator;
    AllocatorFunctor(TargetArray* a) : vtable(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
    ~AllocatorFunctor() { vtable = &BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct EffectBoneFunctor {
    TargetArray* rTerrainAdjustmentsA;
};

struct FunctorClosure {
    EffectBoneFunctor* capture;
};

struct SourceArray {
    const NiAVObject** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

uint32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_905efc90(const SourceArray* self, const FunctorClosure* functor) {
    const NiAVObject* const* cur = self->size == 0 ? nullptr : self->data;
    const NiAVObject* const* end = self->size == 0 ? nullptr : self->data + self->size;
    for (; cur != end; ++cur) {
        const NiAVObject* obj = *cur;
        TargetArray* target = functor->capture->rTerrainAdjustmentsA;
        uint32_t idx = BSTArrayBase_AddUninitialized(&target->size, &AllocatorFunctor(target), target->capacity, 0x40);
        if (idx != (uint32_t)-1) {
            char* elem = target->data + ((size_t)idx << 6);
            if (elem) {
                _mm_store_ps((float*)elem, _mm_load_ps((const float*)&NiMatrix3_IDENTITY));
                _mm_store_ps((float*)elem + 4, _mm_load_ps((const float*)&NiMatrix3_IDENTITY_m_pEntry_1_v_x));
                _mm_store_ps((float*)elem + 8, _mm_load_ps((const float*)&NiMatrix3_IDENTITY_m_pEntry_2_v_x));
                *(const NiAVObject**)(elem + 0x30) = obj;
                *(uint32_t*)(elem + 0x38) = 0;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_905efc90

// @f4 0x14073c910  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PositionPlayerEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_PositionPlayerEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PositionPlayerEvent_ArrayEqualFunctor

// @f4 0x14073c970  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PositionPlayerEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_PositionPlayerEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_PositionPlayerEvent

// @f4 0x14073c9d0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_EffectBoneFunctor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int EffectBoneFunctor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_EffectBoneFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = EffectBoneFunctor_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_EffectBoneFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_EffectBoneFunctor

// @f4 0x14073ca90  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_InstallPhysHandlerFunctor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int InstallPhysHandlerFunctor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_InstallPhysHandlerFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = InstallPhysHandlerFunctor_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_InstallPhysHandlerFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_InstallPhysHandlerFunctor

// @f4 0x14073cb50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t count;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

Array* BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_ctor(Array* array)
{
    BSTArrayHeapAllocator_ctor(&array->storage);
    BSTArrayBase_ctor(&array->count);
    return array;
}
}   // namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_ctor

// @f4 0x14073cb90  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_ctor {
// ConcreteTempEffectFactory<BSTerrainEffect, 0>
struct BSTerrainEffectFactory
{
    const void* vtable;
};

extern const void* const ConcreteTempEffectFactory_BSTerrainEffect_0_vftable[];  // ConcreteTempEffectFactory<BSTerrainEffect, 0> vftable

void ITempEffectFactory_RegisterFactory(uint32_t functorType, BSTerrainEffectFactory* factory);  // TempEffectFactory registry: register type

// src: RTTI ConcreteTempEffectFactory<BSTerrainEffect,0> (constructor: vtable store, then registers the factory)
BSTerrainEffectFactory* BSTerrainEffectFactory_Construct(BSTerrainEffectFactory* factory)
{
    factory->vtable = ConcreteTempEffectFactory_BSTerrainEffect_0_vftable;
    ITempEffectFactory_RegisterFactory(0x0, factory);
    return factory;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_ctor

// @f4 0x14073cc60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_dtor {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTerrainEffect_BoneAdjustmentArray::BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_dtor

// @f4 0x14073ccc0  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* ConcreteTempEffectFactory_BSTerrainEffect_0_vftable[];
extern void* ITempEffectFactory_vftable[];
void ITempEffectFactory_UnregisterFactory(unsigned int);

void ConcreteTempEffectFactory_BSTerrainEffect_0_dtor(Object* apThis)
{
	apThis->pVtable = ConcreteTempEffectFactory_BSTerrainEffect_0_vftable;
	ITempEffectFactory_UnregisterFactory(0);
	apThis->pVtable = ITempEffectFactory_vftable;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_dtor

// @f4 0x14073cd20
namespace ns_PhysicsWorldHandler_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct PhysicsWorldHandler
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable[];

void PhysicsWorldHandler_dtor(PhysicsWorldHandler* apThis)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable;
}
}   // namespace ns_PhysicsWorldHandler_dtor

// @f4 0x14073cdb0  shared/tempeffects/BSTerrainEffect.cpp:315
namespace ns_EffectBoneFunctor_operator_call {
// src: PC_PDB_2019 0x14073cdb0


class NiAVObject
{
public:
    char pad00[0x28];
    NiNode* pParent;   // +0x28
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(Allocator::data); }
    void SetCapacity(uint32_t auiNewCapacity)
    {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiNewCapacity, sizeof(T));
    }
};

namespace BSSkin
{
    class Instance
    {
    public:
        char pad00[0x10];
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> kBones;            // +0x10
        BSTArray<void*, BSTArrayHeapAllocator> kWorldTransforms;               // +0x28
    };
}


class BSGeometry : public NiAVObject
{
public:
    char pad30[0x140 - 0x30];
    NiPointer<BSSkin::Instance> spSkinInstance;   // +0x140
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

namespace BSTerrainEffect
{
    struct BoneAdjustment
    {
        char pad00[0x40];
    };
}

typedef BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> BoneAdjustmentArray;

uint32_t BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Add_NiNode(BoneAdjustmentArray& arArray, NiNode* apNode);

struct EffectBoneFunctor;

struct EffectBoneClosure
{
    EffectBoneFunctor* pThis;
};

void BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_905efc90(const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& arArray, const EffectBoneClosure& arFunctor);

struct EffectBoneFunctor
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

    BoneAdjustmentArray& rTerrainAdjustmentsA;
    BoneAdjustmentArray& rDynamicAdjustmentsA;
};

BSVisit::BSVisitControl EffectBoneFunctor::operator()(BSGeometry* apGeometry)
{
    BSSkin::Instance* pSkin = apGeometry->spSkinInstance;
    if (pSkin) {
        uint32_t uiBoneCount = pSkin->kWorldTransforms.size;
        if (uiBoneCount > 1) {
            rTerrainAdjustmentsA.SetCapacity(rTerrainAdjustmentsA.capacity + uiBoneCount);
            EffectBoneClosure kClosure = { this };
            BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_905efc90(pSkin->kBones, kClosure);
            return BSVisit::BSVISIT_CONTINUE;
        } else if (uiBoneCount == 1) {
            NiNode* pNode = pSkin->kBones.GetData()[0]->pParent;
            if (pNode) {
                BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Add_NiNode(rDynamicAdjustmentsA, pNode);
            }
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace ns_EffectBoneFunctor_operator_call

// @f4 0x14073ce50  shared/tempeffects/BSTerrainEffect.cpp:110
namespace ns_InstallPhysHandlerFunctor_operator_call {
void* AllocateDefaultAlignedBytes(uint64_t auiBytes);




class BSFixedString
{
public:
    bool operator==(const BSFixedString& rhs) const
    {
        return m_kHandle == rhs.m_kHandle;
    }

    const char* m_kHandle;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* GetHeadPos() const
    {
        return m_pkHead;
    }

    T& GetNext(NiTListItem<T>*& pos) const
    {
        T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
};

class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
};

class BSPSysHavokUpdateModifier : public NiPSysModifier
{
public:
    class ICollisionObjectHandler
    {
    public:
        ICollisionObjectHandler(const void* apVftable) : vftable(apVftable) {}
        const void* vftable;
    };

    void SetCollisionObjectHandler(ICollisionObjectHandler* apHandler);
};

struct NiAVObjectBlock
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
};

class NiParticleSystem : public NiObject
{
public:
    NiPSysModifier* GetModifierByName(const BSFixedString& akName) const
    {
        NiTListItem<NiPSysModifier*>* pos = m_kModifierList.GetHeadPos();
        while (pos)
        {
            NiPSysModifier* modifier = m_kModifierList.GetNext(pos);
            if (modifier && modifier->m_kName == akName)
            {
                return modifier;
            }
        }
        return 0;
    }

    NiAVObjectBlock block10;
    NiAVObjectBlock block50;
    NiAVObjectBlock block90;
    NiAVObjectBlock blockD0;
    NiAVObjectBlock block110;
    uint64_t uiVertexDesc;
    uint64_t field158;
    uint64_t m_spModelData_m_pObject;
    uint64_t field168;
    NiTPointerList<NiPSysModifier*> m_kModifierList;
};

class BSGeometry : public NiObject
{
public:
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual NiParticleSystem* IsParticleSystem();
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

extern BSFixedString BSPSysHavokUpdateModifier_HavokUpdateModTagS;
extern const NiRTTI NiMeshParticleSystem_ms_RTTI;
extern const NiRTTI BSPSysHavokUpdateModifier_ms_RTTI;
extern const void* PhysicsWorldHandler_vftable;

namespace
{
    class PhysicsWorldHandler : public BSPSysHavokUpdateModifier::ICollisionObjectHandler
    {
    public:
        PhysicsWorldHandler(const NiPointer<NiRefObject>& aspWorld, uint32_t auiLayer)
            : ICollisionObjectHandler(&PhysicsWorldHandler_vftable), spWorld(aspWorld), uiLayer(auiLayer)
        {
        }

        NiPointer<NiRefObject> spWorld;
        uint32_t uiLayer;
    };

    struct InstallPhysHandlerFunctor
    {
        BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

        NiPointer<NiRefObject> spWorld;
        uint32_t uiLayer;
    };
}

// src: PC_PDB_2019 0x14073ce50
BSVisit::BSVisitControl InstallPhysHandlerFunctor::operator()(BSGeometry* apGeometry)
{
    NiParticleSystem* particles = apGeometry->IsParticleSystem();
    if (particles && particles->GetRTTI() == &NiMeshParticleSystem_ms_RTTI)
    {
        NiPSysModifier* modifier = particles->GetModifierByName(BSPSysHavokUpdateModifier_HavokUpdateModTagS);
        if (modifier && modifier->GetRTTI() == &BSPSysHavokUpdateModifier_ms_RTTI)
        {
            BSPSysHavokUpdateModifier* havokModifier = static_cast<BSPSysHavokUpdateModifier*>(modifier);
            void* memory = AllocateDefaultAlignedBytes(sizeof(PhysicsWorldHandler));
            havokModifier->SetCollisionObjectHandler(
                memory ? new (memory) PhysicsWorldHandler(spWorld, uiLayer) : 0);
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace ns_InstallPhysHandlerFunctor_operator_call

// @f4 0x14073cf50
namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTerrainEffect_0_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_BSTerrainEffect_0_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTerrainEffect_0_vftable;
    ITempEffectFactory_UnregisterFactory(0, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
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
}   // namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_scalar_deleting_dtor

// @f4 0x14073cfc0
namespace ns_BSTerrainEffect_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTerrainEffect_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTerrainEffect_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTerrainEffect_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTerrainEffect_scalar_deleting_dtor

// @f4 0x14073d020
namespace ns_BSPSysHavokUpdateModifier_ICollisionObjectHandler_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPSysHavokUpdateModifier_ICollisionObjectHandler_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSPSysHavokUpdateModifier_ICollisionObjectHandler_scalar_deleting_dtor

// @f4 0x14073d070
namespace ns_PhysicsWorldHandler_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct PhysicsWorldHandler
{
	void** pVtable;
	NiRefObject* spWorld;
};
extern void* BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable[];

PhysicsWorldHandler* PhysicsWorldHandler_scalar_deleting_dtor(PhysicsWorldHandler* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->spWorld)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_PhysicsWorldHandler_scalar_deleting_dtor

// @f4 0x14073d0e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Add

// @f4 0x14073d2c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PositionPlayerEvent {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPositionPlayerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PositionPlayerEvent

// @f4 0x14073d300  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTerrainEffect {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTerrainEffect_BoneAdjustmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTerrainEffect::BoneAdjustment) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTerrainEffect

// @f4 0x14073d370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Clear {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTerrainEffect_BoneAdjustmentArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Clear

// @f4 0x14073d3a0  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_Create {
class MemoryManager;
class BSTerrainEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTerrainEffect* BSTerrainEffect_ctor(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTerrainEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTerrainEffect* ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xb8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSTerrainEffect_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_Create

// @f4 0x14073d450  shared/tempeffects/BSTerrainEffect.h:60
namespace ns_BSTerrainEffect_GetType {
class BSTerrainEffect;

int BSTerrainEffect_GetType(const BSTerrainEffect*)
{
    return TEMP_EFFECT_TERRAIN;
}
}   // namespace ns_BSTerrainEffect_GetType

// @f4 0x14073d460  gamebryo/corelibs/nimain/NiMatrix3.inl:137
struct Point{float x,y,z;};struct Matrix{void NiMatrix3_MakeRotation_utility(float,float,float,float);void NiMatrix3_MakeRotation_NiPoint3(float,const Point&);};void Matrix::NiMatrix3_MakeRotation_NiPoint3(float angle,const Point& axis){NiMatrix3_MakeRotation_utility(angle,axis.x,axis.y,axis.z);}

// @f4 0x14073d490  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PositionPlayerEvent {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPositionPlayerEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PositionPlayerEvent

// @f4 0x14073d4e0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PositionPlayerEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PositionPlayerEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_RegisterSink

// @f4 0x14073d690  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PositionPlayerEvent {
void BSTArray_RemoveFast_PositionPlayerEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PositionPlayerEvent

// @f4 0x14073d6f0  shared/tempeffects/BSTerrainEffect.cpp:83
void bhkWorld_RemoveObjects(void* target, bool flag, void* extra);

// Reasoned: when the object at 0x08 is set, runs bhkWorld_RemoveObjects on the target (flag set).
struct PhysicsWorldHandler_RemoveFromWorld_Owner
{
    void PhysicsWorldHandler_RemoveFromWorld(void* target);

    uint64_t unk00;
    void*    object; // 0x08
};

void PhysicsWorldHandler_RemoveFromWorld_Owner::PhysicsWorldHandler_RemoveFromWorld(void* target)
{
    if (object)
        bhkWorld_RemoveObjects(target, true, NULL);
}

// @f4 0x14073d710  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTerrainEffect {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSTerrainEffect(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSTerrainEffect(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 64);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTerrainEffect

// @f4 0x14073d750  bscore/bstevent.h:166
namespace ns_BSTEventSource_PositionPlayerEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PositionPlayerEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_PositionPlayerEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PositionPlayerEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_UnregisterSink

// @f4 0x142a64520  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSTerrainEffect {
extern float DEG_1_BSTerrainEffect;
extern float DEG_15_BSTerrainEffect;

// Derives one global setting from another at startup.
void init_DEG_15_BSTerrainEffect()
{
    DEG_15_BSTerrainEffect = DEG_1_BSTerrainEffect * 15.0f;
}
}   // namespace ns_init_DEG_15_BSTerrainEffect

// @f4 0x142a64540  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSTerrainEffect;
extern float DEG_1_BSTerrainEffect;

void init_DEG_1_BSTerrainEffect()
{
    DEG_1_BSTerrainEffect = DEG_TO_RAD_BSTerrainEffect;
}

// @f4 0x142a64560  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSTerrainEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTerrainEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSTerrainEffect, 0);
}

// @f4 0x142a64570  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTerrainEffect {
extern float fHk2BSScaleSC_BSTerrainEffect;
extern float fBS2HkScaleSC_BSTerrainEffect;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSTerrainEffect()
{
    fBS2HkScaleSC_BSTerrainEffect = 1.0f / fHk2BSScaleSC_BSTerrainEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTerrainEffect

// @f4 0x142a64590  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTerrainEffect {
extern float DEG_15_BSTerrainEffect;
extern float fMaxAngleToConsiderForwardC_BSTerrainEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTerrainEffect()
{
    fMaxAngleToConsiderForwardC_BSTerrainEffect = DEG_15_BSTerrainEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTerrainEffect

// @f4 0x142a645b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSTerrainEffect {
extern float DEG_1_BSTerrainEffect;
extern float fSmallAngleS_BSTerrainEffect;

void init_Movement_Constants_fSmallAngleS_BSTerrainEffect()
{
    fSmallAngleS_BSTerrainEffect = DEG_1_BSTerrainEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSTerrainEffect

// @f4 0x142a645d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTerrainEffect {
extern float DEG_1_BSTerrainEffect;
extern float fSmallAngleSpeedS_BSTerrainEffect;

void init_Movement_Constants_fSmallAngleSpeedS_BSTerrainEffect()
{
    fSmallAngleSpeedS_BSTerrainEffect = DEG_1_BSTerrainEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTerrainEffect

// @f4 0x142a645f0  shared/tempeffects/BSTerrainEffect.cpp:36
namespace ns_init_sBSTerrainEffectFactory {
extern unsigned char sBSTerrainEffectFactory[];
void ITempEffectFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_sBSTerrainEffectFactory();

void init_sBSTerrainEffectFactory()
{
    ITempEffectFactory_RegisterFactory(0, sBSTerrainEffectFactory);
    atexit_atonexit(atexit_sBSTerrainEffectFactory);
}
}   // namespace ns_init_sBSTerrainEffectFactory

// @f4 0x142a64620  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTerrainEffect {
extern float fBS2HkScaleSC_BSTerrainEffect;
extern float vBS2HkScaleSC_BSTerrainEffect;
extern float vBS2HkScaleSC_m128_f32_1_BSTerrainEffect;
extern float vBS2HkScaleSC_m128_f32_2_BSTerrainEffect;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSTerrainEffect()
{
    vBS2HkScaleSC_BSTerrainEffect = fBS2HkScaleSC_BSTerrainEffect;
    vBS2HkScaleSC_m128_f32_1_BSTerrainEffect = fBS2HkScaleSC_BSTerrainEffect;
    vBS2HkScaleSC_m128_f32_2_BSTerrainEffect = fBS2HkScaleSC_BSTerrainEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTerrainEffect

// @f4 0x142a64650  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BSTerrainEffect;
extern float vHk2BSScaleSC_BSTerrainEffect;
extern float vHk2BSScaleSC_m128_f32_1_BSTerrainEffect;
extern float vHk2BSScaleSC_m128_f32_2_BSTerrainEffect;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSTerrainEffect()
{
    vHk2BSScaleSC_BSTerrainEffect = fHk2BSScaleSC_BSTerrainEffect;
    vHk2BSScaleSC_m128_f32_1_BSTerrainEffect = fHk2BSScaleSC_BSTerrainEffect;
    vHk2BSScaleSC_m128_f32_2_BSTerrainEffect = fHk2BSScaleSC_BSTerrainEffect;
}

// @f4 0x142bbd6f0
struct ReferenceObject {
    virtual ~ReferenceObject();
    virtual void DeleteThis();

    volatile long referenceBits;
};

struct HandleEntry {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;

    ~HandleEntry() {
        ReferenceObject* held = object;
        if (held) {
            const long remaining = _InterlockedExchangeAdd(&held->referenceBits, -1) - 1;
            if ((remaining & 0x3ff) == 0) {
                held->DeleteThis();
            }
        }
    }
};

const int32_t handleCount = 0x200000;
extern HandleEntry BSTSingletonSDMBase_pinstanceS_Pathing[];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTerrainEffect() {
    // The global end marker follows the last handle entry.
    int32_t index = handleCount - 1;
    HandleEntry* entry = BSTSingletonSDMBase_pinstanceS_Pathing;
    do {
        (--entry)->~HandleEntry();
    } while (--index >= 0);
}

// @f4 0x142bbd7a0
namespace ns_atexit_sBSTerrainEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTerrainEffect_0_vftable[];
extern void* sBSTerrainEffectFactory;
void ITempEffectFactory_UnregisterFactory(int);

void* atexit_sBSTerrainEffectFactory()
{
    sBSTerrainEffectFactory = ConcreteTempEffectFactory_BSTerrainEffect_0_vftable;
    ITempEffectFactory_UnregisterFactory(0);
    sBSTerrainEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sBSTerrainEffectFactory
