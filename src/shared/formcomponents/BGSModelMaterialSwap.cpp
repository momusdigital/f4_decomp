// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <ctype.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/ManagedObject.h"
#include "BSFixedString.h"
#include "types/BGSMaterialSwap.h"
#include "types/TESModel.h"
#include "types/BSShaderMaterial.h"
#include "types/BGSModelMaterialSwap.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x140052c50  shared/formcomponents/BGSModelMaterialSwap.cpp:84
namespace ns_BGSModelMaterialSwap_ctor {
extern "C" {
    void TESModel_ctor(void* self);
    void TESModel_InitializeDataComponent(void* self);
    extern void* BGSModelMaterialSwap_vftable;
}

struct BGSModelMaterialSwap { void* vtbl; char pad[0x28]; uint64_t ptr; uint32_t bits; };

BGSModelMaterialSwap* BGSModelMaterialSwap_ctor(BGSModelMaterialSwap* self)
{
    TESModel_ctor(self);
    self->vtbl = &BGSModelMaterialSwap_vftable;
    TESModel_InitializeDataComponent(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
    return self;
}
}   // namespace ns_BGSModelMaterialSwap_ctor

// @f4 0x140052c90  shared/formcomponents/BGSModelMaterialSwap.cpp:103
namespace ns_BGSModelMaterialSwap_dtor {
uint64_t TESModel_ClearDataComponent();
uint64_t TESModel_dtor(uint64_t);
class BGSMaterialSwap {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BGSModelMaterialSwap_vftable[];
extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

uint64_t BGSModelMaterialSwap_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSModelMaterialSwap_vftable);
    TESModel_ClearDataComponent();
    const uint8_t value481 = TESDataHandler_bSaveLoad;
    if (!(value481 != 0)) {
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        if (!(value541 == 0)) {
            const uint32_t value631 = *reinterpret_cast<const uint32_t*>(value541 + 0x10);
            if (!((static_cast<uint8_t>((value631 >> 14)) & 1) == 0)) {
                const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value541);
                reinterpret_cast<BGSMaterialSwap*>(value541)->Invoke(1);
            }
        }
    }
    *reinterpret_cast<uint64_t*>(self + 0x30) = 0;
    return TESModel_dtor(self);
}
}   // namespace ns_BGSModelMaterialSwap_dtor

// @f4 0x140052d00  shared/formcomponents/BGSModelMaterialSwap.cpp:90
extern "C" {
    void TESModel_InitializeDataComponent(void* self);
}

struct S { char pad[0x30]; uint64_t ptr; uint32_t bits; };

void BGSModelMaterialSwap_InitializeDataComponent(S* self)
{
    TESModel_InitializeDataComponent(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
}

// @f4 0x140052d30  shared/formcomponents/BGSModelMaterialSwap.cpp:109
namespace ns_BGSModelMaterialSwap_ClearDataComponent {
uint64_t TESModel_ClearDataComponent();
class BGSMaterialSwap {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

void BGSModelMaterialSwap_ClearDataComponent(BGSModelMaterialSwap* self)
{
    TESModel_ClearDataComponent();
    const uint8_t value381 = TESDataHandler_bSaveLoad;
    if (!(value381 != 0)) {
        const uint64_t value441 = reinterpret_cast<uint64_t>(self->pSwapForm);
        if (!(value441 == 0)) {
            const uint32_t value531 = *reinterpret_cast<const uint32_t*>(value441 + 0x10);
            if (!((static_cast<uint8_t>((value531 >> 14)) & 1) == 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value441);
                reinterpret_cast<BGSMaterialSwap*>(value441)->Invoke(1);
            }
        }
    }
    self->pSwapForm = 0;
}
}   // namespace ns_BGSModelMaterialSwap_ClearDataComponent

// @f4 0x140052d90  shared/formcomponents/BGSModelMaterialSwap.cpp:137
namespace ns_BGSModelMaterialSwap_LoadModelMaterialSwapChunk {
// src: PC_PDB_2019 0x140052d90

class TESFile
{
public:
    bool GetChunkData(void* pData, unsigned int size); // 0x1401317f0
};


class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm; // 0x30
    float fColorRemappingIndex; // 0x38

    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile);
};

// The file reader's per-thread current chunk marker.
extern __declspec(thread) unsigned int etMemContextS;

void BGSModelMaterialSwap::LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile)
{
    unsigned int savedChunk[1];
    savedChunk[0] = etMemContextS;
    etMemContextS = 0x62;

    if (apFile && apModel)
    {
        unsigned int uiid = 0;
        apFile->GetChunkData(&uiid, 4);
        apModel->pSwapForm = (BGSMaterialSwap*)uiid;
    }

    etMemContextS = savedChunk[0];
}
}   // namespace ns_BGSModelMaterialSwap_LoadModelMaterialSwapChunk

// @f4 0x140053010  shared/formcomponents/BGSModelMaterialSwap.cpp:585
extern void* TESBipedModelForm_GetWorldTESModel_TESForm(void*);
extern char TESForm_RTTI_Type_Descriptor;
extern char BGSModelMaterialSwap_RTTI_Type_Descriptor;

bool BGSModelMaterialSwap_HasMaterialSwap(void* self)
{
    bool found = false;
    void* p = TESBipedModelForm_GetWorldTESModel_TESForm(self);
    if (!p)
        p = __RTDynamicCast(self, 0, &TESForm_RTTI_Type_Descriptor, &BGSModelMaterialSwap_RTTI_Type_Descriptor, 0);
    if (p && *(void**)((char*)p + 0x30) != nullptr)
        found = true;
    return found;
}

// @f4 0x140053080  shared/formcomponents/BGSModelMaterialSwap.cpp:529
namespace ns_BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap {
extern float real_7f7fffff;

class BGSMaterialSwap;
class BGSModelMaterialSwap;

namespace BSTextureDB
{
    class QueuedHandles;
}

class NiNode;

class NiAVObject
{
public:
    virtual void vf00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf18();
    virtual void vf20();
    virtual void IsSwitchNode();
    virtual NiNode* IsNode();

    uint64_t unk008, unk010, unk018, unk020;
    uint64_t unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080;
    uint64_t unk088, unk090, unk098, unk0a0;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0;
    uint64_t unk0e8, unk0f0, unk0f8, unk100;
    uint64_t m_uFlags;

    bool GetAppCulledOrFlag() const
    {
        return ((m_uFlags >> 23) & 1) != 0;
    }
};

struct MaterialSwapArray;

class TBO_InstanceData
{
public:
    virtual void vf00();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual const MaterialSwapArray* GetMaterialSwaps() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual void GetValue();
    virtual void GetHealth();
    virtual float GetColorRemappingIndex() const;
};

struct IRendererResourceManager
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void vf40();
    virtual void vf48();
    virtual void IncRefDynamicTriShape();
    virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape();
    virtual void RestoreDefaultMaterials(NiAVObject* ap3D);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;

struct SwapMaterialsFunctor
{
    NiAVObject* ap3D;
    float fBaseColorRemap;
    float fOverrideColorRemap;
    BSTextureDB::QueuedHandles* apRequestOnlyTask;
};

void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b(const MaterialSwapArray* apSwaps, const SwapMaterialsFunctor& arFunctor);

class BGSModelMaterialSwap
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;

    static void Apply(NiAVObject* ap3D, const BGSMaterialSwap* apSwap, float afBaseColorRemap, float afOverrideColorRemap, BSTextureDB::QueuedHandles* apRequestOnlyTask);
    static void SwapMaterials(NiAVObject* ap3D, const BGSModelMaterialSwap* apBaseSwap, const BGSMaterialSwap* apOverrideSwap, const TBO_InstanceData* apInstData, BSTextureDB::QueuedHandles* apRequestOnlyTask);
};

// src: PC_PDB_2019 0x140053080
void BGSModelMaterialSwap::SwapMaterials(
    NiAVObject* ap3D,
    const BGSModelMaterialSwap* apBaseSwap,
    const BGSMaterialSwap* apOverrideSwap,
    const TBO_InstanceData* apInstData,
    BSTextureDB::QueuedHandles* apRequestOnlyTask)
{
    if (!ap3D)
        return;

    float fOverrideColorRemap = real_7f7fffff;
    float fBaseColorRemap = apBaseSwap ? apBaseSwap->fColorRemappingIndex : fOverrideColorRemap;

    if (apInstData)
        fOverrideColorRemap = apInstData->GetColorRemappingIndex();

    const BGSMaterialSwap* pSwap = apOverrideSwap;
    if (!pSwap && apBaseSwap)
        pSwap = apBaseSwap->pSwapForm;

    if (!pSwap && !ap3D->GetAppCulledOrFlag() && ap3D->IsNode() && !apRequestOnlyTask)
        IRendererResourceManager_pInstance->RestoreDefaultMaterials(ap3D);

    BGSModelMaterialSwap::Apply(ap3D, pSwap, fBaseColorRemap, fOverrideColorRemap, apRequestOnlyTask);

    if (apInstData)
    {
        const MaterialSwapArray* pSwaps = apInstData->GetMaterialSwaps();
        if (pSwaps)
        {
            SwapMaterialsFunctor functor;
            functor.fBaseColorRemap = fBaseColorRemap;
            functor.fOverrideColorRemap = fOverrideColorRemap;
            functor.ap3D = ap3D;
            functor.apRequestOnlyTask = apRequestOnlyTask;
            BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b(pSwaps, functor);
        }
    }
}
}   // namespace ns_BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap

// @f4 0x140053240  shared/formcomponents/BGSModelMaterialSwap.cpp:564
namespace ns_BGSModelMaterialSwap_CountMaterials {
struct CountVisitContext { uint32_t* count; };
extern void BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(void* source, CountVisitContext* context);

// src: reasoned name; accumulates the count produced by the source visitor.
uint32_t CountVisitedObjects(void* ap3D)
{
    uint32_t uimaterialCount = 0;
    CountVisitContext context = { &uimaterialCount };
    BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(ap3D, &context);
    return uimaterialCount;
}
}   // namespace ns_BGSModelMaterialSwap_CountMaterials

// @f4 0x140053740  shared/formcomponents/BGSModelMaterialSwap.cpp:551
struct FloatOperationContext {
    void* target;
    float firstValue;
    float secondValue;
    void* state;
};
extern void BGSModelMaterialSwap_Apply(void* target, const void* object, float firstValue, float secondValue, void* state);

// src: reasoned name; applies the stored floating-point values to a present object.
int ApplyObjectFloatValues(FloatOperationContext* context, const void* object)
{
    if (object)
        BGSModelMaterialSwap_Apply(context->target, object, context->firstValue, context->secondValue, context->state);
    return 1;
}

// @f4 0x140053790  shared/formcomponents/BGSModelMaterialSwap.cpp:566
namespace ns_BGSModelMaterialSwap_lambda_1124bcae_operator_call {
// BGSModelMaterialSwap_lambda_1124bcae_operator_call: counts objects whose runtime type derives from one of two classes
// and that pass a check on their member at +0x10.

class NiRTTI
{
public:
	const char* name;
	const NiRTTI* baseRTTI;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;
extern NiRTTI BSEffectShaderProperty_ms_RTTI;

class NiObject
{
public:
	virtual ~NiObject();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;

	bool IsKindOf(const NiRTTI* a_rtti) const
	{
		for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->baseRTTI) {
			if (rtti == a_rtti)
				return true;
		}
		return false;
	}

	uint8_t pad08[8];
	uint8_t state[8];
};

int32_t BSFixedString_QLength(void* state);

struct CountTarget
{
	uint8_t pad00[0x138];
	NiObject* object;
};

struct KindCounter
{
	uint32_t* count;

	int32_t BGSModelMaterialSwap_lambda_1124bcae_operator_call(CountTarget* a_target);
};

int32_t KindCounter::BGSModelMaterialSwap_lambda_1124bcae_operator_call(CountTarget* apGeometry)
{
	NiObject* object = apGeometry->object;
	if (object && (object->IsKindOf(&BSLightingShaderProperty_ms_RTTI) || object->IsKindOf(&BSEffectShaderProperty_ms_RTTI))) {
		if (BSFixedString_QLength(object->state))
			++*count;
	}
	return BSVisit::Continue;
}
}   // namespace ns_BGSModelMaterialSwap_lambda_1124bcae_operator_call

// @f4 0x140053840  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSModelMaterialSwap_lambda_684d543f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSModelMaterialSwap_lambda_684d543f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSModelMaterialSwap_lambda_684d543f_operator_call

// @f4 0x1400538c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSModelMaterialSwap_lambda_d3f6a713_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSModelMaterialSwap_lambda_d3f6a713_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSModelMaterialSwap_lambda_d3f6a713_operator_call

// @f4 0x140053950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSModelMaterialSwap_lambda_464b474c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSModelMaterialSwap_lambda_464b474c_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSModelMaterialSwap_lambda_464b474c_operator_call

// @f4 0x140053970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSModelMaterialSwap_lambda_464b474c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSModelMaterialSwap_lambda_464b474c_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSModelMaterialSwap_lambda_464b474c_helper_func_cdecl

// @f4 0x1400539c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSModelMaterialSwap_lambda_d1d776fa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSModelMaterialSwap_lambda_d1d776fa_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSModelMaterialSwap_lambda_d1d776fa_operator_call

// @f4 0x140053a10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSModelMaterialSwap_lambda_d1d776fa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSModelMaterialSwap_lambda_d1d776fa_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSModelMaterialSwap_lambda_d1d776fa_helper_func_cdecl

// @f4 0x140053a70  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b {
struct BGSMaterialSwap;

struct SwapArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SwapFunctor {
    void* target;
    float scaleA;
    float scaleB;
    void* extra;
};

struct SwapVisitContext {
    float* scaleB;
    BGSMaterialSwap** swap;
    void** extra;
    void** target;
    float* scaleA;
};

void BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(void* target, SwapVisitContext* context);

// addr: 0x140053a70
// src: PC_PDB_2019 0x140053a70
// src: public symbol name, PC_PDB_2019 0x140053a70
uint32_t BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b(SwapArray* array, const SwapFunctor& functor)
{
    BGSMaterialSwap** it = 0;
    if (array->size)
        it = static_cast<BGSMaterialSwap**>(array->data);
    BGSMaterialSwap** end = 0;
    if (array->size)
        end = static_cast<BGSMaterialSwap**>(array->data) + array->size;
    for (; it != end; ++it) {
        BGSMaterialSwap* item = *it;
        if (item) {
            void* extra = functor.extra;
            float scaleB = functor.scaleB;
            float scaleA = functor.scaleA;
            BGSMaterialSwap* swap = item;
            void* target = functor.target;
            if (target) {
                SwapVisitContext context;
                context.scaleB = &scaleB;
                context.swap = &swap;
                context.extra = &extra;
                context.target = &target;
                context.scaleA = &scaleA;
                BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(target, &context);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b

// @f4 0x140053b70  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")
namespace ns_TESForm_InitItemTT_BGSMaterialSwap {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
#define F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSMaterialSwap(FormReference<BGSMaterialSwap>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSMaterialSwap*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSMaterialSwap
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")

// @f4 0x140053bf0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1124bcae {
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
int BGSModelMaterialSwap_lambda_1124bcae_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BGSModelMaterialSwap_lambda_1124bcae_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1124bcae

// @f4 0x140053cb0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4 {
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
int BGSModelMaterialSwap_lambda_c3b424f4_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BGSModelMaterialSwap_lambda_c3b424f4_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4

// @f4 0x140053dc0  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_BSShaderData {
class BSShaderData;

namespace BSMaterialDB {
struct DBTraits;
}

namespace BSResource {

struct EntryBase {
    uint64_t unk00;
};

template <class TData, class TArgs>
class Entry : public EntryBase {
};

template <class TEntry>
class EntryQueue {
public:
    void Push(TEntry* apEntry);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits {
public:
    struct CArgs;
};

class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

struct Block256 {
    uint64_t w00, w08, w10, w18, w20, w28, w30, w38;
    uint64_t w40, w48, w50, w58, w60, w68, w70, w78;
    uint64_t w80, w88, w90, w98, wA0, wA8, wB0, wB8;
    uint64_t wC0, wC8, wD0, wD8, wE0, wE8, wF0, wF8;
};

struct Block4K {
    Block256 b[16];
};

struct Block64K {
    Block4K b[16];
};

template <class TTraits>
class EntryDB {
public:
    typedef Entry<BSShaderData*, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

    EntryQueue<EntryType>& GetReleaseQueue(const uint32_t& arIndex) {
        return releaseQueues[arIndex & 31];
    }

    Block64K bucketPages[16];
    Block256 headerPages[7];
    EntryQueue<EntryType> releaseQueues[32];
    uint32_t currentQueue;
};

template <class TEntry, class TDB>
class RHandleType {
public:
    ~RHandleType();

    TEntry* pEntry;
};

} // namespace BSResource

typedef BSResource::EntryDB<BSMaterialDB::DBTraits> MaterialEntryDB;
extern MaterialEntryDB* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

typedef BSResource::Entry<
    BSShaderData*,
    BSResource::EntryDBTraits<BSMaterialDB::DBTraits, MaterialEntryDB>::CArgs>
    MaterialEntry;

// src: PC_PDB_2019 0x140053dc0
BSResource::RHandleType<MaterialEntry, MaterialEntryDB>::~RHandleType() {
    MaterialEntry* pEntryLocal = pEntry;
    if (pEntryLocal) {
        MaterialEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntryLocal)) {
            uint32_t idx = pDB->currentQueue + 31u;
            const uint32_t* pIdx = &idx;
            pDB->releaseQueues[*pIdx & 31u].Push(pEntryLocal);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BSShaderData

// @f4 0x140053ea0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMaterialSwap_operator_call {
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSMaterialSwap; looks up a form and checks the requested type.
BGSMaterialSwap* LookupMaterialSwap(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSMaterialSwap*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMaterialSwap_operator_call

// @f4 0x140053ed0
namespace ns_BGSModelMaterialSwap_scalar_deleting_dtor {
class BGSModelMaterialSwap {
public:
    void* BGSModelMaterialSwap_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSModelMaterialSwap_dtor(void* object);

void* BGSModelMaterialSwap::BGSModelMaterialSwap_scalar_deleting_dtor(unsigned int flags)
{
    BGSModelMaterialSwap_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSModelMaterialSwap_scalar_deleting_dtor

// @f4 0x140053f30  bscore/bsstring.h:173
// src: PC_PDB_2019 0x140053f30

const char* BSstristr(const char* apString1, const char* apString2)
{
    int iLength = (int)strlen(apString1);
    int iSubLength = (int)strlen(apString2);
    for (int i = 0; i < iLength - iSubLength + 1; ++i)
    {
        int j = 0;
        while (j < iSubLength && tolower(apString1[i + j]) == tolower(apString2[j]))
            ++j;
        if (j == iSubLength)
            return &apString1[i];
    }
    return nullptr;
}

// @f4 0x140054060  shared/formcomponents/BGSModelMaterialSwap.h:68


BGSModelMaterialSwap*BGSModelMaterialSwap::GetAsModelMaterialSwap()
{
    return this;
}


// @f4 0x140054070  gamebryo/corelibs/nimain/NiRTTI.h:33
struct NiRTTI
{
    uint8_t unk00[0x8];
    uint64_t m_pkBaseRTTI; // 0x08
    uint64_t GetBaseRTTI() const;
};

// Returns the 64-bit field at offset 0x8.
uint64_t NiRTTI::GetBaseRTTI() const
{
    return m_pkBaseRTTI;
}

// @f4 0x140054080  bsshader/BSShaderProperty.h:660
struct RuntimeBitMaskOwner;

// src: reasoned name; tests the selected bit of the runtime mask.
bool HasSelectedRuntimeMaskBit(const RuntimeBitMaskOwner* object, uint32_t index)
{
    const uint64_t* mask = reinterpret_cast<const uint64_t*>(
        reinterpret_cast<const uint8_t*>(object) + 0x30);
    return (*mask & (uint64_t(1) << index)) > 0;
}

// @f4 0x1400540a0  shared/formcomponents/TESModel.h:90
namespace ns_TESModel_GetModel_BGSModelMaterialSwap {
const char* BSFixedString_QString(const BSFixedString* string);

class BGSModelMaterialSwap
{
public:
    const char* TESModel_GetModel_BGSModelMaterialSwap() const;

private:
    const void* vtable;
    BSFixedString model;
};

const char* BGSModelMaterialSwap::TESModel_GetModel_BGSModelMaterialSwap() const
{
    return BSFixedString_QString(&model);
}
}   // namespace ns_TESModel_GetModel_BGSModelMaterialSwap

// @f4 0x1400540b0  shared/fileio/TESDataHandler.h:623
namespace ns_TESDataHandler_GetSaveLoad {
extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

// src: reasoned name; reads the thread-local instance flag.
uint8_t GetThreadLocalInstanceFlag()
{
    return TESDataHandler_bSaveLoad;
}
}   // namespace ns_TESDataHandler_GetSaveLoad

// @f4 0x1400540d0  shared/formcomponents/TESForm.h:521
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetTemporary(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 14);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x1400540e0  bsshader/BSShaderProperty.h:502
struct BSShaderProperty
{
    uint8_t unk00[0x58];
    uint64_t pMaterial; // 0x58
    uint64_t GetWritableMaterial() const;
};

// Returns the 64-bit field at offset 0x58.
uint64_t BSShaderProperty::GetWritableMaterial() const
{
    return pMaterial;
}

// @f4 0x1400540f0  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsKindOf_BGSModelMaterialSwap {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool NiObject_IsKindOf_BGSModelMaterialSwap(Iface* self, Iface* pkRTTI)
{
    Node* p = self->getParent();
    while (p) {
        if ((Iface*)p == pkRTTI)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace ns_NiObject_IsKindOf_BGSModelMaterialSwap

// @f4 0x140054130  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsKindOf_BGSModelMaterialSwap_2 {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool NiObject_IsKindOf_BGSModelMaterialSwap_2(Iface* pkRTTI, Iface* pkObject)
{
    if (!pkObject)
        return false;
    Node* p = pkObject->getParent();
    while (p) {
        if ((Iface*)p == pkRTTI)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace ns_NiObject_IsKindOf_BGSModelMaterialSwap_2

// @f4 0x140054170  bsshader/BSShaderProperty.h:479
namespace ns_BSShaderProperty_MakeUnique {
class BSLightingShaderProperty;


void BSShaderProperty_SetMaterial(BSLightingShaderProperty* property, BSShaderMaterial* material, bool unk);

// A lighting shader property: its material at 0x58.  src: modding community (F4SE BSLightingShaderProperty)
class BSLightingShaderProperty {
public:
    bool ApplyMaterial();

    char unk00[0x58];
    BSShaderMaterial* shaderMaterial;
};

// Sets the property's own material on it again when the material is free to apply.  src: modding community (F4SE 0.6.23)
bool BSLightingShaderProperty::ApplyMaterial()
{
    BSShaderMaterial* material = shaderMaterial;
    bool apply = material->uiUniqueCode == 0;
    if (apply) {
        BSShaderProperty_SetMaterial(this, material, true);
    }
    return apply;
}
}   // namespace ns_BSShaderProperty_MakeUnique

// @f4 0x1400541c0  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BSShaderData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BSShaderData(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BSShaderData

// @f4 0x140054320  gamebryo/corelibs/nimain/BSGeometry.h:117
uintptr_t BSGeometry_QShaderProperty(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}

// @f4 0x140054330  bsshader/shaders/BSLightingShaderProperty.h:241
struct BSLightingShaderProperty
{
    uint8_t unk00[0x58];
    uint64_t pMaterial; // 0x58
    uint64_t QWritableLightingShaderMaterial() const;
};

// Returns the 64-bit field at offset 0x58.
uint64_t BSLightingShaderProperty::QWritableLightingShaderMaterial() const
{
    return pMaterial;
}

// @f4 0x140054340  bsresource/BSResourceEntryDB.h:526
namespace ns_BSResource_EntryDBBase_QueueRelease {
struct PendingNode;

// One per-frame pending list (24 bytes).
struct PendingQueue
{
    uint32_t lock;
    uint32_t unk04;
    PendingNode* head;
    PendingNode** tailLink;
};

// Ring of 32 per-frame queues followed by the current frame index.
struct PendingRing
{
    PendingQueue queues[32];
    uint32_t frame;
};

void BSResource_EntryQueue_Push_BSShaderData(PendingQueue* queue, PendingNode* node);

struct PendingOwner
{
    PendingRing& GetRing() { return *reinterpret_cast<PendingRing*>(reinterpret_cast<uint8_t*>(this) + 0x100600); }

    void BSResource_EntryDBBase_QueueRelease(PendingNode* node);
};

// Queues the node on the previous frame's list.
void PendingOwner::BSResource_EntryDBBase_QueueRelease(PendingNode* apEntry)
{
    PendingRing& ring = GetRing();
    uint32_t previous = ring.frame + 31;
    const uint32_t* index = &previous;
    BSResource_EntryQueue_Push_BSShaderData(&ring.queues[*index & 31], apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_QueueRelease

// @f4 0x140054360  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BSMaterialDB {
class BSShaderData;

namespace BSResource {

struct EntryBase {
    uint8_t unk00[0x10];
};

template <class T, class Args>
class Entry : public EntryBase {
};

template <class T>
class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
        uint32_t uiFlags;
    };
    typedef Entry<typename DBT::ValueType, CArgs> EntryType;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);

    uint8_t unk00[0x10];
};

template <class T>
class EntryQueue {
public:
    void Push(T* apEntry);

    T* pHead;
    T* pTail;
    uint64_t uiCount;
};

template <class T, unsigned int N>
class EntryBucketQueue {
public:
    // Queues the entry in the bucket of the previous frame.
    void PushPrevious(T* apEntry)
    {
        uint32_t previous = uiCurrent + (N - 1);
        const uint32_t* index = &previous;
        Queues[*index & (N - 1)].Push(apEntry);
    }

    EntryQueue<T> Queues[N];
    uint32_t uiCurrent;
};

}

namespace BSMaterialDB {
struct DBTraits {
    typedef BSShaderData* ValueType;
};
}

namespace BSResource {

template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil {
    typedef typename Traits::EntryType EntryType;

    void Release(EntryType* apEntry);

    uint8_t unk10[0x100600 - 0x10];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;      // 0x100600
};

// src: PC_PDB_2019 0x140054360
template <>
void EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > >::Release(EntryType* apEntry)
{
    if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        ReleaseQueue.PushPrevious(apEntry);
}

}
}   // namespace ns_BSResource_EntryDBBase_Release_BSMaterialDB

// @f4 0x1400543b0  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_BSShaderData {
// src: PDB 1.10.155
struct BSMaterialEntry;

// One bucket of the release queue.
struct BSMaterialReleaseQueue
{
    struct Bucket
    {
        BSSpinLock Lock;          // 0x00
        unsigned int uiPad08;     // 0x08
        unsigned int uiPad0C;     // 0x0C
        BSMaterialEntry* pWrite;  // 0x10
    };

    Bucket Buckets[32];             // 0x000
    volatile unsigned int uiStep;   // 0x300
};

// src: PDB 1.10.155
struct BSMaterialDB
{
    unsigned char m_Pad0000[0x100700];
    BSMaterialReleaseQueue ReleaseQueue;  // 0x100700
};

extern BSMaterialDB* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // material entry database singleton
extern char BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSMaterialEntry* apEntry);                                   // release action
extern void BSResource_EntryQueue_Push_BSShaderData(BSMaterialReleaseQueue::Bucket* apBucket, BSMaterialEntry* apEntry);

// Releases a reference to a material entry: the entry is returned to the release action and, when that hands it
// back, it is queued on the release bucket selected by the rotating step counter.
// BSResource::RHandleType<BSResource::Entry<...> >::Release  // src: PDB 1.10.155
void BSResource_RHandleType_Release_BSShaderData(BSMaterialEntry* apEntry)
{
    if (apEntry != nullptr)
    {
        BSMaterialDB* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 31;
            uiIndex &= 0x1F;
            BSResource_EntryQueue_Push_BSShaderData(&pDB->ReleaseQueue.Buckets[uiIndex], apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BSShaderData

// @f4 0x1429a28f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap

// @f4 0x1429a2900  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSModelMaterialSwap();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSModelMaterialSwap()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSModelMaterialSwap);
}

// @f4 0x1429a2910  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSModelMaterialSwap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSModelMaterialSwap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSModelMaterialSwap, 0);
}

// @f4 0x142b52870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSModelMaterialSwap

// @f4 0x142b52880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSModelMaterialSwap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSModelMaterialSwap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSModelMaterialSwap
