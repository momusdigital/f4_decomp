// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include "BSSpinLock.h"
#include <atomic>
#include <cstdint>
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BlockTree.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FixedStr.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/MapEntry.h"
#include "shared/MatchContext.h"
#include "shared/Member10_Object.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerList.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ReadWriteLock.h"
#include "shared/RecordTable.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/TableEntry.h"
#include "shared/TreeBlock.h"
#include "shared/Visitor.h"
#include "SEX.h"
#include "Actor.h"
#include "shared/BSTArrayIterator.h"
#include "shared/FixedString.h"
#include "shared/StringHandle.h"
#include "shared/BSTArrayConstIterator.h"
#include "NiAVObject.h"
#include "shared/NiColorA.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "fields/TESNPC.h"
#include "fields/Actor.h"
#include "types/BGSRelationship.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/TESActorBaseData.h"
#include "types/BGSHeadPart.h"
#include "types/TESClass.h"
#include "types/TESPackage.h"
#include "types/TESRace.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSGeometrySegmentData.h"
#include "types/TESModel.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSOverridePackCollection.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSColorForm.h"
#include "types/BSFixedStringCS.h"
#include "types/BSFaceGenNiNode.h"
#include "types/DismemberedLimb.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSTransform.h"
#include "types/BGSListForm.h"
#include "types/TESCombatStyle.h"
#include "types/CreatureSounds.h"
#include "types/BGSOutfit.h"
#include "types/TESFaction.h"
#include "types/ExtraDataList.h"
#include "enums/BGSCharacterMorph.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "types/BSGeometry.h"

// @f4 0x1405ae4c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESNPC_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_3917b636_operator_call

// @f4 0x1405ae510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESNPC_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_4b841932_operator_call

// @f4 0x1405ae580  bsmain/Setting.h:704
namespace ns_TESNPC_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESNPC_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_b4f61d57_operator_call

// @f4 0x1405ae5e0  bsmain/Setting.h:728
namespace ns_TESNPC_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESNPC_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->result &= state->checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_8070c6ed_operator_call

// @f4 0x1405ae620  shared/tesforms/character/TESNPC.cpp:180
namespace ns_NPCUtils_GetFemaleKeyword {
extern char* FemaleKeyword_pForm;

char* NPCUtils_GetFemaleKeyword()
{
	char* pObject = FemaleKeyword_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace ns_NPCUtils_GetFemaleKeyword

// @f4 0x1405ae640  shared/tesforms/character/TESNPC.cpp:220
namespace ns_HeadPart_HideShowHair {
class NiAVObject;
extern "C" uint32_t BSGeometrySegmentData_GetNumSegments(void* self);
extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentIndex(void* self, uint32_t a, uint32_t b);
extern "C" void BSGeometrySegmentData_DisableSegment(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void BSGeometrySegmentData_EnableSegment(void* self, uint32_t a, uint32_t b, uint32_t c);

extern "C" void HeadPart_HideShowHair(NiAVObject* apObj, uint32_t auiObjectNumber, bool abHide)
{
    if (apObj == nullptr) {
        return;
    }
    void* r = reinterpret_cast<BSGeometry*>(apObj)->IsGeometry();
    if (r == nullptr) {
        return;
    }
    void* obj = reinterpret_cast<BSGeometry*>(apObj)->IsGeometry();
    void* list = reinterpret_cast<BSGeometry*>(obj)->GetSegmentData();
    bool found = false;
    if (list != nullptr) {
        uint32_t limit = auiObjectNumber + 0x1e;
        uint32_t i = 0;
        if (BSGeometrySegmentData_GetNumSegments(list) != 0) {
            do {
                uint32_t v = BSGeometrySegmentData_GetSubSegmentIndex(list, i, limit);
                if (v != 0xFFU) {
                    found = true;
                    if (abHide != 0) {
                        BSGeometrySegmentData_DisableSegment(list, i, v, 0);
                    } else {
                        BSGeometrySegmentData_EnableSegment(list, i, v, 0);
                    }
                }
                ++i;
            } while (i < BSGeometrySegmentData_GetNumSegments(list));
        }
    }
    if (!found) {
        reinterpret_cast<BSGeometry*>(apObj)->SetAppCulled(abHide);
    }
}
}   // namespace ns_HeadPart_HideShowHair

// @f4 0x1405ae730  shared/tesforms/character/TESNPC.cpp:251
namespace ns_HeadPart_HideHeadPartFunctor_operator_call {
struct SceneObject;
struct MaterialNode;


struct MaterialChildren
{
    MaterialNode** entries;
    uint32_t capacity;
};

struct MaterialChildArray
{
    MaterialChildren storage;
    uint32_t count;

    MaterialNode** GetIterator(uint32_t index) const
    {
        MaterialNode** entry = 0;
        if (count != 0)
            entry = storage.entries + index;
        return entry;
    }
};

struct MaterialNode
{
    const MaterialChildArray& Children() const
    {
        const size_t childrenOffset = 0x78;
        return *reinterpret_cast<const MaterialChildArray*>(
            this + childrenOffset);
    }

    const FixedString& TargetName() const
    {
        const size_t targetNameOffset = 0x170;
        return *reinterpret_cast<const FixedString*>(
            this + targetNameOffset);
    }
};

SceneObject* BSUtilities_GetObjectByName(SceneObject* root, const FixedString& name, bool allowFallback, bool searchRoot);
void HeadPart_HideShowHair(SceneObject* target, uint32_t materialIndex, bool enable);

struct MaterialVisitor
{
    SceneObject* root;
    uint32_t materialIndex;
    bool enable;

    int HeadPart_HideHeadPartFunctor_operator_call(MaterialNode* node);
};

int MaterialVisitor::HeadPart_HideHeadPartFunctor_operator_call(MaterialNode* apPart)
{
    if (apPart)
    {
        SceneObject* target = BSUtilities_GetObjectByName(root, apPart->TargetName(), true, true);
        HeadPart_HideShowHair(target, materialIndex, enable);

        MaterialVisitor doHideExtraHeadParts = { root, materialIndex, enable };
        MaterialNode** child = apPart->Children().GetIterator(0);
        MaterialNode** end = apPart->Children().GetIterator(apPart->Children().count);
        while (child != end)
        {
            if (doHideExtraHeadParts.HeadPart_HideHeadPartFunctor_operator_call(*child) != 1)
                break;
            ++child;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_HeadPart_HideHeadPartFunctor_operator_call

// @f4 0x1405aea20  shared/tesforms/character/TESNPC.cpp:583
namespace ns_TESNPC_dtor {
struct TESNPC;
extern BSSimpleList<TESNPC*> TESNPC_CharGenPresetFaceList;
void BSSimpleList_TESNPC_RemoveAll(BSSimpleList<TESNPC*>*,bool,bool);
struct MemoryManager{void MemoryManager_UpdateInitState(unsigned*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern unsigned MemoryManager_Instance_uiinitFence;
inline void FreeNode(BSSimpleList<TESNPC*>* node){BSSimpleList_TESNPC_RemoveAll(node,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(node,false);}
struct EventSource{void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*);};struct MenuManager{unsigned long long unk00,unk08,unk10;EventSource source;};extern MenuManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
void BSFixedStringCS_dtor(void*);void BGSAttachParentArray_dtor(void*);void BGSOverridePackCollection_dtor(void*);
extern void* TESNPC_vftable_TESBoundAnimObject[];
extern void* TESNPC_vftable_TESActorBaseData[];
extern void* TESNPC_vftable_TESContainer[];
extern void* TESNPC_vftable_TESSpellList[];
extern void* TESNPC_vftable_TESAIForm[];
extern void* TESNPC_vftable_TESFullName[];
extern void* TESNPC_vftable_ActorValueOwner[];
extern void* TESNPC_vftable_BGSDestructibleObjectForm[];
extern void* TESNPC_vftable_BGSSkinForm[];
extern void* TESNPC_vftable_BaseFormComponent[];
extern void* TESNPC_vftable_IKeywordFormBase[];
extern void* TESNPC_vftable_BGSAttackDataForm[];
extern void* TESNPC_vftable_BGSPerkRankArray[];
extern void* TESNPC_vftable_BGSPropertySheet[];
extern void* TESNPC_vftable_TESRaceForm[];
extern void* TESNPC_vftable_BGSOverridePackCollection[];
extern void* TESNPC_vftable_BGSForcedLocRefType[];
extern void* TESNPC_vftable_BGSNativeTerminalForm[];
extern void* TESNPC_vftable_BSTEventSink[];
extern void* BSTEventSink_MenuOpenCloseEvent_vftable[];
extern void* BaseFormComponent_vftable[];
// src: PC_PDB_2019 0x1405aea20
struct TESNPC{
void** field0;
unsigned long long field8;
unsigned long long field10;
unsigned long long field18;
unsigned long long field20;
unsigned long long field28;
unsigned long long field30;
unsigned long long field38;
unsigned long long field40;
unsigned long long field48;
unsigned long long field50;
unsigned long long field58;
unsigned long long field60;
void** field68;
unsigned flags70,unk74;
unsigned long long field78;
unsigned long long field80;
unsigned long long field88;
unsigned long long field90;
unsigned long long field98;
unsigned long long fielda0;
unsigned long long fielda8;
unsigned long long fieldb0;
unsigned long long fieldb8;
unsigned long long fieldc0;
unsigned long long fieldc8;
void** fieldd0;
unsigned long long fieldd8;
unsigned long long fielde0;
void** fielde8;
unsigned long long fieldf0;
void** fieldf8;
unsigned long long field100;
unsigned long long field108;
unsigned long long field110;
unsigned long long field118;
void** field120;
unsigned long long field128;
void** field130;
void** field138;
unsigned long long field140;
void** field148;
unsigned long long field150;
void** field158;
void** field160;
unsigned long long field168;
unsigned long long field170;
void** field178;
unsigned long long field180;
void** field188;
unsigned long long field190;
unsigned long long field198;
void** field1a0;
unsigned long long field1a8;
void** field1b0;
unsigned long long field1b8;
void** field1c0;
unsigned long long field1c8;
unsigned long long field1d0;
unsigned long long field1d8;
unsigned long long field1e0;
unsigned long long field1e8;
unsigned long long field1f0;
void** field1f8;
unsigned long long field200;
void** field208;
unsigned long long field210;
void** field218;
unsigned long long field220;
unsigned long long field228;
unsigned long long field230;
unsigned long long field238;
unsigned long long field240;
unsigned long long field248;
unsigned long long field250;
unsigned long long field258;
unsigned long long field260;
unsigned long long field268;
unsigned long long field270;
unsigned long long field278;
unsigned long long field280;
unsigned long long field288;
unsigned long long field290;
unsigned long long field298;
bool IsListed()const{return (flags70>>2)&1;}void ClearData();void TESActorBase_dtor();void TESNPC_dtor();};
void TESNPC::TESNPC_dtor(){
field0=TESNPC_vftable_TESBoundAnimObject;
field68=TESNPC_vftable_TESActorBaseData;
fieldd0=TESNPC_vftable_TESContainer;
fielde8=TESNPC_vftable_TESSpellList;
fieldf8=TESNPC_vftable_TESAIForm;
field120=TESNPC_vftable_TESFullName;
field130=TESNPC_vftable_ActorValueOwner;
field138=TESNPC_vftable_BGSDestructibleObjectForm;
field148=TESNPC_vftable_BGSSkinForm;
field158=TESNPC_vftable_BaseFormComponent;
field160=TESNPC_vftable_IKeywordFormBase;
field178=TESNPC_vftable_BGSAttackDataForm;
field188=TESNPC_vftable_BGSPerkRankArray;
field1a0=TESNPC_vftable_BGSPropertySheet;
field1b0=TESNPC_vftable_TESRaceForm;
field1c0=TESNPC_vftable_BGSOverridePackCollection;
field1f8=TESNPC_vftable_BGSForcedLocRefType;
field208=TESNPC_vftable_BGSNativeTerminalForm;
field218=TESNPC_vftable_BSTEventSink;
ClearData();
if(IsListed()){BSSimpleList<TESNPC*>* next=TESNPC_CharGenPresetFaceList.m_pkNext;if(next||TESNPC_CharGenPresetFaceList.m_item){BSSimpleList<TESNPC*>* current=&TESNPC_CharGenPresetFaceList;BSSimpleList<TESNPC*>* previous=current;while(current){if(current->m_item==this)break;previous=current;current=current->m_pkNext;}if(current){if(current==&TESNPC_CharGenPresetFaceList){if(next){TESNPC_CharGenPresetFaceList.m_pkNext=next->m_pkNext;TESNPC_CharGenPresetFaceList.m_item=next->m_item;next->m_pkNext=0;BSSimpleList_TESNPC_RemoveAll(next,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(next,false);}else TESNPC_CharGenPresetFaceList.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_TESNPC_RemoveAll(current,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(current,false);}}}}
if(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->source.BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&field218);
BSFixedStringCS_dtor(&field298);BGSAttachParentArray_dtor(&field220);field218=BSTEventSink_MenuOpenCloseEvent_vftable;field208=BaseFormComponent_vftable;field1f8=BaseFormComponent_vftable;BGSOverridePackCollection_dtor(&field1c0);field1b0=BaseFormComponent_vftable;TESActorBase_dtor();
}
}   // namespace ns_TESNPC_dtor

// @f4 0x1405b0ea0  shared/tesforms/character/TESNPC.cpp:2724
namespace ns_TESNPC_Copy {
// A form component that copies itself from another form's.
class Items
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyData(const void* data, void* owner);
};

// The component a form returns for a four-character type code.
class BaseFormComponent
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void CopyFrom(const BaseFormComponent* other);
};

class BGSAttachParentArray
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyFrom(const BGSAttachParentArray* other, void* owner);
};

struct HeapManager
{
    void* unk00;
};

// An array of entries this form owns while bit 8 of its flags is set.
struct CreatureSounds : BSTArrayHeapAllocator
{
    BSTArrayBase items;                  // 0x10
};

struct ExtraStatRecord;

// The actor-base form whose components and settings are copied.
class ActorBaseForm
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn3a();
    virtual void vfn3b();
    virtual void vfn3c();
    virtual void vfn3d();
    virtual void vfn3e();
    virtual void vfn3f();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual const void* GetComponentData68() const;
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn4a();
    virtual void vfn4b();
    virtual void vfn4c();
    virtual void vfn4d();
    virtual void vfn4e();
    virtual void vfn4f();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn5a();
    virtual void vfn5b();
    virtual void vfn5c();
    virtual void vfn5d();
    virtual void vfn5e();
    virtual void vfn5f();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void* GetLinkedData();
    virtual void SetLinkedData(void* data);

    uint8_t unk008[0x1a - 0x08];
    uint8_t typeCode;                    // 0x1a
    uint8_t unk01b[0x30 - 0x1b];
    Items component30;         // 0x30
    uint8_t unk038[0x68 - 0x38];
    uint64_t component68;                // 0x68
    uint32_t flags;                      // 0x70
    uint8_t unk074[0xe8 - 0x74];
    uint8_t componentE8[0x10];           // 0xe8
    uint8_t componentF8[0x28];           // 0xf8
    uint8_t component120[0x18];          // 0x120
    uint8_t component138[0x10];          // 0x138
    uint8_t component148[0x10];          // 0x148
    uint8_t component158[0x20];          // 0x158
    uint8_t component178[0x10];          // 0x178
    uint8_t component188[0x18];          // 0x188
    uint8_t component1A0[0x10];          // 0x1a0
    uint8_t component1B0[0x10];          // 0x1b0
    uint8_t component1C0[0x38];          // 0x1c0
    uint8_t component1F8[0x10];          // 0x1f8
    uint8_t component208[0x18];          // 0x208
    BGSAttachParentArray component220;       // 0x220
    uint8_t unk228[0x238 - 0x228];
    void* unk238;                        // 0x238
    void* pCl;                        // 0x240
    uint8_t unk248[0x250 - 0x248];
    void* pGiftFilter;                        // 0x250
    uint8_t unk258[0x278 - 0x258];
    uint32_t MorphWeight_x;                     // 0x278
    uint32_t MorphWeight_y;                     // 0x27c
    uint32_t MorphWeight_z;                     // 0x280
    uint32_t fHeight;                     // 0x284
    uint32_t fHeightMax;                     // 0x288
    uint8_t unk28c[0x290 - 0x28c];
    void* entries;                       // 0x290, an OwnedEntryArray* while bit 8 of flags is set
    uint8_t name298[0x08];               // 0x298
    void* pFarSkin;                        // 0x2a0
    void* pPowerArmorFurn;                        // 0x2a8
    void* pDefOutfit;                        // 0x2b0
    void* pSleepOutfit;                        // 0x2b8
    void* pDefaultPackList;                        // 0x2c0
    void* pCrimeFaction;                        // 0x2c8
    uint8_t unk2d0[0x2d8 - 0x2d0];
    ExtraStatRecord* statRecord;         // 0x2d8
    uint8_t unk2e0[0x2e9 - 0x2e0];
    bool ucSoundLevel;                         // 0x2e9

    bool OwnsEntries() const
    {
        return (flags >> 8) & 1;
    }

    CreatureSounds* OwnedEntries() const
    {
        return OwnsEntries() ? static_cast<CreatureSounds*>(entries) : NULL;
    }

    void* SharedEntries() const
    {
        return OwnsEntries() ? NULL : entries;
    }
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* object, bool aligned);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);

void TESAIForm_CopyComponent(void* component, const void* source);
void TESSpellList_CopyComponent(void* component, const void* source);
void TESRaceForm_CopyComponent(void* component, const void* source);
void TESActorBaseData_CopyComponent(void* component, const void* source);
void TESFullName_CopyComponent(void* component, const void* source);
BaseFormComponent* TESForm_GetFormComponent_2(ActorBaseForm* form, uint32_t type);
void BGSDestructibleObjectForm_CopyComponent(void* component, const void* source);
void BGSKeywordForm_CopyComponent(void* component, const void* source);
void BGSAttackDataForm_CopyComponent(void* component, const void* source);
void BGSOverridePackCollection_CopyComponent(void* component, const void* source);
void BGSPerkRankArray_CopyComponent(void* component, const void* source);
void BGSPropertySheet_CopyComponent_TESForm(void* component, const void* source, ActorBaseForm* owner);
void BGSNativeTerminalForm_CopyComponent(void* component, const void* source);
void BGSSkinForm_CopyComponent(void* component, const void* source);
void BGSForcedLocRefType_CopyComponent_TESForm(void* component, const void* source, ActorBaseForm* owner);
void BSFixedStringCS_operator_assign(void* name, const void* source);
void TESNPC_CopyHeadData(ActorBaseForm* form, ActorBaseForm* source, bool copyAll);
void* TESNPC_GetOrCreateCreatureSounds(ActorBaseForm* form);
void CreatureSounds_Copy(void* entries, CreatureSounds* source);
void TESNPC_SetSoundCreature(ActorBaseForm* form, void* entries);
ExtraStatRecord* BSTArray_float_BSTArrayHeapAllocator_ctor_uint(void* memory, uint32_t count);
void BSTArray_float_BSTArrayHeapAllocator_AddN(ExtraStatRecord* record, const float* value, uint32_t count);
void BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(const ExtraStatRecord* source, ExtraStatRecord* record);
void BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor(ExtraStatRecord* record, uint32_t flags);
float TESNPC_GetFacialBoneMorphIntensity(ActorBaseForm* form);
void TESNPC_SetFacialBoneMorphIntensity(ActorBaseForm* form, float value);

// Copies another actor-base form's components and settings into this one.
void TESNPC_Copy(ActorBaseForm* form, ActorBaseForm* source)
{
    if (source->typeCode != 0x2d)
        return;

    if (CreatureSounds* owned = form->OwnedEntries())
    {
        if (owned->data != NULL)
        {
            owned->Deallocate();
            owned->items.size = 0;
        }
        BSTArrayBase_dtor(&owned->items);
        BSTArrayHeapAllocator_dtor(owned);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owned, false);
    }
    form->entries = NULL;

    TESAIForm_CopyComponent(form->componentF8, source->componentF8);
    TESSpellList_CopyComponent(form->componentE8, source->componentE8);
    TESRaceForm_CopyComponent(form->component1B0, source->component1B0);
    TESActorBaseData_CopyComponent(&form->component68, &source->component68);
    TESFullName_CopyComponent(form->component120, source->component120);
    BaseFormComponent* target = TESForm_GetFormComponent_2(form, 'TNCC');
    const BaseFormComponent* from = TESForm_GetFormComponent_2(source, 'TNCC');
    target->CopyFrom(from);
    BGSDestructibleObjectForm_CopyComponent(form->component138, source->component138);
    BGSKeywordForm_CopyComponent(form->component158, source->component158);
    BGSAttackDataForm_CopyComponent(form->component178, source->component178);
    BGSOverridePackCollection_CopyComponent(form->component1C0, source->component1C0);
    BGSPerkRankArray_CopyComponent(form->component188, source->component188);
    BGSPropertySheet_CopyComponent_TESForm(form->component1A0, source->component1A0, form);
    BGSNativeTerminalForm_CopyComponent(form->component208, source->component208);
    BGSSkinForm_CopyComponent(form->component148, source->component148);
    form->component30.CopyData(source->GetComponentData68(), form);
    form->component220.CopyFrom(&source->component220, form);
    BGSForcedLocRefType_CopyComponent_TESForm(form->component1F8, source->component1F8, form);
    form->unk238 = source->unk238;
    BSFixedStringCS_operator_assign(form->name298, source->name298);
    form->pCl = source->pCl;
    form->pDefOutfit = source->pDefOutfit;
    form->pSleepOutfit = source->pSleepOutfit;
    form->pDefaultPackList = source->pDefaultPackList;
    form->SetLinkedData(source->GetLinkedData());
    form->pCrimeFaction = source->pCrimeFaction;
    TESNPC_CopyHeadData(form, source, true);
    form->pPowerArmorFurn = source->pPowerArmorFurn;
    form->fHeight = source->fHeight;
    form->fHeightMax = source->fHeightMax;
    form->MorphWeight_x = source->MorphWeight_x;
    form->MorphWeight_y = source->MorphWeight_y;
    form->MorphWeight_z = source->MorphWeight_z;

    if (source->OwnedEntries() != NULL)
    {
        void* entries = TESNPC_GetOrCreateCreatureSounds(form);
        CreatureSounds_Copy(entries, source->OwnedEntries());
    }
    else
        TESNPC_SetSoundCreature(form, source->SharedEntries());

    form->ucSoundLevel = source->ucSoundLevel;
    form->pGiftFilter = source->pGiftFilter;
    form->pFarSkin = source->pFarSkin;

    if (source->statRecord != NULL)
    {
        if (form->statRecord == NULL)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
            ExtraStatRecord* record = memory != NULL ? BSTArray_float_BSTArrayHeapAllocator_ctor_uint(memory, 5) : NULL;
            form->statRecord = record;
            const float zero = 0.0f;
            BSTArray_float_BSTArrayHeapAllocator_AddN(record, &zero, 5);
        }
        BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(source->statRecord, form->statRecord);
    }
    else if (form->statRecord != NULL)
    {
        BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor(form->statRecord, 1);
        form->statRecord = NULL;
    }

    TESNPC_SetFacialBoneMorphIntensity(form, TESNPC_GetFacialBoneMorphIntensity(source));
}
}   // namespace ns_TESNPC_Copy

// @f4 0x1405b1810  shared/tesforms/character/TESNPC.cpp:6742
namespace ns_TESNPC_ScaleFaceBones_NiAVObject {
struct Object;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    Object* object;
    bool* flag;
};

void BSVisit_TraverseScenegraphNodes_lambda_e90c382f(Target* target, Pack* pack);

// Runs the worker on the target with the object and flag.
void TESNPC_ScaleFaceBones_NiAVObject(Object* object, Target* apRoot, bool aUpdate3D)
{
    Pack scaleBones = { object, &aUpdate3D };
    BSVisit_TraverseScenegraphNodes_lambda_e90c382f(apRoot, &scaleBones);
}
}   // namespace ns_TESNPC_ScaleFaceBones_NiAVObject

// @f4 0x1405b1850  shared/tesforms/character/TESNPC.cpp:6756
namespace ns_TESNPC_ScaleFaceBones_BSSkin {

const char* BSstristr(const char* apStr, const char* apSubStr);

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator() : m_pCurr(0) {}
        explicit const_iterator(const T* apCurr) : m_pCurr(apCurr) {}
        const T& operator*() const { return *m_pCurr; }
        const_iterator& operator++() { ++m_pCurr; return *this; }
        bool operator!=(const const_iterator& arOther) const { return m_pCurr != arOther.m_pCurr; }
        const T* m_pCurr;
    };

    const_iterator begin() const
    {
        return const_iterator(this->size == 0 ? 0 : static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(this->size == 0 ? 0 : static_cast<const T*>(this->data) + this->size);
    }
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    };
}

class TESNPC
{
public:
    void ScaleFaceBones(BSSkin::Instance* apSkin) const;

private:
    void MorphFaceBone(NiAVObject* apBone, bool abScale) const;
};

extern "C" const char str_skin_bone[];

// src: PC_PDB_2019 0x1405b1850
void TESNPC::ScaleFaceBones(BSSkin::Instance* apSkin) const
{
    for (const NiAVObject* pBone : apSkin->BoneA)
    {
        if (pBone)
        {
            const char* pName = pBone->m_kName.QString();
            if (pName && BSstristr(pName, str_skin_bone) == pName)
                MorphFaceBone(const_cast<NiAVObject*>(pBone), true);
        }
    }
}
}   // namespace ns_TESNPC_ScaleFaceBones_BSSkin

// @f4 0x1405b2990  shared/tesforms/character/TESNPC.cpp:7449
namespace ns_TESNPC_InstanceData_PostAttach3D {
struct NiAVObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void* unk20();
};

struct Form
{
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x418 - 0x1b];
    void* unk418;
};

void TBO_InstanceData_PostAttach3D(void* a, void* b, void* c);
void NiNode_ForEachChild_lambda_20415c28(void* target, void** handle);

void TESNPC_InstanceData_PostAttach3D(void* a, NiAVObject* obj, Form* apRef)
{
    TBO_InstanceData_PostAttach3D(a, obj, apRef);

    if (obj == 0)
        return;

    void* result = obj->unk20();
    if (result == 0)
        return;

    void* value = 0;
    if (apRef != 0)
    {
        Form* selected = (apRef->type == 0x41) ? apRef : 0;
        if (selected != 0)
            value = selected->unk418;
    }

    void* local = value;
    if (local == 0)
        return;

    void* handle = &local;
    NiNode_ForEachChild_lambda_20415c28(result, &handle);
}
}   // namespace ns_TESNPC_InstanceData_PostAttach3D

// @f4 0x1405b2a10  shared/tesforms/character/TESNPC.cpp:7523
namespace ns_TESNPC_InstanceData_GetKeywordData {
class BGSKeywordForm;
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* TESNPC_InstanceData_GetKeywordData(InstanceData* self) {
    return self->unk28;
}
}   // namespace ns_TESNPC_InstanceData_GetKeywordData

// @f4 0x1405b2a20  shared/tesforms/character/TESNPC.cpp:7529
namespace ns_TESNPC_InstanceData_CreateKeywordData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* BGSKeywordForm_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct InstanceData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void TESNPC_InstanceData_CreateKeywordData(InstanceData* self)
{
    void** vtbl = reinterpret_cast<void**>(self->vtable);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[2]);
    func(self);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (mem != nullptr) {
        self->unk28 = BGSKeywordForm_ctor(mem);
    } else {
        self->unk28 = nullptr;
    }
}
}   // namespace ns_TESNPC_InstanceData_CreateKeywordData

// @f4 0x1405b2a90  shared/tesforms/character/TESNPC.cpp:7536
class NPCInstanceExtra {
public:
  virtual ~NPCInstanceExtra();
};
// src: RTTI for TESNPC::InstanceData, reasoned owned extra-data cleanup.
void ClearNPCInstanceExtra(void *instance) {
  NPCInstanceExtra **extra = reinterpret_cast<NPCInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x28);
  if (*extra)
    delete *extra;
  *extra = 0;
}

// @f4 0x1405b2ac0  shared/tesforms/character/TESNPC.cpp:7544
namespace ns_TESNPC_InstanceData_GetEnchantmentArray {
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pForcedInventory;
    void* pEnchantments;
};

void* TESNPC_InstanceData_GetEnchantmentArray(InstanceData* self) {
    return self->pEnchantments;
}
}   // namespace ns_TESNPC_InstanceData_GetEnchantmentArray

// @f4 0x1405b2ad0  shared/tesforms/character/TESNPC.cpp:7550
namespace ns_TESNPC_InstanceData_CreateEnchantmentArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct InstanceData {
    uint8_t unk00[0x18];
    void* field18;
};

extern "C" void TESNPC_InstanceData_CreateEnchantmentArray(InstanceData* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(InstanceData*)>(vtable[8])(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(static_cast<uint8_t*>(mem) + 0x10);
        self->field18 = mem;
    } else {
        self->field18 = nullptr;
    }
}
}   // namespace ns_TESNPC_InstanceData_CreateEnchantmentArray

// @f4 0x1405b2b60  shared/tesforms/character/TESNPC.cpp:7557
namespace ns_TESNPC_InstanceData_DeleteEnchantmentArray {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Array : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class InstanceData
{
public:
    void TESNPC_InstanceData_DeleteEnchantmentArray();

    char pad[0x18];
    Array* items;     // 0x18
};

void InstanceData::TESNPC_InstanceData_DeleteEnchantmentArray()
{
    Array* array = items;
    if (array)
    {
        array->~Array();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, array, false);
    }
    items = 0;
}
}   // namespace ns_TESNPC_InstanceData_DeleteEnchantmentArray

// @f4 0x1405b2c00  shared/tesforms/character/TESNPC.cpp:7565
namespace ns_TESNPC_InstanceData_GetMaterialSwapArray {
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pForcedInventory;
    uint64_t pEnchantments;
    void* pMaterialSwapA;
};

void* TESNPC_InstanceData_GetMaterialSwapArray(InstanceData* self) {
    return self->pMaterialSwapA;
}
}   // namespace ns_TESNPC_InstanceData_GetMaterialSwapArray

// @f4 0x1405b2c10  shared/tesforms/character/TESNPC.cpp:7571
namespace ns_TESNPC_InstanceData_CreateMaterialSwapArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct InstanceData {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void TESNPC_InstanceData_CreateMaterialSwapArray(InstanceData* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*)>(vtbl[0xb])(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk20 = mem;
        return;
    }
    self->unk20 = nullptr;
}
}   // namespace ns_TESNPC_InstanceData_CreateMaterialSwapArray

// @f4 0x1405b2ca0  shared/tesforms/character/TESNPC.cpp:7578
namespace ns_TESNPC_InstanceData_DeleteMaterialSwapArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

struct InstanceData {
    uint8_t pad0[0x20];
    BSTPointerArray* array;
};

void TESNPC_InstanceData_DeleteMaterialSwapArray(InstanceData* holder)
{
    BSTPointerArray* arr = holder->array;
    if (arr != nullptr)
    {
        if (arr->data != nullptr)
        {
            arr->Deallocate();
            arr->size = 0;
        }
        BSTArrayBase_dtor((uint8_t*)arr + 0x10);
        BSTArrayHeapAllocator_dtor(arr);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arr, 0);
        holder->array = nullptr;
    }
    else
    {
        holder->array = nullptr;
    }
}
}   // namespace ns_TESNPC_InstanceData_DeleteMaterialSwapArray

// @f4 0x1405b2d40  shared/tesforms/character/TESNPC.cpp:7586
namespace ns_TESNPC_InstanceData_GetColorRemappingIndex {
// src: reasoned name - one instance's data block whose scale field this accessor returns.
class InstanceData
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float unk30;
};

float TESNPC_InstanceData_GetColorRemappingIndex(InstanceData* instance)
{
    return instance->unk30;
}
}   // namespace ns_TESNPC_InstanceData_GetColorRemappingIndex

// @f4 0x1405b2d50  shared/tesforms/character/tesnpcbridge.cxx:137
namespace ns_TESNPC_CreateInstanceData {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    TBO_InstanceData() throw() {}
    virtual ~TBO_InstanceData();
};

class TESNPC
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void v78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void v82();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apCopyFrom) const;

    char pad8[0x74 - 8];
    uint16_t wField74;

    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData(const TESNPC* npc) throw() : p0(0), p1(0), p2(0), p3(0), fMax(FLT_MAX), wValue(npc->wField74) {}
        virtual ~InstanceData();
        const InstanceData& operator=(const InstanceData& other);

        static void* operator new(size_t size) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
        }

        void* p0;
        void* p1;
        void* p2;
        void* p3;
        float fMax;
        uint16_t wValue;
    };
};

// src: PC_PDB_2019 0x1405b2d50
TBO_InstanceData* TESNPC::CreateInstanceData(const TBO_InstanceData* apCopyFrom) const
{
    InstanceData* data = new InstanceData(this);
    if (apCopyFrom)
        *data = *(const InstanceData*)apCopyFrom;
    return data;
}
}   // namespace ns_TESNPC_CreateInstanceData

// @f4 0x1405b2e00  shared/tesforms/character/TESNPC.cpp:7288
namespace ns_TESNPC_HasKeyword {
class BGSKeyword;
class TBO_InstanceData;
// addr: 0x1405b2e00
// src: reasoned name -- TESNPC::HasKeyword, PC_PDB_2019 0x1405b2e00

extern "C" bool BGSKeywordForm_HasKeyword(const void* self, const void* kw, const void* data);
extern "C" int TESActorBase_GetSex(void* npc);
extern "C" void* FemaleKeyword_pForm;

struct TemplateData { char pad[0x1d8]; unsigned int flags; };
struct TESNPC { char pad[0x58]; TemplateData* tmpl; };

bool TESNPC_HasKeyword(const TESNPC* self, const BGSKeyword* apKeyword, const TBO_InstanceData* apData)
{
    bool result = BGSKeywordForm_HasKeyword(self, apKeyword, apData);
    if (!result) {
        char* b = (char*)self;
        bool usesTemplate = (bool)((*(unsigned int*)(b - 0x150) >> 3) & 1);
        if (!(usesTemplate && self->tmpl && (bool)((self->tmpl->flags >> 9) & 1))) {
            if (FemaleKeyword_pForm && FemaleKeyword_pForm == apKeyword) {
                bool female = (bool)((*(unsigned int*)(b - 0xf0) >> 19) & 1);
                result = (TESActorBase_GetSex(b - 0x160) == 1) == !female;
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_HasKeyword

// @f4 0x1405b2e90  shared/tesforms/character/TESNPC.cpp:7310
// Looks up an entry in the member container at +0x60 and returns it, or null.
// src: reasoned name
extern "C" void* BGSSoundTagComponent_LookupTag(void* container);

// Dispatches the argument to the object's handler.  src: reasoned name
extern "C" void TESRace_GetSoundForTag(void* object, void* argument);

// The host: an entry table at +0x60 and the handler object at +0x1b8.
// src: reasoned name
struct Host {
    uint8_t m_pad00[0x60];    // 0x000
    uint8_t m_table[0x158];   // 0x060
    void* m_object;           // 0x1b8
};

// Runs the handler stored on the host unless the table already has an entry.
// src: reasoned name
void Host_Dispatch(Host* self, void* argument)
{
    if (BGSSoundTagComponent_LookupTag(self->m_table) != 0)
        return;

    void* object = self->m_object;
    if (!object)
        return;

    TESRace_GetSoundForTag(object, argument);
}

// @f4 0x1405b2ee0  shared/tesforms/character/TESNPC.cpp:726
namespace ns_TESNPC_GetModel {

struct FaceData;
extern const char str_empty[];
const char* TESRace_GetModel(FaceData* data, SEX sex, bool full);

class TESNPC {
public:
    SEX GetSex();
    const char* GetModel(bool full);

    uint8_t unk000[0x1b8];
    FaceData* faceData;
};

// The name from the NPC's face data for its sex, or an empty string.
const char* TESNPC::GetModel(bool abChargen) {
    FaceData* data = faceData;
    if (data) {
        return TESRace_GetModel(data, GetSex(), abChargen);
    }
    return str_empty;
}
}   // namespace ns_TESNPC_GetModel

// @f4 0x1405b2f30  shared/tesforms/character/TESNPC.cpp:751
namespace ns_TESNPC_GetBehaviorGraphName {

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& other) throw();

    const char* pData;
};


class TESRace
{
public:
    char pad00[0x2e8];
    TESModel behaviorGraph[2];      // 0x2e8, stride 0x30
};

class TESNPC
{
public:
    SEX GetSex();
    void GetBehaviorGraphName(BSFixedString& aOutFileName) const;

    char pad00[0x1b8];
    TESRace* pRace;                 // 0x1b8
};

// src: PC_PDB_2019 0x1405b2f30
void TESNPC::GetBehaviorGraphName(BSFixedString& aOutFileName) const
{
    TESRace* race = pRace;
    if (race)
    {
        SEX sex = ((TESNPC*)this)->GetSex();
        aOutFileName = BSFixedString(race->behaviorGraph[sex].GetModel());
    }
}
}   // namespace ns_TESNPC_GetBehaviorGraphName

// @f4 0x1405b2fa0  shared/tesforms/character/TESNPC.cpp:761
namespace ns_TESNPC_GetRootBehaviorGraphName {
extern "C" uint32_t TESActorBase_GetSex(void* self);
extern "C" bool TESNPC_GetRootBehaviorGraphName_TESRace(void* self, uint32_t a, void* b, uint32_t c);

class TESRace;
struct TESNPC {
    uint8_t unk00[0x1b8];
    TESRace* pFormRace;
};

extern "C" bool TESNPC_GetRootBehaviorGraphName(TESNPC* self, void* arOutFileName)
{
    void* p = self->pFormRace;
    if (p != nullptr) {
        uint32_t v = TESActorBase_GetSex(self);
        if (TESNPC_GetRootBehaviorGraphName_TESRace(p, v, arOutFileName, 0)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESNPC_GetRootBehaviorGraphName

// @f4 0x1405b31a0  shared/tesforms/character/TESNPC.cpp:809
namespace ns_TESNPC_GetChargenModelName {
// TESNPC_GetChargenModelName: builds a face-bones model path from a model path by dropping its 4-character
// extension and appending "_female" (when asked) and "_faceBones.nif".

void TESNPC_GetChargenModelName(char* apBuffer, unsigned int auiBufferLength, const char* apModelName, bool abFemale)
{
    if (apModelName) {
        size_t len = strlen(apModelName);
        if (len > 4) {
            size_t baseLen = len - 4;
            if (auiBufferLength > baseLen) {
                strncpy_s(apBuffer, baseLen + 1, apModelName, baseLen);
                apBuffer[len - 4] = 0;
                if (abFemale) {
                    strcat_s(apBuffer, auiBufferLength, "_female");
                }
                strcat_s(apBuffer, auiBufferLength, "_faceBones.nif");
            }
        }
    }
}
}   // namespace ns_TESNPC_GetChargenModelName

// @f4 0x1405b3240  shared/tesforms/character/TESNPC.cpp:6852
namespace ns_TESNPC_GetXPValue {
class TESRace {
public:
    unsigned short GetBaseXPValue() const
    {
        // RACE_DATA starts at 0x180; its XP value is at 0x84.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x204);
    }
};

class TESNPC {
public:
    class InstanceData {
    public:
        unsigned short GetXPValueOffset() const
        {
            return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x34);
        }
    };

    short GetXPValue(const InstanceData* instance) const;

private:
    const TESRace* GetFormRace() const
    {
        // TESRaceForm starts at 0x1b0; its race pointer is at 0x08.
        return *reinterpret_cast<TESRace* const*>(reinterpret_cast<const char*>(this) + 0x1b8);
    }

    unsigned short GetXPValueOffset() const
    {
        // TESActorBaseData starts at 0x68; actorData.xpValueOffset is at 0x0c.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x74);
    }
};

// src: PC_PDB_2019 0x1405b3240
short TESNPC::GetXPValue(const InstanceData* apData) const
{
    const TESRace* race = GetFormRace();
    unsigned short raceXP = race ? race->GetBaseXPValue() : 0;
    return static_cast<short>(raceXP + (apData ? apData->GetXPValueOffset() : GetXPValueOffset()));
}
}   // namespace ns_TESNPC_GetXPValue

// @f4 0x1405b36e0  shared/tesforms/character/TESNPC.cpp:3611
namespace ns_TESNPC_CopyMorphAndHeadDataFromNPC {
// addr: 0x1405b36e0
// src: PC_PDB_2019 0x1405b36e0
// src: public symbol name TESNPC::CopyMorphAndHeadDataFromNPC(apSource), copies the morph weight and body morph region values, then the head data


// A heap array of floats: the block pointer first, the element count at 0x10.
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline const float& operator[](uint32_t aiIndex) const { return ((const float*)data)[aiIndex]; }
};

class BGSCharacterMorph
{
public:
    enum BODY_MORPH_REGION
    {
        BMR_TORSO = 0,
        BMR_COUNT = 5
    };
};

class TESObjectARMO;
class TESFurniture;
class TESNPC
{
public:
    void TESNPC_CopyMorphAndHeadDataFromNPC(const TESNPC* apSource);
    __forceinline float GetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion) const
    {
        float fValue = 0.0f;
        if (pMorphRegionSliderValuesA && aeRegion != BGSCharacterMorph::BMR_COUNT)
            fValue = (*pMorphRegionSliderValuesA)[aeRegion];
        return fValue;
    }
    void TESNPC_SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue);
    void TESNPC_CopyHeadData(const TESNPC* apSource, bool abCopyHeadParts);

    uint64_t m_unk000, m_unk008, m_unk010, m_unk018;
    uint64_t m_unk020, m_unk028, m_unk030, m_unk038;
    uint64_t m_unk040, m_unk048, m_unk050, m_unk058;
    uint64_t m_unk060, m_unk068, m_unk070, m_unk078;
    uint64_t m_unk080, m_unk088, m_unk090, m_unk098;
    uint64_t m_unk0A0, m_unk0A8, m_unk0B0, m_unk0B8;
    uint64_t m_unk0C0, m_unk0C8, m_unk0D0, m_unk0D8;
    uint64_t m_unk0E0, m_unk0E8, m_unk0F0, m_unk0F8;
    uint64_t m_unk100, m_unk108, m_unk110, m_unk118;
    uint64_t m_unk120, m_unk128, m_unk130, m_unk138;
    uint64_t m_unk140, m_unk148, m_unk150, m_unk158;
    uint64_t m_unk160, m_unk168, m_unk170, m_unk178;
    uint64_t m_unk180, m_unk188, m_unk190, m_unk198;
    uint64_t m_unk1A0, m_unk1A8, m_unk1B0, m_unk1B8;
    uint64_t m_unk1C0, m_unk1C8, m_unk1D0, m_unk1D8;
    uint64_t m_unk1E0, m_unk1E8, m_unk1F0, m_unk1F8;
    uint64_t m_unk200, m_unk208, m_unk210, m_unk218;

    uint64_t AttachParents[3];          // +0x220
    uint64_t data;                      // +0x238
    TESClass* pCl;                          // +0x240
    void* pHeadRelatedData;             // +0x248
    BGSListForm* pGiftFilter;                  // +0x250
    TESCombatStyle* pCombatStyle;                 // +0x258
    uint32_t iFileOffset;               // +0x260
    uint32_t unk264;                    // +0x264
    TESRace* pOriginalRace;                // +0x268
    TESNPC* pFaceNPC;                   // +0x270
    NiPoint3 MorphWeight;               // +0x278
    float fHeight;                      // +0x284
    float fHeightMax;                   // +0x288
    CreatureSounds* pSoundCreature;               // +0x290
    uint64_t ShortName;                 // +0x298
    TESObjectARMO* pFarSkin;                     // +0x2A0
    TESFurniture* pPowerArmorFurn;              // +0x2A8
    BGSOutfit* pDefOutfit;                   // +0x2B0
    BGSOutfit* pSleepOutfit;                 // +0x2B8
    BGSListForm* pDefaultPackList;             // +0x2C0
    TESFaction* pCrimeFaction;                // +0x2C8
    void* pHeadPartsA;                  // +0x2D0
    FloatArray* pMorphRegionSliderValuesA;  // +0x2D8
};

void TESNPC::TESNPC_CopyMorphAndHeadDataFromNPC(const TESNPC* apSource)
{
    MorphWeight = apSource->MorphWeight;

    for (uint32_t i = 0; i < BGSCharacterMorph::BMR_COUNT; ++i)
    {
        BGSCharacterMorph::BODY_MORPH_REGION eRegion = (BGSCharacterMorph::BODY_MORPH_REGION)i;
        TESNPC_SetBodyMorphRegionValue(eRegion, apSource->GetBodyMorphRegionValue(eRegion));
    }

    TESNPC_CopyHeadData(apSource, false);
}
}   // namespace ns_TESNPC_CopyMorphAndHeadDataFromNPC

// @f4 0x1405b3770  shared/tesforms/character/TESNPC.cpp:3589
namespace ns_TESNPC_GetRootFaceNPC {
class TESFileArray;
class BGSTransform;
class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;
class TESPackage;
class DestructibleObjectData;
class TESObjectARMO;
class BGSAttackDataMap;
class PerkRankData;
class TESRace;
class BGSListForm;
class BGSLocationRefType;
class BGSTerminal;
class TESClass;
class TESCombatStyle;
struct TESNPC {
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* ObjectTemplate_ItemA_pBuffer;
    void* unk40;
    void* unk48;
    void* unk50;
    BGSTransform* PreviewTransform_pTransform;
    void* SoundTagComponent;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    void* ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    void* FactionsA_pBuffer;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* pContainerObjectsA;
    void* unkE0;
    void* unkE8;
    void* pSpellData;
    void* unkF8;
    void* unk100;
    void* unk108;
    TESPackage* AIPackList_listPackages_m_item;
    void* AIPackList_listPackages_m_pkNext;
    void* unk120;
    void* strFullName;
    void* unk130;
    void* unk138;
    DestructibleObjectData* pData;
    void* unk148;
    TESObjectARMO* pFormSkin;
    void* unk158;
    void* unk160;
    void* pKeywordsA;
    void* unk170;
    void* unk178;
    BGSAttackDataMap* spAttackDataMap;
    void* unk188;
    PerkRankData* pPerksA;
    void* unk198;
    void* unk1A0;
    void* pProperties;
    void* unk1B0;
    TESRace* pFormRace;
    void* unk1C0;
    BGSListForm* pSpectatorOverRidePackList;
    BGSListForm* pObserveCorpseOverRidePackList;
    BGSListForm* pGuardWarnOverRidePackList;
    BGSListForm* pEnterCombatOverRidePackList;
    BGSListForm* pFollowerCommandPackList;
    BGSListForm* pElevatorOverRidePackList;
    void* unk1F8;
    BGSLocationRefType* pForcedType;
    void* unk208;
    BGSTerminal* pTerminal;
    void* unk218;
    void* unk220;
    void* AttachParents_pArray;
    void* unk230;
    void* data;
    TESClass* pCl;
    void* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    void* unk260;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
};

TESNPC* TESNPC_GetRootFaceNPC(TESNPC* node)
{
    while (node->pFaceNPC != 0)
        node = node->pFaceNPC;
    return node;
}
}   // namespace ns_TESNPC_GetRootFaceNPC

// @f4 0x1405b37a0  shared/tesforms/character/TESNPC.cpp:3600
namespace ns_TESNPC_GetRootFaceNPC_2 {
class TESFileArray;
class BGSTransform;
class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;
class TESPackage;
class DestructibleObjectData;
class TESObjectARMO;
class BGSAttackDataMap;
class PerkRankData;
class TESRace;
class BGSListForm;
class BGSLocationRefType;
class BGSTerminal;
class TESClass;
class TESCombatStyle;
struct TESNPC {
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* ObjectTemplate_ItemA_pBuffer;
    void* unk40;
    void* unk48;
    void* unk50;
    BGSTransform* PreviewTransform_pTransform;
    void* SoundTagComponent;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    void* ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    void* FactionsA_pBuffer;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* pContainerObjectsA;
    void* unkE0;
    void* unkE8;
    void* pSpellData;
    void* unkF8;
    void* unk100;
    void* unk108;
    TESPackage* AIPackList_listPackages_m_item;
    void* AIPackList_listPackages_m_pkNext;
    void* unk120;
    void* strFullName;
    void* unk130;
    void* unk138;
    DestructibleObjectData* pData;
    void* unk148;
    TESObjectARMO* pFormSkin;
    void* unk158;
    void* unk160;
    void* pKeywordsA;
    void* unk170;
    void* unk178;
    BGSAttackDataMap* spAttackDataMap;
    void* unk188;
    PerkRankData* pPerksA;
    void* unk198;
    void* unk1A0;
    void* pProperties;
    void* unk1B0;
    TESRace* pFormRace;
    void* unk1C0;
    BGSListForm* pSpectatorOverRidePackList;
    BGSListForm* pObserveCorpseOverRidePackList;
    BGSListForm* pGuardWarnOverRidePackList;
    BGSListForm* pEnterCombatOverRidePackList;
    BGSListForm* pFollowerCommandPackList;
    BGSListForm* pElevatorOverRidePackList;
    void* unk1F8;
    BGSLocationRefType* pForcedType;
    void* unk208;
    BGSTerminal* pTerminal;
    void* unk218;
    void* unk220;
    void* AttachParents_pArray;
    void* unk230;
    void* data;
    TESClass* pCl;
    void* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    void* unk260;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
};

TESNPC* TESNPC_GetRootFaceNPC_2(TESNPC* node)
{
    while (node->pFaceNPC != 0)
        node = node->pFaceNPC;
    return node;
}
}   // namespace ns_TESNPC_GetRootFaceNPC_2

// @f4 0x1405b37d0  shared/tesforms/character/TESNPC.cpp:5766
namespace ns_TESNPC_ComputeSpectatorOverrideInteruptPackage {
class TESNPC;
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage(void* extraData, void* ref);
extern "C" void* TESNPC_ComputePackage(void* self, void* ref, void* extra);

extern "C" void* TESNPC_ComputeSpectatorOverrideInteruptPackage(TESNPC* self, Actor* apActor)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(apActor->spExtraList.pPtr);
    if (extra != nullptr) {
        void* result = ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage(extra, apActor);
        if (result != nullptr) {
            return result;
        }
    }
    return TESNPC_ComputePackage(self, apActor, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x1c8));
}
}   // namespace ns_TESNPC_ComputeSpectatorOverrideInteruptPackage

// @f4 0x1405b3830  shared/tesforms/character/TESNPC.cpp:5779
namespace ns_TESNPC_ComputeCorpseOverrideInteruptPackage {
uint64_t ExtraDataList_GetExtraAliasInstanceArray(uint64_t);
uint64_t ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage(uint64_t, uint64_t);
void TESNPC_ComputePackage(uint64_t, uint64_t, uint64_t);

void TESNPC_ComputeCorpseOverrideInteruptPackage(int64_t self,int64_t apActor)

{
  int64_t value1;

  value1 = ExtraDataList_GetExtraAliasInstanceArray((uint64_t)(*(uint64_t *)&((fields::Actor *)apActor)->spExtraList_pPtr));
  if ((value1 != 0) && (value1 = ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage((uint64_t)(value1),(uint64_t)(apActor)), value1 != 0)) {
    return;
  }
  TESNPC_ComputePackage((uint64_t)(self),(uint64_t)(apActor),(uint64_t)(*(uint64_t *)&((fields::TESNPC *)self)->pObserveCorpseOverRidePackList));
  return;
}
}   // namespace ns_TESNPC_ComputeCorpseOverrideInteruptPackage

// @f4 0x1405b3890  shared/tesforms/character/TESNPC.cpp:5792
namespace ns_TESNPC_ComputeGuardWarnOverrideInteruptPackage {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage(void* extraData, void* ref);
extern "C" void TESNPC_ComputePackage(void* self, void* ref, void* arg);

class BGSListForm;
struct TESNPC {
    uint8_t unk00[0x1d8];
    BGSListForm* pGuardWarnOverRidePackList;
};

extern "C" void TESNPC_ComputeGuardWarnOverrideInteruptPackage(TESNPC* self, Actor* apActor)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(apActor->spExtraList.pPtr);
    if (extra != nullptr) {
        if (ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage(extra, apActor) != nullptr) {
            return;
        }
    }
    TESNPC_ComputePackage(self, apActor, self->pGuardWarnOverRidePackList);
}
}   // namespace ns_TESNPC_ComputeGuardWarnOverrideInteruptPackage

// @f4 0x1405b38f0  shared/tesforms/character/TESNPC.cpp:5805
namespace ns_TESNPC_ComputeEnterCombatOverrideInteruptPackage {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(void* extraData, void* obj);
extern "C" void TESNPC_ComputePackage(void* self, void* obj, void* arg);

struct TESNPC {
    uint8_t unk00[0x1e0];
    BGSListForm* pEnterCombatOverRidePackList;
};

struct Actor {
    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
};

extern "C" void TESNPC_ComputeEnterCombatOverrideInteruptPackage(TESNPC* self, Actor* apActor)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(apActor->spExtraList);
    if (extra != nullptr) {
        if (ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(extra, apActor) != nullptr) {
            return;
        }
    }
    TESNPC_ComputePackage(self, apActor, self->pEnterCombatOverRidePackList);
}
}   // namespace ns_TESNPC_ComputeEnterCombatOverrideInteruptPackage

// @f4 0x1405b3950  shared/tesforms/character/TESNPC.cpp:5818
namespace ns_TESNPC_ComputeFollowerCommandPackage {
class Actor;
struct TESNPC;

void TESNPC_ComputePackage(TESNPC* object, void* argument, void* member);

class BGSListForm;
struct TESNPC
{
    void TESNPC_ComputeFollowerCommandPackage(Actor* argument);

    uint8_t unk00[0x1E8];
    BGSListForm* pFollowerCommandPackList; // 0x1E8
};

// Forwards with the member.
void TESNPC::TESNPC_ComputeFollowerCommandPackage(Actor* apActor)
{
    TESNPC_ComputePackage(this, apActor, pFollowerCommandPackList);
}
}   // namespace ns_TESNPC_ComputeFollowerCommandPackage

// @f4 0x1405b3970  shared/tesforms/character/TESNPC.cpp:5826
namespace ns_TESNPC_ComputePlayerOnElevatorOverridePackage {
class Actor;
struct TESNPC;

void TESNPC_ComputePackage(TESNPC* object, void* argument, void* member);

class BGSListForm;
struct TESNPC
{
    void TESNPC_ComputePlayerOnElevatorOverridePackage(Actor* argument);

    uint8_t unk00[0x1F0];
    BGSListForm* pElevatorOverRidePackList; // 0x1F0
};

// Forwards with the member.
void TESNPC::TESNPC_ComputePlayerOnElevatorOverridePackage(Actor* apActor)
{
    TESNPC_ComputePackage(this, apActor, pElevatorOverRidePackList);
}
}   // namespace ns_TESNPC_ComputePlayerOnElevatorOverridePackage

// @f4 0x1405b3a30  shared/tesforms/character/TESNPC.cpp:5548
namespace ns_TESNPC_RemoveRelationship {
struct Target;

struct TargetList {
    Target** data;
    uint64_t capacity;
    uint32_t size;
};

struct TESNPC {
    uint8_t unk00[0x2f0];
    TargetList* pRelationshipA;
    void RemoveRelationship(Target* target);
};

void BSTArray_BGSRelationship_BSTArrayHeapAllocator_Remove(TargetList* list, uint32_t index, uint32_t count);
void BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor(TargetList* list, int flags);

void TESNPC::RemoveRelationship(Target* apRel)
{
    TargetList* list = pRelationshipA;
    if (list) {
        uint32_t found = 0xFFFFFFFF;
        uint32_t size = list->size;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (list->data[i] == apRel)
                found = i;
        }
        if (found != 0xFFFFFFFF) {
            BSTArray_BGSRelationship_BSTArrayHeapAllocator_Remove(list, found, 1);
            if (pRelationshipA->size == 0) {
                if (pRelationshipA)
                    BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor(pRelationshipA, 1);
                pRelationshipA = 0;
            }
        }
    }
}
}   // namespace ns_TESNPC_RemoveRelationship

// @f4 0x1405b3ac0  shared/tesforms/character/TESNPC.cpp:5597
namespace ns_TESNPC_HasAssociationType {
class BGSAssociationType;
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindAssociationType {
    BGSAssociationType* pSearchType;
    bool bFound;

    explicit FindAssociationType(BGSAssociationType* apType)
        : pSearchType(apType), bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType == pSearchType) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasAssociationType(BGSAssociationType* apType) const;
};

// src: PC_PDB_2019 0x1405b3ac0, character/TESNPC.cpp:5597-5609.
bool TESNPC::HasAssociationType(BGSAssociationType* apType) const
{
    if (pRelationshipA) {
        FindAssociationType visitor(apType);
        pRelationshipA->ForEach(visitor);
        return visitor.bFound;
    }
    return false;
}
}   // namespace ns_TESNPC_HasAssociationType

// @f4 0x1405b3b20  shared/tesforms/character/TESNPC.cpp:5640
namespace ns_TESNPC_HasFamilyRelationship {
class BGSAssociationType {
public:
    unsigned char formAndLabelData[0x40];
    enum FLAGS { FAMILY = 1 };
    unsigned int uiFlags;

    bool QFamilyAssociation() const { return (uiFlags & FAMILY) != 0; }
};
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindFamilyType {

    bool bFound;

    FindFamilyType()
        : bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType && apRel->pAssocType->QFamilyAssociation()) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasFamilyRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b20, character/TESNPC.cpp:5640-5652.
bool TESNPC::HasFamilyRelationship() const
{
    bool found = false;
    if (pRelationshipA) {
        FindFamilyType visitor;
        pRelationshipA->ForEach(visitor);
        found = visitor.bFound;
    }
    return found;
}
}   // namespace ns_TESNPC_HasFamilyRelationship

// @f4 0x1405b3b80  shared/tesforms/character/TESNPC.cpp:5693
namespace ns_TESNPC_GetBestRelationship {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator {
    T const* pCurr;
};

template<class T, class A> class LocalBSTArray : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetBestRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b80
const BGSRelationship* TESNPC::GetBestRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* best = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest) {
                    highest = value;
                    best = relationship;
                }
                if (value < lowest)
                    lowest = value;
            }
        }
        result = best;
    }
    return result;
}
}   // namespace ns_TESNPC_GetBestRelationship

// @f4 0x1405b3c40  shared/tesforms/character/TESNPC.cpp:5710
namespace ns_TESNPC_GetWorstRelationship {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator {
    T const* pCurr;
};

template<class T, class A> class LocalBSTArray : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetWorstRelationship() const;
};

// src: PC_PDB_2019 0x1405b3c40
const BGSRelationship* TESNPC::GetWorstRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* worst = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest)
                    highest = value;
                if (value < lowest) {
                    lowest = value;
                    worst = relationship;
                }
            }
        }
        result = worst;
    }
    return result;
}
}   // namespace ns_TESNPC_GetWorstRelationship

// @f4 0x1405b3d00  shared/tesforms/character/TESNPC.cpp:5752
namespace ns_TESNPC_MakeFriendIntoEnemyofPlayer {
struct Actor;
struct ActorBase;

// The other side of a relationship.
struct RelationshipOwner {
    void BGSRelationship_SetRelationshipLevel_TESNPC(ActorBase* other, uint32_t level);
};

// A relationship between two characters.
struct Relationship {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RelationshipOwner* owner;
};

int32_t BGSRelationship_GetRelationshipLevel(Relationship* relationship);
ActorBase* Actor_GetNPC(Actor* actor);

// The player.
extern Actor* pPlayer_2;

struct RelationshipArray : BSTArrayHeapAllocator, BSTArrayBase {
    Relationship** begin()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data);
        }
        return result;
    }
    Relationship** end()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data) + size;
        }
        return result;
    }
};

struct TESNPC {
    void TESNPC_MakeFriendIntoEnemyofPlayer();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t pContainerObjectsA;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t pSpellData;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t pProperties;
    uint64_t unk1B0;
    uint64_t pFormRace;
    uint64_t unk1C0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1F8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t data;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pSoundCreature;
    uint64_t ShortName;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint64_t pCrimeFaction;
    uint64_t pHeadPartsA;
    uint64_t pMorphRegionSliderValuesA;
    uint64_t pFacialBoneRegionSliderValues;
    uint64_t unk2E8;
    RelationshipArray* pRelationshipA;
};

// Sets every relationship of level 3 or lower to level 6 toward the player.
void TESNPC::TESNPC_MakeFriendIntoEnemyofPlayer()
{
    RelationshipArray* list = pRelationshipA;
    if (list) {
        Relationship** it = list->begin();
        Relationship** last = list->end();
        for (; it != last; ++it) {
            Relationship* relationship = *it;
            if (relationship && BGSRelationship_GetRelationshipLevel(relationship) <= 3) {
                RelationshipOwner* owner = relationship->owner;
                owner->BGSRelationship_SetRelationshipLevel_TESNPC(Actor_GetNPC(pPlayer_2), BGSRelationship::FOE);
            }
        }
    }
}
}   // namespace ns_TESNPC_MakeFriendIntoEnemyofPlayer

// @f4 0x1405b3da0  shared/tesforms/character/TESNPC.cpp:4068
namespace ns_TESNPC_ProcessEvent {
class BSFixedString {
public:
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

namespace InterfaceStrings {
const BSFixedString& QContainerMenu();
}

enum BSEventNotifyControl {
    kContinue = 0
};

class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

template <typename T>
class BSTEventSource;

template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* a_source) = 0;
};

template <typename T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};


namespace BGSAudio {
void PlayOneShot(const BGSSoundDescriptorForm* apSound, uint32_t auiFlags, const NiPoint3* apPosition, NiAVObject* apObject);
}

class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class PlayerPosHolder {
public:
    uint8_t pad00[0xD0];
    NiPoint3 pos;
};

extern PlayerPosHolder* pPlayer_2;

class TESRace {
public:
    uint8_t pad00[0x3D0];
    BGSSoundDescriptorForm* pCloseLootSound;
};

class TESActorBase {
public:
    virtual ~TESActorBase();
    uint8_t pad08[0x1A8];
};

class TESRaceForm {
public:
    virtual ~TESRaceForm();
    TESRace* pFormRace;
};


class TESNPC
    : public TESActorBase
    , public TESRaceForm
    , public BGSOverridePackCollection
    , public BGSForcedLocRefType
    , public BGSNativeTerminalForm
    , public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal);
};

// src: PC_PDB_2019 0x1405b3da0
BSEventNotifyControl TESNPC::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal) {
    (void)__formal;
    if (arEvent.MenuName == InterfaceStrings::QContainerMenu() && !arEvent.bOpening) {
        if (pFormRace && pFormRace->pCloseLootSound) {
            BGSAudio::PlayOneShot(pFormRace->pCloseLootSound, 0, &pPlayer_2->pos, nullptr);
        }
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenCloseEventSource.UnregisterSink(this);
    }
    return kContinue;
}
}   // namespace ns_TESNPC_ProcessEvent

// @f4 0x1405b3e30  shared/tesforms/character/TESNPC.cpp:309
namespace ns_TESNPC_StoreUniqueActor {
extern unsigned char UniqueActorMap_at_8[];
extern unsigned char UniqueActorMap_pTable[];
extern unsigned char UniqueActorLock[];
__int64 TESObjectREFR_GetOriginalObjectReference();
__declspec(noalias) __int64 BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(__int64, __int64, int, void* __restrict, void* __restrict, void* __restrict);
void BSTScatterTableBase_Rehash_TESNPC_Actor(__int64);
__declspec(noalias) void BSCRC32_GenerateCRC_uint64(void* __restrict, __int64, int);
void BSReadWriteLock_LockForWrite(__int64);
void BSReadWriteLock_UnlockWrite(__int64);

void TESNPC_StoreUniqueActor(__int64 apActor)
{
    __int64 originalObjectReference;
    __int64 v1015;
    __int64 v1016;
    __int64 pnpc;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    unsigned int v1046;
    int v_lh1;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 tESNPC;
    __int64 v1066;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned char tESNPC2;
    __int64 v1099;
    __int64 pprevActor;
    originalObjectReference = (__int64)TESObjectREFR_GetOriginalObjectReference();
    v1015 = (__int64)((__int64)UniqueActorLock);
    v1016 = (__int64)(originalObjectReference);
    pnpc = (__int64)(originalObjectReference);
    BSReadWriteLock_LockForWrite((__int64)(v1015));
    v1030 = (__int64)((__int64)&v_lh1);
    v1031 = (unsigned int)((unsigned int)0);
    v1032 = (__int64)(v1016);
    BSCRC32_GenerateCRC_uint64((void*)((__int64)(v1030)), (__int64)(v1032), (int)((int)(v1031)));
    v1046 = (unsigned int)(v_lh1);
    v1047 = (__int64)((__int64)(*(__int64*)UniqueActorMap_pTable));
    v1048 = (__int64)((__int64)&pprevActor);
    v1049 = (__int64)((__int64)&pnpc);
    v1050 = (__int64)((__int64)UniqueActorMap_at_8);
    v1051 = (__int64)((__int64)&apActor);
    v1052 = (unsigned int)(v1046);
    tESNPC = (__int64)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC((__int64)(v1050), (__int64)(v1047), (int)((int)(v1052)), (void*)((__int64)(v1049)), (void*)((__int64)(v1051)), (void*)((__int64)(v1048)));
    if ((unsigned char)(tESNPC) == (unsigned char)0) {
        do {
            v1066 = (__int64)((__int64)UniqueActorMap_at_8);
            BSTScatterTableBase_Rehash_TESNPC_Actor((__int64)(v1066));
            v1080 = (__int64)((__int64)(*(__int64*)UniqueActorMap_pTable));
            v1081 = (__int64)((__int64)&pprevActor);
            v1082 = (__int64)((__int64)&apActor);
            v1083 = (__int64)((__int64)&pnpc);
            v1084 = (__int64)((__int64)UniqueActorMap_at_8);
            v1085 = (unsigned int)(v1046);
            tESNPC2 = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC((__int64)(v1084), (__int64)(v1080), (int)((int)(v1085)), (void*)((__int64)(v1083)), (void*)((__int64)(v1082)), (void*)((__int64)(v1081)));
        } while (tESNPC2 == (unsigned char)0);
    }
    v1099 = (__int64)((__int64)UniqueActorLock);
    BSReadWriteLock_UnlockWrite((__int64)(v1099));
    return;
}
}   // namespace ns_TESNPC_StoreUniqueActor

// @f4 0x1405b40b0  shared/tesforms/character/TESNPC.cpp:703
namespace ns_TESNPC_GetShortName {
uint64_t BGSLocalizedString_QString(uint64_t);
class TESFullName {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t GetFullName() = 0;
};

uint64_t TESNPC_GetShortName(uint64_t self)
{
    const uint64_t callResult1 = BGSLocalizedString_QString((self + 0x298));
    if (callResult1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x120);
        return reinterpret_cast<TESFullName*>(self + 0x120)->GetFullName();
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1);
    if (value2 != 0) {
        return callResult1;
    }
    return reinterpret_cast<TESFullName*>(self + 0x120)->GetFullName();
}
}   // namespace ns_TESNPC_GetShortName

// @f4 0x1405b40f0  shared/tesforms/character/TESNPC.cpp:5907
namespace ns_TESNPC_AddMorphPreset {
extern unsigned char BSTScatterTableKernel_deadbeef_uint_float[];
__int64 operator_new(int);
void BSTScatterTableBase_ForEachImpl_lambda_515a81c7(__int64, __int64);
unsigned char BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_uint_float(__int64);
__int64 TESRace_GetOwnerMorphGroupForPreset(__int64, int);
__int64 TESRace_GetMorphPreset(__int64);
void BSCRC32_GenerateCRC_2(__int64, int, int);

unsigned char TESNPC_AddMorphPreset(__int64 self, unsigned int auiPresetID, float afValue)
{
    struct { __int64 q[5]; } lframe;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v_lh0;
    __int64 morphPreset;
    __int64 v1020;
    unsigned int v1021;
    __int64 ownerMorphGroupForPreset;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1053;
    unsigned int v1054;
    __int64 v1059;
    __int64 v1068;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    unsigned int v1072;
    unsigned int v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    __int64 v1094;
    unsigned char noOpPreviousValueFunctor;
    __int64 v1108;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    __int64 v1125;
    unsigned int v1126;
    __int64 v1127;
    unsigned char noOpPreviousValueFunctor2;
    unsigned int v1141;
    __int64 v_lh3;
    afValue = (float)((float)(afValue));
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 440));
    v1006 = (unsigned int)((unsigned int)(auiPresetID));
    v_lh0 = (unsigned char)((unsigned char)0);
    if (v1005 != (__int64)0) {
        morphPreset = (__int64)TESRace_GetMorphPreset((__int64)(v1005));
        if (morphPreset != (__int64)0) {
            v1020 = (__int64)(*(__int64*)((char*)(v1004) + 440));
            v1021 = (unsigned int)(v1006);
            ownerMorphGroupForPreset = (__int64)TESRace_GetOwnerMorphGroupForPreset((__int64)(v1020), (int)((int)(v1021)));
            v1035 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(ownerMorphGroupForPreset);
            if (v1035 != (__int64)0) {
                v1036 = (__int64)((__int64)&lframe + (__int64)8);
                v1037 = (__int64)((__int64)&lframe + (__int64)16);
                v1038 = (__int64)(v1035 + (__int64)8);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1036);
                v1039 = (__int64)((__int64)&v_lh0);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1004);
                *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1039);
                BSTScatterTableBase_ForEachImpl_lambda_515a81c7((__int64)(v1038), (__int64)(v1037));
            }
            v1053 = (unsigned int)(v_lh0);
            if ((unsigned char)(v1053) == (unsigned char)0) {
                return (unsigned char)(v1053 & 0xff);
            }
            if ((__int64)*(__int64*)((char*)(v1004) + 760) == (__int64)0) {
                v1054 = (unsigned int)((int)48);
                v1059 = (__int64)operator_new((int)((int)(v1054)));
                v1068 = (unsigned int)((unsigned int)0);
                if (v1059 != (__int64)0) {
                    v1069 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_uint_float);
                    *(__int64*)((char*)(v1059) + 12) = (__int64)(v1068);
                    *(int*)((char*)(v1059) + 20) = (int)((unsigned int)(v1068));
                    *(__int64*)((char*)(v1059) + 24) = (__int64)(v1069);
                    *(__int64*)((char*)(v1059) + 40) = (__int64)(v1068);
                } else {
                    v1059 = (__int64)(v1068);
                }
                *(__int64*)((char*)(v1004) + 760) = (__int64)(v1059);
            }
            v1070 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            v1071 = (__int64)((__int64)&lframe);
            v1072 = (unsigned int)((unsigned int)0);
            v1073 = (unsigned int)(v1006);
            v1074 = (__int64)(v1070 + (__int64)8);
            BSCRC32_GenerateCRC_2((__int64)(v1071), (int)((int)(v1073)), (int)((int)(v1072)));
            v1088 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1089 = (__int64)(*(__int64*)((char*)(v1074) + 32));
            v1090 = (__int64)((__int64)&v_lh3);
            v1091 = (__int64)((__int64)&auiPresetID);
            v1092 = (unsigned int)(v1088);
            v1093 = (__int64)((__int64)&afValue);
            v1094 = (__int64)(v1074);
            noOpPreviousValueFunctor = (unsigned char)BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor((__int64)(v1094), (__int64)(v1089), (int)((int)(v1092)), (__int64)(v1091), (__int64)(v1093), (__int64)(v1090));
            if (noOpPreviousValueFunctor == (unsigned char)0) {
                do {
                    v1108 = (__int64)(v1074);
                    BSTScatterTableBase_Rehash_uint_float((__int64)(v1108));
                    v1122 = (__int64)(*(__int64*)((char*)(v1074) + 32));
                    v1123 = (__int64)((__int64)&v_lh3);
                    v1124 = (__int64)((__int64)&afValue);
                    v1125 = (__int64)((__int64)&auiPresetID);
                    v1126 = (unsigned int)(v1088);
                    v1127 = (__int64)(v1074);
                    noOpPreviousValueFunctor2 = (unsigned char)BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor((__int64)(v1127), (__int64)(v1122), (int)((int)(v1126)), (__int64)(v1125), (__int64)(v1124), (__int64)(v1123));
                } while (noOpPreviousValueFunctor2 == (unsigned char)0);
            }
        }
        v1141 = (unsigned int)(v_lh0);
        return (unsigned char)(v1141);
    }
    v1053 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1053);
}
}   // namespace ns_TESNPC_AddMorphPreset

// @f4 0x1405b4270  shared/tesforms/character/TESNPC.cpp:5948
namespace ns_TESNPC_GetMorphPreset {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        iterator(const iterator& o) : item(o.item) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }
        T* operator->() const { return item; }
        operator T*() const { return item; }

        T* item;
    };

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
    bool IsEmpty() const { return size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class BGSCharacterMorph {
public:
    struct Preset {
        uint64_t Name;
        uint64_t cMorph;
        void* pTextureSet;
        uint8_t cFlags;
        unsigned int uiID;

        unsigned int GetID() const { return uiID; }
    };
    struct Group {
        uint64_t Name;
        BSTArray<Preset, BSTArrayHeapAllocator> Presets;
    };
};

class TESRace {
public:
    BGSCharacterMorph::Group* GetMorphGroup(SEX aeSex, const BSFixedString& arcGroupName, bool abCreate);
};

class TESActorBase {
public:
    SEX GetSex() const;
};

class TESNPC : public TESActorBase {
public:

    BGSCharacterMorph::Preset* GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const;

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t pContainerObjectsA;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t pSpellData;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName_StringData_pData;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t pProperties;
    uint64_t unk1B0;
    TESRace* pFormRace;
    uint64_t unk1C0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1F8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pCreatureSounds;
    uint64_t ShortName_StringData_pData;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint64_t pCrimeFaction;
    uint64_t pHeadPartsA;
    uint64_t pMorphRegionSliderValuesA;
    uint64_t pFacialBoneRegionSliderValues;
    uint64_t unk2E8;
    uint64_t pRelationshipA;
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pMorphMap;
};

// src: PC_PDB_2019 0x1405b4270
BGSCharacterMorph::Preset* TESNPC::GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const
{
    BGSCharacterMorph::Preset* ppreset = 0;
    TESRace* prace = pFormRace;
    if (prace) {
        BGSCharacterMorph::Group* pgroup = prace->GetMorphGroup(GetSex(), arcGroupName, false);
        if (pgroup) {
            if (pMorphMap) {
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iter = pgroup->Presets.begin();
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iterEnd = pgroup->Presets.end();
                for (; iter != iterEnd; ++iter) {
                    float fvalue;
                    if (pMorphMap->GetAt(iter->GetID(), fvalue) && fvalue > 0.0f) {
                        ppreset = &*iter;
                        break;
                    }
                }
            }
            if (abUseDefaultIfNone && !ppreset && !pgroup->Presets.IsEmpty())
                ppreset = &pgroup->Presets[0];
        }
    }
    return ppreset;
}
}   // namespace ns_TESNPC_GetMorphPreset

// @f4 0x1405b43e0  shared/tesforms/character/TESNPC.cpp:5892
namespace ns_TESNPC_ResetMorphSliderValues {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableBase_dtor_uint_float(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void TESNPC_ResetMorphSliderValues(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[95]);
    if (ptr != nullptr) {
        BSTScatterTableBase_dtor_uint_float(ptr + 8);
        HeapFree(ptr);
        self[95] = nullptr;
        return;
    }
    self[95] = nullptr;
}
}   // namespace ns_TESNPC_ResetMorphSliderValues

// @f4 0x1405b4470  shared/tesforms/character/TESNPC.cpp:5980
namespace ns_TESNPC_GetMorphSliderValue {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Bucket
{
    uint32_t key;
    float value;
    Bucket* next;
};

struct Table
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t mask;
    uint64_t unk10;
    Bucket* end;
    uint64_t unk20;
    Bucket* buckets;
};

struct TESNPC
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pContainerObjectsA;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t pSpellData;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pProperties;
    uint64_t unk1b0;
    uint64_t pFormRace;
    uint64_t unk1c0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1f8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t data;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pSoundCreature;
    uint64_t ShortName;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint64_t pCrimeFaction;
    uint64_t pHeadPartsA;
    uint64_t pMorphRegionSliderValuesA;
    uint64_t pFacialBoneRegionSliderValues;
    uint64_t unk2e8;
    uint64_t pRelationshipA;
    Table* pMorphSliderValues;
    float GetMorphSliderValue(uint32_t key);
};

float TESNPC::GetMorphSliderValue(uint32_t auiSliderID)
{
    Table* table = pMorphSliderValues;
    if (table == nullptr)
        return 0.0f;

    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, auiSliderID, 0);

    Bucket* buckets = table->buckets;
    if (buckets == nullptr)
        return 0.0f;

    Bucket* found = nullptr;
    Bucket* bucket = &buckets[hash & (table->mask - 1)];
    if (bucket != nullptr && bucket->next != nullptr)
    {
        do
        {
            if (bucket->key == auiSliderID)
            {
                found = bucket;
                break;
            }
            bucket = bucket->next;
        } while (bucket != nullptr && bucket != table->end);
    }

    uintptr_t foundBits = (uintptr_t)found;
    if (foundBits != 0)
        return reinterpret_cast<Bucket*>(foundBits)->value;
    return 0.0f;
}
}   // namespace ns_TESNPC_GetMorphSliderValue

// @f4 0x1405b4790  shared/tesforms/character/TESNPC.cpp:7326
namespace ns_TESNPC_GetFacialBoneRegionTransform {
extern unsigned char NiPoint3_ZERO[];
extern unsigned char NiPoint3_ZERO_y[];
extern unsigned char NiPoint3_ZERO_z[];
__declspec(noalias) void BGSCharacterMorph_Transform_operator_assign(__int64, __int64);
unsigned char BSTScatterTableBase_GetAtImpl_Transform(__int64, __int64);
__int64 TESRace_GetFacialBoneRegion_uint(__int64, int);

void TESNPC_GetFacialBoneRegionTransform(__int64 self, unsigned int auiRegionID, __int64 arTransform)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned char transform;
    __int64 v1023;
    unsigned int v1024;
    __int64 uint;
    __int64 v1038;
    __int64 v1039;
    float v1043;
    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    float v1051;
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 736));
    v1006 = (__int64)((__int64)(arTransform));
    v1007 = (unsigned int)((unsigned int)(auiRegionID));
    if (v1005 != (__int64)0) {
        v1008 = (__int64)((__int64)&auiRegionID);
        v1009 = (__int64)(v1005 + (__int64)8);
        transform = (unsigned char)BSTScatterTableBase_GetAtImpl_Transform((__int64)(v1009), (__int64)(v1008));
        if (transform != (unsigned char)0) goto LocalL;
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 440));
    if (v1023 != (__int64)0) {
        v1024 = (unsigned int)(v1007);
        uint = (__int64)TESRace_GetFacialBoneRegion_uint((__int64)(v1023), (int)((int)(v1024)));
        if (uint != (__int64)0) {
            v1038 = (__int64)(uint);
            v1039 = (__int64)(v1006);
            BGSCharacterMorph_Transform_operator_assign((__int64)(v1039), (__int64)(v1038));
            return;
        }
    }
    v1043 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006)) = (float)(v1043);
    v1044 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1006) + 4) = (float)(v1044);
    v1045 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1006) + 8) = (float)(v1045);
    v1046 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006) + 12) = (float)(v1046);
    v1047 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1006) + 16) = (float)(v1047);
    v1048 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1006) + 20) = (float)(v1048);
    v1049 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006) + 24) = (float)(v1049);
    v1050 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1006) + 28) = (float)(v1050);
    v1051 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1006) + 32) = (float)(v1051);
    LocalL:;
    return;
}
}   // namespace ns_TESNPC_GetFacialBoneRegionTransform

// @f4 0x1405b4890  shared/tesforms/character/TESNPC.cpp:7347
namespace ns_TESNPC_SetFacialBoneRegionTransform {
class TESNPC;
namespace BGSCharacterMorph {
    // src: PC_PDB_2019 0x1405b4890
    struct Transform {
        NiPoint3 kPosition;
        NiPoint3 kRotation;
        NiPoint3 kScale;

        bool operator==(const Transform& other) const;
    };

    // src: PC_PDB_2019 0x140604930
    class FacialBoneRegion {
    public:
        Transform defaultTransform; // src: reasoned from the comparison with the race default
    };
}

// src: PC_PDB_2019 0x140604930
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int regionID) const;
};

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    friend class TESNPC;
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x1405c9bc0
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};


template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

typedef BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>
    FacialBoneRegionEntry;
extern FacialBoneRegionEntry BSTScatterTableKernel_deadbeef_Transform;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Entry Entry;

    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_Transform), entries(0)
    {
    }

    unsigned int Size() const { return capacity - freeCount; }

    __forceinline void SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value, typename Traits::KeyType hashKey)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = Traits::Hash::Hash(hashKey);
        while (!this->SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    std::aligned_storage<8, 8>::type allocatorStorage;
    Entry* entries;

protected:
    ~BSTScatterTableBase();

private:
    friend class TESNPC;
    void Rehash();
};

// src: PC_PDB_2019 0x1405b4890
template <class Key, class Value>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>>, 8>> {
};

template <class Key, class Value, class ScatterTable = BSTDefaultScatterTable<Key, Value>>
class BSTHashMap {
public:
    bool Empty() const { return table.Size() == 0; }

    std::aligned_storage<8, 8>::type mapStorage;
    ScatterTable table;
};

// src: PC_PDB_2019 0x1405b4890
class TESNPC {
public:
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform);

private:
    std::aligned_storage<432, 8>::type actorBaseStorage;
    const void* raceFormVtable;
    TESRace* pRace; // src: PC_PDB_2019 0x140164ce0
    std::aligned_storage<56, 8>::type overridePackCollectionStorage;
    std::aligned_storage<16, 8>::type forcedLocRefTypeStorage;
    std::aligned_storage<16, 8>::type nativeTerminalFormStorage;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSinkStorage;
    std::aligned_storage<24, 8>::type attachParentsStorage;
    std::aligned_storage<8, 8>::type npcDataStorage;
    class TESClass* pCl;
    struct HeadRelatedData* pHeadRelatedData;
    class BGSListForm* pGiftFilter;
    class TESCombatStyle* pCombatStyle;
    unsigned int iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    union {
        TESNPC* pSoundCreature;
        struct CreatureSounds* pCreatureSounds;
    };
    const char* ShortName;
    class TESObjectARMO* pFarSkin;
    class TESFurniture* pPowerArmorFurn;
    class BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    class BGSListForm* pDefaultPackList;
    class TESFaction* pCrimeFaction;
    class BGSHeadPart** pHeadPartsA;
    class MorphRegionSliderArray* pMorphRegionSliderValuesA;
    typedef BSTHashMap<unsigned int, BGSCharacterMorph::Transform> FacialBoneRegionMap;
    FacialBoneRegionMap* pFacialBoneRegionSliderValues;
};

// src: PC_PDB_2019 0x1405b4890
void TESNPC::SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform)
{
    const unsigned int regionID = auiRegionID;
    if (!pRace)
        return;
    BGSCharacterMorph::FacialBoneRegion* region = pRace->GetFacialBoneRegion(regionID);
    if (!region)
        return;

    typedef BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Transform> Table;
    typedef BSTScatterTableDefaultHashPolicy<unsigned int> HashPolicy;
    typedef Table::Entry Entry;
    if (arTransform == region->defaultTransform) {
        FacialBoneRegionMap* overrides = pFacialBoneRegionSliderValues;
        if (!overrides)
            return;

        Table& table = overrides->table;
        const unsigned int hash = HashPolicy::Hash(regionID);
        Entry* entries = table.entries;
        if (entries) {
            Entry* entry = &entries[(table.capacity - 1) & hash];
            if (entry->next) {
                Entry* previous = 0;
                do {
                    if (entry->key == regionID) {
                        Entry* next = entry->next;
                        Entry* sentinel = table.sentinel;
                        if (next == sentinel) {
                            if (previous)
                                previous->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++table.freeCount;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
            }
        }

        if (pFacialBoneRegionSliderValues->Empty()) {
            overrides = pFacialBoneRegionSliderValues;
            if (overrides) {
                overrides->~FacialBoneRegionMap();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(overrides, false);
            }
            pFacialBoneRegionSliderValues = 0;
        }
        return;
    }

    if (!pFacialBoneRegionSliderValues) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(sizeof(FacialBoneRegionMap), 0, false);
        pFacialBoneRegionSliderValues = memory ? new (memory) FacialBoneRegionMap : 0;
    }

    Table& table = pFacialBoneRegionSliderValues->table;
    table.SetAtImpl(auiRegionID, arTransform, regionID);
}
}   // namespace ns_TESNPC_SetFacialBoneRegionTransform

// @f4 0x1405b4ad0  shared/tesforms/character/TESNPC.cpp:6770
namespace ns_TESNPC_CalcFacialBoneTransform {

extern NiPoint3 NiPoint3_ZERO;

struct Transform {
    NiPoint3 pos;
    NiPoint3 rot;
    NiPoint3 scale;

    Transform() : pos(NiPoint3_ZERO), rot(NiPoint3_ZERO), scale(NiPoint3_ZERO) {}
};

struct MorphMap {
    uint64_t unk00;
    uint8_t mapData[8]; // +0x08
};

struct TESNPC {
    uint8_t pad000[0x1B8];
    TESRace* pFormRace;                  // +0x1B8
    uint8_t pad1C0[0x120];
    MorphMap* morphs;  // +0x2E0

    void CalcFacialBoneTransform(Transform& outXform, const void* boneName) const;
};

struct Capture {
    void** race;
    Transform* localXform;
    const void* boneName;
    float* weight;
    int32_t* count;
    Transform* outXform;
};

float TESNPC_GetFacialBoneMorphIntensity(const TESNPC* npc);
void BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf(void* map, Capture* cap);

void TESNPC::CalcFacialBoneTransform(Transform& outXform, const void* arcBone) const
{
    int32_t count = 0;
    Transform kregionTransform;
    outXform.pos = NiPoint3_ZERO;
    outXform.rot = NiPoint3_ZERO;
    outXform.scale = NiPoint3_ZERO;

    void* prace = pFormRace;
    if (prace && morphs) {
        float intensity = TESNPC_GetFacialBoneMorphIntensity(this);
        Capture cap;
        cap.race = &prace;
        cap.localXform = &kregionTransform;
        cap.boneName = arcBone;
        cap.weight = &intensity;
        cap.count = &count;
        cap.outXform = &outXform;
        BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf(&morphs->mapData, &cap);
    }
}
}   // namespace ns_TESNPC_CalcFacialBoneTransform

// @f4 0x1405b4da0  shared/tesforms/character/TESNPC.cpp:6807
namespace ns_TESNPC_GetFacialBoneMorphIntensity {
// src: RTTI (class key)
class TESNPC;


// The value returned when the table has no entry.  src: reasoned (a constant the game keeps in its data)
extern const float real_3f800000;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the facial-bone-morph-intensity hash table.  src: reasoned (key, value, next: 24 bytes)
struct FacialBoneMorphIntensityEntry {
    const TESNPC* key;
    float value;
    FacialBoneMorphIntensityEntry* next;
};

// A hash table from n p c to facial bone morph intensity.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct FacialBoneMorphIntensityMap {
    FacialBoneMorphIntensityEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        FacialBoneMorphIntensityEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FacialBoneMorphIntensityEntry* sentinel;
    uint64_t pad20;
    FacialBoneMorphIntensityEntry* entries;
};

// The facial bone morph intensity of each n p c.  src: reasoned (read by GetFacialBoneMorphIntensity)
extern FacialBoneMorphIntensityMap FacialBoneMorphIntensityMap_2;

// src: RTTI
class TESNPC {
public:
    float GetFacialBoneMorphIntensity() const;
};

// How strongly the facial bone morphs of this actor base apply, or the default.  src: modding community (Buffout 4 PDB)
float TESNPC::GetFacialBoneMorphIntensity() const
{
    float result = real_3f800000;
    FacialBoneMorphIntensityEntry* entry = FacialBoneMorphIntensityMap_2.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESNPC_GetFacialBoneMorphIntensity

// @f4 0x1405b4e40  shared/tesforms/character/TESNPC.cpp:5899
namespace ns_TESNPC_ResetFacialBoneValues {
struct Entry { uint32_t field00; uint32_t key; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; void* object; };
struct Table { void* field00; uint32_t field08; uint32_t count; uint32_t size; uint32_t occupied; void* field18; void* field20; Entry* entries; };
class TESFileArray;
class BGSTransform;
class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;
class TESPackage;
class DestructibleObjectData;
class TESObjectARMO;
class BGSAttackDataMap;
class PerkRankData;
class TESRace;
class BGSListForm;
class BGSLocationRefType;
class BGSTerminal;
class TESClass;
class TESCombatStyle;
class CreatureSounds;
class TESFurniture;
class BGSOutfit;
class TESFaction;
struct TESNPC {
    void* field000;
    TESFileArray* SourceFiles;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* ObjectTemplate_ItemA_pBuffer;
    void* field040;
    void* field048;
    void* field050;
    BGSTransform* PreviewTransform_pTransform;
    void* SoundTagComponent;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    void* ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    void* FactionsA_pBuffer;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* pContainerObjectsA;
    void* field0E0;
    void* field0E8;
    void* pSpellData;
    void* field0F8;
    void* field100;
    void* field108;
    TESPackage* AIPackList_listPackages_m_item;
    void* AIPackList_listPackages_m_pkNext;
    void* field120;
    void* strFullName;
    void* field130;
    void* field138;
    DestructibleObjectData* pData;
    void* field148;
    TESObjectARMO* pFormSkin;
    void* field158;
    void* field160;
    void* pKeywordsA;
    void* field170;
    void* field178;
    BGSAttackDataMap* spAttackDataMap;
    void* field188;
    PerkRankData* pPerksA;
    void* field198;
    void* field1A0;
    void* pProperties;
    void* field1B0;
    TESRace* pFormRace;
    void* field1C0;
    BGSListForm* pSpectatorOverRidePackList;
    BGSListForm* pObserveCorpseOverRidePackList;
    BGSListForm* pGuardWarnOverRidePackList;
    BGSListForm* pEnterCombatOverRidePackList;
    BGSListForm* pFollowerCommandPackList;
    BGSListForm* pElevatorOverRidePackList;
    void* field1F8;
    BGSLocationRefType* pForcedType;
    void* field208;
    BGSTerminal* pTerminal;
    void* field218;
    void* field220;
    void* AttachParents_pArray;
    void* field230;
    void* data;
    TESClass* pCl;
    void* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    void* field260;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    void* field278;
    void* field280;
    void* field288;
    CreatureSounds* pSoundCreature;
    void* ShortName;
    TESObjectARMO* pFarSkin;
    TESFurniture* pPowerArmorFurn;
    BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    BGSListForm* pDefaultPackList;
    TESFaction* pCrimeFaction;
    void* pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    Table* pFacialBoneRegionSliderValues;
    void ResetFacialBoneValues();
};
void BSTScatterTableKernel_NoOpFunctor_Transform(Entry*, uint32_t*);
void TESNPC::ResetFacialBoneValues()
{
    Table* table = pFacialBoneRegionSliderValues;
    if (table) {
        Entry* entry = table->entries;
        if (entry) {
            uint32_t count = table->count;
            while (count) {
                --count;
                if (entry->object) {
                    BSTScatterTableKernel_NoOpFunctor_Transform(entry, &entry->key);
                    entry->object = 0;
                }
                ++entry;
            }
        } else {
            table->count = 0;
        }
        table->size = table->count;
        table->occupied = table->count;
    }
}
}   // namespace ns_TESNPC_ResetFacialBoneValues

// @f4 0x1405b4ec0  shared/tesforms/character/TESNPC.cpp:5836
namespace ns_TESNPC_SetDefaultOutfit {
class TESNPC;

class TESNPC
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0x2a8];
	unsigned __int64 pDefOutfit;
public:
    void SetDefaultOutfit(unsigned __int64 auiArg1);
};

void TESNPC::SetDefaultOutfit(unsigned __int64 apOutfit)
{
	pDefOutfit = apOutfit;
	AddChange(0x1000);
}
}   // namespace ns_TESNPC_SetDefaultOutfit

// @f4 0x1405b4ee0  shared/tesforms/character/TESNPC.cpp:5846
namespace ns_TESNPC_SetSleepOutfit {
class TESNPC;

class TESNPC
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0x2b0];
	unsigned __int64 pSleepOutfit;
public:
    void SetSleepOutfit(unsigned __int64 auiArg1);
};

void TESNPC::SetSleepOutfit(unsigned __int64 apOutfit)
{
	pSleepOutfit = apOutfit;
	AddChange(0x2000);
}
}   // namespace ns_TESNPC_SetSleepOutfit

// @f4 0x1405b4f00  shared/tesforms/character/TESNPC.cpp:827
namespace ns_TESNPC_GetDefaultPackList {
// src: reasoned name
struct Defaults {
    char unknown000[0xf0];
    void* value;
};

Defaults* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// src: reasoned name
class BGSListForm;
struct TESNPC {
    char unknown000[0x2c0];
    BGSListForm* pDefaultPackList;

    void* TESNPC_GetDefaultPackList() const;
};

// The object's own value, or the default one.
void* TESNPC::TESNPC_GetDefaultPackList() const
{
    void* result = pDefaultPackList;
    if (!result)
        result = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    return result;
}
}   // namespace ns_TESNPC_GetDefaultPackList

// @f4 0x1405b4f30  shared/tesforms/character/TESNPC.cpp:884
namespace ns_TESNPC_SetClass {
class TESNPC;

class TESNPC
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0x238];
	unsigned __int64 pCl;
public:
    void SetClass(unsigned __int64 auiArg1);
};

void TESNPC::SetClass(unsigned __int64 apClass)
{
	pCl = apClass;
	AddChange(0x400);
}
}   // namespace ns_TESNPC_SetClass

// @f4 0x1405b4f50  shared/tesforms/character/TESNPC.cpp:5216
struct TESNPC_GetSkin_Target
{
    uint8_t unk00[0x150];
    void* ptr_150;
    uint8_t unk158[0x60];
    void* ptr_1b8;
};

extern "C" void* TESNPC_GetSkin(TESNPC_GetSkin_Target* self)
{
    void* rax_val = self->ptr_150;
    if (rax_val == nullptr)
    {
        void* rcx_val = self->ptr_1b8;
        if (rcx_val != nullptr)
        {
            struct TESNPC_GetSkin_SubTarget
            {
                uint8_t unk00[0x60];
                void* ptr_60;
            };
            TESNPC_GetSkin_SubTarget* sub_target = (TESNPC_GetSkin_SubTarget*)rcx_val;
            rax_val = sub_target->ptr_60;
        }
    }
    return rax_val;
}

// @f4 0x1405b4f80  shared/tesforms/character/TESNPC.cpp:2205
namespace ns_TESNPC_GetSexFaceOffset {
// -2.0 for an NPC whose sex is 0, 2.0 otherwise.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (TESNPC)
class TESNPC
{
public:
    virtual ~TESNPC();

    SEX GetSex();   // src: the f4decomp symbol map
    float GetSexFaceOffset();
};

float TESNPC::GetSexFaceOffset()
{
    if (GetSex() == 0)
        return -2.0f;
    return 2.0f;
}
}   // namespace ns_TESNPC_GetSexFaceOffset

// @f4 0x1405b4fb0  shared/tesforms/character/TESNPC.cpp:2211
namespace ns_TESNPC_GetHeadPart {
extern uint64_t pPlayer_2;
uint32_t TESActorBase_GetSex(void);
uint64_t TESRace_GetDefaultHeadPart(int64_t a1, int a2, int a3);

uint64_t TESNPC_GetHeadPart(int64_t self, int aeType)
{
    uint64_t u1;
    uint64_t u2;
    uint32_t u3;
    uint64_t u4;
    uint32_t u5;

    u4 = 0;
    u5 = 0;
    do {
        if (u5 >= (uint32_t)((fields::TESNPC *)self)->uiNumHeadParts) break;
        u1 = *(uint64_t*)(*(int64_t *)&((fields::TESNPC *)self)->pHeadPartsA + (uint64_t)u5 * 8);
        if (*(int*)(u1 + 0x74) == aeType) {
            u4 = u1;
        }
        u5 = u5 + 1;
    } while (u4 == 0);
    if ((*(int64_t *)&((fields::TESNPC *)self)->pOriginalRace != 0) && (self != *(int64_t*)(pPlayer_2 + 0xe0))) {
        u2 = *(uint64_t *)&((fields::TESNPC *)self)->pFormRace;
        u3 = TESActorBase_GetSex();
        return TESRace_GetDefaultHeadPart(u2, u3, aeType);
    }
    return u4;
}
}   // namespace ns_TESNPC_GetHeadPart

// @f4 0x1405b5040  shared/tesforms/character/TESNPC.cpp:5855
namespace ns_TESNPC_GetHairColor {
// src: PC_PDB_2019 0x1405b5040 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, bases, layouts)

class TESRace;


// src: PDB 1.10.155 (GetSex); a private stand-in until include/ has it
class TESActorBase
{
public:
    virtual ~TESActorBase();

    SEX GetSex() const;

private:
    uint8_t unknown008[0x1A8];
};

// src: PDB 1.10.155 (member, GetRace)
class TESRaceForm
{
public:
    virtual ~TESRaceForm();

    TESRace* GetRace() const { return pFormRace; }

private:
    TESRace* pFormRace;
};

// src: PDB 1.10.155 (members)
class TESRace
{
public:
    struct FaceRelatedData
    {
        uint8_t unknown000[0x28];
        BGSColorForm* pDefaultHairColor;
    };

    uint8_t unknown000[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

// src: PDB 1.10.155 (bases, members, GetHairColor)
class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    struct HeadRelatedData
    {
        BGSColorForm* pHairColor;
    };

    const BGSColorForm* GetHairColor() const;

private:
    uint8_t unknown1c0[0x88];
    HeadRelatedData* pHeadRelatedData;
};

// The NPC's own hair colour when its head data has one, else the default hair colour of its race for its sex.
const BGSColorForm* TESNPC::GetHairColor() const
{
    const BGSColorForm* hairColor = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
    if (!hairColor)
    {
        TESRace* race = GetRace();
        if (race)
        {
            TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[GetSex()];
            hairColor = faceData ? faceData->pDefaultHairColor : 0;
        }
    }
    return hairColor;
}
}   // namespace ns_TESNPC_GetHairColor

// @f4 0x1405b50b0  shared/tesforms/character/TESNPC.cpp:445
namespace ns_TESNPC_SetHairColor {
struct TESNPC;
struct HeadRelatedData;
struct Result1;

struct TESNPC
{
	char pad00[0x248];
	HeadRelatedData* pHeadRelatedData;
    HeadRelatedData* SetHairColor(unsigned __int64 auiArg1);
};

struct HeadRelatedData
{
	unsigned __int64 u0;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

HeadRelatedData* TESNPC::SetHairColor(unsigned __int64 apCol)
{
	if (!pHeadRelatedData)
	{
	if (apCol)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false));
	Result1* v0;
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	r1->u10 = 0;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	pHeadRelatedData = (HeadRelatedData*)v0;
	}
	}
	HeadRelatedData* p2482 = pHeadRelatedData;
	if (p2482)
	{
	p2482->u0 = apCol;
	}
	return p2482;
}
}   // namespace ns_TESNPC_SetHairColor

// @f4 0x1405b5140  shared/tesforms/character/TESNPC.cpp:5866
namespace ns_TESNPC_GetFacialHairColor {
// src: PC_PDB_2019 0x1405b5140


struct BGSColorForm;

struct HeadRelatedData
{
    BGSColorForm* pHairColor;
    BGSColorForm* pFacialHairColor;
};

struct FaceRelatedData
{
    char unknown00[0x28];
    BGSColorForm* pHairColor;
};

struct TESRace
{
    char unknown000[0x698];
    FaceRelatedData* pHairDefaults[2];
};

struct TESNPC
{
    char unknown000[0x1b8];
    TESRace* pRace;
    char unknown1c0[0x248 - 0x1c0];
    HeadRelatedData* pHeadRelatedData;

    SEX GetSex();

    const BGSColorForm* GetFacialHairColorOnly() const
    {
        return pHeadRelatedData ? pHeadRelatedData->pFacialHairColor : 0;
    }

    const BGSColorForm* GetHairColor() const
    {
        const BGSColorForm* color = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
        if (!color)
        {
            TESRace* race = pRace;
            if (race)
            {
                FaceRelatedData* defaults = race->pHairDefaults[const_cast<TESNPC*>(this)->GetSex()];
                color = defaults ? defaults->pHairColor : 0;
            }
        }
        return color;
    }

    const BGSColorForm* GetFacialHairColor() const;
};

const BGSColorForm* TESNPC::GetFacialHairColor() const
{
    const BGSColorForm* facialColor = GetFacialHairColorOnly();
    if (facialColor)
        return facialColor;
    return GetHairColor();
}
}   // namespace ns_TESNPC_GetFacialHairColor

// @f4 0x1405b51c0  shared/tesforms/character/TESNPC.cpp:457
namespace ns_TESNPC_SetFacialHairColor {
class BGSColorForm;
// The object owning the lazily allocated record.  src: reasoned name
struct TESNPC
{
    uint8_t pad000[0x248];
    void*   pHeadRelatedData;   // +0x248
    void SetFacialHairColor(BGSColorForm* argument);
};

// The lazily allocated record.  src: reasoned name
struct Entry
{
    void* field0;    // +0x00
    void* field8;    // +0x08
    void* field10;   // +0x10
};

// The heap and its file/line info.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint8_t MemoryManager_Instance_uiinitFence[];

extern "C" void MemoryManager_UpdateInitState(void* heap, void* info);
extern "C" void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t flags, uint32_t align);

// Allocates the record on first use and stores the argument.  src: reasoned name
void TESNPC::SetFacialHairColor(BGSColorForm* apCol)
{
    if (pHeadRelatedData == NULL && apCol != NULL)
    {
        if (*(int32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);

        Entry* entry = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, 0);
        if (entry != NULL)
        {
            entry->field0 = 0;
            entry->field8 = 0;
            entry->field10 = 0;
        }
        else
        {
            entry = NULL;
        }
        pHeadRelatedData = entry;
    }

    Entry* entry = (Entry*)pHeadRelatedData;
    if (entry != NULL)
        entry->field8 = apCol;
}
}   // namespace ns_TESNPC_SetFacialHairColor

// @f4 0x1405b5250  shared/tesforms/character/TESNPC.cpp:469
namespace ns_TESNPC_SetFaceDetails {
class BGSTextureSet;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned *initState);
extern void *MemoryManager_Allocate(void *cbuffer, unsigned size, unsigned alignment, bool clear);

struct HeadRelatedData
{
    void *pHairColor;
    void *pFacialHairColor;
    void *pFaceDetails;
};

struct TESNPC
{
    char pad0[0x248];
    HeadRelatedData *pHeadRelatedData;

    // src: PDB 1.10.155
    void SetFaceDetails(BGSTextureSet* apFaceDetails);
};

void TESNPC::SetFaceDetails(BGSTextureSet* apFaceDetails)
{
    if (pHeadRelatedData == nullptr && apFaceDetails != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        HeadRelatedData *data = (HeadRelatedData *)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        if (data != nullptr)
        {
            data->pHairColor = nullptr;
            data->pFacialHairColor = nullptr;
            data->pFaceDetails = nullptr;
        }
        else
        {
            data = nullptr;
        }
        pHeadRelatedData = data;
    }

    HeadRelatedData *headData = pHeadRelatedData;
    if (headData != nullptr)
        headData->pFaceDetails = apFaceDetails;
}
}   // namespace ns_TESNPC_SetFaceDetails

// @f4 0x1405b5730  shared/tesforms/character/TESNPC.cpp:6195
namespace ns_TESNPC_GetHeadPart_2 {
// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    // The kind of a head part.  src: PC_PDB_2019 BGSHeadPart::HeadPartType
    enum HeadPartType {
        HPT_MISC = 0
    };

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk058;
    uint64_t pSwapForm;
    uint64_t unk068;
    char cFlags;
    HeadPartType eType;
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType);

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pContainerObjectsA;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t pSpellData;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName_StringData_pData;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pProperties;
    uint64_t unk1b0;
    uint64_t pFormRace;
    uint64_t unk1c0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1f8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pCreatureSounds;
    uint64_t ShortName_StringData_pData;
    uint64_t pFarSkin;
    uint64_t pPowerArmorFurn;
    uint64_t pDefOutfit;
    uint64_t pSleepOutfit;
    uint64_t pDefaultPackList;
    uint64_t pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Returns the character's head part of a type, or null.  src: PC_PDB_2019 0x1405b5730
BGSHeadPart* TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pPart = nullptr;
    for (uint32_t i = 0; !pPart && i < uiNumHeadParts; ++i) {
        BGSHeadPart* pHeadPart = pHeadPartsA[i];
        if (pHeadPart && pHeadPart->eType == aeType) {
            pPart = pHeadPart;
        }
    }
    return pPart;
}
}   // namespace ns_TESNPC_GetHeadPart_2

// @f4 0x1405b5780  shared/tesforms/character/TESNPC.cpp:5231
namespace ns_TESNPC_CanUseHeadPart {


class TESNPC
{
public:
    SEX GetSex();

    bool CanUseHeadPart(BGSHeadPart* other);

    char pad00[0x1b8];
    TESRace* pFormRace;       // 0x1b8
};

bool BGSHeadPart_GetIsValidForRace(BGSHeadPart* other, void* arg);

bool TESNPC::CanUseHeadPart(BGSHeadPart* apPart)
{
    if (apPart && BGSHeadPart_GetIsValidForRace(apPart, pFormRace))
    {
        bool result;
        if (GetSex() == SEX_MALE)
            result = ((~((uint32_t)apPart->cFlags >> 2)) & 1) != 0;
        else
            result = ((~((uint32_t)apPart->cFlags >> 1)) & 1) != 0;
        if (result)
            return true;
    }
    return false;
}
}   // namespace ns_TESNPC_CanUseHeadPart

// @f4 0x1405b57f0  shared/tesforms/character/TESNPC.cpp:2630
namespace ns_TESNPC_GetFaceCustomizationTextureFileName {
struct SourceFile
{
    const char* Filename() const
    {
        const size_t filenameOffset = 0x70;
        return reinterpret_cast<const char*>(this) + filenameOffset;
    }
};

class TESFileArray;
struct TESNPC
{
    void* dispatch;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;

    TESNPC* Parent() const
    {
        const size_t parentOffset = 0x270;
        return *reinterpret_cast<TESNPC* const*>(reinterpret_cast<const char*>(this) + parentOffset);
    }

    TESNPC* Root()
    {
        TESNPC* root = this;
        while (TESNPC* parent = root->Parent())
            root = parent;
        return root;
    }
};

SourceFile* TESForm_GetFile(TESNPC* form, uint32_t fileIndex);
bool TESFile_GetSmallFile(SourceFile* file);
int BSsprintf_char_uint64(char* output, size_t capacity, const char* format, ...);

bool TESNPC_GetFaceCustomizationTextureFileName(TESNPC* face, char* apFileName, uint32_t aiSize, uint32_t auiTexType)
{
    while (face->Parent())
        face = face->Root();

    SourceFile* file = TESForm_GetFile(face, 0);
    if (file)
    {
        const char* filename = file->Filename();
        const uint32_t formMask = TESFile_GetSmallFile(file) ? 0xfff : 0xffffff;
        switch (auiTexType)
        {
        case 0:
            BSsprintf_char_uint64(apFileName, aiSize, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_d.dds", filename, face->iFormID & formMask);
            break;
        case 1:
            BSsprintf_char_uint64(apFileName, aiSize, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_msn.dds", filename, face->iFormID & formMask);
            break;
        case 7:
            BSsprintf_char_uint64(apFileName, aiSize, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_s.dds", filename, face->iFormID & formMask);
            break;
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESNPC_GetFaceCustomizationTextureFileName

// @f4 0x1405b5bb0  shared/tesforms/character/TESNPC.cpp:5353
namespace ns_TESNPC_GetBodyTextureSet {
class BGSTextureSet;
enum BIPED_OBJECT : int;


class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool ContainsBipedObject(BIPED_OBJECT) const;

    unsigned int bipedModelData;
};

class TESObjectARMA {
    unsigned char formAndRace[48];
public:
    BGSBipedObjectForm bipedObjectForm;
    unsigned char modelState[400];
    BGSTextureSet* pSkinTexturesA[2];
};


template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data) + size;
    }
};

class TESObjectARMO {
    unsigned char armorState[680];
public:
    struct ArmorAddon {
        unsigned short usIndex;
        TESObjectARMA* pArmorAddon;
    };

    BSTArray<ArmorAddon> ModelArray;
};

class TESRace {
    unsigned char formState[96];
public:
    TESObjectARMO* pFormSkin;
    unsigned char raceState[348];
    BIPED_OBJECT eBodyObject;
};

class TESNPC {
    unsigned char actorState[336];
public:
    TESObjectARMO* pFormSkin;
    unsigned char actorStateAfterSkin[96];
    TESRace* pRace;

    // src: PC_PDB_2019 0x1405b4f50
    TESObjectARMO* GetSkin() const {
        TESObjectARMO* skin = pFormSkin;
        if (!skin && pRace)
            skin = pRace->pFormSkin;
        return skin;
    }

    SEX GetSex();
    BGSTextureSet* GetBodyTextureSet() const;
};

// src: PC_PDB_2019 0x1405b5bb0
BGSTextureSet* TESNPC::GetBodyTextureSet() const
{
    BGSTextureSet* result = nullptr;
    if (const TESObjectARMO* skin = GetSkin()) {
        for (const auto addon : skin->ModelArray) {
            TESObjectARMA* armorAddon = addon.pArmorAddon;
            if (armorAddon && armorAddon->bipedObjectForm.ContainsBipedObject(pRace->eBodyObject)) {
                BGSTextureSet* texture = armorAddon->pSkinTexturesA[const_cast<TESNPC*>(this)->GetSex()];
                // Q14: A direct return here uses a different epilogue.
                result = texture ? texture : armorAddon->pSkinTexturesA[0];
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetBodyTextureSet

// @f4 0x1405b5cb0  shared/tesforms/character/TESNPC.cpp:5009
namespace ns_TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode {
// Does nothing (an empty override or callback).
void TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode()
{
}
}   // namespace ns_TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode

// @f4 0x1405b5cc0  shared/tesforms/character/TESNPC.cpp:5019
// Does nothing (an empty override or callback).
void TESNPC_ApplyWeightFaceMorph_BSTriShape()
{
}

// @f4 0x1405b5cd0  shared/tesforms/character/TESNPC.cpp:5024
namespace ns_TESNPC_ApplyAllCustomizationMorphs_BSScrapArray {
class BGSHeadPart;
class BSFaceGenNiNode;
class TESRace;
class TESNPC;
template <class T> class BSScrapArray;

struct MorphEntry {
    unsigned morphID;
    float weight;
    MorphEntry* next;
};

static inline bool IsOccupiedOrEnd(MorphEntry* entry, MorphEntry* end)
{
    return entry >= end || entry->next != 0;
}

struct MorphSliderMap {
    char pad00[0xC];
    unsigned capacity;
    char pad10[0x18];
    MorphEntry* entries;
};

struct ApplyMorph {
    TESRace** race;
    const TESNPC* npc;
    const BSScrapArray<BGSHeadPart*>* headParts;
    BSFaceGenNiNode** node;
};

extern "C" int TESNPC_lambda_7372973e_operator_call(ApplyMorph*, unsigned, float);

class TESNPC {
public:
    char pad00[0x1B8];
    TESRace* race;
    char pad1C0[0x138];
    MorphSliderMap* pMorphSliderValues;

    void ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const;
};

// src: PC_PDB_2019 0x1405b5cd0
void TESNPC::ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const
{
    TESRace* prace = race;
    if (!prace || !pMorphSliderValues)
        return;

    ApplyMorph apply;
    MorphSliderMap* map = pMorphSliderValues;
    // Q14: Preserve the order of the visitor captures and the first entry lookup.
    apply.npc = this;
    apply.node = &apHeadNode;
    MorphEntry* first = map->entries;
    apply.race = &prace;
    apply.headParts = &arHeadPartA;

    MorphEntry* current = 0;
    MorphEntry* limit = 0;
    if (first) {
        current = first;
        limit = current + map->capacity;
        while (!IsOccupiedOrEnd(current, limit))
            ++current;
    }
    MorphEntry* end = 0;
    if (first)
        end = first + map->capacity;

    int result = 1;
    while (current != end && result == 1) {
        result = TESNPC_lambda_7372973e_operator_call(&apply, current->morphID, current->weight);
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace ns_TESNPC_ApplyAllCustomizationMorphs_BSScrapArray

// @f4 0x1405b6f40  shared/tesforms/character/TESNPC.cpp:7414
namespace ns_TESNPC_GetActivateOverrideText {
struct HashEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    HashEntry* next;
};

extern HashEntry* AltActivateTextMap_pTable_TESNPC;
extern uint32_t AltActivateTextMap_uiSize_TESNPC;
extern HashEntry* AltActivateTextMap_pTerminator_TESNPC;

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, int seed);
void BSFixedStringCS_operator_assign(void* dst, void* src);

struct TESNPC {
    uint8_t pad0[0x14];
    uint32_t iFormID;
    bool GetActivateOverrideText(void* dst);
};

bool TESNPC::GetActivateOverrideText(void* arOutString)
{
    uint32_t key = iFormID;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    HashEntry* found = 0;
    HashEntry* table = AltActivateTextMap_pTable_TESNPC;
    if (table) {
        HashEntry* e = (HashEntry*)((uint8_t*)table + (uint64_t)((AltActivateTextMap_uiSize_TESNPC - 1) & hash) * 24);
        if (e && e->next) {
            HashEntry* end = AltActivateTextMap_pTerminator_TESNPC;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringCS_operator_assign(arOutString, (uint8_t*)found + 8);
    }
    return ok;
}
}   // namespace ns_TESNPC_GetActivateOverrideText

// @f4 0x1405b74a0  shared/tesforms/character/TESNPC.cpp:3709
namespace ns_TESNPC_CalculateDoFavor {
class Actor;
class BGSDialogueBranch;
class TESFaction;
class TESObjectREFR;

enum COMMAND_REFUSAL_TYPE { kAllowCommand = 0, kRefuseActorTarget = 1, kRefuseCrime = 3 };
enum FIGHT_REACTION { kAlly = 2, kFriend = 3 };
enum DIALOGUE_TYPE { kFavor = 4 };
enum DIALOGUE_SUBTYPE { kFavorRefusal = 0x14, kFavorMoralRefusal = 0x16 };

class AIProcess {
public:
    bool ProcessGreet(Actor* actor, DIALOGUE_TYPE type, DIALOGUE_SUBTYPE subtype, TESObjectREFR* target,
                      BGSDialogueBranch* branch, bool force, bool allowCombat, bool command, bool forceSubtitle);
    void SetPCapLineFired(bool fired);
};

class TESObjectREFR {
public:
    bool IsDead(bool includeDying) const { return vtable->isDead(this, includeDying); }

private:
    struct VTable {
        const void* precedingEntries[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
    unsigned char referenceData[0x110 - sizeof(void*)];
};

class Actor : public TESObjectREFR {
public:
    FIGHT_REACTION GetFactionFightReaction(Actor* target);
    TESFaction* GetCrimeTrackingFaction() const;
    bool IsMount() const { return (uiFlags >> 1 & 1) != 0; }

private:
    unsigned char beforeCurrentProcess[0x300 - 0x110];

public:
    AIProcess* pCurrentProcess;

private:
    unsigned char beforeFlags[0x43c - 0x308];
    uint32_t uiFlags;
};

class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer_2;

class TESNPC {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* commandedActor, bool crime, TESObjectREFR* target,
                                                 float crimeAmount) const;
};

// src: PC_PDB_2019 0x1405b74a0
COMMAND_REFUSAL_TYPE TESNPC::CalculateDoFavor(Actor* apActor, bool, TESObjectREFR* apItemActivated,
                                             float afMoralityMult) const {
    if (apItemActivated && !apItemActivated->IsDead(true) && !static_cast<Actor*>(apItemActivated)->IsMount()) {
        Actor* targetActor = static_cast<Actor*>(apItemActivated);
        const FIGHT_REACTION reaction = apActor->GetFactionFightReaction(targetActor);
        if (reaction == kAlly || reaction == kFriend) {
            apActor->pCurrentProcess->ProcessGreet(apActor, kFavor, kFavorRefusal, pPlayer_2,
                                                          nullptr, false, false, true, false);
            apActor->pCurrentProcess->SetPCapLineFired(false);
            return kRefuseActorTarget;
        }
        if (targetActor->GetCrimeTrackingFaction() && afMoralityMult > 0.0f) {
            apActor->pCurrentProcess->ProcessGreet(apActor, kFavor, kFavorMoralRefusal, pPlayer_2,
                                                          nullptr, false, false, true, false);
            return kRefuseCrime;
        }
    }
    return kAllowCommand;
}
}   // namespace ns_TESNPC_CalculateDoFavor

// @f4 0x1405b75e0  shared/tesforms/character/TESNPC.cpp:7420
namespace ns_TESNPC_ClearStaticData {
// addr: 0x1405b75e0
// src: public symbol PC_PDB_2019 0x1405b75e0


struct Entry {
    uint64_t key;
    BSFixedStringCS value;
    Entry* next;
};

struct ValueSlot {
    BSFixedStringCS value;
    Entry* next;
    uint64_t key;
};

extern Entry* AltActivateTextMap_pTable_TESNPC;
extern uint64_t AltActivateTextMap_uiSize_TESNPC;
extern uint32_t AltActivateTextMap_uiLastFree;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString(const void* key, void* value);
extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, bool aligned);
extern "C" void BSFixedStringCS_dtor(BSFixedStringCS* str);

void TESNPC_ClearStaticData()
{
    Entry* entries = AltActivateTextMap_pTable_TESNPC;
    if (entries) {
        uint32_t count = (uint32_t)AltActivateTextMap_uiSize_TESNPC;
        if (count) {
            ValueSlot* slot = (ValueSlot*)&entries->value;
            do {
                --count;
                if (slot->next) {
                    BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString(entries, slot);
                    slot->next = 0;
                    BSFixedStringCS_dtor(&slot->value);
                }
                ++entries;
                ++slot;
            } while (count);
            entries = AltActivateTextMap_pTable_TESNPC;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entries, false);
        AltActivateTextMap_pTable_TESNPC = 0;
    }
    AltActivateTextMap_uiSize_TESNPC = 0;
    AltActivateTextMap_uiLastFree = 0;
}
}   // namespace ns_TESNPC_ClearStaticData

// @f4 0x1405b80d0  shared/tesforms/character/TESNPC.cpp:2849
namespace ns_TESNPC_UpdateAttachPointsFromRace {
struct TESRace {
    uint8_t unk000[0x390];
    uint16_t* AttachParents_pArray;
    uint32_t AttachParents_uiSize;
};

struct TESNPC {
    uint8_t unk000[0x1b8];
    TESRace* pFormRace;
    uint8_t unk1c0[0x68];
    uint8_t list228;
    void UpdateAttachPointsFromRace(TESRace* source);
};

void* BGSKeyword_GetTypedKeywordByIndex(int kind, uint16_t id);
void BGSTypedKeywordValueArray_2_RemoveKeyword(void* list, void* item);
void BGSTypedKeywordValueArray_2_AddKeyword(void* list, void* item);

void TESNPC::UpdateAttachPointsFromRace(TESRace* apOldRace)
{
    TESRace* previous = pFormRace;
    if (previous == apOldRace)
        return;

    if (apOldRace != 0) {
        for (uint32_t i = 0; i < apOldRace->AttachParents_uiSize; ++i) {
            void* item = BGSKeyword_GetTypedKeywordByIndex(2, apOldRace->AttachParents_pArray[i]);
            BGSTypedKeywordValueArray_2_RemoveKeyword(&list228, item);
        }
    }

    if (previous != 0) {
        for (uint32_t i = 0; i < previous->AttachParents_uiSize; ++i) {
            void* item = BGSKeyword_GetTypedKeywordByIndex(2, previous->AttachParents_pArray[i]);
            BGSTypedKeywordValueArray_2_AddKeyword(&list228, item);
        }
    }
}
}   // namespace ns_TESNPC_UpdateAttachPointsFromRace

// @f4 0x1405b8d20  shared/tesforms/character/TESNPC.cpp:3277
void TESObject_UnClone3D();

void TESNPC_UnClone3D(void)
{
    TESObject_UnClone3D();
    return;
}

// @f4 0x1405b8d30  shared/tesforms/character/TESNPC.cpp:2230
namespace ns_TESNPC_InitValues {
extern "C" void TESNPC_AutoCalcSkillsAttributes(void* self);

class TESRace;
class TESClass;
struct TESNPC {
    void** vtable;
    uint8_t unk08[0x1b0];
    TESRace* pFormRace;
    uint8_t unk1c0[0x80];
    TESClass* pCl;
};

extern "C" void TESNPC_InitValues(TESNPC* self)
{
    if (self->pFormRace == nullptr) {
        return;
    }
    if (self->pCl == nullptr) {
        return;
    }
    typedef bool (*Fn260)(TESNPC*);
    if ((reinterpret_cast<Fn260>(self->vtable[0x260 / 8]))(self)) {
        TESNPC_AutoCalcSkillsAttributes(self);
    }
    typedef void (*Fn68)(TESNPC*, uint32_t);
    reinterpret_cast<Fn68>(self->vtable[0x68 / 8])(self, 0x208);
}
}   // namespace ns_TESNPC_InitValues

// @f4 0x1405b8d90  shared/tesforms/character/TESNPC.cpp:3452
namespace ns_TESNPC_InitParts {
class TESObjectARMO;
class TESRace {
public:
  char raceData[0x60];
  TESObjectARMO *pSkin;
};
enum ENUM_FORM_ID { kNONE = 0, kALCH = 0x2b };
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1, RESET_3D_HEAD = 0x800 };
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_TORSO, LIMB_HEAD1 };
}

struct BIPOBJECT {
  TESForm *parent;
  char objectData[0x50];
};
class BipedAnim {
public:
  char animHeader[0xf30];
  BIPOBJECT object[44];
  void InitNaked(TESRace *apRace, TESObjectARMO *apSkin, SEX aeSex);
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  T *pObject;
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedAnimPtr;

class ExtraDismemberedLimbs {
public:
  char extraHeader[0x30];
  unsigned int uiLimbCount;
  DismemberedLimb *GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};
class ExtraDataList {
public:
  ExtraDismemberedLimbs *GetDismembermentExtra();
};

struct ProcessCachedValues {
  char cachedHeader[0x24];
  unsigned int uiFlags;
  bool IsNoWeapon() const { return (uiFlags >> 21) & 1; }
};
class AIProcess {
public:
  char processHeader[0x18];
  ProcessCachedValues *GetCachedValues() {
    return middleHigh ? reinterpret_cast<ProcessCachedValues *>(&cachedBase) : 0;
  }
  char cachedBase[8];
  TESPackage* middleHigh;
  void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
  bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char formData[0x12];
  unsigned char formType;
  char refrData[0x100 - 0x1b];
  ExtraDataList *extraList;
  char refrData2[0x300 - 0x108];
  virtual NiAVObject *Get3D() const;
  void InitDefaultWorn(bool abWeapon, bool abAllowChanges);
  void InitWorn(const BipedAnimPtr &aspBipedAnim);
  void InitFavorites(const BipedAnimPtr &aspBipedAnim, ENUM_FORM_ID aeFormType);
  void FixDisplayedHeadParts(BSFaceGenNiNode *apFaceNode, bool abAllowDismembered,
                             bool abEnableAllSegments);
};
class Actor : public TESObjectREFR {
public:
  AIProcess *currentProcess;
  AIProcess *GetCurrentProcess() const { return currentProcess; }
};
class PlayerCharacter {
public:
  virtual ~PlayerCharacter();
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual void vpad23();
  virtual void vpad24();
  virtual void vpad25();
  virtual void vpad26();
  virtual void vpad27();
  virtual void vpad28();
  virtual void vpad29();
  virtual void vpad30();
  virtual void vpad31();
  virtual void vpad32();
  virtual void vpad33();
  virtual void vpad34();
  virtual void vpad35();
  virtual void vpad36();
  virtual void vpad37();
  virtual void vpad38();
  virtual void vpad39();
  virtual void vpad40();
  virtual void vpad41();
  virtual void vpad42();
  virtual void vpad43();
  virtual void vpad44();
  virtual void vpad45();
  virtual void vpad46();
  virtual void vpad47();
  virtual void vpad48();
  virtual void vpad49();
  virtual void vpad50();
  virtual void vpad51();
  virtual void vpad52();
  virtual void vpad53();
  virtual void vpad54();
  virtual void vpad55();
  virtual void vpad56();
  virtual void vpad57();
  virtual void vpad58();
  virtual void vpad59();
  virtual void vpad60();
  virtual void vpad61();
  virtual void vpad62();
  virtual void vpad63();
  virtual void vpad64();
  virtual void vpad65();
  virtual void vpad66();
  virtual void vpad67();
  virtual void vpad68();
  virtual void vpad69();
  virtual void vpad70();
  virtual void vpad71();
  virtual void vpad72();
  virtual void vpad73();
  virtual void vpad74();
  virtual void vpad75();
  virtual void vpad76();
  virtual void vpad77();
  virtual void vpad78();
  virtual void vpad79();
  virtual void vpad80();
  virtual void vpad81();
  virtual void vpad82();
  virtual void vpad83();
  virtual void vpad84();
  virtual void vpad85();
  virtual void vpad86();
  virtual void vpad87();
  virtual void vpad88();
  virtual void vpad89();
  virtual void vpad90();
  virtual void vpad91();
  virtual void vpad92();
  virtual void vpad93();
  virtual void vpad94();
  virtual void vpad95();
  virtual void vpad96();
  virtual void vpad97();
  virtual void vpad98();
  virtual void vpad99();
  virtual void vpad100();
  virtual void vpad101();
  virtual void vpad102();
  virtual void vpad103();
  virtual void vpad104();
  virtual void vpad105();
  virtual void vpad106();
  virtual void vpad107();
  virtual void vpad108();
  virtual void vpad109();
  virtual void vpad110();
  virtual void vpad111();
  virtual void vpad112();
  virtual void vpad113();
  virtual void vpad114();
  virtual void vpad115();
  virtual void vpad116();
  virtual void vpad117();
  virtual void vpad118();
  virtual void vpad119();
  virtual void vpad120();
  virtual void vpad121();
  virtual void vpad122();
  virtual void vpad123();
  virtual void vpad124();
  virtual void vpad125();
  virtual void vpad126();
  virtual void vpad127();
  virtual void vpad128();
  virtual void vpad129();
  virtual void vpad130();
  virtual void vpad131();
  virtual void vpad132();
  virtual void vpad133();
  virtual void vpad134();
  virtual void vpad135();
  virtual void vpad136();
  virtual void vpad137();
  virtual void vpad138();
  virtual void vpad139();
  virtual void vpad140();
  virtual void vpad141();
  virtual void vpad142();
  virtual void vpad143();
  virtual void vpad144();
  virtual void vpad145();
  virtual void vpad146();
  virtual void vpad147();
  virtual void vpad148();
  virtual void vpad149();
  virtual void vpad150();
  virtual void vpad151();
  virtual void vpad152();
  virtual void vpad153();
  virtual void vpad154();
  virtual void vpad155();
  virtual void vpad156();
  virtual void vpad157();
  virtual void vpad158();
  virtual void vpad159();
  virtual const BipedAnimPtr &GetBiped(bool abFirstPerson);
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern bool bDisableGearedUp_uValue_str;
extern PlayerCharacter *pPlayer_2;

class TESActorBase {
public:
  virtual ~TESActorBase();
  char actorBaseData[0x68];
  union { unsigned int uiActorFlags; struct { unsigned int bFemale : 1; } actorFlags; };
  char actorBaseData2[0x150 - 0x74];
  TESObjectARMO *pSkin;
  char actorBaseData3[0x1b8 - 0x158];
  TESRace *pRace;
  bool ShouldRunInitDefaultWorn(TESObjectREFR *apRef);
  bool IsFemale() const { return (uiActorFlags & 1) != 0; }
  SEX GetSex() const { return static_cast<SEX>(IsFemale()); }
};

class TESNPC : public TESActorBase {
public:
  TESObjectARMO *GetSkin() const {
    TESObjectARMO *pskin = pSkin;
    if (!pskin && pRace)
      pskin = pRace->pSkin;
    return pskin;
  }
  void InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                 bool abForceInitDefaultWorn);
};

// src: PC_PDB_2019 0x1405b8d90
void TESNPC::InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                       bool abForceInitDefaultWorn) {
  if (aspBipedAnim && !abForceInitDefaultWorn) {
    for (unsigned int i = 0; i < 44; ++i) {
      if (aspBipedAnim->object[i].parent)
        return;
    }
  }
  Actor *pactor = apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
  AIProcess *pprocess = pactor ? pactor->GetCurrentProcess() : 0;
  if (pprocess) {
    pprocess->Set3DUpdateFlag(RESET_3D_MODEL);
    if (pactor) {
      ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
      if (plimbs && plimbs->uiLimbCount > 0)
        pprocess->Set3DUpdateFlag(RESET_3D_HEAD);
    }
  }
  if ((!apRef->TESObjectREFR::Get3D() || abForceInitDefaultWorn) &&
      (ShouldRunInitDefaultWorn(apRef) || abForceInitDefaultWorn)) {
    bool bweapon = true;
    if (pprocess) {
      ProcessCachedValues *pcached = pprocess->GetCachedValues();
      if (pcached && pcached->IsNoWeapon())
        bweapon = false;
    }
    apRef->InitDefaultWorn(bweapon, false);
  }
  if (aspBipedAnim)
    aspBipedAnim->InitNaked(pRace, GetSkin(), GetSex());
  apRef->InitWorn(aspBipedAnim);
  if (apRef == TESObjectREFR_pPlayerRefr && !bDisableGearedUp_uValue_str)
    apRef->InitFavorites(aspBipedAnim, kALCH);
  if (pprocess && pprocess->Get3DUpdateFlag(RESET_3D_HEAD)) {
    ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
    if (plimbs && plimbs->GetDismemberedLimb(BGSBodyPartDefs::LIMB_HEAD1))
      return;
  }
  if (aspBipedAnim.pObject != pPlayer_2->GetBiped(true).pObject)
    apRef->FixDisplayedHeadParts(0, false, true);
}
}   // namespace ns_TESNPC_InitParts

// @f4 0x1405b8f90  shared/tesforms/character/TESNPC.cpp:3563
namespace ns_TESNPC_GetFaceGenGeomFileName {
struct TESFile;
struct TESForm;
struct TESNPC;

extern char str_Meshes_Actors_Character_FaceGenData_Face[];

TESFile* TESForm_GetFile(TESForm* form, int mode);
bool TESFile_GetSmallFile(TESFile* file);
int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);

struct TESNPC
{
    uint8_t pad0[0x14];
    uint32_t flags;
    uint8_t pad18[0x258];
    TESNPC* faceNPC;
    uint8_t pad278[0x30];

    bool GetFaceGenGeomFileName(char* apFileName) const;
};

// src: PC_PDB_2019 0x1405b8f90
bool TESNPC::GetFaceGenGeomFileName(char* apFileName) const
{
    const TESNPC* npc = this;
    while (npc->faceNPC != 0)
    {
        const TESNPC* next = npc;
        while (next->faceNPC != 0)
            next = next->faceNPC;
        npc = next;
    }

    TESFile* file = TESForm_GetFile((TESForm*)npc, 0);
    if (file == 0)
        return false;

    uint32_t flags = npc->flags;
    bool ok = TESFile_GetSmallFile(file);
    uint32_t mask = (ok ? 0xFFFu : 0xFFFFFFu) & flags;
    BSsprintf_char_uint64(apFileName, 0x104, str_Meshes_Actors_Character_FaceGenData_Face, (char*)file + 0x70, mask);
    return true;
}
}   // namespace ns_TESNPC_GetFaceGenGeomFileName

// @f4 0x1405b9050  shared/tesforms/character/TESNPC.cpp:3627
namespace ns_TESNPC_GenerateFlattenedHeadPartArray {
template <class T>
class BSScrapArray;

// src: PC_PDB_2019 0x1405cd410
namespace BSContainer {
enum ForEachResult {
    Stop,
    Continue
};
}

// src: PC_PDB_2019 0x1405cd410
namespace TESNPCHelper {
struct MergeHeadPartsFunctor {
    BSScrapArray<BGSHeadPart*>& headParts; // src: reasoned, destination of the merge
    unsigned int& usedFlags; // src: reasoned, head part types already merged

    BSContainer::ForEachResult operator()(BGSHeadPart* headPart) const;
};
}


// src: reasoned, array of default head parts in race face data
template <class T>
class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
};

// src: PC_PDB_2019 0x140602bf0
class TESRace {
public:
    // src: PC_PDB_2019 0x140607030
    struct FaceRelatedData {
        std::aligned_storage<0x30, 8>::type faceMorphData; // src: reasoned, preceding face data
        BSTArray<BGSHeadPart*>* headParts; // src: reasoned, default head parts
    };

    std::aligned_storage<0x698, 8>::type raceFormData; // src: reasoned, preceding race data
    FaceRelatedData* faceRelatedData[2]; // src: reasoned, face data for each sex
};

// src: PC_PDB_2019 0x1405b9050
class TESNPC {
public:
    SEX GetSex(); // src: PC_PDB_2019 0x1405a2560
    bool QUsingAlternateHeadPartList() const; // src: PC_PDB_2019 0x1405c0110
    static BGSHeadPart** GetAlternateHeadPartList(const TESNPC* npc); // src: PC_PDB_2019 0x1405c0230
    static unsigned int GetAlternateHeadPartListSize(const TESNPC* npc); // src: PC_PDB_2019 0x1405c02e0
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const;

    std::aligned_storage<432, 8>::type actorBase;
    const void* raceFormVtable;
    TESRace* pRace;
    std::aligned_storage<56, 8>::type overridePackCollection;
    std::aligned_storage<16, 8>::type forcedLocRefType;
    std::aligned_storage<16, 8>::type nativeTerminalForm;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSink;
    std::aligned_storage<176, 8>::type npcDataBeforeHeadParts;
    BGSHeadPart** pHeadPartsA;
    std::aligned_storage<16, 8>::type sliderData;
    unsigned char uiNumHeadParts;
};

// src: PC_PDB_2019 0x1405b9050
void TESNPC::GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const
{
    BGSHeadPart** headParts = pHeadPartsA;
    unsigned int numHeadParts = uiNumHeadParts;
    unsigned int uiusedFlags = 0;
    TESNPCHelper::MergeHeadPartsFunctor doMergeHeadParts = { arScrapHeadPartA, uiusedFlags };

    if (QUsingAlternateHeadPartList()) {
        headParts = GetAlternateHeadPartList(this);
        numHeadParts = GetAlternateHeadPartListSize(this);
    }

    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int index = 0; index < numHeadParts && result == BSContainer::Continue; ++index) {
        result = doMergeHeadParts(*headParts);
        ++headParts;
    }

    const TESRace* race = pRace;
    if (race) {
        const TESRace::FaceRelatedData* faceData = race->faceRelatedData[const_cast<TESNPC*>(this)->GetSex()];
        if (faceData && faceData->headParts) {
            const BSTArray<BGSHeadPart*>& defaultHeadParts = *faceData->headParts;
            const unsigned int count = defaultHeadParts.arrayBase.size;
            BGSHeadPart** part = nullptr;
            if (count)
                part = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data);
            BGSHeadPart** end = nullptr;
            if (count)
                end = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data) + count;
            for (; part != end; ++part) {
                if (doMergeHeadParts(*part) != BSContainer::Continue)
                    break;
            }
        }
    }
}
}   // namespace ns_TESNPC_GenerateFlattenedHeadPartArray

// @f4 0x1405b97c0  shared/tesforms/character/TESNPC.cpp:540
namespace ns_TESNPC_ClearHeadParts {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__int64 MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESNPC_ClearHeadParts(__int64 obj)
{
    __int64 result;
    __int64 value = *(__int64 *)&((fields::TESNPC *)obj)->pHeadPartsA;
    unsigned int value2 = ((fields::TESNPC *)obj)->uiNumHeadParts;
    if (value != 0) {
        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
        }
        result = MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value, 0);
        *(__int64 *)&((fields::TESNPC *)obj)->pHeadPartsA = 0;
        ((fields::TESNPC *)obj)->uiNumHeadParts = 0;
        return result;
    }
    ((fields::TESNPC *)obj)->uiNumHeadParts = (unsigned char)value2;
    return (int)value2;
}
}   // namespace ns_TESNPC_ClearHeadParts

// @f4 0x1405b9850  shared/tesforms/character/TESNPC.cpp:548
namespace ns_TESNPC_ClearHeadParts_BGSHeadPart {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: reasoned
struct TESNPC
{
    void TESNPC_ClearHeadParts_BGSHeadPart(void** block, uint32_t* size);
};

// Frees the block (if any) and clears it and its size.
void TESNPC::TESNPC_ClearHeadParts_BGSHeadPart(void** apHeadPartsA, uint32_t* auiNumHeadParts)
{
    void* b = *apHeadPartsA;
    if (b)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), b, false);
        *apHeadPartsA = NULL;
        *auiNumHeadParts = 0;
    }
}
}   // namespace ns_TESNPC_ClearHeadParts_BGSHeadPart

// @f4 0x1405b9a60  shared/tesforms/character/TESNPC.cpp:533
namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray_uint {
uint64_t TESNPC_CopyHeadPartsFrom_uint(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void TESNPC_CopyHeadPartsFrom_BSScrapArray_uint(uint64_t self, uint64_t arHeadParts, uint64_t apToHeadPartsA, uint64_t auiToNumHeadParts)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arHeadParts + 0x18);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arHeadParts + 0x8);
    TESNPC_CopyHeadPartsFrom_uint(self, value2, value1, apToHeadPartsA, auiToNumHeadParts);
    return;
}
}   // namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray_uint

// @f4 0x1405b9a90  shared/tesforms/character/TESNPC.cpp:483
namespace ns_TESNPC_CopyHeadPartsFrom_uint_2 {
// Passes the given head parts, with the NPC's head-part array and its count, to the callee, which may replace the
// array and changes the count; then stores the new count.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSHeadPart;   // src: RTTI

// src: RTTI (TESNPC); fields after CommonLibF4 TESBoundAnimObjects.h
class TESNPC
{
public:
    void CopyHeadPartsFrom(BGSHeadPart* const* parts, uint32_t count);

    uint8_t unknown000[0x2D0];
    BGSHeadPart** headParts;   // 2D0
    uint8_t unknown2D8[0x10];
    uint8_t numHeadParts;      // 2E8
};

void TESNPC_CopyHeadPartsFrom_uint(TESNPC* npc, BGSHeadPart* const* parts, uint32_t count, BGSHeadPart**& list, uint32_t& size);

void TESNPC::CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, uint32_t auiNumHeadParts)
{
    uint32_t uicurrNumHeadParts = numHeadParts;
    TESNPC_CopyHeadPartsFrom_uint(this, apHeadParts, auiNumHeadParts, headParts, uicurrNumHeadParts);
    numHeadParts = static_cast<uint8_t>(uicurrNumHeadParts);
}
}   // namespace ns_TESNPC_CopyHeadPartsFrom_uint_2

// @f4 0x1405b9ae0  shared/tesforms/character/TESNPC.cpp:524
namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray {
struct Source
{
    char pad00[0x8];
    void* data08;
    char pad10[0x8];
    uint32_t count18;
};

struct TESNPC
{
    char pad000[0x2d0];
    char payload2d0[0x18];
    uint8_t uiNumHeadParts;
    void CopyHeadPartsFrom(Source* source);
};

void TESNPC_CopyHeadPartsFrom_uint(void* owner, void* data, uint32_t count, void* target, uint32_t* flag);

void TESNPC::CopyHeadPartsFrom(Source* source)
{
    if (source->count18 == 0)
        return;

    uint32_t flag = uiNumHeadParts;
    TESNPC_CopyHeadPartsFrom_uint(this, source->data08, source->count18, &payload2d0, &flag);
    uiNumHeadParts = (uint8_t)flag;
}
}   // namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray

// @f4 0x1405ba130  shared/tesforms/character/TESNPC.cpp:3688
namespace ns_TESNPC_GetCombatStyle {
class TESCombatStyle;
struct TESNPC {
    char m_pad_0x0[0x258];
    TESCombatStyle* pCombatStyle;
};

TESCombatStyle* TESNPC_GetCombatStyle(TESNPC* self) { return self->pCombatStyle; }
}   // namespace ns_TESNPC_GetCombatStyle

// @f4 0x1405ba140  shared/tesforms/character/TESNPC.cpp:5209
namespace ns_TESNPC_GetSoundLevelValue {
struct TESNPC;

struct TESNPC
{
	char pad00[0x2e9];
	unsigned char ucSoundLevel;
    void GetSoundLevelValue();
};

void AiFormulas_GetSoundLevelValue(unsigned int, float);

void TESNPC::GetSoundLevelValue()
{
	AiFormulas_GetSoundLevelValue(ucSoundLevel, 1.0f);
}
}   // namespace ns_TESNPC_GetSoundLevelValue

// @f4 0x1405ba160  shared/tesforms/character/TESNPC.cpp:5197
struct LinkedObject
{
    uint8_t objectState[0x70];
    uint32_t flags;
    uint8_t objectData[0x21c];
    LinkedObject* linkedObject;

    bool HasDirectLink() const { return (flags & 0x100) ? true : false; }
    LinkedObject* GetDirectLink() const { return HasDirectLink() ? linkedObject : 0; }
};

LinkedObject* TESNPC_GetEffectiveCreatureSounds(LinkedObject* object)
{
    LinkedObject* result = object->GetDirectLink();
    if (result)
        return result;
    if (!object->HasDirectLink())
    {
        object = object->linkedObject;
        if (object)
            result = object->GetDirectLink();
    }
    return result;
}

// @f4 0x1405ba1b0  shared/tesforms/character/TESNPC.cpp:7133
namespace ns_TESNPC_RemoveInvalidHeadParts {
enum SEX { kMale, kFemale };

class BGSHeadPart {
public:
    enum HeadPartType : int;

    bool SupportsFemale() const { return (~(static_cast<unsigned int>(flags) >> 1) & 1) != 0; }
    bool SupportsMale() const { return (~(static_cast<unsigned int>(flags) >> 2) & 1) != 0; }
    HeadPartType GetType() const { return type; }

private:
    uint8_t formAndModels[0x70];
    int8_t flags;
    HeadPartType type;
};

class TESRace {
public:
    BGSHeadPart* GetDefaultHeadPart(SEX sex, BGSHeadPart::HeadPartType type) const;
};

// src: reasoned; recognizes head parts with race defaults.
bool IsSelectedValue(int type);

class TESNPC {
public:
    void RemoveInvalidHeadParts(bool checkRace, bool addDefaults, bool includeExtraParts);
    SEX GetSex();
    void RemoveHeadPart(BGSHeadPart* part, bool includeExtraParts);
    bool AddHeadPart(BGSHeadPart* part, bool replaceSameType, bool rejectDefault, bool includeExtraParts);

private:
    BGSHeadPart* GetHeadPart(int index) const { return headParts ? headParts[index] : nullptr; }

    uint8_t actorBaseAndRaceComponent[0x1B8];
    TESRace* race;
    uint8_t npcAppearance[0x110];
    BGSHeadPart** headParts;
    uint8_t faceData[0x10];
    uint8_t numHeadParts;
};

// src: PC_PDB_2019 0x1405ba1b0
void TESNPC::RemoveInvalidHeadParts(bool, bool abReplaceWithDefaults, bool abAddRemoveExtraParts) {
    for (int index = 0; index < numHeadParts; ++index) {
        BGSHeadPart* headPart = GetHeadPart(index);
        if (!headPart)
            continue;

        SEX sex = GetSex();
        if ((sex != kFemale || headPart->SupportsFemale()) && (sex != kMale || headPart->SupportsMale()))
            continue;

        RemoveHeadPart(headPart, abAddRemoveExtraParts);
        --index;
        if (abReplaceWithDefaults && race && IsSelectedValue(headPart->GetType())) {
            BGSHeadPart::HeadPartType type = headPart->GetType();
            TESRace* npcRace = race;
            BGSHeadPart* defaultPart = npcRace->GetDefaultHeadPart(GetSex(), type);
            AddHeadPart(defaultPart, true, false, abAddRemoveExtraParts);
        }
    }
}
}   // namespace ns_TESNPC_RemoveInvalidHeadParts

// @f4 0x1405ba430  shared/tesforms/character/TESNPC.cpp:7247
namespace ns_TESNPC_RemoveInvalidSliderValues {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class TESRace
{
public:
    bool IsFlagSet() const { return (flags >> 1) & 1; }

    char pad00[0x1a0];
    uint32_t flags;                 // 0x1a0
};

// Stand-in for the scatter table base; its destructor is BSTScatterTableBase_dtor_uint_float.
class Table_BSTScatterTableBase_dtor_uint_float
{
public:
    ~Table_BSTScatterTableBase_dtor_uint_float() throw();
    void* data[4];
};

struct RemoveInvalidFunctor
{
    TESRace*& prace;
    bool& abWarn;
};

void BSTScatterTableBase_ConditionalRemoveImpl_float(Table_BSTScatterTableBase_dtor_uint_float* table, const RemoveInvalidFunctor& functor);

class SliderMap
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    char pad00[8];
    Table_BSTScatterTableBase_dtor_uint_float table;      // 0x08
};

class TESNPC
{
public:
    void RemoveInvalidSliderValues(bool abWarn);

    char pad000[0x1b8];
    TESRace* pRace;                 // 0x1b8
    char pad1c0[0x2f8 - 0x1c0];
    SliderMap* pMorphSliderValues;    // 0x2f8
};

// src: PC_PDB_2019 0x1405ba430
void TESNPC::RemoveInvalidSliderValues(bool abWarn)
{
    if (pMorphSliderValues)
    {
        TESRace* prace = pRace;
        if (prace)
        {
            if (prace->IsFlagSet())
            {
                RemoveInvalidFunctor functor = { prace, abWarn };
                BSTScatterTableBase_ConditionalRemoveImpl_float(&pMorphSliderValues->table, functor);
            }
            else
            {
                delete pMorphSliderValues;
                pMorphSliderValues = 0;
            }
        }
    }
}
}   // namespace ns_TESNPC_RemoveInvalidSliderValues

// @f4 0x1405ba690  shared/tesforms/character/TESNPC.cpp:2596
namespace ns_TESNPC_GetRaceHeight {
// src: PC_PDB_2019 0x1405ba690
extern "C" float real_3f800000;
extern "C" int TESActorBase_GetSex(void* npc);
struct TESRace { char pad[0x180]; float heights[2]; };
    struct TESNPC { char pad[0x14]; int kind; char pad2[0x102]; TESRace* race;
    float GetRaceHeight(TESRace* overrideRace);
};
float TESNPC::GetRaceHeight(TESRace* apOverrideRace) {
    float result = real_3f800000;
    if (kind != 7) {
        TESRace* race = apOverrideRace ? apOverrideRace : *(TESRace* *)&((fields::TESNPC *)this)->pFormRace;
        if (race) {
            int sex = TESActorBase_GetSex(this);
            if ((unsigned int)sex <= 1) result = race->heights[sex];
            else result = 0.0f;
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetRaceHeight

// @f4 0x1405bac40  shared/tesforms/character/TESNPC.cpp:6994
namespace ns_TESNPC_SetMorphWeight {
// src: REASONED copies the observed fields in order.
void CopyDword0To278And4To27CAnd8To280(uint32_t* dest, const uint32_t* arkWeight) {
    dest[158] = arkWeight[0];
    dest[159] = arkWeight[1];
    dest[160] = arkWeight[2];
}
}   // namespace ns_TESNPC_SetMorphWeight

// @f4 0x1405bac70  shared/tesforms/character/TESNPC.cpp:6961
namespace ns_TESNPC_ConvertFloatToMorphWeight {
// addr: 0x1405bac70
// src: PC_PDB_2019 0x1405bac70
// src: reasoned from the name TESNPC::ConvertFloatToMorphWeight(afWeight, arkWeight), blends the three body morph corners over a weight of 0 to 100

struct NiPoint3
{
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3& operator=(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
};

extern NiPoint3 NiPoint3_UNIT_X;     // morph weight at 0
extern NiPoint3 NiPoint3_UNIT_Y;     // morph weight at 100
extern NiPoint3 NiPoint3_UNIT_Z;     // morph weight at 50

class LocalTESNPC
{
public:
    static void TESNPC_ConvertFloatToMorphWeight(float afWeight, NiPoint3& arkWeight);
};

void LocalTESNPC::TESNPC_ConvertFloatToMorphWeight(float afWeight, NiPoint3& arkWeight)
{
    if (!(afWeight >= 50.0f))
    {
        float t = afWeight * 0.02f;
        arkWeight = NiPoint3_UNIT_X * (1.0f - t) + NiPoint3_UNIT_Z * t;
    }
    else
    {
        float t = (afWeight - 50.0f) * 0.02f;
        arkWeight = NiPoint3_UNIT_Z * (1.0f - t) + NiPoint3_UNIT_Y * t;
    }
}
}   // namespace ns_TESNPC_ConvertFloatToMorphWeight

// @f4 0x1405bad50  shared/tesforms/character/TESNPC.cpp:6986
extern void* kDefaultMorphWeight;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143715478.
void* TESNPC_QDefaultMorphWeight()
{
    return &kDefaultMorphWeight;
}

// @f4 0x1405bad60  shared/tesforms/character/TESNPC.cpp:2663
namespace ns_TESNPC_GetObjectVoiceType {
extern "C" int TESActorBase_GetSex(void* self);
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class BGSVoiceType;
class TESRace;
struct TESNPC {
    uint8_t unk00[0x14];
    uint32_t iFormID;
    uint8_t unk18[0x78];
    BGSVoiceType* pVoiceType;
    uint8_t unk98[0x120];
    TESRace* pFormRace;
};

extern "C" void* TESNPC_GetObjectVoiceType(TESNPC* self)
{
    void* result = nullptr;
    if (self->iFormID == 7) {
        if (TESActorBase_GetSex(self) == 1) {
            BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            void* p = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x88);
            if (result != nullptr) {
                return result;
            }
        }
        BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        void* p = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x78);
        if (result != nullptr) {
            return result;
        }
    }
    result = self->pVoiceType;
    if (result != nullptr) {
        return result;
    }
    void* rdi = self->pFormRace;
    if (rdi != nullptr) {
        int sex = TESActorBase_GetSex(self);
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + static_cast<int64_t>(sex) * 8 + 0x368);
    }
    return result;
}
}   // namespace ns_TESNPC_GetObjectVoiceType

// @f4 0x1405badf0  shared/tesforms/character/TESNPC.cpp:2524
namespace ns_TESNPC_AutoCalcSkillsAttributes {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ActorValueInfo;

class ActorValue
{
public:
    ActorValueInfo* pad00;
    ActorValueInfo* pActionPoints;      // +0x08
    char pad10[0xd8 - 0x10];
    ActorValueInfo* pHealth;            // +0xd8
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class BGSPropertySheet
{
public:
    float GetPropertyValue(const ActorValueInfo& arActorValue) const throw();

    void* vfptr;
    void* pProperties;
};

class TESRace
{
public:
    char pad00[0xa8];
    BGSPropertySheet PropertySheet;
};

class TESActorBaseData
{
public:
    unsigned short GetLevel() const throw();

    char pad00[0x1a0 - 0x68];
};

namespace NPCAutoCalc
{
    class AVWeightPairPool
    {
    public:
        char Attributes[0x20];
        char Skills[0x20];
    };
    AVWeightPairPool* GetAVWeightPairPool() throw();
}

struct NPC_DATA
{
    short sHealth;
    short sActionPoints;
};

struct WeightedAttributeList
{
    void* pHead;
};

extern int NPCAutoCalc_Initialize(WeightedAttributeList* apList, void* apPool, ActorValueInfo* apActorValue, TESClass* apClass) throw();
extern void NPCAutoCalc_DistributePoints(void* apNPC, int aiLevel, WeightedAttributeList* apList, int aiCount, int aiTotal, int aiValue) throw();

extern int iAVDAutoCalcSkillMaxCache, iAVDSkillStartCache, iAVDAutoCalcSkillMax_uValue_str, iAVDSkillStart_uValue_str, iAVDhmsLevelUp_uValue_str;
extern float fPCHealthLevelBonus_uValue_str, fNPCHealthLevelBonus_uValue_str;

class TESFileArray;
class TESNPC
{
public:
    virtual ~TESNPC();
    void AutoCalcSkillsAttributes();

    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    char pad18[0x68 - 0x18];
    TESActorBaseData ActorData;         // +0x068
    BGSPropertySheet PropertySheet;     // +0x1a0
    void* pRaceFormVtable;              // +0x1b0
    TESRace* pFormRace;                 // +0x1b8
    char pad1c0[0x238 - 0x1c0];
    NPC_DATA data;                      // +0x238
    TESClass* pCl;                      // +0x240
};

// src: PC_PDB_2019 0x1405badf0
void TESNPC::AutoCalcSkillsAttributes()
{
    ScopedMemoryContext scope(0x65);
    NPCAutoCalc::AVWeightPairPool* pool = NPCAutoCalc::GetAVWeightPairPool();
    TESRace* race = pFormRace;
    TESClass* npcClass = pCl;
    iAVDAutoCalcSkillMaxCache = iAVDAutoCalcSkillMaxCache < 0 ? iAVDAutoCalcSkillMax_uValue_str : iAVDAutoCalcSkillMaxCache;
    iAVDSkillStartCache = iAVDSkillStartCache < 0 ? iAVDSkillStart_uValue_str : iAVDSkillStartCache;
    int level = ActorData.GetLevel() - 1;
    int levelHealth = (int)(level * (uiFormID == 7 ? fPCHealthLevelBonus_uValue_str : fNPCHealthLevelBonus_uValue_str));

    int raceHealth = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) : 0;
    data.sHealth = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) + raceHealth + levelHealth;

    int raceActionPoints = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) : 0;
    data.sActionPoints = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) + raceActionPoints;

    WeightedAttributeList weightedAttributeList;
    weightedAttributeList.pHead = 0;
    int total = NPCAutoCalc_Initialize(&weightedAttributeList, pool->Attributes, BSTSingletonImplicit<ActorValue>::QInstance().pHealth, npcClass);
    total += NPCAutoCalc_Initialize(&weightedAttributeList, pool->Skills, BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints, npcClass);
    NPCAutoCalc_DistributePoints(this, level, &weightedAttributeList, 3, total, iAVDhmsLevelUp_uValue_str);
}
}   // namespace ns_TESNPC_AutoCalcSkillsAttributes

// @f4 0x1405bafe0  shared/tesforms/character/TESNPC.cpp:2569
namespace ns_TESNPC_ModAutoCalcActorValue {
struct ActorValueInfo;

// Singleton of actor values returned by BSTSingletonImplicit<ActorValue>::QInstance.
struct ActorValueSingleton {
    char reserved0[8];
    const ActorValueInfo* pACTION_POINTS; // +0x08
    char reserved1[0xC8];
    const ActorValueInfo* pHEALTH; // +0xD8
};

// src: PDB 1.10.155
// Auto-calculated actor value fields in the NPC record.
struct TESNPCData {
    char reserved0[0x238];
    short sAutoCalcHealth; // +0x238
    short sAutoCalcActionPoints; // +0x23A
};

struct TESNPC {
    TESNPCData data;
    __int64 ModAutoCalcActorValue(const ActorValueInfo* arInfo, int aiAmount, bool* abCapped);
};

// src: PDB 1.10.155
extern "C" ActorValueSingleton* BSTSingletonImplicit_ActorValue_QInstance();

// src: PDB 1.10.155 - TESNPC::ModAutoCalcActorValue
__int64 TESNPC::ModAutoCalcActorValue(const ActorValueInfo* arInfo, int aiAmount, bool* abCapped)
{
    *abCapped = false;
    if (aiAmount > 0)
    {
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH)
        {
            data.sAutoCalcHealth += aiAmount;
            return 0;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pACTION_POINTS)
            data.sAutoCalcActionPoints += aiAmount;
    }
    return 0;
}
}   // namespace ns_TESNPC_ModAutoCalcActorValue

// @f4 0x1405bb060  shared/tesforms/character/TESNPC.cpp:3645
namespace ns_TESNPC_GetActorValue {
struct Actor
{
    char pad00[0x16e];
    uint8_t flags;                  // 0x16e
};

struct Globals
{
    char pad00[8];
    Actor* second;        // 0x08
    char pad10[0xd8 - 0x10];
    Actor* first;         // 0xd8
};

class TESActorBase
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual bool Check();           // 0x260
};

struct Flags
{
    bool IsSet() const { return (flags >> 3) & 1; }
    uint32_t flags;
};

Globals* BSTSingletonImplicit_ActorValue_QInstance();
float BGSPropertySheet_GetPropertyValue(void* part, Actor* actor);

class TESNPC
{
public:
    float TESNPC_GetActorValue(Actor* actor);
    float TESActorBase_GetActorValue(Actor* actor);

    char pad00[0x88];
    char* pDeathItem;                   // 0x88
    char pad90[0x108 - 0x90];
    int16_t value108;               // 0x108
    int16_t value10a;               // 0x10a
    char pad10c[4];
    char* AIPackList_listPackages_m_item;                  // 0x110
};

float TESNPC::TESNPC_GetActorValue(Actor* arInfo)
{
    TESActorBase* base = (TESActorBase*)((char*)this - 0x130);
    if (base->Check() && (arInfo->flags & 1))
    {
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->first)
            return (float)value108;
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->second)
            return (float)value10a;
        return 0.0f;
    }
    float result = TESActorBase_GetActorValue(arInfo);
    Flags* f = (Flags*)((char*)this - 0x120);
    if (f->IsSet())
    {
        if (pDeathItem)
            result += BGSPropertySheet_GetPropertyValue(pDeathItem + 0xa8, arInfo);
        if (AIPackList_listPackages_m_item)
            result += BGSPropertySheet_GetPropertyValue(AIPackList_listPackages_m_item + 0x58, arInfo);
    }
    return result;
}
}   // namespace ns_TESNPC_GetActorValue

// @f4 0x1405bb160  shared/tesforms/character/TESNPC.cpp:3677
namespace ns_TESNPC_SetActorValue {
struct TESNPC {
    void* vtable;
};

extern "C" void TESNPC_SetActorValue(TESNPC* self, uint8_t* arInfo)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn20)(TESNPC*);
    reinterpret_cast<Fn20>(vt[4])(self);
    if (*reinterpret_cast<uint32_t*>(arInfo + 0x170) != 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x130;
        void** vt2 = *reinterpret_cast<void***>(p);
        typedef void (*Fn68)(uint8_t*, int);
        reinterpret_cast<Fn68>(vt2[13])(p, 0x200);
    }
}
}   // namespace ns_TESNPC_SetActorValue

// @f4 0x1405bb1b0  shared/tesforms/character/TESNPC.cpp:5452
namespace ns_TESNPC_GetTextForParsedSubTag {
uint64_t TESForm_GetTextForParsedSubTag();
uint64_t TESNPC_GetShortName();
uint64_t TESActorBase_GetSex();
uint64_t TESFullName_GetFullName_TESForm(uint64_t);

extern uint64_t PronounSubTag;
extern uint64_t PronounObjSubTag;
extern uint64_t PronounPosSubTag;
extern uint64_t PronounPosObjSubTag;
extern uint64_t PronounRefSubTag;
extern uint64_t PronounIntSubTag;
extern uint64_t RaceSubTag;
extern uint64_t GenderSubTag;
extern uint64_t ShortNameSubTag;
extern uint64_t sGenderFemale_uValue_str;
extern uint64_t sGenderMale_uValue_str;
extern uint64_t sPronounIntFemale_uValue_str;
extern uint64_t sPronounIntMale_uValue_str;
extern uint64_t sPronounRefFemale_uValue_str;
extern uint64_t sPronounRefMale_uValue_str;
extern uint64_t sPronounPosObjFemale_uValue_str;
extern uint64_t sPronounPosObjMale_uValue_str;
extern uint64_t sPronounPosFemale_uValue_str;
extern uint64_t sPronounPosMale_uValue_str;
extern uint64_t sPronounObjFemale_uValue_str;
extern uint64_t sPronounObjMale_uValue_str;
extern uint64_t sPronounFemale_uValue_str;
extern uint64_t sPronounMale_uValue_str;

uint64_t TESNPC_GetTextForParsedSubTag(uint64_t self, const BSFixedString* aSubTag)
{
    uint64_t result;
    const uint64_t value41 = reinterpret_cast<uint64_t>(aSubTag->pData);
    const uint64_t value71 = PronounSubTag;
    if (!(value41 != value71)) {
        const uint64_t callResult161 = TESActorBase_GetSex();
        const uint64_t value211 = sPronounFemale_uValue_str;
        const uint64_t value301 = sPronounMale_uValue_str;
        result = (static_cast<uint32_t>(callResult161) == 0) ? value301 : value211;
    } else {
        const uint64_t value461 = PronounObjSubTag;
        if (!(value41 != value461)) {
            const uint64_t callResult551 = TESActorBase_GetSex();
            const uint64_t value601 = sPronounObjFemale_uValue_str;
            const uint64_t value691 = sPronounObjMale_uValue_str;
            result = (static_cast<uint32_t>(callResult551) == 0) ? value691 : value601;
        } else {
            const uint64_t value851 = PronounPosSubTag;
            if (!(value41 != value851)) {
                const uint64_t callResult941 = TESActorBase_GetSex();
                const uint64_t value991 = sPronounPosFemale_uValue_str;
                const uint64_t value1081 = sPronounPosMale_uValue_str;
                result = (static_cast<uint32_t>(callResult941) == 0) ? value1081 : value991;
            } else {
                const uint64_t value1241 = PronounPosObjSubTag;
                if (!(value41 != value1241)) {
                    const uint64_t callResult1331 = TESActorBase_GetSex();
                    const uint64_t value1381 = sPronounPosObjFemale_uValue_str;
                    const uint64_t value1471 = sPronounPosObjMale_uValue_str;
                    result = (static_cast<uint32_t>(callResult1331) == 0) ? value1471 : value1381;
                } else {
                    const uint64_t value1631 = PronounRefSubTag;
                    if (!(value41 != value1631)) {
                        const uint64_t callResult1721 = TESActorBase_GetSex();
                        const uint64_t value1771 = sPronounRefFemale_uValue_str;
                        const uint64_t value1861 = sPronounRefMale_uValue_str;
                        result = (static_cast<uint32_t>(callResult1721) == 0) ? value1861 : value1771;
                    } else {
                        const uint64_t value2021 = PronounIntSubTag;
                        if (!(value41 != value2021)) {
                            const uint64_t callResult2111 = TESActorBase_GetSex();
                            const uint64_t value2161 = sPronounIntFemale_uValue_str;
                            const uint64_t value2251 = sPronounIntMale_uValue_str;
                            result = (static_cast<uint32_t>(callResult2111) == 0) ? value2251 : value2161;
                        } else {
                            const uint64_t value2411 = RaceSubTag;
                            if (!(value41 != value2411)) {
                                const uint64_t value2501 = *reinterpret_cast<const uint64_t*>(self + 0x1b8);
                                const uint64_t callResult2571 = TESFullName_GetFullName_TESForm(value2501);
                                result = callResult2571;
                            } else {
                                const uint64_t value2701 = GenderSubTag;
                                if (!(value41 != value2701)) {
                                    const uint64_t callResult2791 = TESActorBase_GetSex();
                                    const uint64_t value2841 = sGenderFemale_uValue_str;
                                    const uint64_t value2931 = sGenderMale_uValue_str;
                                    result = (static_cast<uint32_t>(callResult2791) == 0) ? value2931 : value2841;
                                } else {
                                    const uint64_t value3091 = ShortNameSubTag;
                                    if (!(value41 != value3091)) {
                                        const uint64_t callResult3181 = TESNPC_GetShortName();
                                        result = callResult3181;
                                    } else {
                                        const uint64_t callResult3311 = TESForm_GetTextForParsedSubTag();
                                        result = callResult3311;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetTextForParsedSubTag

// @f4 0x1405bb310  shared/tesforms/character/TESNPC.cpp:4155
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESNPC_SaveGame {
// src: PC_PDB_2019 0x1405bb310
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;

    void ExpandBuffer(uint32_t auiNewSize);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiStartPos);
    void SaveFormID(const TESForm* apForm, uint32_t auiStartPos = 0);
    void SaveVariableSizedValue(uint32_t auiValue);

    template <typename T>
    void SaveData(const T* apData, uint32_t auiSize = sizeof(T), uint32_t auiStartPos = 0) {
        if (auiSize == sizeof(T) && auiStartPos == 0) {
            T kData = *apData;
            uint32_t uiNewPos = uiBufferPosition + sizeof(T);
            if (uiNewPos > uiBufferSize) {
                ExpandBuffer(uiNewPos);
            }
            *reinterpret_cast<T*>(pBuffer + uiBufferPosition) = kData;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiStartPos);
        }
    }
};

#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint8_t cFormID[3];
    uint32_t iChangeFlags;
    uint8_t FormInfo;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader kHeader;

    bool HasChangeFlag(uint32_t auiBit) const {
        return ((kHeader.iChangeFlags >> auiBit) & 1u) != 0;
    }
};


namespace BGSCharacterTint {
    namespace Template {
        class Groups;
    }

    class Entries {
    public:
        uint8_t cPad00[0x10];
        uint32_t uiSize;

        void SaveGame(const Template::Groups& arGroups, BGSSaveFormBuffer* apBuffer) const;
    };
}

class TESRace : public TESForm {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintGroups;
    };

    uint8_t cPad20[0x698 - sizeof(TESForm)];
    FaceRelatedData* pFaceRelatedData[2];
};

struct MorphSliderMap {
    struct Entry {
        uint32_t uiKey;
        float fVal;
        Entry* pNext;
    };

    struct iterator {
        Entry* pCur;
        Entry* pEnd;

        iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}

        iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        const Entry& operator*() const {
            return *pCur;
        }

        bool operator!=(const iterator& arOther) const {
            return pCur != arOther.pCur;
        }
        void SkipEmpty() {
            while (pCur < pEnd && !pCur->pNext && Step(pCur)) {}
        }
    };

    uint8_t cPad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint8_t cPad14[0x14];
    Entry* pEntries;

        static bool Step(Entry*& rpCur) { ++rpCur; return true; }
    iterator begin() const {
        Entry* pCur = 0;
        Entry* pEnd = 0;
        if (pEntries) {
            pCur = pEntries;
            pEnd = pEntries + uiSize;
            while (pCur < pEnd && !pCur->pNext && Step(pCur)) {}
        }
        return iterator(pCur, pEnd);
    }

    iterator end() const {
        if (pEntries) {
            return iterator(pEntries + uiSize, pEntries + uiSize);
        }
        return iterator(0, 0);
    }
};

struct MorphRegionMap {
    struct SaveMorphFunctor {
        BGSSaveFormBuffer** ppBuffer;
    };

    struct TableKernel {
        uint32_t uiPad0;
        uint32_t uiSize;
        uint32_t uiFreeCount;

        void BSTScatterTableBase_ForEachImpl_lambda_4623e97c(const SaveMorphFunctor& arFunc) const;
    };

    uint64_t ullPad00;
    TableKernel kTable;
};

class TESActorBase : public TESForm {
public:
    uint8_t cPad20[0x70 - sizeof(TESForm)];
    uint8_t cActorBaseFlags;
    uint8_t cPad71[0x1b8 - 0x71];

    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    SEX GetSex() const;
};

struct FloatConstIterator {
    const float* pCur;
    FloatConstIterator(const float* apCur) : pCur(apCur) {}
    const float& operator*() const { return *pCur; }
    FloatConstIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const FloatConstIterator& arOther) const { return pCur != arOther.pCur; }
};

struct FloatArray : BSTArray<float, BSTArrayHeapAllocator> {
        FloatConstIterator begin() const {
        const float* p = 0;
        if (size != 0) {
            p = static_cast<const float*>(data);
        }
        return FloatConstIterator(p);
    }
    FloatConstIterator end() const {
        const float* p = 0;
        if (size != 0) {
            p = static_cast<const float*>(data) + size;
        }
        return FloatConstIterator(p);
    }
};

class TESNPC : public TESActorBase {
public:
    struct HeadRelatedData {
        TESForm* pHairColor;
        TESForm* pFaceDetails;
        TESForm* pFaceTextureSet;
    };

    TESRace* pRace;
    uint8_t cPad1c0[0x238 - 0x1c0];
    uint8_t cUnk238[8];
    TESForm* pClass;
    HeadRelatedData* pHeadRelatedData;
    uint8_t cPad250[0x268 - 0x250];
    TESRace* pOriginalRace;
    uint8_t cPad270[0x278 - 0x270];
    NiPoint3 kMorphWeight;
    uint8_t cPad284[0x2b0 - 0x284];
    TESForm* pDefaultOutfit;
    TESForm* pSleepOutfit;
    uint8_t cPad2c0[0x2d0 - 0x2c0];
    TESForm** ppHeadParts;
    FloatArray* pFaceMorphs;
    MorphRegionMap* pMorphRegionData;
    uint8_t cNumHeadParts;
    uint8_t cPad2e9;
    uint8_t cTintR;
    uint8_t cTintG;
    uint8_t cTintB;
    uint8_t cTintA;
    uint8_t cPad2ee[0x2f8 - 0x2ee];
    MorphSliderMap* pMorphSliderValues;
    BGSCharacterTint::Entries* pTintEntries;

    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
};

void TESNPC::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    TESActorBase::SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->HasChangeFlag(24)) {
        uint8_t cFemale = cActorBaseFlags & 1;
        apSaveGameBuffer->SaveData(&cFemale);
    }

    if (apSaveGameBuffer->HasChangeFlag(9)) {
        apSaveGameBuffer->SaveData(cUnk238, 8, 0);
    }

    if (apSaveGameBuffer->HasChangeFlag(10)) {
        apSaveGameBuffer->SaveFormID(pClass, 0);
    }

    if (apSaveGameBuffer->HasChangeFlag(25)) {
        apSaveGameBuffer->SaveFormID(pRace, 0);
        apSaveGameBuffer->SaveFormID(pOriginalRace, 0);
    }

    if (apSaveGameBuffer->HasChangeFlag(11)) {
        if (pHeadRelatedData) {
            bool bHas = true;
            apSaveGameBuffer->SaveData(&bHas);
            apSaveGameBuffer->SaveFormID(pHeadRelatedData->pHairColor, 0);
            apSaveGameBuffer->SaveFormID(pHeadRelatedData->pFaceDetails, 0);

            NiColorA kColor;
            kColor.r = static_cast<float>(cTintR) * (1.0f / 255.0f);
            kColor.g = static_cast<float>(cTintG) * (1.0f / 255.0f);
            kColor.b = static_cast<float>(cTintB) * (1.0f / 255.0f);
            kColor.a = static_cast<float>(cTintA) * (1.0f / 255.0f);

            uint32_t uiColor =
                (static_cast<uint8_t>(static_cast<uint32_t>(kColor.b * 255.0f)) |
                (static_cast<uint32_t>(kColor.a * 255.0f) << 8));
            uiColor = (uiColor << 8) | static_cast<uint8_t>(static_cast<uint32_t>(kColor.g * 255.0f));
            uiColor = (uiColor << 8) | static_cast<uint8_t>(static_cast<uint32_t>(kColor.r * 255.0f));
            apSaveGameBuffer->SaveData(&uiColor);

            apSaveGameBuffer->SaveFormID(pHeadRelatedData->pFaceTextureSet, 0);
        } else {
            bool bHas = false;
            apSaveGameBuffer->SaveData(&bHas);
        }

        apSaveGameBuffer->SaveVariableSizedValue(cNumHeadParts);
        for (uint32_t i = 0; i < cNumHeadParts; ++i) {
            apSaveGameBuffer->SaveFormID(ppHeadParts[i], 0);
        }

        bool bHasMorphs = (pMorphSliderValues != 0 && (pMorphSliderValues->uiSize - pMorphSliderValues->uiFreeCount) != 0);
        apSaveGameBuffer->SaveData(&bHasMorphs);
        if (bHasMorphs) {
            uint32_t uiCount = pMorphSliderValues->uiSize - pMorphSliderValues->uiFreeCount;
            apSaveGameBuffer->SaveData(&uiCount);
                        for (MorphSliderMap::iterator kIt = pMorphSliderValues->begin(), kEnd = pMorphSliderValues->end(); kIt != kEnd; ++kIt) {
                uint32_t uiKey = kIt.pCur->uiKey;
                float fVal = kIt.pCur->fVal;
                apSaveGameBuffer->SaveData(&uiKey);
                apSaveGameBuffer->SaveData(&fVal);
            }
        }

        uint32_t uifacialBoneRegionDataCount = pMorphRegionData ? (pMorphRegionData->kTable.uiSize - pMorphRegionData->kTable.uiFreeCount) : 0;
        apSaveGameBuffer->SaveData(&uifacialBoneRegionDataCount);
        if (uifacialBoneRegionDataCount) {
            MorphRegionMap::SaveMorphFunctor kFunc = { &apSaveGameBuffer };
            pMorphRegionData->kTable.BSTScatterTableBase_ForEachImpl_lambda_4623e97c(kFunc);
        }

                BGSCharacterTint::Template::Groups* pGroups = 0;
        if (pTintEntries && pTintEntries->uiSize != 0) {
            TESRace* pCurRace = pRace;
            if (pCurRace) {
                TESRace::FaceRelatedData* pFace = pCurRace->pFaceRelatedData[GetSex()];
                if (pFace) {
                    pGroups = pFace->pTintGroups;
                }
            }
        }
        if (pGroups) {
            pTintEntries->SaveGame(*pGroups, apSaveGameBuffer);
        } else {
            uint32_t uiZero = 0;
            apSaveGameBuffer->SaveData(&uiZero);
        }
    }

    if (apSaveGameBuffer->HasChangeFlag(14)) {
        uint32_t uiTmp = pFaceMorphs ? pFaceMorphs->size : 0;
        uint32_t uiCount = uiTmp;
        apSaveGameBuffer->SaveData(&uiCount);
        if (uiCount) {
                        for (float fVal : *pFaceMorphs) {
                apSaveGameBuffer->SaveData(&fVal);
            }
        }
        apSaveGameBuffer->SaveData(&kMorphWeight);
    }

    if (apSaveGameBuffer->HasChangeFlag(12)) {
        apSaveGameBuffer->SaveFormID(pDefaultOutfit, 0);
    }

    if (apSaveGameBuffer->HasChangeFlag(13)) {
        apSaveGameBuffer->SaveFormID(pSleepOutfit, 0);
    }
}
}   // namespace ns_TESNPC_SaveGame
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1405bcb90  shared/tesforms/character/TESNPC.cpp:4262
namespace ns_TESNPC_SaveSharedPlayerData {
namespace BSStreamer {
class ScrapStreamer {
public:
  char storage[0x10];
  unsigned char *cursor;
  template<class T> void Write(T value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(T); ++i) {
      *cursor = *bytes++;
      ++cursor;
    }
  }
};
class BGSFormStreamer : public ScrapStreamer {
public:
  void WriteForm(const TESForm *apForm);
};
}


struct ScatterTable {
  unsigned indexMask, capacity, freeCount;
  unsigned size() const { return capacity - freeCount; }
};
struct SliderMap {
  void *allocator;
  ScatterTable table;
};

struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned uiSize() const { return size; }
  struct iterator {
    float *ptr;
    explicit iterator(float *p) : ptr(p) {}
    float &operator*() const { return *ptr; }
    bool operator!=(const iterator &other) const { return ptr != other.ptr; }
    iterator &operator++() { ++ptr; return *this; }
  };
  iterator begin() const { float *r = 0; if (size) r = static_cast<float *>(data); return iterator(r); }
  iterator end() const { float *r = 0; if (size) r = static_cast<float *>(data) + size; return iterator(r); }

};

class TESNPC;
class BGSCharacterTint {
public:
  class Template {
  public:
    class Groups;
  };
  class Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    void SaveToBuffer(const Template::Groups &arTemplate, BSStreamer::ScrapStreamer &arStreamer) const;
  };
};

struct FaceRelatedData {
  BGSCharacterTint::Template::Groups *pTintingTemplate;
};
class TESRace {
public:
  char pad[0x698];
  FaceRelatedData *tintTemplates[2];
};

struct HeadRelatedData {
  TESForm *pHairColor;
  TESForm *pFaceTexture;
  TESForm *pHeadTexture;
};

struct SaveClosure { BSStreamer::BGSFormStreamer &streamer; explicit SaveClosure(BSStreamer::BGSFormStreamer &s) : streamer(s) {} };
extern void BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(ScatterTable *, const SaveClosure &);
extern void BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88(ScatterTable *, const SaveClosure &);

class TESActorBase {
public:
  char actorComponents[0x70];
  unsigned actorFlags;
  char pad74[0x1b8 - 0x74];
};
struct ColorF {
  float r, g, b, a;
};
static __forceinline unsigned PackColor(float r, float g, float b, float a) {
  return (((((unsigned)(a * 255.0f) << 8) | (unsigned char)(unsigned)(b * 255.0f)) << 8) | (unsigned char)(unsigned)(g * 255.0f)) << 8 | (unsigned char)(unsigned)(r * 255.0f);
}

class TESNPC : public TESActorBase {
public:
  void SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const;
  SEX GetSex();
  TESRace *pRace;
  char pad1c0[0x238 - 0x1c0];
  unsigned char data[8];
  TESForm *pCl;
  HeadRelatedData *pHeadRelatedData;
  char pad250[0x268 - 0x250];
  TESForm *pOriginalRace;
  char pad270[8];
  NiPoint3 MorphWeight;
  char pad284[0x2b0 - 0x284];
  TESForm *pDefOutfit;
  TESForm *pSleepOutfit;
  char pad2c0[0x2d0 - 0x2c0];
  TESForm **pHeadPartsA;
  FloatArray *pMorphRegionSliderValuesA;
  SliderMap *pFacialBoneRegionSliderValues;
  unsigned char uiNumHeadParts;
  unsigned char ucSoundLevel;
  unsigned char uiBodyTintColorR;
  unsigned char uiBodyTintColorG;
  unsigned char uiBodyTintColorB;
  unsigned char uiBodyTintColorA;
  char pad2ee[2];
  char pad2f0[8];
  SliderMap *pMorphSliderValues;
  BGSCharacterTint::Entries *pTintingData;
};

// src: PC_PDB_2019 0x1405bcb90
void TESNPC::SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const {
  arStreamer.Write(bool(actorFlags & 1));
  if (pHeadRelatedData) {
    arStreamer.Write(true);
    arStreamer.WriteForm(pHeadRelatedData->pHairColor);
    ColorF color = {uiBodyTintColorR * 0.003921569f, uiBodyTintColorG * 0.003921569f,
                    uiBodyTintColorB * 0.003921569f, uiBodyTintColorA * 0.003921569f};
    arStreamer.Write(PackColor(color.r, color.g, color.b, color.a));
    arStreamer.WriteForm(pHeadRelatedData->pHeadTexture);
  } else {
    arStreamer.Write(false);
  }
  arStreamer.Write(uiNumHeadParts);
  for (unsigned i = 0; i < uiNumHeadParts; ++i)
    arStreamer.WriteForm(pHeadPartsA[i]);

  bool hasSliders = pMorphSliderValues && pMorphSliderValues->table.size() != 0;
  arStreamer.Write(hasSliders);
  if (hasSliders) {
    arStreamer.Write(pMorphSliderValues->table.size());
    BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(&pMorphSliderValues->table, SaveClosure(arStreamer));
  }
  unsigned uifacialBoneRegionDataCount = pFacialBoneRegionSliderValues ? pFacialBoneRegionSliderValues->table.size() : 0;
  arStreamer.Write(uifacialBoneRegionDataCount);
  if (uifacialBoneRegionDataCount) {
    BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88(&pFacialBoneRegionSliderValues->table, SaveClosure(arStreamer));
  }
  TESRace *race;
  if (pTintingData && pTintingData->size && (race = pRace)) {
    FaceRelatedData *tint = race->tintTemplates[const_cast<TESNPC *>(this)->GetSex()];
    if (tint && tint->pTintingTemplate) {
      pTintingData->SaveToBuffer(*tint->pTintingTemplate, arStreamer);
      goto afterTint;
    }
  }
  arStreamer.Write(0u);
afterTint:
  unsigned uinumScales = pMorphRegionSliderValuesA ? pMorphRegionSliderValuesA->size : 0;
  arStreamer.Write(uinumScales);
  if (uinumScales)
    for (float scale : *pMorphRegionSliderValuesA)
      arStreamer.Write(scale);
  arStreamer.Write(MorphWeight);
}
}   // namespace ns_TESNPC_SaveSharedPlayerData

// @f4 0x1405bda10  shared/tesforms/character/TESNPC.cpp:4822
namespace ns_TESNPC_FindInFileFast {
class Actor;

bool TESFile_OpenTES(Actor* actor, void* arg1, void* arg2);
bool TESFile_SetOffset(Actor* actor, uint32_t value);
uint32_t TESFile_GetTESForm(Actor* actor);

extern uint8_t formEnumString_45_cFormID;

class Actor
{
public:
    char unk000[0x2a8];
    uint32_t ownerFormID;  // 2A8
};

class Owner
{
public:
    bool IsEligibleActor(Actor* actor);

    char unk000[0x14];
    uint32_t formID;     // 014
    char unk018[0x248];
    uint32_t required;   // 260
};

// src: reasoned name (checks that the actor passes every requirement and belongs to this form)
bool Owner::IsEligibleActor(Actor* apFile)
{
    if (apFile && required && TESFile_OpenTES(apFile, 0, 0) && TESFile_SetOffset(apFile, required) &&
        TESFile_GetTESForm(apFile) == formEnumString_45_cFormID && apFile->ownerFormID == formID)
        return true;
    return false;
}
}   // namespace ns_TESNPC_FindInFileFast

// @f4 0x1405bda90  shared/tesforms/character/TESNPC.cpp:7375
namespace ns_TESNPC_ApplyChangesToTemplatedNPCs {
uint64_t TESDataHandler_ForEachFormOfType_lambda_3e80dd2d(uint64_t, uint32_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;

uint64_t TESNPC_ApplyChangesToTemplatedNPCs(uint64_t self)
{
    uint64_t outputValue1;
    outputValue1 = self;
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    const uint64_t callResult1 = TESDataHandler_ForEachFormOfType_lambda_3e80dd2d(value2, NPC__ID, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_TESNPC_ApplyChangesToTemplatedNPCs

// @f4 0x1405bdac0  shared/tesforms/character/TESNPC.cpp:869
namespace ns_TESNPC_ComputePackage {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};


// src: PC_PDB_2019 (BGSListForm, 72 bytes: ArrayOfForms at 0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> ArrayOfForms;
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC
{
public:
    TESPackage* ComputePackage(Actor* apActor, BGSListForm* apFormList);
};

// Finds the first package in a list that qualifies as the actor's current package.
struct FindCurrentPackageFunctor
{
    Actor* pActor;
    TESPackage* pPackage;

    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        TESPackage* pCurrent = static_cast<TESPackage*>(apForm);
        if (pCurrent && pCurrent->QualifyAsCurrentPackage(pActor))
        {
            pPackage = pCurrent;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1405bdac0
TESPackage* TESNPC::ComputePackage(Actor* apActor, BGSListForm* apFormList)
{
    TESPackage* pPackage = 0;
    if (apFormList)
    {
        FindCurrentPackageFunctor kFunctor = { apActor, 0 };
        apFormList->ArrayOfForms.ForEach(kFunctor);
        pPackage = kFunctor.pPackage;
    }
    return pPackage;
}
}   // namespace ns_TESNPC_ComputePackage

// @f4 0x1405bdb50  shared/tesforms/character/TESNPC.cpp:6100
namespace ns_TESNPC_FreeTintingData {
// src: PC_PDB_2019 0x1405bdb50 (declaration types; members are read and written at byte offsets)

extern uint8_t BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(uint8_t*);
int32_t TESActorBase_GetSex(uint8_t*);
uint8_t TESFile_GetCompileIndex(uint8_t*);
uint8_t* TESForm_GetFile(uint8_t*, int32_t);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void BGSCharacterTint_Entries_MakeContiguous(uint8_t*, uint8_t*);
void BGSCharacterTint_Entries_Clear(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSTArrayBase_ctor(uint8_t*);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_ctor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void TESNPC_FreeTintingData(uint8_t* self, bool abOnlyIfUnused)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint8_t* v8;
    uint64_t v9;
    uint64_t v10;
    uint8_t* v11;
    uint64_t v12;
    uint8_t* v13;
    uint64_t v14;
    uint8_t* v15;
    uint64_t v16;
    uint64_t v17;
    uint8_t* v18;
    uint8_t* allocate;
    uint64_t t1;
    int32_t sex;
    uint8_t* file;
    uint8_t compileIndex;
    bool dLCMasterOrCCFile;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    if (((uint8_t)((uint8_t)(((fields::TESNPC *)self)->iFormFlags >> (uint8_t)0xe) & (uint8_t)0x1) != (uint8_t)0x0)) {
        if ((*(uint64_t *)&((fields::TESNPC *)self)->pTintingData != (uint64_t)0)) {
            BGSCharacterTint_Entries_Clear((uint8_t*)*(uint64_t *)&((fields::TESNPC *)self)->pTintingData);
            v1 = (uint8_t*)(uint32_t)(uint8_t)abOnlyIfUnused;
        } else {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x18), 0, false);
            if (((uint64_t)allocate != (uint64_t)0)) {
                BSTArrayHeapAllocator_ctor(allocate);
                BSTArrayBase_ctor((allocate + 0x10));
                if ((*(uint64_t*)(allocate) != (uint64_t)0)) {
                    *(uint32_t*)(allocate + 0x10) = 0;
                }
                *(uint32_t*)(allocate + 0x10) = 0;
                v0 = allocate;
            } else {
                v0 = 0;
            }
            *(uint64_t *)&((fields::TESNPC *)self)->pTintingData = (uint64_t)v0;
            v1 = v0;
        }
        t1 = *(uint64_t *)&((fields::TESNPC *)self)->pFormRace;
        if ((t1 != (uint64_t)0)) {
            sex = TESActorBase_GetSex(self);
            if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)sex * 8) + 0x698) != (uint64_t)0)) {
                v2 = *(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)sex * 8) + 0x698);
                v3 = *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)sex * 8) + 0x698));
            } else {
                v2 = (uint64_t)0;
                v3 = 0;
            }
            v4 = t1;
            v5 = v3;
        } else {
            v4 = (uint64_t)0;
            v5 = 0;
        }
        BGSCharacterTint_Entries_MakeContiguous((uint8_t*)*(uint64_t *)&((fields::TESNPC *)self)->pTintingData, (uint8_t*)v5);
        return;
    } else {
        file = TESForm_GetFile(self, (int32_t)((uint32_t)abOnlyIfUnused | 0xffffffffu));
        if (((uint8_t)(uint8_t)abOnlyIfUnused != (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)(*(uint32_t *)&((fields::TESNPC *)self)->actorData_iActorBaseFlags >> (uint8_t)0x2) & (uint8_t)0x1) == (uint8_t)0x0)) {
                if ((BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str != (uint8_t)0x0)) {
                    compileIndex = TESFile_GetCompileIndex(file);
                    if ((compileIndex != (uint8_t)0x0)) {
                        dLCMasterOrCCFile = BSGameDataSystemUtility_IsDLCMasterOrCCFile((file + 0x70));
                        if (((uint8_t)dLCMasterOrCCFile != (uint8_t)0x0)) {
                            t6 = *(uint64_t *)&((fields::TESNPC *)self)->pTintingData;
                            if ((t6 != (uint64_t)0)) {
                                BGSCharacterTint_Entries_Clear((uint8_t*)t6);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t6) != (uint64_t)0)) {
                                    BSTArrayHeapAllocator_Deallocate((uint8_t*)t6);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x10) = 0;
                                }
                                BSTArrayBase_dtor((uint8_t*)(t6 + (uint64_t)0x10));
                                BSTArrayHeapAllocator_dtor((uint8_t*)t6);
                                if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                                }
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t6, false);
                                v6 = t6;
                            } else {
                                v6 = (uint64_t)0;
                            }
                            *(uint64_t *)&((fields::TESNPC *)self)->pTintingData = (uint64_t)0;
                            v7 = v6;
                            v8 = 0;
                        } else {
                            v7 = (uint64_t)(uint32_t)(uint8_t)abOnlyIfUnused;
                            v8 = file;
                        }
                        v10 = v7;
                        v11 = v8;
                    } else {
                        t7 = *(uint64_t *)&((fields::TESNPC *)self)->pTintingData;
                        if ((t7 != (uint64_t)0)) {
                            BGSCharacterTint_Entries_Clear((uint8_t*)t7);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t7) != (uint64_t)0)) {
                                BSTArrayHeapAllocator_Deallocate((uint8_t*)t7);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t7 + 0x10) = 0;
                            }
                            BSTArrayBase_dtor((uint8_t*)(t7 + (uint64_t)0x10));
                            BSTArrayHeapAllocator_dtor((uint8_t*)t7);
                            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t7, false);
                            v9 = t7;
                        } else {
                            v9 = (uint64_t)0;
                        }
                        *(uint64_t *)&((fields::TESNPC *)self)->pTintingData = (uint64_t)0;
                        v10 = v9;
                        v11 = 0;
                    }
                    v12 = v10;
                    v13 = v11;
                } else {
                    v12 = (uint64_t)(uint32_t)(uint8_t)abOnlyIfUnused;
                    v13 = file;
                }
                v14 = v12;
                v15 = v13;
            } else {
                v14 = (uint64_t)(uint32_t)(uint8_t)abOnlyIfUnused;
                v15 = file;
            }
            v17 = v14;
            v18 = v15;
        } else {
            t8 = *(uint64_t *)&((fields::TESNPC *)self)->pTintingData;
            if ((t8 != (uint64_t)0)) {
                BGSCharacterTint_Entries_Clear((uint8_t*)t8);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t8) != (uint64_t)0)) {
                    BSTArrayHeapAllocator_Deallocate((uint8_t*)t8);
                    *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x10) = 0;
                }
                BSTArrayBase_dtor((uint8_t*)(t8 + (uint64_t)0x10));
                BSTArrayHeapAllocator_dtor((uint8_t*)t8);
                if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t8, false);
                v16 = t8;
            } else {
                v16 = (uint64_t)0;
            }
            *(uint64_t *)&((fields::TESNPC *)self)->pTintingData = (uint64_t)0;
            v17 = v16;
            v18 = 0;
        }
        return;
    }
}
}   // namespace ns_TESNPC_FreeTintingData

// @f4 0x1405bdd00  shared/tesforms/character/TESNPC.cpp:6125
namespace ns_TESNPC_SetTintingData {
class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_ctor(void* allocator) throw();   // the heap allocator's constructor
void BSTArrayBase_ctor(uint32_t* size) throw();    // the array base's constructor

// A list built for a reference (0x18 bytes).
struct Entries {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    __forceinline Entries()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base.size);
        if (allocator.data) {
            base.size = 0;
        }
        base.size = 0;
    }
};

// What a kind's holder holds first.
struct FaceRelatedData {
    void* pTintingTemplate;   // 00
};

// The owner of the holders: one per kind at +0x698.
struct TESRace {
    char unk000[0x698];        // 000
    FaceRelatedData* holders[1];    // 698
};

// The reference: its owner at +0x1B8 and its list at +0x300.
struct TESNPC {
    char unk000[0x1B8];        // 000
    TESRace* pFormRace;          // 1B8
    char unk1C0[0x140];        // 1C0
    Entries* pTintingData;            // 300
    void SetTintingData(uint16_t unk1, float unk2, uint32_t unk3);
};

int32_t TESActorBase_GetSex(TESNPC* reference);                                     // the reference's kind
void BGSCharacterTint_Entries_SetEntryData(Entries* list, void* source, uint16_t unk1, float unk2, uint32_t unk3);  // fills the list
void BGSCharacterTint_Entries_scalar_deleting_dtor(Entries* list, uint32_t flags);                                  // deletes the list

// src: reasoned name (rebuilds a reference's list; the real name is not known yet).
// When the owner has a holder for the reference's kind: makes the reference's list on first use, fills it from the
// holder's first entry, and deletes it again when it stays empty.
void TESNPC::SetTintingData(uint16_t ausID, float afValue, uint32_t auiColor)
{
    TESRace* owner = pFormRace;
    if (!owner) {
        return;
    }
    FaceRelatedData* holder = owner->holders[TESActorBase_GetSex(this)];
    if (!holder) {
        return;
    }
    void* first = holder->pTintingTemplate;
    if (!first) {
        return;
    }
    if (!pTintingData) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Entries), 0, false);
        pTintingData = memory ? new (memory) Entries : NULL;
    }
    if (pTintingData) {
        BGSCharacterTint_Entries_SetEntryData(pTintingData, first, ausID, afValue, auiColor);
    }
    if (pTintingData && !pTintingData->base.size) {
        BGSCharacterTint_Entries_scalar_deleting_dtor(pTintingData, 1);
        pTintingData = NULL;
    }
}
}   // namespace ns_TESNPC_SetTintingData

// @f4 0x1405bde40  shared/tesforms/character/TESNPC.cpp:6094
namespace ns_TESNPC_GetTintingTemplate {
extern "C" int32_t TESActorBase_GetSex(void* self);

class TESRace;
struct TESNPC {
    uint8_t unk000[0x1b8];
    TESRace* pFormRace;
};

extern "C" void* TESNPC_GetTintingTemplate(TESNPC* self)
{
    void* obj = self->pFormRace;
    if (obj != nullptr) {
        int32_t sex = TESActorBase_GetSex(self);
        void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + static_cast<int64_t>(sex) * 8 + 0x698);
        void* result = *slot;
        if (result != nullptr) {
            return *reinterpret_cast<void**>(result);
        }
    }
    return nullptr;
}
}   // namespace ns_TESNPC_GetTintingTemplate

// @f4 0x1405bde80  shared/tesforms/character/TESNPC.cpp:7395
namespace ns_TESNPC_CopyMorphSlidersFrom {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_deadbeef_uint_float[];

extern "C" {
    void MemoryManager_UpdateInitState(void* apBuffer, uint32_t* apFence);
    void* MemoryManager_Allocate(void* apThis, uint64_t aSize, uint32_t aAlign, bool abAligned);
    void MemoryManager_Deallocate(void* apThis, void* apMemory, bool abAligned);
    void BSTScatterTableBase_dtor_uint_float(void* apTable);
    void BSTHashMapBase_CopyTo_float(void* apSource, void* apDest);
}

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

struct Map
{
    char pad0[0xc];
    volatile uint32_t size;
    uint32_t capacity;
    uint32_t f14;
    void* f18;
    char pad20[0x10];
    void* f28;

    Map(void* apInit)
    {
        *(uint64_t*)((char*)this + 0xc) = 0;
        *(uint32_t*)((char*)this + 0x14) = 0;
        *(void**)((char*)this + 0x18) = apInit;
        *(uint64_t*)((char*)this + 0x28) = 0;
    }
};

struct TESNPC
{
    char pad[0x2f8];
    Map* pMorphSliderValues;
};

// src: PC_PDB_2019 0x1405bde80
void CopyMorphSlidersFrom(TESNPC* apThis, const Map* arCopyFrom)
{
    if (arCopyFrom->size != arCopyFrom->capacity)
    {
        void* zero = 0;
        if (!apThis->pMorphSliderValues)
        {
            MemoryManager& mgr = MemoryManager::GetSingleton();
            void* memory = MemoryManager_Allocate(&mgr, 0x30, 0, false);
            Map* map = memory ? new (memory) Map(BSTScatterTableKernel_deadbeef_uint_float) : (Map*)zero;
            apThis->pMorphSliderValues = map;
        }
        BSTHashMapBase_CopyTo_float((void*)arCopyFrom, apThis->pMorphSliderValues);
        return;
    }
    Map* old = apThis->pMorphSliderValues;
    if (old)
    {
        BSTScatterTableBase_dtor_uint_float((char*)old + 8);
        MemoryManager::GetSingleton();
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
        apThis->pMorphSliderValues = 0;
    }
}
}   // namespace ns_TESNPC_CopyMorphSlidersFrom

// @f4 0x1405bdf80  shared/tesforms/character/TESNPC.cpp:7003
namespace ns_TESNPC_InitMorphRegionDefinitions {
enum class SkinRegion : uint32_t {
    Head = 0,
    Chest = 1,
    Arm = 2,
    Abdomen = 3,
    LowerBody = 4
};

struct BSFixedString {
    const char* pData;
};

struct SkinRegionEntry {
    BSFixedString name;
    SkinRegion region;
    SkinRegionEntry* next;
};

struct SkinRegionMap {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const SkinRegionEntry* chainEnd;
    size_t allocatorState;
    SkinRegionEntry* entries;
};

struct SkinNodeKeyPolicy {};

extern SkinRegionMap MorphRegionMap_at_8;

BSFixedString* BSFixedString_ctor_char(BSFixedString* name, const char* text);
void BSFixedString_dtor(BSFixedString* name);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* text, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESNPC(SkinRegionMap* lookup, SkinRegionEntry* entries, uint32_t hash,
                   const BSFixedString& name, const SkinRegion& region, const SkinNodeKeyPolicy& policy);
void BSTScatterTableBase_Rehash_BODY_MORPH_REGION(SkinRegionMap* lookup);

void TESNPC_InitMorphRegionDefinitions()
{
    BSFixedString name;

    {
        const SkinRegion region = SkinRegion::Head;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Head_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Face_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Neck1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Neck_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "chest_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Chest_Rear_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Chest_Upper_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Neck_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Spine2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "UpperBelly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Spine2_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Spine1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Belly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Spine1_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "RLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        BSFixedString detailName;
        const BSFixedString* key = BSFixedString_ctor_char(&detailName, "RLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "Pelvis_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        BSFixedString detailName;
        const BSFixedString* key = BSFixedString_ctor_char(&detailName, "RButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const BSFixedString* key = BSFixedString_ctor_char(&name, "LButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        BSFixedString detailName;
        const BSFixedString* key = BSFixedString_ctor_char(&detailName, "Pelvis_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->pData, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&detailName);
    }
}
}   // namespace ns_TESNPC_InitMorphRegionDefinitions

// @f4 0x1405bfdb0  shared/tesforms/character/TESNPC.cpp:7062
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESNPC_GetBodyMorphRegionValue_BSFixedString {
// TESNPC::GetBodyMorphRegionValue (0x1405bfdb0): the NPC's slider value for a named body morph region.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    __forceinline entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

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
    template <class> friend class BSTScatterTableKernel;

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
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

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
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

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// The body regions a morph slider can shape; kCount marks an unknown bone.
enum BODY_MORPH_REGION
{
    kCount = 5
};

class TESNPC
{
public:
    float GetBodyMorphRegionValue(const BSFixedString& arcBoneName) const;

    static void InitMorphRegionDefinitions();

    char cPad000[0x2d8];
    BSTArray<float, BSTArrayHeapAllocator>* pMorphRegionSliderValuesA;   // 2d8
};

// the bone names of the body morph regions
extern BSTHashMap<BSFixedString, BODY_MORPH_REGION> MorphRegionMap;

// src: PC_PDB_2019 0x1405bfdb0
float TESNPC::GetBodyMorphRegionValue(const BSFixedString& arcBoneName) const
{
    const BSFixedString* const& rpBoneName = &arcBoneName;
    if (!MorphRegionMap.QSize())
        InitMorphRegionDefinitions();
    float fValue = 0.0f;
    BSTHashMap<BSFixedString, BODY_MORPH_REGION>::entry_type* pEntry = MorphRegionMap.GetEntry(*rpBoneName);
    if (pEntry)
    {
        BODY_MORPH_REGION eRegion = pEntry->kValue;
        if (eRegion != kCount && pMorphRegionSliderValuesA)
            fValue = (*pMorphRegionSliderValuesA)[eRegion];
    }
    return fValue;
}
}   // namespace ns_TESNPC_GetBodyMorphRegionValue_BSFixedString
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405bfe90  shared/tesforms/character/TESNPC.cpp:7077
namespace ns_TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph {
struct TESNPC {
    uint8_t unk00[0x2d8];
    float** pMorphRegionSliderValuesA;
};

extern "C" float TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph(const TESNPC* self, uint32_t aeRegion)
{
    if (self->pMorphRegionSliderValuesA != nullptr)
    {
        if (aeRegion != BGSCharacterMorph::BMR_COUNT)
        {
            float* array = self->pMorphRegionSliderValuesA[0];
            return array[aeRegion];
        }
    }

    return 0.0f;
}
}   // namespace ns_TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph

// @f4 0x1405c00e0  shared/tesforms/character/TESNPC.cpp:2713
namespace ns_TESNPC_FreeDefaultNPC {
struct TESNPC {
    virtual void unk00(int flags) = 0;
};

extern TESNPC* TESNPC_pDefaultNPC;

void TESNPC_FreeDefaultNPC()
{
    if (TESNPC_pDefaultNPC != 0) {
        TESNPC_pDefaultNPC->unk00(1);
        TESNPC_pDefaultNPC = 0;
    }
}
}   // namespace ns_TESNPC_FreeDefaultNPC

// @f4 0x1405c0110  shared/tesforms/character/TESNPC.cpp:6209
namespace ns_TESNPC_QUsingAlternateHeadPartList {
class TESNPC;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Key, class Value> class BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* terminator;
    void* allocator;
    Entry* entries;

public:
    const Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

class TESActorBase {
protected:
    virtual ~TESActorBase();
    unsigned char opaqueFormData[0xc];
    uint32_t formID;
    unsigned char opaqueActorData[0x198];
};

class TESRaceForm {
protected:
    virtual ~TESRaceForm();
    TESRace* pRace;
};

class TESNPC : public TESActorBase, public TESRaceForm {
    unsigned char opaqueNPCData[0xa8];
    TESRace* pOriginalRace;

public:
    bool QUsingAlternateHeadPartList() const;
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor {
    unsigned char opaquePlayerData[0xd10];

public:
    TESRace* pCharacterGenRace;
};

extern PlayerCharacter* pPlayer_2;
extern BSTDefaultScatterTable<const TESNPC*, BSTArray<BGSHeadPart*>*> TESNPC_AlternateHeadPartListMap_at_8;

// src: PC_PDB_2019 0x1405c0110
bool TESNPC::QUsingAlternateHeadPartList() const
{
    if (formID == 7 && pPlayer_2) {
        BSTArray<BGSHeadPart*>* headParts = 0;
        TESNPC_AlternateHeadPartListMap_at_8.GetAt(pPlayer_2->GetNPC(), headParts);
        const TESRace* race = pPlayer_2->pCharacterGenRace;
        return race && race != pRace && headParts;
    }
    return pOriginalRace && pOriginalRace != pRace;
}
}   // namespace ns_TESNPC_QUsingAlternateHeadPartList

// @f4 0x1405c0230  shared/tesforms/character/TESNPC.cpp:6226
namespace ns_TESNPC_GetAlternateHeadPartList {
class TESNPC;
struct Target {
    void* first;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t active;
};

struct Entry {
    void* key;
    Target* value;
    Entry* next;
};

extern Entry* TESNPC_AlternateHeadPartListMap_pTable;
extern uint32_t TESNPC_AlternateHeadPartListMap_uiSize;
extern Entry* TESNPC_AlternateHeadPartListMap_pTerminator;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, void* key, uint32_t seed);

void* TESNPC_GetAlternateHeadPartList(void* key)
{
    void* result = 0;
    if (key) {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* table = TESNPC_AlternateHeadPartListMap_pTable;
        if (table) {
            Entry* e = table + ((TESNPC_AlternateHeadPartListMap_uiSize - 1) & (uint64_t)hash);
            if (e && e->next) {
                Entry* sentinel = TESNPC_AlternateHeadPartListMap_pTerminator;
                Entry* found = 0;
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
                Target* t = 0;
                if (found) t = found->value;
                {
                    if (t && t->active)
                        result = t->first;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetAlternateHeadPartList

// @f4 0x1405c02e0  shared/tesforms/character/TESNPC.cpp:6242
namespace ns_TESNPC_GetAlternateHeadPartListSize {
class TESNPC;
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct FormInfo
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t id;     // 10
};

struct MapEntry
{
	void*     key;    // 00
	FormInfo* value;  // 08
	MapEntry* next;   // 10
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct FormInfoMap
{
	MapIterator find(void* a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(void* a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint64_t  unk00;     // 00
	uint32_t  unk08;     // 08
	uint32_t  capacity;  // 0C
	uint32_t  unk10;     // 10
	uint32_t  unk14;     // 14
	MapEntry* sentinel;  // 18
	uint64_t  unk20;     // 20
	MapEntry* entries;   // 28
};

extern FormInfoMap TESNPC_AlternateHeadPartListMap;  // the global info map

// src: reasoned - id registered for a_key in the global map, or 0.
uint32_t TESNPC_GetAlternateHeadPartListSize(void* apNPC)
{
	uint32_t result = 0;
	if (apNPC) {
		MapIterator it = TESNPC_AlternateHeadPartListMap.find(apNPC);
		if (it.entry && it.entry->value)
			result = it.entry->value->id;
	}
	return result;
}
}   // namespace ns_TESNPC_GetAlternateHeadPartListSize

// @f4 0x1405c0690  shared/tesforms/character/TESNPC.cpp:2513
namespace ns_TESNPC_ClearThreadLocalStorage {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* NPCAutoCalc_pThreadLocalStorage;

struct Node {
    Node* next;
};

extern "C" void TESNPC_ClearThreadLocalStorage()
{
    Node* node = static_cast<Node*>(NPCAutoCalc_pThreadLocalStorage);
    if (node != nullptr) {
        do {
            Node* cur = node;
            node = node->next;
            NPCAutoCalc_pThreadLocalStorage = node;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
            node = static_cast<Node*>(NPCAutoCalc_pThreadLocalStorage);
        } while (node != nullptr);
    }
}
}   // namespace ns_TESNPC_ClearThreadLocalStorage

// @f4 0x1405c0700  shared/tesforms/character/TESNPC.cpp:5087
// src: PC_PDB_2019 0x1405c0700 (declaration types; members are read and written at byte offsets)

void NiNode_ForEachChild_lambda_eff6b177(uint8_t*, uint8_t*);
void NiAVObject_Update(uint8_t*, uint8_t*);

void TESNPC_BakeChargenMorphs(uint8_t* self, uint8_t* apDestFaceNode, uint64_t apSrcFaceNode, uint64_t apBoneScaleMap)
{
    uint8_t* a2_in = (uint8_t*)apSrcFaceNode;
    uint8_t* a3_in = (uint8_t*)apBoneScaleMap;
    uint64_t l48[3];
    uint64_t l30[5];
    if (((uint64_t)apDestFaceNode != (uint64_t)0)) {
        apBoneScaleMap = (uint64_t)a3_in;
        apSrcFaceNode = (uint64_t)a2_in;
        *(uint64_t*)((uint8_t*)l30 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l30 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l30 + 0x18) = 0;
        *(float*)(l30) = 0.0f;
        NiAVObject_Update(apDestFaceNode, ((uint8_t*)l30));
        NiAVObject_Update((uint8_t*)apSrcFaceNode, ((uint8_t*)l30));
        *(uint64_t*)(l48) = (uint64_t)(uint8_t*)&apSrcFaceNode;
        *(uint64_t*)((uint8_t*)l48 + 0x10) = (uint64_t)(uint8_t*)&apBoneScaleMap;
        *(uint64_t*)((uint8_t*)l48 + 0x8) = (uint64_t)self;
        NiNode_ForEachChild_lambda_eff6b177(apDestFaceNode, ((uint8_t*)l48));
        return;
    } else {
        return;
    }
}

// @f4 0x1405c07a0  shared/tesforms/character/TESNPC.cpp:3695
namespace ns_TESNPC_SetCombatStyle {
class TESCombatStyle;
struct TESNPC {
    char m_pad_0x0[0x258];
    void* pCombatStyle;
};

void TESNPC_SetCombatStyle(TESNPC* self, TESCombatStyle* apCombatStyle) { self->pCombatStyle = apCombatStyle; }
}   // namespace ns_TESNPC_SetCombatStyle

// @f4 0x1405c07b0  shared/tesforms/character/TESNPC.cpp:2697
namespace ns_TESNPC_GetDefaultNPC {
struct TESActorBase {
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(int);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __int64 TESNPC_pDefaultNPC;
__int64 TESDataHandler_GetFormOfTypeAtIndex(__int64, unsigned char, int);
void TESForm_SetTemporary(__int64);
__int64 TESNPC_ctor(__int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESNPC_GetDefaultNPC(void)
{
    __int64 value;
    __int64 value2;
    __int64 formOfTypeAtIndex;
    __int64 ptr;
    __int64 result = TESNPC_pDefaultNPC;
    if (result == 0) {
        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
        }
        value = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, 776, 0, 0);
        if (value != 0) {
            value = TESNPC_ctor(value);
        }
        value2 = value;
        TESNPC_pDefaultNPC = value;
        TESForm_SetTemporary(value2);
        *(__int64*)(TESNPC_pDefaultNPC + 0x1b8) = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 17, 0);
        formOfTypeAtIndex = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 13, 0);
        ptr = TESNPC_pDefaultNPC;
        *(__int64*)(ptr + 0x240) = formOfTypeAtIndex;
        ((TESActorBase*)ptr)->AddChange(1024);
        result = TESNPC_pDefaultNPC;
    }
    return result;
}
}   // namespace ns_TESNPC_GetDefaultNPC

// @f4 0x1405c0950  shared/tesforms/character/TESNPC.cpp:5380
namespace ns_TESNPC_IntegrityCheckForPackFormLists {
class TESNPC;
extern "C" void* TESForm_GetFile(void* self, int32_t id);
extern "C" void* TESForm_AddCompileIndex(void* out, void* arg);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

extern "C" void TESNPC_IntegrityCheckForPackFormLists(TESNPC* self, void** out, void* apListName)
{
    if (*out == nullptr || apListName == nullptr) {
        return;
    }
    uint32_t id = *reinterpret_cast<uint32_t*>(out);
    int32_t local = static_cast<int32_t>(id);
    void* a = TESForm_GetFile(self, -1);
    TESForm_AddCompileIndex(&local, a);
    void* result = TESForm_GetFormByNumericID(static_cast<uint32_t>(local));
    if (result != nullptr && *(static_cast<uint8_t*>(result) + 0x1A) == 0x5E) {
        *out = result;
        return;
    }
    *out = nullptr;
}
}   // namespace ns_TESNPC_IntegrityCheckForPackFormLists

// @f4 0x1405c0ef0  shared/tesforms/character/TESNPC.cpp:5173
namespace ns_TESNPC_SetSoundCreature {
struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;
};

struct TESNPC {
    uint8_t unk00[0x68];
    void* unk68;
    uint32_t actorData_iActorBaseFlags;
    uint8_t unk74[0x21c];
    ItemArray* pSoundCreature;
    void SetSoundCreature(ItemArray* newArray);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void TESActorBaseData_SetFlagBit(void* target, uint32_t size, uint32_t count, bool flag);

void TESNPC::SetSoundCreature(ItemArray* apCreature)
{
    uint32_t flags = actorData_iActorBaseFlags;
    if (((uint8_t)(flags >> 8) & 1) != 0) {
        ItemArray* array = pSoundCreature;
        if (array) {
            if (array->data) {
                array->Deallocate();
                array->items.size = 0;
            }
            BSTArrayBase_dtor(&array->items);
            BSTArrayHeapAllocator_dtor(array);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(array, false);
        }
        TESActorBaseData_SetFlagBit(&unk68, 0x100, 0, true);
        pSoundCreature = apCreature;
        return;
    }
    pSoundCreature = apCreature;
}
}   // namespace ns_TESNPC_SetSoundCreature

// @f4 0x1405c10b0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TESNPC_lambda_aca36f50_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESNPC_lambda_aca36f50_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_aca36f50_operator_call

// @f4 0x1405c10e0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESNPC_lambda_aca36f50_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1405c1160  game/ai/AIProcess.h:1380
namespace ns_TESNPC_lambda_abcb7d41_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESNPC_lambda_abcb7d41_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_abcb7d41_operator_call

// @f4 0x1405c1190  game/ai/AIProcess.h:1395
namespace ns_TESNPC_lambda_98d7f784_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESNPC_lambda_98d7f784_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_98d7f784_operator_call

// @f4 0x1405c11b0  shared/tesforms/character/tesnpcbridge.cxx:34
namespace ns_ModKeywords_TESNPC {
void BGSKeywordForm_ModKeywords();

void ModKeywords_TESNPC(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace ns_ModKeywords_TESNPC

// @f4 0x1405c11c0  shared/tesforms/character/tesnpcbridge.cxx:44
namespace ns_ModForcedInventory {
// The constructors, destructors and InitialReserve of the BSTArray parts are not declared in BSTArray.h yet; they are
// called by placeholder with the address of the part.
void BSTArrayBase_ctor(void* apArray);                       // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(void* apArray);                       // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
bool BSTArrayBase_InitialReserve(void* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity,
                   uint32_t auiItemSize);  // BSTArrayBase::InitialReserve

void MemoryManager_UpdateInitState(char* buffer, uint32_t* fence); // MemoryManager::UpdateInitState

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), data(nullptr), capacity(0) {}

    void Deallocate();

    ScrapHeap* pHeap;
    void* data;
    uint32_t capacity;
};

inline void ConstructAllocator(BSTArrayHeapAllocator* apAllocator) {
    BSTArrayHeapAllocator_ctor(apAllocator);
}
inline void ConstructAllocator(BSScrapArrayAllocator*) {
}
inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator) {
    BSTArrayHeapAllocator_dtor(apAllocator);
}
inline void DestroyAllocator(BSScrapArrayAllocator*) {
}

struct CALCED_OBJECT;

template <class T>
inline void DestroyArrayItem(T& item) {
    item.~T();
}

inline void DestroyArrayItem(CALCED_OBJECT& item);


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Initialize() {
        ConstructAllocator(this);
        BSTArrayBase_ctor(&size);
    }
    void Destroy() {
        Clear();
        BSTArrayBase_dtor(&size);
        DestroyAllocator(this);
    }

    BSTArrayIterator<T> begin() {
        T* items = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(size == 0 ? nullptr : items);
    }

    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }

    void Clear() {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                DestroyArrayItem(items[i]);
            }
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem);

    uint32_t Add(T&& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != static_cast<uint32_t>(-1)) {
            new (&static_cast<T*>(this->data)[index]) T(arItem);
        }
        return index;
    }
};

// A BSTArray that allocates from the thread's scrap heap.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiInitialCapacity) {
        this->Initialize();
        BSTArrayBase_InitialReserve(&this->size, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialCapacity, sizeof(T));
    }
};

template <class T, class Allocator, class Key>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const Key& arItem);

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;

    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t ucFormType;
};


namespace BGSMod {
namespace Template {

class Item;

class Items : public BaseFormComponent {
public:
    BSTArray<Item*, BSTArrayHeapAllocator> items;
};

} // namespace Template
} // namespace BGSMod


class TESObject : public TESForm {};

class TESBoundObject : public TESObject {
public:
    struct BOUND_POINT {
        int16_t x;
        int16_t y;
        int16_t z;
    };

    struct BOUND_DATA {
        BOUND_POINT minimum;
        BOUND_POINT maximum;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject size");

class TESGlobal;
struct INSTANCE_FILTER;

// src: reasoned from the ownership and condition data on leveled entries.
class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm* owner;
    union {
        TESGlobal* global;
        int32_t requiredRank;
    } ownershipCondition;
    float healthMultiplier;
    const char* displayName;
};

// One object a leveled list resolved to.
struct CALCED_OBJECT {
    TESBoundObject* pForm;
    int32_t count;
    uint16_t level;
    const INSTANCE_FILTER* filter;
    ContainerItemExtra itemExtra;
    BSScrapArray<TESForm*> forms;
};

static_assert(sizeof(CALCED_OBJECT) == 88, "CALCED_OBJECT size");

inline void DestroyArrayItem(CALCED_OBJECT& item) {
    item.forms.Destroy();
    item.itemExtra.~ContainerItemExtra();
}

enum LeveledListAllBelowForce {
    LEVELED_LIST_ALL_BELOW_FORCE_NONE
};

class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abUseFilters,
                                  INSTANCE_FILTER* apFilter, const char* apOverrideName);

    virtual ~TESLeveledList();
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};


class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t uiRefCount;
};

class TESNPC {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        BSTArray<TESBoundObject*, BSTArrayHeapAllocator>* pForcedInventory;
    };
};

namespace BGSMod {
namespace Property {

enum OP {
    OP_SET,
    OP_REM,
    OP_ADD
};

class Mod {
public:
    union DATATYPE {
        TESForm* pForm;
    };

    DATATYPE Data;
    uint32_t uiTarget : 11;
    uint32_t eOp : 2;
    uint32_t eType : 3;
    int16_t sStep;
};

}  // namespace Property
}  // namespace BGSMod

enum {
    FORM_TYPE_LVLI = 0x38
};

namespace {

// src: PC_PDB_2019 0x1405c11c0
void ModForcedInventory(TESNPC::InstanceData& arData, const BGSMod::Property::Mod& arMod, const TESBoundObject*,
                        unsigned char) {
    TESForm* form = arMod.Data.pForm;
    if (form && form->IsBoundObject()) {
        TESBoundObject* pobject = static_cast<TESBoundObject*>(form);
        if (!arData.pForcedInventory && arMod.eOp != BGSMod::Property::OP_REM) {
            typedef BSTArray<TESBoundObject*, BSTArrayHeapAllocator> InventoryArray;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            auto* manager = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
            void* memory = manager->Allocate(sizeof(InventoryArray), 0, false);
            InventoryArray* inventory;
            if (memory) {
                inventory = new (memory) InventoryArray;
                inventory->Initialize();
            } else {
                inventory = nullptr;
            }
            arData.pForcedInventory = inventory;
        }
        if (arData.pForcedInventory) {
            switch (static_cast<int>(arMod.eOp)) {
            case BGSMod::Property::OP_REM:
                RemoveFirstEqual(*arData.pForcedInventory, pobject);
                break;
            case BGSMod::Property::OP_SET:
                arData.pForcedInventory->Clear();
                // A replacement clears the inventory before adding its new entries.
            case BGSMod::Property::OP_ADD:
                if (form->ucFormType == FORM_TYPE_LVLI) {
                    BSScrapArray<CALCED_OBJECT> calcobjA(16);
                    const uint16_t level = pPlayer_2->GetLevel();
                    static_cast<TESLevItem*>(form)->CalculateCurrentFormList(
                        level, 1, calcobjA, LEVELED_LIST_ALL_BELOW_FORCE_NONE, true, nullptr, nullptr);
                    for (const auto& calced : calcobjA) {
                        arData.pForcedInventory->Add(calced.pForm);
                    }
                    calcobjA.Destroy();
                } else {
                    arData.pForcedInventory->Add(static_cast<TESBoundObject*>(form));
                }
                break;
            }
            if (arData.pForcedInventory->size == 0) {
                auto* inventory = arData.pForcedInventory;
                if (inventory) {
                    inventory->Clear();
                    BSTArrayBase_dtor(&inventory->size);
                    BSTArrayHeapAllocator_dtor(inventory);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(inventory, false);
                }
                arData.pForcedInventory = nullptr;
            }
        }
    }
}

}  // namespace
}   // namespace ns_ModForcedInventory

// @f4 0x1405c14b0  shared/tesforms/character/tesnpcbridge.cxx:101
void EnchantmentItem_ModEnchantments();

void ModEnchantments_TESNPC(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}

// @f4 0x1405c14c0  shared/tesforms/character/tesnpcbridge.cxx:111
void BGSMaterialSwap_ModMaterialSwaps();

void ModMaterialSwaps_TESNPC(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}

// @f4 0x1405c14d0  shared/tesforms/character/tesnpcbridge.cxx:116
namespace ns_ModsXPOffset {
class TESBoundObject;
extern "C" uint16_t BGSMod_Property_Mod_StepValue_int(void* a, int32_t b, int32_t c, uint8_t d);

struct InstanceData {
    uint8_t unk00[0x34];
    int16_t sXPOffset;
};

struct Vtbl {
    uint8_t unk00[0x2b8];
    void* (*fn2b8)(void* self);
};

extern "C" void ModsXPOffset(InstanceData* arData, void* arMod, void* apObj, uint8_t acRank)
{
    int16_t cx;
    if (apObj != nullptr) {
        Vtbl* vtbl = *reinterpret_cast<Vtbl**>(apObj);
        void* r = vtbl->fn2b8(apObj);
        if (r != nullptr) {
            Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(apObj);
            void* r2 = vtbl2->fn2b8(apObj);
            cx = *reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(r2) + 0x34);
        } else {
            cx = 0;
        }
    } else {
        cx = 0;
    }
    uint16_t result = BGSMod_Property_Mod_StepValue_int(arMod, arData->sXPOffset, cx, acRank);
    arData->sXPOffset = static_cast<int16_t>(result);
}
}   // namespace ns_ModsXPOffset

// @f4 0x1405c1550  shared/tesforms/character/tesnpcbridge.cxx:117
struct GetsXPOffset_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    int32_t  value; // 0x08
};

// Reasoned: reports the 16-bit value at 0x34 as a kind-1 result.
struct GetsXPOffset_Object
{
    bool GetsXPOffset(GetsXPOffset_Result* result) const;

    uint8_t unk00[0x34];
    int16_t value; // 0x34
};

bool GetsXPOffset_Object::GetsXPOffset(GetsXPOffset_Result* result) const
{
    int32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}

// @f4 0x1405c1570  shared/tesforms/character/tesnpcbridge.cxx:118
namespace ns_ModfColorRemappingIndex_TESNPC {
// A small record whose interesting member is a float at +0x30.
struct InstanceData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pForcedInventory;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    uint64_t pKeywords;
    float fColorRemappingIndex;
};

// Provider of a ValueHolder through vtable slot 0x2B8.
struct TESBoundObject
{
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual InstanceData* GetValueHolder();
};

float BGSMod_Property_Mod_StepValue_float(void* source, float current, float delta, bool flag);

// Recomputes the holder's value from the source and the provider's entry.
void ModfColorRemappingIndex_TESNPC(InstanceData* arData, void* arMod, TESBoundObject* apObj, bool acRank)
{
    float delta = apObj && apObj->GetValueHolder() ? apObj->GetValueHolder()->fColorRemappingIndex : 0.0f;
    arData->fColorRemappingIndex = BGSMod_Property_Mod_StepValue_float(arMod, arData->fColorRemappingIndex, delta, acRank);
}
}   // namespace ns_ModfColorRemappingIndex_TESNPC

// @f4 0x1405c15f0  shared/tesforms/character/tesnpcbridge.cxx:119
struct GetfColorRemappingIndex_TESNPC_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x30 as a kind-0 result.
struct GetfColorRemappingIndex_TESNPC_Object
{
    bool GetfColorRemappingIndex_TESNPC(GetfColorRemappingIndex_TESNPC_Result* result) const;

    uint8_t unk00[0x30];
    float   value; // 0x30
};

bool GetfColorRemappingIndex_TESNPC_Object::GetfColorRemappingIndex_TESNPC(GetfColorRemappingIndex_TESNPC_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}

// @f4 0x1405c1610  shared/tesforms/character/TESNPC.cpp:283
namespace ns_GetComponentsNPC {
struct Subsystem;

struct TESBoundObject {
    virtual void* unk00();
    virtual void* GetFormComponentType();
    virtual void* InitializeDataComponent();
    virtual void* ClearDataComponent();
    virtual void* InitComponent();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* InitializeData();
    virtual void* ClearData();
    virtual void* Load();
    virtual void* LoadPartial();
    virtual void* LoadEdit();
    virtual void* CreateDuplicateForm();
    virtual void* AddChange();
    virtual void* RemoveChange();
    virtual void* FindInFileFast();
    virtual void* CheckSaveGame();
    virtual void* SaveGame();
    virtual void* LoadGame();
    virtual void* InitLoadGame();
    virtual void* FinishLoadGame();
    virtual void* Revert();
    virtual void* InitItemImpl();
    virtual void* GetRevertFile();
    virtual void* GetDescriptionOwnerFile();
    virtual void* GetSavedFormType();
    virtual void* GetFormDetailedString();
    virtual void* GetKnown();
    virtual void* GetRandomAnim();
    virtual void* GetPlayable();
    virtual void* IsHeadingMarker();
    virtual void* IsHeadtrackMarker();
    virtual void* GetDangerous();
    virtual void* QHasCurrents();
    virtual void* GetObstacle();
    virtual void* QIsLODLandObject();
    virtual void* GetOnLocalMap();
    virtual void* GetMustUpdate();
    virtual void* SetOnLocalMap();
    virtual void* GetIgnoredBySandbox();
    virtual void* SetDelete();
    virtual void* SetAltered();
    virtual void* SaveObjectBound();
    virtual void* LoadObjectBound();
    virtual void* SavePreviewTransform();
    virtual void* LoadPreviewTransform();
    virtual void* IsBoundObject();
    virtual void* IsObject();
    virtual void* IsMagicItem();
    virtual void* IsWater();
    virtual void* unk190();
    virtual void* unk198();
    virtual void* GetRefCount();
    virtual void* GetTextForParsedSubTag();
    virtual void* Copy();
    virtual void* BelongsInGroup();
    virtual void* CreateGroupData();
    virtual void* GetFormEditorIDLength();
    virtual void* GetFormEditorID();
    virtual void* SetFormEditorID();
    virtual void* IsParentForm();
    virtual void* IsParentFormTree();
    virtual void* IsFormTypeChild();
    virtual void* LoopingActivate();
    virtual void* Activate();
    virtual void* SetFormID();
    virtual void* GetObjectTypeName();
    virtual void* QAvailableInGame();
    virtual void* GetObjectTemplate();
};

void* GetComponentsNPC(TESBoundObject* apForm, uint32_t auiType)
{
    void* result = 0;
    if (auiType == 0x544e4343) {
        if (apForm != 0)
            result = (char*)apForm + 0xd0;
    }
    else if (auiType == 0x544a424f) {
        return apForm->GetObjectTemplate();
    }
    else if (auiType == 0x41505041) {
        result = (char*)apForm + 0x220;
    }
    else if (auiType == 0x53525043) {
        if (apForm != 0)
            result = (char*)apForm + 0x1a0;
    }
    else if (auiType == 0x524c4643) {
        if (apForm != 0)
            result = (char*)apForm + 0x1f8;
    }
    else if (auiType == 0x52544e43) {
        if (apForm != 0)
            result = (char*)apForm + 0x208;
    }
    return result;
}
}   // namespace ns_GetComponentsNPC

// @f4 0x1405c1690  shared/tesforms/character/TESNPC.cpp:649
void* TESNPC_lambda_52269e97_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1405c16a0  shared/tesforms/character/TESNPC.cpp:646
namespace ns_TESNPC_lambda_52269e97_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BGSPropertySheet_SetPropertyValue(unsigned __int64, unsigned __int64, float);

unsigned int TESNPC_lambda_52269e97_operator_call(Object* apThis, unsigned __int64 arInfo)
{
	BGSPropertySheet_SetPropertyValue(apThis->u0 + 0x1a0, arInfo, 0.0f);
	return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_52269e97_operator_call

// @f4 0x1405c16f0  shared/tesforms/character/TESNPC.cpp:1175
namespace ns_TESNPC_lambda_6cba09bc_operator_call {
void BGSPropertySheet_SetPropertyValue(void* target, void* key, float value);

struct Owner
{
    uint8_t unk000[0x1a0];
    uint8_t target[8]; // 0x1a0
};

struct Values
{
    uint8_t unk00[0x12];
    uint8_t values[1]; // 0x12
};

// Reads the next byte value and applies it as a float.
struct Reader
{
    int TESNPC_lambda_6cba09bc_operator_call(void* key);

    Owner*  owner;  // 0x00
    Values* values; // 0x08
    uint32_t*         index;  // 0x10
};

int Reader::TESNPC_lambda_6cba09bc_operator_call(void* arInfo)
{
    int value = values->values[(*index)++];
    BGSPropertySheet_SetPropertyValue(owner->target, arInfo, (float)value);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_6cba09bc_operator_call

// @f4 0x1405c1740  shared/tesforms/character/TESNPC.cpp:1585
namespace ns_PresetIndexSortFunction {
class TESFullName {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual const char* GetString();   // 0x30? placeholder
    virtual const char* GetName();     // 0x40
};

class TESNPC {
public:
    char pad000[0x120];
    TESFullName fullName;   // 0x120
};

// src: PC_PDB_2019 0x1405c1740
int PresetIndexSortFunction(TESNPC* const& apPtr1, TESNPC* const& apPtr2)
{
    if (!apPtr1 || !apPtr2)
        return 0;
    const char* name2 = apPtr2->fullName.GetName();
    const char* name1 = apPtr1->fullName.GetName();
    return strcmp(name1, name2);
}
}   // namespace ns_PresetIndexSortFunction

// @f4 0x1405c17c0  shared/tesforms/character/TESNPC.cpp:2290
namespace ns_NPCAutoCalc_Initialize {

struct AVWeightPair
{
    Actor* pInfo;     // 0x00
    int32_t iWeight;           // 0x08
    AVWeightPair* pPrev;       // 0x10
    AVWeightPair* pNext;       // 0x18
};

struct TESClass
{
    char pad00[0x58];
    char part[8];               // 0x58
};

float BGSPropertySheet_GetPropertyValue(void* part, Actor* actor) throw();

class AVWeightPairList
{
public:
    AVWeightPair* pHead;       // 0x00

    int32_t NPCAutoCalc_Initialize(AVWeightPair* node, Actor* actor, TESClass* source);
};

int32_t AVWeightPairList::NPCAutoCalc_Initialize(AVWeightPair* arPair, Actor* arActorValue, TESClass* apClass)
{
    arPair->pInfo = arActorValue;
    arPair->iWeight = apClass ? (int64_t)BGSPropertySheet_GetPropertyValue(apClass->part, arActorValue) : 0;
    AVWeightPair* current = pHead;
    if (!current)
    {
        arPair->pNext = current;
        arPair->pPrev = current;
        pHead = arPair;
        return arPair->iWeight;
    }

    bool pending = true;
    AVWeightPair* last = 0;
    bool done = false;
    while (!done)
    {
        if (!pending)
            done = true;
        else
        {
            AVWeightPair* next = current->pNext;
            last = current;
            if (current->iWeight <= arPair->iWeight)
            {
                if (current == pHead)
                    pHead = arPair;
                arPair->pPrev = current->pPrev;
                arPair->pNext = current;
                if (current->pPrev)
                    current->pPrev->pNext = arPair;
                current->pPrev = arPair;
                pending = false;
            }
            current = next;
            if (!current)
                done = true;
        }
    }
    if (pending && last)
    {
        last->pNext = arPair;
        arPair->pPrev = last;
        arPair->pNext = current;
    }
    return arPair->iWeight;
}
}   // namespace ns_NPCAutoCalc_Initialize

// @f4 0x1405c1b20  shared/tesforms/character/TESNPC.cpp:2502
namespace ns_NPCAutoCalc_ClearThreadLocalStorage {
// One node of the global pending list.  src: reasoned name
struct PendingNode {
    PendingNode* m_pNext;       // 0x00
};

// The head of the global pending list.  src: reasoned name
extern "C" PendingNode* NPCAutoCalc_pThreadLocalStorage;

// The memory manager and its thread mode word.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* mode);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool flag);

// Releases every pending node through the memory manager.  src: reasoned name
void NPCAutoCalc_ClearThreadLocalStorage()
{
    while (NPCAutoCalc_pThreadLocalStorage != 0) {
        PendingNode* node = NPCAutoCalc_pThreadLocalStorage;
        NPCAutoCalc_pThreadLocalStorage = node->m_pNext;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_NPCAutoCalc_ClearThreadLocalStorage

// @f4 0x1405c1ba0  shared/tesforms/character/TESNPC.cpp:2857
namespace ns_TESNPC_lambda_3816f566_operator_call {
extern "C" {
    void BGSTypedKeywordValueArray_2_RemoveKeyword(void* param_rcx);
}

int32_t TESNPC_lambda_3816f566_operator_call(void* self)
{
    void* param_rcx_deref = *(void**)self;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    BGSTypedKeywordValueArray_2_RemoveKeyword(param_rcx_offset);

    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_3816f566_operator_call

// @f4 0x1405c1be0  shared/tesforms/character/TESNPC.cpp:2865
extern "C" {
    void BGSTypedKeywordValueArray_2_AddKeyword(void* param_rcx);
}

int32_t TESNPC_lambda_82f0185d_operator_call(void* self)
{
    void* param_rcx_deref = *(void**)self;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    BGSTypedKeywordValueArray_2_AddKeyword(param_rcx_offset);

    return 1;
}

// @f4 0x1405c1c30  shared/tesforms/character/TESNPC.cpp:2922
namespace ns_TESNPC_lambda_7de9b697_operator_call {
struct TESNPC
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void Reset(int arg);        // 0x38
};

struct Entry
{
    char pad00[0x1a];
    uint8_t type;                       // 0x1a
    char pad1b[0x4d];
    TESNPC part;                // 0x68
};

struct Owner
{
    char pad00[0x68];
    TESNPC part;                // 0x68
};

struct EntryList
{
    Entry** entries;          // 0x00
};

Entry* TESActorBaseData_GetTemplateForm(TESNPC* part, int index) throw();
bool TESActorBaseData_GetUsesTemplate(TESNPC* part) throw();
Entry* TESNPC_GetDefaultNPC() throw();
unsigned int ShiftRightWordAt16ByF(const unsigned short* word) throw();

struct Closure
{
    Owner* owner;             // 0x00
    Entry** result;           // 0x08
    EntryList* list;          // 0x10

    Entry* TESNPC_lambda_7de9b697_operator_call(int index);
};

// src: PC_PDB_2019 0x1405c1c30 (TESNPC.cpp lambda operator(); callees TESActorBaseData::GetTemplateForm/GetUsesTemplate, TESNPC::GetDefaultNPC)
Entry* Closure::TESNPC_lambda_7de9b697_operator_call(int aeFlag)
{
    Entry* found = TESActorBaseData_GetTemplateForm(&owner->part, aeFlag);
    if (found && found->type == 0x2d)
        *result = found;
    Entry** entries = list->entries;
    if (entries)
    {
        Entry* e = entries[aeFlag];
        if (e && e->type == 0x2d)
            *result = e;
    }
    if (!*result)
    {
        *result = TESNPC_GetDefaultNPC();
    }
    else
    {
        uint8_t shifted = ShiftRightWordAt16ByF((const unsigned short*)&(*result)->part);
        if (!shifted && TESActorBaseData_GetUsesTemplate(&(*result)->part))
            (*result)->part.Reset(0);
    }
    return *result;
}
}   // namespace ns_TESNPC_lambda_7de9b697_operator_call

// @f4 0x1405c1d10  shared/tesforms/character/TESNPC.cpp:4210
namespace ns_TESNPC_lambda_5638f28c_operator_call {
// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    // src: PC_PDB_2019, SaveData overloads
    template <class T>
    void SaveData(const T* source, uint32_t count)
    {
        if (count != 1)
        {
            SaveDataToBuffer(source, count * sizeof(T), 0, false);
            return;
        }

        const T value = *source;
        const uint32_t end = position + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

protected:
    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(uint32_t size);
    void SaveDataToBuffer(const void* source, uint32_t size, uint32_t version, bool swapBytes);

    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

// src: reasoned name for the callback that writes an ID and its value
struct SaveValueCallback
{
    BGSSaveGameBuffer*& buffer;
};

// src: PC_PDB_2019 0x1405c1d10
int TESNPC_lambda_5638f28c_operator_call(const SaveValueCallback& callback, uint32_t auiID, float afValue)
{
    callback.buffer->SaveData(&auiID, 1);
    callback.buffer->SaveData(&afValue, 1);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_5638f28c_operator_call

// @f4 0x1405c1dd0  shared/tesforms/character/TESNPC.cpp:4222
namespace ns_TESNPC_lambda_4623e97c_operator_call {
// addr: 0x1405c1dd0
// src: reasoned name, PC_PDB_2019 0x1405c1dd0, save game transform writer lambda

struct NiTransformData
{
    float m_afData[9];    // +0x00
};

struct SaveBufferLayout
{
    void* m_pUnk00;                 // +0x00
    unsigned char* m_pData;         // +0x08
    unsigned int m_uiCapacity;      // +0x10
    unsigned int m_uiPosition;      // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout
{
public:
    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = m_uiPosition + auiSize;
        if (uiNewPosition > m_uiCapacity)
            ExpandBuffer(uiNewPosition);
        *(T*)(m_pData + m_uiPosition) = aValue;
        m_uiPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*(const unsigned int*)apData, auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);

protected:
    void ExpandBuffer(unsigned int auiSize);
};

struct SaveTransformClosure
{
    BGSSaveGameBuffer** m_ppBuffer;    // +0x00

    int TESNPC_lambda_4623e97c_operator_call(unsigned int auiID, const NiTransformData& akTransform) const;
};

int SaveTransformClosure::TESNPC_lambda_4623e97c_operator_call(unsigned int auiID, const NiTransformData& akTransform) const
{
    (*m_ppBuffer)->SaveData(&auiID, 4, 1, 0);
    (*m_ppBuffer)->SaveData(&akTransform, sizeof(akTransform), 1, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_4623e97c_operator_call

// @f4 0x1405c1f20  shared/tesforms/character/TESNPC.cpp:4318
namespace ns_TESNPC_lambda_e2fb1b88_operator_call {
namespace BSStreamer {
class ScrapStreamer
{
public:
    char pad0[0x10];
    uint8_t* pCurrent;

    template <class T> void Write(const T& aValue)
    {
        const uint8_t* p = (const uint8_t*)&aValue;
        for (int i = 0; i < (int)sizeof(T); ++i)
        {
            *pCurrent = p[i];
            ++pCurrent;
        }
    }
};
}

class BGSCharacterMorph
{
public:
    class Transform
    {
    public:
        void SaveTo(BSStreamer::ScrapStreamer& arStream) const;
    };
};

struct SaveTransformFunctor
{
    BSStreamer::ScrapStreamer* pStream;

    int operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const;
};

// src: PC_PDB_2019 0x1405c1f20
int SaveTransformFunctor::operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const
{
    pStream->Write(auiID);
    akTransform.SaveTo(*pStream);
    return 1;
}
}   // namespace ns_TESNPC_lambda_e2fb1b88_operator_call

// @f4 0x1405c21b0  shared/tesforms/character/TESNPC.cpp:5101
namespace ns_TESNPC_lambda_eff6b177_operator_call {
struct NiObject;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf4();
    virtual void vf3();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual Object2* IsTriShape();
};

struct Object2
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object3
{
    Object4* volatile m0; // +0x0
    char pad8[8];
    Object5* m10; // +0x10
    int TESNPC_lambda_eff6b177_operator_call(NiObject* apArg2);
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
    Object5& operator=(const Object5& rhs_) { m0 = rhs_.m0; return *this; }
};

struct Object6
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object7
{
    uint8_t pad0[0x164];
    unsigned short m164; // +0x164
};

struct StackObj20
{
    void* volatile m0; // +0x0
    void* m8; // +0x8
};

extern bool BSFaceGenBaseMorphExtraData_sTag[];
void* TESNPC_ScaleSkinBones_BSSkin(void*, void*, int, int);
extern "C" void* NiNode_ForEachChild_lambda_3566300a(void*, void*);
void* BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(void*, void*);
void* MemoryManager_AutoScrapBuffer_ctor_uint64(void*, int32_t, uint32_t) throw();
void* MemoryManager_AutoScrapBuffer_dtor(void*);
void* NiObjectNET_GetExtraData(void*, void*);
void* BSGraphics_Utility_GetCustomizationRemapExtraData(void*);
uint8_t BSGraphics_Utility_ApplyExtraDataRemapBones(void*, void*);
void* BSGraphics_Utility_BakeSkinningToSkinnedGeometry(void*, void*, void*);
unsigned char BSGraphics_Utility_CreateCustomizationRemapData(void*, void*, void*) throw();
int Object3::TESNPC_lambda_eff6b177_operator_call(NiObject* apArg2)
{
    Object7* ptriShape;

    StackObj20 tmp3;
    unsigned char tmp4;
    Object2* result;

    void* value3;
    void* result2;
    void* result3;
    unsigned char result4;
    void* result5;
    void* result6;
    void* result7;
    void* value10;
    unsigned char result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    result = apArg2->IsTriShape();
    ptriShape = (Object7*)result;
    Object4* __restrict value2;
    if (result && result->m140 != 0)
    {
        Object6* pcustomTriShape;
        value2 = this->m0;
        pcustomTriShape = 0;
        tmp3.m0 = &ptriShape;
        value3 = value2->m0;
        tmp3.m8 = &pcustomTriShape;
        result2 = NiNode_ForEachChild_lambda_3566300a(value3, &tmp3);
        if (pcustomTriShape != 0)
        {
            result3 = BSGraphics_Utility_GetCustomizationRemapExtraData(pcustomTriShape);
            void* value15;
            if (result3 != 0)
            {
                tmp4 = 0;
                result4 = BSGraphics_Utility_ApplyExtraDataRemapBones(pcustomTriShape, &tmp4);
                if (result4 == 0)
                {
                    goto L_116;
                }
                if (tmp4 != 0)
                {
                    auto t1 = pcustomTriShape->m140;
                    result5 = TESNPC_ScaleSkinBones_BSSkin(t1, this->m10->m0, 0, 0);
                }
                result6 = BSGraphics_Utility_BakeSkinningToSkinnedGeometry(ptriShape, pcustomTriShape, result3);
                value15 = result3;
            }
            else
            {
                result7 = MemoryManager_AutoScrapBuffer_ctor_uint64(&tmp4, (ptriShape->m164 + ptriShape->m164 * 2) << 2, 8);
                value10 = (*(void**)&tmp4);
                result8 = BSGraphics_Utility_CreateCustomizationRemapData(ptriShape, pcustomTriShape, (*(void**)&tmp4));
                if (result8 != 0)
                {
                    result9 = BSGraphics_Utility_BakeSkinningToSkinnedGeometry(ptriShape, pcustomTriShape, value10);
                }
                result10 = MemoryManager_AutoScrapBuffer_dtor(&tmp4);
                value15 = value10;
            }
            L_116: ;
        }
        if (ptriShape)
        {
            result11 = NiObjectNET_GetExtraData(ptriShape, BSFaceGenBaseMorphExtraData_sTag);
            if (result11 != 0)
            {
                result12 = BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(result11, ptriShape);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_eff6b177_operator_call

// @f4 0x1405c2330  shared/tesforms/character/TESNPC.cpp:5111
namespace ns_TESNPC_lambda_3566300a_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t IsTriShape(uint64_t, uint64_t) = 0;
};

bool TESNPC_lambda_3566300a_operator_call(uint64_t self, uint64_t apCustChild)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value121 + 0x10);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(apCustChild + 0x10);
    if (!(value191 != value151)) {
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(apCustChild);
        const uint64_t callResult311 = reinterpret_cast<NiObject*>(apCustChild)->IsTriShape(apCustChild, value121);
        if (!(callResult311 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(self);
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value391);
            const uint16_t value451 = *reinterpret_cast<const uint16_t*>(value421 + 0x164);
            const uint16_t value521 = *reinterpret_cast<const uint16_t*>(callResult311 + 0x164);
            if (!(value521 != static_cast<uint16_t>(static_cast<uint32_t>(value451)))) {
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                *reinterpret_cast<uint64_t*>(value611) = callResult311;
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value681);
    return value741 == static_cast<uint64_t>(0);
}
}   // namespace ns_TESNPC_lambda_3566300a_operator_call

// @f4 0x1405c23f0  shared/tesforms/character/TESNPC.cpp:5918
namespace ns_TESNPC_lambda_515a81c7_operator_call {
// src: PC_PDB_2019 0x1405c23f0 (declaration types; members are read and written at byte offsets)

uint8_t* TESRace_GetOwnerMorphGroupForPreset(uint8_t*, uint32_t);
uint8_t* TESRace_GetMorphPreset(uint8_t*, uint32_t);

bool TESNPC_lambda_515a81c7_operator_call(uint8_t* self, uint32_t auiTestID)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint8_t* morphPreset;
    uint64_t t3;
    uint64_t t4;
    uint8_t* ownerMorphGroupForPreset;
    uint64_t t6;
    t0 = *(uint64_t*)(self);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1b8);
    morphPreset = TESRace_GetMorphPreset((uint8_t*)t1, auiTestID);
    if (((uint64_t)morphPreset != (uint64_t)0)) {
        t3 = *(uint64_t*)(self);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x1b8);
        ownerMorphGroupForPreset = TESRace_GetOwnerMorphGroupForPreset((uint8_t*)t4, auiTestID);
        if (((uint64_t)ownerMorphGroupForPreset == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)))) {
            t6 = *(uint64_t*)(self + 0x10);
            *(uint8_t*)((uint8_t*)(uint8_t*)t6) = (uint8_t)0x0;
            v0 = (uint8_t*)t6;
        } else {
            v0 = ownerMorphGroupForPreset;
        }
        v1 = v0;
    } else {
        v1 = 0;
    }
    return (*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10)) != (uint8_t)0x0);
}
}   // namespace ns_TESNPC_lambda_515a81c7_operator_call

// @f4 0x1405c2460  shared/tesforms/character/TESNPC.cpp:6016
namespace ns_TESNPC_lambda_b294399e_operator_call {
void TESNPC_RemoveHeadPart(void* object, void* context, bool flag);

int TESNPC_lambda_b294399e_operator_call(void** object, void* apExtra)
{
    TESNPC_RemoveHeadPart(*object, apExtra, true);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_b294399e_operator_call

// @f4 0x1405c2490  shared/tesforms/character/TESNPC.cpp:6163
namespace ns_TESNPC_lambda_fdc2ba58_operator_call {
uint64_t TESNPC_AddHeadPart(uint64_t, uint64_t, uint8_t, uint32_t, uint8_t);

uint32_t TESNPC_lambda_fdc2ba58_operator_call(uint64_t self, uint64_t apExtra)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    TESNPC_AddHeadPart(value1, apExtra, 1, 0, 1);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_fdc2ba58_operator_call

// @f4 0x1405c2980  shared/tesforms/character/TESNPC.cpp:6497
namespace ns_TESNPC_lambda_f273d939_operator_call {

struct TESNPC {
    SEX GetSex();  // src: PC_PDB_2019 TESActorBase::GetSex
};

// Template record holding one record per sex.
struct TemplateForm {
    char unknown0[0x218];
    void* bySex[2];
};

struct TemplateEntry {
    void* key;
    TemplateForm* form;
};

struct TemplateArray {
    TemplateEntry* entries;
    unsigned int capacity;
    unsigned int padding;
    unsigned int count;

    unsigned int GetSize() const { return count; }
    TemplateEntry& operator[](unsigned int idx) { return entries[idx]; }
};

struct ActorForm {
    char unknown0[0x1a];
    unsigned char formType;
    char unknown1[0x2a8 - 0x1b];
    TemplateArray templates;
};

struct TemplateLambda {
    void** result;
    TESNPC* npc;
    TemplateForm** found;

    int operator()(ActorForm*& arItem) const;
};

// src: PC_PDB_2019 0x1405c2980
int TemplateLambda::operator()(ActorForm*& arItem) const
{
        int keepGoing = 1;
        if (arItem && arItem->formType == 0x1d) {
            TemplateArray* list = &arItem->templates;
            unsigned int n = list ? list->GetSize() : 0;
            if (n != 0) {
                for (unsigned int i = 0; keepGoing == 1 && i < n; ++i) {
                    TemplateForm* form = list->entries[i].form;
                    *result = form->bySex[npc->GetSex()];
                    if (*result) {
                        *found = form;
                        keepGoing = 0;
                    }
                }
            }
        }
        return keepGoing;
}
}   // namespace ns_TESNPC_lambda_f273d939_operator_call

// @f4 0x1405c2a80  shared/tesforms/character/TESNPC.cpp:6528
namespace ns_TESNPC_lambda_b806f3b0_operator_call {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Target {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Source {
    uint8_t pad[0x18];
    Target* target;
    uint8_t pad2[0x30 - 0x20];
    NiRefObject* payload;
};

struct Holder {
    Target* current;
};

struct Context {
    Holder* holder;
    NiRefObject** slot;
    void* table;
};

NiRefObject** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(void* table);

bool TESNPC_lambda_b806f3b0_operator_call(Context* context, void* unused, Source* arObject)
{
    Target* target = arObject->target;
    if (!target)
        return true;
    Target* current = context->holder->current;
    if (current && target == current) {
        NiRefObject** slot = context->slot;
        if (!*slot)
            *slot = arObject->payload;
        return true;
    }
    if ((bool)((target->flags >> 6) & 1))
        return true;
    NiRefObject* payload = arObject->payload;
    if (payload)
        _InterlockedIncrement((long*)&payload->m_uiRefCount);
    NiRefObject** found = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(context->table);
    if (found)
        *found = payload;
    if (payload) {
        if (_InterlockedDecrement((long*)&payload->m_uiRefCount) == 0)
            payload->DeleteThis();
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_b806f3b0_operator_call

// @f4 0x1405c2b50  shared/tesforms/character/TESNPC.cpp:6571
namespace ns_TESNPC_lambda_58b78af5_operator_call {
struct BSTDefaultScatterTable;
template <class K, class V, class T> class BSTHashMap;
namespace BSSkin { class Instance; }

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apTargetSkin, const BoneScaleMap* apBoneScaleMap,
                               const BoneScaleMap* apScaleModifiers, const NiPoint3* apNeckFatAdjustment);
};

class NiAVObject
{
public:
    char pad0[0x28];
    NiAVObject* m_pkParent;   // 0x28
};

class BSGeometry : public NiAVObject
{
public:
    char pad30[0x140 - 0x30];
    BSSkin::Instance* spSkinInstance;   // 0x140
};


template <class T, class A, int N>
class BSTObjectArena : public A
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pPos != arOther.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->cBuffer + sizeof(T) * N) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + sizeof(T) * N && pCurr->pNext) {
            pPos = pCurr->pNext->cBuffer;
        }
        return iterator(pPos, 0);
    }

    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

typedef BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6> ObjectArena;

__forceinline unsigned int FindIndex(const ObjectArena& arArena, const NiAVObject* apObject)
{
    unsigned int uiIndex = 0;
    for (ObjectArena::iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++uiIndex, ++it) {
        if (*it == apObject) {
            return uiIndex;
        }
    }
    return 0xffffffff;
}

__forceinline bool Contains(const ObjectArena& arArena, const NiAVObject* apObject)
{
    return FindIndex(arArena, apObject) < 0xffffffff;
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

struct ScaleSkinClosure
{
    NiAVObject*& rpFaceNode;                 // 0x00
    ObjectArena& rModifiedObjects;           // 0x08
    void* pUnreferenced;                     // 0x10
    const BoneScaleMap*& rpBoneScaleMap;     // 0x18
    const BoneScaleMap*& rpScaleModifiers;   // 0x20
    bool& rbAdjustNeck;                      // 0x28
    NiPoint3& rNeckFatAdjustment;            // 0x30
};

// Visitor lambda of TESNPC.cpp, written as a plain function over its closure.
// src: PC_PDB_2019 0x1405c2b50
BSVisit::BSVisitControl TESNPC_lambda_58b78af5_operator_call(ScaleSkinClosure* apClosure, BSGeometry* apGeom)
{
    BSSkin::Instance* pSkin = apGeom->spSkinInstance;
    if (pSkin) {
        bool bFace = apClosure->rpFaceNode == apGeom || apClosure->rpFaceNode == apGeom->m_pkParent;
        bool bModified = Contains(apClosure->rModifiedObjects, apGeom) ||
                         Contains(apClosure->rModifiedObjects, apGeom->m_pkParent);
        TESNPC::ScaleSkinBones(pSkin, apClosure->rpBoneScaleMap,
                               bModified ? apClosure->rpScaleModifiers : 0,
                               apClosure->rbAdjustNeck && (bModified || bFace) ? &apClosure->rNeckFatAdjustment : 0);
    }
    return BSVisit::kContinue;
}
}   // namespace ns_TESNPC_lambda_58b78af5_operator_call

// @f4 0x1405c2d60  shared/tesforms/character/TESNPC.cpp:6658
namespace ns_GetIsFaceBone {

struct SceneObject
{
    void** dispatch;
    uint32_t references;
    FixedString name;
};

const char* BSFixedString_QString(const FixedString* name);
const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* pattern);

bool GetIsFaceBone(const SceneObject* apObj)
{
    if (apObj)
    {
        const char* name = BSFixedString_QString(&apObj->name);
        if (name && BSstristr_BGSModelMaterialSwap(name, "skin_bone") == name)
            return true;
    }
    return false;
}
}   // namespace ns_GetIsFaceBone

// @f4 0x1405c2db0  shared/tesforms/character/TESNPC.cpp:6665
namespace ns_ResetFaceBones {
// The owner the value is looked up from.  src: reasoned name
struct Owner {
    char pad00[0x10];
};

extern "C" void BSVisit_TraverseScenegraphNodes_lambda_989850a1(Owner* self, uint32_t* value);

// Looks up a value into a local scratch slot.  src: reasoned name
void ResetFaceBones(Owner* apRoot)
{
    uint32_t scaleBones;
    BSVisit_TraverseScenegraphNodes_lambda_989850a1(apRoot, &scaleBones);
}
}   // namespace ns_ResetFaceBones

// @f4 0x1405c2dd0  shared/tesforms/character/TESNPC.cpp:6667
namespace ns_TESNPC_lambda_989850a1_operator_call {

struct SceneObject
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    StringHandle name;
};

struct SceneVisitor;
extern StringHandle BSTransformExtra_TagS;
const char* BSFixedString_QString(const StringHandle* name);
const char* BSstristr_BGSModelMaterialSwap(const char* string, const char* substring);
void NiObjectNET_RemoveExtraData(SceneObject* object, const StringHandle* tag);

uint32_t TESNPC_lambda_989850a1_operator_call(SceneVisitor*, SceneObject* apObj)
{
    if (apObj)
    {
        const char* name = BSFixedString_QString(&apObj->name);
        if (name && BSstristr_BGSModelMaterialSwap(name, "skin_bone") == name)
            NiObjectNET_RemoveExtraData(apObj, &BSTransformExtra_TagS);
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESNPC_lambda_989850a1_operator_call

// @f4 0x1405c2e40  shared/tesforms/character/TESNPC.cpp:6673
namespace ns_TESNPC_lambda_989850a1_helper_func_cdecl {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSstristr_BGSModelMaterialSwap(uint64_t, uint64_t);
uint64_t NiObjectNET_RemoveExtraData(uint64_t, uint64_t);

extern unsigned char str_skin_bone[];
extern unsigned char BSTransformExtra_TagS[];

uint32_t TESNPC_lambda_989850a1_helper_func_cdecl(uint64_t apObj)
{
    if (!(apObj == 0)) {
        const uint64_t callResult231 = BSFixedString_QString((apObj + 16));
        if (!(callResult231 == 0)) {
            const uint64_t callResult461 = BSstristr_BGSModelMaterialSwap(callResult231, reinterpret_cast<uintptr_t>(str_skin_bone));
            if (!(callResult461 != callResult231)) {
                NiObjectNET_RemoveExtraData(apObj, reinterpret_cast<uintptr_t>(BSTransformExtra_TagS));
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESNPC_lambda_989850a1_helper_func_cdecl

// @f4 0x1405c2ee0  shared/tesforms/character/TESNPC.cpp:6744
namespace ns_TESNPC_lambda_e90c382f_operator_call {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSstristr_BGSModelMaterialSwap(uint64_t, uint64_t);
uint64_t TESNPC_MorphFaceBone(uint64_t, uint64_t, uint32_t);

extern unsigned char str_skin_bone[];

uint32_t TESNPC_lambda_e90c382f_operator_call(uint64_t self, uint64_t apObj)
{
    if (!(apObj == 0)) {
        const uint64_t callResult301 = BSFixedString_QString(apObj + 0x10);
        if (!(callResult301 == 0)) {
            const uint64_t callResult531 = BSstristr_BGSModelMaterialSwap(callResult301, reinterpret_cast<uintptr_t>(str_skin_bone));
            if (!(callResult531 != callResult301)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(self);
                const uint8_t value731 = *reinterpret_cast<const uint8_t*>(value631);
                TESNPC_MorphFaceBone(value671, apObj, static_cast<uint32_t>(value731));
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESNPC_lambda_e90c382f_operator_call

// @f4 0x1405c2f90  shared/tesforms/character/TESNPC.cpp:6782
namespace ns_TESNPC_lambda_5c4cb3bf_operator_call {
bool TESRace_CalcFacialBoneTransform(void* source, void* delta, void* key, int32_t eventType, void* eventData, float scale);
void BGSCharacterMorph_Transform_operator_add_assign(void* accumulator, void* delta);

// Holds the source, the transform delta and the running totals for one
// transform event being dispatched.
struct TransformEventSink {
    void** sourceList;      // 0x00
    void* delta;            // 0x08
    void* key;              // 0x10
    float* scale;           // 0x18
    int32_t* appliedCount;  // 0x20
    void* accumulator;      // 0x28
};

// src: reasoned name
int32_t TESNPC_lambda_5c4cb3bf_operator_call(TransformEventSink* sink, int32_t auiRegionID, void* kWeights)
{
    if (TESRace_CalcFacialBoneTransform(*sink->sourceList, sink->delta, sink->key, auiRegionID, kWeights, *sink->scale)) {
        ++*sink->appliedCount;
        BGSCharacterMorph_Transform_operator_add_assign(sink->accumulator, sink->delta);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_5c4cb3bf_operator_call

// @f4 0x1405c3020  shared/tesforms/character/TESNPC.cpp:7176
namespace ns_TESNPC_lambda_0ff3e5d8_operator_call {
// src: PC_PDB_2019 0x1405c3020

struct TreeNode {
    uint64_t key[6];
    TreeNode* child[7];
    uint32_t count;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* root;
};

struct NPC {
};

struct Context {
    void** root;
    uint32_t* valuePtr;
    uint64_t unk10;
    Holder* holder18;
    NPC* npc20;
};

struct LookupResult {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t field1c;
};

LookupResult* TESRace_GetMorphPreset(void* root, uint32_t id, uint32_t type, bool* out);
uint64_t TESRace_GetOwnerMorphGroupForPreset_SEX(void* root, uint32_t value, uint32_t subType);
void* TESRace_GetMorphSlider(void* root, uint32_t id);
void* TESRace_GetOwnerMorphGroupForSlider(void* root, uint32_t sex, uint32_t id);
void BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_BSTScrapSet(Holder* holder, uint64_t* keyA, uint64_t* keyB);
extern "C" unsigned int TESActorBase_GetSex(void* npc);


int TESNPC_lambda_0ff3e5d8_operator_call(Context* self, uint32_t auiSlider, uint32_t type, bool* arbRemove)
{
    LookupResult* lookup = TESRace_GetMorphPreset(*self->root, auiSlider, type, arbRemove);
    if (lookup != nullptr)
    {
        LookupResult* found = lookup;
        uint32_t field = found->field1c;
        uint64_t key = TESRace_GetOwnerMorphGroupForPreset_SEX(*self->root, *self->valuePtr, field);
        if (key == 0)
        {
            *arbRemove = true;
            return BSContainer::Continue;
        }

        Holder* holder = self->holder18;
        TreeNode* node = holder->root;
        if (node != nullptr)
        {
            do
            {
                uint32_t count = node->count;
                uint32_t low = 0;
                uint32_t high = count;
                if (count > 0)
                {
                    while (low < high)
                    {
                        uint32_t mid = (low + high) >> 1;
                        if (key <= node->key[mid])
                            high = mid;
                        else
                            low = mid + 1;
                    }
                    if (high < count && node->key[high] == key)
                    {
                        *arbRemove = true;
                        return BSContainer::Continue;
                    }
                }
                node = node->child[high];
            } while (node != nullptr);
        }
        BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_BSTScrapSet(holder, &key, &key);
    }
    else
    {
        if (TESRace_GetMorphSlider(*self->root, auiSlider) != nullptr)
        {
            uint32_t sex = TESActorBase_GetSex(self->npc20);
            if (TESRace_GetOwnerMorphGroupForSlider(*self->root, sex, auiSlider) != nullptr)
                return BSContainer::Continue;
            *arbRemove = true;
            return BSContainer::Continue;
        }
        *arbRemove = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_0ff3e5d8_operator_call

// @f4 0x1405c3160  shared/tesforms/character/TESNPC.cpp:7255
namespace ns_TESNPC_lambda_c93269ff_operator_call {
struct Inner;

void* TESRace_GetMorphSlider(Inner* inner, uint32_t key);
void* TESRace_GetMorphPreset(Inner* inner, uint32_t key);

struct Outer
{
    Inner* inner;
};

int TESNPC_lambda_c93269ff_operator_call(Outer** self, uint32_t auiSlider, void* unused, uint8_t* arbRemove)
{
    if (!TESRace_GetMorphSlider((*self)->inner, auiSlider))
    {
        if (!TESRace_GetMorphPreset((*self)->inner, auiSlider))
            *arbRemove = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_c93269ff_operator_call

// @f4 0x1405c31e0  shared/tesforms/character/TESNPC.cpp:7376
namespace ns_TESNPC_lambda_3e80dd2d_operator_call {
extern "C" void* TESActorBaseData_GetTemplateForm(void* self, uint32_t index);
extern "C" void TESActorBaseData_SetCopiedTemplate(void* self, uint32_t index);

struct Cls {
    void* unk00;
};

struct Cls_rdx {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct Cls_rdi {
    void* vtable;
};

extern "C" uint32_t TESNPC_lambda_3e80dd2d_operator_call(Cls* self, Cls_rdx* apForm)
{
    uint32_t ebx = 0;
    Cls_rdx* rdx = apForm;
    if (rdx == nullptr || rdx->unk1a != 0x2d) {
        rdx = nullptr;
    }
    Cls_rdi* rdi = reinterpret_cast<Cls_rdi*>(reinterpret_cast<uint8_t*>(rdx) + 0x68);
    while (ebx < 0xd) {
        void* rax = TESActorBaseData_GetTemplateForm(rdi, ebx);
        if (rax == self->unk00) {
            TESActorBaseData_SetCopiedTemplate(rdi, 0);
            void** vtbl = *reinterpret_cast<void***>(rdi);
            reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[7])(rdi, 0);
            break;
        }
        ++ebx;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_3e80dd2d_operator_call

// @f4 0x1405c3260  shared/tesforms/character/TESNPC.cpp:7469
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace ns_TESNPC_lambda_20415c28_operator_call {
#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class BSGeometry;
class NiExtraData;
class BGSBodyPartData;

class NiObjectNET {
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};
class NiAVObject : public NiObjectNET {
public:
    VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    unsigned int m_uiRefCount;
    BSFixedString m_name;      // 0x10
    char m_objectNET[0x28 - 0x18];
    NiAVObject* m_pkParent;    // 0x28
};
class BSGeometry : public NiAVObject {
public:
    VPAD(9) VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4) VPAD(50) VPAD(51) VPAD(52) VPAD(53) VPAD(54) VPAD(55) VPAD(56) VPAD(57) VPAD(58)
    virtual BSGeometrySegmentData* GetSegmentData();   // slot 59 (+0x1d8); the facts do not name it
};
class NiExtraData {
public:
    char m_extraData[0x20];
    NiAVObject* pNode;   // 0x20: the node the segment data belongs to (the facts do not name the class)
};
class BGSBodyPart {
public:
    BSFixedString NodeName;   // 0x0
    char partHead[0x80 + 0xa0 - 0x8];
    unsigned char cGeometrySegmentIndex;   // 0x120: Data.cGeometrySegmentIndex
};
class BGSBodyPartData {
public:
    char formHead[0x58];
    BGSBodyPart* pPartArray[26];   // 0x58
};
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

namespace BSVisit {
enum BSVisitControl { kContinue = 1 };
}

// The nested lambda's captures (the race by reference, isegment by reference); its body is the out-of-line
// CheckUpSceneGraph<lambda_9a560339...> instance, called by address.
struct SegmentFinder {
    TESRace* const* ppRace;
    int* pisegment;
};
extern const NiAVObject* CheckUpSceneGraph_lambda_9a560339(const NiAVObject* apObject, const SegmentFinder& arFunctor);

// The lambda's captures: the race by reference.
struct SegmentVisitor {
    TESRace* const* ppRace;
};

// External functions (bound by address via FUN_ names)
extern unsigned int BSGeometrySegmentData_GetNumPrimitives(BSGeometrySegmentData const* self, unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex);
extern NiExtraData* NiObjectNET_GetExtraData(NiObjectNET const* self, const BSFixedString& kKey);
extern BGSBodyPartData* TESRace_GetBodyPartData(TESRace const* self);

// src: PC_PDB_2019 0x1405c3260 (<lambda_20415c28efd257cda1f07110c9b9b5d8>::operator(), written as a plain function)
BSVisit::BSVisitControl TESNPC_lambda_20415c28_operator_call(const SegmentVisitor* self, NiAVObject* apChild)
{
    if (apChild) {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && BSGeometrySegmentData_GetNumPrimitives(pSegmentData, 0, 0xff)) {
                NiExtraData* pExtra = NiObjectNET_GetExtraData(pGeometry, BSConnectPoint_ChildOrigin_TagS);
                if (pExtra) {
                    int isegment = -1;
                    SegmentFinder finder = { self->ppRace, &isegment };
                    NiAVObject* pNode = pExtra->pNode;
                    if (pNode) {
                        bool isBodyPartRoot = true;
                        BGSBodyPartData* pBodyPartData = TESRace_GetBodyPartData(*self->ppRace);
                        bool bContinue = isBodyPartRoot;
                        for (unsigned int i = 0; i < 26 && bContinue; ++i) {
                            if (pBodyPartData->pPartArray[i]) {
                                isBodyPartRoot = pBodyPartData->pPartArray[i]->NodeName.pData != pNode->m_name.pData;
                                if (!isBodyPartRoot)
                                    isegment = pBodyPartData->pPartArray[i]->cGeometrySegmentIndex;
                                bContinue = isBodyPartRoot;
                            }
                        }
                        if (isBodyPartRoot)
                            CheckUpSceneGraph_lambda_9a560339(pNode->m_pkParent, finder);
                        if (isegment >= 0)
                            pSegmentData->uiSegToZeroMap = isegment > 0 ? isegment : 0;
                    }
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace ns_TESNPC_lambda_20415c28_operator_call
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x1405c33f0  shared/tesforms/character/TESNPC.cpp:7487
namespace ns_TESNPC_lambda_9a560339_operator_call {
// src: PDB 1.10.155 (BGSHeadPart::GetHeadPartForRace)
class BGSBodyPartData;

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct BGSBodyPart {
    uint64_t name;
    uint8_t pad[0x118];
    uint8_t type;
};

class BGSBodyPartData {
public:
    uint8_t pad[0x58];
    BGSBodyPart* parts[0x1a];

    template <class Func>
    void ForEachPart(Func fn) const {
        bool cont = true;
        for (uint32_t i = 0; i < 0x1a && cont; ++i) {
            if (parts[i] != nullptr)
                cont = fn(parts[i]);
        }
    }
};

struct HeadPartContext {
    uint64_t pad0;
    uint64_t pad1;
    uint64_t name;
};

struct BodyPartOwner {
    TESRace** race;
    uint32_t* valueOut;
};

bool TESNPC_lambda_9a560339_operator_call(BodyPartOwner* owner, HeadPartContext* apObject) {
    bool result = true;
    uint32_t* valueOut = owner->valueOut;
    BGSBodyPartData* list = owner->race[0]->GetBodyPartData();
    list->ForEachPart([&](BGSBodyPart* data) -> bool {
        result = data->name != apObject->name;
        if (!result)
            *valueOut = data->type;
        return result;
    });
    return result;
}
}   // namespace ns_TESNPC_lambda_9a560339_operator_call

// @f4 0x1405c34e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESNPC_lambda_9048c390_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESNPC_lambda_9048c390_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_9048c390_operator_call

// @f4 0x1405c3560  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESNPC_lambda_a2aed6b5_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_a2aed6b5_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_a2aed6b5_operator_call

// @f4 0x1405c35e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESNPC_lambda_d9cfe4d5_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_d9cfe4d5_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_d9cfe4d5_operator_call

// @f4 0x1405c3660  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESNPC_lambda_703fb4a3_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_703fb4a3_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_703fb4a3_operator_call

// @f4 0x1405c36e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESNPC_lambda_af4f023f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_af4f023f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_af4f023f_operator_call

// @f4 0x1405c3760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESNPC_lambda_1e85a525_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_1e85a525_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_1e85a525_operator_call

// @f4 0x1405c37f0  shared/tesforms/objects/BGSMod_Bridge.h:107
namespace ns_TESNPC_lambda_01f69bba_operator_call {
struct ContainerSlot {
    void* value;
};

struct HandlerContainer {
    ContainerSlot* first;
    ContainerSlot* second;
};

struct StatusObject {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint16_t unkC0;
    uint8_t unkC2;
};

struct IndexObject {
    uint64_t unk00;
    uint32_t index;
    uint32_t unk0c;
};

typedef void (*HandlerFunc)(void* first, IndexObject* context, void* second);
typedef void (*HandlerCallFunc)(void* first, IndexObject* context, void* second, void* extra);

extern HandlerFunc BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[];

int TESNPC_lambda_01f69bba_operator_call(HandlerContainer* container, StatusObject* apMod, IndexObject* arProp, void* acRank)
{
    if (apMod != 0) {
        uint8_t flag = apMod->unkC2;
        if (flag != 0 && flag != 0x2d)
            return BSContainer::Continue;
    }

    uint32_t index = arProp->index & 0x7ff;
    if (index >= 6)
        return BSContainer::Continue;

    HandlerFunc handler = BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[(uint64_t)index * 6];
    if (handler == 0)
        return BSContainer::Continue;

    ((HandlerCallFunc)handler)(container->first->value, arProp, container->second->value, acRank);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_01f69bba_operator_call

// @f4 0x1405c3880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_1d7565dc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESNPC_lambda_1d7565dc_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESNPC_lambda_1d7565dc_operator_call

// @f4 0x1405c38a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_1d7565dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESNPC_lambda_1d7565dc_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESNPC_lambda_1d7565dc_helper_func_cdecl

// @f4 0x1405c38f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_5ae331fd_operator_call {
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

bool TESNPC_lambda_5ae331fd_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_5ae331fd_operator_call

// @f4 0x1405c3940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_5ae331fd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESNPC_lambda_5ae331fd_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESNPC_lambda_5ae331fd_helper_func_cdecl

// @f4 0x1405c39e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_ccff83c5_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool TESNPC_lambda_ccff83c5_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_ccff83c5_operator_call

// @f4 0x1405c3a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_ccff83c5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESNPC_lambda_ccff83c5_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_ccff83c5_helper_func_cdecl

// @f4 0x1405c3af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_c47771f7_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESNPC_lambda_c47771f7_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_c47771f7_operator_call

// @f4 0x1405c3b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_c47771f7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESNPC_lambda_c47771f7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESNPC_lambda_c47771f7_helper_func_cdecl

// @f4 0x1405c3ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_47654ae8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESNPC_lambda_47654ae8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESNPC_lambda_47654ae8_operator_call

// @f4 0x1405c3bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_47654ae8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESNPC_lambda_47654ae8_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESNPC_lambda_47654ae8_helper_func_cdecl

// @f4 0x1405c3bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_f76362ca_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESNPC_lambda_f76362ca_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESNPC_lambda_f76362ca_operator_call

// @f4 0x1405c3c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESNPC_lambda_f76362ca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESNPC_lambda_f76362ca_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESNPC_lambda_f76362ca_helper_func_cdecl

// @f4 0x1405c3cb0  game/ai/AIProcess.h:1441
namespace ns_TESNPC_lambda_ed01a8b5_operator_call {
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
}   // namespace ns_TESNPC_lambda_ed01a8b5_operator_call

// @f4 0x1405c3cf0  game/ai/AIProcess.h:1453
namespace ns_TESNPC_lambda_161bbcd6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESNPC_lambda_161bbcd6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_161bbcd6_operator_call

// @f4 0x1405c3d30  shared/ai/ActorValue.h:345
namespace ns_TESNPC_lambda_2b5e59b9_operator_call {
// src: PC_PDB_2019 0x1405c3d30 (declaration types; members are read and written at byte offsets)

void BGSPropertySheet_SetPropertyValue(uint8_t*, uint8_t*, float);

uint32_t TESNPC_lambda_2b5e59b9_operator_call(uint8_t* self, uint8_t* apForm)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    if (((uint64_t)apForm != (uint64_t)0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) != 0xa)) {
            if ((*(uint32_t*)(apForm + 0x170) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)))) {
                if (((uint8_t)((uint8_t)(*(uint32_t*)(apForm + 0x16c) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    BGSPropertySheet_SetPropertyValue((uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) + (uint64_t)0x1a0), apForm, 0.0f);
                }
            }
        } else {
            t0 = *(uint32_t*)(apForm + 0x16c);
            if (((uint8_t)((uint8_t)(t0 >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                t1 = *(uint64_t*)(self + 0x8);
                t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
                BGSPropertySheet_SetPropertyValue((uint8_t*)(t2 + (uint64_t)0x1a0), apForm, 0.0f);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_2b5e59b9_operator_call

// @f4 0x1405c3da0  shared/ai/ActorValue.h:345
namespace ns_TESNPC_lambda_42c641d7_operator_call {
class ActorValueInfo {
public:
    uint8_t unk000[0x16c];
    uint32_t uiFlags;           // 0x16c
    uint32_t eSkillType;        // 0x170

    bool IsHidden() const { return ((uiFlags >> 1) & 1) != 0; }
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);
};

struct NPCSkillData {
    uint8_t unk00[0x12];
    uint8_t ucSkillValues[1];   // 0x12
};

class TESNPC {
public:
    uint8_t unk000[0x1a0];
    BGSPropertySheet PropertySheet; // 0x1a0
};

// The values the skill loader walks through.
struct SkillLoadState {
    TESNPC* pNPC;               // 0x00
    NPCSkillData* pData;        // 0x08
    uint32_t* pIndex;           // 0x10
};

enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

// Closure of the per-actor-value lambda in the NPC skill loader.
struct LoadSkillFunctor {
    const uint32_t* pSkillType;     // 0x00
    SkillLoadState* pState;         // 0x08

    ForEachResult TESNPC_lambda_42c641d7_operator_call(ActorValueInfo* apForm);
};

// Sets one skill value from the loaded data for each matching actor value.
ForEachResult LoadSkillFunctor::TESNPC_lambda_42c641d7_operator_call(ActorValueInfo* apForm)
{
    if (apForm) {
        uint32_t skillType = *pSkillType;
        if ((skillType == 10 || apForm->eSkillType == skillType) && !apForm->IsHidden()) {
            SkillLoadState* state = pState;
            float value = state->pData->ucSkillValues[(*state->pIndex)++];
            state->pNPC->PropertySheet.SetPropertyValue(*apForm, value);
        }
    }
    return FOR_EACH_CONTINUE;
}
}   // namespace ns_TESNPC_lambda_42c641d7_operator_call

// @f4 0x1405c3e20  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_TESNPC_lambda_0af681fb_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int TESNPC_lambda_f273d939_operator_call(void*, void*);
int TESNPC_lambda_0af681fb_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return TESNPC_lambda_f273d939_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_0af681fb_operator_call

// @f4 0x1405c3ea0  shared/extradata/BGSObjectInstanceExtra.h:212
namespace ns_TESNPC_lambda_fee5c5e4_operator_call {
// src: reasoned. A lambda body from TESNPC.cpp, written as a plain function over its by-reference captures:
// for each entry it notes which of the two entry kinds it has seen, and for entries of the wanted kind
// (3 = any) it runs the handler registered for the entry's type, unless the form is of the wrong kind.

class TESForm;

// One entry: the low 11 bits of the packed word are its type, the next two bits its kind.
struct PackedEntry
{
    enum
    {
        kTypeMask = 0x7FF,
        kKindShift = 11,
        kKindMask = 3,
        kKindAny = 3
    };

    unsigned int GetType() const { return uiPacked & kTypeMask; }
    unsigned int GetKind() const { return (uiPacked >> kKindShift) & kKindMask; }

    void* pData;            // 00
    unsigned int uiPacked;  // 08
};

// The handler table, one 0x30-byte record per entry type.
typedef void (*EntryHandler)(void* apTarget, PackedEntry* apEntry, void* apSource, bool abFlag);
struct EntryHandlerRecord
{
    EntryHandler pHandler;  // 00
    void* pUnused[5];
};
extern EntryHandlerRecord BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[6];

// The form whose kind byte (+0xc2) filters the handlers.
class TESForm
{
public:
    char unk00[0xc2];
    unsigned char ucKind;   // c2
};

// The captures of the enclosing lambda that this one reaches through.
struct OuterCaptures
{
    void** ppTarget;    // 00
    void** ppSource;    // 08
};

struct Captures
{
    unsigned int* puiWantedKind;    // 00
    bool* pbSawKind1;               // 08
    bool* pbSawKind2;               // 10
    OuterCaptures* pOuter;          // 18
    TESForm** ppForm;               // 20
    bool* pbFlag;                   // 28
};

int TESNPC_lambda_fee5c5e4_operator_call(Captures* apCaptures, PackedEntry* arProp)
{
    if (*apCaptures->puiWantedKind != PackedEntry::kKindAny)
    {
        unsigned int uiKind = arProp->GetKind();
        if (uiKind == 1)
            *apCaptures->pbSawKind1 = true;
        else if (uiKind == 2)
            *apCaptures->pbSawKind2 = true;
    }

    unsigned int uiWanted = *apCaptures->puiWantedKind;
    if (uiWanted == PackedEntry::kKindAny || arProp->GetKind() == uiWanted)
    {
        bool bFlag = *apCaptures->pbFlag;
        TESForm* pForm = *apCaptures->ppForm;
        OuterCaptures* pOuter = apCaptures->pOuter;
        if (!pForm || !pForm->ucKind || pForm->ucKind == 0x2d)
        {
            unsigned int uiType = arProp->GetType();
            if (uiType < 6)
            {
                EntryHandler pHandler = BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[uiType].pHandler;
                if (pHandler)
                    pHandler(*pOuter->ppTarget, arProp, *pOuter->ppSource, bFlag);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_fee5c5e4_operator_call

// @f4 0x1405c4040  shared/extradata/BGSObjectInstanceExtra.h:289
namespace ns_TESNPC_lambda_3fd26022_operator_call {
struct VisitContext;

// Visited item; its list lives at 0x88 and its category at 0xc5.
struct VisitedItem
{
    uint8_t headerData[0x88];
    uint8_t list[0x3d];  // 0x88
    uint8_t category;    // 0xc5
};

// Captured state of the visitor: an optional category filter plus the slots it reports through.
struct CategoryVisitor
{
    const bool* filterEnabled;
    const uint8_t* category;      // 0x08
    VisitedItem** current;        // 0x10
    bool* currentFlag;            // 0x18
    VisitContext* context;        // 0x20
};

void BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(void* list, VisitContext* context);

// Visits one item: when it passes the filter, publishes it, processes its list, then clears the current item.
uint32_t TESNPC_lambda_3fd26022_operator_call(CategoryVisitor* visitor, VisitedItem* arMod, uint32_t index, bool acRank)
{
    if (!*visitor->filterEnabled || arMod->category == *visitor->category)
    {
        *visitor->current = arMod;
        *visitor->currentFlag = acRank;
        BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(arMod->list, visitor->context);
        *visitor->current = 0;
        *visitor->currentFlag = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_3fd26022_operator_call

// @f4 0x1405c4110  game/ai/AIProcess.h:1441
namespace ns_TESNPC_lambda_caa849f6_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESNPC_lambda_caa849f6_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_caa849f6_operator_call

// @f4 0x1405c41d0  shared/extradata/BGSObjectInstanceExtra.h:190
namespace ns_TESNPC_lambda_31775d25_operator_call {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(WorkSection* section, void* context);

int TESNPC_lambda_31775d25_operator_call(WorkerContext* context, WorkItem* arMod, WorkRequest* arData)
{
    if (arData->skip)
        return BSContainer::Continue;

    if (*context->active)
    {
        const bool selected = ((arMod->flags >> 7) & 1) != 0;
        if (selected)
            return BSContainer::Continue;
    }

    uint8_t priority = arData->priority;
    WorkState* state = context->state;
    if (*state->inUse && arMod->ownerId != *state->ownerId)
        return BSContainer::Continue;

    *state->current = arMod;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(&arMod->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_31775d25_operator_call

// @f4 0x1405c4270  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_TESNPC_lambda_b05b8bcf_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t TESNPC_lambda_14c9fea1_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = TESNPC_lambda_14c9fea1_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t TESNPC_lambda_b05b8bcf_operator_call(const Entry* entry);
};

int32_t EntryVisitor::TESNPC_lambda_b05b8bcf_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_TESNPC_lambda_b05b8bcf_operator_call

// @f4 0x1405c42f0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_TESNPC_lambda_2a6cbed1_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int TESNPC_lambda_31775d25_operator_call(void* object, void* found, uint32_t* source);

int TESNPC_lambda_2a6cbed1_operator_call(void** object, uint32_t* arData)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (found != NULL)
        return TESNPC_lambda_31775d25_operator_call(*object, found, arData);
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_2a6cbed1_operator_call

// @f4 0x1405c4340  bssystem/BSBasicStreamer.h:141
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3 {
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* self, const uint8_t* aValue)
{
    const uint8_t* p = aValue + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3

// @f4 0x1405c43c0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_NiAVObject_6 {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


Object2* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(void*, void*);

int BSTObjectArena_Add_NiAVObject_6(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        NiRefObject* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m_uiRefCount);
        if (count0 == 0)
        {
            value3->DeleteThis();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject_6

// @f4 0x1405c4410  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSHeadPart_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF) {
        index = Push(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_BGSHeadPart_BSScrapArrayAllocator

// @f4 0x1405c44c0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSRelationship_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BGSRelationship_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BGSRelationship_BSTArrayHeapAllocator

// @f4 0x1405c4570  shared/tesforms/objects/BGSMod_Property.h:176
namespace ns_BGSMod_Property_Mod_Apply_short {
struct Arg2;
struct Arg1;

struct Arg2
{
	short u0;
};

struct Arg1
{
	short u0;
};

unsigned short BGSMod_Property_Mod_StepValue_int(unsigned __int64, unsigned int, unsigned int);

void BGSMod_Property_Mod_Apply_short(unsigned __int64 auiArg0, Arg1* arData, Arg2* arBaseData)
{
	unsigned short r0 = BGSMod_Property_Mod_StepValue_int(auiArg0, arData->u0, arBaseData->u0);
	unsigned __int64 v0 = r0;
	arData->u0 = (unsigned short)v0;
}
}   // namespace ns_BGSMod_Property_Mod_Apply_short

// @f4 0x1405c4590  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_TESNPC {
struct SortItem;

typedef int (*ItemCompare)(SortItem* const* a, SortItem* const* b);

struct SortArray
{
    void* allocator;            // 0x00
    SortItem** data;  // 0x08
};

static inline void SwapItems(SortItem** a, SortItem** b)
{
    SortItem* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_TESNPC(SortArray* arArray, ItemCompare arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    SortItem** pivot = &arArray->data[aiLowIndex];
    uint32_t i = aiLowIndex;
    uint32_t j = aiHighIndex;
    while (i < j)
    {
        while (i < j)
        {
            SortItem** items = arArray->data;
            if (arFunctor(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem** items = arArray->data;
            if (arFunctor(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems(&arArray->data[j], &arArray->data[i]);
    }
    SwapItems(&arArray->data[j], &arArray->data[aiLowIndex]);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_TESNPC

// @f4 0x1405c4660  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_TESNPC {
uint32_t ArrayPartitionRecursive_TESNPC(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_TESNPC(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_TESNPC(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESNPC(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESNPC

// @f4 0x1405c4710  shared/tesforms/character/TESNPC.cpp:7434
namespace ns_CheckUpSceneGraph_lambda_9a560339 {
struct SceneObject
{
    void* vtable;
    uint32_t referenceCount;
    const char* name;
    void* controller;
    void* extraData;
    SceneObject* parent;
};

struct NodeSearch;

bool TESNPC_lambda_9a560339_operator_call(NodeSearch* search, const SceneObject* node);

SceneObject* CheckUpSceneGraph_lambda_9a560339(SceneObject* apObject, NodeSearch* TFunc)
{
    SceneObject* result = 0;
    if (apObject)
    {
        result = TESNPC_lambda_9a560339_operator_call(TFunc, apObject) ? CheckUpSceneGraph_lambda_9a560339(apObject->parent, TFunc) : apObject;
    }
    return result;
}
}   // namespace ns_CheckUpSceneGraph_lambda_9a560339

// @f4 0x1405c4770  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BGSCharacterMorph {
// A node in the managed list; its successor link sits at offset 0x30.
struct ListNode {
    char pad[0x30];
    ListNode* next;
};

// The owning container: a lock word, a held block, and the list head.
struct Owner {
    char pad0[8];
    uint32_t field8;
    uint32_t padC;
    void* field10;
    ListNode* head;
};

void BSTBTreePolicy_ClearNode_BGSCharacterMorph(Owner* self, void* block, void* arg, bool flag);
void BSTObjectArenaScrapAlloc_Deallocate(Owner* self, ListNode* node);

void BSTBTreePolicy_ClearEachImpl_BGSCharacterMorph(Owner* self, void* arFunctor, bool abFreeMemory) {
    BSTBTreePolicy_ClearNode_BGSCharacterMorph(self, &self->field10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        ListNode* node = self->head;
        while (node) {
            ListNode* old = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(self, old);
        }
    }
    self->field8 = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BGSCharacterMorph

// @f4 0x1405c47d0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BGSCharacterMorph {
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
void BSTBTreePolicy_ClearNode_BGSCharacterMorph(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BGSCharacterMorph(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BGSCharacterMorph(owner, child, arFunctor, abFreeMemory);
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
}   // namespace ns_BSTBTreePolicy_ClearNode_BGSCharacterMorph

// @f4 0x1405c48d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor {
struct ScatterEntry
{
    unsigned int key;
    float value;
    ScatterEntry* next;
};

struct ExtractValueFunctor
{
    float* pValue;
    bool operator()(const float& v) { *pValue = v; return true; }
};

struct ScatterKernel
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    bool BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(ScatterEntry* apTable, unsigned int auiHashValue,
                       const unsigned int& arKey, ExtractValueFunctor& arFunctor);
};

// addr: 0x1405c48d0
// src: PC_PDB_2019 0x1405c48d0
// src: public symbol name, PC_PDB_2019 0x1405c48d0
bool ScatterKernel::BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(ScatterEntry* apTable, unsigned int auiHashValue,
                                            const unsigned int& arKey, ExtractValueFunctor& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry* pPrev = 0;
            do {
                if (pEntry->key == arKey) {
                    bRemoved = arFunctor(pEntry->value);
                    if (bRemoved) {
                        ScatterEntry* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            pEntry->next = 0;
                        } else {
                            pEntry->next = 0;
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor

// @f4 0x1405c49b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart {
struct ScatterTableEntry
{
    uint64_t key;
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
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart

// @f4 0x1405c4a90  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor {
struct ScatterTableEntry
{
    uint64_t key;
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
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor

// @f4 0x1405c4b70  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph {
struct ScatterEntry {
    uint32_t key;
    uint32_t val;
    uint8_t padVal[32];
    ScatterEntry* next;
};

struct OutFunctor {
    uint32_t* outVal;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x1405c4b70
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, OutFunctor& arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            uint32_t k = arKey;
            ScatterEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    (void)arFunctor;
                    ScatterEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph

// @f4 0x1405c4c40  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float {
struct ScatterEntry {
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(ScatterTable* table, ScatterEntry* apTable, uint32_t auiHashValue,
                   const void* const& arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[size_t(table->capacity - 1) & size_t(auiHashValue)];
        if (entry->next) {
            const void* wanted = arKey;
            ScatterEntry* previous = 0;
            do {
                if (entry->key == wanted) {
                    ScatterEntry* successor = entry->next;
                    removed = true;
                    if (successor == table->chainEnd) {
                        if (previous)
                            previous->next = table->chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), successor, sizeof(*entry));
                        successor->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float

// @f4 0x1405c4d10  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0ff3e5d8 {
extern "C" {
    int __fastcall TESNPC_lambda_0ff3e5d8_operator_call(void* ctx, uint32_t key, float val, bool* removeFlag);
    void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry {
    uint32_t key;
    float val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;
    void ForEachRemovable(void* ctx);
};

// Iterates scatter-table float entries with a visitor callback and erases flagged items.
// src: PC_PDB_2019 0x1405c4d10
void Table::ForEachRemovable(void* aFunctor) {
    Entry* cur = 0;
    Entry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    while (cur != end2 && cont == 1) {
        bool bshouldDelete = false;
        cont = TESNPC_lambda_0ff3e5d8_operator_call(aFunctor, cur->key, cur->val, &bshouldDelete);
        if (bshouldDelete) {
            Entry* next = cur->next;
            if (next) {
                Entry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    Entry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0ff3e5d8

// @f4 0x1405c4e80  bscore/BSTScatterTable.h:1181
extern "C" {
void* __fastcall TESRace_GetMorphSlider(void* owner, uint32_t key);
void* __fastcall TESRace_GetMorphPreset(void* owner, uint32_t key);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1405c4e80
    void PruneMissingMorphs(void*** ctx);
};
void IterTable::PruneMissingMorphs(void*** ctx) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        if (!TESRace_GetMorphSlider(**ctx, k) && !TESRace_GetMorphPreset(**ctx, k)) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}

// @f4 0x1405c5110  bscore/BSTArray.inl:166
namespace ns_BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(float* item) : item(item) {}
    float& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    float* item;
};

class Unknown_Array;

// FloatArray::SetSize.  src: f4decomp_symbols.json
bool BSTArray_float_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);

// A BSTArray<float> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        float* first = nullptr;
        if (size) {
            first = static_cast<float*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        float* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<float*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    float& operator[](uint32_t index) { return static_cast<float*>(data)[index]; }

    // Copies every value of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(Unknown_Array& arDestArray);
};

bool Unknown_Array::BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_float_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(float))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(float));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) float(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator

// @f4 0x1405c5290  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_TESBoundObject {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_TESBoundObject(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = arDestArray->size;
        for (auto& item : *source) {
            if (i < count) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_TESBoundObject

// @f4 0x1405c5420  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_float {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor_uint_float(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo_float(Container* self, Container* arRhs)
{
    if (self == arRhs)
        return;

    Entry* entry = arRhs->inner.data;
    if (entry != 0) {
        uint32_t count = arRhs->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_uint_float(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        arRhs->inner.count = 0;
    }

    uint32_t count = arRhs->inner.count;
    arRhs->inner.count10 = count;
    arRhs->inner.count14 = count;
    Container* temp = arRhs;
    BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable(&self->inner, &temp);
}
}   // namespace ns_BSTHashMapBase_CopyTo_float

// @f4 0x1405c54c0  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_BGSCharacterMorph {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc];
    int mc;
    int m10;
    int m14;
    uint8_t pad18[0x10];
    void* m28;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct StackObj40
{
    void* m0;
};

void BSTScatterTableKernel_NoOpFunctor_Transform(void*, void*);
void BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform(void*, void*);

void BSTHashMapBase_CopyTo_BGSCharacterMorph(Object3* arRhs, Object* apArg1)
{
    StackObj40 tmp;
    if ((void*)arRhs != apArg1)
    {
        if (apArg1->m28 != 0)
        {
            if (apArg1->mc != 0)
            {
                Object2* cur = (Object2*)apArg1->m28;
                int i = apArg1->mc;
                do
                {
                    --i;
                    if (cur->m28 != 0)
                    {
                        BSTScatterTableKernel_NoOpFunctor_Transform(cur, (uint8_t*)cur + 4);
                        cur->m28 = 0;
                    }
                    cur = (Object2*)((uint8_t*)cur + 0x30);
                } while (i != 0);
            }
        }
        else
        {
            apArg1->mc = 0;
        }
        apArg1->m10 = apArg1->mc;
        apArg1->m14 = apArg1->mc;
        tmp.m0 = apArg1;
        BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform((uint8_t*)arRhs + 8, &tmp);
    }
}
}   // namespace ns_BSTHashMapBase_CopyTo_BGSCharacterMorph

// @f4 0x1405c5560  bscore/bstarrayalg.h:197
namespace ns_Find_MenuOpenCloseEvent_ArrayEqualFunctor {
struct Object;

struct ObjectArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

int32_t Find_MenuOpenCloseEvent_ArrayEqualFunctor(const ObjectArray* arArray, Object* const& arValue, uint32_t aiStartIndex)
{
    const uint32_t count = arArray->count;
    int32_t found = -1;
    for (uint32_t index = aiStartIndex; index < count && found == -1; ++index)
    {
        if (arArray->entries[index] == arValue)
            found = static_cast<int32_t>(index);
    }
    return found;
}
}   // namespace ns_Find_MenuOpenCloseEvent_ArrayEqualFunctor

// @f4 0x1405c55b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MenuOpenCloseEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MenuOpenCloseEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MenuOpenCloseEvent

// @f4 0x1405c5600  bscore/bstarrayalg.h:197
int32_t Find_BGSHeadPart_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x1405c5650  bscore/bstarrayalg.h:197
namespace ns_Find_BGSHeadPart_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSHeadPart_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSHeadPart_ArrayEqualFunctor

// @f4 0x1405c56a0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_TESNPC {
struct Entry;

struct EntryList
{
    const void* dispatchTable;
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_TESNPC(const EntryList* arArray, Entry* const& arValue)
{
    const uint32_t count = arArray->count;
    uint32_t found = uint32_t(-1);
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (found != uint32_t(-1))
                break;
            Entry* const* entry = reinterpret_cast<Entry* const*>(
                reinterpret_cast<const uint8_t*>(arArray->entries) + offset);
            if (*entry == arValue)
                found = index;
            ++index;
            offset += sizeof(Entry*);
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_TESNPC

// @f4 0x1405c56f0  bscore/bstarrayalg.h:215
int32_t Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_uint(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x1405c5740  bscore/bstarrayalg.h:215
namespace ns_Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint(void* const& value, uint32_t first) const;
};

uint32_t PointerArray::Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint(void* const& arValue, uint32_t aiStartIndex) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = aiStartIndex; index < count && found == uint32_t(-1); ++index)
    {
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint

// @f4 0x1405c5790  bscore/bstarrayalg.h:197
namespace ns_Find_BGSRelationship {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSRelationship(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSRelationship

// @f4 0x1405c57e0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSRelationship_BSTArrayHeapAllocator_BGSRelationship {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSRelationship_BSTArrayHeapAllocator_BGSRelationship(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSRelationship_BSTArrayHeapAllocator_BGSRelationship

// @f4 0x1405c5830  bscore/bstarrayalg.h:226
namespace ns_Find_BSGeometry_6 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    void* items[6];
    Block* next;
};

struct SegmentIterator {
    void** current;
    Block* block;

    SegmentIterator(void** position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedArray* arObjectArena, const void** arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    Block* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_BSGeometry_6

// @f4 0x1405c5900  bscore/bstarrayalg.h:226
namespace ns_Find_NiNode_6 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    void* items[6];
    Block* next;
};

struct SegmentIterator {
    void** current;
    Block* block;

    SegmentIterator(void** position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedArray* arObjectArena, const void** arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    Block* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_NiNode_6

// @f4 0x1405c59f0  bscore/bstarrayalg.h:197
namespace ns_Find_TESNPC {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESNPC(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESNPC

// @f4 0x1405c5b40  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FindMinMaxRelationships {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// src: PC_PDB_2019 (class and field names)
struct FindMinMaxRelationships {
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship) {
            const int iValue = BGSRelationship::GetRelationshipValue(apRelationship->GetRelationshipLevel());
            if (iValue > iBest) {
                iBest = iValue;
                pBest = apRelationship;
            }
            if (iValue < iWorst) {
                iWorst = iValue;
                pWorst = apRelationship;
            }
        }
        return BSContainer::Continue;
    }

    const BGSRelationship* pBest;
    int iBest;
    const BGSRelationship* pWorst;
    int iWorst;
};

// src: PC_PDB_2019 0x1405c5b40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach(FindMinMaxRelationships&);
}   // namespace ns_BSTArray_ForEach_FindMinMaxRelationships

// @f4 0x1405c5bd0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_MakeFriendanEnemyofPlayerfunctor {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESNPC;

class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL { kLevel6 = 6 };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);

    char pad[0x28];
    TESNPC* pNPC;   // 0x28
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

extern Actor* pPlayer_2;

struct MakeFriendanEnemyofPlayerfunctor
{
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship && apRelationship->GetRelationshipLevel() <= 3)
        {
            TESNPC* pNPC = apRelationship->pNPC;
            BGSRelationship::SetRelationshipLevel(pNPC, pPlayer_2->GetNPC(), (BGSRelationship::RELATIONSHIP_LEVEL)6);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1405c5bd0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach<MakeFriendanEnemyofPlayerfunctor>(MakeFriendanEnemyofPlayerfunctor& functor)
{
    BGSRelationship** it = begin();
    BGSRelationship** last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_MakeFriendanEnemyofPlayerfunctor

// @f4 0x1405c5c60  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor {
class Item;

class MergeHeadPartsFunctor
{
public:
    uint32_t TESNPCHelper_MergeHeadPartsFunctor_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor(MergeHeadPartsFunctor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor(MergeHeadPartsFunctor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->TESNPCHelper_MergeHeadPartsFunctor_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor

// @f4 0x1405c5cd0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_BGSHeadPart {
struct Item;
struct Context;

uint32_t TESNPCHelper_MergeHeadPartsFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_BGSHeadPart(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESNPCHelper_MergeHeadPartsFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSHeadPart

// @f4 0x1405c5d40  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList {
class Item;

class RemovePartsFromList
{
public:
    uint32_t RemovePartsFromList_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList(RemovePartsFromList* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList(RemovePartsFromList* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->RemovePartsFromList_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList

// @f4 0x1405c5db0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int TESNPC_lambda_f273d939_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return TESNPC_lambda_f273d939_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb

// @f4 0x1405c5e40  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_0af681fb {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_0af681fb(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_0af681fb(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_0af681fb

// @f4 0x1405c5f50  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_978094a8 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_978094a8(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_978094a8

// @f4 0x1405c5fd0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e {
class Node;

extern "C" void TESNPC_RemoveHeadPart(void* object, Node* element, uint8_t flag);

class NodeArray
{
public:
    uint32_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e(NodeArray* functor)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        TESNPC_RemoveHeadPart(*(void**)functor, *current, 1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e

// @f4 0x1405c6040  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_fdc2ba58 {
struct Form;
struct FormVisitor;

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Form** Iterator(uint32_t index) const
    {
        Form** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

struct FormVisitorRef
{
    FormVisitor* visitor;
};

void TESNPC_AddHeadPart(FormVisitor* visitor, Form* form, bool includeChildren,
                    uint32_t depth, bool includeDisabled);

uint32_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_fdc2ba58(const FormArray* forms, const FormVisitorRef* functor)
{
    Form** current = forms->Iterator(0);
    Form** end = forms->Iterator(forms->count);
    for (; current != end; ++current)
        TESNPC_AddHeadPart(functor->visitor, *current, true, 0, true);

    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_fdc2ba58

// @f4 0x1405c60b0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_52269e97 {
class TESForm {}; // Partial base declaration.
class ActorValueInfo;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType { kType5 = 5, kAllTypes = 10 };
    template <class F> static void ForEachActorValue(const F& arFunctor, AVType aeType);

    // Partial layout: one ActorValueInfo* per named actor value, then unnamed fields up to the array.
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    uint64_t uiUnknown3C0; // meaning unknown
    uint64_t uiUnknown3C8; // meaning unknown
    uint64_t uiUnknown3D0; // meaning unknown
    uint64_t uiUnknown3D8; // meaning unknown
    uint64_t uiUnknown3E0; // meaning unknown
    uint64_t uiUnknown3E8; // meaning unknown
    uint64_t uiUnknown3F0; // meaning unknown
    uint64_t uiUnknown3F8; // meaning unknown
    uint64_t uiUnknown400; // meaning unknown
    uint64_t uiUnknown408; // meaning unknown
    uint64_t uiUnknown410; // meaning unknown
    uint64_t uiUnknown418; // meaning unknown
    uint64_t uiUnknown420; // meaning unknown
    uint64_t uiUnknown428; // meaning unknown
    uint64_t uiUnknown430; // meaning unknown
    BSTArray<ActorValueInfo*> type5Values; // name guessed
};

class ActorValueInfo : public TESForm
{
public:
    bool HasFlag(unsigned int bit) const { return ((uFlags >> bit) & 1) != 0; } // name guessed
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    uint64_t uiUnknown68; // meaning unknown
    uint64_t uiUnknown70; // meaning unknown
    uint64_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    uint64_t uiUnknownC8; // meaning unknown
    uint64_t uiUnknownD0; // meaning unknown
    uint64_t uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    uint64_t uiUnknownE8; // meaning unknown
    uint64_t uiUnknownF0; // meaning unknown
    uint64_t uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint32_t uiUnknown168; // meaning unknown
    uint32_t uFlags;
    ActorValue::AVType eAVType;
};

class TESDataHandler
{
public:
    // Partial layout: one array per form type, starting at +0x68 in the full class.
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    BSTArray<TESForm*> formArrays[159];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // pinstanceS

class BGSPropertySheet
{
public:
    void SetPropertyValue(const ActorValueInfo&, float);
};

// Partial layout: the property sheet sub-object is at +0x1A0 in the full class.
class TESNPC
{
public:
    uint64_t uiUnknown000; // meaning unknown
    uint64_t uiUnknown008; // meaning unknown
    uint64_t uiUnknown010; // meaning unknown
    uint64_t uiUnknown018; // meaning unknown
    uint64_t uiUnknown020; // meaning unknown
    uint64_t uiUnknown028; // meaning unknown
    uint64_t uiUnknown030; // meaning unknown
    uint64_t uiUnknown038; // meaning unknown
    uint64_t uiUnknown040; // meaning unknown
    uint64_t uiUnknown048; // meaning unknown
    uint64_t uiUnknown050; // meaning unknown
    uint64_t uiUnknown058; // meaning unknown
    uint64_t uiUnknown060; // meaning unknown
    uint64_t uiUnknown068; // meaning unknown
    uint64_t uiUnknown070; // meaning unknown
    uint64_t uiUnknown078; // meaning unknown
    uint64_t uiUnknown080; // meaning unknown
    uint64_t uiUnknown088; // meaning unknown
    uint64_t uiUnknown090; // meaning unknown
    uint64_t uiUnknown098; // meaning unknown
    uint64_t uiUnknown0A0; // meaning unknown
    uint64_t uiUnknown0A8; // meaning unknown
    uint64_t uiUnknown0B0; // meaning unknown
    uint64_t uiUnknown0B8; // meaning unknown
    uint64_t uiUnknown0C0; // meaning unknown
    uint64_t uiUnknown0C8; // meaning unknown
    uint64_t uiUnknown0D0; // meaning unknown
    uint64_t uiUnknown0D8; // meaning unknown
    uint64_t uiUnknown0E0; // meaning unknown
    uint64_t uiUnknown0E8; // meaning unknown
    uint64_t uiUnknown0F0; // meaning unknown
    uint64_t uiUnknown0F8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint64_t uiUnknown168; // meaning unknown
    uint64_t uiUnknown170; // meaning unknown
    uint64_t uiUnknown178; // meaning unknown
    uint64_t uiUnknown180; // meaning unknown
    uint64_t uiUnknown188; // meaning unknown
    uint64_t uiUnknown190; // meaning unknown
    uint64_t uiUnknown198; // meaning unknown
    BGSPropertySheet kPropertySheet;
};

// The lambda in TESNPC.cpp that clears one property; it captures the TESNPC (this).
class lambda_52269e97c076955c498720647ab1a299
{
public:
    void operator()(const ActorValueInfo& arInfo) const
    {
        pThis->kPropertySheet.SetPropertyValue(arInfo, 0.0f);
    }

    TESNPC* pThis;
};

// src: PC_PDB_2019 0x1405c60b0
template <>
void ActorValue::ForEachActorValue<lambda_52269e97c076955c498720647ab1a299>(const lambda_52269e97c076955c498720647ab1a299& arFunctor, AVType aeType)
{
    if (aeType == kType5)
    {
        auto& values = QInstance().type5Values;
        for (auto it = values.begin(), end = values.end(); it != end; ++it)
        {
            if (*it)
                arFunctor(**it);
        }
    }
    else
    {
        const unsigned int actorValueInfoFormType = 98;
        auto& forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[actorValueInfoFormType];
        for (auto it = forms.begin(), end = forms.end(); it != end; ++it)
        {
            ActorValueInfo* info = static_cast<ActorValueInfo*>(*it);
            if (info && (aeType == kAllTypes || info->eAVType == aeType) &&
                !info->HasFlag(1))
                arFunctor(*info);
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_52269e97

// @f4 0x1405c61b0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_6cba09bc {
template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Item;

struct Settings {
    uint8_t unk000[0x438];
    Array<Item*> items;
};
Settings* BSTSingletonImplicit_ActorValue_QInstance();

struct TESNPC {
    uint8_t unk000[0x1a0];
    uint8_t values[8];
};
void BGSPropertySheet_SetPropertyValue(void* values, Item* item, float weight);

struct NPC_DATA_PERSIST {
    uint8_t unk00[0x12];
    uint8_t bytes[1];
};

struct Loader;
struct LoadCallback {
    int32_t* type;
    Loader* loader;
};
struct Queue;
extern Queue* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ForEachFormOfType_lambda_42c641d7(Queue* queue, int32_t id, LoadCallback* callback);

struct Loader {
    void ActorValue_ForEachActorValue_lambda_6cba09bc(int32_t type);

    TESNPC* graph;
    NPC_DATA_PERSIST* buffer;
    uint32_t* cursor;
};

// Reads one weight per item, or defers to the queue.
void Loader::ActorValue_ForEachActorValue_lambda_6cba09bc(int32_t aeType) {
    if (aeType == 5) {
        Settings* settings = BSTSingletonImplicit_ActorValue_QInstance();
        for (Array<Item*>::It it = settings->items.begin(), last = settings->items.end(); it != last; ++it) {
            Item* item = *it;
            if (item) {
                float weight = buffer->bytes[(*cursor)++];
                BGSPropertySheet_SetPropertyValue(graph->values, item, weight);
            }
        }
    } else {
        LoadCallback callback = { &aeType, this };
        TESDataHandler_ForEachFormOfType_lambda_42c641d7(BSTSingletonSDMBase_pinstanceS_TESDataHandler, AVIF_ID, &callback);
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_6cba09bc

// @f4 0x1405c6270  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_14c9fea1 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_14c9fea1(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_14c9fea1

// @f4 0x1405c62a0  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3fd26022 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3fd26022(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3fd26022

// @f4 0x1405c62d0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db

// @f4 0x1405c6450  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_20415c28 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class NiAVObject;
class NiNode;
class BSGeometry;
class BSGeometrySegmentData;
class BGSBodyPartData;


template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const
    {
        for (unsigned int i = 0; i < m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = m_kChildren.GetAt(i);
            if (pChild && aFunctor(pChild) == BSContainer::FER_STOP)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }

    unsigned char m_aucAVObjectData[0x120 - 0x30];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometrySegmentData
{
public:
    unsigned int GetNumPrimitives(unsigned int uiStart, unsigned int uiCount) const;
    void SetSegToZeroMap(unsigned int uiSegment) { uiSegToZeroMap = uiSegment; }

    unsigned char m_aucData[0x38];
    unsigned int uiSegToZeroMap;
};

class BSGeometry : public NiAVObject
{
public:
    virtual void VirtualSlot09();
    virtual void VirtualSlot0A();
    virtual void VirtualSlot0B();
    virtual void VirtualSlot0C();
    virtual void VirtualSlot0D();
    virtual void VirtualSlot0E();
    virtual void VirtualSlot0F();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot1A();
    virtual void VirtualSlot1B();
    virtual void VirtualSlot1C();
    virtual void VirtualSlot1D();
    virtual void VirtualSlot1E();
    virtual void VirtualSlot1F();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot2A();
    virtual void VirtualSlot2B();
    virtual void VirtualSlot2C();
    virtual void VirtualSlot2D();
    virtual void VirtualSlot2E();
    virtual void VirtualSlot2F();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot3A();
    virtual BSGeometrySegmentData* GetSegmentData() const;
};

class BGSBodyPart
{
public:
    BSFixedString NodeName;
    unsigned char m_aucData[0x120 - 8];
    unsigned char cGeometrySegmentIndex;
};

class BGSBodyPartData
{
public:
    template <class T>
    void ForEachPart(T& aFunctor) const
    {
        bool bContinue = true;
        for (unsigned int i = 0; i < 26 && bContinue; ++i)
        {
            if (pPartArray[i])
                bContinue = aFunctor(pPartArray[i]);
        }
    }

    unsigned char m_aucFormData[0x58];
    BGSBodyPart* pPartArray[26];
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class BoneExtraData : public NiExtraData
{
public:
    void* m_pOwner;
    NiAVObject* m_pBone;
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

struct FindSegmentForBone
{
    TESRace*& rpRace;
    int& riSegment;

    bool operator()(const NiAVObject* apObject) const
    {
        int& iSegment = riSegment;
        bool bNotFound = true;
        const BSFixedString& kBoneName = apObject->GetName();
        rpRace->GetBodyPartData()->ForEachPart([&](BGSBodyPart* apPart) -> bool
        {
            bNotFound = apPart->NodeName.pData != kBoneName.pData;
            if (!bNotFound)
                iSegment = apPart->cGeometrySegmentIndex;
            return bNotFound;
        });
        return bNotFound;
    }
};

// CheckUpSceneGraph: walks up from apObject while the functor asks to keep going
const NiAVObject* CheckUpSceneGraph_lambda_9a560339(const NiAVObject* apObject, const FindSegmentForBone& TFunc)
{
    if (!apObject)
        return 0;
    if (TFunc(apObject))
        return CheckUpSceneGraph_lambda_9a560339(apObject->GetParent(), TFunc);
    return apObject;
}

struct SetSegmentFromBodyPart
{
    TESRace*& rpRace;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry)
        {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && pSegmentData->GetNumPrimitives(0, 0xff))
            {
                BoneExtraData* pExtraData = (BoneExtraData*)pGeometry->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
                if (pExtraData)
                {
                    int iSegment = -1;
                    FindSegmentForBone kFindSegment = { rpRace, iSegment };
                    CheckUpSceneGraph_lambda_9a560339(pExtraData->m_pBone, kFindSegment);
                    if (iSegment >= 0)
                        pSegmentData->SetSegToZeroMap(iSegment > 0 ? iSegment : 0);
                }
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// NiNode::ForEachChild over the TESNPC body-part segment lambda
BSContainer::ForEachResult NiNode_ForEachChild_lambda_20415c28(const NiNode* apNode, const SetSegmentFromBodyPart& aFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_20415c28

// @f4 0x1405c65b0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_3566300a {
struct BSTriShape
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual BSTriShape* IsTriShape();
    uint64_t unk08Data;
    void* m_kName;
    uint8_t unk018[0x14C];
    uint16_t VertexCount;
};

struct NiNode
{
    uint8_t unk000[0x128];
    BSTriShape** m_kChildren_m_pBase;
    uint8_t unk130[0x2];
    uint16_t m_kChildren_m_usSize;
};

struct Target
{
    uint8_t unk000[0x10];
    void* key;
    uint8_t unk018[0x14C];
    uint16_t typeId;
};

struct Wrapper
{
    Target* target;
};

struct Context
{
    Wrapper* wrapper;
    BSTriShape** out;
};

uint32_t NiNode_ForEachChild_lambda_3566300a(NiNode* container, Context* aFunctor)
{
    uint32_t index = 0;
    uint32_t result = 1;
    do
    {
        if (index >= container->m_kChildren_m_usSize)
            break;
        BSTriShape* item = container->m_kChildren_m_pBase[index];
        if (item != 0)
        {
            if (item->m_kName == aFunctor->wrapper->target->key)
            {
                BSTriShape* match = item->IsTriShape();
                if (match != 0)
                {
                    if (match->VertexCount == aFunctor->wrapper->target->typeId)
                        *aFunctor->out = match;
                }
            }
            result = (*aFunctor->out == 0);
        }
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_3566300a

// @f4 0x1405c67e0  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f273d939 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t TESNPC_lambda_f273d939_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (TESNPC_lambda_f273d939_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f273d939

// @f4 0x1405c68a0  shared/tesforms/character/BGSHeadPart.h:140
namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_b294399e {
class BGSHeadPart;

class TESNPC
{
public:
    void RemoveHeadPart(BGSHeadPart* part, bool remove);
};

class BGSHeadPart
{
public:
    uint8_t unknown000[0x78];
    BGSHeadPart** ExtraParts_pBuffer;
    uint8_t unknown080[0x8];
    uint32_t ExtraParts_iSize;
public:
    void ForEachExtraHeadPart(TESNPC* const& character);
};

void BGSHeadPart::ForEachExtraHeadPart(TESNPC* const& t)
{
    BGSHeadPart** current = ExtraParts_iSize == 0 ? 0 : ExtraParts_pBuffer;
    BGSHeadPart** end = ExtraParts_iSize == 0 ? 0 : ExtraParts_pBuffer + ExtraParts_iSize;
    for (; current != end; ++current)
        t->RemoveHeadPart(*current, true);
}
}   // namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_b294399e

// @f4 0x1405c6910  shared/tesforms/character/BGSHeadPart.h:140
namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58 {
struct TESForm;

struct FormProcessor {
    void TESNPC_AddHeadPart(TESForm* form, bool a, uint32_t b, bool c);
};

struct FormIterator {
    __forceinline FormIterator() : position(0) {}
    __forceinline bool operator!=(const FormIterator& other) const {
        return position != other.position;
    }
    __forceinline FormIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline TESForm*& operator*() const {
        return *position;
    }

    TESForm** position;
};

struct BGSHeadPart {
    __forceinline FormIterator begin() {
        FormIterator it;
        if (count) {
            it.position = forms;
        }
        return it;
    }
    __forceinline FormIterator end() {
        FormIterator it;
        if (count) {
            it.position = forms + count;
        }
        return it;
    }

    void BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58(FormProcessor** processor);

    uint8_t unk00[0x78];
    TESForm** forms;
    uint64_t capacity;
    uint32_t count;
};

// Processes every form in the list.
void BGSHeadPart::BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58(FormProcessor** t) {
    for (TESForm* form : *this) {
        (*t)->TESNPC_AddHeadPart(form, true, 0, true);
    }
}
}   // namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58

// @f4 0x1405c6980  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_AddNpcsToListFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int AddNpcsToListFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && AddNpcsToListFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddNpcsToListFunctor

// @f4 0x1405c69f0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2b5e59b9 {
struct UpdateState;

struct SceneEntry
{
    unsigned char sceneState[0x16c];
    uint32_t flags;
    int32_t category;

    bool IsExcluded() const { return (flags >> 1) & 1; }
};

struct SceneObject
{
    unsigned char objectState[0x1a0];

    UpdateState* GetUpdateState()
    {
        return reinterpret_cast<UpdateState*>(this + 1);
    }
};

struct CategoryFilter
{
    int32_t category;
};

struct ApplyUpdate
{
    const CategoryFilter* filter;
    SceneObject* const* object;

    void Visit(SceneEntry* entry) const;
};
void BGSPropertySheet_SetPropertyValue(UpdateState* state, SceneEntry* entry, float weight);

inline void ApplyUpdate::Visit(SceneEntry* entry) const
{
    const int32_t anyCategory = 10;
    if (entry && (filter->category == anyCategory || entry->category == filter->category)
        && !entry->IsExcluded())
        BGSPropertySheet_SetPropertyValue((*object)->GetUpdateState(), entry, 0.0f);
}

struct SceneEntryArray
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    SceneEntry** IteratorAt(uint32_t index) const
    {
        SceneEntry** result = 0;
        if (count)
            result = entries + index;
        return result;
    }
};

struct TESDataHandler
{
    unsigned char groupState[0x68];
    SceneEntryArray groups[1];

    void TESDataHandler_ForEachFormOfType_lambda_2b5e59b9(int32_t group, const ApplyUpdate& update);
};

void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_2b5e59b9(int32_t aeType, const ApplyUpdate& arFunc)
{
    const SceneEntryArray& entries = groups[aeType];
    SceneEntry** current = entries.IteratorAt(0);
    SceneEntry** end = entries.IteratorAt(entries.count);
    while (current != end)
    {
        arFunc.Visit(*current);
        ++current;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2b5e59b9

// @f4 0x1405c6a90  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_3e80dd2d {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* ptr;

        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? nullptr : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? nullptr : static_cast<T*>(data) + size); }
};

struct TESForm {
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t pad1B[5];
};


struct TESNPC : TESForm {
    uint64_t unk20[9];
    TESActorBaseData actorBaseData;
};

TESForm* TESActorBaseData_GetTemplateForm(TESActorBaseData* actorBaseData, int32_t templateFlag);
void TESActorBaseData_SetCopiedTemplate(TESActorBaseData* actorBaseData, bool flag);

class TESDataHandler {
public:
    uint64_t unk00[13];
    BSTArray<TESForm*> formArrays[159];

    // src: reasoned
    void ResetNPCTemplateForms(int32_t formType, TESForm** target);
};

// src: reasoned
void TESDataHandler::ResetNPCTemplateForms(int32_t aeType, TESForm** arFunc) {
    for (TESForm* form : formArrays[aeType]) {
        if (form) {
            TESNPC* npc = (form->formType == 0x2d) ? static_cast<TESNPC*>(form) : nullptr;
            for (uint32_t i = 0; i < 13; ++i) {
                if (TESActorBaseData_GetTemplateForm(&npc->actorBaseData, i) == *arFunc) {
                    TESActorBaseData_SetCopiedTemplate(&npc->actorBaseData, false);
                    npc->actorBaseData.CopyFromTemplateForms(false);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_3e80dd2d

// @f4 0x1405c6b60  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_42c641d7 {
struct Item {
    uint8_t pad[0x16c];
    uint32_t flags;
    int32_t type;
};

struct InnerCtx {
    uint8_t* target;
    uint8_t* table;
    uint32_t* index;
};

struct Context {
    int32_t* filter;
    InnerCtx* inner;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(int idx, Context* ctx);

    uint8_t pad[0x68];
    ItemArray arrays[1];
};

void BGSPropertySheet_SetPropertyValue(void* a, Item* b, float c);

void Holder::Run(int aeType, Context* arFunc)
{
    for (Item* item : arrays[aeType]) {
        if (item) {
            int32_t f = *arFunc->filter;
            if (f == 10 || item->type == f) {
                bool bit = (item->flags >> 1) & 1;
                if (!bit) {
                    InnerCtx* inner = arFunc->inner;
                    float val = (inner->table + 0x12)[(*inner->index)++];
                    BGSPropertySheet_SetPropertyValue(inner->target + 0x1a0, item, val);
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_42c641d7

// @f4 0x1405c6c20  shared/tesforms/character/TESNPC.h:507
namespace ns_TESNPC_ForEachHeadPart_TESNPCHelper_MergeHeadPartsFunctor {
struct TESNPC {
    uint8_t pad0[0x2d0];
    void** pHeadPartsA;
    uint8_t pad2d8[0x10];
    uint8_t uiNumHeadParts;
    void ForEachHeadPart(void* target);
};

bool TESNPC_QUsingAlternateHeadPartList(TESNPC* c);
void** TESNPC_GetAlternateHeadPartList(TESNPC* c);
uint32_t TESNPC_GetAlternateHeadPartListSize(TESNPC* c);
uint32_t TESNPCHelper_MergeHeadPartsFunctor_operator_call(void* target, void* item);

void TESNPC::ForEachHeadPart(void* t)
{
    void** items = pHeadPartsA;
    uint32_t count = uiNumHeadParts;
    if (TESNPC_QUsingAlternateHeadPartList(this))
    {
        items = TESNPC_GetAlternateHeadPartList(this);
        count = TESNPC_GetAlternateHeadPartListSize(this);
    }
    uint32_t ok = 1;
    uint32_t i = 0;
    while (count != 0 && ok == 1)
    {
        ok = TESNPCHelper_MergeHeadPartsFunctor_operator_call(t, *items);
        ++i;
        ++items;
        if (!(i < count))
            break;
    }
}
}   // namespace ns_TESNPC_ForEachHeadPart_TESNPCHelper_MergeHeadPartsFunctor

// @f4 0x1405c6cc0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_uint_float(void* tbl);
}

struct Entry {
    uint32_t key;
    uint32_t val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_uint_float(this);
            } while (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct DstWrap {
    Outer* inner;
};


struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // src: reasoned name
    void ScatterTable_CopyTo(DstWrap* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable::ScatterTable_CopyTo(DstWrap* aFunctor)
{
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        aFunctor->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable

// @f4 0x1405c6de0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_Transform(void* tbl);
}

struct Val {
    uint8_t data[36];
};

struct Entry {
    uint32_t key;
    Val val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const Val& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_Transform(this);
            } while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct DstWrap {
    Outer* inner;
};

struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x1405c6de0
    void ForEachImpl(DstWrap* dst);
};

void SrcTable::ForEachImpl(DstWrap* aFunctor)
{
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        aFunctor->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform

// @f4 0x1405c6f00  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_14cb63bb {
struct BGSFormStreamer {
    uint64_t Streamer_BufferA;
    uint64_t pad08;
    uint8_t* Streamer_pLoc;

    template <class T>
    void Write(const T& arValue) {
        T copy = arValue;
        const uint8_t* pBytes = reinterpret_cast<const uint8_t*>(&copy);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *Streamer_pLoc = pBytes[i];
            ++Streamer_pLoc;
        }
    }
};

struct WriteEntryFunctor {
    BGSFormStreamer* pWriter;

    void operator()(uint32_t auiKey, float afValue) const {
        pWriter->Write(auiKey);
        pWriter->Write(afValue);
    }
};

struct ScatterTableEntry {
    uint32_t key;
    float value;
    ScatterTableEntry* pNext;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t uiCapacity;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    ScatterTableEntry* pEntries;

    struct const_iterator {
        const ScatterTableEntry* pCur;
        const ScatterTableEntry* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator(const ScatterTableEntry* apCur, const ScatterTableEntry* apEnd)
            : pCur(apCur), pEnd(apEnd) {}

        void Start(const ScatterTableEntry* apFirst, const ScatterTableEntry* apLast) {
            pCur = apFirst;
            pEnd = apLast;
            bool bFound = false;
            while (!bFound && pCur < pEnd) {
                if (pCur->pNext) {
                    bFound = true;
                } else {
                    ++pCur;
                }
            }
        }

        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && pCur->pNext == 0);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCur != arOther.pCur;
        }
    };

    const_iterator begin() const {
        const_iterator it;
        if (pEntries) {
            it.Start(pEntries, pEntries + uiCapacity);
        }
        return it;
    }

    const_iterator end() const {
        const ScatterTableEntry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    void BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(const WriteEntryFunctor& aFunctor) const;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(const WriteEntryFunctor& aFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it) {
        aFunctor(it.pCur->key, it.pCur->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_14cb63bb

// @f4 0x1405c7000  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_33965105 {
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


// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_33965105ef21ca454555009f7c8a115d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_33965105(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_33965105ef21ca454555009f7c8a115d_: the work done on each entry (its type has no name in C++).
struct Work33965105 {
    // _lambda_33965105ef21ca454555009f7c8a115d_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult TESNPC_lambda_33965105_operator_call(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return TESNPC_lambda_33965105_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::BSTScatterTableBase_ForEachImpl_lambda_33965105<Work33965105>(Work33965105& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_33965105

// @f4 0x1405c70a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4623e97c {
namespace BGSCharacterMorph
{

struct Transform
{
    Transform(const Transform& other)
    {
        Position.x = other.Position.x;
        Position.y = other.Position.y;
        Position.z = other.Position.z;
        Rotation.x = other.Rotation.x;
        Rotation.y = other.Rotation.y;
        Rotation.z = other.Rotation.z;
        Scale.x = other.Scale.x;
        Scale.y = other.Scale.y;
        Scale.z = other.Scale.z;
    }

    NiPoint3 Position;
    NiPoint3 Rotation;
    NiPoint3 Scale;
};

}

class BGSSaveGameBuffer
{
public:
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiUnused);

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4) {
            unsigned int uiValue = *reinterpret_cast<const unsigned int*>(apData);
            unsigned int uiNewPos = uiBufferPosition + 4;
            if (uiNewPos > uiSize)
                ExpandBuffer(uiNewPos);
            *reinterpret_cast<unsigned int*>(pBuffer + uiBufferPosition) = uiValue;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
        }
    }

    void* pVftable;
    uint8_t* pBuffer;
    unsigned int uiSize;
    unsigned int uiBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiNewSize);
};

struct MorphEntry
{
    unsigned int key;
    BGSCharacterMorph::Transform value;
    MorphEntry* pNext;
};

struct MorphTable
{
    struct iterator
    {
        MorphEntry* pCur;
        MorphEntry* pEnd;
        iterator(MorphEntry* apEntries, unsigned int auiCapacity) : pCur(0), pEnd(0)
        {
            if (apEntries) {
                pCur = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCur;
            }
        }
        bool IsEmptySlot() const { return pCur < pEnd && !pCur->pNext; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& other) const
        {
            return pCur != other.pCur;
        }
    };
    iterator begin() const
    {
        return iterator(pTable, uiSize);
    }
    MorphEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
    uint32_t f00;
    uint32_t uiSize;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    MorphEntry* pTable;
};

// The closure of the save lambda: it captures the save buffer by reference.
struct SaveMorphFunctor
{
    BGSSaveGameBuffer** ppBuf;
    void operator()(unsigned int auiKey, BGSCharacterMorph::Transform aTransform) const
    {
        (*ppBuf)->SaveData(&auiKey, sizeof(auiKey), 1, 0);
        (*ppBuf)->SaveData(&aTransform, sizeof(aTransform), 1, 0);
    }
};

// src: PC_PDB_2019 0x1405c70a0
void BSTScatterTableBase_ForEachImpl_lambda_4623e97c(const MorphTable* apTable, const SaveMorphFunctor* aFunctor)
{
    MorphTable::iterator iter = apTable->begin();
    MorphEntry* end = apTable->end();
    while (iter.pCur != end) {
        (*aFunctor)(iter.pCur->key, iter.pCur->value);
        ++iter;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4623e97c

// @f4 0x1405c7220  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_515a81c7 {
// BSTScatterTableBase_ForEachImpl_lambda_515a81c7
// src: PC_PDB_2019 0x1405c7220


namespace BGSCharacterMorph {
    struct Preset;
    struct Group;
}


struct MorphRaceOwner {
    uint8_t pad00[0x1b8];
    TESRace* race;

    TESRace* GetRace() const {
        return race;
    }
};

struct MorphParam {
    MorphRaceOwner* owner;
    const BGSCharacterMorph::Group** groupRef;
    bool* out;
};

struct MorphIterEntry {
    uint32_t key;
    uint32_t pad04;
    MorphIterEntry* next;
};

struct MorphIter {
    MorphIterEntry* cur;
    MorphIterEntry* end;

    __forceinline MorphIter(MorphIterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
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

    __forceinline void Advance() {
        ++cur;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
};

struct MorphIterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    MorphIterEntry* entries;

    void ForEachMorph(MorphParam* p);
};

void MorphIterTable::ForEachMorph(MorphParam* aFunctor) {
    MorphIter it(entries, capacity);
    MorphIterEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;

    while (it.cur != endPtr && cont == 1) {
        uint32_t key = it.cur->key;
        if (aFunctor->owner->GetRace()->GetMorphPreset(key)) {
            if (aFunctor->owner->GetRace()->GetOwnerMorphGroupForPreset(key) == *aFunctor->groupRef) {
                *aFunctor->out = false;
            }
        }

        cont = (*aFunctor->out != false) ? 1 : 0;
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_515a81c7

// @f4 0x1405c7310  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5638f28c {
// BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    float value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::SaveGame lambda functor  // src: PDB 1.10.155
struct SaveGameFunctor
{
    void* apSaveGameBuffer;
};

// <lambda_5638f28cd1535fecfc4581d5c19b9dc0>::operator()  // src: PDB 1.10.155
int TESNPC_lambda_5638f28c_operator_call(void** saveGameBuffer, unsigned int key, float value);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_lambda_5638f28c(ScatterTable* table, SaveGameFunctor* aFunctor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    int result = 1;
    while (current != end)
    {
        if (result != 1)
            break;
        result = TESNPC_lambda_5638f28c_operator_call(&aFunctor->apSaveGameBuffer, current->key, current->value);
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5638f28c

// @f4 0x1405c73b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf {
struct TESRace;         // src: PDB 1.10.155

// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::CalcFacialBoneTransform lambda  // src: PDB 1.10.155
struct MorphFunctor
{
    TESRace** race;
    Transform* regionTransform;
    const BSFixedString* bone;
    float* intensity;
    unsigned int* regionCount;
    Transform* accumulatedTransform;
};

// TESRace::CalcFacialBoneTransform  // src: PDB 1.10.155
bool TESRace_CalcFacialBoneTransform(TESRace* race, Transform* regionTransform, const BSFixedString* bone,
                   unsigned int key, const Transform& weights, float intensity);

// BGSCharacterMorph::Transform::operator+=  // src: PDB 1.10.155
void BGSCharacterMorph_Transform_operator_add_assign(Transform* accumulated, const Transform* region);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf(ScatterTable* table, const MorphFunctor* aFunctor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    while (current != end)
    {
        Transform weights;
        weights.positionX = current->value.positionX;
        weights.positionY = current->value.positionY;
        weights.positionZ = current->value.positionZ;
        weights.rotationX = current->value.rotationX;
        weights.rotationY = current->value.rotationY;
        weights.rotationZ = current->value.rotationZ;
        weights.scaleX = current->value.scaleX;
        weights.scaleY = current->value.scaleY;
        weights.scaleZ = current->value.scaleZ;

        if (TESRace_CalcFacialBoneTransform(*aFunctor->race, aFunctor->regionTransform, aFunctor->bone,
                          current->key, weights, *aFunctor->intensity))
        {
            ++*aFunctor->regionCount;
            BGSCharacterMorph_Transform_operator_add_assign(aFunctor->accumulatedTransform, aFunctor->regionTransform);
        }
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf

// @f4 0x1405c7510  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7372973e {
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


// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_7372973e9a441d4153c85177c9482501_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_7372973e(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_7372973e9a441d4153c85177c9482501_: the work done on each entry (its type has no name in C++).
struct Work7372973e {
    // _lambda_7372973e9a441d4153c85177c9482501_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult TESNPC_lambda_7372973e_operator_call(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return TESNPC_lambda_7372973e_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::BSTScatterTableBase_ForEachImpl_lambda_7372973e<Work7372973e>(Work7372973e& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7372973e

// @f4 0x1405c75b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88 {
// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// BSStreamer::BGSFormStreamer::Streamer  // src: PDB 1.10.155
struct ScrapStreamer
{
    __int64 BufferA;
    __int64 pad08;
    unsigned char* pLoc;
};

// TESNPC::SaveSharedPlayerData lambda  // src: PDB 1.10.155
struct SaveFunctor
{
    ScrapStreamer* arStreamer;
};

// BGSCharacterMorph::Transform::SaveTo  // src: PDB 1.10.155
extern "C" void BGSCharacterMorph_Transform_SaveTo(const Transform* transform, ScrapStreamer* stream);


// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
// src: PC_PDB_2019 0x1405c75b0
void BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88(ScatterTable* table, const SaveFunctor* aFunctor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = &table->pTable[table->uiSize];

    while (current != end)
    {
        const unsigned int key = current->key;
        ScrapStreamer* stream = aFunctor->arStreamer;
        Transform transform;
        const Transform& src = current->value;
        transform.positionX = src.positionX;
        transform.positionY = src.positionY;
        transform.positionZ = src.positionZ;
        transform.rotationX = src.rotationX;
        transform.rotationY = src.rotationY;
        transform.rotationZ = src.rotationZ;
        transform.scaleX = src.scaleX;
        transform.scaleY = src.scaleY;
        transform.scaleZ = src.scaleZ;
        const unsigned char* const keyBytes = reinterpret_cast<const unsigned char*>(&key);
        *stream->pLoc++ = keyBytes[0];
        *stream->pLoc++ = keyBytes[1];
        *stream->pLoc++ = keyBytes[2];
        *stream->pLoc++ = keyBytes[3];
        BGSCharacterMorph_Transform_SaveTo(&transform, aFunctor->arStreamer);

        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88

// @f4 0x1405c7700  shared/tesforms/gameplay/BGSListForm.h:64
namespace ns_BGSListForm_ForEachInList_FindPackageFunctor {
struct Entry_TESPackage_QualifyAsCurrentPackage {
    uint8_t unk00[8];
};
bool TESPackage_QualifyAsCurrentPackage(Entry_TESPackage_QualifyAsCurrentPackage* entry, void* key);

struct Query_BGSListForm_ForEachInList_FindPackageFunctor {
    Entry_TESPackage_QualifyAsCurrentPackage* result;  // +0x00
    void* key;                    // +0x08
};

struct EntryArray_BGSListForm_ForEachInList_FindPackageFunctor {
    Entry_TESPackage_QualifyAsCurrentPackage** begin() { return size == 0 ? 0 : data; }
    Entry_TESPackage_QualifyAsCurrentPackage** end() { return size == 0 ? 0 : data + size; }

    Entry_TESPackage_QualifyAsCurrentPackage** data;  // +0x00
    uint64_t capacity;
    uint32_t size;               // +0x10
};

struct List_BGSListForm_ForEachInList_FindPackageFunctor {
    uint8_t unk00[0x20];
    EntryArray_BGSListForm_ForEachInList_FindPackageFunctor array;  // +0x20

    void FindMatch(Query_BGSListForm_ForEachInList_FindPackageFunctor* query);
};

void List_BGSListForm_ForEachInList_FindPackageFunctor::FindMatch(Query_BGSListForm_ForEachInList_FindPackageFunctor* arFunc)
{
    Entry_TESPackage_QualifyAsCurrentPackage** it = array.begin();
    Entry_TESPackage_QualifyAsCurrentPackage** last = array.end();
    for (; it != last; ++it) {
        Entry_TESPackage_QualifyAsCurrentPackage* entry = *it;
        if (entry && TESPackage_QualifyAsCurrentPackage(entry, arFunc->key)) {
            arFunc->result = entry;
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_FindPackageFunctor

// @f4 0x1405c7780  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_3816f566 {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TESNPC
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TESNPC* unknown000;
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t mode, uint16_t value);
void BGSTypedKeywordValueArray_2_RemoveKeyword(void* destination, uint64_t value);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_3816f566(Source* source, Target* aFunc)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = BGSKeyword_GetTypedKeywordByIndex(2, source->values[index]);
        BGSTypedKeywordValueArray_2_RemoveKeyword(&aFunc->unknown000->unknown228, value);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_3816f566

// @f4 0x1405c77e0  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_82f0185d {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TESNPC
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TESNPC* unknown000;
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t mode, uint16_t value);
void BGSTypedKeywordValueArray_2_AddKeyword(void* destination, uint64_t value);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_82f0185d(Source* source, Target* aFunc)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = BGSKeyword_GetTypedKeywordByIndex(2, source->values[index]);
        BGSTypedKeywordValueArray_2_AddKeyword(&aFunc->unknown000->unknown228, value);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_82f0185d

// @f4 0x1405c7840  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_31775d25 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_31775d25(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_31775d25

// @f4 0x1405c7860  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8cc97a24 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_8cc97a24(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8cc97a24

// @f4 0x1405c7880  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int TESNPC_lambda_31775d25_operator_call(void* context, void* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (TESNPC_lambda_31775d25_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1

// @f4 0x1405c7950  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    Source* pValues;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int TESNPC_lambda_14c9fea1_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    Source* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!TESNPC_lambda_14c9fea1_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf

// @f4 0x1405c7f50  shared/formcomponents/BGSMod_Container.h:312
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4 {
struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
};

int TESNPC_lambda_fee5c5e4_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(RecordTable* table, void* arFunctor)
{
    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = TESNPC_lambda_fee5c5e4_operator_call(arFunctor, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4

// @f4 0x1405c80c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESNPC {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_TESNPC(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESNPC

// @f4 0x1405c8130  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC

// @f4 0x1405c81a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC

// @f4 0x1405c8210  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Transform_TESNPC {
struct HashBucket
{
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    HashBucket* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    HashBucket* end;
    uint64_t unk18;
    HashBucket* buckets;
};

void BGSCharacterMorph_Transform_operator_assign(void* destination, void* source);

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Transform_TESNPC(HashTable* table, HashBucket* apTable, uint32_t auiHashValue, const uint32_t* aKey, void* aValue)
{
    HashBucket* found = nullptr;
    if (apTable != nullptr)
    {
        uint64_t index = (table->mask - 1) & (uint64_t)auiHashValue;
        HashBucket* bucket = &apTable[index];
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
        BGSCharacterMorph_Transform_operator_assign(aValue, &found->unk04);
    return any;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Transform_TESNPC

// @f4 0x1405c82f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESNPC_2 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESNPC_2(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESNPC_2

// @f4 0x1405c8360  shared/fileio/TESFile.h:685
namespace ns_TESFile_GetChunkDataMap_unsigned_int_float {
class S8360Loader;

void MemoryManager_AutoScrapBuffer_ctor_uint64(void* buffer, size_t size, uint32_t alignment) throw();   // allocates a scrap buffer
void MemoryManager_AutoScrapBuffer_dtor(void* buffer) throw();                                    // frees a scrap buffer

// A scrap buffer that lives for a scope.
struct S8360Scrap {
    uint32_t* data;

    S8360Scrap(size_t size)
    {
        MemoryManager_AutoScrapBuffer_ctor_uint64(this, size, 8);
    }

    ~S8360Scrap()
    {
        MemoryManager_AutoScrapBuffer_dtor(this);
    }
};

// One entry of the id map (16 bytes): its key, value and chain link.
struct S8360Entry {
    uint32_t key;            // 00
    uint32_t value;          // 04
    S8360Entry* next;        // 08
};

// A map of ids to ids.
struct S8360Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t goodCount;      // 0C
    char unk10[0x10];        // 10
    S8360Entry* entries;     // 20
};

// The owner of the map (at +0x08).
struct S8360Owner {
    void* unk00;             // 00
    S8360Map map;            // 08
};

// The loader as this code reads it: the chunk size at +0x2B8.
struct S8360LoaderData {
    char unk000[0x2B8];      // 000
    uint32_t chunkSize;      // 2B8
};

void BSTScatterTableKernel_NoOpFunctor_uint_float(S8360Entry* entry, uint32_t* value) throw();                     // destroys an entry
bool TESFile_GetChunkData_uint(S8360Loader* loader, void* buffer, uint32_t size) throw();      // reads chunk data
void TESFile_NextChunk(S8360Loader* loader) throw();                                   // moves to the next chunk
uint32_t TESFile_GetTESChunk(S8360Loader* loader) throw();                               // the current chunk's type
void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(S8360Map* map, const uint32_t* key, const uint32_t* value) throw();  // files a pair

// Empties the map.
__forceinline void S8360Clear(S8360Map* map)
{
    S8360Entry* entry = map->entries;
    if (entry) {
        uint32_t remaining = map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_uint_float(entry, &entry->value);
                entry->next = NULL;
            }
            ++entry;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->goodCount = map->capacity;
}

// src: reasoned name (loads an id map; the real name is not known yet).
// Reads the chunk's keys, then (when the next chunk has the given type) its values, and rebuilds the map from the
// pairs. Returns whether both were read.
bool TESFile_GetChunkDataMap_unsigned_int_float(S8360Loader* loader, uint32_t aeValueChunkID, S8360Owner* owner)
{
    const uint32_t count = reinterpret_cast<S8360LoaderData*>(loader)->chunkSize >> 2;
    S8360Scrap kkeysBuf(count * sizeof(uint32_t));
    S8360Scrap values(count * sizeof(uint32_t));
    uint32_t* keyData = kkeysBuf.data;
    uint32_t* valueData = values.data;
    S8360Clear(&owner->map);
    bool loaded = TESFile_GetChunkData_uint(loader, keyData, count * sizeof(uint32_t));
    if (loaded) {
        TESFile_NextChunk(loader);
        if (TESFile_GetTESChunk(loader) == aeValueChunkID && TESFile_GetChunkData_uint(loader, valueData, count * sizeof(uint32_t))) {
            loaded = true;
            for (uint32_t i = 0; i < count; ++i) {
                BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(&owner->map, &keyData[i], &valueData[i]);
            }
        } else {
            loaded = false;
        }
    }
    return loaded;
}
}   // namespace ns_TESFile_GetChunkDataMap_unsigned_int_float

// @f4 0x1405c8520  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_FACTION_RANK {
// Stage a chunk described by its source record and pass it on to the caller's sink.
// src: reasoned name

struct ChunkSource {
    char pad0[0x2b0];
    uint16_t type;
    char pad2[6];
    uint32_t size;
};

struct ChunkStage {
    void* buffer;
    uint32_t size;
    void* extra;
    uint16_t type;
};

void BSStreamer_ScrapAllocator_Allocate(ChunkStage* stage);
void BSStreamer_ScrapAllocator_Free(ChunkStage* stage);
bool TESFile_GetChunkData_uint(ChunkSource* source, void* buffer, uint32_t size);
void FACTION_RANK_LoadFrom(void* sink, ChunkStage* stage);

bool readChunkStage(ChunkSource* source, void* aStruct)
{
    ChunkStage stage;
    stage.size = source->size;
    BSStreamer_ScrapAllocator_Allocate(&stage);
    stage.extra = stage.buffer;
    stage.type = source->type;
    bool ok = TESFile_GetChunkData_uint(source, stage.buffer, stage.size);
    if (ok) {
        FACTION_RANK_LoadFrom(aStruct, &stage);
    }
    BSStreamer_ScrapAllocator_Free(&stage);
    return ok;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_FACTION_RANK

// @f4 0x1405c86a0  shared/fileio/TESFile.h:600
namespace ns_TESFile_GetChunkFormID_TESFurniture {
extern "C" bool TESFile_GetChunkData_uint(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID_TESFurniture(void* self, uint64_t* arpFormPtr)
{
    uint32_t uiformID = 0;
    bool result = TESFile_GetChunkData_uint(self, &uiformID, 4);
    if (result) {
        *arpFormPtr = uiformID;
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkFormID_TESFurniture

// @f4 0x1405c8760  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSHeadPart_TESForm_DefaultFormIDResolver_BGSHeadPart {
class TESFile;


TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSHeadPart_TESForm_DefaultFormIDResolver_BGSHeadPart(BGSHeadPart** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<BGSHeadPart*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSHeadPart_TESForm_DefaultFormIDResolver_BGSHeadPart

// @f4 0x1405c87e0  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_TESFurniture {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESFurniture : public TESForm
{
public:
    virtual ~TESFurniture();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_TESFurniture(TESFurniture** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<TESFurniture*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_TESFurniture

// @f4 0x1405c8860  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect {
namespace BGSCharacterMorph {
struct Group;
}
namespace CharacterMorphGroupSet {
typedef const BGSCharacterMorph::Group *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_BGSCharacterMorph(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_BGSCharacterMorph(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_BGSCharacterMorph();
  bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(TreeNode *apNode, unsigned &aruiHeightModified,
                              Promotion &arAccum, const Entry &arKey, void *arValue,
                              ExistingValue &arPreviousValue, bool abRequireUnique) {
  unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (arKey.key <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi] == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  Promotion accum;
  accum.right = 0;
  TreeNode *child = apNode->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < 6) {
    apNode->BSTBTreePolicy_ShiftRight_BGSCharacterMorph(hi, size);
    new (apNode->keys + hi) Entry(accum.key);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_BGSCharacterMorph();
  if (hi < 3) {
    arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph(apNode, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(apNode->children + hi + 2, bytes, apNode->children + hi + 1, bytes);
    }
    new (apNode->keys + hi) Entry(accum.key);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, sizeof(Key) * 3, apNode->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, apNode->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph(apNode, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BGSCharacterMorph(0, apNode, 4, prefix);
      new (right->keys + prefix) Entry(accum.key);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.key.key = accum.key.key;
      arAccum.right = accum.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode_BGSCharacterMorph(dest, apNode, 3 + dest, 3 - dest);
  }
  apNode->size = 3;
  right->size = 3;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}

} // namespace CharacterMorphGroupSet
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect

// @f4 0x1405c8b40  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet {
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

extern bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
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
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet

// @f4 0x1405c8c20  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph {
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
bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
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
    return BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph

// @f4 0x1405c8cc0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MenuOpenCloseEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_MenuOpenCloseEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_MenuOpenCloseEvent_ArrayEqualFunctor

// @f4 0x1405c8d20  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MenuOpenCloseEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_MenuOpenCloseEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_MenuOpenCloseEvent

// @f4 0x1405c8d80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_float {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void ClearEntries(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::ClearEntries(void (*aFunctor)(NodeStub *, unsigned int *), unsigned char abFreeMemory)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                aFunctor(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (abFreeMemory) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_float

// @f4 0x1405c8e40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Transform {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_Transform(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 0x28) != nullptr) {
                aFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 0x28) = nullptr;
            }
            table += 0x30;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Transform

// @f4 0x1405c8f00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESNPC_float {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESNPC_float(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESNPC_float

// @f4 0x1405c8fc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESNPC_BGSHeadPart {
extern "C" {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void* allocator, void* block, uint32_t flags);
void MemoryManager_UpdateInitState(void* allocator, void* state);
}

// An element holds a release callback slot at +8 and a live handle at +0x10.
struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Container whose array lives at +0x20, with a cached count at +4.
struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void BSTScatterTableBase_KillTable_TESNPC_BGSHeadPart(ClearableArray* self, void (*aFunctor)(ClearableElement*, void**), bool abFreeMemory)
{
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                aFunctor(element, &element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (abFreeMemory) {
            void* storage = self->elements;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESNPC_BGSHeadPart

// @f4 0x1405c9080  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESNPC_Actor {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESNPC_Actor(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESNPC_Actor

// @f4 0x1405c9140  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BODY_MORPH_REGION {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BODY_MORPH_REGION(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BODY_MORPH_REGION

// @f4 0x1405c9200  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSColorForm {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSColorForm; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSColorForm(Reader* reader, BGSColorForm** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSColorForm

// @f4 0x1405c9260  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHeadPart {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSHeadPart; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSHeadPart(Reader* reader, BGSHeadPart** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHeadPart

// @f4 0x1405c92c0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSOutfit {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSOutfit; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSOutfit(Reader* reader, BGSOutfit** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSOutfit*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSOutfit

// @f4 0x1405c9320  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSTextureSet {
struct LoadBuffer;

// Texture set form.  src: RTTI
class BGSTextureSet : public TESForm
{
public:
};

bool BGSLoadGameBuffer_LoadFormID(LoadBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the save and resolves it to a texture set (null when it is not one); returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSTextureSet(LoadBuffer* buffer, BGSTextureSet** textureSet)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    *textureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSTextureSet

// @f4 0x1405c9380  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESClass {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESClass; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESClass(Reader* reader, TESClass** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESClass*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESClass

// @f4 0x1405c93e0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESRace {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESRace; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESRace(Reader* reader, TESRace** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESRace

// @f4 0x1405c9440  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_TESNPC_int_cdecl_TESNPC_TESNPC_BSScrapArrayAllocator {
uint32_t ArrayPartitionRecursive_TESNPC(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_TESNPC(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_TESNPC_int_cdecl_TESNPC_TESNPC_BSScrapArrayAllocator(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_TESNPC(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESNPC(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_TESNPC(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_TESNPC_int_cdecl_TESNPC_TESNPC_BSScrapArrayAllocator

// @f4 0x1405c9590  shared/tesforms/objects/BGSFormStreamer.h:85
namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSColorForm {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_BGSColorForm(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSColorForm

// @f4 0x1405c95c0  shared/tesforms/objects/BGSFormStreamer.h:85
namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSHeadPart {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_BGSHeadPart(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSHeadPart

// @f4 0x1405c95f0  shared/tesforms/objects/BGSFormStreamer.h:85
namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSTextureSet {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_BGSTextureSet(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSTextureSet

// @f4 0x1405c9710  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_TESBoundObject {
struct PointerArray
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

// Removes the first occurrence of the item, keeping the order; true when it was found.
bool RemoveFirstEqual_TESBoundObject(PointerArray* arArray, void* const* arValue)
{
    uint32_t count = arArray->base.size;
    int index = -1;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != -1)
            break;
        if (arArray->data[i] == *arValue)
            index = i;
    }
    if (index != -1)
    {
        if (count == 1)
        {
            if (arArray->data)
                arArray->base.size = 0;
        }
        else
        {
            arArray->base.MoveItems(arArray->data, index, index + 1, count - index - 1, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != -1;
}
}   // namespace ns_RemoveFirstEqual_TESBoundObject

// @f4 0x1405c97b0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject

// @f4 0x1405c9850  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BGSCharacterMorph {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_BGSCharacterMorph(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_BGSCharacterMorph

// @f4 0x1405c98d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC {
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_Actor(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, uint64_t* outOld);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint64_t* aValue, uint64_t* arPreviousValueHandler) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    *arPreviousValueHandler = cur->value;
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_Actor(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC

// @f4 0x1405c9a50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_float(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor

// @f4 0x1405c9d70  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_float(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor

// @f4 0x1405c9ee0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor

// @f4 0x1405ca050  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESNPC {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1405ca050
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC

// @f4 0x1405ca1c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_Actor {
void BSTScatterTableBase_Rehash_TESNPC_Actor(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_Actor(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESNPC_Actor(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_Actor

// @f4 0x1405ca250  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_NoOpFunctor

// @f4 0x1405ca270  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_float(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_float(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableKernel

// @f4 0x1405ca300  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_Transform(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_Transform(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableKernel

// @f4 0x1405ca390  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESNPC_float(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESNPC_float(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableKernel

// @f4 0x1405ca420  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableKernel

// @f4 0x1405ca4b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC {
void BSTScatterTableBase_Rehash_BODY_MORPH_REGION(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BODY_MORPH_REGION(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC

// @f4 0x1405ca540  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_58b78af5 {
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
int TESNPC_lambda_58b78af5_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_58b78af5(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = TESNPC_lambda_58b78af5_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_58b78af5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_58b78af5

// @f4 0x1405ca600  bsmain/bsnodevisitation.h:55
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_989850a1 {
// BSVisit_TraverseScenegraphNodes_lambda_989850a1: walks a scene graph depth first. Each node is handed to TESNPC_lambda_989850a1_operator_call with the visitor; its result 0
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


uint32_t TESNPC_lambda_989850a1_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_989850a1(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = TESNPC_lambda_989850a1_operator_call(visitor, node);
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
                        result = BSVisit_TraverseScenegraphNodes_lambda_989850a1(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_989850a1

// @f4 0x1405ca6c0  bsmain/bsnodevisitation.h:55
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_7ea81543 {
// BSVisit_TraverseScenegraphNodes_lambda_7ea81543: walks a scene graph depth first. Each node is handed to TESNPC_lambda_7ea81543_operator_call with the visitor; its result 0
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


uint32_t TESNPC_lambda_7ea81543_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_7ea81543(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = TESNPC_lambda_7ea81543_operator_call(visitor, node);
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
                        result = BSVisit_TraverseScenegraphNodes_lambda_7ea81543(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_7ea81543

// @f4 0x1405ca780  bsmain/bsnodevisitation.h:55
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e90c382f {
// BSVisit_TraverseScenegraphNodes_lambda_e90c382f: walks a scene graph depth first. Each node is handed to TESNPC_lambda_e90c382f_operator_call with the visitor; its result 0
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


uint32_t TESNPC_lambda_e90c382f_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_e90c382f(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = TESNPC_lambda_e90c382f_operator_call(visitor, node);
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
                        result = BSVisit_TraverseScenegraphNodes_lambda_e90c382f(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e90c382f

// @f4 0x1405ca8f0  shared/tesforms/objects/BGSFormStreamer.h:66
namespace ns_BSStreamer_BGSFormStreamer_WriteData_NiPoint3 {
extern "C" void BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3(void* self, const float* vec);

extern "C" void BSStreamer_BGSFormStreamer_WriteData_NiPoint3(void* self, const float* arData)
{
    float tmp[3];
    tmp[0] = arData[0];
    tmp[1] = arData[1];
    tmp[2] = arData[2];
    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3(self, tmp);
}
}   // namespace ns_BSStreamer_BGSFormStreamer_WriteData_NiPoint3

// @f4 0x1405ca970  shared/tesforms/objects/BGSObjectInstance.h:64
namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstance {
struct BGSObjectInstance;

struct BGSObjectInstance
{
	unsigned __int64 pObject;
	unsigned __int64 spInstanceData;
};

void BGSObjectInstance_ctor_TESForm(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstance(unsigned __int64 auiArg0, BGSObjectInstance* arObjectInstance)
{
	BGSObjectInstance_ctor_TESForm(auiArg0, arObjectInstance->pObject, arObjectInstance->spInstanceData);
	return auiArg0;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstance

// @f4 0x1405ca990  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BGSHeadPart_ctor_uint {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_BGSHeadPart_ctor_uint(ScrapArray* array, uint32_t auiReserveSize)
{
    array->allocator.pScrapHeap = 0;
    array->allocator.pBuffer = 0;
    array->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_BGSHeadPart_ctor_uint

// @f4 0x1405caa30  bscore/BSTArray.inl:56
namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_TESNPC {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct LocalBSTArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" LocalBSTArray* BSTArray_float_BSTArrayHeapAllocator_ctor_uint(LocalBSTArray* self, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, aiReserveSize, 4);
    return self;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_TESNPC

// @f4 0x1405caa90  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor_uint {
class BGSHeadPart;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
class BGSHeadPartPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSHeadPartPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSHeadPartPtrScrapBSTArray* BGSHeadPartPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BGSHeadPart*));
    return this;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor_uint

// @f4 0x1405cab00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSRelationship_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_ctor

// @f4 0x1405cab20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_ctor

// @f4 0x1405cab40  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_TESNPC {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_TESNPC(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_TESNPC

// @f4 0x1405cab60  bscore/BSTArray.inl:43
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ctor

// @f4 0x1405cabe0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BGSCharacterMorph {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BGSCharacterMorph(BlockTree* tree)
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
}   // namespace ns_BSTBTree_ctor_BGSCharacterMorph

// @f4 0x1405cac30  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BGSCharacterMorph {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BGSCharacterMorph(BlockTree* tree)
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
}   // namespace ns_BSTBTreePolicy_ctor_BGSCharacterMorph

// @f4 0x1405cae50  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSCharacterMorph {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BGSCharacterMorph(BlockTree* tree)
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
}   // namespace ns_BSTHashMapBase_ctor_BGSCharacterMorph

// @f4 0x1405caf20  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ctor

// @f4 0x1405cb190  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BODY_MORPH_REGION {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    *reinterpret_cast<uint32_t*>(fields + 8) = *aValue;
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BODY_MORPH_REGION

// @f4 0x1405cb290  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BODY_MORPH_REGION {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* apNext, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    *reinterpret_cast<uint32_t*>(fields + 8) = *aValue;
    *reinterpret_cast<const void**>(fields + 16) = apNext;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BODY_MORPH_REGION

// @f4 0x1405cb3f0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_BGSCharacterMorph_Group_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BGSCharacterMorph_Group_ctor(BlockTree* tree)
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
}   // namespace ns_BSTScrapSet_BGSCharacterMorph_Group_ctor

// @f4 0x1405cb450  shared/tesforms/objects/TESObject.h:147
namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_TESNPC_45_vftable[];
extern unsigned char ConcreteBoundObjectFormFactory_TESNPC_45_13_0_vftable[];

uint64_t ConcreteBoundObjectFormFactory_TESNPC_45_13_0_ctor(uint64_t self, uint64_t apName, uint64_t apBridge)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESNPC_45_vftable);
    IFormFactory_RegisterFormFactory(0x2d, self);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteBoundObjectFormFactory_TESNPC_45_13_0_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x10) = apBridge;
    return self;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_ctor

// @f4 0x1405cb4a0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESNPC_45_ctor {
class TESNPC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<TESNPC, 45>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(45, this);
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_ctor

// @f4 0x1405cb600  shared/misc/BSTransformExtra.h:35
namespace ns_BSTransformExtra_ctor {
// src: RTTI BSTransformExtra; reasoned initialization of the named extra data.
extern const char BSTransformExtra_TagS[];
extern uint8_t    BSTransformExtra_vftable[];  // ??_7BSTransformExtra@@6B@

void NiExtraData_ctor_BSFixedString(void* self, const char* name);

struct BSTransformExtra
{
    uint64_t vptr;          // 0x00
    char     pad[0x54];     // 0x08 .. 0x5b
    float    defaultValue;  // 0x5c
};

BSTransformExtra* BSTransformExtra_ctor(BSTransformExtra* self)
{
    float* tail = &self->defaultValue;
    NiExtraData_ctor_BSFixedString(self, BSTransformExtra_TagS);
    self->vptr = (uint64_t)BSTransformExtra_vftable;
    *tail = 1.0f;
    return self;
}
}   // namespace ns_BSTransformExtra_ctor

// @f4 0x1405cb670  shared/tesforms/character/CreatureSounds.h:46
namespace ns_CreatureSounds_ctor {
struct Member10
{
	char data[0x8];
};

struct CreatureSounds
{
	char pad00[0x10];
	Member10 k10;
	unsigned char StopLoopWhenUnconscious;
};
void BSTArrayHeapAllocator_ctor(CreatureSounds* apThis);
void BSTArrayBase_ctor(void* apThis);

CreatureSounds* CreatureSounds_ctor(CreatureSounds* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->StopLoopWhenUnconscious = 0;
	return apThis;
}
}   // namespace ns_CreatureSounds_ctor

// @f4 0x1405cb6a0  shared/tesforms/character/BGSCharacterTint.h:57
namespace ns_BGSCharacterTint_Entries_ctor {
struct Entries;

struct Entries
{
	char pad00[0x10];
	Member10_Object k10;
};

void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_SetSize(Entries*, unsigned int);

Entries* BGSCharacterTint_Entries_ctor(Entries* apThis, unsigned int auiInitialSize)
{
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_SetSize(apThis, (unsigned int)auiInitialSize);
	return apThis;
}
}   // namespace ns_BGSCharacterTint_Entries_ctor

// @f4 0x1405cbab0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESNPC_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESNPC_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESNPC_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESNPC_dtor

// @f4 0x1405cbb50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor {
struct BGSRelationship;  // BGSRelationship
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSRelationshipPtrArray::BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor

// @f4 0x1405cbb90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_EntryPtrArray::BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor

// @f4 0x1405cbbd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC {
struct TESBoundObject;  // TESBoundObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESBoundObjectPtrArray::BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC

// @f4 0x1405cbc10  bscore/BSTArray.inl:155
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor {
struct CREATURE_SOUND;  // CREATURE_SOUND
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CREATURE_SOUNDArray::BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor

// @f4 0x1405cbcc0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BGSCharacterMorph {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BGSCharacterMorph(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BGSCharacterMorph();
};

void Tree::BSTBTreePolicy_dtor_BGSCharacterMorph() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BGSCharacterMorph(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BGSCharacterMorph(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BGSCharacterMorph

// @f4 0x1405cbec0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint64_t items[6];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_dtor

// @f4 0x1405cc030  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_float {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_uint_float(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_uint_float(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_uint_float(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_float

// @f4 0x1405cc0f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Transform {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_Transform(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_Transform(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 40)) {
                BSTScatterTableKernel_NoOpFunctor_Transform(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 40) = nullptr;
            }
            entries += 48;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Transform

// @f4 0x1405cc1b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESNPC_float {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableKernel_NoOpFunctor_TESNPC_float(uint64_t* key, uint64_t* value);

struct EntryTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_dtor_TESNPC_float();
};

void EntryTable::BSTScatterTableBase_dtor_TESNPC_float()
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
                BSTScatterTableKernel_NoOpFunctor_TESNPC_float(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        TableEntry* storage = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESNPC_float

// @f4 0x1405cc270  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESNPC_BGSHeadPart {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESNPC_BGSHeadPart(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESNPC_BGSHeadPart(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESNPC_BGSHeadPart(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESNPC_BGSHeadPart

// @f4 0x1405cc330  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESNPC_Actor {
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

void BSTScatterTableKernel_NoOpFunctor_TESNPC_Actor(MapEntry* keySlot, uint64_t* valueSlot);

// Hash map (BSTHashMap layout) whose entries are released and freed here.
struct OwnedMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t good;       // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_dtor_TESNPC_Actor();
};

// Destroys every used entry, frees the entry block and resets the map to empty.
void OwnedMap::BSTScatterTableBase_dtor_TESNPC_Actor()
{
    if (entries)
    {
        MapEntry* entry = entries;
        for (uint32_t count = capacity; count != 0;)
        {
            --count;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_TESNPC_Actor(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        good = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        good = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESNPC_Actor

// @f4 0x1405cc3f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BODY_MORPH_REGION {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BODY_MORPH_REGION(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BODY_MORPH_REGION(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BODY_MORPH_REGION(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BODY_MORPH_REGION

// @f4 0x1405cc630  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESNPC_45_dtor {
class TESNPC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory()
{
    UnregisterFormFactory(45);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_dtor

// @f4 0x1405cc6c0
namespace ns_CreatureSounds_dtor {
struct CreatureSounds : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(CreatureSounds* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CreatureSounds_dtor(CreatureSounds* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CreatureSounds_dtor

// @f4 0x1405cc700  shared/tesforms/character/BGSCharacterTint.h:58
namespace ns_BGSCharacterTint_Entries_dtor {
uint64_t BGSCharacterTint_Entries_Clear();
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

uint64_t BGSCharacterTint_Entries_dtor(uint64_t self)
{
    BGSCharacterTint_Entries_Clear();
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value141 == 0)) {
        BSTArrayHeapAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    }
    BSTArrayBase_dtor(self + 0x10);
    return BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BGSCharacterTint_Entries_dtor

// @f4 0x1405cc760  shared/tesforms/character/TESNPC.h:230
namespace ns_TESNPC_InstanceData_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t TESNPC_InstanceData_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void TBO_InstanceData_dtor(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void TESNPC_InstanceData_dtor(uint64_t *self)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = (int64_t *)self[2];
  *self = reinterpret_cast<uint64_t>(TESNPC_InstanceData_vftable);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)self[3];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)self[4];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  }
  value2 = (uint64_t *)self[5];
  if (value2 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value2))((uint64_t)(value2), (uint64_t)(1));
  }
  self[5] = 0;
  TBO_InstanceData_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_TESNPC_InstanceData_dtor

// @f4 0x1405cc8d0
namespace ns_TESActorBase_dtor {
extern "C" void BGSPropertySheet_dtor(void* self);
extern "C" void BGSPerkRankArray_dtor(void* self);
extern "C" void BGSAttackDataForm_dtor(void* self);
extern "C" void BGSKeywordForm_dtor(void* self);
extern "C" void BGSDestructibleObjectForm_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void TESAIForm_dtor(void* self);
extern "C" void TESSpellList_dtor(void* self);
extern "C" void TESContainer_dtor(void* self);
extern "C" void TESActorBaseData_dtor(void* self);
extern "C" void TESBoundAnimObject_dtor(void* self);
extern "C" uint8_t BaseFormComponent_vftable[];
extern "C" uint8_t ActorValueOwner_vftable[];

struct TESActorBase {
    uint8_t unk00[0x68];
    uint8_t unk68[0x60];
    uint8_t unk_c8[0x08];
    uint8_t unk_d0[0x18];
    uint8_t unk_e8[0x10];
    uint8_t unk_f8[0x28];
    uint8_t unk_120[0x08];
    uint8_t unk_128[0x08];
    uint8_t unk_130[0x08];
    uint8_t unk_138[0x10];
    uint8_t unk_148[0x10];
    uint8_t unk_158[0x20];
    uint8_t unk_178[0x10];
    uint8_t unk_188[0x18];
    uint8_t unk_1a0[0x08];
};

extern "C" void TESActorBase_dtor(TESActorBase* self)
{
    void* vftable = BaseFormComponent_vftable;
    BGSPropertySheet_dtor(&self->unk_1a0);
    BGSPerkRankArray_dtor(&self->unk_188);
    BGSAttackDataForm_dtor(&self->unk_178);
    BGSKeywordForm_dtor(&self->unk_158);
    *reinterpret_cast<void**>(&self->unk_148) = vftable;
    BGSDestructibleObjectForm_dtor(&self->unk_138);
    *reinterpret_cast<void**>(&self->unk_130) = ActorValueOwner_vftable;
    BSFixedStringCS_dtor(&self->unk_128);
    *reinterpret_cast<void**>(&self->unk_120) = vftable;
    TESAIForm_dtor(&self->unk_f8);
    TESSpellList_dtor(&self->unk_e8);
    TESContainer_dtor(&self->unk_d0);
    TESActorBaseData_dtor(&self->unk68);
    TESBoundAnimObject_dtor(self);
}
}   // namespace ns_TESActorBase_dtor

// @f4 0x1405cc9f0  shared/tesforms/character/TESNPC.h:237
namespace ns_TESNPC_InstanceData_operator_assign {
class MemoryManager;
uint8_t * TESNPC_InstanceData_operator_assign(uint8_t *self,uint8_t *a1);
class MemoryManager {
    friend uint8_t * TESNPC_InstanceData_operator_assign(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint64_t BGSKeywordForm_ctor(uint8_t *);
bool BSTArray_CopyTo_BGSMaterialSwap(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_EnchantmentItem(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_TESBoundObject(uint8_t *, uint8_t *);

uint8_t BSTArrayBase_ctor(uint8_t *);
void BSTArrayBase_dtor(uint8_t *);
uint8_t BSTArrayHeapAllocator_ctor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);

uint8_t * TESNPC_InstanceData_operator_assign(uint8_t *self,uint8_t *arData)
{
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *this_00;
    uint8_t *v3;

    if (!((*(int64_t *)(arData + 0x10) == 0) || ((uint32_t)*(int *)(*(int64_t *)(arData + 0x10) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x10) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v1 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
            if (v1 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v1);
                BSTArrayBase_ctor((uint8_t *)(v1 + 0x10));
                v3 = v1;
            }
            else {
                v3 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x10) = v3;
        }
        BSTArray_CopyTo_TESBoundObject (*(uint8_t **)(arData + 0x10), *(uint8_t **)(self + 0x10));
    }
    else {
        v3 = *(uint8_t **)(self + 0x10);
        if (v3 != (uint8_t *)0x0) {
            if (*(int64_t *)v3 != 0) {
                BSTArrayHeapAllocator_Deallocate(v3);
                *(uint32_t *)(v3 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v3 + 0x10));
            BSTArrayHeapAllocator_dtor(v3);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v3), false);
        }
        *(uint64_t *)(self + 0x10) = 0;
    }
    v3 = (uint8_t *)0x0;
    if (!((*(int64_t *)(arData + 0x18) == 0) || ((uint32_t)*(int *)(*(int64_t *)(arData + 0x18) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x18) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v2);
                BSTArrayBase_ctor((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x18) = v1;
        }
        BSTArray_CopyTo_EnchantmentItem (*(uint8_t **)(arData + 0x18), *(uint8_t **)(self + 0x18));
    }
    else {
        v1 = *(uint8_t **)(self + 0x18);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                BSTArrayHeapAllocator_Deallocate(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v1 + 0x10));
            BSTArrayHeapAllocator_dtor(v1);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x18) = 0;
    }
    if (!((*(int64_t *)(arData + 0x20) == 0) || ((uint32_t)*(int *)(*(int64_t *)(arData + 0x20) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x20) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v2);
                BSTArrayBase_ctor((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x20) = v1;
        }
        BSTArray_CopyTo_BGSMaterialSwap (*(uint8_t **)(arData + 0x20), *(uint8_t **)(self + 0x20));
    }
    else {
        v1 = *(uint8_t **)(self + 0x20);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                BSTArrayHeapAllocator_Deallocate(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v1 + 0x10));
            BSTArrayHeapAllocator_dtor(v1);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x20) = 0;
    }
    if (!((*(int64_t *)(arData + 0x28) == 0) || (*(int *)(*(int64_t *)(arData + 0x28) + 0x18) == 0))) {
        if (*(int64_t *)(self + 0x28) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v3 = (uint8_t *)BGSKeywordForm_ctor(this_00);
            }
            *(uint8_t **)(self + 0x28) = v3;
        }
        (*(void (**)(int64_t *, uint64_t))(**(int64_t **)(self + 0x28) + 0x30))(*(int64_t **)(self + 0x28),*(uint64_t *)(arData + 0x28));
    }
    else {
        (*(void (**)(uint8_t *))(*(int64_t *)self + 0x10))(self);
    }
    *(uint16_t *)(self + 0x34) = *(uint16_t *)(arData + 0x34);
    return self;
}
}   // namespace ns_TESNPC_InstanceData_operator_assign

// @f4 0x1405ccdc0  shared/tesforms/objects/BGSMod_Bridge.h:326
namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESNPC {
extern int (__cdecl *imp_stricmp)(const char*, const char*);

struct Named
{
    char pad00[0x10];
    const char* name;       // 0x10

    uint8_t BGSMod_Property_Bridge_Entry_operator_eq_TESNPC(const char* other);
};

static inline int Equals(const char* a, const char* b)
{
    if (a && b)
        return imp_stricmp(a, b) == 0;
    return 0;
}

uint8_t Named::BGSMod_Property_Bridge_Entry_operator_eq_TESNPC(const char* apName)
{
    return Equals(name, apName);
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESNPC

// @f4 0x1405cd0d0  bscore/bsthashmap.h:435
namespace ns_BSTHashMapBase_CopyKV_operator_call_float {
void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_float(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(v1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_float

// @f4 0x1405cd0f0  bscore/bsthashmap.h:435
void BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_BGSCharacterMorph(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(v1);
    return 1;
}

// @f4 0x1405cd110  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSHeadPart_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSHeadPart.
BGSHeadPart* TESForm_DefaultFormIDResolver_BGSHeadPart_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSHeadPart_operator_call

// @f4 0x1405cd140  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESFurniture_operator_call {
// src: RTTI
class TESFurniture : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESFurniture.
TESFurniture* TESForm_DefaultFormIDResolver_TESFurniture_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESFurniture*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESFurniture_operator_call

// @f4 0x1405cd170  shared/tesforms/character/TESNPC.cpp:1599
namespace ns_AddNpcsToListFunctor_operator_call {

class TESNPC {
public:
    SEX GetSex();
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

extern void* pPlayer_2;

static inline void AddItem(ScrapArray* arr, TESNPC* npc)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arr);
    uint32_t index = arr->AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        TESNPC** slot = (TESNPC**)((uint8_t*)arr->data + (uint64_t)index * 8);
        if (slot) {
            *slot = npc;
        }
    }
}

class Collector {
public:
    void* race;
    SEX sex;
    bool needFlag;
    ScrapArray* out;

    int AddNpcsToListFunctor_operator_call(TESNPC* npc);
};

int Collector::AddNpcsToListFunctor_operator_call(TESNPC* apForm)
{
    if (*(void**)(apForm + 0x1b8) == race && apForm->GetSex() == sex) {
        if (!needFlag || ((uint8_t)(*(uint32_t*)(apForm + 0x70) >> 2) & 1)) {
            if (apForm != *(TESNPC**)((uint8_t*)pPlayer_2 + 0xe0)) {
                AddItem(out, apForm);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AddNpcsToListFunctor_operator_call

// @f4 0x1405cd280  shared/tesforms/objects/BGSMod_Bridge.h:298
namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESNPC {
extern "C" void BGSMod_Property_Bridge_Entry_operator_call_TESNPC(void* self, void* arData, void* arMod, void* apObj, uint8_t acRank)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(arData, arMod, apObj, acRank);
    }
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESNPC

// @f4 0x1405cd320  shared/tesforms/character/TESNPC.cpp:5665
namespace ns_FindMinMaxRelationships_operator_call {
extern "C" int BGSRelationship_GetRelationshipLevel(void* self);
extern "C" int BGSRelationship_GetRelationshipValue(int value);

struct Cls {
    void* ptr00;
    int maxValue;
    uint32_t pad0c;
    void* ptr10;
    int minValue;
};

extern "C" int FindMinMaxRelationships_operator_call(Cls* self, void* apRel)
{
    if (apRel != nullptr) {
        int value = BGSRelationship_GetRelationshipValue(BGSRelationship_GetRelationshipLevel(apRel));
        if (value > self->maxValue) {
            self->maxValue = value;
            self->ptr00 = apRel;
        }
        if (value < self->minValue) {
            self->minValue = value;
            self->ptr10 = apRel;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindMinMaxRelationships_operator_call

// @f4 0x1405cd370  shared/tesforms/character/TESNPC.cpp:848
namespace ns_FindPackageFunctor_operator_call {
extern "C" bool TESPackage_QualifyAsCurrentPackage(void* self, void* arg);

struct FindPackageFunctor_operator_call_Struct {
    void* unk00;
    void* unk08;
};

extern "C" int FindPackageFunctor_operator_call(FindPackageFunctor_operator_call_Struct* self, void* apForm)
{
    if (apForm != nullptr) {
        if (TESPackage_QualifyAsCurrentPackage(apForm, self->unk08)) {
            self->unk00 = apForm;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindPackageFunctor_operator_call

// @f4 0x1405cd3c0  shared/tesforms/character/TESNPC.cpp:5736
namespace ns_MakeFriendanEnemyofPlayerfunctor_operator_call {
extern "C" int BGSRelationship_GetRelationshipLevel(void* self);
extern "C" void* Actor_GetNPC(void* self);
extern "C" void BGSRelationship_SetRelationshipLevel_TESNPC(void* self, void* a, int b);
extern "C" void* pPlayer_2;

extern "C" int MakeFriendanEnemyofPlayerfunctor_operator_call(void* self, void* apRel)
{
    if (apRel != nullptr) {
        if (BGSRelationship_GetRelationshipLevel(apRel) <= 3) {
            void* global = pPlayer_2;
            void* field = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apRel) + 0x28);
            void* result = Actor_GetNPC(global);
            BGSRelationship_SetRelationshipLevel_TESNPC(field, result, BGSRelationship::FOE);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MakeFriendanEnemyofPlayerfunctor_operator_call

// @f4 0x1405cd410  shared/tesforms/character/TESNPC.h:836
namespace ns_TESNPCHelper_MergeHeadPartsFunctor_operator_call {
bool IsSelectedValue(int value);

class BSScrapArrayOfPointers
{
public:
    uint32_t AddUnique(void* const& item);
};

struct Part
{
    char pad00[0x74];
    int index;              // 0x74
    void** children;        // 0x78
    char pad80[8];
    uint32_t childCount;    // 0x88

    void** begin() const { return childCount == 0 ? 0 : children; }
    void** end() const { return childCount == 0 ? 0 : children + childCount; }
};

struct Collector
{
    BSScrapArrayOfPointers* array;    // 0x00
    uint32_t* usedFlags;                        // 0x08

    int TESNPCHelper_MergeHeadPartsFunctor_operator_call(void* apPart);
};

int Collector::TESNPCHelper_MergeHeadPartsFunctor_operator_call(void* apPart)
{
    Part* part = (Part*)apPart;
    if (part)
    {
        bool used = (*usedFlags & (1 << part->index)) != 0;
        bool unselected = !IsSelectedValue(part->index);
        if (!used || unselected)
        {
            array->AddUnique(apPart);
            *usedFlags |= 1 << part->index;
            Collector doMergeExtraParts = *this;
            void** it = part->begin();
            void** last = part->end();
            for (; it != last; ++it)
            {
                if (doMergeExtraParts.TESNPCHelper_MergeHeadPartsFunctor_operator_call(*it) != 1)
                    break;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPCHelper_MergeHeadPartsFunctor_operator_call

// @f4 0x1405cd510  shared/tesforms/character/TESNPC.cpp:4499
namespace ns_RemovePartsFromList_operator_call {
class BGSHeadPart;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
            if (GetData()[i] == aItem) uiFound = i;
        return uiFound;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiAfter = size - auiIndex - auiCount;
        uint32_t uiMove = uiAfter < auiCount ? uiAfter : auiCount;
        MoveItems(GetData(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

namespace
{
    // Removes each visited head part from a scrap list; stops and records a failure when one is missing.
    struct RemovePartsFromList
    {
        BSTArray<BGSHeadPart*, BSScrapArrayAllocator>* pList;
        bool bFailed;

        BSContainer::ForEachResult operator()(BGSHeadPart* apPart);
    };

    // src: PC_PDB_2019 0x1405cd510
    BSContainer::ForEachResult RemovePartsFromList::operator()(BGSHeadPart* apPart)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apPart)
        {
            uint32_t uiIndex = pList->Find(apPart);
            if (uiIndex == 0xFFFFFFFF)
            {
                bFailed = true;
                eResult = BSContainer::Stop;
            }
            else
                pList->Remove(uiIndex);
        }
        return eResult;
    }
}
}   // namespace ns_RemovePartsFromList_operator_call

// @f4 0x1405cd750
namespace ns_BSSimpleList_TESNPC_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESNPC_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESNPC_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESNPC_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESNPC_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESNPC_scalar_deleting_dtor

// @f4 0x1405cd7b0
namespace ns_BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd830
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd8b0
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd930
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_TESBoundObject_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd9b0
namespace ns_BSTEventSink_MenuOpenCloseEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_MenuOpenCloseEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_MenuOpenCloseEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_MenuOpenCloseEvent_vftable;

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
}   // namespace ns_BSTEventSink_MenuOpenCloseEvent_scalar_deleting_dtor

// @f4 0x1405cda00
namespace ns_BSTHashMap_scalar_deleting_dtor_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_uint_float(void*, int);

void* BSTHashMap_scalar_deleting_dtor_float(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_uint_float((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_float

// @f4 0x1405cda60
namespace ns_BSTHashMap_scalar_deleting_dtor_BGSCharacterMorph {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_Transform(void*, int);

void* BSTHashMap_scalar_deleting_dtor_BGSCharacterMorph(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_Transform((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_BGSCharacterMorph

// @f4 0x1405cdac0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_float_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_BSTScatterTableDefaultKVStorage

// @f4 0x1405cdb10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Transform {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_Transform(void** self, uint32_t flags) {
    self[5] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Transform

// @f4 0x1405cdb60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float {
struct MemoryManager;
struct Stream;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float

// @f4 0x1405cdbb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BGSHeadPart {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BGSHeadPart(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BGSHeadPart

// @f4 0x1405cdc00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor {
struct MemoryManager;
struct Stream;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor

// @f4 0x1405cdc50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BODY_MORPH_REGION {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BODY_MORPH_REGION(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BODY_MORPH_REGION

// @f4 0x1405cdcb0
namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESNPC_45_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteBoundObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteBoundObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESNPC_45_vftable;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor

// @f4 0x1405cdd20
namespace ns_ConcreteFormFactory_TESNPC_45_scalar_deleting_dtor {
extern const void* ConcreteFormFactory_TESNPC_45_vftable[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void IFormFactory_UnregisterFormFactory(unsigned char type);
extern void IFormFactory_dtor(void* factory);
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
// src: RTTI ConcreteFormFactory<TESNPC,45>; reasoned deleting destructor name.
void* DeleteTESNPCFormFactory(void* factory, unsigned int flags)
{
    *static_cast<const void**>(factory) = ConcreteFormFactory_TESNPC_45_vftable;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_scalar_deleting_dtor

// @f4 0x1405cdd90
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESNPC_45_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESNPC_45_vftable;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor

// @f4 0x1405cde00
namespace ns_BSTransformExtra_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiExtraData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTransformExtra_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiExtraData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTransformExtra_scalar_deleting_dtor

// @f4 0x1405cde60
namespace ns_CreatureSounds_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct CreatureSounds {
    BSTArrayHeapAllocator allocator;
    uint32_t ConsciousLoopsA_iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* CreatureSounds_scalar_deleting_dtor(CreatureSounds* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->ConsciousLoopsA_iSize = 0;
    }
    BSTArrayBase_dtor(&object->ConsciousLoopsA_iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CreatureSounds_scalar_deleting_dtor

// @f4 0x1405cdee0
namespace ns_BGSCharacterTint_Entries_scalar_deleting_dtor {
struct Entries;

struct Entries
{
    void* EntriesA_pBuffer; // +0x0
    uint8_t pad8[0x8];
    int EntriesA_iSize; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSCharacterTint_Entries_Clear(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSCharacterTint_Entries_scalar_deleting_dtor(Entries* apArg1, int apArg2)
{
    BGSCharacterTint_Entries_Clear(apArg1, apArg2);
    if (apArg1->EntriesA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->EntriesA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->EntriesA_iSize);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace ns_BGSCharacterTint_Entries_scalar_deleting_dtor

// @f4 0x1405cdf60
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSCharacterMorph {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BGSCharacterMorph(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSCharacterMorph
