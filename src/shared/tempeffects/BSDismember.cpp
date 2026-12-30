// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "NiExtraData.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <cstring>
#include <emmintrin.h>
#include <cstdint>
#include "shared/ArrayCount.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BlockTree.h"
#include "shared/Bucket.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NiTObjectArray.h"
#include "shared/OwnedRef.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefBase.h"
#include "shared/RefCounted.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/TreeBlock.h"
#include "shared/Vector3.h"
#include "shared/NiQuaternion.h"
#include "shared/Visitor.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/FixedString.h"
#include "shared/HandleManager.h"
#include "shared/NoOpFunctor.h"
#include "NiPoint4.h"
#include "shared/ScatterEntry.h"
#include "Setting.h"
#include "shared/BSTArrayIterator.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "NiObjectNET.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/HandleRefObject.h"
#include "BSTArray_inst.h"
#include "shared/OwnedObject.h"
#include "types/BSShaderMaterial.h"
#include "types/ScrapHeap.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/HavokBodySaveLoad.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/BSFadeNode.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BGSBodyPart.h"
#include "types/BGSBodyPartData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiNode.h"
#include "types/DISMEMBERMENT_CREATION_DATA.h"
#include "types/BSTriShape.h"
#include "types/NiAlphaProperty.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1402acc00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismember_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismember_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismember_lambda_3917b636_operator_call

// @f4 0x1402acc50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool BSDismember_lambda_4b841932_operator_call(const void* visitor, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_BSDismember_lambda_4b841932_operator_call

// @f4 0x1402acca0  shared/tempeffects/BSDismember.cpp:183
// Does nothing (an empty override or callback).
void BSDismember_VertexData_dtor()
{
}

// @f4 0x1402ad390  shared/tempeffects/BSDismember.cpp:646
namespace ns_BSDismember_DismemberCSData_ClearBuffers {
// Releases the object's render resources through the renderer: one of kind A (+100), one of kind B (+F0) and six
// of kind C.

struct RenderResources
{
	void BSGraphics_Renderer_DecRef_StructuredBuffer(void* a_resource);  // release kind A
	void BSGraphics_Renderer_ClearBufferUAVSRV_VertexBuffer(void* a_resource);  // release kind B
	void BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(void* a_resource);  // release kind C
};

extern RenderResources BSGraphics_gRenderer;

struct DismemberCSData
{
	void BSDismember_DismemberCSData_ClearBuffers();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	void* resourceB;    // 0F0
	uint64_t unk0F8;    // 0F8
	void* resourceA;    // 100
	void* resourceC0;   // 108
	uint64_t unk110;    // 110
	void* resourceC1;   // 118
	uint64_t unk120;    // 120
	void* resourceC2;   // 128
	void* resourceC3;   // 130
	void* resourceC4;   // 138
	void* resourceC5;   // 140
};

void DismemberCSData::BSDismember_DismemberCSData_ClearBuffers()
{
	BSGraphics_gRenderer.BSGraphics_Renderer_DecRef_StructuredBuffer(resourceA);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_VertexBuffer(resourceB);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(resourceC0);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(resourceC1);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(resourceC2);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(resourceC3);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(resourceC4);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_IndexBuffer(resourceC5);
}
}   // namespace ns_BSDismember_DismemberCSData_ClearBuffers

// @f4 0x1402ad440  shared/tempeffects/BSDismember.cpp:658
namespace ns_BSDismember_DismemberCSData_DeleteBuffers {
struct RenderResource;
struct ResourceManager;

extern ResourceManager BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_VertexBuffer(ResourceManager* manager, RenderResource* resource);
void BSGraphics_Renderer_DecRef_IndexBuffer(ResourceManager* manager, RenderResource* resource);

// Owner of a set of render resources registered with the global resource manager.
struct DismemberCSData
{
    uint8_t pad000[0xf0];
    RenderResource* primary;    // 0xf0
    uint8_t pad0f8[0x10];
    RenderResource* texture0;   // 0x108
    uint8_t pad110[8];
    RenderResource* texture1;   // 0x118
    uint8_t pad120[8];
    RenderResource* texture2;   // 0x128
    RenderResource* texture3;   // 0x130
    RenderResource* texture4;   // 0x138
    RenderResource* texture5;   // 0x140

    void BSDismember_DismemberCSData_DeleteBuffers();
};

// Hands every resource back to the resource manager.
void DismemberCSData::BSDismember_DismemberCSData_DeleteBuffers()
{
    BSGraphics_Renderer_DecRef_VertexBuffer(&BSGraphics_gRenderer, primary);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, texture0);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, texture1);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, texture2);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, texture3);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, texture4);
    BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, texture5);
}
}   // namespace ns_BSDismember_DismemberCSData_DeleteBuffers

// @f4 0x1402ad4e0  shared/tempeffects/BSDismember.cpp:696
namespace ns_BSDismembermentLimbExtraData_ctor {
struct BSDismembermentLimbExtraData;

struct BSDismembermentLimbExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int iValue;
	unsigned int eGeometryType;
};

extern char BSDismembermentLimbExtraData_sTag[];
extern void* BSDismembermentLimbExtraData_vftable[];
void NiExtraData_ctor();
void NiExtraData_SetName(BSDismembermentLimbExtraData*, void*);

BSDismembermentLimbExtraData* BSDismembermentLimbExtraData_ctor(BSDismembermentLimbExtraData* apThis, int aiValue, unsigned int aeGeometryType)
{
	NiExtraData_ctor();
	apThis->pVtable = BSDismembermentLimbExtraData_vftable;
	apThis->iValue = (unsigned int)aiValue;
	apThis->eGeometryType = (unsigned int)aeGeometryType;
	NiExtraData_SetName(apThis, BSDismembermentLimbExtraData_sTag);
	return apThis;
}
}   // namespace ns_BSDismembermentLimbExtraData_ctor

// @f4 0x1402ad560  shared/tempeffects/BSDismember.cpp:678
namespace ns_BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart {
// addr: 0x1402ad560
// src: public symbol name, PC_PDB_2019 0x1402ad560


template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline T* beginptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data);
    }

    __forceinline T* endptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data) + size;
    }

    void Release()
    {
        if (!data)
            return;

        if (size)
        {
            T* pItem = static_cast<T*>(data);
            uint64_t uiCount = size;
            do
            {
                pItem->~T();
                ++pItem;
            } while (--uiCount);
        }

        Deallocate();
        size = 0;
    }
};


enum LIMB_ENUM
{
    kLimb_None = -1
};

class BSDismembermentExtraData : public NiExtraData
{
public:
    void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM aeBodyPart);

    LocalBSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> LimbObjectsA[16];
};

extern void* TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueNodeDetach(void* pQueue, NiAVObject* pObject);

void BSDismembermentExtraData::BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM aeBodyPart)
{
    LocalBSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& rArray = LimbObjectsA[aeBodyPart];

    BSTArrayIterator<NiPointer<NiAVObject> > it(rArray.beginptr());
    BSTArrayIterator<NiPointer<NiAVObject> > itEnd(rArray.endptr());
    for (; it != itEnd; ++it)
    {
        if (*it)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, *it);
    }

    rArray.Release();
}
}   // namespace ns_BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart

// @f4 0x1402ad630  shared/tempeffects/BSDismember.cpp:126
namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_DISMEMBERMENT_CREATION_DATA {
void BGSObjectInstance_ctor(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);


struct NiTransform // src: PDB 1.10.155
{
	NiMatrix3 m_Rotate;
	__m128 m_TranslateAndScale;
};

struct NiObject
{
	void* m_pVTable;
	volatile long m_uiRefCount;
};

struct NiNode : NiObject {};
struct BSShaderTextureSet : NiObject {};

struct BSPointerHandle
{
	unsigned int iBits;
};

struct ActorValueInfo;

enum LimbEnum { eLimbNone = 0 };
enum CauseOfDeath { eCauseNone = 0 };

// DISMEMBERMENT_CREATION_DATA // src: PDB 1.10.155
struct DISMEMBERMENT_CREATION_DATA
{
	NiTransform ReferencePose;                              // 00
	BSPointerHandle hActor;                                 // 40
	NiNode* spModelRoot;                                    // 48
	NiNode* spDismemberBone;                                // 50
	BSShaderTextureSet* spDismemberTexSet;                  // 58
	BSShaderTextureSet* spMeatCollarTexSet;                 // 60
	BGSObjectInstance DismemberObject;                      // 68
	const ActorValueInfo* pDismemberLocation;               // 78
	float fCutOffset;                                       // 80
	float fCutRadius;                                       // 84
	float fTessellationFactor;                              // 88
	LimbEnum eLimb;                                         // 8c
	CauseOfDeath eDismemberCause;                           // 90
	unsigned int uiSeg;                                     // 94
	bool bAlreadyDismembered;                               // 98
	bool bBodyBloodSpray;                                   // 99
	bool bSpawnEffects;                                     // 9a
	bool bExplode;                                          // 9b
	bool bBloodyMess;                                       // 9c
	bool bModelSwapDismemberment;                           // 9d
	bool bNoBodyStump;                                      // 9e
	bool bFindFirstValidChildBone;                          // 9f

	// src: PC_PDB_2019 0x1402ad630
	DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs);
};

DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs)
{
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[0], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[0]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[1], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[1]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[2], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[2]));
	((float*)&ReferencePose.m_TranslateAndScale)[3] = 1.0f;
	_mm_store_ps((float*)&ReferencePose.m_TranslateAndScale, _mm_load_ps((const float*)&aRhs.ReferencePose.m_TranslateAndScale));

	hActor = aRhs.hActor;

	spModelRoot = aRhs.spModelRoot;
	NiNode* pModelRoot = aRhs.spModelRoot;
	if (pModelRoot != nullptr)
		_InterlockedIncrement(&pModelRoot->m_uiRefCount);
	spModelRoot = pModelRoot;

	spDismemberBone = aRhs.spDismemberBone;
	NiNode* pDismemberBone = aRhs.spDismemberBone;
	if (pDismemberBone != nullptr)
		_InterlockedIncrement(&pDismemberBone->m_uiRefCount);
	spDismemberBone = pDismemberBone;

	spDismemberTexSet = aRhs.spDismemberTexSet;
	BSShaderTextureSet* pDismemberTexSet = aRhs.spDismemberTexSet;
	if (pDismemberTexSet != nullptr)
		_InterlockedIncrement(&pDismemberTexSet->m_uiRefCount);
	spDismemberTexSet = pDismemberTexSet;

	spMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	BSShaderTextureSet* pMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	if (pMeatCollarTexSet != nullptr)
		_InterlockedIncrement(&pMeatCollarTexSet->m_uiRefCount);
	spMeatCollarTexSet = pMeatCollarTexSet;

	BGSObjectInstance_ctor(&DismemberObject, &aRhs.DismemberObject);

	pDismemberLocation = aRhs.pDismemberLocation;
	fCutOffset = aRhs.fCutOffset;
	fCutRadius = aRhs.fCutRadius;
	fTessellationFactor = aRhs.fTessellationFactor;
	eLimb = aRhs.eLimb;
	eDismemberCause = aRhs.eDismemberCause;
	uiSeg = aRhs.uiSeg;
	bAlreadyDismembered = aRhs.bAlreadyDismembered;
	bBodyBloodSpray = aRhs.bBodyBloodSpray;
	bSpawnEffects = aRhs.bSpawnEffects;
	bExplode = aRhs.bExplode;
	bBloodyMess = aRhs.bBloodyMess;
	bModelSwapDismemberment = aRhs.bModelSwapDismemberment;
	bNoBodyStump = aRhs.bNoBodyStump;
	bFindFirstValidChildBone = aRhs.bFindFirstValidChildBone;
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_DISMEMBERMENT_CREATION_DATA

// @f4 0x1402ad7b0  shared/tempeffects/BSDismember.cpp:154
namespace ns_DISMEMBERMENT_CREATION_DATA_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Ref
{
    virtual ~Ref();
    virtual void DeleteThis();
    volatile long refs;
};

struct DISMEMBERMENT_CREATION_DATA
{
    char pad[0x48];
    Ref* spModelRoot;
    Ref* spDismemberBone;
    Ref* spDismemberTexSet;
    Ref* spMeatCollarTexSet;
    char pad68[8];
    Ref* DismemberObject_spInstanceData;
};

void DISMEMBERMENT_CREATION_DATA_dtor(DISMEMBERMENT_CREATION_DATA* h)
{
    Ref* a = h->DismemberObject_spInstanceData;
    if (a && AtomicDecrement(&a->refs) == 0)
        delete a;
    Ref* b = h->spMeatCollarTexSet;
    if (b && AtomicDecrement(&b->refs) == 0)
        b->DeleteThis();
    Ref* c = h->spDismemberTexSet;
    if (c && AtomicDecrement(&c->refs) == 0)
        c->DeleteThis();
    Ref* d = h->spDismemberBone;
    if (d && AtomicDecrement(&d->refs) == 0)
        d->DeleteThis();
    Ref* e = h->spModelRoot;
    if (e && AtomicDecrement(&e->refs) == 0)
        e->DeleteThis();
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_dtor

// @f4 0x1402ad840  shared/tempeffects/BSDismember.cpp:128
namespace ns_DISMEMBERMENT_CREATION_DATA_operator_assign {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    unsigned DecRef() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!remaining) DeleteThis();
        return remaining;
    }
};
template<class T> struct NiPointer {
    T* ptr;
    void operator=(const NiPointer& rhs) {
        T* old = ptr;
        T* next = rhs.ptr;
        if (old != next) {
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) old->DecRef();
        }
    }
};
struct LimbAttachment {
    void* owner;
    void* attachment;
};
extern LimbAttachment& BGSObjectInstance_operator_assign(LimbAttachment*, const LimbAttachment*);
struct LimbRecord {
    NiPoint4 rotation[3];
    float translation[3], scale;
    unsigned handle;
    NiPointer<NiRefObject> objects[4];
    LimbAttachment attachment;
    void* data;
    unsigned parameters[6];
    unsigned char options[8];
};

// src: reasoned from the transform and reference assignments in the limb processing unit
LimbRecord& DISMEMBERMENT_CREATION_DATA_operator_assign(LimbRecord& self, const LimbRecord& aRhs) {
    for (unsigned i = 0; i < 3; ++i)
        self.rotation[i] = aRhs.rotation[i];
    for (unsigned i = 0; i < 3; ++i)
        self.translation[i] = aRhs.translation[i];
    self.scale = aRhs.scale;
    self.handle = aRhs.handle;
    NiRefObject* nx0 = aRhs.objects[0].ptr;
    NiRefObject* od0 = self.objects[0].ptr;
    if (od0 != nx0) {
        if (nx0)
            _InterlockedIncrement(&nx0->refCount);
        self.objects[0].ptr = nx0;
        if (od0)
            od0->DecRef();
    }
    self.objects[1] = aRhs.objects[1];
    self.objects[2] = aRhs.objects[2];
    self.objects[3] = aRhs.objects[3];
    BGSObjectInstance_operator_assign(&self.attachment, &aRhs.attachment);
    self.data = aRhs.data;
    for (unsigned i = 0; i < 6; ++i)
        self.parameters[i] = aRhs.parameters[i];
    for (unsigned i = 0; i < 8; ++i)
        self.options[i] = aRhs.options[i];
    return self;
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_operator_assign

// @f4 0x1402ada70  shared/tempeffects/BSDismember.cpp:951
namespace ns_BGSDismembermentManager_ctor {
// Lock-free state ring holding per-dismemberment work states; this unit only needs its
// footprint and constructor. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing
struct DismemberStateRing {
    unsigned char ringStorage[0x8380];
};

// Pending finalize work per reference. // src: PDB 1.10.155 FinalizeDismembermentData
struct FinalizeDismembermentData;

// One scatter-table entry: reference handle key, finalize work value, chain link.
// src: PDB 1.10.155 BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage>
struct FinalizeDismembermentMapEntry {
    unsigned int Key;                        // BSPointerHandle<TESObjectREFR>
    FinalizeDismembermentData* Value;
    FinalizeDismembermentMapEntry* pNext;
};

// Scatter table backing the finalize map; the empty policy bases leave one aligned gap
// before uiSize and another before pTable.
// src: PDB 1.10.155 BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
struct FinalizeDismembermentScatterTable {
    unsigned char gap0[4];                   // empty BSTScatterTableTraits + BSTScatterTableDefaultHashPolicy bases
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    FinalizeDismembermentMapEntry* pTerminator;
    unsigned char gap18[8];                  // empty BSTScatterTableHeapAllocator base
    FinalizeDismembermentMapEntry* pTable;
};

// Hash map from reference handles to pending finalize work.
// src: PDB 1.10.155 BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable>
struct FinalizeDismembermentMap {
    unsigned char gap0[8];                   // empty BSTHashMapTraits base
    FinalizeDismembermentScatterTable scatterTable;

    void Reset();
};


// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager {
    unsigned char gapSingletonBase[0x80];
    DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeDismembermentMap FinalizeDismembermentMap;
};

// Singleton instance slot filled by InitSDM. // src: PDB 1.10.155 BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInstancePtr::pinstanceS
extern BGSDismembermentManager* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;

// Shared sentinel entry an empty scatter table stores as its terminator.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern FinalizeDismembermentMapEntry BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;

// Construct the empty state ring. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing::DismemberStateRing
void __fastcall BGSDismembermentManager_DismemberStateRing_ctor(DismemberStateRing* aRing);

// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager;

// Empty the map for a fresh manager: point the terminator at the shared sentinel and
// clear the bookkeeping fields. // src: PDB 1.10.155 BSTHashMap<...> default constructor
void FinalizeDismembermentMap::Reset()
{
    scatterTable.pTerminator = &BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
    scatterTable.uiSize = 0;
    scatterTable.uiFree = 0;
    scatterTable.uiLastFree = 0;
    scatterTable.pTable = NULL;
}

// Construct the dismemberment manager: register the singleton slot, build the state ring
// and reset the finalize map. // src: PDB 1.10.155 BGSDismembermentManager::BGSDismembermentManager
BGSDismembermentManager* __fastcall BGSDismembermentManager_ctor(BGSDismembermentManager* apManager)
{
    BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = apManager;
    BGSDismembermentManager_DismemberStateRing_ctor(&apManager->StateRing);
    apManager->FinalizeDismembermentMapLock.uiLock = 0;
    apManager->FinalizeDismembermentMap.Reset();
    return apManager;
}
}   // namespace ns_BGSDismembermentManager_ctor

// @f4 0x1402adad0  shared/tempeffects/BSDismember.cpp:953
namespace ns_BGSDismembermentManager_dtor {
struct BGSDismembermentManager;

struct Member8410_Object
{
	char data[0x8];
};

struct BGSDismembermentManager
{
	char pad00[0x8410];
	Member8410_Object k8410;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
unsigned __int64 BSTScatterTableBase_dtor_FinalizeDismembermentData(void*);

void BGSDismembermentManager_dtor(BGSDismembermentManager* apThis)
{
	unsigned __int64 k84102 = BSTScatterTableBase_dtor_FinalizeDismembermentData(&apThis->k8410);
	unsigned __int64 v0 = k84102;
	BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = 0;
}
}   // namespace ns_BGSDismembermentManager_dtor

// @f4 0x1402adb30  shared/tempeffects/BSDismember.cpp:959
namespace ns_BGSDismembermentManager_QueueDismemberment {
class BGSDismembermentManager;
extern void BGSDismembermentManager_DismemberStateRing_TryPush(void*);
struct DISMEMBERMENT_CREATION_DATA { char pad[0x8c]; int32_t val; char pad2[0xd]; uint8_t flag; };
void BGSDismembermentManager_QueueDismemberment(BGSDismembermentManager* a, const DISMEMBERMENT_CREATION_DATA& arInput)
{
    if (arInput.val > 0xf && arInput.flag == 0) return;
    BGSDismembermentManager_DismemberStateRing_TryPush((char*)a + 0x80);
}
}   // namespace ns_BGSDismembermentManager_QueueDismemberment

// @f4 0x1402adb60  shared/tempeffects/BSDismember.cpp:986
namespace ns_BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment {
struct DismemberState
{
    char pad00[0x40];
    uint32_t id;                // 0x40
    char pad44[0x8c - 0x44];
    uint32_t value;             // 0x8c
};

struct Out;

class BGSDismembermentManager
{
public:
    void BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const uint32_t* id, Out* out);

    char pad0000[0x80];
    char lockArea[0x7a00];      // 0x80
    DismemberState* ring[256];     // 0x7a80
    char pad8280[0x82c0 - 0x8280];
    volatile uint64_t writeIndex;   // 0x82c0
    char pad82c8[0x8340 - 0x82c8];
    uint64_t StateRing_PostProcessCursor;             // 0x8340
    char pad8348[0x8380 - 0x8348];
    int64_t StateRing_ConsumptionBarrier;       // 0x8380
};

void BGSDismembermentManager_DismemberStateRing_LockForIteration(char* lockOwner);
uint32_t* BSTObjectArena_Reserve_BGSBodyPartDefs(Out* out);

void BGSDismembermentManager::BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const uint32_t* ahActor, Out* arQueuedBodyParts)
{
    BGSDismembermentManager_DismemberStateRing_LockForIteration(lockArea);
    for (uint64_t i = StateRing_PostProcessCursor; i != writeIndex; ++i)
    {
        DismemberState* e = ring[(uint8_t)i];
        if (e->id == *ahActor)
        {
            uint32_t* dst = BSTObjectArena_Reserve_BGSBodyPartDefs(arQueuedBodyParts);
            if (dst)
                *dst = e->value;
        }
    }
    _InterlockedDecrement64((long long*)&StateRing_ConsumptionBarrier);
}
}   // namespace ns_BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment

// @f4 0x1402adde0  shared/tempeffects/BSDismember.cpp:1203
namespace ns_BGSDismembermentManager_ProcessQueuedPostDismemberments {
namespace BSGraphics
{
    class StructuredBuffer;

    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d14e40
        bool IsBufferWritePending(StructuredBuffer& buffer);
    };
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSDismember
{
    // src: PC_PDB_2019. Partial layout of the compute state.
    struct DismemberCSData
    {
        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        uintptr_t unknownA0, unknownA8, unknownB0, unknownB8;
        uintptr_t unknownC0, unknownC8, unknownD0, unknownD8;
        uintptr_t unknownE0, unknownE8, unknownF0, unknownF8;
        BSGraphics::StructuredBuffer* writeBuffer; // src: checked for pending writes
    };

    // src: reports the first outstanding write in a compute state array
    class PendingWriteVisitor
    {
    public:
        explicit PendingWriteVisitor(int& pending) : pending(pending) {}

        bool operator()(DismemberCSData* state) const
        {
            pending = BSGraphics_gRenderer.IsBufferWritePending(*state->writeBuffer);
            return pending != 0;
        }

    private:
        int& pending;
    };
}

// src: PC_PDB_2019. The shared header provides the array's allocator and count.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return size == 0 ? nullptr : static_cast<T*>(this->data);
    }

    T* end()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data) + size;
    }

    // src: traverses a bounded range and retains the stopping position
    class IteratorRange
    {
    public:
        IteratorRange(T*& first, T* const& last) : current(first), last(last) {}

        template <class Visitor>
        void VisitUntil(const Visitor& visitor)
        {
            for (; current != last; ++current) {
                if (visitor(*current))
                    break;
            }
        }

    private:
        T*& current;
        T* const& last;
    };

    template <class Visitor>
    void VisitUntil(const Visitor& visitor)
    {
        T* current = begin();
        T* last = end();
        IteratorRange(current, last).VisitUntil(visitor);
    }
};

namespace BSTLocklessQueue
{
    // src: PC_PDB_2019. The counters occupy separate cache lines.
    template <class T, unsigned int Capacity, unsigned int SpinCount>
    class PtrMultiProdCons
    {
    public:
        void Add(T* item); // src: PC_PDB_2019 0x1402bdd50

        T* entries[Capacity];
        __declspec(align(128)) volatile unsigned int readClaim;
        __declspec(align(128)) volatile unsigned int readCommit;
        __declspec(align(128)) volatile unsigned int writeClaim;
        __declspec(align(128)) volatile unsigned int writeCommit;
    };
}


// src: PC_PDB_2019
class BGSDismembermentManager
    : public BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ProcessQueuedPostDismemberments();

private:
    // src: PC_PDB_2019. Partial layout of a queued dismemberment.
    class DismemberState
    {
    public:
        ~DismemberState(); // src: PC_PDB_2019 0x1402afa50

        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        BSTArray<BSDismember::DismemberCSData*> computeStates; // src: checked for pending writes
        uintptr_t unknownB8, unknownC0, unknownC8, unknownD0, unknownD8;
    };

    // src: PC_PDB_2019. The slot and counter names describe the queue operations.
    class DismemberStateRing
    {
    public:
        BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> freeStates;
        DismemberState statePool[128];
        DismemberState* queuedStates[256];
        __declspec(align(64)) volatile int64_t reserved;
        __declspec(align(64)) volatile int64_t published;
        __declspec(align(64)) volatile int64_t processed;
        __declspec(align(64)) volatile int64_t consumed;
        __declspec(align(64)) volatile int64_t iterationLock;

        bool TryConsume()
        {
            const bool locked = _InterlockedCompareExchange64(&iterationLock, 0x1000000000000000LL, 0) == 0;
            if (!locked)
                return false;

            uint64_t slot = consumed;
            slot &= 255;
            queuedStates[slot] = nullptr;
            _mm_mfence();
            ++consumed;
            _InterlockedExchange64(&iterationLock, 0);
            return true;
        }
    };

    void ApplyPostDismemberment(DismemberState& state); // src: PC_PDB_2019 0x1402b06b0
    DismemberStateRing StateRing;
};

// src: PC_PDB_2019 0x1402adde0
void BGSDismembermentManager::ProcessQueuedPostDismemberments()
{
    const int64_t processed = StateRing.processed;
    if (StateRing.consumed == processed)
        return;

    int fencePending = 0;
    uint64_t slot = StateRing.consumed;
    slot &= 255;
    DismemberState* state = StateRing.queuedStates[slot];
    state->computeStates.VisitUntil(BSDismember::PendingWriteVisitor(fencePending));

    if (fencePending)
        return;

    DismemberStateRing& ring = StateRing;
    if (ring.TryConsume()) {
        ApplyPostDismemberment(*state);
        state->~DismemberState();
        ring.freeStates.Add(state);
    }
}
}   // namespace ns_BGSDismembermentManager_ProcessQueuedPostDismemberments

// @f4 0x1402af2a0  shared/tempeffects/BSDismember.cpp:3257
namespace ns_BGSDismembermentManager_RemoveStumpAndMeatCuff {
struct Object;
struct Arg;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    uint32_t* value;
    Arg* arg;
};

void BSVisit_TraverseScenegraphGeometries_lambda_10018551(Target* target, Pack* pack);

// Runs the worker on the target with the argument and value.
void BGSDismembermentManager_RemoveStumpAndMeatCuff(Object* object, Arg* ahActor, Target* apObject, uint32_t aeLimb)
{
    Pack pack = { &aeLimb, ahActor };
    BSVisit_TraverseScenegraphGeometries_lambda_10018551(apObject, &pack);
}
}   // namespace ns_BGSDismembermentManager_RemoveStumpAndMeatCuff

// @f4 0x1402af9e0  shared/tempeffects/BSDismember.cpp:820
namespace ns_BGSDismembermentManager_DismemberState_ctor {
// Constructor of an alias-area data block (next to the BGSRefCollectionAlias code): runs the base part's constructor
// (DISMEMBERMENT_CREATION_DATA_ctor), constructs two BSTArrays and clears the two pointers after them. Class name unknown.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct AliasDataBase;
AliasDataBase* DISMEMBERMENT_CREATION_DATA_ctor(AliasDataBase* base) throw();

struct AliasDataBase
{
    AliasDataBase() { DISMEMBERMENT_CREATION_DATA_ctor(this); }

    char unk00[0xa0];
};

struct AliasData : AliasDataBase
{
    AliasData();

    HeapArray<void*> first;     // a0
    HeapArray<void*> second;    // b8
    void* unkd0;                // d0
    void* unkd8;                // d8
};

AliasData::AliasData() : unkd0(0), unkd8(0)
{
}
}   // namespace ns_BGSDismembermentManager_DismemberState_ctor

// @f4 0x1402afae0  shared/tempeffects/BSDismember.cpp:830
namespace ns_BGSDismembermentManager_DismemberStateRing_ctor {
namespace BSTLocklessQueue {
template <class T, int Capacity, int Mode>
class PtrMultiProdCons {
  __declspec(align(64)) T *QueueA[Capacity];
  volatile unsigned uiQueueStart;
  char startIsolation[124];
  volatile unsigned uiQueueFetched;
  char fetchedIsolation[124];
  volatile unsigned uiQueueEnd;
  char endIsolation[124];
  volatile unsigned uiQueueAlloced;
  char allocationIsolation[124];

public:
  PtrMultiProdCons() {
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
  }
};
}

template <class T> struct BSTAtomicValue {
  T value;
  BSTAtomicValue() : value(0) {}
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(void *self, void *apElement);

class BGSDismembermentManager {
public:
  class DismemberState {
  public:
    unsigned char stateData[0xe0];
  };

  struct DismemberStateRing {
    BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> Free;
    DismemberState BufferA[128];
    DismemberState *PendingA[256];
    __declspec(align(64)) BSTAtomicValue<unsigned __int64> Claimed;
    __declspec(align(64)) volatile unsigned __int64 Committed;
    __declspec(align(64)) unsigned __int64 ProcessCursor;
    __declspec(align(64)) volatile unsigned __int64 PostProcessCursor;
    __declspec(align(128)) BSTAtomicValue<unsigned __int64> ConsumptionBarrier;

    DismemberStateRing();
  };
};

// src: PC_PDB_2019 0x1402afae0
BGSDismembermentManager::DismemberStateRing::DismemberStateRing() : Committed(0), ProcessCursor(0), PostProcessCursor(0) {
  DismemberState *pBegin = BufferA;
  DismemberState *pEnd = pBegin + 128;
  for (DismemberState *pState = pBegin; pState != pEnd; ++pState)
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(&Free, pState);
  DismemberState **ppBegin = PendingA;
  DismemberState **ppEnd = ppBegin + 256;
  for (DismemberState **ppPending = ppBegin; ppPending != ppEnd; ++ppPending)
    *ppPending = 0;
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_ctor

// @f4 0x1402afe90  shared/tempeffects/BSDismember.cpp:894
namespace ns_BGSDismembermentManager_DismemberStateRing_DeallocateState {
void BGSDismembermentManager_DismemberState_dtor(void*, void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(void*, void*);

void BGSDismembermentManager_DismemberStateRing_DeallocateState(void* apArg1, void* apState)
{
    BGSDismembermentManager_DismemberState_dtor(apState, apState);
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager(apArg1, apState);
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_DeallocateState

// @f4 0x1402afed0  shared/tempeffects/BSDismember.cpp:936
namespace ns_BGSDismembermentManager_DismemberStateRing_LockForIteration {
// addr: 0x1402afed0
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
    struct DismemberStateRing { uint8_t pad[0x8300]; volatile int64_t lock;
    void LockForIteration();
};
// src: reasoned lock acquire with backoff
void DismemberStateRing::LockForIteration()
{
    const uint64_t mask = 0xefffffffffffffffULL;
    uint32_t spins = 0;
    uint64_t exp = lock & mask;
    uint64_t old = _InterlockedCompareExchange64(&lock, exp + 1, exp);
    while (old != exp) {
        uint32_t ms;
        if (spins < 10000) { ++spins; ms = 0; }
        else ms = 1;
        Sleep(ms);
        exp = old & mask;
        old = _InterlockedCompareExchange64(&lock, exp + 1, exp);
    }
}
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_LockForIteration

// @f4 0x1402aff70  shared/tempeffects/BSDismember.cpp:1624
namespace ns_BGSDismembermentManager_CollectShapes {
// Runs the visit BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb over the source's container with a context made of the arguments, then reports
// whether the result collected anything.

struct VisitResult
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t count;  // 10
};


struct VisitContext
{
	uint32_t* filter;      // 00
	DISMEMBERMENT_CREATION_DATA* source;   // 08
	void* data;            // 10
	VisitResult* result;   // 18
};

void BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(void* a_container, VisitContext* a_context);

struct BGSDismembermentManager
{
	bool BGSDismembermentManager_CollectShapes(DISMEMBERMENT_CREATION_DATA* a_source, void* a_data, VisitResult* a_result, uint32_t a_filter);
};

bool BGSDismembermentManager::BGSDismembermentManager_CollectShapes(DISMEMBERMENT_CREATION_DATA* arInput, void* arDecalArray, VisitResult* arShapeArray, uint32_t aRootNode)
{
	VisitContext context = { &aRootNode, arInput, arDecalArray, arShapeArray };
	BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(arInput->spModelRoot, &context);
	return arShapeArray->count ? true : false;
}
}   // namespace ns_BGSDismembermentManager_CollectShapes

// @f4 0x1402affc0  shared/tempeffects/BSDismember.cpp:1689
namespace ns_BGSDismembermentManager_FindValidOffset {
class BGSDismembermentManager;
class NiNode;
// Shared float constant read at the start of the function.
extern float real_7f7fffff;

// Callee taking a context pointer, a parameter record and a value.
void BSTArray_ForEach_lambda_49bfad98(void* context, void* record, uint64_t value);

// Forwards the value and the extra argument to BSTArray_ForEach_lambda_49bfad98 through a record of references
// and returns the flag the callee sets.
bool BGSDismembermentManager_FindValidOffset(BGSDismembermentManager* unused, const NiNode* apBone, uint64_t value, void* arShapeArray, uint64_t aOffset)
{
    float flastdiff = real_7f7fffff;
    bool done = false;

    uint64_t args[5] = {
        value,
        (uint64_t)&apBone,
        aOffset,
        (uint64_t)&flastdiff,
        (uint64_t)&done,
    };

    BSTArray_ForEach_lambda_49bfad98(arShapeArray, args, value);
    return done;
}
}   // namespace ns_BGSDismembermentManager_FindValidOffset

// @f4 0x1402b0030  shared/tempeffects/BSDismember.cpp:1720
namespace ns_BGSDismembermentManager_FindDismemberBone {
class BSSubIndexTriShape;struct DISMEMBERMENT_CREATION_DATA;
struct BoneVisitor {DISMEMBERMENT_CREATION_DATA const* input;NiTransform* transform;bool* found;};
extern int BSDismember_lambda_566f5ad3_operator_call(BoneVisitor*,NiPointer<BSSubIndexTriShape> const*);
template<class T,class A>class BSTArray:public A,public BSTArrayBase {public:
    T const* begin() const { T const* r=0; if(size) r=static_cast<T const*>(data); return r; }
    T const* end() const { T const* r=0; if(size) r=static_cast<T const*>(data)+size; return r; }
};
class BGSDismembermentManager {bool FindDismemberBone(DISMEMBERMENT_CREATION_DATA const&,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const&,NiTransform&);};
// src: PC_PDB_2019 0x1402b0030
bool BGSDismembermentManager::FindDismemberBone(DISMEMBERMENT_CREATION_DATA const& arInput,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const& arShapeArray,NiTransform& boneTransform)
{
    bool bfoundbone=false;
    BoneVisitor visitor={&arInput,&boneTransform,&bfoundbone};
    NiPointer<BSSubIndexTriShape> const* first=arShapeArray.begin(); NiPointer<BSSubIndexTriShape> const* last=arShapeArray.end();
    if(first!=last){for(;first!=last;++first){if(BSDismember_lambda_566f5ad3_operator_call(&visitor,first)!=1)break;} return bfoundbone;}
    return false;
}
}   // namespace ns_BGSDismembermentManager_FindDismemberBone

// @f4 0x1402b00b0  shared/tempeffects/BSDismember.cpp:1770
namespace ns_BGSDismembermentManager_FillConstantBuffer {
struct NiPoint4 {
  union {
    __m128 v;
    struct {
      float x, y, z, w;
    };
  };
};

namespace BSDismember {
struct DismemberCSData {
  char pad0[0x20];
  NiPoint4 Rotate[3];
  char pad50[0xd0 - 0x50];
  unsigned int uiData0;
  unsigned int uiData1;
  unsigned __int64 uiBits0;
  unsigned __int64 uiBits1;
  char padE8[0x110 - 0xe8];
  unsigned int uiData2;
  char pad114[0x1d0 - 0x114];
  NiPoint4 Vec0;
  NiPoint4 Vec1;
};
struct ComputeSegmentData {
  unsigned int a, b, c, d;
};
}

class BGSDismembermentManager {
  void FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                          BSDismember::ComputeSegmentData *const apComputeSegmentData,
                          const unsigned int &numSegments,
                          const unsigned int &aConstantBufferSizeMax,
                          unsigned char *apConstantBuffer);
};

template <class T> static inline void AddToBuffer(unsigned char *apBuffer, unsigned int &auiOffset, const T &aValue) {
  *reinterpret_cast<T *>(apBuffer + auiOffset) = aValue;
  auiOffset += sizeof(T);
}

static inline void AlignBuffer(unsigned int &auiOffset) { auiOffset = (auiOffset + 15) & ~15u; }

// src: PC_PDB_2019 0x1402b00b0
void BGSDismembermentManager::FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                                                 BSDismember::ComputeSegmentData *const apComputeSegmentData,
                                                 const unsigned int &numSegments,
                                                 const unsigned int &aConstantBufferSizeMax,
                                                 unsigned char *apConstantBuffer) {
  unsigned int uiOffset = 0;
  const unsigned int ui0 = (unsigned int)((arDismemberData.uiBits0 >> 14) & 0x3c);
  const unsigned int ui1 = (unsigned int)((arDismemberData.uiBits0 >> 18) & 0x3c);
  const unsigned int ui2 = (unsigned int)((arDismemberData.uiBits0 >> 6) & 0x3c);
  const unsigned int ui3 = (unsigned int)((arDismemberData.uiBits0 >> 10) & 0x3c);
  const unsigned int ui4 = (unsigned int)((arDismemberData.uiBits0 >> 22) & 0x3c);
  const unsigned int ui5 = (unsigned int)((arDismemberData.uiBits0 >> 26) & 0x3c);
  const unsigned int ui6 = (unsigned int)((arDismemberData.uiBits1 >> 34) & 0x3c);
  const unsigned int uiD0 = arDismemberData.uiData0;
  NiPoint4 tmp;
  tmp.x = arDismemberData.Rotate[0].x;
  tmp.y = arDismemberData.Rotate[1].x;
  (&tmp.z)[0] = arDismemberData.Rotate[2].x;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].y;
  tmp.y = arDismemberData.Rotate[1].y;
  tmp.z = arDismemberData.Rotate[2].y;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].z;
  tmp.y = arDismemberData.Rotate[1].z;
  tmp.z = arDismemberData.Rotate[2].z;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec0.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec1.v);
  AddToBuffer(apConstantBuffer, uiOffset, uiD0);
  AddToBuffer(apConstantBuffer, uiOffset, ui0);
  AddToBuffer(apConstantBuffer, uiOffset, ui1);
  AddToBuffer(apConstantBuffer, uiOffset, ui2);
  AddToBuffer(apConstantBuffer, uiOffset, ui3);
  AddToBuffer(apConstantBuffer, uiOffset, ui4);
  AddToBuffer(apConstantBuffer, uiOffset, ui5);
  AddToBuffer(apConstantBuffer, uiOffset, ui6);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData1);
  AlignBuffer(uiOffset);
  AddToBuffer(apConstantBuffer, uiOffset, 1u);
  AddToBuffer(apConstantBuffer, uiOffset, numSegments);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData2);
  AlignBuffer(uiOffset);
  for (unsigned int i = 0; i < 12; ++i) {
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].a);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].b);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].c);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].d);
  }
}
}   // namespace ns_BGSDismembermentManager_FillConstantBuffer

// @f4 0x1402b04a0  shared/tempeffects/BSDismember.cpp:1284
namespace ns_BGSDismembermentManager_ApplyDismemberment {
struct BSFadeNode;
struct TESObjectREFR;
struct Manager;
struct DismemberState;

extern uint64_t FixedStrings_strLimbNodeName;

struct Handle
{
    void* unk00;
};

struct DismemberState
{
    uint8_t unk00[0x40];
    Handle CreationData_hActor;
    uint8_t unk48[0x44];
    uint32_t CreationData_eLimb;
    uint8_t unk90[0x0d];
    uint8_t CreationData_bModelSwapDismemberment;
};

struct NiRefObject
{
    virtual void LocalUnk00() {}
    virtual void DeleteThis() {}

    long m_uiRefCount;
};

struct TESObjectREFR
{
    virtual void v000() = 0; virtual void GetFormComponentType() = 0; virtual void InitializeDataComponent() = 0; virtual void ClearDataComponent() = 0; virtual void InitComponent() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void InitializeData() = 0; virtual void ClearData() = 0; virtual void Load() = 0;
    virtual void LoadPartial() = 0; virtual void LoadEdit() = 0; virtual void CreateDuplicateForm() = 0; virtual void AddChange() = 0; virtual void RemoveChange() = 0; virtual void FindInFileFast() = 0; virtual void CheckSaveGame() = 0; virtual void SaveGame() = 0; virtual void LoadGame() = 0; virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0; virtual void Revert() = 0; virtual void InitItemImpl() = 0; virtual void GetRevertFile() = 0; virtual void GetDescriptionOwnerFile() = 0; virtual void GetSavedFormType() = 0; virtual void GetFormDetailedString() = 0; virtual void GetKnown() = 0; virtual void GetRandomAnim() = 0; virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0; virtual void IsHeadtrackMarker() = 0; virtual void GetDangerous() = 0; virtual void QHasCurrents() = 0; virtual void GetObstacle() = 0; virtual void QIsLODLandObject() = 0; virtual void GetOnLocalMap() = 0; virtual void GetMustUpdate() = 0; virtual void SetOnLocalMap() = 0; virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0; virtual void SetAltered() = 0; virtual void SaveObjectBound() = 0; virtual void LoadObjectBound() = 0; virtual void SavePreviewTransform() = 0; virtual void LoadPreviewTransform() = 0; virtual void IsBoundObject() = 0; virtual void IsObject() = 0; virtual void IsMagicItem() = 0; virtual void IsWater() = 0;
    virtual void v050() = 0; virtual void v051() = 0; virtual void GetRefCount() = 0; virtual void GetTextForParsedSubTag() = 0; virtual void Copy() = 0; virtual void BelongsInGroup() = 0; virtual void CreateGroupData() = 0; virtual void GetFormEditorIDLength() = 0; virtual void GetFormEditorID() = 0; virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0; virtual void IsParentFormTree() = 0; virtual void IsFormTypeChild() = 0; virtual void LoopingActivate() = 0; virtual void Activate() = 0; virtual void SetFormID() = 0; virtual void GetObjectTypeName() = 0; virtual void QAvailableInGame() = 0; virtual void GetObjectTemplate() = 0; virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0; virtual void GetFilledSlots() = 0; virtual void GetFilledSlotsImpl() = 0; virtual void GetDesirability() = 0; virtual void Predestroy() = 0; virtual void PreModelLoaderQueueing() = 0; virtual void v076() = 0; virtual void v077() = 0; virtual void IsTalking() = 0; virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0; virtual void UpdateSoundCallBack() = 0; virtual void SetDialoguewithPlayer() = 0; virtual void AddDynamicIdleCRC() = 0; virtual void GetPreviousDynamicIdleCRCS() = 0; virtual void GetFullLODRef() = 0; virtual void SetFullLODRef() = 0; virtual void GetSequencer() = 0; virtual void QCanUpdateSync() = 0; virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0; virtual void CheckForCurrentAliasPackage() = 0; virtual void GetCurrentScene() = 0; virtual void SetCurrentScene() = 0; virtual void UpdateInDialogue() = 0; virtual void GetExclusiveBranch() = 0; virtual void SetExclusiveBranch() = 0; virtual void StopCurrentDialogue() = 0; virtual void FadeCurrentDialogue() = 0; virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0; virtual void SetActorCause() = 0; virtual void GetActorCause() = 0; virtual void GetActorWidthOrRefDiameter() = 0; virtual void GetActorHeightOrRefBound() = 0; virtual void GetStartingAngle() = 0; virtual void GetStartingLocation() = 0; virtual void SetStartingPosition() = 0; virtual void UpdateRefLight() = 0; virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0; virtual void AddWornItem() = 0; virtual void v112() = 0; virtual void v113() = 0; virtual void SetEquipStateLocked() = 0; virtual void SendContainerChangedEvent() = 0; virtual void UnequipArmorFromSlot() = 0; virtual void RemoveAllObjectsWorn() = 0; virtual void PostRemoveWornObject() = 0; virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0; virtual void AdjustItemWeight() = 0; virtual void AddObjecttoContainer() = 0; virtual void GetLookingAtLocation() = 0; virtual void GetMagicCaster() = 0; virtual void GetMagicTarget() = 0; virtual void IsChild() = 0; virtual void GetTemplateActorBase() = 0; virtual void SetTemplateActorBase() = 0; virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0; virtual void ClampToGround() = 0; virtual void DetachHavok() = 0; virtual void InitHavok() = 0; virtual void Load3D() = 0; virtual void Release3DRelatedData() = 0; virtual void Set3D() = 0; virtual void ShouldBackgroundClone() = 0; virtual void IsReadyForAttach() = 0;
    virtual BSFadeNode* getRoot(void* arg) = 0;

    uint8_t DeleteThis[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x05];
    NiRefObject refBase;
};

struct BSFadeNode
{
    virtual void LocalUnk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk18() = 0;
    virtual BSFadeNode* getChild() = 0;

    long m_uiRefCount;
};

struct NodePointer
{
    BSFadeNode* node;

    NodePointer() {}
    void release()
    {
        BSFadeNode* held = node;
        if (held)
        {
            long remaining = _InterlockedDecrement(&held->m_uiRefCount);
            if (remaining == 0)
                held->DeleteThis();
        }
    }
    void assign(BSFadeNode* next)
    {
        BSFadeNode* previous = node;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            (&node)[0] = next;
            if (previous)
            {
                long remaining = _InterlockedDecrement(&previous->m_uiRefCount);
                if (remaining == 0)
                    previous->DeleteThis();
            }
        }
    }
};

struct Context
{
    NodePointer* previous;
    DismemberState* data;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(Handle* handle, TESObjectREFR** out);
BSFadeNode* BSUtilities_GetObjectByName(BSFadeNode* root, const uint64_t* name, bool first, bool second);
void NiNode_ForEachChild_lambda_ec2ceb63(BSFadeNode* node, Context* context);
void TESObjectREFR_FixDisplayedHeadParts(TESObjectREFR* actor, void* faceNode, bool first, bool second);
NodePointer* BGSDismembermentManager_DoModelSwapDismemberment(Manager* self, NodePointer* out, DismemberState* data);
bool BGSDismembermentManager_DoCut(Manager* self, DismemberState* data, NodePointer* previous);
void BGSDismembermentManager_HandleLimbReplacement(Manager* self, DismemberState* data, NodePointer* current, NodePointer* previous);
void BGSDismembermentManager_FinalizeDismemberment(Manager* self, DismemberState* data, NodePointer* current, NodePointer* previous);
void BSFadeNode_AtomicUpdateGeomArray(BSFadeNode* node, bool update);

// src: PC_PDB_2019 0x1402b04a0
void BGSDismembermentManager_ApplyDismemberment(Manager* self, DismemberState* arInput)
{
    NodePointer splimbReplacement;
    NodePointer sppreviousLimbReplacement;
    TESObjectREFR* spactorhandle = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&arInput->CreationData_hActor, &spactorhandle);
    if (!spactorhandle)
        return;

    TESObjectREFR* subject = spactorhandle->cFormType == 0x41 ? spactorhandle : 0;
    BSFadeNode* root = subject->getRoot(0);
    if (root)
    {
        (&splimbReplacement.node)[0] = 0;
        (&sppreviousLimbReplacement.node)[0] = 0;

        BSFadeNode* face = BSUtilities_GetObjectByName(root, &FixedStrings_strLimbNodeName, true, true);
        if (face)
        {
            BSFadeNode* child = face->getChild();
            if (child)
            {
                Context context;
                (&context.data)[0] = arInput;
                (&context.previous)[0] = &sppreviousLimbReplacement;
                NiNode_ForEachChild_lambda_ec2ceb63(child, &context);
            }
        }

        if (arInput->CreationData_bModelSwapDismemberment)
        {
            if (arInput->CreationData_eLimb == 1)
                TESObjectREFR_FixDisplayedHeadParts(subject, 0, false, true);
            NodePointer temp;
            NodePointer* result = BGSDismembermentManager_DoModelSwapDismemberment(self, &temp, arInput);
            splimbReplacement.assign(result->node);
            temp.release();
        }
        else
        {
            BGSDismembermentManager_DoCut(self, arInput, &sppreviousLimbReplacement);
        }

        BGSDismembermentManager_HandleLimbReplacement(self, arInput, &splimbReplacement, &sppreviousLimbReplacement);
        BGSDismembermentManager_FinalizeDismemberment(self, arInput, &splimbReplacement, &sppreviousLimbReplacement);
        BSFadeNode_AtomicUpdateGeomArray(root, false);
        sppreviousLimbReplacement.release();
        splimbReplacement.release();
    }

    NiRefObject* base = &spactorhandle->refBase;
    long remaining = _InterlockedDecrement(&base->m_uiRefCount);
    if ((remaining & 0x3ff) == 0)
        base->DeleteThis();
}
}   // namespace ns_BGSDismembermentManager_ApplyDismemberment

// @f4 0x1402b0b30  shared/tempeffects/BSDismember.cpp:1425
namespace ns_BGSDismembermentManager_MergePreviousSeveredLimbs {
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct BoneMapNode {
  void *entries[6];
  BoneMapNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class BoneMap;
extern void BSTBTreePolicy_dtor_BSDismember(BoneMap *);
class BoneMap : public BSTObjectArenaScrapAlloc {
public:
  BoneMapNode *root;
  void *extra;
  BoneMap() : root(0), extra(0) {
    BoneMapNode *node = static_cast<BoneMapNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~BoneMap() { BSTBTreePolicy_dtor_BSDismember(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
class ActorValueInfo;
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  ActorValueInfo* pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};

extern BSFixedString FixedStrings_strLimbNodeName;
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void FixRootBoneCollision(NiPointer<NiNode> &);
extern void bhkUtilFunctions_MoveCollisionToNewObject(NiAVObject *, NiAVObject *);
extern void NiAVObject_DetachFromScenegraph(NiAVObject *);
extern void AIProcess_StoreDismemberedLimbNode(AIProcess *, int, NiNode *);
namespace BSDismember {
struct FindRootFunctor {
  BoneMap &rMap;
  NiNode *pRoot;
  unsigned RootCount;
  bool Find(NiNode *p) { return DoFind(p); }

private:
  bool DoFind(NiNode *);
};
struct CloneBoneFunctor {
  BoneMap &rMap;
  const DISMEMBERMENT_CREATION_DATA &rInput;
  NiCloningProcess &rProc;
  NiNode *pRoot;
  NiNode *pHitBone;
  bool bStopCloning, bFoundHavok;
  CloneBoneFunctor(BoneMap &map, const DISMEMBERMENT_CREATION_DATA &input,
                   NiCloningProcess &proc, NiNode *root)
      : rMap(map), rInput(input), rProc(proc), pRoot(root), pHitBone(0),
        bStopCloning(false), bFoundHavok(false) {}
  NiNode *Clone() { return DoClone(rInput.spModelRoot, false, false); }

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
} // namespace BSDismember
struct CollectBones {
  BoneMap &map;
};
struct MergeBones {
  NiNode *&phitbone;
  NiPointer<NiNode> &root;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(NiNode *, const MergeBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(NiNode *, const MergeBones &);
class BGSDismembermentManager {
  void MergePreviousSeveredLimbs(const DISMEMBERMENT_CREATION_DATA &,
                                 NiPointer<NiNode> &, NiPointer<NiNode> &,
                                 Actor *) throw();
};
// src: PC_PDB_2019 0x1402b0b30
void BGSDismembermentManager::MergePreviousSeveredLimbs(
    const DISMEMBERMENT_CREATION_DATA &arInput, NiPointer<NiNode> &aspLimb,
    NiPointer<NiNode> &aspPrevLimb, Actor *apActor) throw() {
  BoneMap boneMap;
  CollectBones previous = {boneMap};
  BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(aspPrevLimb.m_pObject, previous);
  CollectBones current = {boneMap};
  BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(aspLimb.m_pObject, current);
  NiCloningProcess cproc(1.0f);
  cproc.m_eCopyType = NiObjectNET::COPY_EXACT;
  BSDismember::FindRootFunctor fr = {boneMap, 0, 0};
  if (arInput.spModelRoot)
    fr.Find(arInput.spModelRoot);
  BSDismember::CloneBoneFunctor cb(boneMap, arInput, cproc, fr.pRoot);
  NiPointer<NiNode> sprootBoneParent(cb.Clone());
  NiNode *phitbone = cb.pHitBone;
  MergeBones previousBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(aspPrevLimb.m_pObject, previousBones);
  MergeBones currentBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(aspLimb.m_pObject, currentBones);
  FixRootBoneCollision(sprootBoneParent);
  NiNode *model = apActor ? (*reinterpret_cast<ActorSceneMethods **>(apActor))
                                ->Get3D(apActor, false)
                          : 0;
  NiNode *attach =
      static_cast<NiNode *>(BSUtilities_GetObjectByName(model, FixedStrings_strLimbNodeName, true, true));
  NiAVObject *detached = aspLimb.m_pObject;
  while (detached->pParent && detached->pParent != attach)
    detached = detached->pParent;
  bhkUtilFunctions_MoveCollisionToNewObject(detached, sprootBoneParent.m_pObject);
  NiAVObject_DetachFromScenegraph(detached);
  attach->AttachChild(sprootBoneParent.m_pObject, true);
  if (apActor && apActor->pCurrentProcess)
    AIProcess_StoreDismemberedLimbNode(apActor->pCurrentProcess, arInput.eLimb,
                  sprootBoneParent.m_pObject);
}
}   // namespace ns_BGSDismembermentManager_MergePreviousSeveredLimbs

// @f4 0x1402b0dc0  shared/tempeffects/BSDismember.cpp:1538
namespace ns_BGSDismembermentManager_DoModelSwapDismemberment {
class NiObject;
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class NiAVObject;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct CollisionTreeNode {
  NiPointer<bhkNPCollisionObject> *entries[6];
  CollisionTreeNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class CollisionSet;
extern void BSTBTreePolicy_dtor_NiPointer(CollisionSet *);
class CollisionSet : public BSTObjectArenaScrapAlloc {
public:
  CollisionTreeNode *root;
  void *extra;
  CollisionSet() : root(0), extra(0) {
    CollisionTreeNode *node = static_cast<CollisionTreeNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~CollisionSet() { BSTBTreePolicy_dtor_NiPointer(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  void Set(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
class ActorValueInfo;
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  ActorValueInfo* pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};
struct BodyPartVisitor {
  const DISMEMBERMENT_CREATION_DATA &input;
  Actor *&actor;
  BGSBodyPart *&bodyPart;
};
struct CollisionVisitor {
  CollisionSet &collisionObjects;
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
  static bool GetSmartPointer(const Handle &aHandle, NiPointer<T> &out) {
    unsigned bits = aHandle.iBits;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.pObject));
      if (!(entry.iHandleEntryBits & 0x4000000) ||
          (entry.iHandleEntryBits & 0x3e00000) != age ||
          (out.m_pObject->m_uiRefCount >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.m_pObject != 0;
  }
};
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData *, int);
extern void NiNode_ForEachChild_lambda_1047db3c(NiNode *, BodyPartVisitor &);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(NiNode *, CollisionVisitor &);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &);
extern BSFixedString FixedStrings_strLimbNodeName;
class BGSDismembermentManager {
  // Q14: the cloning operation has no exception cleanup.
  NiPointer<NiNode>
  DoModelSwapDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) throw();
};

// src: PC_PDB_2019 0x1402b0dc0
NiPointer<NiNode> BGSDismembermentManager::DoModelSwapDismemberment(
    const DISMEMBERMENT_CREATION_DATA &arInput) throw() {
  CollisionSet cacheColObjSet;
  NiCloningProcess cloningProcess(1.0f);
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> actorHandle;
  actorHandle.iBits = arInput.hActor.iBits;
  NiPointer<TESObjectREFR> spactorhandle;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle,
                                                     spactorhandle);
  Actor *pactor = spactorhandle.m_pObject->cFormType == 65
                      ? static_cast<Actor *>(spactorhandle.m_pObject)
                      : 0;
  NiNode *root =
      (*reinterpret_cast<ActorSceneMethods **>(pactor))->Get3D(pactor, false);
  BGSBodyPartData *parts = Actor_GetBodyPartData(pactor);
  BGSBodyPart *pbodyPart = parts ? BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(parts, arInput.eLimb) : 0;
  if (!arInput.bExplode) {
    BodyPartVisitor visitor = {arInput, pactor, pbodyPart};
    NiNode_ForEachChild_lambda_1047db3c(root, visitor);
  }
  NiPointer<NiNode> copy(
      arInput.spDismemberBone->Clone(cloningProcess)->IsNode());
  CollisionVisitor visitor = {cacheColObjSet};
  BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(copy.m_pObject, visitor);
  NiAVObject *existing = BSUtilities_GetObjectByName(root, FixedStrings_strLimbNodeName, true, true);
  if (!existing || !existing->IsNode()) {
    void *storage = MemoryManager::Instance().Allocate(320, 16, true);
    NiNode *node = storage ? new (storage) NiNode(0) : 0;
    NiObjectNET_SetName(node, FixedStrings_strLimbNodeName);
    root->AttachChild(node, true);
  }
  return copy;
}
}   // namespace ns_BGSDismembermentManager_DoModelSwapDismemberment

// @f4 0x1402b1bd0  game/ai/AIProcess.h:1380
namespace ns_BSDismember_lambda_d1aa72aa_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSDismember_lambda_d1aa72aa_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_d1aa72aa_operator_call

// @f4 0x1402b1c00  game/ai/AIProcess.h:1395
namespace ns_BSDismember_lambda_8c41bdda_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSDismember_lambda_8c41bdda_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_8c41bdda_operator_call

// @f4 0x1402b1c20  shared/tempeffects/BSDismember.cpp:227
namespace ns_BSDismember_AttachSkinPart_BSGeometry {
class NiCloningProcess;

extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *self) throw();
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *self) throw();
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern const NiPoint3 NiPoint3_UNIT_ALL;
struct CloneMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  CloneMap() throw() : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
  ~CloneMap() throw() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }
};
struct ProcessedMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  ProcessedMap() throw()
      : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
  ~ProcessedMap() throw() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }
};
class NiCloningProcess {
public:
  void *pad;
  CloneMap cloneMap;
  void *pad2;
  ProcessedMap processMap;
  unsigned copyType;
  unsigned char appendChar;
  NiPoint3 scale;
  NiCloningProcess() throw() : copyType(NiObjectNET_ms_eCopyType), appendChar(NiObjectNET_ms_cAppendCharacter) {
    scale.x = NiPoint3_UNIT_ALL.x;
    scale.y = NiPoint3_UNIT_ALL.y;
    scale.z = NiPoint3_UNIT_ALL.z;
  }
};

class NiNode;
class BSGeometry;
namespace BSSkin {
class Instance {
public:
  char pad00[0x10];
  NiAVObject **bones;   // 0x10
  unsigned boneCapacity;
  unsigned pad1c;
  unsigned boneCount;   // 0x20
  char pad24[0x48 - 0x24];
  NiNode *pRootParent;   // 0x48
  Instance *MakeClone(NiCloningProcess &arProcess) throw();
};
} // namespace BSSkin

class NiNode {
public:
  struct Methods {
    void *base[58];
    void (*attachChild)(NiNode *, BSGeometry *, bool);
  } *methods;
  void AttachChild(BSGeometry *apChild, bool abFirstAvail) throw() {
    methods->attachChild(this, apChild, abFirstAvail);
  }
};

class BSGeometry {
public:
  char pad00[0x140];
  BSSkin::Instance *spSkinInstance;   // 0x140
  void SetSkinInstance(BSSkin::Instance *apSkinInstance) throw();
};

struct AttachBone {
  NiNode *&apRoot;
  BSSkin::Instance *&pskin;
  unsigned &m;
};
extern int BSDismember_lambda_95892aa1_operator_call(const AttachBone &arVisit, NiAVObject *const &apBone) throw();

namespace BSDismember {
// src: PC_PDB_2019 0x1402b1c20
void AttachSkinPart(BSGeometry *apGeom, NiNode *apRoot) {
  BSSkin::Instance *pskin = apGeom->spSkinInstance;
  if (pskin) {
    NiCloningProcess proc;
    pskin = pskin->MakeClone(proc);
    apGeom->SetSkinInstance(pskin);
    unsigned m = 0;
    const AttachBone visit = {apRoot, pskin, m};
    NiAVObject **begin = pskin->boneCount == 0 ? 0 : pskin->bones;
    NiAVObject **end = pskin->boneCount == 0 ? 0 : pskin->bones + pskin->boneCount;
    for (; begin != end; ++begin) {
      if (BSDismember_lambda_95892aa1_operator_call(visit, *begin) != 1)
        break;
    }
    pskin->pRootParent = apRoot;
    apRoot->AttachChild(apGeom, true);
  }
}
}
}   // namespace ns_BSDismember_AttachSkinPart_BSGeometry

// @f4 0x1402b1da0  shared/tempeffects/BSDismember.cpp:244
namespace ns_BSDismember_lambda_95892aa1_operator_call {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // +0x08
};

struct GeometryBase : NiRefObject {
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
};

struct RenderProperty {
    uint64_t unk00;
};

extern RenderProperty NiTransform_IDENTITY;

struct SegmentLookup;
struct Geometry;

struct Segment {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RenderProperty property;  // +0x40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Geometry* replacement;    // +0x88
    uint64_t unk90;
    uint64_t unk98;
};

struct Geometry : GeometryBase, RenderProperty {
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    Segment* segments;  // +0x148

    bool BSFlattenedBoneTree_GetBoneByName(const void* key, SegmentLookup& lookup);
};

struct SegmentLookup {
    Geometry* geometry;  // +0x00
    int32_t segment;     // +0x08

    SegmentLookup() : geometry(0), segment(-1) {}
    void Release()
    {
        Geometry* current = geometry;
        if (current) {
            long remaining = _InterlockedDecrement(&current->refCount);
            if (remaining == 0)
                current->DeleteThis();
        }
    }

    RenderProperty* GetProperty() const
    {
        RenderProperty* property = &NiTransform_IDENTITY;
        if (geometry) {
            if (segment >= 0) {
                Segment& entry = geometry->segments[segment];
                if (entry.replacement)
                    property = entry.replacement;
                else
                    property = &entry.property;
            } else {
                property = geometry;
            }
        }
        return property;
    }
};

struct GeometryItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t key;  // +0x10
};

struct GeometryTable {
    uint64_t unk00;
    uint64_t unk08;
    Geometry** geometries;        // +0x10
    uint64_t unk18;
    uint64_t unk20;
    RenderProperty** properties;  // +0x28

    void Set(uint32_t index, Geometry* geometry)
    {
        geometries[index] = geometry;
        properties[index] = geometry;
    }
};

struct CollectGeometryVisitor {
    Geometry** geometry;     // +0x00
    GeometryTable** table;   // +0x08
    uint32_t* index;         // +0x10

    uint32_t BSDismember_lambda_95892aa1_operator_call(GeometryItem* const& item);
};

uint32_t CollectGeometryVisitor::BSDismember_lambda_95892aa1_operator_call(GeometryItem* const& apBone)
{
    GeometryItem* current = apBone;
    SegmentLookup foundBone;
    if (current) {
        if ((*geometry)->BSFlattenedBoneTree_GetBoneByName(&current->key, foundBone)) {
            if (foundBone.segment < 0) {
                (*table)->Set(*index, foundBone.geometry);
            } else {
                (*table)->Set(*index, 0);
                (*table)->properties[*index] = foundBone.GetProperty();
            }
        } else {
            (*table)->Set(*index, *geometry);
        }
    } else {
        (*table)->Set(*index, *geometry);
    }
    ++*index;
    foundBone.Release();
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_95892aa1_operator_call

// @f4 0x1402b1ef0  shared/tempeffects/BSDismember.cpp:290
namespace ns_BSDismember_AttachSkinPart {
// src: PC_PDB_2019 0x1402b1ef0
// Private layouts: the shared headers do not define these game types yet.
class NiNode;

void BSTScatterTableBase_dtor_NiObject_bool_256(void* table) throw();
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* table) throw();

extern uint32_t NiObjectNET_ms_eCopyType;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;

struct ScatterTableBool {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableBool() : size(0), freeCount(0), freeIdx(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
};

struct ScatterTableObject {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableObject() : size(0), freeCount(0), freeIdx(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
};

class NiCloningProcess {
public:
	uint64_t unused;
	ScatterTableObject cloneMap;
	uint64_t unused2;
	ScatterTableBool processMap;
	uint32_t copyType;
	uint8_t characterMode;
	float scale[3];

	NiCloningProcess()
		: copyType(NiObjectNET_ms_eCopyType), characterMode(NiObjectNET_ms_cAppendCharacter) {
		scale[0] = NiPoint3_UNIT_ALL;
		scale[1] = NiPoint3_UNIT_ALL_y;
		scale[2] = NiPoint3_UNIT_ALL_z;
	}
};

class NiAVObject;

struct NiTObjectArray {
	void* vtable;
	NiAVObject** data;
	uint16_t capacity;
	uint16_t size;
	uint16_t firstEmpty;
	uint16_t growBy;
};

class BSGeometry;

class NiAVObject {
public:
	virtual void v00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void v03();
	virtual void v04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual BSGeometry* GetAsBSGeometry() throw();
	uint64_t field08;
	uint64_t m_kName_pData;
	uint64_t m_spControllers_m_pObject;
	uint64_t pExtra;
	uint64_t m_pkParent;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	uint64_t field48;
	uint64_t field50;
	uint64_t field58;
	uint64_t field60;
	uint64_t field68;
	uint64_t field70;
	uint64_t field78;
	uint64_t field80;
	uint64_t field88;
	uint64_t field90;
	uint64_t field98;
	uint64_t fielda0;
	uint64_t fielda8;
	uint64_t fieldb0;
	uint64_t fieldb8;
	uint64_t fieldc0;
	uint64_t fieldc8;
	uint64_t fieldd0;
	uint64_t fieldd8;
	uint64_t fielde0;
	uint64_t fielde8;
	uint64_t fieldf0;
	uint64_t fieldf8;
	uint64_t m_spCollisionObject_m_pObject;
	uint64_t m_uFlags_Flags;
	uint64_t uiUserData;
	uint64_t field118;
};

class NiNode : public NiAVObject {
public:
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
	virtual void AttachChild(NiAVObject* child, bool firstAvail) throw();
	NiTObjectArray children;
};

struct BoneArray {
	NiAVObject** data;
	uint32_t capacity;
	uint32_t pad;
	uint32_t size;
	uint32_t pad2;

	NiAVObject** begin() { return data; }
	NiAVObject** end() { return data + size; }
};

class BSSkin {
public:
	class Instance;
};

class BSSkin::Instance {
public:
	uint64_t field00;
	uint64_t field08;
	BoneArray bones;
	uint64_t m_pkParent;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	NiNode* rootParent;

	BSSkin::Instance* MakeClone(NiCloningProcess& process) throw();
};

class BSGeometry : public NiAVObject {
public:
	uint64_t geomField120;
	uint64_t geomField128;
	uint64_t geomField130;
	uint64_t geomField138;
	BSSkin::Instance* skinInstance;

	void SetSkinInstance(BSSkin::Instance* skin) throw();
};

int BSDismember_lambda_95892aa1_operator_call(void* closure, NiAVObject** bone) throw();

struct AttachClosure {
	NiNode** parent;
	BSSkin::Instance** skin;
	int* counter;
};

inline NiAVObject** FindFirstFailure(NiAVObject** first, NiAVObject** last, AttachClosure& closure) {
	for (; first != last; ++first) {
		if (BSDismember_lambda_95892aa1_operator_call(&closure, first) != 1)
			break;
	}
	return first;
}

// src: PC_PDB_2019 0x1402b1ef0
void AttachSkinPart(NiNode* apSource, NiNode* apParent) {
	for (unsigned int i = 0; i < apSource->children.size; i++) {
		NiAVObject* child = apSource->children.data[i];
		if (!child)
			continue;
		BSGeometry* geom = child->GetAsBSGeometry();
		if (!geom)
			continue;
		BSSkin::Instance* skin = geom->skinInstance;
		NiNode* parent = apParent;
		if (!skin)
			continue;
		NiCloningProcess process;
		skin = skin->MakeClone(process);
		geom->SetSkinInstance(skin);
		int counter = 0;
		AttachClosure closure = { &parent, &skin, &counter };
		NiAVObject** first = 0;
		NiAVObject** last;
		if (skin->bones.size)
			first = skin->bones.begin();
		if (!skin->bones.size)
			last = 0;
		else
			last = skin->bones.end();
		FindFirstFailure(first, last, closure);
		skin->rootParent = parent;
		parent->AttachChild(geom, true);
		BSTScatterTableBase_dtor_NiObject_bool_256(&process.processMap);
		BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&process.cloneMap);
	}
}
}   // namespace ns_BSDismember_AttachSkinPart

// @f4 0x1402b2270  shared/tempeffects/BSDismember.cpp:337
namespace ns_BSDismember_Dismember {
struct ByteOptionCapture {
  void *context;
  uint8_t *option;
  void *key;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(void *owner, ByteOptionCapture *capture);
// src: reasoned callback dispatch capturing a byte option by reference.
void VisitWithByteOption(void *apObject, void *arHitData, void *arShaderData, uint8_t abMeatCollar) {
  if (apObject) {
    ByteOptionCapture capture = {arHitData, &abMeatCollar, arShaderData};
    BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(apObject, &capture);
  }
}
}   // namespace ns_BSDismember_Dismember

// @f4 0x1402b22d0  shared/tempeffects/BSDismember.cpp:341
namespace ns_BSDismember_lambda_d67a0c70_operator_call {
struct Object;
struct Object2;
struct NiObject;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x138];
    NiObject* m138; // +0x138
};

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void* GetRTTI();
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSLightingShaderProperty_ms_RTTI[];
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
extern unsigned char BSShaderMaterialExtraData_TagS[];
void* NiObjectNET_GetOrCreateExtraData_lambda_d9a62709(void*, void*, void*);
void* NiObjectNET_GetOrCreateExtraData_lambda_fef31736(void*, void*, void*);
void* BSDismember_BSShaderDismembermentExtraData_AddHitData(void*, void*);

int BSDismember_lambda_d67a0c70_operator_call(Object* apArg1, Object2* apGeometry)
{
    __int64 tmp;
    StackObj20 tmp2;
    void* result = NiObjectNET_GetOrCreateExtraData_lambda_fef31736(apGeometry, BSDismember_BSShaderDismembermentExtraData_sTag, &tmp);
    BSDismember_BSShaderDismembermentExtraData_AddHitData(result, apArg1->m0);
    void* value6 = apGeometry->m138;
    if (apGeometry->m138 != 0)
    {
        void* value3 = apGeometry->m138;
        void* result3 = apGeometry->m138->GetRTTI();
        if (result3 == BSLightingShaderProperty_ms_RTTI)
        {
            tmp2.m0 = apArg1->m8;
            tmp2.m8 = apArg1->m10;
            NiObjectNET_GetOrCreateExtraData_lambda_d9a62709(value3, BSShaderMaterialExtraData_TagS, &tmp2);
        }
        value6 = value3;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_d67a0c70_operator_call

// @f4 0x1402b2380  shared/tempeffects/BSDismember.cpp:350
namespace ns_BSDismember_lambda_d9a62709_operator_call {
struct BSDismember_lambda_d9a62709_operator_call_Material;

struct BSDismember_lambda_d9a62709_operator_call_ExtraData {
    void** vtable;
    uint8_t base[0x10];
    BSDismember_lambda_d9a62709_operator_call_Material* material;
};

struct BSDismember_lambda_d9a62709_operator_call_Source {
    uint8_t flag;
};

struct BSDismember_lambda_d9a62709_operator_call_Owner {
    BSDismember_lambda_d9a62709_operator_call_Source* source;
    uint8_t* data;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
BSDismember_lambda_d9a62709_operator_call_Material* BSLightingShaderMaterialDismemberment_ctor(void* memory);
void BSLightingShaderMaterialBase_LoadTextureSet(BSDismember_lambda_d9a62709_operator_call_Material* material, int first, void* value, int second);
BSDismember_lambda_d9a62709_operator_call_ExtraData* NiExtraData_ctor(void* memory);
void NiExtraData_SetName(BSDismember_lambda_d9a62709_operator_call_ExtraData* extra, void* name);

extern void* BSShaderMaterialExtraData_vftable[];
extern void* BSShaderMaterialExtraData_TagS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Builds a shader material from the owner's data and wraps it in a material extra-data object.
BSDismember_lambda_d9a62709_operator_call_ExtraData* BSDismember_lambda_d9a62709_operator_call(BSDismember_lambda_d9a62709_operator_call_Owner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, 0);
    BSDismember_lambda_d9a62709_operator_call_Material* material = memory ? BSLightingShaderMaterialDismemberment_ctor(memory) : 0;
    uint8_t* data = owner->data;
    if (owner->source->flag) {
        data += 0x60;
    } else {
        data += 0x58;
    }
    BSLightingShaderMaterialBase_LoadTextureSet(material, 0, *(void**)data, 0);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSDismember_lambda_d9a62709_operator_call_ExtraData* extra = (BSDismember_lambda_d9a62709_operator_call_ExtraData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (extra) {
        NiExtraData_ctor(extra);
        extra->vtable = BSShaderMaterialExtraData_vftable;
        extra->material = material;
        NiExtraData_SetName(extra, &BSShaderMaterialExtraData_TagS);
        return extra;
    }
    return 0;
}
}   // namespace ns_BSDismember_lambda_d9a62709_operator_call

// @f4 0x1402b24a0  shared/tempeffects/BSDismember.cpp:401
namespace ns_BSDismember_lambda_ba8e1b11_operator_call {
extern "C" bool BSDismember_FindRootFunctor_DoFind(void* a, void* b);

struct Vtbl {
    uint8_t unk00[0x20];
    void* (__fastcall* fn20)(void* self);
};

struct Obj {
    Vtbl* vtable;
};

struct Holder {
    void* ptr;
    int* counter;
};

extern "C" int BSDismember_lambda_ba8e1b11_operator_call(Holder* self, Obj* apChild)
{
    void* result = apChild->vtable->fn20(apChild);
    if (result != nullptr) {
        if (BSDismember_FindRootFunctor_DoFind(self->ptr, result)) {
            ++*self->counter;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_ba8e1b11_operator_call

// @f4 0x1402b25d0  shared/tempeffects/BSDismember.cpp:739
namespace ns_RemoveCollisionFromChildren_BSDismember {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiNode;
class NiCollisionObject;
class NiTimeController;
class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: RTTI
class hknpBSWorld
{
public:
    void markForWrite();
    void unmarkForWrite();
    void unmarkForRead();
};


// src: RTTI and modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    // src: reasoned name for checked slot access
    bool TryGetAt(unsigned int index, const T*& slot) const
    {
        if (index < m_usSize)
        {
            slot = &m_pBase[index];
            return true;
        }
        return false;
    }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: PC_PDB_2019 0x1402b25d0
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1402b25d0
class bhkWorld : public NiObject
{
public:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    struct
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: reasoned from the collision traversal and its enable flag
struct CollisionEnabledVisitor
{
    bool enabled;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(NiAVObject* root, const CollisionEnabledVisitor& visitor) throw();

// src: PC_PDB_2019 0x141d8bcd0
namespace bhkUtilFunctions
{
bool RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// src: modding community
namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
};
}

// Set when the current thread can skip marking the physics world.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 0x140064d40
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        READ,
        WRITE,
        ALREADY_MARKED,
    };

    bhkAutoWorldMark(const bhkWorld* world, MarkType markType) : m_world(nullptr), m_markType(markType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            m_world = world ? world->spWorldNP.val() : nullptr;
            if (world && m_world)
            {
                m_world->markForWrite();
            }
        }
        else
        {
            m_markType = ALREADY_MARKED;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (hknpBSWorld* world = m_world)
        {
            if (m_markType == READ)
                world->unmarkForRead();
            else
                world->unmarkForWrite();
        }
    }

private:
    hknpBSWorld* m_world;
    MarkType m_markType;
};

namespace
{
// src: PC_PDB_2019 0x1402b25d0
bool RemoveCollisionFromChildren(const bhkWorld* apWorld, NiNode& arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    bool removed = false;
    if (aeLimb != BGSBodyPartDefs::LIMB_TORSO)
    {
        const auto& children = arParent.m_kChildren;
        const NiPointer<NiAVObject>* slot;
        for (unsigned int index = 0; children.TryGetAt(index, slot); ++index)
        {
            const NiPointer<NiAVObject>& child = *slot;
            if (child && child->m_spCollisionObject)
            {
                bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
                removed = true;
            }
        }

        bhkAutoWorldMark mark(apWorld, bhkAutoWorldMark::WRITE);
        BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(&arParent, CollisionEnabledVisitor());
    }
    return removed;
}
}
}   // namespace ns_RemoveCollisionFromChildren_BSDismember

// @f4 0x1402b26d0  shared/tempeffects/BSDismember.cpp:747
extern "C" {
    void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(void* param);
}

struct TargetObject {
    void* vtable;
    uint8_t unk_field_08[248];
    uint64_t unk_field_100;
};

struct FlaggedObject {
    void* vtable;
    uint8_t unk_field_08[8];
    uint8_t flag_10;
};

int32_t BSDismember_lambda_ccbfbb41_operator_call(FlaggedObject* self, TargetObject* target) {
    if (target->unk_field_100 != 0) {
        bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(target);
        uint8_t* vtable_ptr = (uint8_t*)self->vtable;
        vtable_ptr[0] = 1;
    }
    return 1;
}

// @f4 0x1402b2710  shared/tempeffects/BSDismember.cpp:762
namespace ns_BSDismember_lambda_96b1420a_operator_call {
uint64_t bhkNPCollisionObject_HasInstance(uint64_t);
uint64_t bhkNPCollisionObject_GetCollisionFilterInfo(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_39)(uint64_t, uint32_t);

uint32_t BSDismember_lambda_96b1420a_operator_call(uint64_t self, uint64_t apObject)
{
    uint32_t filter;
    if (!(apObject == 0)) {
        const uint64_t callResult171 = bhkNPCollisionObject_HasInstance(apObject);
        if (!(static_cast<uint8_t>(callResult171) == 0)) {
            bhkNPCollisionObject_GetCollisionFilterInfo(apObject, reinterpret_cast<uintptr_t>(&filter));
            const uint32_t value391 = filter;
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(apObject);
            filter = (value391 | (1u << 14));
            (*reinterpret_cast<const MemberCallback_39*>(value431 + 0x180))(apObject, (value391 | (1u << 14)));
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_96b1420a_operator_call

// @f4 0x1402b2760  shared/tempeffects/BSDismember.cpp:770
namespace ns_BSDismember_lambda_96b1420a_helper_func_cdecl {
struct bhkNPCollisionObject;

struct TargetVTable {
    char pad[0x180];
    void (*applyFlags)(bhkNPCollisionObject* obj, uint32_t flags);
};

struct bhkNPCollisionObject {
    TargetVTable* vtable;
};

extern "C" bool bhkNPCollisionObject_HasInstance(bhkNPCollisionObject* obj);
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* obj, uint32_t* out);

int BSDismember_lambda_96b1420a_helper_func_cdecl(bhkNPCollisionObject* obj) {
    if (!obj) return BSVisit::Continue;
    if (!bhkNPCollisionObject_HasInstance(obj)) return BSVisit::Continue;
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(obj, &flags);
    flags |= (1u << 14);
    obj->vtable->applyFlags(obj, flags);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_96b1420a_helper_func_cdecl

// @f4 0x1402b2c50  shared/tempeffects/BSDismember.cpp:1026
namespace ns_BSDismember_lambda_452de65a_operator_call {
namespace BSVisit
{
// src: PC_PDB_2019 (BSVisit::BSVisitControl)
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1
};
}

// fBS2HkScaleSC: the game-to-Havok length scale (the shared map names it only by address)
extern const float fBS2HkScaleSC_BSDismember;


// src: reasoned layout (one dismembered piece's saved state, 0x38 bytes: position, rotation as w x y z, velocities)
struct DismemberPieceState
{
    float fPosition[3];        // 0x00
    float fRotationW;          // 0x0c
    float fRotation[3];        // 0x10
    float fLinVel[3];          // 0x1c
    float fAngVel[3];          // 0x28
    unsigned short usPad34;    // 0x34
    bool bHasVelocity;         // 0x36
};

// src: reasoned layout (the object arena's blocks of 16 entries, then the next block)
struct DismemberPieceBlock
{
    DismemberPieceState kEntries[16];
    DismemberPieceState* pNext;
};

struct DismemberPieceIterator
{
    DismemberPieceState* pCurrent;
    DismemberPieceBlock* pBlock;

    DismemberPieceIterator& operator++()
    {
        ++pCurrent;
        if (pCurrent >= pBlock->kEntries + 16) {
            DismemberPieceState* pNext = pBlock->pNext;
            pBlock = reinterpret_cast<DismemberPieceBlock*>(pNext);
            if (pNext)
                pCurrent = pNext;
        }
        return *this;
    }
};

struct DismemberPieceArena
{
    uint64_t uiPad00;
    uint64_t uiPad08;
    DismemberPieceBlock* pBlock;   // 0x10
    uint64_t uiPad18;
    DismemberPieceState* pEnd;     // 0x20

    DismemberPieceState* end() const
    {
        DismemberPieceState* pResult = pEnd;
        if (pBlock && pResult >= pBlock->kEntries + 16) {
            DismemberPieceState* pNext = pBlock->pNext;
            if (pNext)
                pResult = pNext;
        }
        return pResult;
    }
};

// The functor BSDismember hands each piece's collision object to (captures by reference).
// src: PC_PDB_2019 (<lambda_452de65a62ce5b93e78b4dd5f0b60022>)
struct lambda_452de65a62ce5b93e78b4dd5f0b60022
{
    DismemberPieceIterator* pIter;
    bool* pbSet;
    DismemberPieceArena* pArena;

    // The lambda's operator(); its name cannot be spelled.
    BSVisit::BSVisitControl BSDismember_lambda_452de65a_operator_call(bhkNPCollisionObject* apColObj) const;
};

// src: PC_PDB_2019 0x1402b2c50
BSVisit::BSVisitControl lambda_452de65a62ce5b93e78b4dd5f0b60022::BSDismember_lambda_452de65a_operator_call(bhkNPCollisionObject* apColObj) const
{
    const DismemberPieceState* pState = pIter->pCurrent;
    hkQuaternionf bodyRot;
    bodyRot.m_vec(0) = pState->fRotation[0];
    bodyRot.m_vec(1) = pState->fRotation[1];
    bodyRot.m_vec(2) = pState->fRotation[2];
    bodyRot.m_vec(3) = pState->fRotationW;
    bodyRot.normalize();

    pState = pIter->pCurrent;
    hkVector4f bodyPos;
    bodyPos(0) = fBS2HkScaleSC_BSDismember * pState->fPosition[0];
    bodyPos(1) = fBS2HkScaleSC_BSDismember * pState->fPosition[1];
    bodyPos(2) = fBS2HkScaleSC_BSDismember * pState->fPosition[2];
    bodyPos(3) = 0.0f;
    hkTransformf transf;
    transf.setTranslation(bodyPos);
    transf.setRotation(bodyRot);
    apColObj->SetTransform(transf);

    hkVector4f linVel = hkVector4f::getZero();
    hkVector4f angVel = hkVector4f::getZero();
    pState = pIter->pCurrent;
    if (pState->bHasVelocity) {
        linVel(0) = fBS2HkScaleSC_BSDismember * pState->fLinVel[0];
        linVel(1) = fBS2HkScaleSC_BSDismember * pState->fLinVel[1];
        linVel(2) = fBS2HkScaleSC_BSDismember * pState->fLinVel[2];
        linVel(3) = 0.0f;
        pState = pIter->pCurrent;
        angVel(0) = fBS2HkScaleSC_BSDismember * pState->fAngVel[0];
        angVel(1) = fBS2HkScaleSC_BSDismember * pState->fAngVel[1];
        angVel(2) = fBS2HkScaleSC_BSDismember * pState->fAngVel[2];
        angVel(3) = 0.0f;
    }
    apColObj->SetVelocity(linVel, angVel);

    *pbSet = true;
    ++*pIter;
    // Stop once every piece has had its state applied.
    return pIter->pCurrent == pArena->end() ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace ns_BSDismember_lambda_452de65a_operator_call

// @f4 0x1402b2e40  shared/tempeffects/BSDismember.cpp:1065
namespace ns_FinalizeDismembermentForActor {

// src: reasoned; the reference object the handle lookup returns.
struct TESObjectREFR
{
    char unk00[0x20];
    HandleRefObject handleRef; // 0x20
};

// src: reasoned; one entry of the visited list, its visit virtual is at vtable +0x168.
struct NiAVObject
{
    virtual void unk000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk018();
    virtual void unk020();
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
    virtual void Visit(void* argument);   // 0x168
};

// src: reasoned; 16 visited entries per block, the next block follows them.
struct VisitedBlock
{
    NiAVObject* entries[16];      // 0x00
    VisitedBlock* next;        // 0x80
};

// src: reasoned; a block chain with a running cursor and the number of entries left to visit.
struct VisitedList
{
    VisitedBlock* firstBlock;  // 0x00
    char unk08[0x20];
    NiAVObject** cursor;          // 0x28
    uint32_t count;            // 0x30
};

// src: reasoned; the list of references to notify, its count at 0x30.
struct ReferenceList
{
    void* unk00;               // 0x00
    char unk08[0x08];
    void* unk10;               // 0x10
    char unk18[0x08];
    void* unk20;               // 0x20
    void* unk28;               // 0x28
    uint32_t count;            // 0x30
};

// src: reasoned; the object that owns both lists.
struct VisitOwner
{
    char unk00[0x38];
    VisitedList visited;       // 0x38
    ReferenceList references;  // 0x70
};

void BSTObjectArena_ForEach_lambda_e8687ea8(VisitedList* list, uint32_t** handle);
void ApplyCachedHavokPhysicsLoadData(TESObjectREFR* reference, ReferenceList* list);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, TESObjectREFR** reference);

void FinalizeDismembermentForActor(uint32_t* ahActor, VisitOwner* owner)
{
    if (owner == 0)
        return;

    uint32_t* visitHandle = ahActor;
    BSTObjectArena_ForEach_lambda_e8687ea8(reinterpret_cast<VisitedList*>(owner), &visitHandle);

    VisitedBlock* block = owner->visited.firstBlock;
    uint32_t remaining = owner->visited.count;
    NiAVObject** cursor = owner->visited.cursor;
    NiAVObject** blockEnd = block->entries + 16;
    while (remaining != 0) {
        NiAVObject* visited = *cursor;
        remaining--;
        visited->Visit(0);
        cursor++;
        if (cursor >= blockEnd) {
            block = block->next;
            if (block != 0) {
                cursor = block->entries;
                blockEnd = block->entries + 16;
            }
        }
    }

    if (owner->references.count != 0) {
        TESObjectREFR* reference = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahActor, &reference);
        TESObjectREFR* found = reference;
        if (found != 0) {
            ApplyCachedHavokPhysicsLoadData(found, &owner->references);
            HandleRefObject* object = &found->handleRef;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_FinalizeDismembermentForActor

// @f4 0x1402b2f60  shared/tempeffects/BSDismember.cpp:1069
namespace ns_BSDismember_lambda_e8687ea8_operator_call {

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct DetachObj
{
    void* m_pSceneGraph;   // 0x00
    bool m_bFlag;          // 0x08
};

class Lambda
{
public:
    unsigned int* m_pHandle;   // 0x00
    int operator()(DetachObj& aDetachObj) const;
};

extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(void* sceneGraph, void* lambda);
extern "C" void TaskQueueInterface_QueueBiped3DDetach(void* queue, const RefHandle* handle, void* obj, bool flag);
extern "C" void* TaskQueueInterface_pInstance;

int Lambda::operator()(DetachObj& aDetachObj) const
{
    {
        bool flag;
        memset(&flag, 0, sizeof(flag));
        BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(aDetachObj.m_pSceneGraph, &flag);
    }
    {
        RefHandle handle;
        handle.m_handle.m_handle = *m_pHandle;
        TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &handle, aDetachObj.m_pSceneGraph, aDetachObj.m_bFlag);
    }
    return 1;
}
}   // namespace ns_BSDismember_lambda_e8687ea8_operator_call

// @f4 0x1402b2fc0  shared/tempeffects/BSDismember.cpp:1091
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned int);
};

unsigned int BSDismember_lambda_ba99fd58_operator_call(void*, Arg1* apArg1)
{
	apArg1->V45(0);
	return 1;
}

// @f4 0x1402b2ff0  shared/tempeffects/BSDismember.cpp:1094


unsigned int BSDismember_lambda_ba99fd58_helper_func_cdecl(NiAVObject* apThis)
{
	apThis->SetAppCulled(0);
	return 1;
}

// @f4 0x1402b3020  shared/tempeffects/BSDismember.cpp:1072
namespace ns_BSDismember_lambda_a2c6cc6d_operator_call {
void* NiObjectNET_GetExtraData(void* object, const void* typeInfo);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(void* owner, uint32_t index);
extern uint8_t BSDismembermentExtraData_sTag;

int BSDismember_lambda_a2c6cc6d_operator_call(void* unused, void* apGeometry)
{
    void* owner = 0;
    if (apGeometry != 0) {
        owner = NiObjectNET_GetExtraData(apGeometry, &BSDismembermentExtraData_sTag);
        if (owner != 0) {
            for (uint32_t i = 0; i < 16; i++) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(owner, i);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_a2c6cc6d_operator_call

// @f4 0x1402b3090  shared/tempeffects/BSDismember.cpp:1072
struct ExtraKey;
extern ExtraKey BSDismembermentExtraData_sTag;

struct ExtraBlock;
ExtraBlock* NiObjectNET_GetExtraData(void* object, const ExtraKey* key);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(ExtraBlock* block, uint32_t slot);

// Resets all 16 slots of the object's extra block, if it has one.
uint32_t BSDismember_lambda_a2c6cc6d_helper_func_cdecl(void* object) {
    if (object) {
        ExtraBlock* block = NiObjectNET_GetExtraData(object, &BSDismembermentExtraData_sTag);
        if (block) {
            for (uint32_t i = 0; i < 16; ++i) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(block, i);
            }
        }
    }
    return 0;
}

// @f4 0x1402b3120  shared/tempeffects/BSDismember.cpp:1185
namespace ns_BSDismember_lambda_2c9595df_operator_call {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Object;
void FinalizeDismembermentForActor(uint32_t* key, Object* object);
void FinalizeDismembermentData_dtor(Object* object);

struct Object
{
    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

int BSDismember_lambda_2c9595df_operator_call(void* unused, uint32_t* key, Object* apFinalizeData)
{
    uint32_t copy = *key;
    FinalizeDismembermentForActor(&copy, apFinalizeData);
    if (apFinalizeData)
    {
        FinalizeDismembermentData_dtor(apFinalizeData);
        Object::operator delete(apFinalizeData);
    }
    return true;
}
}   // namespace ns_BSDismember_lambda_2c9595df_operator_call

// @f4 0x1402b31a0  shared/tempeffects/BSDismember.cpp:1210
namespace ns_BSDismember_lambda_c90618e4_operator_call {
uint64_t BSGraphics_Renderer_IsBufferWritePending(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

bool BSDismember_lambda_c90618e4_operator_call(uint64_t self, uint64_t apDismemberComputeData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apDismemberComputeData + 0x100);
    const uint64_t callResult1 = BSGraphics_Renderer_IsBufferWritePending(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(static_cast<uint8_t>(callResult1));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    return value6 == 0;
}
}   // namespace ns_BSDismember_lambda_c90618e4_operator_call

// @f4 0x1402b3200  shared/tempeffects/BSDismember.cpp:1308
namespace ns_BSDismember_lambda_ec2ceb63_operator_call {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* key);
extern "C" void* BSDismembermentLimbExtraData_sTag;

struct Cls {
    void** unk00;
    uint8_t* unk08;
};

struct Inner {
    uint8_t unk00[0x8c];
    uint32_t unk8c;
};

struct Found {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" int BSDismember_lambda_ec2ceb63_operator_call(Cls* self, void* apChild)
{
    void* found = NiObjectNET_GetExtraData(apChild, &BSDismembermentLimbExtraData_sTag);
    if (found != nullptr) {
        Inner* inner = reinterpret_cast<Inner*>(self->unk08);
        if (reinterpret_cast<Found*>(found)->unk18 == inner->unk8c) {
            void* newPtr = reinterpret_cast<NiObject*>(apChild)->IsNode();
            void** slot = self->unk00;
            void* oldPtr = *slot;
            if (oldPtr != newPtr) {
                if (newPtr != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted*>(newPtr)->refCount);
                }
                *slot = newPtr;
                if (oldPtr != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(oldPtr)->refCount) == 0) {
                        void** vtbl2 = *reinterpret_cast<void***>(oldPtr);
                        reinterpret_cast<void(*)(void*)>(vtbl2[1])(oldPtr);
                    }
                }
            }
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_ec2ceb63_operator_call

// @f4 0x1402b3290  shared/tempeffects/BSDismember.cpp:1401
namespace ns_BSDismember_lambda_1d4dc538_operator_call {
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* self);
extern "C" void BSDismember_DismemberCSData_DeleteBuffers(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x1f0];
    void* unk_1f0;
};

extern "C" int BSDismember_lambda_1d4dc538_operator_call(void* self, Cls* apDismemberComputeData)
{
    BSDismember_DismemberCSData_ClearBuffers(apDismemberComputeData);
    BSDismember_DismemberCSData_DeleteBuffers(apDismemberComputeData);

    void* p = apDismemberComputeData->unk_1f0;
    if (p != nullptr) {
        apDismemberComputeData->unk_1f0 = nullptr;
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(p) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(p);
        }
    }

    void* q = apDismemberComputeData->unk_1f0;
    if (q != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(q) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(q);
        }
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apDismemberComputeData, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_1d4dc538_operator_call

// @f4 0x1402b3360  shared/tempeffects/BSDismember.cpp:1432
namespace ns_BSDismember_lambda_c4d368fb_operator_call {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item;
struct Inner
{
    void* cap;
};
extern "C" int BSDismember_lambda_b5afb8ab_operator_call(Inner* self, Item** apItem);
struct ItemArray
{
    uint8_t pad[0x10];
    Item** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry
{
    uint8_t pad[0x140];
    ItemArray* skin;
};
struct Outer
{
    void* cap;
};
int BSDismember_lambda_c4d368fb_operator_call(Outer* self, Geometry* apGeoemtry)
{
    ItemArray* skin = apGeoemtry->skin;
    if (skin) {
        Inner fn = { self->cap };
        Item** it = skin->count == 0 ? 0 : skin->data;
        Item** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (BSDismember_lambda_b5afb8ab_operator_call(&fn, it) != 1)
                break;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_c4d368fb_operator_call

// @f4 0x1402b33f0  shared/tempeffects/BSDismember.cpp:1449
namespace ns_BSDismember_lambda_ecf340cc_operator_call {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item;
struct Inner
{
    void* cap;
};
extern "C" int BSDismember_lambda_da660c44_operator_call(Inner* self, Item** apItem);
struct ItemArray
{
    uint8_t pad[0x10];
    Item** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry
{
    uint8_t pad[0x140];
    ItemArray* skin;
};
struct Outer
{
    void* cap;
};
int BSDismember_lambda_ecf340cc_operator_call(Outer* self, Geometry* apGeoemtry)
{
    ItemArray* skin = apGeoemtry->skin;
    if (skin) {
        Inner fn = { self->cap };
        Item** it = skin->count == 0 ? 0 : skin->data;
        Item** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (BSDismember_lambda_da660c44_operator_call(&fn, it) != 1)
                break;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_ecf340cc_operator_call

// @f4 0x1402b3490  shared/tempeffects/BSDismember.cpp:1486
namespace ns_BSDismember_lambda_d62e5c9d_operator_call {
struct SceneObject;
struct SceneAttachment;
struct AttachmentEntry;
struct AttachmentValue;
struct ObjectUpdate;

struct AttachmentList
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    AttachmentEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};


extern FixedString BSDismember_BSShaderDismembermentExtraData_sTag;

AttachmentList* NiObjectNET_GetExtraData(SceneObject* object, const FixedString& name);
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(AttachmentList* list, uint32_t index, AttachmentValue* value);
void BSDismember_AttachSkinPart(SceneObject* object, ObjectUpdate* update);

struct ObjectAttachmentVisitor
{
    AttachmentValue* const* value;
    ObjectUpdate* const* update;

    uint32_t BSDismember_lambda_d62e5c9d_operator_call(SceneObject* object) const;
};

uint32_t ObjectAttachmentVisitor::BSDismember_lambda_d62e5c9d_operator_call(SceneObject* apGeoemtry) const
{
    AttachmentList* attachments = NiObjectNET_GetExtraData(apGeoemtry, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (attachments && attachments->count > 0)
    {
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(attachments, 0, *value);
    }

    BSDismember_AttachSkinPart(apGeoemtry, *update);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_d62e5c9d_operator_call

// @f4 0x1402b3510  shared/tempeffects/BSDismember.cpp:1498
namespace ns_BSDismember_lambda_4d6011ae_operator_call {
// One geometry of a dismemberment pass together with the skin part it belongs to.
// src: reasoned
struct DismemberGeometryPair {
    void* geometry;  // 0
    void* skinPart;  // 8
};

// BSDismember::BSShaderDismembermentExtraData: the hit blades of a severed shape.
// src: PDB 1.10.155
struct BSShaderDismembermentExtraData : NiExtraData {
    void* kHitData;             // 0x18, heap block
    uint32_t kHitDataCapacity;  // 0x20
    uint32_t pad24;             // 0x24
    uint32_t kHitDataSize;      // 0x28
    bool bSeveredLimb;          // 0x2C
};

extern const unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* NiObjectNET_GetExtraData(void* object, const void* tag);
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(void* extraData, uint32_t index, void* bone);
void BSDismember_AttachSkinPart(void* geometry, void* skinPart);

int BSDismember_lambda_4d6011ae_operator_call(DismemberGeometryPair* pair, void* apGeoemtry)
{
    BSShaderDismembermentExtraData* extraData =
        (BSShaderDismembermentExtraData*)NiObjectNET_GetExtraData(apGeoemtry, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (extraData != nullptr && extraData->kHitDataSize > 0)
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(extraData, 0, *(void**)pair->geometry);
    BSDismember_AttachSkinPart(apGeoemtry, *(void**)pair->skinPart);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_4d6011ae_operator_call

// @f4 0x1402b3580  shared/tempeffects/BSDismember.cpp:1437
namespace ns_BSDismember_lambda_b5afb8ab_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* m0;
    int BSDismember_lambda_b5afb8ab_operator_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_dtor(void*);

int Object2::BSDismember_lambda_b5afb8ab_operator_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor_char(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_2(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_b5afb8ab_operator_call

// @f4 0x1402b36f0  shared/tempeffects/BSDismember.cpp:1454
namespace ns_BSDismember_lambda_da660c44_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* m0;
    int BSDismember_lambda_da660c44_operator_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_dtor(void*);

int Object2::BSDismember_lambda_da660c44_operator_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor_char(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        BSTBTreePolicy_InsertEntry_BSFixedString_BSDismember_BoneMapEntry_PreviousValueInvokedDetect(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_2(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_da660c44_operator_call

// @f4 0x1402b3870  shared/tempeffects/BSDismember.cpp:1552
namespace ns_BSDismember_lambda_1047db3c_operator_call {
extern unsigned char BSFlattenedBoneTree_ms_RTTI[];
void BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(__int64, __int64);
unsigned char Actor_IsSkinnedToLimb(__int64, __int64, int);

struct FilterFlag
{
    uint8_t value;
};

int BSDismember_lambda_1047db3c_operator_call(__int64 arg1, __int64 pobj)
{
    __int64 vtable;
    __int64 target;
    __int64 self;
    __int64 objVtable;
    __int64 obj;
    __int64 virtualResult;
    __int64 tagAddress;
    __int64 field10;
    __int64 targetCopy;
    __int64 limbNode;
    __int64 field8;
    unsigned int limbIndex;
    __int64 actor;
    unsigned char skinned;
    __int64 flagAddress;
    __int64 targetForCall;
    FilterFlag flag;
    unsigned int result;

    vtable = *(__int64*)arg1;
    target = pobj;
    self = arg1;
    if (pobj != *(__int64*)(vtable + 80)) {
        if (pobj != 0) {
            objVtable = *(__int64*)pobj;
            obj = pobj;
            virtualResult = ((__int64 (*)(__int64))(*(__int64*)(objVtable + 16)))(obj);
            tagAddress = (__int64)BSFlattenedBoneTree_ms_RTTI;
            if (virtualResult == tagAddress) goto done;
        }
        field10 = *(__int64*)(self + 16);
        targetCopy = target;
        limbNode = *(__int64*)field10;
        field8 = *(__int64*)(self + 8);
        limbIndex = *(unsigned char*)(limbNode + 288);
        actor = *(__int64*)field8;
        skinned = (unsigned char)Actor_IsSkinnedToLimb(actor, targetCopy, (int)limbIndex);
        if (skinned != 0) {
            flagAddress = (__int64)&flag;
            targetForCall = target;
            flag = FilterFlag();
            BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(targetForCall, flagAddress);
        }
    }
done:
    result = 1;
    return (int)result;
}
}   // namespace ns_BSDismember_lambda_1047db3c_operator_call

// @f4 0x1402b3900  shared/tempeffects/BSDismember.cpp:1580
namespace ns_BSDismember_lambda_0f436a40_operator_call {
struct Frame {
    __int64 pad0[3]; // +0x0
    volatile int count; // +0x18
};
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

void BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_PreviousValueInvokedDetect(__int64, __int64, __int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 BSTObjectArenaScrapAlloc_Allocate(__int64, int);

int BSDismember_lambda_0f436a40_operator_call(__int64 self, __int64 apColObj)
{
    Frame lframe;
    __int64 v_lh3;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 allocate;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    int v_lh1;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    __int64 v1048;
    __int64 allocate2;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int count2;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1096;
    char v_lh0;
    __int64 t2;
    int t4;
    __int64 t22;
    int t24;
    __int64 t26;
    int t28;
    __int64 t32;
    int t34;
    v_lh3 = (__int64)((__int64)(apColObj));
    if ((__int64)(apColObj) != (__int64)0) {
        t2 = (__int64)((__int64)&*(int*)((char*)((__int64)(apColObj)) + 8));
        t4 = (int)_InterlockedIncrement((long*)(t2));
    }
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1005 = (unsigned int)((unsigned int)0);
    if ((__int64)*(__int64*)((char*)(v1004) + 16) == v1005) {
        v1006 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)(*(__int64*)((char*)(v1006) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1007);
        } else {
            v1008 = (unsigned int)((int)128);
            v1009 = (__int64)(v1004);
            allocate = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1009), (int)((int)(v1008)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1006 = (__int64)(allocate);
        }
        *(int*)((char*)(v1006) + 104) = (int)((unsigned int)(v1005));
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1006);
        *(__int64*)((char*)(v1006) + 48) = (__int64)(v1005);
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
    v1024 = (__int64)((__int64)&v_lh0);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1024);
    v1025 = (__int64)((__int64)&lframe + (__int64)16);
    v1026 = (__int64)((__int64)&lframe);
    v1027 = (__int64)((__int64)&v_lh3);
    v1028 = (__int64)((__int64)&v_lh1);
    v1029 = (__int64)((__int64)&v_lh3);
    v1030 = (__int64)(v1023);
    v1031 = (__int64)(v1004);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1005);
    v_lh1 = (int)((unsigned int)(v1005));
    *(int*)((char*)((__int64)&lframe) + 24) = (int)((int)1);
    BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_PreviousValueInvokedDetect((__int64)(v1031), (__int64)(v1030), (__int64)(v1028), (__int64)(v1026), (__int64)(v1029), (__int64)(v1027), (__int64)(v1025), (unsigned char)((unsigned char)(v1005)));
    if (v_lh1 != (int)((unsigned int)(v1005))) {
        v1045 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1045 != (__int64)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1045) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1046);
        } else {
            v1047 = (unsigned int)((int)128);
            v1048 = (__int64)(v1004);
            allocate2 = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1048), (int)((int)(v1047)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1045 = (__int64)(allocate2);
        }
        *(int*)((char*)(v1045) + 104) = (int)((int)1);
        *(__int64*)((char*)(v1045) + 48) = (__int64)(v1023);
        v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        *(__int64*)((char*)(v1045)) = (__int64)(v1062);
        v1063 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        if (v1063 != (__int64)0) {
            t22 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t24 = (int)_InterlockedIncrement((long*)(t22));
        }
        *(__int64*)((char*)(v1045)) = (__int64)(v1063);
        v1064 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
        *(__int64*)((char*)(v1045) + 56) = (__int64)(v1064);
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1045);
    }
    count2 = (unsigned int)(lframe.count);
    v1066 = (((__int64*)&lframe)[0]);
    *(int*)((char*)(v1004) + 8) += (int)(count2);
    if (v1066 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1067 = (__int64)(*(__int64*)((char*)(v1066)));
            ((NiRefObject*)(v1066))->s1();
        }
    }
    v1081 = (__int64)(v_lh3);
    if (v1081 != (__int64)0) {
        t32 = (__int64)((__int64)&*(int*)((char*)(v1081) + 8));
        t34 = (int)_InterlockedDecrement((long*)(t32));
        if (t34 == (int)0) {
            v1082 = (__int64)(*(__int64*)((char*)(v1081)));
            ((vc1*)(v1081))->s1();
        }
    }
    v1096 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1096));
}
}   // namespace ns_BSDismember_lambda_0f436a40_operator_call

// @f4 0x1402b3a70  shared/tempeffects/BSDismember.cpp:1560
namespace ns_BSDismember_lambda_e74b430e_operator_call {
struct Context;
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Part* part;
};

// Handles the owner's part, if any; continues with 0.
int BSDismember_lambda_e74b430e_operator_call(Context* context, Owner* apGeometry)
{
    if (apGeometry->part)
        BSSkin_Instance_MakeBonesReal(apGeometry->part);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_e74b430e_operator_call

// @f4 0x1402b3aa0  shared/tempeffects/BSDismember.cpp:1560
namespace ns_BSDismember_lambda_e74b430e_helper_func_cdecl {
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct BSGeometry {
    char unknown000[0x140];
    Part* spSkinInstance;

    int BSDismember_lambda_e74b430e_helper_func_cdecl();
};

// Handles the part, if any.
int BSGeometry::BSDismember_lambda_e74b430e_helper_func_cdecl()
{
    if (spSkinInstance)
        BSSkin_Instance_MakeBonesReal(spSkinInstance);
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_e74b430e_helper_func_cdecl

// @f4 0x1402b3d10  shared/tempeffects/BSDismember.cpp:1723
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BSDismember_lambda_566f5ad3_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal =
      _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

struct NamedSceneObject {
  char objectData[0x10];
  BSFixedString name;
};
struct ObjectReference {
  char formData[0x50];
  NamedSceneObject *object;
};
struct TransformEntry {
  char boundData[0x10];
  NiTransform transform;
};
struct TransformTable {
  char header[0x10];
  TransformEntry *entries;
};
namespace BSSkin {
struct Instance {
  char header[0x40];
  TransformTable *table;
  char state[0x18];
  NiTransform basis;
};
} // namespace BSSkin
struct BSGeometry {
  char geometryData[0x140];
  BSSkin::Instance *skinInstance;
};
struct TransformQuery {
  ObjectReference *target;
  NiTransform *result;
  bool *adjusted;
};
extern unsigned BSDismember_FindSkinnedBoneIndex(BSSkin::Instance *, const BSFixedString &);

unsigned BSDismember_lambda_566f5ad3_operator_call(const TransformQuery &query,
                       BSGeometry *const &arShape) {
  BSSkin::Instance *skin = arShape->skinInstance;
  const unsigned index = BSDismember_FindSkinnedBoneIndex(skin, query.target->object->name);
  if (index != ~0u) {
    *query.result = skin->table->entries[index].transform;
    NiTransform pivotoffset;
    {
      NiTransform invpivotoffset;
      invpivotoffset.m_fScale = 1.f;
      pivotoffset = skin->basis;
      if (!pivotoffset.IsIdentity()) {
        InvertTransform(invpivotoffset, TransposePairs::Load(pivotoffset));
        *query.result = *query.result * invpivotoffset;
        *query.adjusted = true;
        return BSContainer::Stop;
      }
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_566f5ad3_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1402b4090  shared/tempeffects/BSDismember.cpp:1932
namespace ns_BSDismember_lambda_9eb2dc37_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    uint8_t pad8[0x8];
    Object3* m10;
    void* m18;
    void* m20;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    uint8_t pad0[0x40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > m40;
    uint8_t pad44[0xc];
    Object5* m50;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0x4];
    unsigned char m10;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

struct StackObj28
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

extern float real_7f7fffff;
extern "C" void* BSDismember_GetReferencePoseForBone_Actor(void*, void*, void*);
extern "C" void* BSTArray_ForEach_lambda_49bfad98(void*, void*);

int BSDismember_lambda_9eb2dc37_operator_call(Object* apArg1, Object4* apArg2)
{
    StackObj28 tmp;
    void* tmp2;
    float tmp3;
    unsigned char tmp4;
    tmp.m0 = apArg1->m10;
    tmp3 = real_7f7fffff;
    tmp.m8 = &tmp2;
    void* value = apArg1->m18;
    tmp.m10 = apArg1->m20;
    tmp2 = apArg2;
    tmp.m18 = &tmp3;
    tmp.m20 = &tmp4;
    tmp4 = 0;
    BSTArray_ForEach_lambda_49bfad98(value, &tmp);
    apArg1->m0->m0 = tmp4;
    if (apArg1->m0->m0 != 0)
    {
        if (apArg1->m10->m50 != (void*)apArg2)
        {
            Object3* value6 = apArg1->m10;
            Object5* value7 = apArg1->m10->m50;
            if (apArg2 != 0)
            {
                void* value4 = apArg1->m10;
                void* value5 = apArg1->m10->m50;
                _InterlockedIncrement((long*)&apArg2->m8);
                value6 = (Object3*)value4;
                value7 = (Object5*)value5;
            }
            value6->m50 = (Object5*)apArg2;
            if (value7 != 0)
            {
                if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
                {
                    value7->DeleteThis();
                }
            }
        }
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorHandle = apArg1->m10->m40;
        NiPointer<TESObjectREFR> spactorhandle;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorHandle, spactorhandle);
        BSDismember_GetReferencePoseForBone_Actor((spactorhandle->cFormType == 0x41 ? spactorhandle.m_pObject : 0), &apArg1->m10->m50->m10, apArg1->m10);
        BSHandleRefObject* sub = spactorhandle.m_pObject;
        sub->DecRefCount();
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_9eb2dc37_operator_call

// @f4 0x1402b4a20  shared/tempeffects/BSDismember.cpp:2209
namespace ns_BSDismember_lambda_18a1f8d4_operator_call {
extern "C" unsigned char BSGraphics_gRenderer[];

extern "C" void BSGraphics_Renderer_ReadBackStructuredBuffer(void* __restrict a, void* b, void* c, uint32_t d, uint32_t e);
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* __restrict p);
extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* p, uint32_t a);
extern "C" void BSGeometrySegmentData_DisableSegment(void* p, uint32_t a, uint32_t b, bool c);

int BSDismember_lambda_18a1f8d4_operator_call(uint64_t* __restrict self, intptr_t apDismemberComputeData)
{
    int ret_p2;
    uint32_t n;
    BSGraphics_Renderer_ReadBackStructuredBuffer(BSGraphics_gRenderer, *(void**)(apDismemberComputeData + 0x100), (void*)(0x60 + apDismemberComputeData), 0x70, 1u);
    *(uint32_t*)(apDismemberComputeData + 0xf8) = *(uint32_t*)(apDismemberComputeData + 0xc0);
    BSDismember_DismemberCSData_ClearBuffers((void*)apDismemberComputeData);
    int32_t v = *(uint32_t*)(0x9c + apDismemberComputeData);
    if (v != 255)
        *(uint32_t*)*self = v;
    void* p = *(void**)(apDismemberComputeData + 0x1f0);
    void* geom;
    geom = ((void* (*)(void*))(*(void***)p)[0x1d8 / 8])(p);

    auto t1 = *(1 + self);
    n = BSGeometrySegmentData_GetSubSegmentCount(geom, *(uint32_t*)(t1 + 0x94));
    if (n != 0) {
        uint32_t i = 0;
        uint32_t mask = 1;
        for (; i < n; ++i) {
            if (*(uint32_t*)(apDismemberComputeData + 0x98) & mask)
                BSGeometrySegmentData_DisableSegment(geom, *(uint32_t*)(*(self + 1u) + 0x94), i, false);
            mask = (mask << 1) | (mask >> 31);
        }
    } else if (*(uint32_t*)(apDismemberComputeData + 0x98) > 0) {
        BSGeometrySegmentData_DisableSegment(geom, *(uint32_t*)(*(1 + self) + 0x94), 0xff, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_18a1f8d4_operator_call

// @f4 0x1402b6f20  shared/tempeffects/BSDismember.cpp:2713
namespace ns_BSDismember_lambda_ee2718ad_operator_call {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  void set(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  void assign(const Point &p) { set(p.x, p.y, p.z); }
};

struct Row {
  float x, y, z, w;
  void assign(const Row &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    w = r.w;
  }
};
struct __declspec(align(16)) Transform {
  Row rotation[3];
  Point translate;
  float scale;
  Transform() : scale(1.0f) {}
  void assign(const Transform &t) {
    rotation[0].assign(t.rotation[0]);
    rotation[1].assign(t.rotation[1]);
    rotation[2].assign(t.rotation[2]);
    translate.assign(t.translate);
    scale = t.scale;
  }
};

struct ShaderProperty {
  char propertyState[0x30];
  unsigned __int64 flags;
};
struct Geometry;
struct GeometryMethods {
  void *baseMethods[45];
  void (*setState)(Geometry *, unsigned);
  void *geometryMethods[13];
  void *(*getData)(Geometry *);
};
struct Geometry {
  GeometryMethods *methods;
  char sceneState[0x130];
  ShaderProperty *shader;
};
struct AlignedPoint {
  float x, y, z, w;
  operator Point() const { return Point(x, y, z); }
};
struct Entry {
  Geometry *geometry;
  Transform first, second;
  AlignedPoint start, end;
  bool active;
};
struct SceneState {
  char sceneData[0x8440];
  Point start;
  float unused;
  Point end;
};
struct Settings {
  char data[0x84];
  float nearValue, farValue;
};
struct Context {
  Point *location;
  SceneState *scene;
  Point *dimensions;
  Settings *settings;
  void **material;
  void **destination;
};
struct Instance {
  Transform first, second;
  Point start, location, end, sceneStart, sceneEnd;
  void *material;
  float radius, nearValue, farValue;
  bool enabled;
};
struct Visitor {
  Instance *instance;
  bool *active;
  Settings *settings;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(Geometry *, Visitor *);
extern void BSGeometrySegmentData_EnableAllSegments(void *);
extern void BSDismember_AttachSkinPart(Geometry *, void *);
int BSDismember_lambda_ee2718ad_operator_call(Context *context, Entry *spdata) {
  Geometry *geometry = spdata->geometry;
  unsigned __int64 flags = geometry->shader->flags;
  if ((flags & (1ULL << 47)) > 0 || (flags & (1ULL << 40)) > 0) {
    Instance hitdata;
    hitdata.start = spdata->start;
    hitdata.location =
        Point(context->location->x, context->location->y, context->location->z);
    hitdata.end = Point(spdata->end.x, spdata->end.y, spdata->end.z);
    hitdata.sceneStart =
        Point(context->scene->start.x, context->scene->start.y,
              context->scene->start.z);
    hitdata.sceneEnd = Point(context->scene->end.x, context->scene->end.y,
                              context->scene->end.z);
    hitdata.radius = (context->dimensions->y + context->dimensions->z) * 0.5f;
    hitdata.nearValue = context->settings->nearValue;
    hitdata.material = *context->material;
    hitdata.farValue = context->settings->farValue;
    hitdata.first.assign(spdata->first);
    hitdata.second.assign(spdata->second);
    hitdata.enabled = true;
    bool active = spdata->active;
    if (spdata->geometry) {
      Visitor visitor = {&hitdata, &active, context->settings};
      BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(spdata->geometry, &visitor);
    }
  }
  spdata->geometry->methods->setState(spdata->geometry, 0);
  BSGeometrySegmentData_EnableAllSegments(spdata->geometry->methods->getData(spdata->geometry));
  BSDismember_AttachSkinPart(spdata->geometry, *context->destination);
  return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_ee2718ad_operator_call

// @f4 0x1402b7380  shared/tempeffects/BSDismember.cpp:2773
namespace ns_BSDismember_lambda_5a24c1c7_operator_call {
// BSDismember_lambda_5a24c1c7_operator_call: 351 bytes.
// src: PC_PDB_2019 0x1402b7380
// Original source file: Shared/TempEffects/BSDismember.cpp
// A collision-object filter: rejects effects of the wrong kind or with a different
// geometry match, clears the flag on a flagged link, and disables the segments
// that the geometry segment data reports as enabled.

struct Form
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual Form* getLinked();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void setFlag(bool enable);
    virtual void unk170();
    virtual int getKind();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual Form* getTarget();

    uint8_t unk08Pad[0x38];
    Form* match;
    Form* link;
    uint8_t unk50Pad[0xB8];
    uint8_t flag;
};

struct Source
{
    uint8_t unk00[0x94];
    int32_t id;
};

struct Context
{
    Form** form;
    Source* source;
    uint32_t* skipIndex;
};

struct Ref
{
    Form* object;
};

uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* target, int32_t id);
bool BSGeometrySegmentData_GetSegmentEnabled(void* target, int32_t id, uint32_t index);
void BSGeometrySegmentData_DisableSegment(void* target, int32_t id, uint32_t index, uint32_t flags);
void BSGeometrySegmentData_UpdateDrawData(void* target);

int BSDismember_lambda_5a24c1c7_operator_call(Context* context, Ref* aspTempEffect)
{
    if (aspTempEffect->object->getKind() != 3)
        return BSContainer::Continue;

    if (aspTempEffect->object->match != *context->form)
        return BSContainer::Continue;

    Form* node = aspTempEffect->object->link;
    if (node->flag & 1)
    {
        (*context->form)->setFlag(true);
        return BSContainer::Continue;
    }

    if (Form* child = node->getLinked())
    {
        void* first = child->getTarget();
        void* second = (*context->form)->getTarget();
        uint32_t count = BSGeometrySegmentData_GetSubSegmentCount(first, context->source->id);

        if (count != 0)
        {
            for (uint32_t i = 0; i < count; ++i)
            {
                if (*context->skipIndex == i || !BSGeometrySegmentData_GetSegmentEnabled(first, context->source->id, i))
                    BSGeometrySegmentData_DisableSegment(second, context->source->id, i, 0);
            }
        }
        else
        {
            if (!BSGeometrySegmentData_GetSegmentEnabled(first, context->source->id, 0xff))
                BSGeometrySegmentData_DisableSegment(second, context->source->id, 0xff, 0);
        }

        BSGeometrySegmentData_UpdateDrawData(second);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_5a24c1c7_operator_call

// @f4 0x1402b7500  shared/tempeffects/BSDismember.cpp:3016
struct Vector3f // src: reasoned
{
    float x;
    float y;
    float z;
};

struct TransformBlock // src: reasoned
{
    uint32_t flags;
    Vector3f vec;

    void CopyFrom( const TransformBlock& rhs )
    {
        float    z = rhs.vec.z;
        float    y = rhs.vec.y;
        float    x = rhs.vec.x;
        uint32_t f = rhs.flags;
        flags      = f;
        vec.x      = x;
        vec.y      = y;
        vec.z      = z;
    }
};

struct SourceData // src: reasoned
{
    uint64_t       header[6];   // 0x00..0x2F
    TransformBlock block30;     // 0x30..0x3F
    TransformBlock block40;     // 0x40..0x4F
    uint32_t       value50;     // 0x50
    Vector3f       vec54;       // 0x54..0x5F
    uint32_t       word60;      // 0x60
    uint32_t       word64;      // 0x64
    uint32_t       word68;      // 0x68
    uint32_t       word6C;      // 0x6C
    uint64_t       extra[18];   // 0x70..0xFF
    void*          guardPtr100; // 0x100
};

struct TargetVftable // src: reasoned
{
    void*       slots[46];
    SourceData* ( *GetData )( void* self, void* outArg );
};

struct TargetObj // src: reasoned
{
    TargetVftable* vftable;
};

struct TargetContainer // src: reasoned
{
    TargetObj* obj;
};

struct TargetHolder // src: reasoned
{
    TargetContainer* container;
};

uint32_t CopySourceData( TargetHolder* holder, SourceData* dst ) // src: reasoned
{
    if ( dst->guardPtr100 == nullptr )
    {
        SourceData* src = holder->container->obj->vftable->GetData(
            holder->container->obj, &dst->header[2] );
        if ( src != nullptr )
        {
            dst->block30.CopyFrom( src->block30 );
            dst->block40.CopyFrom( src->block40 );
            uint32_t value502 = src->value50;
            float    x54 = src->vec54.x;
            float    y58 = src->vec54.y;
            float    z5c = src->vec54.z;
            dst->value50 = value502;
            dst->vec54.x = x54;
            dst->vec54.y = y58;
            dst->vec54.z = z5c;
            dst->word60  = src->word60;
            dst->word64  = src->word64;
            dst->word68  = src->word68;
            dst->word6C  = src->word6C;
        }
    }
    return 0;
}

// @f4 0x1402b75d0  shared/tempeffects/BSDismember.cpp:3057
namespace ns_BSDismember_lambda_ff083842_operator_call {
extern "C" void* FixedStrings_strLimbNodeName;
extern "C" void BSGeometrySegmentData_DisableAllSegments(void* self);

extern "C" int BSDismember_lambda_ff083842_operator_call(void* self, void* apObject)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apObject) + 0x10) == FixedStrings_strLimbNodeName) {
        return BSVisit::SkipChildren;
    }
    void** vtable = *reinterpret_cast<void***>(apObject);
    void* r = reinterpret_cast<void*(*)(void*)>(vtable[0x40 / 8])(apObject);
    if (r != nullptr) {
        void** vt2 = *reinterpret_cast<void***>(r);
        void* r2 = reinterpret_cast<void*(*)(void*)>(vt2[0x1d8 / 8])(r);
        if (r2 != nullptr) {
            BSGeometrySegmentData_DisableAllSegments(r2);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_ff083842_operator_call

// @f4 0x1402b7620  shared/tempeffects/BSDismember.cpp:3074
namespace ns_BSDismember_lambda_ff083842_helper_func_cdecl {
// BSDismember_lambda_ff083842_helper_func_cdecl: returns 2 when the object's name is the special name; otherwise refreshes the
// geometry of its 3D (slot 8, then slot 59) and returns 0.

struct GeometryData;

void BSGeometrySegmentData_DisableAllSegments(GeometryData* a_geometry);

class BSGeometry
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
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
    virtual void UpdatePropertyControllers();
    virtual GeometryData* GetGeometry();
};

extern void* FixedStrings_strLimbNodeName;

class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* Get3D();

    unsigned int BSDismember_lambda_ff083842_helper_func_cdecl();

    unsigned char pad08[0x8];
    void* m_kName;
};

unsigned int NiAVObject::BSDismember_lambda_ff083842_helper_func_cdecl()
{
    if (m_kName == FixedStrings_strLimbNodeName) {
        return BSVisit::SkipChildren;
    }
    BSGeometry* loaded = Get3D();
    if (loaded) {
        GeometryData* geometry = loaded->GetGeometry();
        if (geometry) {
            BSGeometrySegmentData_DisableAllSegments(geometry);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_ff083842_helper_func_cdecl

// @f4 0x1402b7690  shared/tempeffects/BSDismember.cpp:3086
namespace ns_BSDismember_lambda_39606f33_operator_call {
uint64_t bhkNPCollisionObject_AccessBody(uint64_t);

uint32_t BSDismember_lambda_39606f33_operator_call(uint64_t self, uint64_t apColObj)
{
    if (!(apColObj == 0)) {
        const uint64_t callResult1 = bhkNPCollisionObject_AccessBody(apColObj);
        if (!(callResult1 == 0)) {
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x44);
            if (!((value2 & 0x1f00) != 0x100)) {
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
                const uint16_t value4 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x46);
                *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(value4);
                *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
                return BSVisit::Continue;
            }
            *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
            return BSVisit::Continue;
        }
        return BSVisit::Continue;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_39606f33_operator_call

// @f4 0x1402b76f0  shared/tempeffects/BSDismember.cpp:3100
namespace ns_BSDismember_lambda_8108fa60_operator_call {
extern "C" void* bhkNPCollisionObject_AccessBody(void* self);

struct BSDismember_lambda_8108fa60_operator_call_Struct {
    uint32_t* unk00;
};

extern "C" int32_t BSDismember_lambda_8108fa60_operator_call(BSDismember_lambda_8108fa60_operator_call_Struct* self, void* apColObj)
{
    if (apColObj != nullptr) {
        void* result = bhkNPCollisionObject_AccessBody(apColObj);
        if (result != nullptr) {
            uint32_t* ptr = self->unk00;
            uint16_t value = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(result) + 0x46);
            if (value != *ptr) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x40) &= 0xEFFFFFFF;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_8108fa60_operator_call

// @f4 0x1402b7750  shared/tempeffects/BSDismember.cpp:3259
namespace ns_BSDismember_lambda_10018551_operator_call {
struct Candidate {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t kind;
};

struct Filter {
    uint32_t* wanted;
    uint32_t* source;
};

extern void* BSDismembermentLimbExtraData_sTag;
extern void* TaskQueueInterface_pInstance;
Candidate* NiObjectNET_GetExtraData(void* object, void* type);
void TaskQueueInterface_QueueBiped3DDetach(void* manager, uint32_t* id, void* object, uint32_t flag);

int32_t BSDismember_lambda_10018551_operator_call(Filter* self, void* object)
{
    if (object) {
        Candidate* c = NiObjectNET_GetExtraData(object, &BSDismembermentLimbExtraData_sTag);
        if (c) {
            uint32_t wanted = *self->wanted;
            if (c->id == wanted || wanted == (uint32_t)-1) {
                switch (c->kind) {
                case 1:
                case 3: {
                    uint32_t id = *self->source;
                    TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &id, object, 0);
                    break;
                }
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSDismember_lambda_10018551_operator_call

// @f4 0x1402b7830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismember_lambda_4d194935_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismember_lambda_4d194935_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismember_lambda_4d194935_operator_call

// @f4 0x1402b78b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDismember_lambda_10cd3c53_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSDismember_lambda_10cd3c53_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSDismember_lambda_10cd3c53_operator_call

// @f4 0x1402b7940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_92956685_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDismember_lambda_92956685_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSDismember_lambda_92956685_operator_call

// @f4 0x1402b7990  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDismember_lambda_92956685_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1402b7a10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_8bb543cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSDismember_lambda_8bb543cd_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDismember_lambda_8bb543cd_operator_call

// @f4 0x1402b7a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDismember_lambda_8bb543cd_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSDismember_lambda_8bb543cd_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDismember_lambda_8bb543cd_helper_func_cdecl

// @f4 0x1402b7ae0  game/ai/AIProcess.h:1441
namespace ns_BSDismember_lambda_8aad6262_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_8aad6262_operator_call

// @f4 0x1402b7b20  game/ai/AIProcess.h:1453
namespace ns_BSDismember_lambda_d97c9039_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BSDismember_lambda_d97c9039_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_d97c9039_operator_call

// @f4 0x1402b7b40  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_fef31736_operator_call {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* BSDismember_BSShaderDismembermentExtraData_ctor_bool(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* BSDismember_lambda_fef31736_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismember_BSShaderDismembermentExtraData_ctor_bool(storage, 0);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_fef31736_operator_call

// @f4 0x1402b7ba0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_fef31736_helper_func_cdecl {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* BSDismember_BSShaderDismembermentExtraData_ctor_bool(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* BSDismember_lambda_fef31736_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismember_BSShaderDismembermentExtraData_ctor_bool(storage, 0);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_fef31736_helper_func_cdecl

// @f4 0x1402b7c10  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_d2df51ce_operator_call {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* BSDismember_lambda_d2df51ce_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismembermentExtraData_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_d2df51ce_operator_call

// @f4 0x1402b7c70  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSDismember_lambda_d2df51ce_helper_func_cdecl {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* BSDismember_lambda_d2df51ce_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSDismembermentExtraData_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSDismember_lambda_d2df51ce_helper_func_cdecl

// @f4 0x1402b7d00  game/ai/AIProcess.h:1441
namespace ns_BSDismember_lambda_3859da8f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSDismember_lambda_3859da8f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_3859da8f_operator_call

// @f4 0x1402b7d50  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSSubIndexTriShape {

struct RefPointer {
    RefPointer(BSSubIndexTriShape* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    BSSubIndexTriShape* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSSubIndexTriShape(RefArray* array, BSSubIndexTriShape* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSSubIndexTriShape

// @f4 0x1402b7dc0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_NiAVObject_16 {
extern "C" void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(void* self);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t count;
};


extern "C" uint32_t BSTObjectArena_Add_NiAVObject_16(Cls* self, RefCounted* aP0)
{
    RefCounted** slot = static_cast<RefCounted**>(BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(self));
    if (slot != nullptr) {
        *slot = aP0;
        if (aP0 != nullptr) {
            _InterlockedIncrement(&aP0->refCount);
        }
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject_16

// @f4 0x1402b7e10  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_NiPointer {
extern void BSTBTreePolicy_ClearNode_NiPointer(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_NiPointer(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_NiPointer(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_NiPointer

// @f4 0x1402b7e70  bscore/bstbtree.h:359
extern void BSTBTreePolicy_ClearNode_BSDismember(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSDismember(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSDismember(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}

// @f4 0x1402b7ee0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_NiPointer {

// src: PC_PDB_2019 0x1402b7ee0

struct Node;

struct Pool {
    uint8_t pad0[0x0C];
    uint32_t used_bytes_0x0c;
    uint8_t pad10[0x08];
    Node* free_head_0x18;

    void BSTBTreePolicy_ClearNode_NiPointer(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

struct Node {
    NiRefObject* entries_0x00[6];
    Node* children_0x30[7];
    uint32_t count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

void Pool::BSTBTreePolicy_ClearNode_NiPointer(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory) {
    Node* node = *appNode;
    if (node != nullptr) {
        unsigned int count = node->count_0x68;
        if (count != 0) {
            Node** cursor = node->children_0x30;
            long long offset = (long long)(char*)node - (long long)(char*)cursor;
            do {
                BSTBTreePolicy_ClearNode_NiPointer(cursor, arFunctor, abFreeMemory);
                NiRefObject* object = *(NiRefObject**)((char*)cursor + offset);
                if (object != nullptr) {
                    object->DecRefCount();
                }
                ++cursor;
            } while (--count != 0);
            BSTBTreePolicy_ClearNode_NiPointer(cursor, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            used_bytes_0x0c -= 6;
            *appNode = nullptr;
            return;
        }
        node->children_0x30[0] = free_head_0x18;
        node->count_0x68 = 0;
        free_head_0x18 = node;
        *appNode = nullptr;
        return;
    }
    *appNode = nullptr;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_NiPointer

// @f4 0x1402b7fe0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSDismember {
// BSTBTreePolicy_ClearNode_BSDismember: empties a subtree of a block-based map: for a node with keys, every child subtree is emptied first
// (each key's string destroyed after its child), then the last child; the node is then given back
// (BSTObjectArenaScrapAlloc_Deallocate, counting 6 units less) or, when not releasing, put on the spare chain; the link to it is cleared.
// The map and its nodes are private stand-ins in own words (a spare node's first child link holds the next spare);
// BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    const void* data;
};

struct MapNode
{
    BSFixedString keys[6];
    MapNode* children[7];
    uint32_t count;
    uint8_t unknown06c[0x4];
};

struct BlockMap
{
    void BSTBTreePolicy_ClearNode_BSDismember(MapNode*& link, uint32_t* scratch, bool release);
    void BSTObjectArenaScrapAlloc_Deallocate(MapNode* node);   // gives a node back

    uint8_t unknown000[0xc];
    int32_t units;
    MapNode* root;
    MapNode* spare;
};

void BlockMap::BSTBTreePolicy_ClearNode_BSDismember(MapNode*& appNode, uint32_t* arFunctor, bool abFreeMemory)
{
    MapNode* node = appNode;
    if (node)
    {
        uint32_t count = node->count;
        if (count)
        {
            MapNode** child = node->children;
            BSFixedString* key = node->keys;
            do
            {
                BSTBTreePolicy_ClearNode_BSDismember(*child, arFunctor, abFreeMemory);
                key->~BSFixedString();
                ++child;
                ++key;
            } while (--count);
            BSTBTreePolicy_ClearNode_BSDismember(*child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(node);
            units -= 6;
        }
        else
        {
            node->children[0] = spare;
            node->count = 0;
            spare = node;
        }
    }
    appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSDismember

// @f4 0x1402b80d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData

// @f4 0x1402b8200  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SeveredLimbData {
class NiAVObject {
public:
    virtual ~NiAVObject();
    volatile long refCount;
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

namespace BSDismember {
struct SeveredLimbData {
    NiPointer<NiAVObject> limb;
    NiTransform localTransform, worldTransform;
    NiPoint4 linearVelocity, angularVelocity;
    unsigned char flags;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator : public BSTArrayHeapAllocator {};
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};
typedef BSDismember::SeveredLimbData Limb;
template <> template <>
// src: PC_PDB_2019 0x1402b8200
void BSTArray<Limb, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const Limb&>(
    unsigned aiStartIndex, unsigned aiCount, const Limb& aP0)
{
    Limb *next = static_cast<Limb*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Limb(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_SeveredLimbData

// @f4 0x1402b82e0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSSubIndexTriShape {
struct BSSubIndexTriShape { void* v; long ref; };
struct C { BSSubIndexTriShape** arr; };
void BSTArray_ConstructItems_BSSubIndexTriShape(C* self, uint32_t aiStartIndex, uint32_t aiCount, BSSubIndexTriShape* aP0)
{
    BSSubIndexTriShape** slot = self->arr + aiStartIndex;
    if (!aiCount) return;
    uint64_t cnt = aiCount;
    for (; cnt; --cnt) {
        if (slot) {
            *slot = aP0;
            if (aP0) _InterlockedIncrement(&aP0->ref);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSSubIndexTriShape

// @f4 0x1402b8310  bscore/BSTObjectArena.h:299
namespace ns_BSTObjectArena_CopyTo_HavokBodySaveLoad {
// src: PC_PDB_2019 0x1402b8310


template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    struct const_iterator {
        char* pPos;
        Page* pPage;

        const_iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }

        const_iterator& operator++() {
            char* endBuf = pPage->cBuffer + BufferSizeC;
            pPos += sizeof(T);
            if (pPos >= endBuf) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        bool operator!=(const const_iterator& o) const { return pPos != o.pPos; }
    };

    const_iterator begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? end()
            : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    const_iterator end() const {
        char* pos = pCurrAddPos;
        if (pCurr) {
            char* endBuf = pCurr->cBuffer + BufferSizeC;
            if (pos >= endBuf && pCurr->pNext) {
                pos = pCurr->pNext->cBuffer;
            }
        }
        return const_iterator(pos, 0);
    }

    __forceinline void FreeHeadPage() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = next;
    }

    __forceinline void PopFront() {
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage();
        }
        --Size;
    }

    __forceinline void Clear() {
        while (Size != 0) {
            PopFront();
        }
        while (pHead != 0) {
            FreeHeadPage();
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    uint32_t Add(const T& arItem);

    template <class DestAllocT, uint32_t DestPageCount>
    void CopyTo(BSTObjectArena<T, DestAllocT, DestPageCount>& arDestObjectArena) const;
};

template <>
template <>
void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<
    BSTObjectArenaHeapAlloc,
    16>(
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& arDestObjectArena) const {
    arDestObjectArena.Clear();
    for (const HavokBodySaveLoad& item : *this) {
        arDestObjectArena.Add(item);
    }
}
}   // namespace ns_BSTObjectArena_CopyTo_HavokBodySaveLoad

// @f4 0x1402b8490  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_086fc42d {
struct Bound
{
    uint32_t limit;
};

struct Block
{
    uint32_t values[0x20];
    Block* next;
};

struct Object
{
    uint8_t unknown000[8];
    Block* block;
    uint8_t unknown010[0x20];
    uint32_t* current;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_086fc42d(Object* object, Bound* aFunctor[2])
{
    Block* block = object->block;
    uint32_t remaining = object->count;
    uint32_t* current = object->current;
    uint32_t* end = block->values + 0x20;

    while (remaining != 0)
    {
        Bound* lower = aFunctor[0];
        uint32_t value = *current;
        --remaining;
        if (lower->limit == (uint32_t)-1 || value < lower->limit)
            lower->limit = value;

        Bound* upper = aFunctor[1];
        if (upper->limit == (uint32_t)-1 || value > upper->limit)
            upper->limit = value;

        ++current;
        if (current >= end)
        {
            block = block->next;
            if (block != NULL)
            {
                current = block->values;
                end = block->values + 0x20;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_086fc42d

// @f4 0x1402b8510  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_18a1f8d4 {
struct Item;
struct Context;

uint32_t BSDismember_lambda_18a1f8d4_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_18a1f8d4(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSDismember_lambda_18a1f8d4_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_18a1f8d4

// @f4 0x1402b8580  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_1d4dc538 {
// Element type of the pointer array and the context handed to the per-element
// worker; both are opaque here.
struct Element;
struct Context;

// Per-element worker: processes one element, returns 1 to continue the scan.
int BSDismember_lambda_1d4dc538_operator_call(Context* context, Element* element);

// Pointer array: block at +0x00, element count at +0x10.
struct ElementArray {
    Element** data;   // +0x00
    void* allocator;  // +0x08
    uint32_t size;    // +0x10

    bool empty() const { return size == 0; }
    Element** begin() const { return empty() ? 0 : data; }
    Element** end() const { return empty() ? 0 : data + size; }
};

// Calls BSDismember_lambda_1d4dc538_operator_call on every element until one returns something other
// than 1, and returns that value; an empty array or an all-1 array yields 1.
int BSTArray_ForEach_lambda_1d4dc538(ElementArray* self, Context* functor)
{
    Element** it = self->begin();
    Element** end = self->end();
    int result = 1;
    while (it != end && (result = BSDismember_lambda_1d4dc538_operator_call(functor, *it)) == 1) {
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_1d4dc538

// @f4 0x1402b86c0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_566f5ad3 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_566f5ad3_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_566f5ad3(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_566f5ad3_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_566f5ad3

// @f4 0x1402b8730  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_5a24c1c7 {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult BSDismember_lambda_5a24c1c7_operator_call(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult BSTArray_ForEach_lambda_5a24c1c7(const SceneEntries* collection, SceneVisitor* functor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = BSDismember_lambda_5a24c1c7_operator_call(functor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5a24c1c7

// @f4 0x1402b87a0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_ba99fd58 {
class NiAVObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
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
    virtual void SetAppCulled(uint32_t value);
};

struct Node
{
    NiAVObject* elements[0x10];
    Node* next;
};

struct Container
{
    Node* node;
    uint8_t DeleteThis[0x20];
    NiAVObject** element;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_ba99fd58(Container* container)
{
    Node* node = container->node;
    uint32_t count = container->count;
    NiAVObject** element = container->element;
    NiAVObject** end = node->elements + 0x10;

    while (count != 0)
    {
        NiAVObject* current = *element;
        --count;
        current->SetAppCulled(0);
        ++element;
        if (element >= end)
        {
            node = node->next;
            if (node != 0)
            {
                element = node->elements;
                end = node->elements + 0x10;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_ba99fd58

// @f4 0x1402b8820  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_e8687ea8 {

struct Secondary
{
    uint8_t  unk00[0x128];
    void**   targets;   // +0x128
    uint16_t unk130;    // +0x130
    uint16_t count;     // +0x132
};

struct Visual;

struct NiObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Secondary* GetSecondary();  // +0x20
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Visual* GetVisual();        // +0x40
};

struct Entry
{
    NiObject* object;  // +0x00
    bool           flag;    // +0x08
    uint8_t        pad[7];
};

struct Node
{
    Entry entries[16];
    Node* next;   // +0x100
};

struct List
{
    Node*  head;       // +0x00
    uint8_t          DeleteThis[0x20];
    Entry* current;    // +0x28
    uint32_t         remaining;  // +0x30
};

struct Handle
{
    uint32_t value;
};

struct TaskQueue;

extern BSFixedString BSDismembermentExtraData_sTag;
extern TaskQueue* TaskQueueInterface_pInstance;

extern "C" void* NiObjectNET_GetExtraData(Visual* object, const BSFixedString& name);
extern "C" void  BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(void* data, uint32_t limb);
extern "C" uint32_t BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(void* target, bool* detachFlag);
extern "C" void  TaskQueueInterface_QueueBiped3DDetach(TaskQueue* queue, Handle* handle,
                               NiObject* object, bool flag);

// src: PC_PDB_2019 0x1402b8820
int BSTObjectArena_ForEach_lambda_e8687ea8(List* list, uint32_t** aFunctor)
{
    Node* node = list->head;
    uint32_t remaining = list->remaining;
    Entry* entry = list->current;
    Entry* end = node->entries + 16;

    while (remaining != 0)
    {
        NiObject* object = entry->object;
        bool detach = false;
        memset(&detach, 0, 1);
        --remaining;
        uint32_t limb = 0;

        if (object != 0)
        {
            Visual* visual = object->GetVisual();
            if (visual != 0)
            {
                void* data = NiObjectNET_GetExtraData(visual, BSDismembermentExtraData_sTag);
                if (data != 0)
                {
                    do
                    {
                        BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(data, limb);
                        ++limb;
                    } while (limb < 16);
                }
            }
            else
            {
                Secondary* secondary = object->GetSecondary();
                if (secondary != 0)
                {
                    uint32_t count = secondary->count;
                    uint32_t index = 0;
                    if (count != 0)
                    {
                        uintptr_t offset = 0;
                        do
                        {
                            if (limb == 1)
                                break;
                            void** base = secondary->targets;
                            void* target = *(void**)((char*)base + offset);
                            limb = BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(target, &detach);
                            ++index;
                            offset += sizeof(void*);
                        } while (index < count);
                    }
                }
            }
        }

        {
            Handle handle;
            handle.value = aFunctor[0][0];
            TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &handle, entry->object, entry->flag);
        }
        ++entry;
        if (entry >= end)
        {
            node = node->next;
            if (node != 0)
            {
                entry = node->entries;
                end = node->entries + 16;
            }
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_e8687ea8

// @f4 0x1402b89a0  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_95892aa1_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_95892aa1_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1

// @f4 0x1402b8a10  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a925fb6c {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult BSDismember_lambda_a925fb6c_operator_call(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult BSTArray_ForEach_lambda_a925fb6c(const SceneEntries* collection, SceneVisitor* functor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = BSDismember_lambda_a925fb6c_operator_call(functor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a925fb6c

// @f4 0x1402b8a80  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_b5afb8ab_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_b5afb8ab_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab

// @f4 0x1402b8af0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b9bbc979 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_b9bbc979_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_b9bbc979(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_b9bbc979_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b9bbc979

// @f4 0x1402b8b60  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c90618e4 {
// BSTArray<BSDismember::DismemberCSData*,BSTArrayHeapAllocator>::ForEach<<lambda_c90618e4b80914671ef5f5fa35f54d2d> >
// src: PC_PDB_2019 0x1402b8b60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace BSGraphics {
class StructuredBuffer;
class Renderer
{
public:
    bool IsBufferWritePending(StructuredBuffer& arBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer; // BSGraphics::Renderer instance

namespace BSDismember {
struct DismemberCSData
{
    char pad[0x100];
    BSGraphics::StructuredBuffer* pBuffer; // +0x100
};
}

// lambda: [&iPending](BSDismember::DismemberCSData* apData)
struct Lambda
{
    int& riPending;
    BSContainer::ForEachResult operator()(BSDismember::DismemberCSData* apData) const
    {
        riPending = BSGraphics_gRenderer.IsBufferWritePending(*apData->pBuffer);
        return (BSContainer::ForEachResult)(riPending == 0);
    }
};

struct DataArray
{
    BSDismember::DismemberCSData** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    BSDismember::DismemberCSData* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BSDismember::DismemberCSData* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_ForEach_lambda_c90618e4(const Lambda& functor) const;
};

BSContainer::ForEachResult DataArray::BSTArray_ForEach_lambda_c90618e4(const Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSDismember::DismemberCSData* const* it = begin(), *const* last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c90618e4

// @f4 0x1402b8c70  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSDismember_lambda_da660c44_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSDismember_lambda_da660c44_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44

// @f4 0x1402b8ce0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e4217d57 {
struct Item;
struct Context;

uint32_t BSDismember_lambda_e4217d57_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_e4217d57(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSDismember_lambda_e4217d57_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4217d57

// @f4 0x1402b8d50  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_SeveredLimbData {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer


// One severed limb the manager spawned for a cut.  src: PDB 1.10.155
struct SeveredLimbData {
    void* spLimb;  // NiPointer<BSSubIndexTriShape>
    void* padOwner;
    __declspec(align(16)) NiTransform kSharedBoneXForm;
    NiTransform kOriginOffset;
    NiPoint3 f3CutPos;
    NiPoint3 f3CutDir;
    bool bMeatCollar;
    char padEnd[23];
};

// BSTArray<SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>  src: PDB 1.10.155
class SeveredLimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SeveredLimbData* begin() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data);
        }
        return p;
    }

    SeveredLimbData* end() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data) + size;
        }
        return p;
    }
};

// The cut lambda the caller visits the limbs with.  src: PDB 1.10.155
struct CutVisitor {
};

BSContainer::ForEachResult BSDismember_lambda_ee2718ad_operator_call(CutVisitor* visitor, SeveredLimbData* limb);

// BSTArray<SeveredLimbData, ...>::ForEach<cut lambda>  src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_SeveredLimbData(SeveredLimbArray* limbs, CutVisitor* functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SeveredLimbData*it = limbs->begin(), *itEnd = limbs->end(); it != itEnd; ++it) {
        result = BSDismember_lambda_ee2718ad_operator_call(functor, it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SeveredLimbData

// @f4 0x1402b8e00  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_1047db3c {
class BSDismemberSkinInstance;

extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;   // the RTTI the visit skips (no map name)

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1();
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
};


// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class Actor
{
public:
    bool IsSkinnedToLimb(NiAVObject* apObject, unsigned char aucLimb);
};

class BSDismember
{
public:
    char cPad00[0x50];
    NiAVObject* pSkipObject;   // 0x50
};

struct DismemberLimbData
{
    char cPad000[0x120];
    unsigned char ucLimb;   // 0x120
};

// The closure of the geometry visit's lambda (<lambda_e74b430e2a980466f22f9ed28213d61e>; it captures nothing).
struct lambda_e74b430e2a980466f22f9ed28213d61e
{
};
void BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(NiAVObject* apObject, const lambda_e74b430e2a980466f22f9ed28213d61e& aFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda_e74b...> (no map name)

// The closure of the BSDismember.cpp lambda this visit runs (captures this, the actor and the limb data by reference).
struct lambda_1047db3c21be5c664b63f20e9170f61d
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild != pThis->pSkipObject && apChild->GetRTTI() != &BSFlattenedBoneTree_ms_RTTI)
        {
            const unsigned char ucLimb = rpLimbData->ucLimb;
            if (rpActor->IsSkinnedToLimb(apChild, ucLimb))
                BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(apChild, lambda_e74b430e2a980466f22f9ed28213d61e());
        }
        return BSContainer::kContinue;
    }

    BSDismember* pThis;
    Actor*& rpActor;
    DismemberLimbData*& rpLimbData;
};

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    char cPad008[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1402b8e00
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_1047db3c21be5c664b63f20e9170f61d>(
    const lambda_1047db3c21be5c664b63f20e9170f61d& aFunctor) const;
}   // namespace ns_NiNode_ForEachChild_lambda_1047db3c

// @f4 0x1402b8eb0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_ccbfbb41 {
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


// The collision object of a scene-graph object.  src: RTTI

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_ba8e1b116edc8d46e41cf1772067fdd2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_ccbfbb41(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

namespace bhkUtilFunctions {
// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld  // src: modding community (Buffout 4 PDB)
void RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// _lambda_ba8e1b116edc8d46e41cf1772067fdd2_: takes the physics of each child out of the world (its type has no name in
// C++).
struct RemovePhysicsBa8e1b11 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        if (child->collisionObject.get()) {
            bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
            removed = true;
        }
        return BSContainer::kContinue;
    }

    bool& removed;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_ccbfbb41<RemovePhysicsBa8e1b11>(RemovePhysicsBa8e1b11& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ccbfbb41

// @f4 0x1402b8f20  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_ba8e1b11 {
class NiNode;

namespace BSDismember
{
    class FindRootFunctor
    {
    public:
        bool DoFind(NiNode* node);
    };
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

struct NiChildArray
{
    const void* const* vtable;  // 00
    NiAVObject** base;          // 08
    uint16_t maxSize;           // 10
    uint16_t size;              // 12
    uint16_t freeIndex;         // 14
    uint16_t growBy;            // 16
};

struct CountRootsFunctor
{
    BSDismember::FindRootFunctor* finder;  // 00
    int* count;                            // 08

    void operator()(NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && finder->DoFind(node))
            ++*count;
    }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiChildArray children;  // 120

    int ForEachChild(CountRootsFunctor& functor);
};

// Visits every child node with the functor.
int NiNode::ForEachChild(CountRootsFunctor& aFunctor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= children.size)
            done = true;
        else
        {
            NiAVObject* child = children.base[i];
            if (child)
                aFunctor(child);
            ++i;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ba8e1b11

// @f4 0x1402b8fa0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_cca81bb2 {
class NiNode;

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// The vtables of the scrap allocator's array functor and of its base.
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'
extern const char BSTArrayBase_IAllocatorFunctor_vftable;   // BSTArrayBase::IAllocatorFunctor::`vftable'

// The scrap allocator's array functor as its two words. The shared header's functor has no destructor, so the
// base vtable reset the functor's destruction leaves behind is written out here.
struct ScrapAllocatorFunctor {
    const void* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        ScrapAllocatorFunctor functor;
        functor.pVtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiCapacity, sizeof(T));
        functor.pVtable = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(pData) + uiIndex;
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual NiNode* IsNode() const;
};


template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    const T& GetAt(uint32_t i) const { return m_pBase[i]; }
};

class NiNode;

namespace BSDismember {
    class CloneBoneFunctor {
        NiNode* DoClone(NiNode* apNode, bool abFlagA, bool abFlagB);
        friend struct CloneChildren;
    };

    // The lambda of CloneBoneFunctor that clones each child node into the result array.
    struct CloneChildren {
        CloneBoneFunctor* pThis;
        bool* pFlagA;
        bool* pFlagB;
        bool* pFlagC;
        BSScrapArray<NiNode*>* pClones;

        BSContainer::ForEachResult operator()(NiNode* apChild) const {
            NiNode* pClone = pThis->DoClone(apChild, *pFlagB | *pFlagA, *pFlagC);
            if (pClone) {
                pClones->Add(pClone);
            }
            return BSContainer::kContinue;
        }
    };
}

class NiNode : public NiAVObject {
public:
    // ForEachChild<lambda>, instantiated for the clone lambda (the lambda's name cannot be written).
    BSContainer::ForEachResult ForEachChild(const BSDismember::CloneChildren& aFunctor) const;

    void* pUnknown08;
    void* pUnknown10;
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    NiNode* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    NiCollisionObject* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1402b8fa0
// NiNode::ForEachChild<<lambda_cca81bb2faf6195e0aeb7312a7cff533> >
BSContainer::ForEachResult NiNode::ForEachChild(const BSDismember::CloneChildren& aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    do {
        if (i >= m_kChildren.GetSize()) break;
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild) {
            NiNode* pNode = pChild->IsNode();
            if (pNode) {
                eResult = aFunctor(pNode);
            }
        }
        ++i;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_cca81bb2

// @f4 0x1402b90b0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_ec2ceb63 {
class NiNode;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiExtraData : public NiRefObject
{
public:
    char cUnk10[0x8];
    unsigned int uiUnk18;  // 0x18
};

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;   // slot 2
    virtual NiNode* IsNode();        // slot 4 (overloads are laid out in reverse)
    virtual const NiNode* IsNode() const;  // slot 3
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
};

extern const BSFixedString BSDismembermentLimbExtraData_sTag;

struct DismemberTarget
{
    char cUnk00[0x8c];
    unsigned int uiUnk8C;  // 0x8C
};

// The BSDismember.cpp lambda: finds the child node tagged with the request's id.
struct lambda_ec2ceb6391c7248898396184d2381c55
{
    NiPointer<NiNode>& rspNode;           // 0x00 (captured by reference)
    const DismemberTarget* pRequest;  // 0x08
};

class NiNode : public NiAVObject
{
public:
    char cUnk10[0x120 - 0x10];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 0x120

    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;
};

// src: PC_PDB_2019 0x1402b90b0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<lambda_ec2ceb6391c7248898396184d2381c55>(const lambda_ec2ceb6391c7248898396184d2381c55& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pChild = m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
        {
            NiExtraData* pExtra = pChild->GetExtraData(BSDismembermentLimbExtraData_sTag);
            if (pExtra && pExtra->uiUnk18 == aFunctor.pRequest->uiUnk8C)
            {
                aFunctor.rspNode = pChild->IsNode();
                eResult = BSContainer::Stop;
            }
            else
                eResult = BSContainer::Continue;
        }
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ec2ceb63

// @f4 0x1402b9180  game/ai/ProcessLists.h:504
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_ForEach_lambda_5a24c1c7(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct LockedUpdater {
    uint8_t pad00[0xf8];
    uint8_t sub[0x18];
    BSSpinLock lock;

    void UpdateMember(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_ForEach_lambda_5a24c1c7.
// src: reasoned name
void LockedUpdater::UpdateMember(void* arg) {
    AutoLock guard(&lock);
    BSTArray_ForEach_lambda_5a24c1c7(sub, arg);
}

// @f4 0x1402b9200  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSDismember {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSDismember(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSDismember

// @f4 0x1402b9270  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_FinalizeDismembermentData_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_FinalizeDismembermentData_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_FinalizeDismembermentData_NoOpPreviousValueFunctor

// @f4 0x1402b9390  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d9a62709 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Object;

struct NiExtraDataContainer
{
    Object** ExtraA_pBuffer;       // 0x00
    char pad08[0x18 - 0x8];
    BSReadWriteLock Lock;           // 0x18

    Object* NiExtraDataContainer_GetOrCreate_lambda_d9a62709(const void* key, void* source);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* self, const void* key) throw();
Object* BSDismember_lambda_d9a62709_operator_call(void* source) throw();
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* self, Object* object) throw();
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* self) throw();

Object* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate_lambda_d9a62709(const void* arKey, void* arFunc)
{
    BSAutoWriteLock guard(&Lock);
    Object* result;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0)
    {
        result = ExtraA_pBuffer[(uint32_t)index];
    }
    else
    {
        result = BSDismember_lambda_d9a62709_operator_call(arFunc);
        if (result)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_d9a62709

// @f4 0x1402b94e0  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_d2df51ce(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d2df51ce(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce

// @f4 0x1402b9620  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d9a62709 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_d9a62709(SubMap* sub, void* a2, void* a3);

extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d9a62709(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d9a62709

// @f4 0x1402b9760  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_fef31736 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_fef31736(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_fef31736(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_fef31736

// @f4 0x1402b98a0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData {
extern uint8_t BSDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData(uint64_t self)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_lambda_d2df51ce(self, (uint64_t)BSDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraDataType_BSDismembermentExtraData

// @f4 0x1402b98c0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_NiObjectNET_GetOrCreateExtraDataType {
extern uint8_t BSDismember_BSShaderDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_lambda_fef31736(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType(uint64_t self)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_lambda_fef31736(self, (uint64_t)BSDismember_BSShaderDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraDataType

// @f4 0x1402ba1e0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_NiPointer {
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
bool BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_NiPointer(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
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
    return BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_NiPointer

// @f4 0x1402ba280  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember {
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
bool BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSDismember(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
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
    return BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSDismember

// @f4 0x1402ba320  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_FinalizeDismembermentData {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_FinalizeDismembermentData(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_FinalizeDismembermentData

// @f4 0x1402ba3e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_2c9595df {
struct PoolEntryObject;
struct VisitOwner;

void FinalizeDismembermentForActor(uint32_t* key, VisitOwner* owner);
void FinalizeDismembermentData_dtor(PoolEntryObject* object);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolEntry {
    uint32_t key;
    uint32_t unk04;
    PoolEntryObject* object;
    int64_t handle;
};

struct PoolTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry* entries;
};

int BSTScatterTableBase_KillTable_lambda_2c9595df(PoolTable* self, void* aFunctor, bool abFreeMemory)
{
    PoolEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->handle != 0)
            {
                PoolEntryObject* object = entry->object;
                uint32_t key = entry->key;
                FinalizeDismembermentForActor(&key, (VisitOwner*)object);
                if (object != nullptr)
                {
                    FinalizeDismembermentData_dtor(object);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
                }
                entry->handle = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            PoolEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_2c9595df

// @f4 0x1402ba4f0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSDismember {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t BSFixedString_QString(const uint64_t& key);

bool BSTBTreePolicy_Search_BSDismember(Node* apNode, const uint64_t& arKey)
{
    do
    {
        uint32_t count = apNode->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = BSFixedString_QString(arKey);
            if (keyHash <= BSFixedString_QString(apNode->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && apNode->keys[hi] == arKey)
            return true;
        apNode = apNode->children[hi];
    } while (apNode);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSDismember

// @f4 0x1402ba5b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSDismember {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDismember

// @f4 0x1402ba720  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_uint_BSDismember_BoneMapEntry_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_BSDismember(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_uint_BSDismember_BoneMapEntry_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSDismember(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSFixedString_uint_BSDismember_BoneMapEntry_NoOpFunctor

// @f4 0x1402ba740  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_NiPointer(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_NiPointer(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_NoOpFunctor

// @f4 0x1402ba760  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSDismember(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_FinalizeDismembermentData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSDismember(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSDismember(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_FinalizeDismembermentData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember

// @f4 0x1402ba7f0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb {
struct TraversalVisitor;

int BSDismember_lambda_ab6f60cb_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BSDismember_lambda_ab6f60cb_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb

// @f4 0x1402ba8c0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff083842 {
struct NiNode;
struct BSGeometry;
struct BSGeometrySegmentData;

// NiAVObject  // src: PDB 1.10.155
struct NiAVObject
{
    virtual void dtr() {}
    virtual void DeleteThis() {}
    virtual void* GetRTTI() { return nullptr; }
    virtual const NiNode* IsNode() { return nullptr; }
    virtual NiNode* IsNode_2() { return nullptr; }          // vtable +0x20
    virtual void* IsSwitchNode() { return nullptr; }
    virtual void* IsFadeNode() { return nullptr; }
    virtual void* IsMultiBoundNode() { return nullptr; }
    virtual BSGeometry* IsGeometry() { return nullptr; }    // vtable +0x40

    char pad0[0x8];
    BSFixedString m_kName;   // 0x10
};

// NiPointer<NiAVObject>  // src: PDB 1.10.155
struct NiChildPointer
{
    NiAVObject* m_pObject;
};

// NiTObjectArray<NiPointer<NiAVObject> >  // src: PDB 1.10.155
struct NiChildArray
{
    void* vftable;                    // 0x00
    NiChildPointer* m_pBase;          // 0x08
    unsigned short m_usMaxSize;       // 0x10
    unsigned short m_usSize;          // 0x12
};

// NiNode  // src: PDB 1.10.155
struct NiNode
{
    void* vftable;
    char pad0[0x118];
    NiChildArray m_kChildren;   // 0x120
};

// BSGeometry  // src: PDB 1.10.155
struct BSGeometry
{
    virtual void v0() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void UpdateControllers() {}
    virtual void PerformOp() {}
    virtual void AttachProperty() {}
    virtual void SetMaterialNeedsUpdate() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() {}
    virtual void SetAppCulled() {}
    virtual void GetObjectByName() {}
    virtual void SetSelectiveUpdateFlags() {}
    virtual void UpdateDownwardPass() {}
    virtual void UpdateSelectedDownwardPass() {}
    virtual void UpdateRigidDownwardPass() {}
    virtual void UpdateWorldBound() {}
    virtual void UpdateWorldData() {}
    virtual void UpdateTransformAndBounds() {}
    virtual void UpdateTransforms() {}
    virtual void PreAttachUpdate() {}
    virtual void PostAttachUpdate() {}
    virtual void OnVisible() {}
    virtual void UpdatePropertyControllers() {}
    virtual BSGeometrySegmentData* GetSegmentData() { return nullptr; }   // vtable +0x1d8
};

// BSGeometrySegmentData::DisableAllSegments  // src: PDB 1.10.155
void BSGeometrySegmentData_DisableAllSegments(BSGeometrySegmentData* apSegmentData);

// FixedStrings::strLimbNodeName  // src: PDB 1.10.155
extern BSFixedString FixedStrings_strLimbNodeName;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVC_Continue = 0,   // src: reasoned
        BSVC_Abort = 1,      // src: reasoned
    };
}

// Visitor functor of the dismembered-limb pass  // src: PDB 1.10.155
struct LimbDismemberVisitor;

// BSVisit::TraverseScenegraphAVObjects<<lambda_ff08384228dd0cc010a0f640ff5d3bc0> >  // src: PC_PDB_2019 0x1402ba8c0
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_ff083842(NiAVObject* apAVObject, const LimbDismemberVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVC_Continue;
    if (apAVObject != nullptr && apAVObject->m_kName.pData != FixedStrings_strLimbNodeName.pData) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry != nullptr) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData != nullptr)
                BSGeometrySegmentData_DisableAllSegments(pSegmentData);
        }

        NiNode* pNode = apAVObject->IsNode_2();
        if (pNode != nullptr) {
            unsigned int uiChildCount = pNode->m_kChildren.m_usSize;
            for (unsigned int uiIndex = 0; uiIndex < uiChildCount; ++uiIndex) {
                if (eResult == BSVisit::BSVC_Abort)
                    break;
                NiChildPointer* pChildren = pNode->m_kChildren.m_pBase;
                NiAVObject* pChild = pChildren[uiIndex].m_pObject;
                eResult = BSVisit_TraverseScenegraphAVObjects_lambda_ff083842(pChild, visitor);
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff083842

// @f4 0x1402ba9b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_10018551 {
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
int BSDismember_lambda_10018551_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_10018551(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSDismember_lambda_10018551_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_10018551(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_10018551

// @f4 0x1402baa70  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae {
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
int BSDismember_lambda_4d6011ae_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSDismember_lambda_4d6011ae_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae

// @f4 0x1402bab30  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aac01282 {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Leaf {
    uint8_t field00[0x108];
    uint64_t flags;
};

struct Node {
    uint8_t field00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphGeometries_lambda_aac01282(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->IsGeometry()) {
            leaf->flags |= 0x100000;
        } else if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_aac01282(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_aac01282

// @f4 0x1402babf0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb {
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
int BSDismember_lambda_c4d368fb_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSDismember_lambda_c4d368fb_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb

// @f4 0x1402bacb0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d {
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
int BSDismember_lambda_d62e5c9d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSDismember_lambda_d62e5c9d_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d

// @f4 0x1402bad70  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70 {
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
int BSDismember_lambda_d67a0c70_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSDismember_lambda_d67a0c70_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_d67a0c70

// @f4 0x1402bae30  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d {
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
int BSDismember_lambda_a2c6cc6d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSDismember_lambda_a2c6cc6d_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d

// @f4 0x1402baef0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e74b430e {
class NiNode;
class NiSwitchNode;
class BSGeometry;
class NiRTTI;


class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// NiObjectNET (0x10-0x27) and NiAVObject (0x28-0x11F) fields; this function reads none of them.
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAVObject : public NiObject {
public:
    void* pUnknown10;
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    NiNode* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    NiCollisionObject* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSSkin {
class Instance {
public:
    void MakeBonesReal();
};
} // namespace BSSkin

class BSGeometry : public NiAVObject {
public:
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    NiPointer<BSSkin::Instance> spSkinInstance;
};

namespace BSVisit {

enum BSVisitControl {
    BS_VISIT_CONTINUE = 0,
    BS_VISIT_STOP = 1,
};

// <lambda_e74b430e2a980466f22f9ed28213d61e> (BSDismember.cpp): makes the bones of every skinned geometry real.
struct MakeBonesRealVisitor {
    BSVisitControl operator()(BSGeometry* apGeometry) const {
        if (apGeometry->spSkinInstance) {
            apGeometry->spSkinInstance->MakeBonesReal();
        }
        return BS_VISIT_CONTINUE;
    }
};

// BSVisit::TraverseScenegraphGeometries<<lambda_e74b430e2a980466f22f9ed28213d61e> >
// src: PC_PDB_2019 0x1402baef0
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const MakeBonesRealVisitor& visitor) {
    BSVisitControl eControl = BS_VISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry) {
            eControl = visitor(pGeometry);
        } else {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode) {
                const unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eControl != BS_VISIT_STOP; ++i) {
                    eControl = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
    }
    return eControl;
}

} // namespace BSVisit
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e74b430e

// @f4 0x1402bafc0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc {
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
int BSDismember_lambda_ecf340cc_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSDismember_lambda_ecf340cc_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc

// @f4 0x1402bb080  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSDismember_lambda_0f436a40_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = BSDismember_lambda_0f436a40_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40

// @f4 0x1402bb160  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_39606f33 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSDismember_lambda_39606f33_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = BSDismember_lambda_39606f33_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_39606f33

// @f4 0x1402bb240  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a {
class NiNode;

class NiCollisionObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void* GetWorldObject();
};

// The functor run on every collision object of the tree.
struct CollisionVisitor {
    int BSDismember_lambda_96b1420a_operator_call(NiCollisionObject* collision);
};

enum VisitControl {
    kVisitContinue,
    kVisitStop,
    kVisitSkipChildren
};

class NiAVObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() const {
        return *reinterpret_cast<NiCollisionObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100);
    }
};

// The child array of a node.
struct NiChildArray {
    const void* const* vtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;

    NiAVObject* GetAt(uint32_t index) const { return data[index]; }
};

class NiNode : public NiAVObject {
public:
    const NiChildArray& GetChildren() const {
        return *reinterpret_cast<const NiChildArray*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
    }
};

// Visits the collision objects of a scene graph, depth first, until the visitor stops it.
int BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(NiAVObject* apAVObject, CollisionVisitor& visitor) {
    int result = kVisitContinue;
    if (apAVObject) {
        NiCollisionObject* collision = apAVObject->GetCollisionObject();
        if (collision && collision->GetWorldObject())
            result = visitor.BSDismember_lambda_96b1420a_operator_call(collision);
        if (result == kVisitSkipChildren)
            result = kVisitContinue;
        else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->GetChildren().size;
                for (uint32_t i = 0; i < count && result != kVisitStop; ++i)
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a(node->GetChildren().GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_96b1420a

// @f4 0x1402bb320  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60 {
struct CollisionBody
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t flags;
    uint16_t unk44;
    uint16_t layer;
};

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void* GetBody();
};

CollisionBody* bhkNPCollisionObject_AccessBody(NiCollisionObject* object);

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() { return *reinterpret_cast<NiCollisionObject**>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

class NiNode : public NiAVObject
{
public:
    NiAVObject** GetChildren() { return *reinterpret_cast<NiAVObject***>(reinterpret_cast<uint8_t*>(this) + 0x128); }

    uint16_t GetChildCount() { return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x132); }
};

struct LayerVisitor
{
    uint32_t* layer;
};

// Clears flag 0x10000000 on every body in the tree whose layer differs from the visitor's; returns 1 to stop.
int BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(NiAVObject* apAVObject, LayerVisitor* visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject)
    {
        NiCollisionObject* collision = apAVObject->GetCollisionObject();
        if (collision && collision->GetBody())
        {
            CollisionBody* body = bhkNPCollisionObject_AccessBody(collision);
            if (body && body->layer != *visitor->layer)
                body->flags &= ~0x10000000u;
        }
        NiNode* node = apAVObject->IsNode();
        if (node)
        {
            uint32_t count = node->GetChildCount();
            for (; i < count; ++i)
            {
                if (result == 1)
                    break;
                NiAVObject* child = node->GetChildren()[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60

// @f4 0x1402bb400  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_452de65a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSDismember_lambda_452de65a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_452de65a(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BSDismember_lambda_452de65a_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_452de65a(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_452de65a

// @f4 0x1402bb4e0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3 {
// BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3: walks a scene graph depth first. Each node is handed to BSDismember_lambda_9a7bc4a3_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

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


uint32_t BSDismember_lambda_9a7bc4a3_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = BSDismember_lambda_9a7bc4a3_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3

// @f4 0x1402bb5a0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37 {
// BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37: walks a scene graph depth first. Each node is handed to BSDismember_lambda_9eb2dc37_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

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


uint32_t BSDismember_lambda_9eb2dc37_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = BSDismember_lambda_9eb2dc37_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37

// @f4 0x1402bb7a0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiNode_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiNode_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiNode_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiNode_ctor

// @f4 0x1402bb7d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_ctor

// @f4 0x1402bb7f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiNode_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiNode_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_ctor

// @f4 0x1402bb820  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSDismember {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0xc0);
    return fields;
}
}   // namespace ns_BSTArray_ctor_BSDismember

// @f4 0x1402bb880  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_ctor

// @f4 0x1402bb930  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_NiPointer {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_NiPointer(BlockTree* tree)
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
}   // namespace ns_BSTBTree_ctor_NiPointer

// @f4 0x1402bb980  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSDismember {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSDismember(BlockTree* tree)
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
}   // namespace ns_BSTBTree_ctor_BSDismember

// @f4 0x1402bb9d0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_NiPointer {
struct ScratchAllocator
{
    void* heap;
};

struct ScratchBlock
{
    ScratchBlock*& Next()
    {
        return *reinterpret_cast<ScratchBlock**>(reinterpret_cast<uint8_t*>(this) + 0x30);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

void BSTObjectArenaScrapAllocBase_ctor(ScratchAllocator* allocator);
ScratchBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchAllocator* allocator, uint32_t bytes);

struct ScratchBuffer
{
    ScratchAllocator allocator;
    uint32_t count;
    uint32_t capacity;
    ScratchBlock* first;
    ScratchBlock* current;

    ScratchBuffer();
    ScratchBuffer* BSTBTreePolicy_ctor_NiPointer();
};

inline ScratchBuffer::ScratchBuffer()
{
    BSTObjectArenaScrapAllocBase_ctor(&allocator);
    capacity = 6;
    count = 0;
    first = 0;
    current = 0;
    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(&allocator, 0x80);
    block->UsedCount() = 0;
    block->Next() = 0;
    first = block;
}

ScratchBuffer* ScratchBuffer::BSTBTreePolicy_ctor_NiPointer()
{
    this->ScratchBuffer::ScratchBuffer();
    return this;
}
}   // namespace ns_BSTBTreePolicy_ctor_NiPointer

// @f4 0x1402bba20  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSDismember {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSDismember(BlockTree* tree)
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
}   // namespace ns_BSTBTreePolicy_ctor_BSDismember

// @f4 0x1402bbad0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_bhkNPCollisionObject {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_bhkNPCollisionObject(BlockTree* tree)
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
}   // namespace ns_BSTHashMapBase_ctor_bhkNPCollisionObject

// @f4 0x1402bbb20  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSDismember {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSDismember(BlockTree* tree)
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
}   // namespace ns_BSTHashMapBase_ctor_BSDismember

// @f4 0x1402bbbf0  bscore/bstpoint3.h:36
uint64_t BSTPoint3_float_BSTPointDefaultOps_float_ctor(uint64_t value)
{
    return value;
}

// @f4 0x1402bbc00  bscore/bstpointbase.h:36
struct S { float a; float b; float c; };
S* BSTPoint3Base_float_ctor_BSDismember(S* self, float x, float y, float z)
{
    self->a = x;
    self->b = y;
    self->c = z;
    return self;
}

// @f4 0x1402bbc20  bscore/bstpointbase.h:35
// Returns the object itself.
void* BSTPoint3Base_float_ctor_BSDismember_2(void* self) { return self; }

// @f4 0x1402bbc30  bscore/BSTScatterTable.h:1591
namespace ns_BSTScatterTable_ctor_FinalizeDismembermentData {
struct TableSentinel;
// The marker that ends every chain of an empty table.
extern const TableSentinel BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    ScatterTableState* BSTScatterTable_ctor_FinalizeDismembermentData();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    const TableSentinel* sentinel;
    uint64_t unk18;
    void* entries;
};

// Sets the table up empty and returns it.
ScatterTableState* ScatterTableState::BSTScatterTable_ctor_FinalizeDismembermentData()
{
    capacity = 0;
    free = 0;
    good = 0;
    sentinel = &BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
    entries = 0;
    return this;
}
}   // namespace ns_BSTScatterTable_ctor_FinalizeDismembermentData

// @f4 0x1402bbc50  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_FinalizeDismembermentData {
extern uint8_t BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
// src: reasoned — initializes empty string-buffer storage and its default data
// pointer.
void *InitializeDefaultStringBuffer(void *buffer) {
  uint8_t *data = static_cast<uint8_t *>(buffer);
  *reinterpret_cast<uint64_t *>(data + 4) = 0;
  *reinterpret_cast<uint32_t *>(data + 0xC) = 0;
  *reinterpret_cast<void **>(data + 0x10) = &BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
  *reinterpret_cast<uint64_t *>(data + 0x20) = 0;
  return buffer;
}
}   // namespace ns_BSTScatterTableBase_ctor_FinalizeDismembermentData

// @f4 0x1402bbc70  shared/misc/handletypes.h:141
// src: REASONED initializes two fields from separate caller-provided inputs.
uint8_t* CopyInputsToDwordAt0AndQwordAt8(uint8_t* fields, const uint32_t* first, const uint64_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    *reinterpret_cast<uint64_t*>(fields + 8) = second[0];
    return fields;
}

// @f4 0x1402bbc80  bscore/BSTScatterTable.h:70
// src: REASONED initializes one value field and the fields supplied through both input pointers.
uint8_t* InitializeThreeInputsAt0And10And8(uint8_t* fields, uintptr_t value, const uint32_t* first, const uintptr_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    const uintptr_t extra = second[0];
    *reinterpret_cast<uint64_t*>(fields + 16) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = extra;
    return fields;
}

// @f4 0x1402bbca0  bscore/BSTScatterTable.h:1660
// Returns the object itself.
void* BSTScatterTableHeapAllocator_ctor(void* self) { return self; }

// @f4 0x1402bbcb0  bscore/BSTScatterTable.h:726
namespace ns_BSTScatterTableKernel_ctor_BSPointerHandle {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x4];
	unsigned __int64 u4;
	unsigned int uc;
	void** pVtable10;
};
#pragma pack(pop)
extern void* BSTScatterTableKernel_deadbeef_FinalizeDismembermentData[];

Object* BSTScatterTableKernel_ctor_BSPointerHandle(Object* apThis)
{
	apThis->u4 = 0;
	apThis->uc = 0;
	apThis->pVtable10 = BSTScatterTableKernel_deadbeef_FinalizeDismembermentData;
	return apThis;
}
}   // namespace ns_BSTScatterTableKernel_ctor_BSPointerHandle

// @f4 0x1402bbcd0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_NiPointer_bhkNPCollisionObject_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_NiPointer_bhkNPCollisionObject_ctor(BlockTree* tree)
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
}   // namespace ns_BSTScrapSet_NiPointer_bhkNPCollisionObject_ctor

// @f4 0x1402bbe30  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDismembermentManager();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDismembermentManager()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}

// @f4 0x1402bbe70  bscore/bstalignedheaparrayallocator.h:118
namespace ns_BSTAlignedHeapArrayAllocator_Allocator_ctor {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedHeapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedHeapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_Allocator_ctor

// @f4 0x1402bbec0  shared/tempeffects/BSDismember.h:491
namespace ns_BSDismembermentExtraData_ctor {
uint64_t NiExtraData_ctor();
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t NiExtraData_SetName(uint64_t, uint64_t);

extern unsigned char BSDismembermentExtraData_vftable[];
extern unsigned char BSDismembermentExtraData_sTag[];

uint64_t BSDismembermentExtraData_ctor(uint64_t self)
{
    NiExtraData_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSDismembermentExtraData_vftable);
    uint64_t loopValue1 = self + 0x18;
    uint32_t loopValue2 = 15;
    do {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    NiExtraData_SetName(self, reinterpret_cast<uintptr_t>(BSDismembermentExtraData_sTag));
    return self;
}
}   // namespace ns_BSDismembermentExtraData_ctor

// @f4 0x1402bbf30  bsshader/BSShaderMaterial.h:119
namespace ns_BSShaderMaterialExtraData_ctor {
struct StringPoolEntry;

struct NiExtraData {
    const void* dispatch;
    uint32_t refCount;
    BSFixedString name;
};

struct BSShaderMaterialExtraData : NiExtraData {
    void* material;
};

extern const void* const BSShaderMaterialExtraData_vftable[];
extern BSFixedString BSShaderMaterialExtraData_TagS;
NiExtraData* NiExtraData_ctor(NiExtraData* data);
void NiExtraData_SetName(NiExtraData* data, const BSFixedString& name);

// RTTI: BSShaderMaterialExtraData.
extern "C" BSShaderMaterialExtraData* BSShaderMaterialExtraData_ctor(BSShaderMaterialExtraData* data, BSShaderMaterial* apShaderMaterial)
{
    NiExtraData_ctor(data);
    data->dispatch = BSShaderMaterialExtraData_vftable;
    data->material = apShaderMaterial;
    NiExtraData_SetName(data, BSShaderMaterialExtraData_TagS);
    return data;
}
}   // namespace ns_BSShaderMaterialExtraData_ctor

// @f4 0x1402bbf90  shared/tempeffects/BSDismember.cpp:198
namespace ns_BSDismember_BoneMapEntry_ctor {
void BSFixedString_ctor_2(void* apThis);

void* BSDismember_BoneMapEntry_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace ns_BSDismember_BoneMapEntry_ctor

// @f4 0x1402bbfb0  shared/tempeffects/BSDismember.cpp:196
namespace ns_BSDismember_BoneMapEntry_ctor_2 {
void BSFixedString_ctor_char(void*, int);

void* BSDismember_BoneMapEntry_ctor_2(void* apArg1)
{
    BSFixedString_ctor_char(apArg1, 0);
    return apArg1;
}
}   // namespace ns_BSDismember_BoneMapEntry_ctor_2

// @f4 0x1402bc0a0  bscore/bstbtree.h:135
namespace ns_BSTBTreePolicy_EntryAccum_ctor_uint {
uint64_t BSFixedString_ctor_char(uint64_t, uint32_t);

uint64_t BSTBTreePolicy_EntryAccum_ctor_uint(uint64_t self)
{
    BSFixedString_ctor_char(self, 0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_uint

// @f4 0x1402bc330
namespace ns_BSDismember_SeveredLimbData_ctor {
struct SeveredLimbData
{
	volatile unsigned __int64 u0;
	char pad08[0x44];
	volatile unsigned int u4c;
	char pad50[0x3c];
	volatile unsigned int u8c;
};


SeveredLimbData* BSDismember_SeveredLimbData_ctor(SeveredLimbData* apThis)
{
	apThis->u4c = 0x3f800000;
	apThis->u0 = 0;
	apThis->u8c = 0x3f800000;
	return apThis;
}
}   // namespace ns_BSDismember_SeveredLimbData_ctor

// @f4 0x1402bc350  Havok/common/base/math/quaternion/hkQuaternionf.h:60
// Returns the object itself.
void* hkQuaternionf_ctor_BSDismember(void* self) { return self; }

// @f4 0x1402bc360  Havok/common/base/math/matrix/hkTransformf.inl:71
namespace ns_hkTransformf_ctor {
struct hkTransformf;
void hkRotationf_set(hkTransformf* object, void* arg, const __m128* position);

// Reasoned: sets the position (0x30) then finishes the setup.
struct hkTransformf
{
    hkTransformf* hkTransformf_ctor(void* arg, const __m128* position);

    uint8_t unk00[0x30];
    __m128  position; // 0x30
};

hkTransformf* hkTransformf::hkTransformf_ctor(void* q, const __m128* t)
{
    position = *t;
    hkRotationf_set(this, q, t);
    return this;
}
}   // namespace ns_hkTransformf_ctor

// @f4 0x1402bc390
namespace ns_BSScrapArray_NiNode_dtor {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NiNode_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiNodePtrArrayScrap::BSScrapArray_NiNode_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NiNode_dtor

// @f4 0x1402bc3c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_DismemberCSDataPtrArray::BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor

// @f4 0x1402bc400  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NiNode_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_dtor

// @f4 0x1402bc430  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSDismember {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long m_uiRefCount;                  // 0x08
};

struct Element
{
    NiRefObject* object;   // 0x00
    char pad[0xb8];

    ~Element() throw()
    {
        NiRefObject* obj = object;
        if (obj && AtomicDecrement(&obj->m_uiRefCount) == 0)
            obj->Destroy();
    }
};

class Allocator_BSTAlignedHeapArrayAllocatorBase_dtor
{
public:
    ~Allocator_BSTAlignedHeapArrayAllocatorBase_dtor() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct Base_BSTArrayBase_dtor : public BSTArrayBase
{
    ~Base_BSTArrayBase_dtor() throw();
};

class RefArray_BSTArray_dtor_BSDismember : public Allocator_BSTAlignedHeapArrayAllocatorBase_dtor, public Base_BSTArrayBase_dtor
{
public:
    ~RefArray_BSTArray_dtor_BSDismember() throw();
};

RefArray_BSTArray_dtor_BSDismember::~RefArray_BSTArray_dtor_BSDismember() throw()
{
    Element* entry = static_cast<Element*>(data);
    if (entry)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                entry->~Element();
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_dtor_BSDismember

// @f4 0x1402bc4b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x1402bc690  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSDismember {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct Node {
    BSFixedString keys[6];
    void* children[7];
    uint32_t count;
};

struct FreeNode {
    uint64_t pad[6];
    FreeNode* next;
};

class Tree {
public:
    void Clear();
    uint64_t pad0;
    uint32_t field_8;
    uint32_t field_c;
    Node* root;
    FreeNode* freeList;
};

void BSTBTreePolicy_ClearNode_BSDismember(Tree* t, void** child, uint32_t* out, bool flag);
void BSTObjectArenaScrapAlloc_Deallocate(Tree* t, void* node);
void BSTObjectArenaScrapAllocBase_dtor(Tree* t);

void Tree::Clear()
{
    Node* r = root;
    if (r) {
        uint32_t c = r->count;
        if (c) {
            void** child = r->children;
            BSFixedString* key = r->keys;
            uint32_t out;
            do {
                BSTBTreePolicy_ClearNode_BSDismember(this, child, &out, true);
                key->~BSFixedString();
                ++child;
                ++key;
                --c;
            } while (c);
            BSTBTreePolicy_ClearNode_BSDismember(this, child, &out, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        field_c -= 6;
    }
    (&root)[0] = nullptr;
    for (FreeNode* fn = freeList; fn; ) {
        FreeNode* cur = fn;
        fn = fn->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
    }
    field_8 = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSDismember

// @f4 0x1402bc7a0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_NiAVObject {


// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1402bc7a0
template <>
BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_NiAVObject

// @f4 0x1402bc8b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor {
struct Slot56 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block {
    Slot56 slots[0x380 / 0x38];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot56* writeCur;
    Slot56* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    inline void pop_block() {
        Block* blk = head;
        Block* next = blk->next;
        if (blk == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(blk);
        head = next;
    }
    void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor() {
    while (count != 0) {
        ++readCur;
        Slot56* end = reinterpret_cast<Slot56*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor

// @f4 0x1402bc9b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_dtor {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[16];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_dtor

// @f4 0x1402bcad0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_FinalizeDismembermentData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};
void BSTScatterTableKernel_NoOpFunctor_FinalizeDismembermentData(const uint32_t* key, void** value);

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* endMarker;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_dtor_FinalizeDismembermentData();
};

inline void FreeTableEntries(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor_FinalizeDismembermentData()
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_FinalizeDismembermentData(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeTableEntries(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_FinalizeDismembermentData

// @f4 0x1402bcc70
extern "C" void BSTAlignedHeapArrayAllocatorBase_dtor(void* self);
// src: PC_PDB_2019 0x1402bcc70
void BSTAlignedHeapArrayAllocator_Allocator_dtor(void* self) { BSTAlignedHeapArrayAllocatorBase_dtor(self); }

// @f4 0x1402bcc80  bscore/bstalignedheaparrayallocator.h:83
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_dtor {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = BSTArrayBase_IAllocatorFunctor_vftable;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_dtor

// @f4 0x1402bcc90  shared/tempeffects/BSDismember.h:492
namespace ns_BSDismembermentExtraData_dtor {
extern "C" void BSTArrayBase_dtor(void* base);        // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_Deallocate(void* allocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern "C" void NiExtraData_dtor(void* object);      // NiExtraData::~NiExtraData

struct NiAVObject {
    virtual void unk00();
    virtual void Release();
    volatile long refCount;  // 0x08
};

struct LimbArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

class BSDismembermentExtraData {
public:
    virtual ~BSDismembermentExtraData();  // src: PC_PDB_2019 0x1402bcc90
    char basePad[0x10];                   // vftable at 0, NiExtraData part up to 0x18
    LimbArray limbs[16];        // 0x18, 16 * 0x18
};

// src: PC_PDB_2019 0x1402bcc90
BSDismembermentExtraData::~BSDismembermentExtraData()
{
    LimbArray* array = limbs + 16;
    int index = 15;

    do {
        --array;
        NiAVObject** buffer = static_cast<NiAVObject**>(array->allocator.data);

        if (buffer != nullptr) {
            uint32_t count = array->base.size;
            if (count != 0) {
                uint64_t i = count;
                do {
                    NiAVObject* object = *buffer;
                    if (object != nullptr) {
                        uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    ++buffer;
                } while (--i != 0);
            }
            BSTArrayHeapAllocator_Deallocate(&array->allocator);
            array->base.size = 0;
        }

        BSTArrayBase_dtor(&array->base);
        BSTArrayHeapAllocator_dtor(&array->allocator);
    } while (--index >= 0);

    NiExtraData_dtor(this);
}
}   // namespace ns_BSDismembermentExtraData_dtor

// @f4 0x1402bcd50  bsshader/BSShaderMaterial.h:125
namespace ns_BSShaderMaterialExtraData_dtor {
extern "C" void* BSShaderMaterialExtraData_vftable;
extern "C" void NiExtraData_dtor(void* self);

struct BSShaderMaterialExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t m_kName_pData;
    BSShaderMaterial* pSecondaryMaterial;
};

extern "C" void BSShaderMaterialExtraData_dtor(BSShaderMaterialExtraData* self)
{
    self->vtable = &BSShaderMaterialExtraData_vftable;
    void* p = self->pSecondaryMaterial;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Deleter)(void*, int);
        Deleter fn = reinterpret_cast<Deleter>(vtbl[0]);
        fn(p, 1);
    }
    self->pSecondaryMaterial = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace ns_BSShaderMaterialExtraData_dtor

// @f4 0x1402bd0f0
namespace ns_BSDismember_SeveredLimbData_dtor {
// A reference-counted object that deletes itself through its second virtual function.
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer {
    ~RefPointer();

    NiRefObject* object;
};

RefPointer::~RefPointer()
{
    NiRefObject* released = object;
    if (released && _InterlockedDecrement(&released->m_uiRefCount) == 0)
        released->DeleteThis();
}
}   // namespace ns_BSDismember_SeveredLimbData_dtor

// @f4 0x1402bd110
namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_operator_assign {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* BSTPoint3_float_BSTPointDefaultOps_float_operator_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace ns_BSTPoint3_float_BSTPointDefaultOps_float_operator_assign

// @f4 0x1402bd130  bscore/bstpointbase.inl:43
namespace ns_BSTPoint3Base_float_operator_assign {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* BSTPoint3Base_float_operator_assign(TargetStruct* dest, TargetStruct* arPointBase)
{
    dest->unk00 = arPointBase->unk00;
    dest->unk04 = arPointBase->unk04;
    dest->unk08 = arPointBase->unk08;

    return dest;
}
}   // namespace ns_BSTPoint3Base_float_operator_assign

// @f4 0x1402bd150  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSShaderTextureSet_operator_assign_BSDismember(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1402bd190  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_BSDismember {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long referenceCount;
};

struct ObjectPtr {
    NiRefObject* pointer;

    ObjectPtr& NiPointer_BSSubIndexTriShape_operator_assign_BSDismember(const ObjectPtr& source);
};

ObjectPtr& ObjectPtr::NiPointer_BSSubIndexTriShape_operator_assign_BSDismember(const ObjectPtr& arPtr)
{
    NiRefObject* replacement = arPtr.pointer;
    NiRefObject* previous = pointer;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        pointer = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_assign_BSDismember

// @f4 0x1402bd1d0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSSubIndexTriShape_operator_assign_BSDismember_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x1402bd210  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_bhkNPCollisionObject_operator_assign_BSDismember(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1402bd270  shared/tempeffects/BSDismember.cpp:202
namespace ns_BSDismember_BoneMapEntry_operator_assign {
void BSFixedString_operator_assign(void* apThis);

void* BSDismember_BoneMapEntry_operator_assign(void* apThis)
{
	BSFixedString_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_BSDismember_BoneMapEntry_operator_assign

// @f4 0x1402bd290  bscore/bstscrapset.h:33
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** BSTScrapSet_Entry_operator_assign_NiPointer(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1402bd2d0  bscore/bstbtree.h:144
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_NiPointer {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A reference-counted pointer and a pointer-sized value; BSTBTreePolicy_EntryAccum_operator_assign_NiPointer is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuebd2d0
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08

	PointerWithValuebd2d0& BSTBTreePolicy_EntryAccum_operator_assign_NiPointer(const PointerWithValuebd2d0& a_source);
};

PointerWithValuebd2d0& PointerWithValuebd2d0::BSTBTreePolicy_EntryAccum_operator_assign_NiPointer(const PointerWithValuebd2d0& arRhs)
{
	NiRefObject* object = arRhs.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = arRhs.m_value;
	return *this;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_NiPointer

// @f4 0x1402bd320  bscore/bstbtree.h:144
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_uint {
void BSFixedString_operator_assign(void*);
void* BSTBTreePolicy_EntryAccum_operator_assign_uint(void* apArg1, void* arRhs)
{
    BSFixedString_operator_assign(apArg1);
    void* value = *(void**)((uintptr_t)arRhs + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_uint

// @f4 0x1402bd440  gamebryo/corelibs/nimain/nismartpointer.h:125
uint64_t NiPointer_BSGeometrySegmentData_operator_cast_BSGeometrySegmentData(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}

// @f4 0x1402bd450  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSShaderTextureSet_operator_cast_BSShaderTextureSet

// @f4 0x1402bd460  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_VATSCommand {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_VATSCommand(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_VATSCommand

// @f4 0x1402bd470  bscore/BSTObjectArena.h:511
namespace ns_BSTObjectArena_Iterator_operator_arrow_HavokBodySaveLoad {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_operator_arrow_HavokBodySaveLoad(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_Iterator_operator_arrow_HavokBodySaveLoad

// @f4 0x1402bd480  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_mul

// @f4 0x1402bd490  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_DismemberCSData_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_mul

// @f4 0x1402bd4a0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_NiNode_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_NiNode_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_NiNode_operator_mul

// @f4 0x1402bd4b0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_mul

// @f4 0x1402bd4c0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_mul

// @f4 0x1402bd4d0  bscore/BSTObjectArena.h:517
namespace ns_BSTObjectArena_Iterator_operator_mul_HavokBodySaveLoad {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_operator_mul_HavokBodySaveLoad(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_HavokBodySaveLoad

// @f4 0x1402bd4e0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_BSSubIndexTriShape_operator_inc

// @f4 0x1402bd4f0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSDismember_DismemberCSData_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSDismember_DismemberCSData_operator_inc

// @f4 0x1402bd500  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_NiNode_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_NiNode_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiNode_operator_inc

// @f4 0x1402bd510  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc {
struct Object
{
    Object& BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object& Object::BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc()
{
    value += 0xc0;
    return *this;
}
}   // namespace ns_BSTArrayIterator_BSDismember_SeveredLimbData_operator_inc

// @f4 0x1402bd520  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiPointer_BSSubIndexTriShape_operator_inc

// @f4 0x1402bd530  bscore/BSTObjectArena.h:491
// One block of a block chain; the next block follows the fixed-size payload.
// src: reasoned name (0x380-byte payload and a next link, as in BlockChain)
struct ChainBlock
{
    char payload[0x380];   // 0x000
    ChainBlock* next;      // 0x380
};

// A walk position: the current element and the block that holds it.
// src: reasoned name (BlockChain iterator)
struct ChainCursor
{
    char* pos;             // 0x00
    ChainBlock* block;     // 0x08
};

// Steps the cursor one element (0x38 bytes) forward, moving to the next block
// when the current one is exhausted.  src: reasoned name
ChainCursor* Advance(ChainCursor* cursor)
{
    ChainBlock* block = cursor->block;
    cursor->pos += 0x38;
    if (cursor->pos >= (char*)&block->next)
    {
        cursor->block = block->next;
        if (cursor->block != 0)
            cursor->pos = (char*)cursor->block;
    }
    return cursor;
}

// @f4 0x1402bd560  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy38ToBoundary700(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x38;
    const uintptr_t end = chunk + 0x700;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x1402bd590  bscore/BSTScatterTable.h:137
// Reasoned: a writer that stores a value through the pointer it holds (a visitor callback; always continues).
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData_Writer
{
    void** target;
    bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData(void* unused, void* const* value);
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData_Writer::BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_FinalizeDismembermentData(void* unused, void* const* value)
{
    *target = *value;
    return true;
}

// @f4 0x1402bd5a0  bscore/bstbtree.h:113
// Always reports the same state value.
int BSTBTreePolicy_NoOpFunctor_operator_call_NiPointer()
{
    return 1;
}

// @f4 0x1402bd5b0  bscore/bstbtree.h:113
// BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_uint_BSDismember_BSDismember: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_uint_BSDismember_BSDismember(void* self) { return 1; }

// @f4 0x1402bd5c0  bscore/bstbtree.h:114
// Does nothing (an empty override or callback).
void BSTBTreePolicy_NoOpFunctor_operator_call_BSFixedString_uint_BSDismember_BSDismember_2()
{
}

// @f4 0x1402bd5d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry::BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FinalizeDismembermentData

// @f4 0x1402bd620
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSTTuple_NiPointer_NiAVObject_bool_scalar_deleting_dtor {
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

NiRefObject** BSTTuple_NiPointer_NiAVObject_bool_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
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
}   // namespace ns_BSTTuple_NiPointer_NiAVObject_bool_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd690
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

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
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_scalar_deleting_dtor

// @f4 0x1402bd6e0
namespace ns_BSDismembermentExtraData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSDismembermentExtraData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismembermentExtraData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSDismembermentExtraData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDismembermentExtraData_scalar_deleting_dtor

// @f4 0x1402bd740
namespace ns_BSDismembermentLimbExtraData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSDismembermentLimbExtraData, vtable slot 0 is its scalar deleting destructor)
class BSDismembermentLimbExtraData
{
public:
	virtual ~BSDismembermentLimbExtraData() { NiExtraData_dtor(this); }

	void* BSDismembermentLimbExtraData_scalar_deleting_dtor(unsigned int flags);
};

void* BSDismembermentLimbExtraData::BSDismembermentLimbExtraData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSDismembermentLimbExtraData::~BSDismembermentLimbExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSDismembermentLimbExtraData_scalar_deleting_dtor

// @f4 0x1402bd7a0
namespace ns_BSShaderMaterialExtraData_scalar_deleting_dtor {
struct BSShaderMaterialExtraData;
struct BSShaderMaterial;

struct BSShaderMaterialExtraData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    BSShaderMaterial* pSecondaryMaterial; // +0x18
};

struct BSShaderMaterial
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSShaderMaterialExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiExtraData_dtor(void*);

void* BSShaderMaterialExtraData_scalar_deleting_dtor(BSShaderMaterialExtraData* apArg1, int apArg2)
{
    apArg1->m0 = BSShaderMaterialExtraData_vftable;
    if (apArg1->pSecondaryMaterial != 0)
    {
        apArg1->pSecondaryMaterial->vf0(1);
    }
    apArg1->pSecondaryMaterial = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace ns_BSShaderMaterialExtraData_scalar_deleting_dtor

// @f4 0x1402bd820
namespace ns_BSDismember_BoneMapEntry_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismember_BoneMapEntry_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFixedString_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDismember_BoneMapEntry_scalar_deleting_dtor

// @f4 0x1402bd880
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSDismember_DismemberCSData_scalar_deleting_dtor {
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

uint8_t* BSDismember_DismemberCSData_scalar_deleting_dtor(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x1f0);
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
}   // namespace ns_BSDismember_DismemberCSData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd8f0
namespace ns_BGSDismembermentManager_DismemberState_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSDismembermentManager_DismemberState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDismembermentManager_DismemberState_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSDismembermentManager_DismemberState_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSDismembermentManager_DismemberState_scalar_deleting_dtor

// @f4 0x1402bd950
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_NiPointer {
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

NiRefObject** BSTScrapSet_Entry_scalar_deleting_dtor_NiPointer(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_NiPointer
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd9c0
namespace ns_FinalizeDismembermentData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void FinalizeDismembermentData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FinalizeDismembermentData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    FinalizeDismembermentData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_FinalizeDismembermentData_scalar_deleting_dtor

// @f4 0x1402bda20
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSDismember_SeveredLimbData_scalar_deleting_dtor {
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

NiRefObject** BSDismember_SeveredLimbData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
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
}   // namespace ns_BSDismember_SeveredLimbData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bda90
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void VATSCommand_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VATSCommand_scalar_deleting_dtor(void* object, uint32_t flags)
{
    VATSCommand_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402bdb00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add {

class BSTArrayHeapAllocator
{
public:
    Form** entries;
    uint32_t capacity;
};

template<class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    explicit BSTArrayAllocatorFunctor(Allocator& source) : allocator(&source) {}

    virtual bool Allocate(uint32_t capacity, uint32_t elementSize);
    virtual bool Resize(uint32_t capacity, uint32_t preserveCount, uint32_t skipCount,
                        uint32_t copyOffset, uint32_t elementSize);

private:
    Allocator* allocator;
};

struct FormArray : BSTArrayHeapAllocator
{
    uint32_t size;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add(FormArray* array, Form* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(*array);
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->capacity, sizeof(Form*));
    if (index != uint32_t(-1))
    {
        Form** slot = array->entries + index;
        if (slot)
            *slot = aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Add

// @f4 0x1402bdb60  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_NiNode_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Add

// @f4 0x1402bdbc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSDismember {
extern void BSTArray_ConstructItems_SeveredLimbData(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSizeC0(uint8_t* fields, const void* aValue) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_SeveredLimbData(fields, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSDismember

// @f4 0x1402bdc30  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_NiAVObject_bool {
struct RefHolder {
    void* ptr;
    uint8_t flag;
};

struct RefSource {
    void* ptr;
    uint8_t flag;
};

struct RefCounted {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t refCount;
};

struct RefContainer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;
};

RefHolder* BSTObjectArena_Reserve_NiAVObject(RefContainer* container);

uint32_t BSTObjectArena_Add_NiAVObject_bool(RefContainer* container, RefSource* arElem)
{
    RefHolder* holder = BSTObjectArena_Reserve_NiAVObject(container);
    if (holder) {
        holder->ptr = arElem->ptr;
        RefCounted* counted = (RefCounted*)arElem->ptr;
        if (counted)
            _InterlockedIncrement((long*)&counted->unk08);
        holder->ptr = counted;
        holder->flag = arElem->flag;
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject_bool

// @f4 0x1402bdc80  bscore/BSTObjectArena.h:176
#pragma push_macro("LocalBSTObjectArenaHeapAlloc")
#pragma push_macro("LocalBSTObjectArena")
#pragma push_macro("LocalHavokBodySaveLoad")
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add {
// addr: 0x1402bdc80
// src: public symbol PC_PDB_2019 0x1402bdc80
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Add
// Shared/TempEffects/BSDismember.cpp
// Reserves a slot in the arena, copy-constructs the element into it and
// returns the index of the new element.


#define LocalHavokBodySaveLoad HavokBodySaveLoad
struct HavokBodySaveLoad
{
    NiPoint3 Pos;              // +0x00
    NiQuaternion Rot;          // +0x0C
    NiPoint3 LinVel;           // +0x1C
    NiPoint3 AngVel;           // +0x28
    char cFlags;                         // +0x34
    bool bComponentWritten[3];           // +0x35

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

#define LocalBSTObjectArenaHeapAlloc BSTObjectArenaHeapAlloc
struct LocalBSTObjectArenaHeapAlloc
{
};

#define LocalBSTObjectArena BSTObjectArena
template <class T, class Alloc, int PageSize>
class LocalBSTObjectArena
{
    friend unsigned int BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add(LocalBSTObjectArena<HavokBodySaveLoad, LocalBSTObjectArenaHeapAlloc, 16>* apThis, const HavokBodySaveLoad& arElem);

private:
    void* Reserve();

    char pad00[0x20];       // +0x00
    char* pCurrAddPos;      // +0x20
    char* pCurrHeadPos;     // +0x28
    unsigned int Size;      // +0x30
};

typedef LocalBSTObjectArena<HavokBodySaveLoad, LocalBSTObjectArenaHeapAlloc, 16> Arena;

unsigned int BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add(Arena* apThis, const HavokBodySaveLoad& arElem)
{
    new (apThis->Reserve()) HavokBodySaveLoad(arElem);
    return apThis->Size - 1;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Add
#pragma pop_macro("LocalBSTObjectArenaHeapAlloc")
#pragma pop_macro("LocalBSTObjectArena")
#pragma pop_macro("LocalHavokBodySaveLoad")

// @f4 0x1402bdd20  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BGSBodyPartDefs {
void* BSTObjectArena_Reserve_BGSBodyPartDefs(void*, void*);

int BSTObjectArena_Add_BGSBodyPartDefs(void* apArg1, void* arElem)
{
    void* result = BSTObjectArena_Reserve_BGSBodyPartDefs(apArg1, arElem);
    if (result != 0)
    {
        *(int*)result = *(int*)arElem;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_Add_BGSBodyPartDefs

// @f4 0x1402bdd50  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDismembermentManager

// @f4 0x1402bde10  shared/tempeffects/BSDismember.h:500
namespace ns_BSDismembermentExtraData_AddObjectForBodyPart {
// addr: 0x1402bde10
// src: reasoned from disassembly and shared BSTArray RTTI

struct NiAVObject { uint8_t pad[8]; long refs; };
struct Group : public BSTArrayHeapAllocator { BSTArrayBase base; };
    struct BSDismembermentExtraData { uint8_t pad[0x18]; Group groups[1];
    void AddObjectForBodyPart(int32_t limb, NiAVObject* obj);
};

void BSDismembermentExtraData::AddObjectForBodyPart(int32_t aeBodyPart, NiAVObject* apObject)
{
    Group* g = &groups[aeBodyPart];
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(g);
    uint32_t index = g->base.AddUninitialized(functor, g->capacity, 8);
    if (index != 0xffffffff) {
        NiAVObject** slot = (NiAVObject**)g->data + index;
        if (slot) {
            *slot = apObject;
            if (apObject) _InterlockedIncrement(&apObject->refs);
        }
    }
}
}   // namespace ns_BSDismembermentExtraData_AddObjectForBodyPart

// @f4 0x1402bde80  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSDismember(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x1402bdec0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_AddUninitialized {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1402bdf00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SeveredLimbData {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSizeC0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
}
}   // namespace ns_BSTArray_AddUninitialized_SeveredLimbData

// @f4 0x1402bdf40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSSubIndexTriShape {
struct NiPointerBSSubIndexTriShape;  // NiPointer<BSSubIndexTriShape>

// BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSSubIndexTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSSubIndexTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSSubIndexTriShape>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSSubIndexTriShape

// @f4 0x1402bdf80  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer {
struct bhkNPCollisionObject
{
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BindingSlots
{
    bhkNPCollisionObject* objects[6];
    void* contexts[7];
};

struct ObjectBinding
{
    bhkNPCollisionObject* object;
    void* context;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer(const BindingSlots& source, uint32_t index);
};

void ObjectBinding::BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer(const BindingSlots& apNode, uint32_t auiIndex)
{
    bhkNPCollisionObject* previous = object;
    if (previous && !_InterlockedDecrement(&previous->m_uiRefCount))
        previous->DeleteThis();

    memcpy_s(&object, sizeof(object), &apNode.objects[auiIndex], sizeof(object));
    context = apNode.contexts[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_NiPointer

// @f4 0x1402bdfe0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember {
struct EntryPair
{
    uint64_t key;
    uint64_t value;
};

struct EntryTable
{
    uint64_t keys[6];
    uint64_t values[7];
};

void BSFixedString_dtor(EntryPair* entry);

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember(EntryPair* entry, const EntryTable* apNode, uint32_t auiIndex)
{
    BSFixedString_dtor(entry);
    memcpy_s(&entry->key, sizeof(entry->key), &apNode->keys[auiIndex], sizeof(entry->key));
    entry->value = apNode->values[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSDismember

// @f4 0x1402be030  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_FinalizeDismembermentData

// @f4 0x1402be080  bscore/bstalignedheaparrayallocator.h:86
uint64_t BSTAlignedHeapArrayAllocatorBase_Allocate(uint64_t, uint8_t, uint32_t, uint32_t);

uint64_t BSTAlignedHeapArrayAllocator_AllocatorFunctor_Allocate(uint64_t self, uint64_t auiSize, uint64_t auiElemSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    return BSTAlignedHeapArrayAllocatorBase_Allocate(value1, 16, static_cast<uint32_t>(auiSize), static_cast<uint32_t>(auiElemSize));
}

// @f4 0x1402be1a0  bscore/BSTObjectArena.h:554
struct BlockIterator {
    char* current;
    void* block;

    BlockIterator(char* current, void* block) : current(current), block(block) {}
    BlockIterator(const BlockIterator& other) : current(other.current), block(other.block) {}
};

// A chain of fixed-size blocks; the last pointer of each block links to the next one.
struct BlockChain {
    void* firstBlock;
    void* unknown08;
    char* currentBlock;
    void* unknown18;
    char* start;
    char* current;

    char* GetStart() const
    {
        char* at = start;
        if (currentBlock) {
            char** link = reinterpret_cast<char**>(currentBlock + 0x380);
            if (at >= reinterpret_cast<char*>(link) && *link)
                at = *link;
        }
        return at;
    }

    BlockIterator GetPosition() const;
};

// src: reasoned name (returns the position of the chain's cursor, stepping into the next block at a block's end)
BlockIterator BlockChain::GetPosition() const
{
    return current == start ? BlockIterator(GetStart(), 0)
                            : BlockIterator(firstBlock ? current : 0, firstBlock);
}

// @f4 0x1402be210  bscore/BSTObjectArena.h:554
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x1402be290  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Clear {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_DismemberCSDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_Clear

// @f4 0x1402be2c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_NiNode_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_NiNode_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_Clear

// @f4 0x1402be2f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSDismember {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long m_uiRefCount;                  // 0x08
};

struct Element
{
    NiRefObject* object;   // 0x00
    char pad[0xb8];
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array) throw();

struct Array
{
    void BSTArray_Clear_BSDismember(bool freeMemory);

    Element* data;        // 0x00
    char pad[8];
    uint32_t size;                  // 0x10
};

void Array::BSTArray_Clear_BSDismember(bool abFreeMemory)
{
    Element* it = data;
    if (it) {
        uint32_t count = size;
        if (count) {
            for (uint64_t n = count; n; --n, ++it) {
                NiRefObject* obj = it->object;
                if (obj && AtomicDecrement(&obj->m_uiRefCount) == 0)
                    obj->Destroy();
            }
        }
        if (abFreeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(this);
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSDismember

// @f4 0x1402be370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x1402be3f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_NiAVObject {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    uint64_t tailData[1];
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[16];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_NiAVObject

// @f4 0x1402be540  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear {
// addr: 0x1402be540
// src: reasoned name: pool clear / release

struct Node {
    uint8_t data[0x380];
    Node* next;
};

struct Pool {
    Node* head;      // 0x00
    void* sentinel;           // 0x08
    Node* end;       // 0x10
    Node* freeList;  // 0x18
    void* field20;            // 0x20
    uint8_t* cursor;          // 0x28
    int32_t count;            // 0x30
};

void BSTObjectArenaHeapAlloc_Deallocate(Pool* self, Node* item);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear(Pool* self, bool abFreeMemory)
{
    Node* node;
    Node* next;

    while (self->count != 0) {
        node = self->head;
        self->cursor += 0x38;
        Node** nextp = &node->next;
        if (self->cursor >= (uint8_t*)nextp) {
            next = *nextp;
            if (node == self->end) {
                self->field20 = 0;
                self->cursor = 0;
                self->sentinel = self;
                self->end = 0;
            } else {
                self->cursor = (uint8_t*)next;
            }
            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(self, node);
            } else {
                *nextp = self->freeList;
                self->freeList = self->head;
            }
            self->head = next;
        }
        --self->count;
    }

    while (self->head != 0) {
        next = self->head->next;
        if (self->head == self->end) {
            self->field20 = 0;
            self->cursor = 0;
            self->sentinel = self;
            self->end = 0;
        } else {
            self->cursor = (uint8_t*)next;
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(self, self->head);
        } else {
            self->head->next = self->freeList;
            self->freeList = self->head;
        }
        self->head = next;
    }

    self->end = 0;
    self->field20 = 0;
    self->cursor = 0;
    self->sentinel = self;

    if (abFreeMemory && self->freeList != 0) {
        do {
            node = self->freeList;
            next = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, self->freeList);
            self->freeList = next;
        } while (self->freeList != 0);
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Clear

// @f4 0x1402be670  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Clear {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[16];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Clear

// @f4 0x1402be7c0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDismembermentManager

// @f4 0x1402be800  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTTuple_NiPointer_NiAVObject_16 {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One 16-byte entry of the queue: a reference-counted pointer and an 8-byte value.
struct PointerQueueEntryE800
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08
};

// One page of the queue: 16 entries, then the link to the next page.
struct PointerQueuePageE800
{
	PointerQueueEntryE800  m_items[16];  // 000
	PointerQueuePageE800*  m_next;       // 100
};

struct PointerQueueE800;

void BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16(PointerQueueE800* a_queue, bool a_arg);

// A queue of 16-byte entries kept in pages; BSTObjectArena_ClearFront_BSTTuple_NiAVObject_16 drops the front entry.
struct PointerQueueE800
{
	PointerQueuePageE800*  m_frontPage;  // 00
	void*                  unk08;        // 08
	void*                  unk10;        // 10
	void*                  unk18;        // 18
	void*                  unk20;        // 20
	PointerQueueEntryE800* m_front;      // 28
	int                    m_count;      // 30

	void BSTObjectArena_ClearFront_BSTTuple_NiAVObject_16(bool a_arg);
};

void PointerQueueE800::BSTObjectArena_ClearFront_BSTTuple_NiAVObject_16(bool abFreeMemory)
{
	m_front->m_object.Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 16) {
		BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16(this, abFreeMemory);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTTuple_NiPointer_NiAVObject_16

// @f4 0x1402be860  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront {
struct MessageSlot
{
    uint64_t payload[7];
};

struct MessageBlock
{
    MessageSlot messages[16];
    MessageBlock* next;
};

struct MessageQueue
{
    MessageBlock* head;
    MessageBlock** tailLink;
    MessageBlock* tail;
    MessageBlock* reusable;
    MessageSlot* writeCursor;
    MessageSlot* readCursor;
    uint32_t size;
};

void BSTObjectArenaHeapAlloc_Deallocate(MessageQueue* queue, MessageBlock* block);

void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront(MessageQueue* queue, bool abFreeMemory)
{
    ++queue->readCursor;
    MessageBlock* block = queue->head;
    if (queue->readCursor >= block->messages + 16)
    {
        MessageBlock* next = block->next;
        if (block == queue->tail)
        {
            queue->tailLink = &queue->head;
            queue->writeCursor = 0;
            queue->readCursor = 0;
            queue->tail = 0;
        }
        else
        {
            queue->readCursor = next->messages;
        }

        if (abFreeMemory)
        {
            BSTObjectArenaHeapAlloc_Deallocate(queue, block);
        }
        else
        {
            block->next = queue->reusable;
            queue->reusable = queue->head;
        }
        queue->head = next;
    }
    --queue->size;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_ClearFront

// @f4 0x1402be8f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
uint64_t BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSTObjectArena_ClearFront_NiAVObject_BSTObjectArenaHeapAlloc_16(uint64_t self, uint8_t abFreeMemory)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<NiRefObject*>(value201)->DeleteThis();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(self + 0x28) = (*reinterpret_cast<const uint64_t*>(self + 0x28) + 8);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value521 < (value401 - 0xffffffffffffff80ULL)) {
        *reinterpret_cast<uint32_t*>(self + 0x30) = (*reinterpret_cast<const uint32_t*>(self + 0x30) - 1);
        return (value401 - 0xffffffffffffff80ULL);
    } else {
        const uint64_t callResult651 = BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        *reinterpret_cast<uint32_t*>(self + 0x30) = (*reinterpret_cast<const uint32_t*>(self + 0x30) - 1);
        return callResult651;
    }
}
}   // namespace ns_BSTObjectArena_ClearFront_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16

// @f4 0x1402be950  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_NiPointer {
struct Chunk
{
    void* entries[6];
    Chunk* nextFree;
};

struct ChunkPool
{
    void* allocator;
    uint32_t liveCount;
    uint32_t allocatedCount;
    Chunk* root;
    Chunk* freeList;
};

void BSTBTreePolicy_ClearNode_NiPointer(ChunkPool* pool, Chunk** root, uint32_t* traversalState, bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(ChunkPool* pool, Chunk* chunk);

void BSTBTreePolicy_ClearImpl_NiPointer(ChunkPool* pool, bool releaseStorage)
{
    uint32_t traversalState;
    BSTBTreePolicy_ClearNode_NiPointer(pool, &pool->root, &traversalState, releaseStorage);
    if (releaseStorage)
    {
        Chunk* chunk = pool->freeList;
        while (chunk)
        {
            Chunk* released = chunk;
            chunk = chunk->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(pool, released);
        }
    }
    pool->liveCount = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_NiPointer

// @f4 0x1402be9b0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSDismember {
extern void BSTBTreePolicy_ClearNode_BSDismember(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSDismember(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSDismember(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSDismember

// @f4 0x1402bea50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_FinalizeDismembermentData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_FinalizeDismembermentData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_FinalizeDismembermentData

// @f4 0x1402beaa0  bscore/bstalignedheaparrayallocator.h:95
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate {
class PinnedArrayAllocator;
void BSTAlignedHeapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedHeapArrayAllocatorBase_Deallocate(allocator);
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate

// @f4 0x1402beab0  game/ai/combat/VATS.h:59
namespace ns_VATSCommand_DecRef {
extern void HitData_ClearVATSCommand(void *state);
// src: reasoned release of a self-owned reference and its atomic count.
long ReleaseSelfOwnedReference(void *state) {
  uint8_t *data = static_cast<uint8_t *>(state);
  if (*reinterpret_cast<const uint32_t *>(data) == 2 &&
      *reinterpret_cast<void *const *>(data + 0x98) == state)
    HitData_ClearVATSCommand(data + 0x20);
  return _InterlockedDecrement(reinterpret_cast<long *>(data));
}
}   // namespace ns_VATSCommand_DecRef

// @f4 0x1402beaf0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_NiPointer {
struct Entry
{
    uint8_t unknown000[0x30];
    Entry* unknown030;
    uint8_t unknown038[0x30];
    int32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0xc];
    int32_t unknown00c;
    uint8_t unknown010[0x8];
    Entry* unknown018;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object*, Entry*, bool);

void BSTBTreePolicy_DeleteNode_NiPointer(Object* object, Entry* apNode, bool abFreeMemory)
{
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, apNode, abFreeMemory);
        object->unknown00c -= 6;
        return;
    }
    Entry* previous = object->unknown018;
    apNode->unknown068 = 0;
    apNode->unknown030 = previous;
    object->unknown018 = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_NiPointer

// @f4 0x1402beb30  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSDismember {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSDismember(void* apArg1, void* apNode, uint8_t abFreeMemory)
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
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSDismember

// @f4 0x1402beba0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSDismember {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct Slot
{
    NiRefObject* object;
    uint8_t refCount[0xb8];
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_DestructItems_BSDismember(SlotArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot* slot = &array->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        NiRefObject* object = slot->object;
        if (object && _InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
            object->DeleteThis();
        ++slot;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSDismember

// @f4 0x1402bebf0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSSubIndexTriShape {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_BSSubIndexTriShape(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSSubIndexTriShape

// @f4 0x1402bee90  shared/tempeffects/BSDismember.cpp:397
namespace ns_BSDismember_FindRootFunctor_DoFind {
class NiNode;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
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


namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class NiNode : public NiAVObject
{
public:
    template<class F> BSContainer::ForEachResult ForEachChild(const F& visit) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
            if (child)
                result = visit(child);
        }
        return result;
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};


template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTreePolicy : public Alloc
{
    struct Node;
    struct NoOpFunctor {};
    unsigned int size;  // inferred entry count
    unsigned int capacity;  // inferred allocated entry capacity
    Node* pRoot;
    template<class F> static bool Search(const Node*, const K&, F&);
public:
    bool Contains(const K& key) const
    {
        NoOpFunctor f;
        if (pRoot)
            return Search(pRoot, key, f);
        return false;
    }
};

template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTree : public BSTBTreePolicy<K,V,Entry,Alloc,MaxSize,Flags> {};

namespace BSDismember
{
    struct BoneMapEntry;
    class FindRootFunctor
    {
        BSTBTree<BSFixedString,unsigned int,BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>& rMap;
        NiNode* pRoot;
        unsigned int RootCount;
        bool DoFind(NiNode* apNode);
    };
}

// src: PC_PDB_2019 0x1402bee90
bool BSDismember::FindRootFunctor::DoFind(NiNode* apNode)
{
    unsigned int count = 0;
    apNode->ForEachChild([&](NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && DoFind(node))
            ++count;
        return BSContainer::Continue;
    });

    bool found = rMap.Contains(apNode->m_kName);
    if (found || count > 1 || (count == 1 && RootCount == 0))
    {
        pRoot = apNode;
        RootCount = count;
    }
    return found;
}
}   // namespace ns_BSDismember_FindRootFunctor_DoFind

// @f4 0x1402bf000  shared/tempeffects/BSDismember.cpp:385
uint64_t BSDismember_FindRootFunctor_DoFind();

uint64_t BSDismember_FindRootFunctor_Find(uint64_t self, uint64_t apNode)
{
    if (!(apNode == 0)) {
        BSDismember_FindRootFunctor_DoFind();
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        return value2;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    return value1;
}

// @f4 0x1402bf060  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSDismember_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSDismember_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSDismember_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSDismember_2

// @f4 0x1402bf0c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_FinalizeDismembermentData {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_FinalizeDismembermentData(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_FinalizeDismembermentData

// @f4 0x1402bf190  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values FinalizeDismembermentData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel::BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData

// @f4 0x1402bf200  shared/tempeffects/BSDismember.h:486
namespace ns_BSDismembermentExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDismembermentExtraData_ms_RTTI;

class BSDismembermentExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentExtraData::GetRTTI() const
{
    return &BSDismembermentExtraData_ms_RTTI;
}
}   // namespace ns_BSDismembermentExtraData_GetRTTI

// @f4 0x1402bf210  shared/tempeffects/BSDismember.h:451
namespace ns_BSDismembermentLimbExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDismembermentLimbExtraData_ms_RTTI;

class BSDismembermentLimbExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentLimbExtraData::GetRTTI() const
{
    return &BSDismembermentLimbExtraData_ms_RTTI;
}
}   // namespace ns_BSDismembermentLimbExtraData_GetRTTI

// @f4 0x1402bf220  bsshader/BSShaderMaterial.h:116
namespace ns_BSShaderMaterialExtraData_GetRTTI {
class NiRTTI;
extern const NiRTTI BSShaderMaterialExtraData_ms_RTTI;

class BSShaderMaterialExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

const NiRTTI* BSShaderMaterialExtraData::GetRTTI() const
{
    return &BSShaderMaterialExtraData_ms_RTTI;
}
}   // namespace ns_BSShaderMaterialExtraData_GetRTTI

// @f4 0x1402bf230  gamebryo/corelibs/nimain/NiMatrix3.inl:154
namespace ns_NiMatrix3_GetRow_BSDismember {
// Reasoned: three parallel arrays of four; reads all three values at an index.
struct NiMatrix3
{
    void NiMatrix3_GetRow_BSDismember(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const;

    uint32_t first[4];  // 0x00
    uint32_t second[4]; // 0x10
    uint32_t third[4];  // 0x20
};

void NiMatrix3::NiMatrix3_GetRow_BSDismember(uint32_t uiRow, uint32_t* f0, uint32_t* f1, uint32_t* f2) const
{
    *f0 = first[uiRow];
    *f1 = second[uiRow];
    *f2 = third[uiRow];
}
}   // namespace ns_NiMatrix3_GetRow_BSDismember

// @f4 0x1402bf250  gamebryo/corelibs/nimain/NiMatrix3.inl:143
namespace ns_NiMatrix3_GetRow_NiPoint3 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
    void GetRow(uint32_t column, NiPoint3* out) const;
};

// Copies one column of the matrix into the point.
void NiMatrix3::GetRow(uint32_t uiRow, NiPoint3* row) const
{
    row->x = entry[0][uiRow];
    row->y = entry[1][uiRow];
    row->z = entry[2][uiRow];
}
}   // namespace ns_NiMatrix3_GetRow_NiPoint3

// @f4 0x1402bf270  shared/tesforms/gameplay/BGSCameraShot.h:158
// Stand-in for the pointed-to type until include/ defines it.
struct BGSCameraShot {
    uint8_t unknown0[104];
    int Data_eTarget;
    int GetTargetObject();
};

// Reads the value through argument 1.
int BGSCameraShot::GetTargetObject() { return Data_eTarget; }

// @f4 0x1402bf280  shared/tempeffects/BSDismember.h:474
namespace ns_BSDismembermentLimbExtraData_GetValue {
// Stand-in for the pointed-to type until include/ defines it.
struct BSDismembermentLimbExtraData {
    uint8_t unknown0[24];
    int iValue;
    int GetValue();
};

// Reads the value through argument 1.
int BSDismembermentLimbExtraData::GetValue() { return iValue; }
}   // namespace ns_BSDismembermentLimbExtraData_GetValue

// @f4 0x1402bf290  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSDismember(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1402bf2b0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember_2 {
// Forward declarations for types not in shared headers
struct FinalizeDismembermentData; // src: PDB 1.10.155

struct BSUntypedPointerHandle_21_5 // src: PDB 1.10.155
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR // src: PDB 1.10.155
    : BSUntypedPointerHandle_21_5
{
};

struct BSTScatterTableDefaultKVStorage_REFR_FinalizeDism // src: PDB 1.10.155
{
    BSPointerHandle_TESObjectREFR Key;
    FinalizeDismembermentData* Value;
};

struct __declspec(align(8)) BSTScatterTableEntry_REFR_FinalizeDism // src: PDB 1.10.155
    : BSTScatterTableDefaultKVStorage_REFR_FinalizeDism
{
    BSTScatterTableEntry_REFR_FinalizeDism* pNext;
};

struct BSTScatterTableKernel_REFR_FinalizeDism // src: PDB 1.10.155
{
    char pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_REFR_FinalizeDism* pTerminator;

    const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_HashToEntry_BSDismember_2(
        const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
        unsigned int auiHashValue);
};

// HashToEntry: compute the bucket slot for the given hash value // src: PDB 1.10.155
const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_REFR_FinalizeDism::BSTScatterTableKernel_HashToEntry_BSDismember_2(
    const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
    unsigned int auiHashValue)
{
    return &apTable[auiHashValue & (this->uiSize - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember_2

// @f4 0x1402bf2d0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_FinalizeDismembermentData(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1402bf2e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSDismember {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, aiReserveSize, 0xc0);
}
}   // namespace ns_BSTArray_InitialReserve_BSDismember

// @f4 0x1402bf340  gamebryo/corelibs/nimain/NiMatrix3.inl:316
namespace ns_NiMatrix3_Inverse_BSDismember {
uint64_t NiMatrix3_Inverse_Workshop();

uint64_t NiMatrix3_Inverse_BSDismember(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiMatrix3_Inverse_Workshop();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return arg2;
    }
    _mm_store_ps(reinterpret_cast<float*>(arg2), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x10), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x20), _mm_setzero_ps());
    return arg2;
}
}   // namespace ns_NiMatrix3_Inverse_BSDismember

// @f4 0x1402bf370  gamebryo/corelibs/nimain/NiTransform.h:272
namespace ns_NiTransform_InvertNonUniform {
struct NiMatrix3
{
    float row[3][4];
};

struct __declspec(align(16)) AlignedVector3
{
    float x;
    float y;
    float z;
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    Vector3 translation;
    float m_fScale;
    void InvertNonUniform(NiTransform& inverse) const;
};

void NiMatrix3_Inverse_Workshop(const NiMatrix3* input, NiMatrix3* inverse);

void NiTransform::InvertNonUniform(NiTransform& arDest) const
{
    NiMatrix3_Inverse_Workshop(&m_Rotate, &arDest.m_Rotate);
    const float inverseScale = 1.0f / m_fScale;
    arDest.m_fScale = inverseScale;

    const float x = -translation.x;
    const float y = -translation.y;
    const float z = -translation.z;
    const NiMatrix3& matrix = arDest.m_Rotate;

    AlignedVector3 rotated;
    rotated.x = y * matrix.row[1][0] + x * matrix.row[0][0] + z * matrix.row[2][0];
    rotated.y = y * matrix.row[1][1] + x * matrix.row[0][1] + z * matrix.row[2][1];
    rotated.z = y * matrix.row[1][2] + x * matrix.row[0][2] + z * matrix.row[2][2];

    // Only the three coordinate lanes are stored. The fourth lane is padding.
    const __m128 translated = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_load1_ps(&inverseScale));
    arDest.translation.x = translated.m128_f32[0];
    arDest.translation.y = translated.m128_f32[1];
    arDest.translation.z = translated.m128_f32[2];
}
}   // namespace ns_NiTransform_InvertNonUniform

// @f4 0x1402bf470  gamebryo/corelibs/nimain/NiMatrix3.inl:510
namespace ns_NiMatrix3_MakeYRotation {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR1;
extern "C" const __m128 DirectX_g_XMNegateZ;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationY_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX_ M;
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}


class NiMatrix3 {
public:
    void MakeYRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1402bf470
void NiMatrix3::MakeYRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationY_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace ns_NiMatrix3_MakeYRotation

// @f4 0x1402bf4e0  bscore/bstbtree.h:952
// BSTBTreePolicy_MoveToNode_NiPointer: copies count items from one block to another, from and to the given indices, in both of the block's
// parallel arrays of seven 8-byte items. The block is a private stand-in; the item type is known only by its width.

struct ItemBlock
{
    uint64_t first[7];
    uint64_t second[7];
};

void BSTBTreePolicy_MoveToNode_NiPointer(ItemBlock* target, uint32_t targetIndex, const ItemBlock* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        size_t size = count * sizeof(uint64_t);
        memcpy_s(&target->first[targetIndex], size, &source->first[sourceIndex], size);
        memcpy_s(&target->second[targetIndex], size, &source->second[sourceIndex], size);
    }
}

// @f4 0x1402bf560  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSDismember(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x1402bf5e0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_NiPointer {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_NiPointer(void* pool)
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
}   // namespace ns_BSTBTreePolicy_NewNode_NiPointer

// @f4 0x1402bf630  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSDismember {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSDismember(void* pool)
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
}   // namespace ns_BSTBTreePolicy_NewNode_BSDismember

// @f4 0x1402bf680  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDismembermentManager {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDismembermentManager

// @f4 0x1402bf730  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_FinalizeDismembermentData()
{
}

// @f4 0x1402bf740  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_NiAVObject(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1402bf750  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x380); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd

// @f4 0x1402bf760  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x700); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1402bf770  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd

// @f4 0x1402bf780  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BGSBodyPartDefs {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BGSBodyPartDefs(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_PageEnd_BGSBodyPartDefs

// @f4 0x1402bf790  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_NiAVObject(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1402bf7a0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x380); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT

// @f4 0x1402bf7b0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x700); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1402bf7c0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT(Obj* apPage) { return (Obj*)(apPage + 0x80); }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT

// @f4 0x1402bf7d0  bscore/bstalignedheaparrayallocator.h:57
namespace ns_BSTAlignedHeapArrayAllocatorBase_QAllocSize {
// Stand-in for the pointed-to type until include/ defines it.
struct BSTAlignedHeapArrayAllocatorBase {
    uint8_t unknown0[8];
    int iAllocSize;
    int QAllocSize();
};

// Reads the value through argument 1.
int BSTAlignedHeapArrayAllocatorBase::QAllocSize() { return iAllocSize; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QAllocSize

// @f4 0x1402bf7e0  gamebryo/corelibs/nimain/BSSkinInstance.h:146
namespace ns_BSSkin_Instance_QBones {
struct Instance {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QBones();
};

void* Instance::QBones() {
    return &unk10;
}
}   // namespace ns_BSSkin_Instance_QBones

// @f4 0x1402bf7f0  bscore/bstalignedheaparrayallocator.h:40
namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismember {
// Stand-in for the pointed-to type until include/ defines it.
struct BSTAlignedHeapArrayAllocatorBase {
    uint64_t pBuffer;
    uint64_t QBuffer();
};

// Reads the value through argument 1.
uint64_t BSTAlignedHeapArrayAllocatorBase::QBuffer() { return pBuffer; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismember

// @f4 0x1402bf800  shared/tempeffects/BSDismember.h:669
namespace ns_BGSDismembermentManager_DismemberStateRing_QCommitted {
struct DismemberStateRing {
    char m_pad_0x0[0x8240];
    void* Committed;
    void* QCommitted();
};

void* DismemberStateRing::QCommitted() { return Committed; }
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_QCommitted

// @f4 0x1402bf810  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_FinalizeDismembermentData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData(void*);

void BSTHashMapBase_QContainsKey_FinalizeDismembermentData(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_FinalizeDismembermentData

// @f4 0x1402bf820  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSDismember {

namespace BSDismember {
struct BoneMapEntry;
}

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoneMapPolicy;
typedef BSTHashMapTraits<BSFixedString, unsigned int, BoneMapPolicy> BoneMapTraits;

// src: PC_PDB_2019 0x1402bf820
template <>
bool BSTHashMapBase<BoneMapTraits>::QContainsKey(const BSFixedString& aKey) const {
    return QContainsKeyImpl(aKey);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSDismember

// @f4 0x1402bf840  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_FinalizeDismembermentData {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_FinalizeDismembermentData(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_FinalizeDismembermentData

// @f4 0x1402bf8c0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData {
struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[0xc];
    HashEntry* next;        // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData(HashTable* table, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* entry = Find(table, table->entries, hash, aKey);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_FinalizeDismembermentData

// @f4 0x1402bfb90  bscore/bstalignedheaparrayallocator.h:92
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void BSTAlignedHeapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate(Object* object, uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTAlignedHeapArrayAllocatorBase_Reallocate(object->target, 0x10, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize);
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate

// @f4 0x1402bfbc0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_FinalizeDismembermentData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSDismember_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_FinalizeDismembermentData(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSDismember_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_FinalizeDismembermentData
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402bfcd0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_VATSCommand_Release {
// Drops a reference to a counted object (count at +0): when only it and its own self-reference (+0x98 == this)
// remain, the self-reference is broken first (HitData_ClearVATSCommand on +0x20); the last release destroys it
// (VATSCommand_dtor) and frees it to the MemoryManager. Real names unknown.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct HitData
{
    void HitData_ClearVATSCommand() throw();
};

struct VATSCommand
{
    ~VATSCommand() { VATSCommand_dtor(); }
    void VATSCommand_dtor() throw();

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }

    long uiRefCount;                 // 00
    char unk04[0x20 - 0x04];
    HitData hitData;    // 20
    char unk21[0x98 - 0x21];
    VATSCommand* hitData_spVATSCommand;        // 98
};

void Release(VATSCommand* apPtr)
{
    if (apPtr) {
        if (apPtr->uiRefCount == 2 && apPtr->hitData_spVATSCommand == apPtr)
            apPtr->hitData.HitData_ClearVATSCommand();
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_VATSCommand_Release

// @f4 0x1402bfd60  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_FinalizeDismembermentData {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(void* table, void* buckets, uint32_t hash, const uint32_t* key, uint64_t& value);

// The counted table sits at 0x08 of the owner; its bucket block is at table+0x20.  src: reasoned name
struct InnerTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// The owner of the counted table.  src: reasoned name
struct TableOwner {
    char pad00[8];
    InnerTable table;  // 0x08
};

// Inserts the value under the key's hash.  src: reasoned name
void TableOwner_Insert(TableOwner* self, const uint32_t* aKey, uint64_t value)
{
    InnerTable* table = &self->table;

    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    uint64_t entry = value;
    BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(table, table->buckets, hash, aKey, entry);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_FinalizeDismembermentData

// @f4 0x1402bfdc0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_FinalizeDismembermentData {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_FinalizeDismembermentData(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_FinalizeDismembermentData

// @f4 0x1402bfdf0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_FinalizeDismembermentData {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool BSTScatterTableBase_RemoveAtImpl_FinalizeDismembermentData(void* table, const uint32_t* aKey, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x20);
    void* tmp = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_FinalizeDismembermentData(table, entries, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_FinalizeDismembermentData

// @f4 0x1402bfe50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x100];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16(Queue* q, bool abFreeMemory) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_NiPointer_NiAVObject_16

// @f4 0x1402bfed0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_16 {
// Intrusive singly-linked list bookkeeping: takes the head node of the live
// list (link at node+0x380), optionally releases it through the shared heap
// object, otherwise moves it onto the spare list kept in the same header.

struct Node {
    unsigned __int64 unk000;  // +0x000
    unsigned __int64 unk008;  // +0x008
    unsigned __int64 unk010;  // +0x010
    unsigned __int64 unk018;  // +0x018
    unsigned __int64 unk020;  // +0x020
    unsigned __int64 unk028;  // +0x028
    unsigned __int64 unk030;  // +0x030
    unsigned __int64 unk038;  // +0x038
    unsigned __int64 unk040;  // +0x040
    unsigned __int64 unk048;  // +0x048
    unsigned __int64 unk050;  // +0x050
    unsigned __int64 unk058;  // +0x058
    unsigned __int64 unk060;  // +0x060
    unsigned __int64 unk068;  // +0x068
    unsigned __int64 unk070;  // +0x070
    unsigned __int64 unk078;  // +0x078
    unsigned __int64 unk080;  // +0x080
    unsigned __int64 unk088;  // +0x088
    unsigned __int64 unk090;  // +0x090
    unsigned __int64 unk098;  // +0x098
    unsigned __int64 unk0A0;  // +0x0A0
    unsigned __int64 unk0A8;  // +0x0A8
    unsigned __int64 unk0B0;  // +0x0B0
    unsigned __int64 unk0B8;  // +0x0B8
    unsigned __int64 unk0C0;  // +0x0C0
    unsigned __int64 unk0C8;  // +0x0C8
    unsigned __int64 unk0D0;  // +0x0D0
    unsigned __int64 unk0D8;  // +0x0D8
    unsigned __int64 unk0E0;  // +0x0E0
    unsigned __int64 unk0E8;  // +0x0E8
    unsigned __int64 unk0F0;  // +0x0F0
    unsigned __int64 unk0F8;  // +0x0F8
    unsigned __int64 unk100;  // +0x100
    unsigned __int64 unk108;  // +0x108
    unsigned __int64 unk110;  // +0x110
    unsigned __int64 unk118;  // +0x118
    unsigned __int64 unk120;  // +0x120
    unsigned __int64 unk128;  // +0x128
    unsigned __int64 unk130;  // +0x130
    unsigned __int64 unk138;  // +0x138
    unsigned __int64 unk140;  // +0x140
    unsigned __int64 unk148;  // +0x148
    unsigned __int64 unk150;  // +0x150
    unsigned __int64 unk158;  // +0x158
    unsigned __int64 unk160;  // +0x160
    unsigned __int64 unk168;  // +0x168
    unsigned __int64 unk170;  // +0x170
    unsigned __int64 unk178;  // +0x178
    unsigned __int64 unk180;  // +0x180
    unsigned __int64 unk188;  // +0x188
    unsigned __int64 unk190;  // +0x190
    unsigned __int64 unk198;  // +0x198
    unsigned __int64 unk1A0;  // +0x1A0
    unsigned __int64 unk1A8;  // +0x1A8
    unsigned __int64 unk1B0;  // +0x1B0
    unsigned __int64 unk1B8;  // +0x1B8
    unsigned __int64 unk1C0;  // +0x1C0
    unsigned __int64 unk1C8;  // +0x1C8
    unsigned __int64 unk1D0;  // +0x1D0
    unsigned __int64 unk1D8;  // +0x1D8
    unsigned __int64 unk1E0;  // +0x1E0
    unsigned __int64 unk1E8;  // +0x1E8
    unsigned __int64 unk1F0;  // +0x1F0
    unsigned __int64 unk1F8;  // +0x1F8
    unsigned __int64 unk200;  // +0x200
    unsigned __int64 unk208;  // +0x208
    unsigned __int64 unk210;  // +0x210
    unsigned __int64 unk218;  // +0x218
    unsigned __int64 unk220;  // +0x220
    unsigned __int64 unk228;  // +0x228
    unsigned __int64 unk230;  // +0x230
    unsigned __int64 unk238;  // +0x238
    unsigned __int64 unk240;  // +0x240
    unsigned __int64 unk248;  // +0x248
    unsigned __int64 unk250;  // +0x250
    unsigned __int64 unk258;  // +0x258
    unsigned __int64 unk260;  // +0x260
    unsigned __int64 unk268;  // +0x268
    unsigned __int64 unk270;  // +0x270
    unsigned __int64 unk278;  // +0x278
    unsigned __int64 unk280;  // +0x280
    unsigned __int64 unk288;  // +0x288
    unsigned __int64 unk290;  // +0x290
    unsigned __int64 unk298;  // +0x298
    unsigned __int64 unk2A0;  // +0x2A0
    unsigned __int64 unk2A8;  // +0x2A8
    unsigned __int64 unk2B0;  // +0x2B0
    unsigned __int64 unk2B8;  // +0x2B8
    unsigned __int64 unk2C0;  // +0x2C0
    unsigned __int64 unk2C8;  // +0x2C8
    unsigned __int64 unk2D0;  // +0x2D0
    unsigned __int64 unk2D8;  // +0x2D8
    unsigned __int64 unk2E0;  // +0x2E0
    unsigned __int64 unk2E8;  // +0x2E8
    unsigned __int64 unk2F0;  // +0x2F0
    unsigned __int64 unk2F8;  // +0x2F8
    unsigned __int64 unk300;  // +0x300
    unsigned __int64 unk308;  // +0x308
    unsigned __int64 unk310;  // +0x310
    unsigned __int64 unk318;  // +0x318
    unsigned __int64 unk320;  // +0x320
    unsigned __int64 unk328;  // +0x328
    unsigned __int64 unk330;  // +0x330
    unsigned __int64 unk338;  // +0x338
    unsigned __int64 unk340;  // +0x340
    unsigned __int64 unk348;  // +0x348
    unsigned __int64 unk350;  // +0x350
    unsigned __int64 unk358;  // +0x358
    unsigned __int64 unk360;  // +0x360
    unsigned __int64 unk368;  // +0x368
    unsigned __int64 unk370;  // +0x370
    unsigned __int64 unk378;  // +0x378
    Node* next;                // +0x380
};

struct List {
    Node* head;                // +0x00
    List* self;                // +0x08
    Node* end;                 // +0x10
    Node* spare;               // +0x18
    Node* unk20;               // +0x20
    Node* unk28;               // +0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(List* list, Node* node);

void BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_16(List* list, bool abFreeMemory)
{
    Node* node = list->head;
    Node* next = node->next;
    if (node == list->end) {
        list->self = list;
        list->unk20 = 0;
        list->unk28 = 0;
        list->end = 0;
    } else {
        list->unk28 = next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(list, node);
        list->head = next;
        return;
    }
    node->next = list->spare;
    Node* old = list->head;
    list->head = next;
    list->spare = old;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_HavokBodySaveLoad_16

// @f4 0x1402bff50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16(Queue* q, bool abFreeMemory) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16

// @f4 0x1402bffd0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_NiAVObject {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_NiAVObject(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 0x100) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 0x100);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 0x108);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 0x100) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 0x100;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 0x10;
    return res;
}
}   // namespace ns_BSTObjectArena_Reserve_NiAVObject

// @f4 0x1402c0060  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x380];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x380) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x388);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x38;
    return slot;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_Reserve

// @f4 0x1402c00f0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve {
struct ItemPoolBlock
{
    void* items[16];
    ItemPoolBlock* next;
};

struct ItemPoolHeap
{
    void* heap;
};

struct ItemPool
{
    ItemPoolHeap allocator;
    ItemPoolBlock** tail;
    ItemPoolBlock* current;
    ItemPoolBlock* freeBlocks;
    void** cursor;
    ItemPoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaHeapAlloc_Allocate(ItemPoolHeap* allocator, size_t size);

// src: reasoned name (hands out the next slot, chaining a new block when the current one is full)
void** BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve(ItemPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 16) {
        ItemPoolBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = static_cast<ItemPoolBlock*>(BSTObjectArenaHeapAlloc_Allocate(&pool->allocator, sizeof(ItemPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first)
            pool->first = block;
    }
    ++pool->count;
    return pool->cursor++;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_Reserve

// @f4 0x1402c0180  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BGSBodyPartDefs {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t align);

struct BSTObjectArena_Reserve_BGSBodyPartDefs_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve_BGSBodyPartDefs(BSTObjectArena_Reserve_BGSBodyPartDefs_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSBodyPartDefs

// @f4 0x1402c0270  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSDismember_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSDismember_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_FinalizeDismembermentData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDismember_2

// @f4 0x1402c03d0  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember {
struct Allocator;
struct InternedString;
struct EntryValue;

struct EntryBlock
{
    InternedString* keys[6];
    EntryBlock* next;
    EntryValue* values[6];
    uint32_t count;
};

struct BlockTable
{
    Allocator* allocator;
    uint32_t size;
    uint32_t capacity;
    EntryBlock* root;
    EntryBlock* freeBlocks;
};

EntryBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTable* table, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(BlockTable* table, EntryBlock** root, const InternedString* key,
                   const EntryValue* value, uint32_t* insertionIndex, bool insert);

inline EntryBlock* AcquireBlock(BlockTable* table)
{
    EntryBlock* block = table->freeBlocks;
    if (block)
        table->freeBlocks = block->next;
    else
    {
        block = BSTObjectArenaScrapAlloc_Allocate(table, 128);
        table->capacity += 6;
    }
    block->count = 0;
    return block;
}

bool BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember(BlockTable* table, const InternedString* arKey, const EntryValue* arValue)
{
    if (!table->root)
    {
        EntryBlock* root = AcquireBlock(table);
        table->root = root;
        root->next = 0;
    }

    uint32_t insertionIndex;
    return BSTBTreePolicy_InsertEntry_BSFixedString_uint_BSDismember_BoneMapEntry(table, &table->root, arKey, arValue, &insertionIndex, true);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSDismember

// @f4 0x1402c0460  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet {
// BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (BSTObjectArenaScrapAlloc_Allocate, 0x80 bytes, counting 6 more units), emptied and made the root;
// then BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BlockMap
{
    void BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet(void* key, void* value);
    MapBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);   // allocates a block
    void BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t units;
    MapBlock* root;
    MapBlock* spare;
};

void BlockMap::BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet(void* arKey, void* arValue)
{
    if (!root)
    {
        MapBlock* block = spare;
        if (block)
        {
            spare = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(MapBlock));
            units += 6;
        }
        block->count = 0;
        root = block;
        block->next = 0;
    }
    InsertResult* functor;
    BSTBTreePolicy_InsertEntry_NiPointer_bhkNPCollisionObject_BSTScrapSet(&root, arKey, arValue, &functor, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_NiPointer_bhkNPCollisionObject_BSTScrapSet

// @f4 0x1402c04f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember_2 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1402c04f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSDismember(HashMap_1402c04f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_FinalizeDismembermentData(HashMap_1402c04f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSDismember_2(HashMap_1402c04f0* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSDismember(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_FinalizeDismembermentData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSDismember_2

// @f4 0x1402c05b0  bscore/bstbtree.h:188
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSDismember {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

extern "C" void BSTBTreePolicy_Node_SetFromAccum_BSDismember(uint8_t* self, uint32_t auiIndex, uint8_t* arAccum)
{
    uint8_t* slot = self + (static_cast<uint64_t>(auiIndex) * 8);
    if (slot != nullptr) {
        BSFixedString_ctor_2(slot, arAccum);
    }
    uint64_t value = *reinterpret_cast<uint64_t*>(arAccum + 8);
    uint32_t next = auiIndex + 1;
    *reinterpret_cast<uint64_t*>(self + static_cast<uint64_t>(next) * 8 + 0x30) = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSDismember

// @f4 0x1402c0730  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_NiPointer {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void BSTBTreePolicy_ShiftRight_NiPointer(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t remaining = auiEnd - auiStart;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(apNode + auiStart + 1, size, apNode + auiStart, size);
    memmove_s(apNode + auiStart + 8, size, apNode + auiStart + 7, size);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_NiPointer

// @f4 0x1402c07a0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSDismember {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void BSTBTreePolicy_ShiftRight_BSDismember(EntrySlots* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    const uint32_t count = auiEnd - auiStart;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(apNode->entries[0]);
        Entry** entries = apNode->entries + auiStart;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = auiStart;
        memmove_s(&apNode->metadata[firstSlot + 1], bytes, &apNode->metadata[firstSlot], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSDismember

// @f4 0x1402c0830  shared/tempeffects/BSDismember.h:468
namespace ns_BSDismembermentLimbExtraData_Tag {
// src: reasoned name

extern unsigned char BSDismembermentLimbExtraData_sTag[];

void* BSDismembermentLimbExtraData_Tag()
{
    return BSDismembermentLimbExtraData_sTag;
}
}   // namespace ns_BSDismembermentLimbExtraData_Tag

// @f4 0x1402c0840  bsshader/BSShaderDismembermentData.h:71
// src: reasoned name

extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* BSDismember_BSShaderDismembermentExtraData_Tag()
{
    return BSDismember_BSShaderDismembermentExtraData_sTag;
}

// @f4 0x1402c0850  bsshader/BSShaderMaterial.h:131
namespace ns_BSShaderMaterialExtraData_Tag {
// src: reasoned name

extern unsigned char BSShaderMaterialExtraData_TagS[];

void* BSShaderMaterialExtraData_Tag()
{
    return BSShaderMaterialExtraData_TagS;
}
}   // namespace ns_BSShaderMaterialExtraData_Tag

// @f4 0x1402c09b0  bscore/BSTObjectArena.h:555
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700_1402c09b0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x1429bfad0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDismember

// @f4 0x1429bfb00  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSDismember(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429bfb10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember

// @f4 0x1429bfb20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember

// @f4 0x1429bfb30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember

// @f4 0x1429bfb40  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember);
}

// @f4 0x1429bfb50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember

// @f4 0x1429bfb60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember

// @f4 0x1429bfb70  shared/tempeffects/BSDismember.cpp:94
namespace ns_init_BGSDismembermentManager_bDisplayCutPlanes {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDismembermentManager_bDisplayCutPlanes;   // INISetting "bDisplayCutPlanes:Dismemberment"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDismembermentManager_bDisplayCutPlanes();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCutPlanes:Dismemberment": registers it with the INISettingCollection.
// src: STRING "bDisplayCutPlanes:Dismemberment" (the key of the setting at BGSDismembermentManager_bDisplayCutPlanes)
void InitINISetting_bDisplayCutPlanes_Dismemberment()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDismembermentManager_bDisplayCutPlanes);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDismembermentManager_bDisplayCutPlanes);
}
}   // namespace ns_init_BGSDismembermentManager_bDisplayCutPlanes

// @f4 0x1429bfbd0  shared/tempeffects/BSDismember.cpp:93
namespace ns_init_BGSDismembermentManager_iNumSteps {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDismembermentManager_iNumSteps;   // INISetting "iNumSteps:Dismemberment"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDismembermentManager_iNumSteps();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iNumSteps:Dismemberment": registers it with the INISettingCollection.
// src: STRING "iNumSteps:Dismemberment" (the key of the setting at BGSDismembermentManager_iNumSteps)
void InitINISetting_iNumSteps_Dismemberment()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDismembermentManager_iNumSteps);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDismembermentManager_iNumSteps);
}
}   // namespace ns_init_BGSDismembermentManager_iNumSteps

// @f4 0x1429bfc30  shared/tempeffects/BSDismember.cpp:674
namespace ns_init_BSDismembermentExtraData_ms_RTTI {
void NiRTTI_ctor(void* typeInfo, const char* typeName, void* typeData);
extern uint8_t BSDismembermentExtraData_ms_RTTI;
extern uint8_t NiIntegerExtraData_ms_RTTI;

// Registers the BSDismembermentExtraData type.
// src: string "BSDismembermentExtraData" in the executable
void init_BSDismembermentExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSDismembermentExtraData_ms_RTTI, "BSDismembermentExtraData", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace ns_init_BSDismembermentExtraData_ms_RTTI

// @f4 0x1429bfc50  shared/tempeffects/BSDismember.cpp:692
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSDismembermentLimbExtraData_ms_RTTI;
extern uint8_t NiIntegerExtraData_ms_RTTI;
}

// src: string BSDismembermentLimbExtraData; registers this Gamebryo type.
void RegisterType_BSDismembermentLimbExtraData()
{
    NiRTTI_ctor(&BSDismembermentLimbExtraData_ms_RTTI, "BSDismembermentLimbExtraData", &NiIntegerExtraData_ms_RTTI);
}

// @f4 0x1429bfc70  shared/tempeffects/BSDismember.cpp:675
namespace ns_init_BSDismembermentExtraData_sTag {
extern unsigned char BSDismembermentExtraData_sTag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSDismembermentExtraData_sTag();

void init_BSDismembermentExtraData_sTag()
{
    BSFixedString_ctor_char(BSDismembermentExtraData_sTag, "BDY");
    atexit_atonexit(atexit_BSDismembermentExtraData_sTag);
}
}   // namespace ns_init_BSDismembermentExtraData_sTag

// @f4 0x1429bfca0  shared/tempeffects/BSDismember.cpp:693
extern unsigned char BSDismembermentLimbExtraData_sTag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSDismembermentLimbExtraData_sTag();

void init_BSDismembermentLimbExtraData_sTag()
{
    BSFixedString_ctor_char(BSDismembermentLimbExtraData_sTag, "LMB");
    atexit_atonexit(atexit_BSDismembermentLimbExtraData_sTag);
}

// @f4 0x1429bfcd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSDismember {
extern float DEG_1_BSDismember;
extern float real_41700000;
extern float DEG_15_BSDismember;

void init_DEG_15_BSDismember()
{
	DEG_15_BSDismember = real_41700000 * DEG_1_BSDismember;
}
}   // namespace ns_init_DEG_15_BSDismember

// @f4 0x1429bfcf0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSDismember {
extern float DEG_TO_RAD_BSDismember;
extern float DEG_1_BSDismember;

void init_DEG_1_BSDismember()
{
    DEG_1_BSDismember = DEG_TO_RAD_BSDismember;
}
}   // namespace ns_init_DEG_1_BSDismember

// @f4 0x1429bfd10  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSDismember {
extern float DEG_1_BSDismember;
extern float real_42b40000;
extern float DEG_90_BSDismember;

void init_DEG_90_BSDismember()
{
	DEG_90_BSDismember = real_42b40000 * DEG_1_BSDismember;
}
}   // namespace ns_init_DEG_90_BSDismember

// @f4 0x1429bfd30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSDismember[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDismember()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSDismember, 0);
}

// @f4 0x1429bfd40  shared/tempeffects/BSDismember.cpp:187
namespace ns_init_BSDismember_bDebugDismemberments {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSDismember_bDebugDismemberments;   // INISetting "bDebugDismemberments:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSDismember_bDebugDismemberments();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugDismemberments:General": registers it with the INISettingCollection.
// src: STRING "bDebugDismemberments:General" (the key of the setting at BSDismember_bDebugDismemberments)
void InitINISetting_bDebugDismemberments_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSDismember_bDebugDismemberments);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSDismember_bDebugDismemberments);
}
}   // namespace ns_init_BSDismember_bDebugDismemberments

// @f4 0x1429bfda0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismember {
extern float fHk2BSScaleSC_BSDismember;
extern float fBS2HkScaleSC_BSDismember;

float init_bhkConvert_fBS2HkScaleSC_BSDismember()
{
    fBS2HkScaleSC_BSDismember = 1.0f / fHk2BSScaleSC_BSDismember;
    return 1.0f / fHk2BSScaleSC_BSDismember;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDismember

// @f4 0x1429bfdc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember {
extern float DEG_15_BSDismember;
extern float fMaxAngleToConsiderForwardC_BSDismember;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember()
{
    fMaxAngleToConsiderForwardC_BSDismember = DEG_15_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDismember

// @f4 0x1429bfde0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BSDismember;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDismember = DEG_15_BSDismember;
}

// @f4 0x1429bfe00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSDismember {
extern float DEG_1_BSDismember;
extern float fSmallAngleS_BSDismember;

void init_Movement_Constants_fSmallAngleS_BSDismember()
{
    fSmallAngleS_BSDismember = DEG_1_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSDismember

// @f4 0x1429bfe20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismember {
extern float DEG_1_BSDismember;
extern float fSmallAngleSpeedS_BSDismember;

void init_Movement_Constants_fSmallAngleSpeedS_BSDismember()
{
    fSmallAngleSpeedS_BSDismember = DEG_1_BSDismember;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDismember

// @f4 0x1429bfe40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismember {
extern "C" float fBS2HkScaleSC_BSDismember;
extern "C" float vBS2HkScaleSC_BSDismember;
extern "C" float vBS2HkScaleSC_m128_f32_1_BSDismember;
extern "C" float vBS2HkScaleSC_m128_f32_2_BSDismember;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BSDismember()
{
    float v = fBS2HkScaleSC_BSDismember;
    vBS2HkScaleSC_BSDismember = v;
    vBS2HkScaleSC_m128_f32_1_BSDismember = v;
    vBS2HkScaleSC_m128_f32_2_BSDismember = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDismember

// @f4 0x1429bfe70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismember {
extern "C" float fHk2BSScaleSC_BSDismember;
extern "C" float vHk2BSScaleSC_BSDismember;
extern "C" float vHk2BSScaleSC_m128_f32_1_BSDismember;
extern "C" float vHk2BSScaleSC_m128_f32_2_BSDismember;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BSDismember()
{
    float v = fHk2BSScaleSC_BSDismember;
    vHk2BSScaleSC_BSDismember = v;
    vHk2BSScaleSC_m128_f32_1_BSDismember = v;
    vHk2BSScaleSC_m128_f32_2_BSDismember = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDismember

// @f4 0x142b61f40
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

// @f4 0x142b61fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSDismember

// @f4 0x142b61fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSDismember

// @f4 0x142b61fc0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSDismember()
{
}

// @f4 0x142b61fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSDismember

// @f4 0x142b61fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSDismember

// @f4 0x142b61ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSDismember

// @f4 0x142b62000
namespace ns_atexit_BGSDismembermentManager_bDisplayCutPlanes {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisplayCutPlanes:Dismemberment".
extern SettingT<INISettingCollection> BGSDismembermentManager_bDisplayCutPlanes;

// Exit-time destructor of the INI setting "bDisplayCutPlanes:Dismemberment".  src: STRING "bDisplayCutPlanes:Dismemberment" (the setting's key)
void DestroyINISetting_bDisplayCutPlanes_Dismemberment()
{
    BGSDismembermentManager_bDisplayCutPlanes.~SettingT();
}
}   // namespace ns_atexit_BGSDismembermentManager_bDisplayCutPlanes

// @f4 0x142b62040
namespace ns_atexit_BGSDismembermentManager_iNumSteps {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iNumSteps:Dismemberment".
extern SettingT<INISettingCollection> BGSDismembermentManager_iNumSteps;

// Exit-time destructor of the INI setting "iNumSteps:Dismemberment".  src: STRING "iNumSteps:Dismemberment" (the setting's key)
void DestroyINISetting_iNumSteps_Dismemberment()
{
    BGSDismembermentManager_iNumSteps.~SettingT();
}
}   // namespace ns_atexit_BGSDismembermentManager_iNumSteps

// @f4 0x142b62080
namespace ns_atexit_BSDismembermentExtraData_sTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismembermentExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSDismembermentExtraData_sTag() { BSFixedString_dtor(&BSDismembermentExtraData_sTag); }
}   // namespace ns_atexit_BSDismembermentExtraData_sTag

// @f4 0x142b62090
namespace ns_atexit_BSDismembermentLimbExtraData_sTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismembermentLimbExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSDismembermentLimbExtraData_sTag() { BSFixedString_dtor(&BSDismembermentLimbExtraData_sTag); }
}   // namespace ns_atexit_BSDismembermentLimbExtraData_sTag

// @f4 0x142b620a0
namespace ns_atexit_BSDismember_bDebugDismemberments {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDebugDismemberments:General".
extern SettingT<INISettingCollection> BSDismember_bDebugDismemberments;

// Exit-time destructor of the INI setting "bDebugDismemberments:General".  src: STRING "bDebugDismemberments:General" (the setting's key)
void DestroyINISetting_bDebugDismemberments_General()
{
    BSDismember_bDebugDismemberments.~SettingT();
}
}   // namespace ns_atexit_BSDismember_bDebugDismemberments
