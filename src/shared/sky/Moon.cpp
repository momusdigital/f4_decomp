// Functions of shared/sky/Moon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/FixedString.h"
#include "types/NiRTTI.h"

// @f4 0x140646eb0  shared/sky/Moon.cpp:453
extern "C" uint32_t Calendar_GetDaysPassed(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" uint32_t Moon_eCurrentPhase;

struct Cls {
    uint8_t unk00[0x40];
    uint8_t* ptr40;
};

extern "C" bool Moon_UpdatePhase(Cls* self)
{
    uint8_t* rax = self->ptr40;
    if (rax != nullptr) {
        uint8_t cl = rax[0x85];
        if ((cl & 0x3f) != 0) {
            uint32_t ebx = cl & 0x3f;
            uint32_t v = Calendar_GetDaysPassed(BSTSingletonSDMBase_pinstanceS_Calendar);
            uint32_t q = v / (ebx * 8);
            uint32_t r = v % (ebx * 8);
            uint32_t res = r / ebx;
            if (res != Moon_eCurrentPhase) {
                Moon_eCurrentPhase = res;
                return true;
            }
        }
    }
    return false;
}

// @f4 0x140646f20  shared/sky/Moon.cpp:59
namespace ns_Moon_ctor {
struct NiRefObject {
    virtual void destroy() = 0;
    virtual void deleteThis() throw() = 0;
    long m_uiRefCount;
};
struct MoonSurface {
    NiRefObject* ref;
    MoonSurface() : ref(0) {}
    void reset() {
        NiRefObject* previous = ref;
        if (previous) {
            ref = 0;
            if (_InterlockedDecrement(&previous->m_uiRefCount) == 0)
                previous->deleteThis();
        }
    }
};
enum MoonPhase { Full, ThreeWaning, HalfWaning, OneWaning, NewMoon, OneWaxing, HalfWaxing, ThreeWaxing };

struct PhasePath {
    void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(const char*, ...) throw();
    PhasePath() : text(0), length(0), capacity(0) {}
    char* text;
    unsigned short length, capacity;
};
extern const char Moon_vftable;
struct SkyObject;
extern void SkyObject_ctor(SkyObject*) throw();
class NiNode;
struct SkyObject {
    const void* dispatch;
    SkyObject(const void* derivedDispatch) {
        SkyObject_ctor(this);
        dispatch = derivedDispatch;
    }
    NiNode* skyNode;
};
// src: RTTI Moon
struct Moon : SkyObject {
    Moon(const char* name,
    float angleFadeStart, float angleFadeEnd, float shadowEarlyFade, float speed, float zOffset, unsigned size) throw();

    MoonSurface moonNode;
    MoonSurface surfaces[4];
    PhasePath phases[8];
    float angleFadeStart, angleFadeEnd, shadowEarlyFade, speed, zOffset;
    unsigned size, currentPhase;
};
extern __declspec(thread) unsigned etMemContextS;
struct MoonMemoryScope {
    unsigned previous;
    MoonMemoryScope() : previous(etMemContextS) { etMemContextS = 90; }
    ~MoonMemoryScope() { etMemContextS = previous; }
};

Moon::Moon(const char* apMoonName,
    float afAngleFadeStart, float afAngleFadeEnd, float afAngleShadowEarlyFade, float afSpeed, float afZOffset, unsigned aiSize) throw()
    : SkyObject(&Moon_vftable)
{
    MoonMemoryScope scope;
    phases[NewMoon].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "new");
    phases[OneWaning].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "one_wan");
    phases[OneWaxing].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "one_wax");
    phases[HalfWaning].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "half_wan");
    phases[HalfWaxing].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "half_wax");
    phases[ThreeWaning].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "three_wan");
    phases[ThreeWaxing].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "three_wax");
    phases[Full].BSStringT_char_1_DynamicMemoryManagementPol_SPrintF("Data/Textures/Sky/%s_%s.dds", apMoonName, "full");
    this->angleFadeStart = afAngleFadeStart;
    this->angleFadeEnd = afAngleFadeEnd;
    this->shadowEarlyFade = afAngleShadowEarlyFade;
    this->speed = afSpeed;
    this->zOffset = afZOffset;
    this->size = aiSize;
    surfaces[0].reset();
    surfaces[1].reset();
    surfaces[2].reset();
    surfaces[3].reset();
    currentPhase = 0;
}
}   // namespace ns_Moon_ctor

// @f4 0x140647230  shared/sky/Moon.cpp:103
namespace ns_Moon_dtor {
struct Moon;
struct BSTriShape;
struct NiRefObject;
struct NiNode;
struct Object5;
struct Object6;
struct Object7;
struct NiBillboardNode;

struct Moon
{
    void* m0;
    Object6* spRoot_m_pObject;
    NiBillboardNode* spMoonBaseNode_m_pObject;
    Object5* spMoonNode_m_pObject;
    NiNode* spShadowNode_m_pObject;
    NiRefObject* spMoonMesh_m_pObject;
    BSTriShape* spShadowMesh_m_pObject;
    uint8_t pad38[0x80];
    uint8_t* strTextures;
};

struct BSTriShape
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0x1c];
    Object7* m28;
};

struct Object7
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void vf60();
    virtual void* vf61(void*);
};

struct NiBillboardNode
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Moon_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void SkyObject_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void Moon_dtor(Moon* apThis)
{
    apThis->m0 = Moon_vftable;
    if (apThis->spShadowMesh_m_pObject != 0)
    {
        BSTriShape* value = apThis->spShadowMesh_m_pObject;
        apThis->spShadowMesh_m_pObject = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apThis->spMoonMesh_m_pObject != 0)
    {
        NiRefObject* value3 = apThis->spMoonMesh_m_pObject;
        apThis->spMoonMesh_m_pObject = 0;
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apThis->spShadowNode_m_pObject != 0)
    {
        NiNode* value5 = apThis->spShadowNode_m_pObject;
        apThis->spShadowNode_m_pObject = 0;
        if (_InterlockedDecrement((long*)&value5->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
    if (apThis->spMoonNode_m_pObject != 0)
    {
        Object5* value7 = apThis->spMoonNode_m_pObject;
        apThis->spMoonNode_m_pObject = 0;
        if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
        {
            value7->DeleteThis();
        }
    }
    if (apThis->spRoot_m_pObject->m28 != 0)
    {
        apThis->spRoot_m_pObject->m28->vf61(apThis->spRoot_m_pObject);
    }
    if (apThis->spRoot_m_pObject != 0)
    {
        Object6* value10 = apThis->spRoot_m_pObject;
        apThis->spRoot_m_pObject = 0;
        if (_InterlockedDecrement((long*)&value10->m_uiRefCount) == 0)
        {
            value10->DeleteThis();
        }
    }
    uint8_t* cur = (uint8_t*)&apThis->strTextures;
    int count = 7;
    do
    {
        uint8_t* entry = cur - 0x10;
        void* value = *(void**)entry;
        if (value != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
            *(void**)entry = 0;
        }
        count--;
        cur = entry;
    } while (count >= 0);
    if (apThis->spShadowMesh_m_pObject != 0)
    {
        BSTriShape* value21 = apThis->spShadowMesh_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spShadowMesh_m_pObject->m_uiRefCount) == 0)
        {
            value21->DeleteThis();
        }
    }
    if (apThis->spMoonMesh_m_pObject != 0)
    {
        NiRefObject* value23 = apThis->spMoonMesh_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spMoonMesh_m_pObject->m_uiRefCount) == 0)
        {
            value23->DeleteThis();
        }
    }
    if (apThis->spShadowNode_m_pObject != 0)
    {
        NiNode* value25 = apThis->spShadowNode_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spShadowNode_m_pObject->m_uiRefCount) == 0)
        {
            value25->DeleteThis();
        }
    }
    if (apThis->spMoonNode_m_pObject != 0)
    {
        Object5* value27 = apThis->spMoonNode_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spMoonNode_m_pObject->m_uiRefCount) == 0)
        {
            value27->DeleteThis();
        }
    }
    if (apThis->spMoonBaseNode_m_pObject != 0)
    {
        NiBillboardNode* value29 = apThis->spMoonBaseNode_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spMoonBaseNode_m_pObject->m8) == 0)
        {
            value29->vf1();
        }
    }
    SkyObject_dtor(apThis);
}
}   // namespace ns_Moon_dtor

// @f4 0x1406483a0  shared/sky/Moon.cpp:474
namespace ns_Moon_RemoveTextures {
struct TypeNode {
    uint64_t unk00;
    TypeNode* next;
};

extern TypeNode BSSkyShaderProperty_ms_RTTI;


extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern uint64_t atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_atonexit(void* target);
void BSFixedString_operator_assign(void* destination, const FixedString* string);

struct NiRefObject {
    virtual void LocalUnk00() = 0;
    virtual void release() = 0;
    long m_uiRefCount;

    __forceinline void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            release();
    }
};

struct Holder {
    virtual void LocalUnk00() = 0;
    virtual void DeleteThis() = 0;
    virtual TypeNode* GetRTTI() = 0;
    uint8_t unk08Data[0x78];
    NiRefObject* ref;
    uint8_t unk88[0x10];
    uint64_t unk98;
};

struct BSTriShape {
    uint8_t unk00[0x138];
    Holder* target;
};

struct Moon {
    uint8_t unk00[0x20];
    uint8_t pad20[0x8];
    BSTriShape* spMoonMesh;
    BSTriShape* spShadowMesh;
    void RemoveTextures();
};

static __forceinline bool IsMatchingType(Holder* holder)
{
    TypeNode* node = holder->GetRTTI();
    while (node != 0) {
        if (node == &BSSkyShaderProperty_ms_RTTI)
            return true;
        node = node->next;
    }
    return false;
}

static __forceinline void EnsureMarkerString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
}

static __forceinline void ProcessHolder(Holder* holder)
{
    if (holder != 0) {
        Holder* selected = IsMatchingType(holder) ? holder : 0;
        if (selected != 0) {
            NiRefObject* ref = selected->ref;
            if (ref != 0) {
                selected->ref = 0;
                ref->DecRef();
            }
            EnsureMarkerString();
            BSFixedString_operator_assign((FixedString*)&selected->unk98, &BSFixedString_QEmptyString_empty);
        }
    }
}

// src: PC_PDB_2019 0x1406483a0
void Moon::RemoveTextures()
{
    ProcessHolder(spMoonMesh->target);
    ProcessHolder(spShadowMesh->target);
}
}   // namespace ns_Moon_RemoveTextures

// @f4 0x140648550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Moon_lambda_d26ee4a9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Moon_lambda_d26ee4a9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Moon_lambda_d26ee4a9_operator_call

// @f4 0x1406485d0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Moon_lambda_a28fefef_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140648660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Moon_lambda_1e0d3821_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool Moon_lambda_1e0d3821_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Moon_lambda_1e0d3821_operator_call

// @f4 0x1406486b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Moon_lambda_1e0d3821_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Moon_lambda_1e0d3821_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Moon_lambda_1e0d3821_helper_func_cdecl

// @f4 0x140648730  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Moon_lambda_4dbb3a10_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140648750  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Moon_lambda_4dbb3a10_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Moon_lambda_4dbb3a10_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Moon_lambda_4dbb3a10_helper_func_cdecl

// @f4 0x1406487b0  gamebryo/corelibs/nimain/NiBillboardNode.inl:20
namespace ns_NiBillboardNode_ctor {
struct NiBillboardNode;

struct NiBillboardNode
{
	void** pVtable;
	char pad08[0x138];
	unsigned short u140;
};

extern void* NiBillboardNode_vftable[];
void NiNode_ctor(NiBillboardNode*, unsigned int);

NiBillboardNode* NiBillboardNode_ctor(NiBillboardNode* apThis)
{
	NiNode_ctor(apThis, 0);
	apThis->pVtable = NiBillboardNode_vftable;
	apThis->u140 = 1;
	return apThis;
}
}   // namespace ns_NiBillboardNode_ctor

// @f4 0x140648810  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiAlphaProperty_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiAlphaProperty_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiAlphaProperty_operator_assign

// @f4 0x140648850  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiBillboardNode_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiBillboardNode_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiBillboardNode_operator_assign

// @f4 0x140648920
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Moon_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Moon_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Moon_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140648980
namespace ns_NiBillboardNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiNode_dtor(void*, int);

void* NiBillboardNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiNode_dtor(apArg1, apArg2);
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
}   // namespace ns_NiBillboardNode_scalar_deleting_dtor

// @f4 0x140648a30  gamebryo/corelibs/nimain/NiBillboardNode.h:33
extern const NiRTTI NiBillboardNode_ms_RTTI;

class NiBillboardNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBillboardNode::GetRTTI() const
{
    return &NiBillboardNode_ms_RTTI;
}

// @f4 0x140648a40  shared/sky/Sky.h:449
struct UnkObject {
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
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* Sky_GetStars(UnkObject* self) {
    return self->unk78;
}

// @f4 0x140648a50  shared/sky/Sky.h:706
namespace ns_Sky_GetSunriseBegin {
extern "C" float Sky_GetSunriseBegin_fcache;
extern "C" const float real_3e2aaaab;

struct Sky {
    uint8_t unk00[0x40];
    uint8_t* pCurrentClimate;
    uint8_t unk48[0x394 - 0x48];
    uint32_t uiFlags;
};

extern "C" float Sky_GetSunriseBegin(Sky* self)
{
    if ((self->uiFlags & 0x200) != 0) {
        uint8_t* p = self->pCurrentClimate;
        if (p != nullptr) {
            int32_t v = p[0x80];
            Sky_GetSunriseBegin_fcache = static_cast<float>(v) * real_3e2aaaab;
            self->uiFlags &= 0xFFFFFDFF;
        }
    }
    return Sky_GetSunriseBegin_fcache;
}
}   // namespace ns_Sky_GetSunriseBegin

// @f4 0x140648aa0  shared/sky/Sky.h:720
// Settings block whose byte at 0x81 holds a level in sixths.
struct LevelSource
{
    uint8_t header[0x81];
    uint8_t level;  // 0x81
};

extern float Sky_GetSunriseEnd_fcache;  // cached level

// Owner of the level source; bit 10 of the flags marks the cached value stale.
struct LevelOwner
{
    uint8_t header[0x40];
    LevelSource* source;  // 0x40
    uint8_t pad48[0x34c];
    uint32_t flags;       // 0x394

    float Sky_GetSunriseEnd();
};

// Returns the cached level, refreshing it from the source when it is stale.
float LevelOwner::Sky_GetSunriseEnd()
{
    if ((flags & 0x400) && source)
    {
        Sky_GetSunriseEnd_fcache = source->level * 0.16666667f;
        flags &= ~0x400u;
    }
    return Sky_GetSunriseEnd_fcache;
}

// @f4 0x140648af0  shared/sky/Sky.h:734
// Settings record; the level byte sits at 0x82.
struct LevelSettings
{
    uint8_t headerData[0x82];
    uint8_t level;  // 0x82
};

// Owner of the settings with a dirty flag (bit 11) for the cached value.
struct SettingsOwner
{
    uint8_t headerData[0x40];
    LevelSettings* settings;  // 0x40
    uint8_t pad48[0x34c];
    uint32_t flags;           // 0x394
};

extern float Sky_GetSunsetBegin_fcache;

// Returns the cached level scale, recomputing it (level / 6) when marked dirty.
float Sky_GetSunsetBegin(SettingsOwner* owner)
{
    if ((owner->flags & 0x800) && owner->settings)
    {
        Sky_GetSunsetBegin_fcache = owner->settings->level * (1.0f / 6.0f);
        owner->flags &= ~0x800u;
    }
    return Sky_GetSunsetBegin_fcache;
}

// @f4 0x140648b40  shared/sky/Sky.h:748
namespace ns_Sky_GetSunsetEnd {
extern float real_3e2aaaab;
extern float Sky_GetSunsetEnd_fcache;

// src: RTTI
struct ActorState
{
    uint8_t unk00[0x40];
    uint8_t* unk40;
    uint8_t unk48[0x394 - 0x48];
    uint32_t flags;
};

float Sky_GetSunsetEnd(ActorState* state)
{
    if ((state->flags & 0x1000) != 0 && state->unk40 != 0)
    {
        uint8_t value = state->unk40[0x83];
        Sky_GetSunsetEnd_fcache = (float)(int)value * real_3e2aaaab;
        state->flags &= 0xffffefff;
    }
    return Sky_GetSunsetEnd_fcache;
}
}   // namespace ns_Sky_GetSunsetEnd

// @f4 0x140648b90  shared/tesforms/world/TESClimate.h:115
// Reasoned: byte i of the four at 0x80 (0 out of range).
struct TESClimate_GetTransTime_Object
{
    uint8_t TESClimate_GetTransTime(int32_t index) const;

    uint8_t unk00[0x80];
    uint8_t values[4]; // 0x80
};

uint8_t TESClimate_GetTransTime_Object::TESClimate_GetTransTime(int32_t index) const
{
    if ((uint32_t)index <= 3)
        return values[index];
    return 0;
}

// @f4 0x140648bb0  shared/sky/Stars.h:53
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    float unk18;       // 18
};

float Stars_GetVisibility(UnkFloatSource* self)
{
    return self->unk18;
}

// @f4 0x140648bc0  shared/sky/Sun.h:113
extern float Sun_fSunAlphaTransTime_uValue_str;

float Sun_QSunAlphaTransTime()
{
    return Sun_fSunAlphaTransTime_uValue_str;
}

// @f4 0x140648bd0  shared/sky/Sun.h:114
extern float Sun_fSunXExtreme_uValue_str;

float Sun_QSunXExtreme()
{
    return Sun_fSunXExtreme_uValue_str;
}

// @f4 0x140648be0  shared/sky/Sun.h:115
extern float Sun_fSunYExtreme_uValue_str;

float Sun_QSunYExtreme()
{
    return Sun_fSunYExtreme_uValue_str;
}

// @f4 0x140648bf0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiBillboardNode_Release {
// NiPointer_NiBillboardNode_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiBillboardNode {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiBillboardNode_Release(NiBillboardNode* a_object);
};

void Object::NiPointer_NiBillboardNode_Release(NiBillboardNode* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiBillboardNode_Release

// @f4 0x140648c10  gamebryo/corelibs/nimain/NiAVObject.inl:428
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt108Mask20(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[33] |= 0x20;
    } else {
        fields[33] &= ~0x20;
    }
}

// @f4 0x140648c30  gamebryo/corelibs/nimain/niflags.h:33
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge
{
public:
    BitFieldMerge* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge* BitFieldMerge::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}

// @f4 0x140648c50  gamebryo/corelibs/nimain/NiBillboardNode.h:37
uint64_t NiBillboardNode_SetField(uint64_t self, uint64_t uVal, uint64_t uMask, uint64_t uPos)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0x140);
    *reinterpret_cast<uint16_t*>(self + 0x140) = ((static_cast<uint16_t>(uVal) << static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(uPos)))) | ((~static_cast<uint16_t>(uMask)) & value1));
    return self;
}

// @f4 0x140648c80  gamebryo/corelibs/nimain/NiBillboardNode.inl:25
namespace ns_NiBillboardNode_SetMode {
struct NiBillboardNode;

struct NiBillboardNode
{
	char pad00[0x140];
	unsigned short m_uFlags;
    void SetMode(unsigned short auiArg1);
};

void NiBillboardNode::SetMode(unsigned short eMode)
{
	m_uFlags = m_uFlags & 0xfff8;
	m_uFlags = m_uFlags | (unsigned short)eMode;
}
}   // namespace ns_NiBillboardNode_SetMode

// @f4 0x140648ca0  gamebryo/corelibs/nimain/NiAlphaProperty.inl:103
// NiAlphaProperty_SetNoSorter: sets or clears flag 0x2000 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct NiAlphaProperty {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint16_t m_uFlags;  // 28

    void NiAlphaProperty_SetNoSorter(bool a_set);
};

void NiAlphaProperty::NiAlphaProperty_SetNoSorter(bool a_set)
{
    if (a_set) {
        m_uFlags |= 0x2000;
    } else {
        m_uFlags &= ~0x2000;
    }
}

// @f4 0x140648cc0  bsshader/shaders/BSSkyShaderProperty.h:79
struct Obj {
    char m_pad[0xa8];
    int m_value;
};

void BSSkyShaderProperty_SetSkyObjectType(Obj* self, int v) { self->m_value = v; }

// @f4 0x1429da370  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Moon[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Moon()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Moon, 0);
}

// @f4 0x142b70950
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
