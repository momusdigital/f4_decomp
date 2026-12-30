// Functions of shared/tesforms/objects/BGSAddonNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include "TESForm.h"
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/SortList.h"
#include "shared/TableEntry.h"
#include "shared/HashEntry.h"
#include "NiPoint3.h"
#include "shared/ScatterTableEntry.h"
#include "BSTArray_inst.h"
#include "shared/Bucket.h"
#include "shared/IFormFactory.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ScrapHeap.h"
#include "types/BGSAddonNodeSoundHandleExtra.h"
#include "types/NiRTTI.h"
#include "types/BSAudioManager.h"
#include "BSSoundHandle.h"
#include "enums/BSContainer.h"

// @f4 0x1402e11d0  shared/tesforms/objects/BGSAddonNode.cpp:37
namespace ns_BGSAddonNode_ctor {
// addr: 0x1402e11d0
// src: RTTI (BGSAddonNode constructor)

extern void TESBoundObject_ctor(void* object);
extern void BGSModelMaterialSwap_ctor(void* swap);
extern void* BGSAddonNode_vftable_TESBoundObject[];
extern void* BGSAddonNode_vftable_BGSModelMaterialSwap[];

struct AddonNodeData
{
    uint16_t masterParticleSystemCap;
    uint8_t flags;
    uint32_t lock;
};

class BGSSoundDescriptorForm;
class TESObjectLIGH;
struct BGSAddonNode
{
    void* vtableTESBoundObject;         // 00
    uint8_t unk08[0x1a - 0x08];         // 08
    uint8_t cFormType;                   // 1a
    uint8_t unk1b[0x68 - 0x1b];         // 1b
    void* vtableModelMaterialSwap;      // 68
    uint8_t unk70[0xa8 - 0x70];         // 70
    int32_t iIndex;                      // a8
    uint32_t padAC;                     // ac
    BGSSoundDescriptorForm* pSound;                        // b0
    TESObjectLIGH* pLight;                    // b8
    AddonNodeData Data;   // c0
};

BGSAddonNode* BGSAddonNode_ctor(BGSAddonNode* self)
{
    TESBoundObject_ctor(self);
    BGSModelMaterialSwap_ctor(&self->vtableModelMaterialSwap);
    self->vtableTESBoundObject = BGSAddonNode_vftable_TESBoundObject;
    self->iIndex = -1;
    self->vtableModelMaterialSwap = BGSAddonNode_vftable_BGSModelMaterialSwap;
    memset(&self->Data, 0, sizeof(self->Data));
    self->pSound = 0;
    self->pLight = 0;
    self->cFormType = 0x61;
    return self;
}
}   // namespace ns_BGSAddonNode_ctor

// @f4 0x1402e1240  shared/tesforms/objects/BGSAddonNode.cpp:46
namespace ns_BGSAddonNode_dtor {
extern "C" void* BGSAddonNode_vftable_TESBoundObject;
extern "C" void* BGSAddonNode_vftable_BGSModelMaterialSwap;
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void TESDataHandler_RemoveAddonNode(void* a, void* b);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

struct BGSAddonNode {
    void* vtable;
    uint64_t unk08[12];
    void* vtable68;
};

extern "C" void BGSAddonNode_dtor(BGSAddonNode* self)
{
    self->vtable = &BGSAddonNode_vftable_TESBoundObject;
    self->vtable68 = &BGSAddonNode_vftable_BGSModelMaterialSwap;
    void* p = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    if (p != nullptr) {
        TESDataHandler_RemoveAddonNode(p, self);
    }
    BGSModelMaterialSwap_dtor(&self->vtable68);
    TESBoundObject_dtor(self);
}
}   // namespace ns_BGSAddonNode_dtor

// @f4 0x1402e12a0  shared/tesforms/objects/BGSAddonNode.cpp:53
namespace ns_BGSAddonNode_InitializeData {
// Sets an addon node form's data to its defaults: no sound or light, no particle cap and no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESObjectLIGH;

struct ADDON_DATA
{
    uint16_t masterParticleCap;
    int8_t flags;
};

// src: RTTI (BGSAddonNode)
class BGSAddonNode
{
public:
    void InitializeData();

    unsigned char unknown000[0xB0];
    BGSSoundDescriptorForm* sound;
    TESObjectLIGH* light;
    ADDON_DATA data;
};

void BGSAddonNode::InitializeData()
{
    sound = 0;
    light = 0;
    data = ADDON_DATA();
}
}   // namespace ns_BGSAddonNode_InitializeData

// @f4 0x1402e1640  shared/tesforms/objects/BGSAddonNode.cpp:62
namespace ns_BGSAddonNode_InitItemImpl {
class TESFile;
class TESObjectLIGH;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formId);

    virtual ~TESForm();

    char pad08[0x10 - 0x08];
    uint32_t flags;                 // 0x10
    char pad14[0xb0 - 0x14];
};


class TESObjectLIGH : public TESForm
{
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t formId);
}

void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

// src: RTTI (class name), virtual function slot 22
class BGSAddonNode : public TESForm
{
public:
    virtual void InitItemImpl();

    bool IsInitialized() const { return (flags >> 3) & 1; }

    union
    {
        uint32_t soundId;                   // 0xb0
        BGSSoundDescriptorForm* pSound;
    };
    union
    {
        uint32_t lightId;                   // 0xb8
        TESObjectLIGH* pLight;
    };
};

// src: PC_PDB_2019 0x1402e1640
void BGSAddonNode::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitemp = soundId;
    if (uitemp)
    {
        AddCompileIndex(uitemp, GetFile(-1));
        pSound = BGSAudio::GetSoundDescriptor(uitemp);
    }
    uitemp = lightId;
    if (uitemp)
    {
        AddCompileIndex(uitemp, GetFile(-1));
        pLight = dynamic_cast<TESObjectLIGH*>(GetFormByNumericID(uitemp));
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace ns_BGSAddonNode_InitItemImpl

// @f4 0x1402e1760  shared/tesforms/objects/BGSAddonNode.cpp:185
namespace ns_BGSAddonNode_AddAttachedMasterParticleSystemsToManager {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSXFlags_Find();
void AddOnNodeAddingVisitor();
void BSVisit_TraverseScenegraphNodes_BSVisit_BSVisitControl_cdecl_NiAVObject(unsigned __int64, void*);

void BGSAddonNode_AddAttachedMasterParticleSystemsToManager(unsigned __int64 arRootNode)
{
	Result0* find = BSXFlags_Find();
	Result0* v0 = find;
	if (v0)
	{
	if (((unsigned char)(v0->u18 >> 4) & 1))
	{
	unsigned int v1 = v0->u18 >> 4;
	BSVisit_TraverseScenegraphNodes_BSVisit_BSVisitControl_cdecl_NiAVObject(arRootNode, AddOnNodeAddingVisitor);
	return;
	}
	}
}
}   // namespace ns_BGSAddonNode_AddAttachedMasterParticleSystemsToManager

// @f4 0x1402e1990  shared/tesforms/objects/BGSAddonNode.cpp:442
namespace ns_BGSAddonNodeSoundHandleExtra_ctor {
// The object constructed here.  src: reasoned name
struct BGSAddonNodeSoundHandleExtra {
    void*    vtable;    // +0x00
    uint8_t  pad008[0x10];
    uint32_t SoundHandle_iSoundID;   // +0x18
    uint8_t  SoundHandle_bAssumeSuccess;   // +0x1c
    uint8_t  SoundHandle_eState;   // +0x1d
    uint16_t pad1e;
};

// The base-class constructor and the derived initialiser.  src: reasoned name
extern "C" void NiExtraData_ctor_BSFixedString(BGSAddonNodeSoundHandleExtra* self, void* arg);
extern "C" void InitAddonLoopingSound(BGSAddonNodeSoundHandleExtra* self, void* a2, void* a3);

// The derived vtable and the base-class argument.  src: reasoned name
extern "C" char BGSAddonNodeSoundHandleExtra_vftable[];
extern "C" void* BGSAddonNodeSoundHandleExtra_pTag;

// Constructs the object and initialises it from the two arguments.
// src: reasoned name
BGSAddonNodeSoundHandleExtra* BGSAddonNodeSoundHandleExtra_ctor(BGSAddonNodeSoundHandleExtra* self, void* arRoot, void* arSound)
{
    NiExtraData_ctor_BSFixedString(self, BGSAddonNodeSoundHandleExtra_pTag);

    void*& vt = self->vtable;
    vt = BGSAddonNodeSoundHandleExtra_vftable;
    self->SoundHandle_iSoundID = 0xffffffff;
    self->SoundHandle_bAssumeSuccess = 0;
    self->SoundHandle_eState = 0;

    InitAddonLoopingSound(self, arRoot, arSound);
    return self;
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_ctor

// @f4 0x1402e1a00  shared/tesforms/objects/BGSAddonNode.cpp:447
namespace ns_BGSAddonNodeSoundHandleExtra_dtor {
extern void* BGSAddonNodeSoundHandleExtra_vftable[];
void KillAddonLoopingSound(void* apThis);
void NiExtraData_dtor(void* apThis);

void BGSAddonNodeSoundHandleExtra_dtor(void** apThis)
{
	*apThis = BGSAddonNodeSoundHandleExtra_vftable;
	KillAddonLoopingSound(apThis);
	NiExtraData_dtor(apThis);
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_dtor

// @f4 0x1402e1a30  shared/tesforms/objects/BGSAddonNode.cpp:455
namespace ns_BGSAddonNodeSoundHandleExtra_InitSDM {
extern const char str_ASH[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BGSAddonNodeSoundHandleExtra_pTag;

void* MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor_char(void*, const char*);

void BGSAddonNodeSoundHandleExtra_InitSDM()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 8, 0, 0);
    if (result != 0) {
        BGSAddonNodeSoundHandleExtra_pTag = BSFixedString_ctor_char(result, str_ASH);
        return;
    }
    BGSAddonNodeSoundHandleExtra_pTag = 0;
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_InitSDM

// @f4 0x1402e1aa0  shared/tesforms/objects/BGSAddonNode.cpp:464
namespace ns_BGSAddonNodeSoundHandleExtra_KillSDM {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BGSAddonNodeSoundHandleExtra_pTag;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void BGSAddonNodeSoundHandleExtra_KillSDM()
{
    void* value = BGSAddonNodeSoundHandleExtra_pTag;
    if (value != 0) {
        BSFixedString_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    BGSAddonNodeSoundHandleExtra_pTag = 0;
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_KillSDM

// @f4 0x1402e1e70  shared/tesforms/objects/BGSAddonNode.cpp:427
namespace ns_BGSAddonNodeSoundHandleExtra_RevertLoopingSounds {
// addr: 0x1402e1e70
// src: reasoned from disassembly; PC_PDB_2019 0x1402e1e70

struct AddonLoopingSoundEntry
{
    int refCount;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
    bool playing;
};

struct AddonLoopEntry
{
    uint64_t key;
    AddonLoopingSoundEntry* value;
    AddonLoopEntry* next;
};

struct Iterator
{
    AddonLoopEntry* cur;
    AddonLoopEntry* end;

    Iterator(AddonLoopEntry* c, AddonLoopEntry* e) : cur(c), end(e) {}
    bool operator!=(const Iterator& rhs) const { return cur != rhs.cur; }
    Iterator& operator++()
    {
        do
        {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }
    AddonLoopEntry* operator->() const { return cur; }
};

struct AddonLoopTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    AddonLoopEntry* sentinel;
    uint32_t unk18;
    uint32_t unk1C;
    AddonLoopEntry* data;

    static bool IsSlotUnused(const AddonLoopEntry* cur, const AddonLoopEntry* end)
    {
        return cur < end && cur->next == 0;
    }

    Iterator Begin() const
    {
        AddonLoopEntry* c = 0;
        AddonLoopEntry* e = 0;
        if (data)
        {
            e = &data[capacity];
            c = data;
            while (IsSlotUnused(c, e))
                ++c;
        }
        return Iterator(c, e);
    }

    Iterator End() const
    {
        return Iterator(data ? &data[capacity] : 0, 0);
    }
};

extern AddonLoopTable AddonLoopingSoundMap_at_8;
extern BSSpinLock AddonLoopLock;

struct BGSAddonNodeSoundHandleExtra
{
    static void BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
};

void BGSAddonNodeSoundHandleExtra::BGSAddonNodeSoundHandleExtra_RevertLoopingSounds()
{
    AddonLoopLock.Lock();
    Iterator it = AddonLoopingSoundMap_at_8.Begin();
    Iterator last = AddonLoopingSoundMap_at_8.End();
    for (; it != last; ++it)
    {
        it->value->playing = false;
    }
    AddonLoopLock.Unlock();
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_RevertLoopingSounds

// @f4 0x1402e1f30  shared/tesforms/objects/BGSAddonNode.cpp:163
namespace ns_AddOnNodeAddingVisitor {
struct RuntimeType
{
    const char* name;
    const RuntimeType* base;
};

struct BSValueNode
{
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    virtual const RuntimeType* GetRuntimeType() const = 0;

    uint8_t sceneState[0x13c];
    uint32_t iValue;
};

struct BGSAddonNode
{
    uint8_t groupState[0xc2];
    uint8_t Data_cFlags;
};

struct GroupRegistry;
extern const RuntimeType BSValueNode_ms_RTTI;
extern GroupRegistry* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
BGSAddonNode* TESDataHandler_GetAddonNode(GroupRegistry* registry, uint32_t index);
void BGSAddonNode_AddMasterParticleSystemToManager(BGSAddonNode* group, BSValueNode* object);

const RuntimeType* AddOnNodeAddingVisitor(BSValueNode* apObject)
{
    if (apObject)
    {
        const RuntimeType* type = apObject->GetRuntimeType();
        if (type)
        {
            do
            {
                if (type == &BSValueNode_ms_RTTI)
                {
                    BGSAddonNode* group = TESDataHandler_GetAddonNode(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apObject->iValue);
                    if (group && (group->Data_cFlags & 1))
                    {
                        BGSAddonNode_AddMasterParticleSystemToManager(group, apObject);
                    }
                    return 0;
                }
                type = type->base;
            } while (type);
            return type;
        }
    }
    return 0;
}
}   // namespace ns_AddOnNodeAddingVisitor

// @f4 0x1402e1fa0  shared/tesforms/objects/BGSAddonNode.cpp:298
namespace ns_PlayAddonLoopingSound {
struct Object
{
    char pad00[0x20];
    char member[1];             // 0x20
};



BSAudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(BSAudioManager* manager, BSSoundHandle* context, void* member, float value, int flags, void* extra);
void BSSoundHandle_SetObjectToFollow(BSSoundHandle* context, void* other);
bool BSSoundHandle_Play(BSSoundHandle* context);

bool PlayAddonLoopingSound(BSSoundHandle* arOutHandle, Object* arSound, float aCurrDist, void* arRoot)
{
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), arOutHandle, arSound ? arSound->member : 0, aCurrDist, 0x10, 0);
    BSSoundHandle_SetObjectToFollow(arOutHandle, arRoot);
    return BSSoundHandle_Play(arOutHandle);
}
}   // namespace ns_PlayAddonLoopingSound

// @f4 0x1402e2320  shared/tesforms/objects/BGSAddonNode.cpp:336
extern unsigned char AddonLoopingSoundMap_at_8[];
extern unsigned char AddonLoopingSoundMap_pTable[];
extern unsigned char AddonLoopLock[];
extern unsigned char AddonLoopLock_uiLockCount[];
void BSSpinLock_Lock(__int64, int);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra(__int64, __int64, int, __int64, __int64);
void BSSoundHandle_Stop(__int64);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);

void KillAddonLoopingSound(__int64 arNodeExtra)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1032;
    unsigned int v1033;
    __int64 v1034;
    unsigned int v1048;
    __declspec(align(16)) int v_lh2;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1066;
    unsigned int v1067;
    __int64 v_lh1;
    __int64 t13;
    int v_w_rax;
    __int64 t17;
    int t19;
    v1002 = (__int64)((__int64)(arNodeExtra));
    v1003 = (__int64)((__int64)(arNodeExtra) + (__int64)24);
    BSSoundHandle_Stop((__int64)(v1003));
    v1017 = (__int64)((__int64)AddonLoopLock);
    v1018 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1017), (int)((int)(v1018)));
    v1032 = (__int64)((__int64)&v_lh2);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (__int64)(v1002);
    BSCRC32_GenerateCRC_uint64((__int64)(v1032), (__int64)(v1034), (int)((int)(v1033)));
    v1048 = (unsigned int)(v_lh2);
    v1049 = (__int64)((__int64)(*(__int64*)AddonLoopingSoundMap_pTable));
    v1050 = (__int64)((__int64)&v_lh1);
    v1051 = (__int64)((__int64)&arNodeExtra);
    v1052 = (__int64)((__int64)AddonLoopingSoundMap_at_8);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra((__int64)(v1052), (__int64)(v1049), (int)((int)(v1048)), (__int64)(v1051), (__int64)(v1050));
    v1066 = (unsigned int)((int)(*(int*)AddonLoopLock_uiLockCount));
    v1067 = (unsigned int)(v1066 + (unsigned int)(-1));
    if (v1067 == (unsigned int)0) {
        *(int*)AddonLoopLock = (int)(v1067);
        _mm_mfence();
        t13 = (__int64)((__int64)AddonLoopLock_uiLockCount);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t13), (long)((int)(v1067)), (long)((int)(v1066)));
        (int)((int)(v1066)); return;
    }
    t17 = (__int64)((__int64)AddonLoopLock_uiLockCount);
    t19 = (int)_InterlockedDecrement((long*)(t17));
    (int)((int)(v1066));
}

// @f4 0x1402e23e0  shared/tesforms/objects/BGSAddonNode.cpp:360
namespace ns_BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds_ScoredEntry_SortFunctor {
struct ScoredEntry
{
    uint32_t unk00, unk04, unk08;
    float score;   // 0x0c
};

// src: reasoned name (sorts the array of ScoredEntry in BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds)
// Orders the entries by rising score.
int CompareScoredEntries(const ScoredEntry& arLeft, const ScoredEntry& arRight)
{
    int result = 0;
    if (arLeft.score > arRight.score)
        result = 1;
    else if (arLeft.score < arRight.score)
        result = -1;
    return result;
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds_ScoredEntry_SortFunctor

// @f4 0x1402e2430  shared/tesforms/objects/BGSAddonNode.cpp:378
namespace ns_BGSAddonNode_lambda_a2bb76b9_operator_call {
// addr: 0x1402e2430
// src: reasoned from disassembly; PC_PDB_2019 0x1402e2430
// BGSAddonNode lambda call operator



struct LocalBSAudioManager;

// BSAudioManager::GetSingleton
LocalBSAudioManager* BSAudioManager_QInstance();

// BSAudioManager::GetListenerDistanceSq
float BSAudioManager_GetListenerDistanceSq(const LocalBSAudioManager* self, const NiPoint3& point);

extern float real_3f800000;

struct AddonRef;

struct AddonNode {
    char pad00[0x08];
    AddonRef* pRef;
    char pad10[0x10];
    float fRadius;
};

struct AddonRef {
    char pad00[0xa0];
    NiPoint3 position;
};

struct NearItem {
    AddonNode* pNode;
    float fDistanceSq;
    float fRatio;
};

struct NearArray {
    void* allocator;
    NearItem* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct FarArray {
    void* allocator;
    AddonNode** data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct Lambda {
    NearArray* pNear;
    FarArray* pFar;
};

int BGSAddonNode_lambda_a2bb76b9_operator_call(Lambda* self, void* __formal, AddonNode* const& arEntry)
{
    AddonRef* ref = arEntry->pRef;
    float distSq = BSAudioManager_GetListenerDistanceSq(BSAudioManager_QInstance(), ref->position);
    AddonNode* node = arEntry;
    float ratio = distSq / node->fRadius;
    if (!(ratio > real_3f800000)) {
        NearArray* arr = self->pNear;
        NearItem sentry;
        sentry.pNode = node;
        sentry.fDistanceSq = distSq;
        sentry.fRatio = ratio;
        uint32_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(arr)), arr->capacity, 0x10);
        if (index != 0xffffffff) {
            NearItem* slot = &arr->data[index];
            if (slot != NULL) {
                *slot = sentry;
            }
        }
    } else {
        FarArray* arr = self->pFar;
        uint32_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(arr)), arr->capacity, 8);
        AddonNode** slot = &arr->data[index];
        if (slot != NULL) {
            *slot = node;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSAddonNode_lambda_a2bb76b9_operator_call

// @f4 0x1402e2520  shared/tesforms/objects/BGSAddonNode.cpp:412
namespace ns_BGSAddonNode_lambda_d0d89476_operator_call {
uint64_t BSSoundHandle_Stop(uint64_t);

uint32_t BGSAddonNode_lambda_d0d89476_operator_call(uint64_t self, uint64_t apEntry)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apEntry + 0x24);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apEntry + 0x10);
    BSSoundHandle_Stop((value2 + 0x18));
    *reinterpret_cast<uint8_t*>(apEntry + 0x24) = 0;
    return BSContainer::Continue;
}
}   // namespace ns_BGSAddonNode_lambda_d0d89476_operator_call

// @f4 0x1402e2560  shared/tesforms/objects/BGSAddonNode.cpp:419
namespace ns_BGSAddonNode_lambda_d0d89476_helper_func_cdecl {
uint64_t BSSoundHandle_Stop(uint64_t);

uint32_t BGSAddonNode_lambda_d0d89476_helper_func_cdecl(uint64_t apEntry)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apEntry + 0x24);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apEntry + 0x10);
    BSSoundHandle_Stop((value2 + 0x18));
    *reinterpret_cast<uint8_t*>(apEntry + 0x24) = 0;
    return BSContainer::Continue;
}
}   // namespace ns_BGSAddonNode_lambda_d0d89476_helper_func_cdecl

// @f4 0x1402e2610  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAddonNode_lambda_ce3402fa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAddonNode_lambda_ce3402fa_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAddonNode_lambda_ce3402fa_operator_call

// @f4 0x1402e26a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAddonNode_lambda_21809acd_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1402e26c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAddonNode_lambda_21809acd_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAddonNode_lambda_21809acd_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAddonNode_lambda_21809acd_helper_func_cdecl

// @f4 0x1402e26f0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra {

struct ScoredEntry {
    unsigned char storage[16];
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, F&, unsigned, unsigned);

typedef int ScoredOrder(const ScoredEntry&, const ScoredEntry&);

template <>
// src: PC_PDB_2019 0x1402e26f0
unsigned ArrayPartitionRecursive(BSTArray<ScoredEntry, BSScrapArrayAllocator>& arArray,
                                 ScoredOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ScoredEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ScoredEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e27e0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra {
struct SortEntry
{
    const void* key;
    void* value;
};

struct ArrayStorage
{
    void* allocator;
    SortEntry* entries;
    uint32_t capacity;
};

struct SortableArray
{
    ArrayStorage storage;
    uint32_t size;
};

typedef int32_t (*EntryComparison)(const SortEntry* left, const SortEntry* right);

uint32_t ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra(SortableArray* array, EntryComparison compare, uint32_t first, uint32_t last);

void ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(SortableArray* arArray, EntryComparison arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex)
    {
        const uint32_t pivot = ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot > 0)
        {
            ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(arArray, arFunctor, aiLowIndex, pivot - 1);
        }

        if (pivot >= arArray->size - 1)
        {
            break;
        }
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e2870  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSAddonNodeSoundHandleExtra: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSAddonNodeSoundHandleExtra(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1402e2890  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSAddonNodeSoundHandleExtra_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSAddonNodeSoundHandleExtra_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSAddonNodeSoundHandleExtra_BSIntToType

// @f4 0x1402e28b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra {

extern void BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra(ScatterTableEntry* entry);   // entry destructor

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra(entry);
                    } else {
                        BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra(entry);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e29f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_AddonLoopingSoundEntry {
// addr: 0x1402e29f0
// src: reasoned names from call pattern

extern "C" void BSSoundHandle_Stop(void* soundHandle);

struct SoundNode {
    unsigned char pad00[0x18];
    unsigned char soundHandle[0x10];
};

struct LoopingSoundEntry {
    unsigned char pad00[0x10];
    SoundNode* node;
    unsigned char pad18[0x0C];
    bool playing;
};

struct EntryArray {
    void* heap;
    LoopingSoundEntry** data;
    unsigned int capacity;
    unsigned int pad14;
    unsigned int size;
};

// Stops every looping sound that is still flagged as playing.
int BSTArray_ForEach_AddonLoopingSoundEntry(EntryArray* arr) {
    LoopingSoundEntry** it = arr->size == 0 ? 0 : arr->data;
    LoopingSoundEntry** last = arr->size == 0 ? 0 : arr->data + arr->size;
    for (; it != last; ++it) {
        LoopingSoundEntry* entry = *it;
        if (entry->playing) {
            BSSoundHandle_Stop(entry->node->soundHandle);
            entry->playing = false;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_AddonLoopingSoundEntry

// @f4 0x1402e2ab0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0abae05c {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

namespace
{
    // src: reasoned names (only the flag at +0x24 is used here)
    struct AddonLoopingSoundEntry
    {
        char cEntryData[0x24];
        bool bActive;
    };

    // The lambda passed to ForEach: clear every entry's flag.
    struct ClearActiveFunctor
    {
        BSContainer::ForEachResult operator()(BGSAddonNodeSoundHandleExtra* const&, const BSTSmartPointer<AddonLoopingSoundEntry>& arspEntry) const
        {
            arspEntry->bActive = false;
            return BSContainer::kContinue;
        }
    };
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<AddonLoopingSoundEntry>, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<BGSAddonNodeSoundHandleExtra*>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<AddonLoopingSoundEntry>, BSTScatterTableDefaultKVStorage> >,
                                                  8> >
    LoopingSoundTable;

// BSTScatterTableBase<...>::ForEachImpl<lambda>; a lambda type cannot be named in a matching symbol,
// so the instantiation is written out here.
// src: PC_PDB_2019 0x1402e2ab0
void BSTScatterTableBase_ForEachImpl_lambda_0abae05c(const LoopingSoundTable* apTable, const ClearActiveFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0abae05c

// @f4 0x1402e2b30  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a2bb76b9 {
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


// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// The extra data that holds an addon node's sound.  src: RTTI
class BGSAddonNodeSoundHandleExtra;

namespace {
// A looping addon node sound.  src: modding community (Buffout 4 PDB, name)
struct AddonLoopingSoundEntry;
}

// A hash table: addon node sounds to looping sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AddonSoundTable {
public:
    struct Entry {
        BGSAddonNodeSoundHandleExtra* key;
        BSTSmartPointer<AddonLoopingSoundEntry> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a2bb76b9116bcde59ee56021df29dd47_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_a2bb76b9(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a2bb76b9116bcde59ee56021df29dd47_: the work done on each entry (its type has no name in C++).
struct Worka2bb76b9 {
    // _lambda_a2bb76b9116bcde59ee56021df29dd47_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSAddonNode_lambda_a2bb76b9_operator_call(BGSAddonNodeSoundHandleExtra* key, BSTSmartPointer<AddonLoopingSoundEntry>& value);

    BSContainer::ForEachResult operator()(BGSAddonNodeSoundHandleExtra*& key, BSTSmartPointer<AddonLoopingSoundEntry>& value) { return BGSAddonNode_lambda_a2bb76b9_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void AddonSoundTable::BSTScatterTableBase_ForEachImpl_lambda_a2bb76b9<Worka2bb76b9>(Worka2bb76b9& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a2bb76b9

// @f4 0x1402e2bd0  bscore/BSTScatterTable.h:342

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BGSAddonNode(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}

// @f4 0x1402e2c40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSAddonNodeSoundHandleExtra {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void BSTScatterTableBase_KillTable_BGSAddonNodeSoundHandleExtra(int64_t a1,vfunc_t *a2,char a3);
class MemoryManager {
    friend void BSTScatterTableBase_KillTable_BGSAddonNodeSoundHandleExtra(int64_t a1,vfunc_t *a2,char a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline uint32_t decref_21(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BSTScatterTableBase_KillTable_BGSAddonNodeSoundHandleExtra(int64_t self,vfunc_t *aFunctor,char abFreeMemory)
{
    int64_t *v1;
    int *v2;
    int64_t *v3;
    uint8_t *v4;
    int v5;
    int64_t v6;

    v6 = *(int64_t *)(self + 0x20);
    if (v6 != 0) {
        v5 = *(int *)(self + 4);
        while (v5 != 0) {
            v5 = v5 + -1;
            if (*(int64_t *)(v6 + 0x10) != 0) {
                ((void (*)(int64_t, int64_t))(aFunctor))(v6,v6 + 8);
                v2 = *(int **)(v6 + 8);
                *(uint64_t *)(v6 + 0x10) = 0;
                if (v2 != (int *)0x0) {
                    if (_InterlockedDecrement((long *)&*v2) == 0) {
                        v3 = *(int64_t **)(v2 + 2);
                        if (v3 != (int64_t *)0x0) {
                            v1 = v3 + 1;
                            decref_21(v1, v3);
                        }
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                        }
                        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)((uint8_t *)(v2)), false);
                    }
                }
            }
            v6 = v6 + 0x18;
        }
        if (abFreeMemory != '\0') {
            v4 = *(uint8_t **)(self + 0x20);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v4), false);
            *(uint32_t *)(self + 4) = 0;
            *(uint64_t *)(self + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(self + 4) = 0;
    }
    *(uint32_t *)(self + 8) = *(uint32_t *)(self + 4);
    *(uint32_t *)(self + 0xc) = *(uint32_t *)(self + 4);
    return;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e2d50  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSAddonNodeSoundHandleExtra {
uint32_t ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BGSAddonNodeSoundHandleExtra(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e2dd0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSAddonNode {
struct NiAVObject {
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct AddonLoopingSoundEntry {
    volatile long refCount;
    uint32_t unk04;
    NiAVObject* spRoot;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
}

struct SmartPtr {
    AddonLoopingSoundEntry* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        AddonLoopingSoundEntry* old = ptr;
        AddonLoopingSoundEntry* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                NiAVObject* in = old->spRoot;
                if (in && _InterlockedDecrement(&in->refCount) == 0) {
                    in->DeleteThis();
                }
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1402e2dd0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAddonNode

// @f4 0x1402e2fd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAddonNode {
struct SharedValue;

struct ValuePointer
{
    SharedValue* value;
};


struct ValueMap
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    Bucket* chainEnd;
    void* allocator;
    Bucket* buckets;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAddonNode(ValueMap* map, Bucket* buckets, uint32_t hash, const uint64_t& key,
                   const ValuePointer& value, bool* inserted);
void BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra(ValueMap* map);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSAddonNode(ValueMap* map, const uint64_t& aKey, const ValuePointer& aValue, bool* arPreviousValue)
{
    const uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_BGSAddonNode(map, map->buckets, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAddonNode

// @f4 0x1402e3060  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_BSVisit_BSVisitControl_cdecl_NiAVObject {
namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

typedef BSVisit::BSVisitControl (__cdecl *ScenegraphVisitor)(NiAVObject*);

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNodes_BSVisit_BSVisitControl_cdecl_NiAVObject(NiAVObject* ap3D, ScenegraphVisitor visitor);

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNodes_BSVisit_BSVisitControl_cdecl_NiAVObject(NiAVObject* ap3D, ScenegraphVisitor visitor)
{
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = visitor(node);
            if (result == BSVisit::SkipChildren)
            {
                result = BSVisit::Continue;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != BSVisit::Stop; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_BSVisit_BSVisitControl_cdecl_NiAVObject(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_BSVisit_BSVisitControl_cdecl_NiAVObject

// @f4 0x1402e3130  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_AddonLoopingSoundEntry_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_AddonLoopingSoundEntry_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_AddonLoopingSoundEntry_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e31a0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ctor_BGSAddonNodeSoundHandleExtra {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_BGSAddonNodeSoundHandleExtra(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSScrapArray_ctor_BGSAddonNodeSoundHandleExtra
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e3210  bscore/BSTArray.inl:56
namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_ctor {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of pointers taken from a scrap heap.
class PointerScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
PointerScrapArray* BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_ctor(PointerScrapArray* array, uint32_t aiReserveSize)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, aiReserveSize, 0x8);
    return array;
}
}   // namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_ctor

// @f4 0x1402e3280  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_BGSAddonNodeSoundHandleExtra {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_BGSAddonNodeSoundHandleExtra(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_ctor_BGSAddonNodeSoundHandleExtra
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e3460  shared/formcomponents/TESForm.h:206
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_BGSAddonNode_97_vftable[];

uint64_t ConcreteFormFactory_BGSAddonNode_97_ctor(uint64_t self, uint64_t apName)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSAddonNode_97_vftable);
    IFormFactory_RegisterFormFactory(0x61, self);
    return self;
}

// @f4 0x1402e3530
namespace ns_BSScrapArray_AddonLoopingSoundEntry_dtor {
struct Anonymous_namespace_AddonLoopingSoundEntry;  // `anonymous_namespace'::AddonLoopingSoundEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_AddonLoopingSoundEntry_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap::BSScrapArray_AddonLoopingSoundEntry_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_AddonLoopingSoundEntry_dtor

// @f4 0x1402e3560
namespace ns_BSScrapArray_dtor_BGSAddonNodeSoundHandleExtra {
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry;  // `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::BSScrapArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_dtor_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3590  bscore/BSTArray.inl:155
namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_dtor

// @f4 0x1402e35c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSAddonNodeSoundHandleExtra {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BGSAddonNodeSoundHandleExtra();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BGSAddonNodeSoundHandleExtra()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3690
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSAddonNodeSoundHandleExtra {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    void* unk08;
};

struct RefCounted2 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_BGSAddonNodeSoundHandleExtra(Cls* self)
{
    RefCounted* rbx = static_cast<RefCounted*>(self->unk08);
    if (rbx == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&rbx->refCount) != 0) {
        return;
    }
    RefCounted2* rcx = static_cast<RefCounted2*>(rbx->unk08);
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
        }
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3700  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    void* unk08;
};

struct RefCounted2 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra(Cls* self)
{
    RefCounted* rbx = static_cast<RefCounted*>(self->unk08);
    self->unk10 = nullptr;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            RefCounted2* inner = static_cast<RefCounted2*>(rbx->unk08);
            if (inner != nullptr) {
                if (_InterlockedDecrement(&inner->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(inner);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(inner);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3780  bscore/BSTScatterTable.h:753
namespace ns_BSTScatterTableKernel_dtor_BGSAddonNodeSoundHandleExtra {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BGSAddonNodeSoundHandleExtra()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3790  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_AddonLoopingSoundEntry {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint8_t unk04[4];
    void* unk08;
};

struct Inner {
    void** vtable;
    volatile long refCount;
};

extern "C" void BSTSmartPointer_dtor_AddonLoopingSoundEntry(RefCounted** self)
{
    RefCounted* ptr = *self;
    if (ptr != nullptr) {
        if (_InterlockedDecrement(&ptr->refCount) == 0) {
            Inner* inner = static_cast<Inner*>(ptr->unk08);
            if (inner != nullptr) {
                if (_InterlockedDecrement(&inner->refCount) == 0) {
                    reinterpret_cast<void(*)(Inner*)>(inner->vtable[1])(inner);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_AddonLoopingSoundEntry

// @f4 0x1402e3800  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSAddonNode_97_dtor {
class BGSAddonNode;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(97);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSAddonNode_97_dtor

// @f4 0x1402e3890  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_AddonLoopingSoundEntry {
struct AddonLoopingSoundEntry
{
    long uiRefCount;
};

struct RefPtr
{
    AddonLoopingSoundEntry* object;
};

void BSTSmartPointerIntrusiveRefCount_AddonLoopingSoundEntry_Release(AddonLoopingSoundEntry* object);

RefPtr* BSTSmartPointer_operator_assign_AddonLoopingSoundEntry(RefPtr* self, RefPtr* aRhs)
{
    AddonLoopingSoundEntry* newObject = aRhs->object;
    AddonLoopingSoundEntry* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->uiRefCount);
        self->object = newObject;
        BSTSmartPointerIntrusiveRefCount_AddonLoopingSoundEntry_Release(oldObject);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AddonLoopingSoundEntry

// @f4 0x1402e39a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAddonNodeSoundHandleExtra {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSTScatterTableEntry_scalar_deleting_dtor_BGSAddonNodeSoundHandleExtra(Obj* self, int flag)
{
    BSTScatterTableEntry_dtor_BGSAddonNodeSoundHandleExtra(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3a00
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSAddonNode_97_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAddonNode;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSAddonNode, 97>* ConcreteFormFactory_BGSAddonNode_97_scalar_deleting_dtor(ConcreteFormFactory<BGSAddonNode, 97>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSAddonNode_97_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e3a70
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAddonNode;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSAddonNode, 97>* ConcreteObjectFormFactory_BGSAddonNode_97_41_6_scalar_deleting_dtor(ConcreteFormFactory<BGSAddonNode, 97>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e3ae0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_AddonLoopingSoundEntry_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

uint8_t* AddonLoopingSoundEntry_scalar_deleting_dtor(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x8);
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AddonLoopingSoundEntry_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402e3b50
namespace ns_BGSAddonNode_scalar_deleting_dtor {
struct BGSAddonNode;

struct BGSAddonNode
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSAddonNode_vftable_TESBoundObject[];
extern unsigned char BGSAddonNode_vftable_BGSModelMaterialSwap[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void* BGSModelMaterialSwap_dtor(void*);
void* TESDataHandler_RemoveAddonNode(void*, void*);
void* TESBoundObject_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSAddonNode_scalar_deleting_dtor(BGSAddonNode* apArg1, int apArg2)
{
    apArg1->m0 = BGSAddonNode_vftable_TESBoundObject;
    apArg1->m68 = BGSAddonNode_vftable_BGSModelMaterialSwap;
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler != 0)
    {
        TESDataHandler_RemoveAddonNode(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apArg1);
    }
    BGSModelMaterialSwap_dtor(&apArg1->m68);
    TESBoundObject_dtor(apArg1);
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
}   // namespace ns_BGSAddonNode_scalar_deleting_dtor

// @f4 0x1402e3bf0
namespace ns_BGSAddonNodeSoundHandleExtra_scalar_deleting_dtor {
void KillAddonLoopingSound(void* object);
extern const void* const BGSAddonNodeSoundHandleExtra_vftable[];
void NiExtraData_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSAddonNodeSoundHandleExtra; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSAddonNodeSoundHandleExtra(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSAddonNodeSoundHandleExtra_vftable;
    KillAddonLoopingSound(object);
    NiExtraData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_scalar_deleting_dtor

// @f4 0x1402e3c70  bscore/BSTArray.inl:602
namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_Add {
// src: modding community (Buffout 4 PDB; in an unnamed namespace)
namespace {
class AddonLoopingSoundEntry;
}

class ScrapHeap;

// BSTArray<AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(AddonLoopingSoundEntry*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t AddonLoopingSoundEntryPtrArrayScrap::Add(AddonLoopingSoundEntry*&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AddonLoopingSoundEntry*));
    new (&static_cast<AddonLoopingSoundEntry**>(data)[index]) AddonLoopingSoundEntry*(amValue);
    return index;
}
}   // namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_Add

// @f4 0x1402e3cd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSAddonNodeSoundHandleExtra {
// `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
struct ScoredEntry {
    uint64_t pEntry;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const ScoredEntry& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::Add(const ScoredEntry& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ScoredEntry));
    if (index != (uint32_t)-1) {
        new (&static_cast<ScoredEntry*>(data)[index]) ScoredEntry(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3d40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_AddonLoopingSoundEntry;  // `anonymous_namespace'::AddonLoopingSoundEntry
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_AddonLoopingSoundEntry*));
}
}   // namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1402e3d80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSAddonNodeSoundHandleExtra {
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry;  // `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
class ScrapHeap;

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3dc0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAddonNodeSoundHandleExtra {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSAddonNodeSoundHandleExtra(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSAddonNodeSoundHandleExtra(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3e50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_Clear

// @f4 0x1402e3e80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSAddonNodeSoundHandleExtra {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BGSAddonNodeSoundHandleExtra(bool enable);
};

void NiCamera::BSTArray_Clear_BGSAddonNodeSoundHandleExtra(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e3ee0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSAddonNode_97_Create {
class MemoryManager;
class BGSAddonNode;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAddonNode* BGSAddonNode_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSAddonNode, static_cast<ENUM_FORM_ID>(97)> {
public:
    virtual BGSAddonNode* Create();
};

// src: RTTI identifies the form factory specialization.
BGSAddonNode* ConcreteFormFactory<BGSAddonNode, static_cast<ENUM_FORM_ID>(97)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xc8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSAddonNode_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSAddonNode_97_Create

// @f4 0x1402e3f30  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSAddonNodeSoundHandleExtra(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1402e3fd0  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSAddonNode_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSAddonNode_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}

// @f4 0x1402e4030  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSAddonNode_97_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAddonNodeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x61);
}
}   // namespace ns_ConcreteFormFactory_BGSAddonNode_97_GetFormID

// @f4 0x1402e4040  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSAddonNode_97_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSAddonNode_97_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSAddonNode_97_GetFormName

// @f4 0x1402e4050  shared/tesforms/objects/BGSAddonNode.h:77
// An object with a 16-bit field at offset 0xC0.
struct Object1402e4050 {
    uint8_t unk000[0xC0];
    uint16_t unkC0;

    uint16_t BGSAddonNode_GetMasterParticleCap();
};

// Returns the 16-bit field at 0xC0.
uint16_t Object1402e4050::BGSAddonNode_GetMasterParticleCap()
{
    return unkC0;
}

// @f4 0x1402e4060  bsmain/BSParticleSystemManager.h:90
// A global singleton pointer.
extern void* BSParticleSystemManager_spInstance;

// Returns the singleton stored at BSParticleSystemManager_spInstance.
void* BSParticleSystemManager_GetMasterParticleSystemManager()
{
    return BSParticleSystemManager_spInstance;
}

// @f4 0x1402e4070  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra {
// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BGSAddonNodeSoundHandleExtra* and values BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e40d0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAddonNodeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_GetObjectCategory

// @f4 0x1402e40e0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSAddonNode_97_41_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAddonNode_97_41_6_GetObjectName

// @f4 0x1402e40f0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAddonNodeFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x29);
}

// @f4 0x1402e4100  bscore/BSTScatterTable.h:171
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_BGSAddonNodeSoundHandleExtra(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}

// @f4 0x1402e4120  bssystem/BSTSmartPointer.h:76
// Returns the first field of the object it is given.
void* BSTSmartPointer_GetPtr_AddonLoopingSoundEntry(void* const* object)
{
    return *object;
}

// @f4 0x1402e4130  shared/tesforms/objects/BGSAddonNode.h:123
namespace ns_BGSAddonNodeSoundHandleExtra_GetRTTI {
extern const NiRTTI BGSAddonNodeSoundHandleExtra_ms_RTTI;

class BGSAddonNodeSoundHandleExtra {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BGSAddonNodeSoundHandleExtra::GetRTTI() const
{
    return &BGSAddonNodeSoundHandleExtra_ms_RTTI;
}
}   // namespace ns_BGSAddonNodeSoundHandleExtra_GetRTTI

// @f4 0x1402e4140  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSAddonNodeSoundHandleExtra_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSAddonNodeSoundHandleExtra_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSAddonNodeSoundHandleExtra_Hash

// @f4 0x1402e41b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1402e41b0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1402e41b0::BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_AddonLoopingSoundEntry_BSScrapArrayAllocator_InitialReserve

// @f4 0x1402e41f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSAddonNodeSoundHandleExtra {
struct DispatchView1402e41f0 { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1402e41f0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BGSAddonNodeSoundHandleExtra(void* self, uint32_t aiReserveSize)
{
    DispatchView1402e41f0 view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e4250  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAddonNodeSoundHandleExtra {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BGSAddonNodeSoundHandleExtra()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e4270  bscore/BSTScatterTable.h:360

struct HashTableHeader_1402e4270
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BGSAddonNodeSoundHandleExtra(HashTableHeader_1402e4270* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}

// @f4 0x1402e42e0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSAddonNodeSoundHandleExtra {
// src: PDB 1.10.155

// One bucket of the open-addressed scatter table; the chain link lives at 0x10.
struct ScatterTableEntry
{
    BGSAddonNodeSoundHandleExtra* Key;  // 0x00
    void* pValue;                       // 0x08
    ScatterTableEntry* pNext;           // 0x10
};

// src: PDB 1.10.155 (BSTScatterTableKernel layout)
struct ScatterTable
{
    unsigned int uiGap0;                // 0x00
    unsigned int uiSize;                // 0x04
    unsigned int uiFree;                // 0x08
    unsigned int uiLastFree;            // 0x0c
    ScatterTableEntry* pTerminator;     // 0x10
    unsigned __int64 uiGap18;           // 0x18
    ScatterTableEntry* pTable;          // 0x20
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int* aResult, unsigned __int64 aData, unsigned int aSeed);

// src: PDB 1.10.155
bool BSTScatterTableBase_QContainsKeyImpl_BGSAddonNodeSoundHandleExtra(ScatterTable* this_, BGSAddonNodeSoundHandleExtra* const& aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(&hash, (unsigned __int64)aKey, 0);

    ScatterTableEntry* found = nullptr;
    ScatterTableEntry* table = this_->pTable;
    if (table != nullptr)
    {
        ScatterTableEntry* entry = &table[hash & (this_->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (entry == nullptr)
                {
                    break;
                }
            } while (entry != this_->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e43f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct SecondaryFormPairMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag> SecondaryFormPairScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSAddonNode_2(
    SecondaryFormPairScatterTable* table,
    SecondaryFormPairScatterTable::Entry* entries,
    uint32_t hash,
    SecondaryFormPairScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSAddonNode_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e4500  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_AddonLoopingSoundEntry_Release {
struct AddonLoopingSoundEntry;
class NiAVObject;

struct AddonLoopingSoundEntry
{
	volatile long u0;
	char pad04[0x4];
	NiAVObject* spRoot;
};

class NiAVObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmartPointerIntrusiveRefCount_AddonLoopingSoundEntry_Release(AddonLoopingSoundEntry* apPtr)
{
	if (apPtr)
	{
	if (!_InterlockedDecrement(&apPtr->u0))
	{
	NiAVObject* v0 = apPtr->spRoot;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->DeleteThis();
	}
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
	}
	}
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_AddonLoopingSoundEntry_Release

// @f4 0x1402e4560  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSAddonNodeSoundHandleExtra {
// The header of a chained hash table: the bucket mask, the live entry count, the
// end-of-chain sentinel and the bucket array itself.  src: reasoned name (the
// neighbouring find, grow and remove routines use the same layout).
struct HashContainer {
    uint32_t unk00;
    uint32_t bucketMask;
    uint32_t count;
    uint32_t unk0C;
    void* chainEnd;
    uint64_t unk18;
    void* buckets;
};

// An object whose chained hash table begins eight bytes in.
struct HashContainerOwner {
    void* unk00;
    HashContainer table;
};

// A machine word of scratch whose low half receives the 32-bit bucket hash.
union HashWord {
    uint64_t word;
    uint32_t hash;
};

// Hashes a 64-bit key with the given seed into a 32-bit bucket hash.
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

// Finds the key in the given bucket array, or inserts it, and reports whether it
// was already present.  src: reasoned name (the same table layout as the find path).
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra(HashContainer* table, void* buckets, uint32_t hash, const uint64_t* key,
                   uint32_t* slot);

// Reports whether the key is already stored in the owner's hash table.
bool BSTHashMapBase_Remove_BGSAddonNodeSoundHandleExtra(HashContainerOwner* self, uint64_t* aKey)
{
    HashContainer* table = &self->table;
    HashWord hashWord;
    uint32_t slot;
    BSCRC32_GenerateCRC_uint64(&hashWord.hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra(table, table->buckets, hashWord.hash, aKey, &slot);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e45b0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSAddonNodeSoundHandleExtra {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSAddonNodeSoundHandleExtra(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e45d0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSAddonNodeSoundHandleExtra {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1402e45d0(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSAddonNodeSoundHandleExtra(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e4630  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSAddonNode_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSAddonNode_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSAddonNode_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSAddonNodeSoundHandleExtra(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSAddonNode_2

// @f4 0x1402e4780  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSAddonNode_2 {
struct HashMap_1402e4780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAddonNode(HashMap_1402e4780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra(HashMap_1402e4780* map);

void BSTScatterTableBase_SetAtImpl_BGSAddonNode_2(HashMap_1402e4780* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSAddonNode(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSAddonNode_2

// @f4 0x1402e4880  bscore/BSTArray.inl:1300
namespace ns_BSTArray_Swap_BGSAddonNodeSoundHandleExtra {
// A sixteen-byte element in the array.
struct Item16 {
    uint64_t v0;
    uint64_t v1;
};

// Container with a spin lock word ahead of the element storage.
struct Array16 {
    BSSpinLock lock;
    Item16* data;
};

// Exchanges two elements through a caller-supplied scratch buffer.
extern "C" void BSTArrayInternal_SwapElements(void* a, void* b, void* scratch, uint32_t itemSize);

// Swaps the two elements addressed by the given indices.  src: reasoned from
// the 16-byte stride, the spin-lock container layout and the swap helper call.
void SwapElements16(Array16* self, uint32_t aiIndex1, uint32_t aiIndex2) {
    Item16 scratch;
    BSTArrayInternal_SwapElements(&self->data[aiIndex1], &self->data[aiIndex2], &scratch, sizeof(Item16));
}
}   // namespace ns_BSTArray_Swap_BGSAddonNodeSoundHandleExtra

// @f4 0x1402e48c0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_Swap_BGSAddonNodeSoundHandleExtra {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap_BGSAddonNodeSoundHandleExtra(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_BGSAddonNodeSoundHandleExtra

// @f4 0x1429c0e80  shared/tesforms/objects/BGSAddonNode.cpp:436
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BGSAddonNodeSoundHandleExtra_ms_RTTI;
extern uint8_t NiExtraData_ms_RTTI;
}

// src: string BGSAddonNodeSoundHandleExtra; registers this Gamebryo type.
void RegisterType_BGSAddonNodeSoundHandleExtra()
{
    NiRTTI_ctor(&BGSAddonNodeSoundHandleExtra_ms_RTTI, "BGSAddonNodeSoundHandleExtra", &NiExtraData_ms_RTTI);
}

// @f4 0x1429c0ea0  shared/tesforms/objects/BGSAddonNode.cpp:289
namespace ns_init_AddonLoopLock {
extern int AddonLoopLock_uiLockCount;

void init_AddonLoopLock()
{
    AddonLoopLock_uiLockCount = 0;
}
}   // namespace ns_init_AddonLoopLock

// @f4 0x1429c0eb0  shared/tesforms/objects/BGSAddonNode.cpp:290
namespace ns_init_AddonLoopingSoundMap {
void atexit_AddonLoopingSoundMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AddonLoopingSoundMap()
{
    atexit_atonexit(atexit_AddonLoopingSoundMap);
}
}   // namespace ns_init_AddonLoopingSoundMap

// @f4 0x1429c0ec0  shared/tesforms/objects/BGSAddonNode.cpp:32
namespace ns_init_sAddOnFactory {
extern void* sAddOnFactory;
extern void* ConcreteObjectFormFactory_BGSAddonNode_97_41_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sAddOnFactory();
int atexit_atonexit(void (*apFunc)());

void init_sAddOnFactory()
{
	IFormFactory_RegisterFormFactory(0x61, &sAddOnFactory);
	sAddOnFactory = ConcreteObjectFormFactory_BGSAddonNode_97_41_6_vftable;
	atexit_atonexit(atexit_sAddOnFactory);
}
}   // namespace ns_init_sAddOnFactory

// @f4 0x142b62750
extern unsigned char AddonLoopingSoundMap_at_8[];
void BSTScatterTableBase_KillTable_BGSAddonNodeSoundHandleExtra(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BGSAddonNodeSoundHandleExtra(void*);
void BSTScatterTableKernel_NoOpFunctor_BGSAddonNodeSoundHandleExtra();

void atexit_AddonLoopingSoundMap()
{
    BSTScatterTableBase_KillTable_BGSAddonNodeSoundHandleExtra(AddonLoopingSoundMap_at_8, BSTScatterTableKernel_NoOpFunctor_BGSAddonNodeSoundHandleExtra, 1);
    BSTScatterTableKernel_dtor_BGSAddonNodeSoundHandleExtra(AddonLoopingSoundMap_at_8);
}
