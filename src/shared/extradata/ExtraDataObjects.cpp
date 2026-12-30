// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "AITimeStamp.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include <pshpack1.h>
#include <poppack.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "shared/ActorHandle.h"
#include "shared/BGSLoadFormData.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ManagedObject.h"
#include "shared/Member18_Object.h"
#include "shared/ReferenceHandle.h"
#include "shared/SavedContext.h"
#include "shared/Vector3.h"
#include "BSFixedString.h"
#include "shared/BGSObjectInstance.h"
#include "shared/RefObject.h"
#include "shared/BSTArrayConstIterator.h"
#include "ActorState.h"
#include "shared/NiColorA.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BGSChangeFlags.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "fields/ExtraCulledBone.h"
#include "fields/ExtraRunOncePacks.h"
#include "fields/ExtraEditorRef3DData.h"
#include "fields/ExtraTextDisplayData.h"
#include "types/ExtraActivateRef.h"
#include "types/TESTopic.h"
#include "types/DialogueItem.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSSoundCategory.h"
#include "types/NiControllerSequence.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSMessage.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESRace.h"
#include "types/MarkerUsedData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiNode.h"
#include "types/BGSKeyword.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLightingTemplate.h"
#include "types/TESImageSpace.h"
#include "types/BGSLocationRefType.h"
#include "types/TESFaction.h"
#include "types/ExtraActivateRefChildren.h"
#include "types/ExtraPoison.h"
#include "shared/HandleManager.h"
#include "types/BSInputEnableLayer.h"
#include "types/ExtraRadioRepeater.h"
#include "types/TESPackage.h"
#include "types/BGSEncounterZone.h"
#include "NiMatrix3.h"
#include "types/BGSListForm.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/BGSNumericIDIndex.h"
#include "types/BGSSaveLoadFormInfo.h"
#include "types/BGSSaveLoadFormHeader.h"
#include "types/ExtraLinkedRef.h"
#include "types/ExtraFactionChanges.h"
#include "types/ExtraAmmo.h"
#include "types/ExtraLastFinishedSequence.h"
#include "enums/LEV_CREA_MODIFIER.h"
#include "enums/LOCK_LEVEL.h"
#include "enums/LeveledListAllBelowForce.h"

// @f4 0x1400b7040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExtraDataObjects_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataObjects_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExtraDataObjects_lambda_3917b636_operator_call

// @f4 0x1400b7090  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataObjects_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1400b7100  bsmain/Setting.h:704
namespace ns_ExtraDataObjects_lambda_b4f61d57_operator_call {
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

int ExtraDataObjects_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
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
}   // namespace ns_ExtraDataObjects_lambda_b4f61d57_operator_call

// @f4 0x1400b7160  bsmain/Setting.h:728
struct S { uint8_t* flag; void* obj; };
int ExtraDataObjects_lambda_8070c6ed_operator_call(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}

// @f4 0x1400b71a0  shared/extradata/ExtraDataObjects.cpp:160
namespace ns_ExtraAnimGraphManager_ctor {
// The class vtable.  src: RTTI (??_7ExtraAnimGraphManager@@6B@)
extern "C" void* ExtraAnimGraphManager_vftable[];

// The reference-counted object held by the argument.  src: reasoned name
struct BSAnimationGraphManager {
    uint8_t m_pad00[8];
    volatile long m_lCount;   // +0x08
};

// The argument record.  src: reasoned name
struct Arg {
    BSAnimationGraphManager* m_pRef;   // +0x00
};

// The extra animation graph manager.  src: RTTI (ExtraAnimGraphManager)
struct ExtraAnimGraphManager {
    void* m_pVTable;          // +0x00
    uint64_t m_uField08;      // +0x08
    uint16_t m_uField10;      // +0x10
    uint8_t m_ucField12;      // +0x12
    uint8_t m_pad13[5];
    BSAnimationGraphManager* m_pField18;   // +0x18
    uint32_t m_uField20;      // +0x20
    uint8_t m_ucField24;      // +0x24
    uint8_t m_pad25[3];
};

// Initialises the manager.  src: RTTI (ExtraAnimGraphManager)
ExtraAnimGraphManager* ExtraAnimGraphManager_ctor(ExtraAnimGraphManager* self, Arg* arspAnimGraphMgr)
{
    void** pVTable = &self->m_pVTable;
    self->m_ucField12 = 0x10;
    *pVTable = ExtraAnimGraphManager_vftable;
    self->m_uField08 = 0;
    self->m_uField10 = 0;
    self->m_pField18 = arspAnimGraphMgr->m_pRef;
    if (arspAnimGraphMgr->m_pRef)
        _InterlockedIncrement(&arspAnimGraphMgr->m_pRef->m_lCount);
    self->m_uField20 = 0;
    self->m_ucField24 = 0;
    return self;
}
}   // namespace ns_ExtraAnimGraphManager_ctor

// @f4 0x1400b7250  shared/extradata/ExtraDataObjects.cpp:171
namespace ns_ExtraAnimGraphManager_QAnimationGraphManager {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class BSAnimationGraphManager {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

bool ExtraAnimGraphManager_QAnimationGraphManager(uint64_t self, uint64_t arReturnedAnimGraphMgr)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arReturnedAnimGraphMgr);
    if (!(value61 == value101)) {
        if (!(value61 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
        }
        *reinterpret_cast<uint64_t*>(arReturnedAnimGraphMgr) = value61;
        if (!(value101 == 0)) {
            const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value));
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value101);
                reinterpret_cast<BSAnimationGraphManager*>(value101)->Invoke(1);
            }
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arReturnedAnimGraphMgr);
    return value561 != static_cast<uint64_t>(0);
}
}   // namespace ns_ExtraAnimGraphManager_QAnimationGraphManager

// @f4 0x1400b72a0  shared/extradata/ExtraDataObjects.cpp:177
namespace ns_ExtraAnimGraphManager_SetAnimationGraphManager {
struct BSAnimationGraphManager
{
    virtual void Release(int flags) = 0;

    long uiRefCount;
};

struct ExtraAnimGraphManager
{
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    BSAnimationGraphManager* spAnimGraphMgr;
    void SetAnimationGraphManager(BSAnimationGraphManager** source);
};

void ExtraAnimGraphManager::SetAnimationGraphManager(BSAnimationGraphManager** arspAnimGraphMgr)
{
    BSAnimationGraphManager* incoming = *arspAnimGraphMgr;
    BSAnimationGraphManager* previous = spAnimGraphMgr;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);

        spAnimGraphMgr = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}
}   // namespace ns_ExtraAnimGraphManager_SetAnimationGraphManager

// @f4 0x1400b76a0  shared/extradata/ExtraDataObjects.cpp:271
namespace ns_ExtraDismemberedLimbs_RemoveLimb {
extern "C" {

}

// src: reasoned name
void SetEntryFlagByType(void* owner, uint32_t aeLimb, uint8_t abRemoved)
{
    uint8_t* object = static_cast<uint8_t*>(owner);
    for (uint32_t index = 0; index < *reinterpret_cast<uint32_t*>(object + 0x30); ++index) {
        uint8_t* entry = (*reinterpret_cast<uint8_t***>(object + 0x20))[index];
        if (entry && entry[0x24] == aeLimb) {
            entry[0x27] = abRemoved;
        }
    }
}
}   // namespace ns_ExtraDismemberedLimbs_RemoveLimb

// @f4 0x1400b76f0  shared/extradata/ExtraDataObjects.cpp:283
namespace ns_ExtraDismemberedLimbs_GetDismemberedLimb {
// src: PC_PDB_2019 type names and layouts
namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
enum CAUSE_OF_DEATH : int;
}


// src: PC_PDB_2019 array type and allocator
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name for the index of the first matching element
    template <class Predicate>
    unsigned int FindIndex(const Predicate& matches) const
    {
        const unsigned int notFound = static_cast<unsigned int>(-1);
        unsigned int foundIndex = notFound;
        for (unsigned int index = 0; index < this->size && foundIndex == notFound; index++) {
            if (matches((*this)[index])) {
                foundIndex = index;
            }
        }
        return foundIndex;
    }

    const T& operator[](size_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 layout
class DismemberedLimb {
public:
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
    bool bObjectArrayIdentical;
    bool bLimbRemoved;
    bool bDisintegrationEffect;
};

// src: PC_PDB_2019 layout
class ExtraDismemberedLimbs : public BSExtraData {
public:
    DismemberedLimb* GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;

private:
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> DismemberedLimbs;
    TESForm* pDeathObject;
    BGSBodyPartDefs::CAUSE_OF_DEATH eCauseofDeath;
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;
};

namespace {
// src: reasoned name for the limb index predicate
struct MatchesLimb {
    BGSBodyPartDefs::LIMB_ENUM limbType;

    bool operator()(const DismemberedLimb* limb) const
    {
        return limb && limb->cLimb == limbType;
    }
};
}

// src: PC_PDB_2019 0x1400b76f0
DismemberedLimb* ExtraDismemberedLimbs::GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const
{
    const MatchesLimb matches = {aeLimb};
    const unsigned int foundIndex = DismemberedLimbs.FindIndex(matches);
    return foundIndex < DismemberedLimbs.size ? DismemberedLimbs[foundIndex] : nullptr;
}
}   // namespace ns_ExtraDismemberedLimbs_GetDismemberedLimb

// @f4 0x1400b7760  shared/extradata/ExtraDataObjects.cpp:325
namespace ns_ExtraDismemberedLimbs_GetExplodedTorso {
struct Item {
    uint8_t pad0[0x24];
    uint8_t flag24;
    uint8_t flag25;
};

struct List {
    uint8_t pad0[0x20];
    Item** data;
    uint8_t pad28[0x8];
    uint32_t count;

    bool Check();
};

bool List::Check()
{
    Item** it = 0;
    if (count != 0)
        it = data;
    Item** end = 0;
    if (count != 0)
        end = data + count;
    for (; it != end; ++it) {
        if ((*it)->flag24 == 0 && (*it)->flag25 != 0)
            return true;
    }
    return false;
}
}   // namespace ns_ExtraDismemberedLimbs_GetExplodedTorso

// @f4 0x1400b77a0  shared/extradata/ExtraDataObjects.cpp:294
namespace ns_ExtraDismemberedLimbs_CheckDismemberedLimbsIdentical {
// Compares the payloads of two entries.  src: traced callee
extern "C" bool CompareArrays_BGSObjectInstance(void* left, void* right);

// One entry's payload: a key at +0x18 and four tag bytes at +0x24.
// src: reasoned name
struct EntryPayload {
    char pad00[0x18];
    uint64_t key18;    // +0x18
    char pad20[4];
    uint8_t tag24;     // +0x24
    uint8_t tag25;     // +0x25
    uint8_t tag26;     // +0x26
    uint8_t tag27;     // +0x27
};

// The object compared: a form word, its entry pointers and the entry count.
// src: reasoned name
struct ExtraDismemberedLimbs {
    char pad00[0x18];
    uint16_t sLimbs;         // +0x18
    char pad1a[6];
    EntryPayload** DismemberedLimbs_pBuffer;  // +0x20
    char pad28[8];
    uint32_t DismemberedLimbs_iSize;        // +0x30
    bool CheckDismemberedLimbsIdentical(ExtraDismemberedLimbs* right);
};

// Reports whether two entry lists hold the same entries in the same order.
// src: reasoned name
bool ExtraDismemberedLimbs::CheckDismemberedLimbsIdentical(ExtraDismemberedLimbs* apDismemberedLimbs)
{
    if (apDismemberedLimbs->sLimbs != sLimbs)
        return false;

    uint32_t count = DismemberedLimbs_iSize;
    if (apDismemberedLimbs->DismemberedLimbs_iSize != count)
        return false;

    uint32_t i = 0;
    if (count != 0) {
        EntryPayload** pb = apDismemberedLimbs->DismemberedLimbs_pBuffer;
        EntryPayload** pa = DismemberedLimbs_pBuffer;
        for (; i < count; ++i) {
            EntryPayload* a = pa[i];
            EntryPayload* b = pb[i];

            if (a->tag24 != b->tag24)
                return false;
            if (a->tag25 != b->tag25)
                return false;
            if (a->tag26 != b->tag26)
                return false;
            if (a->tag27 != b->tag27)
                return false;
            if (a->key18 != b->key18)
                return false;
            if (!CompareArrays_BGSObjectInstance(a, b))
                return false;
        }
    }
    return true;
}
}   // namespace ns_ExtraDismemberedLimbs_CheckDismemberedLimbsIdentical

// @f4 0x1400b7860  shared/extradata/ExtraDataObjects.cpp:366
namespace ns_ExtraCulledBone_ctor_BSFixedString {
struct FixedString;

struct BoneArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct BoneArrayCount
{
    uint32_t count;
};

class BSExtraData;
struct ExtraCulledBone
{
    const void* vtable;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
    BoneArrayStorage storage;
    BoneArrayCount length;

    ExtraCulledBone* ExtraCulledBone_ctor_BSFixedString(const FixedString& nodeName, const FixedString& boneName);
};

extern const void* const ExtraCulledBone_vftable[];
BoneArrayStorage* BSTArrayHeapAllocator_ctor(BoneArrayStorage* storage);
BoneArrayCount* BSTArrayBase_ctor(BoneArrayCount* count);
uint32_t BSTArray_Add_BSTTuple_BSFixedString(BoneArrayStorage* storage, const FixedString& nodeName, const FixedString& boneName);

ExtraCulledBone* ExtraCulledBone::ExtraCulledBone_ctor_BSFixedString(const FixedString& arCulledBone, const FixedString& arParentBone)
{
    type = 0xc1;
    next = 0;
    flags = 0;
    vtable = ExtraCulledBone_vftable;
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&length);
    BSTArray_Add_BSTTuple_BSFixedString(&storage, arCulledBone, arParentBone);
    return this;
}
}   // namespace ns_ExtraCulledBone_ctor_BSFixedString

// @f4 0x1400b78e0  shared/extradata/ExtraDataObjects.cpp:372
namespace ns_ExtraCulledBone_dtor {
extern "C" char ExtraCulledBone_vftable[];
extern "C" char BSExtraData_vftable[];
extern "C" void BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_dtor(void* p);
struct ExtraCulledBone { void* vtbl; };
void ExtraCulledBone_dtor(ExtraCulledBone* self) {
    self->vtbl = ExtraCulledBone_vftable;
    BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_dtor((char*)self + 0x18);
    self->vtbl = BSExtraData_vftable;
}
}   // namespace ns_ExtraCulledBone_dtor

// @f4 0x1400b7920  shared/extradata/ExtraDataObjects.cpp:379
namespace ns_ExtraCulledBone_AddCulledBone {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* m_pData;   // +0x00

    bool operator==(const BSFixedString& aRhs) const { return m_pData == aRhs.m_pData; }
};

// src: PC_PDB_2019 (BSTTuple<A,B>)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return (data)[auiIndex]; }

    // Forwarding references: Add(arCulledBoneC, arParentBoneC) deduces
    // T1 = T2 = BSFixedString const&, which is what the game's decorated name
    // (??$Add@AEBVBSFixedString@@AEBV1@@…) records.
    template <class A, class B>
    unsigned int Add(A&& aA, B&& aB);
};


// src: PC_PDB_2019 0x1400b7920 (ExtraCulledBone)
class ExtraCulledBone : public BSExtraData {
public:
    void AddCulledBone(const BSFixedString& arCulledBoneC, const BSFixedString& arParentBoneC);

    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> CulledBoneA;   // +0x18
};

// Adds the (bone, parent) pair unless the bone is already listed.
//
// Two source details are load-bearing:
//  - the comparison's left operand is the *reference* (`arCulledBoneC ==
//    rBones[i].first`), which is what makes the game's `cmp [r11],rdx`;
//  - the found case is an early `return`, leaving the Add as the last
//    statement — so it becomes the tail `jmp` and arParentBoneC stays in r8
//    (no rdi save).
void ExtraCulledBone::AddCulledBone(const BSFixedString& arCulledBoneC, const BSFixedString& arParentBoneC)
{
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>& rBones = CulledBoneA;

    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < rBones.GetSize() && index == (unsigned int)-1; ++i)
    {
        if (arCulledBoneC == rBones[i].first)
            index = i;
    }

    if (index != (unsigned int)-1)
        return;

    rBones.Add(arCulledBoneC, arParentBoneC);
}
}   // namespace ns_ExtraCulledBone_AddCulledBone

// @f4 0x1400b7980  shared/extradata/ExtraDataObjects.cpp:388
namespace ns_ExtraCulledBone_RemoveCulledBone {
// src: PC_PDB_2019 0x1400b7980

class BSFixedString
{
public:
	const char* pData;
};

template <class T1, class T2>
class BSTTuple
{
public:
	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	void Remove(unsigned int auiIndex, unsigned int auiCount);

	unsigned int GetSize() const
	{
		return size;
	}

	T* GetData()
	{
		return (T*)data;
	}

	T& operator[](unsigned int auiIndex)
	{
		return ((T*)data)[auiIndex];
	}
};

class ExtraCulledBone
{
public:
	void RemoveCulledBone(const BSFixedString& arCulledBoneC);

	unsigned char m_uiUnk00[0x18];
	BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> m_kCulledBones;
};

void BSTArray_Remove_BSTTuple_BSFixedString(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>* array, unsigned int index, unsigned int count);

void ExtraCulledBone::RemoveCulledBone(const BSFixedString& arCulledBoneC)
{
	BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>& bones = m_kCulledBones;
	unsigned int uiIndex = (unsigned int)-1;
	unsigned int uiCount = bones.GetSize();
	for (unsigned int i = 0; i < uiCount; i++)
	{
		if (uiIndex != (unsigned int)-1)
			break;
		if (arCulledBoneC.pData == bones[i].first.pData)
			uiIndex = i;
	}

	if (uiIndex != (unsigned int)-1)
		BSTArray_Remove_BSTTuple_BSFixedString(&bones, uiIndex, 1);
}
}   // namespace ns_ExtraCulledBone_RemoveCulledBone

// @f4 0x1400b79e0  shared/extradata/ExtraDataObjects.cpp:395
extern "C" void BSTArray_ConditionalRemove_lambda_dcce5b1a(void* self, void* arg, bool flag);
void ExtraCulledBone_RemoveCulledBonesForParent(void* self, void* arg) {
    void* local = arg;
    BSTArray_ConditionalRemove_lambda_dcce5b1a((char*)self + 0x18, &local, true);
}

// @f4 0x1400b7a10  shared/extradata/ExtraDataObjects.cpp:6092
namespace ns_ExtraCulledBone_SaveGame {
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x1400b7a10 (declaration types; members are read and written at byte offsets)

uint8_t* BSFixedString_QString(uint8_t*);
void BGSSaveGameBuffer_SaveString(uint8_t*, uint8_t*, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue(uint8_t*, uint32_t);

void ExtraCulledBone_SaveGame(uint8_t* self, uint8_t* apSaveGameBuffer)
{
    uint32_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t t0;
    uint8_t* string;
    v0 = ((((uint64_t)(self + 0x18) != (uint64_t)0)) ? (((fields::ExtraCulledBone *)self)->CulledBoneA_iSize) : (0));
    v1 = ((((uint64_t)(self + 0x18) != (uint64_t)0)) ? ((self + 0x18)) : (0));
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, v0);
    if ((v0 != 0)) {
        v2 = 0;
        v3 = (uint64_t)v0;
        do {
            t0 = *(uint64_t*)(v1);
            string = BSFixedString_QString((uint8_t*)(t0 + v2));
            BGSSaveGameBuffer_SaveString(apSaveGameBuffer, string, 0);
            v2 = (v2 + (uint64_t)0x10);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v2;
        v5 = v3;
    } else {
        v4 = 0;
        v5 = 0;
    }
}
}   // namespace ns_ExtraCulledBone_SaveGame

// @f4 0x1400b7a90  shared/extradata/ExtraDataObjects.cpp:6099
extern "C" {
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* reader);
void BSTArray_SetSize_BSFixedString(BSTArrayHeapAllocator* allocator, uint32_t count);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void* reader, void* entry);
}

// src: reasoned name
void ReadArrayEntries(void* owner, void* reader)
{
    const uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<uint8_t*>(owner) + 0x18);
    BSTArray_SetSize_BSFixedString(allocator, count);

    if (count != 0) {
        uint64_t remaining = count;
        size_t offset = 0;
        do {
            BGSLoadGameBuffer_LoadStringA_BSFixedString(reader, static_cast<uint8_t*>(allocator->data) + offset);
            offset += 0x10;
        } while (--remaining != 0);
    }
}

// @f4 0x1400b7b10  shared/extradata/ExtraDataObjects.cpp:408
struct InterlockedWord4At0 {
    volatile long value;
};

extern unsigned char ExtraBiped_vftable[];

uint64_t ExtraBiped_ctor(uint64_t self, uint64_t aspBiped)
{
    *reinterpret_cast<uint8_t*>(self + 0x12) = 0x11;
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(self + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ExtraBiped_vftable);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(aspBiped);
    *reinterpret_cast<uint64_t*>(self + 0x18) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(aspBiped);
    if (value7 == 0) {
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value7)->value);
    return self;
}

// @f4 0x1400b7b50  shared/extradata/ExtraDataObjects.cpp:413
namespace ns_ExtraBiped_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class BipedAnim
{
public:
	~BipedAnim() throw();

	static void operator delete(void* memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
	}

	volatile long refCount;
	char data[28];
};

class BSExtraData
{
public:
	virtual ~BSExtraData() throw() {}
	char pad08[0x18 - 8];
};

struct Handle
{
	Handle() throw() : p(0) {}
	~Handle() throw()
	{
		BipedAnim* s = p;
		if (s && _InterlockedDecrement(&s->refCount) == 0)
			delete s;
	}
	void Reset() throw()
	{
		BipedAnim* s = p;
		if (s)
		{
			p = 0;
			if (_InterlockedDecrement(&s->refCount) == 0)
				delete s;
		}
	}
	BipedAnim* p;
};

// src: RTTI (class name)
class ExtraBiped : public BSExtraData
{
public:
	virtual ~ExtraBiped() throw();

	Handle shared;   // 0x18
};

ExtraBiped::~ExtraBiped() throw()
{
	shared.Reset();
}
}   // namespace ns_ExtraBiped_dtor

// @f4 0x1400b7c20  shared/extradata/ExtraDataObjects.cpp:430
namespace ns_ExtraLight_ctor {
// vftable of ExtraLight.  src: RTTI
extern const void* const ExtraLight_vftable[];


// NiPointer<T>: a counted reference.
struct LocalNiPointer {
    RefObject* object;
    void Construct(const LocalNiPointer& other) { object = other.object; RefObject* p = other.object; if (p) _InterlockedIncrement(&p->refCount); object = p; }
};

// ExtraLight's light data: the light, its owner, and the flags.
struct REFR_LIGHT {
    LocalNiPointer light;   // 00
    LocalNiPointer owner;   // 08
    uint32_t flags;             // 10
};

// src: RTTI - ExtraLight (BSExtraData type 0x29).
class BSExtraData;
struct ExtraLight {
    const void* const* vftable;   // 00
    BSExtraData* pNext;                   // 08
    uint16_t usFlags;               // 10
    uint8_t cEtype;                 // 12
    REFR_LIGHT LightData;      // 18

    ExtraLight* ExtraLight_ctor(const REFR_LIGHT& lightData);
};

// src: RTTI - ExtraLight constructor from the light data.
ExtraLight* ExtraLight::ExtraLight_ctor(const REFR_LIGHT& arLightData)
{
    cEtype = 0x29;
    pNext = NULL;
    usFlags = 0;
    vftable = ExtraLight_vftable;
    LightData.light.Construct(arLightData.light);
    LightData.owner.Construct(arLightData.owner);
    LightData.flags = arLightData.flags;
    return this;
}
}   // namespace ns_ExtraLight_ctor

// @f4 0x1400b7c80  shared/extradata/ExtraDataObjects.cpp:435
namespace ns_ExtraLight_dtor {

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

// src: RTTI (??_7ExtraLight@@6B@ at ExtraLight_vftable and ??_7BSExtraData@@6B@ at BSExtraData_vftable, the vtables of
// ExtraLight and of its base BSExtraData).
extern const void* ExtraLight_vftable;
extern const void* BSExtraData_vftable;

// ExtraLight's layout: BSExtraData (vtable, next, type) then two reference-counted pointers at +0x18 and +0x20.
struct ExtraLight
{
	const void*            m_vtable;  // 00
	BSExtraData*                  pNext;    // 08
	void*                  m_type;    // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20

	void ExtraLight_dtor();
};

// ExtraLight's destructor, written out because the target must carry the FUN_ name: releases the pointers at +0x20
// and +0x18, then leaves the object as a BSExtraData.
void ExtraLight::ExtraLight_dtor()
{
	m_vtable = &ExtraLight_vftable;
	m_second.Release();
	m_first.Release();
	m_vtable = &BSExtraData_vftable;
}
}   // namespace ns_ExtraLight_dtor

// @f4 0x1400b7ce0  shared/extradata/ExtraDataObjects.cpp:650
namespace ns_ExtraFollower_RemoveNonFollowers {
extern __declspec(thread) uint32_t etMemContextS;

struct ItemArray
{
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;

    void BSTArray_ConditionalRemove_lambda_ffaf301c(void* const& item, bool flag);
};

struct ExtraFollower
{
    void* unk00;
    uint64_t pNext;
    uint64_t unk10;
    ItemArray items;

    void ExtraFollower_RemoveNonFollowers(void* item);
};

// Runs the array update for one item under memory context 0x5e.
void ExtraFollower::ExtraFollower_RemoveNonFollowers(void* arLeader)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x5e;
    void* value = arLeader;
    items.BSTArray_ConditionalRemove_lambda_ffaf301c(value, false);
    etMemContextS = saved.value;
}
}   // namespace ns_ExtraFollower_RemoveNonFollowers

// @f4 0x1400b7d40  shared/extradata/ExtraDataObjects.cpp:443
namespace ns_REFR_LOCK_GetLockLevel {
struct Reference;
struct PlayerCharacter;
struct Key;

extern uint8_t iLockLevelMaxImpossible_uValue_str;
extern float fLeveledLockMult_uValue_str;
extern PlayerCharacter* pPlayer_2;

uint16_t TESObjectREFR_GetCalcLevel_bool(Reference* reference, bool useMinimumLevel);
uint16_t Actor_GetLevel(PlayerCharacter* player);
int32_t REFR_LOCK_NumericValueToEnum(int32_t difficulty);

struct REFR_LOCK
{
    uint8_t cBaseLevel;
    Key* pKey;
    uint8_t cFlags;
};

int32_t REFR_LOCK_GetLockLevel(const REFR_LOCK& lock, Reference* apOwner)
{
    int32_t difficulty = lock.cBaseLevel;
    if (static_cast<uint8_t>(difficulty) != iLockLevelMaxImpossible_uValue_str && (lock.cFlags & 4))
    {
        const uint16_t level = apOwner ? TESObjectREFR_GetCalcLevel_bool(apOwner, false) : Actor_GetLevel(pPlayer_2);
        difficulty += static_cast<int32_t>(fLeveledLockMult_uValue_str) * level;
        if (difficulty > 99)
            difficulty = 99;
    }
    return REFR_LOCK_NumericValueToEnum(difficulty);
}
}   // namespace ns_REFR_LOCK_GetLockLevel

// @f4 0x1400b7db0  shared/extradata/ExtraDataObjects.cpp:451
namespace ns_REFR_LOCK_GetLevel {
extern "C" {
extern uint8_t iLockLevelMaxImpossible_uValue_str;
extern float fLeveledLockMult_uValue_str;
extern void* pPlayer_2;

uint16_t TESObjectREFR_GetCalcLevel_bool(void* context, uint32_t index);
uint16_t Actor_GetLevel(void* manager);
}

// src: reasoned name
int GetAdjustedLevel(const uint8_t* data, void* apOwner)
{
    int level = data[0];
    if (static_cast<uint8_t>(level) != iLockLevelMaxImpossible_uValue_str && (data[0x10] & 4)) {
        uint16_t referenceLevel;
        if (apOwner)
            referenceLevel = TESObjectREFR_GetCalcLevel_bool(apOwner, 0);
        else
            referenceLevel = Actor_GetLevel(pPlayer_2);

        level += static_cast<int>(fLeveledLockMult_uValue_str) * referenceLevel;
        if (level > 99)
            level = 99;
    }
    return level;
}
}   // namespace ns_REFR_LOCK_GetLevel

// @f4 0x1400b7e10  shared/extradata/ExtraDataObjects.cpp:471
namespace ns_REFR_LOCK_SetLocked {
struct REFR_LOCK {
    unsigned char unk00[0x10];
    unsigned char cFlags;  // 0x10
    unsigned int uiNumTries;   // 0x14
    void SetLocked(bool set);
};

void REFR_LOCK::SetLocked(bool abLocked)
{
    if (abLocked) {
        cFlags |= 1;
    } else {
        cFlags &= 0xfe;
        uiNumTries = 0;
    }
}
}   // namespace ns_REFR_LOCK_SetLocked

// @f4 0x1400b7e90  shared/extradata/ExtraDataObjects.cpp:533
bool REFR_LOCK_IsInaccessible(unsigned int x)
{
    if (((x - 5u) & ~3u) == 0) {
        if (x != 6u)
            return true;
    }
    return false;
}

// @f4 0x1400b7eb0  shared/extradata/ExtraDataObjects.cpp:549
namespace ns_REFR_LOCK_NumericValueToEnum {
extern int iLockLevelMaxEasy_uValue_str; // iLockLevelMaxEasy
extern int iLockLevelMaxAverage_uValue_str; // iLockLevelMaxAverage
extern int iLockLevelMaxHard_uValue_str; // iLockLevelMaxHard
extern int iLockLevelMaxVeryHard_uValue_str; // iLockLevelMaxVeryHard
extern int iLockLevelMaxBarred_uValue_str; // iLockLevelMaxBarred
extern int iLockLevelMaxChained_uValue_str; // iLockLevelMaxChained
extern int iLockLevelMaxTerminal_uValue_str; // iLockLevelMaxTerminal
extern int iLockLevelMaxInaccessible_uValue_str; // iLockLevelMaxInaccessible

// src: the iLockLevelMax settings define inclusive limits for the lock categories.
int ClassifyLockLevel(int aiVal)
{
    if (aiVal <= iLockLevelMaxEasy_uValue_str)
        return LL_EASY;
    if (aiVal <= iLockLevelMaxAverage_uValue_str)
        return LL_AVERAGE;
    if (aiVal <= iLockLevelMaxHard_uValue_str)
        return LL_HARD;
    if (aiVal <= iLockLevelMaxVeryHard_uValue_str)
        return LL_VERYHARD;
    if (aiVal <= iLockLevelMaxBarred_uValue_str)
        return LL_BARRED;
    if (aiVal <= iLockLevelMaxChained_uValue_str)
        return LL_CHAINED;
    if (aiVal <= iLockLevelMaxTerminal_uValue_str)
        return LL_TERMINAL;
    return aiVal <= iLockLevelMaxInaccessible_uValue_str ? 5 : 4;
}
}   // namespace ns_REFR_LOCK_NumericValueToEnum

// @f4 0x1400b7f30  shared/extradata/ExtraDataObjects.cpp:581
extern uint8_t iLockLevelMaxEasy_uValue_str;
extern uint8_t iLockLevelMaxAverage_uValue_str;
extern uint8_t iLockLevelMaxHard_uValue_str;
extern uint8_t iLockLevelMaxVeryHard_uValue_str;
extern uint8_t iLockLevelMaxBarred_uValue_str;
extern uint8_t iLockLevelMaxChained_uValue_str;
extern uint8_t iLockLevelMaxTerminal_uValue_str;
extern uint8_t iLockLevelMaxInaccessible_uValue_str;
extern uint8_t iLockLevelMaxImpossible_uValue_str;

uint8_t REFR_LOCK_EnumToNumericValue(int value)
{
    uint8_t result = 0;
    switch (value)
    {
    case 0: result = iLockLevelMaxEasy_uValue_str; break;
    case 1: result = iLockLevelMaxAverage_uValue_str; break;
    case 2: result = iLockLevelMaxHard_uValue_str; break;
    case 3: result = iLockLevelMaxVeryHard_uValue_str; break;
    case 4: result = iLockLevelMaxImpossible_uValue_str; break;
    case 5: result = iLockLevelMaxInaccessible_uValue_str; break;
    case 7: result = iLockLevelMaxBarred_uValue_str; break;
    case 8: result = iLockLevelMaxChained_uValue_str; break;
    case 6: result = iLockLevelMaxTerminal_uValue_str; break;
    }
    return result;
}

// @f4 0x1400b7fe0  shared/extradata/ExtraDataObjects.cpp:622
namespace ns_ExtraLock_ctor_REFR_LOCK {
class ExtraLock  // src: RTTI ??_7ExtraLock@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraLock() {}
    ExtraLock() {}
};

ExtraLock* ExtraLock_ctor_REFR_LOCK(ExtraLock* self, uint64_t apLock)
{
    self->type = 0x2a;
    self->unk18 = apLock;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLock::ExtraLock();
    return self;
}
}   // namespace ns_ExtraLock_ctor_REFR_LOCK

// @f4 0x1400b8010  shared/extradata/ExtraDataObjects.cpp:627
namespace ns_ExtraLock_dtor {
struct LockData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options) throw();

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

class ExtraLock : public BSExtraData
{
public:
    ~ExtraLock() throw();
    void ExtraLock_dtor();

    LockData* lock;
};

inline ExtraLock::~ExtraLock() throw()
{
    LockData* data = lock;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, 0);
}

void ExtraLock::ExtraLock_dtor()
{
    this->ExtraLock::~ExtraLock();
}
}   // namespace ns_ExtraLock_dtor

// @f4 0x1400b8080  shared/extradata/ExtraDataObjects.cpp:635
namespace ns_ExtraLock_CompareImpl {
// src: PC_PDB_2019 0x1400b8080

// The lock levels a reference can be locked at, in the order the game's numeric lock values map onto them.
enum LOCK_LEVEL
{
	kLockLevel_Unlocked = 0,
	kLockLevel_VeryEasy = 1,
	kLockLevel_Easy = 2,
	kLockLevel_Average = 3,
	kLockLevel_Hard = 4,
	kLockLevel_VeryHard = 5,
	kLockLevel_Inaccessible = 6,
	kLockLevel_RequiresKey = 7,
	kLockLevel_Barred = 8
};

class TESKey;

// The lock state of one reference: its level code, the key that opens it, its flags and its lock value.
class REFR_LOCK
{
public:
	static LOCK_LEVEL NumericValueToEnum(int iValue);

	uint8_t		ucLevel;	// 0x00
	TESKey*		pKey;		// 0x08
	uint8_t		ucFlags;	// 0x10
	int32_t		iValue;		// 0x14
};


class ExtraLock : public BSExtraData
{
private:
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
	REFR_LOCK*		pLock;		// 0x18
};

// True when the two locks differ: their flags, their key, their level or their lock value.
bool ExtraLock::CompareImpl(const BSExtraData& arCompare) const
{
	REFR_LOCK* pOtherLock = ((const ExtraLock&)arCompare).pLock;
	REFR_LOCK* pThisLock = pLock;
	if (pThisLock->ucFlags != pOtherLock->ucFlags)
		return true;
	if (pThisLock->pKey != pOtherLock->pKey)
		return true;
	LOCK_LEVEL eThisLevel = REFR_LOCK::NumericValueToEnum(pThisLock->ucLevel);
	if (eThisLevel != REFR_LOCK::NumericValueToEnum(pOtherLock->ucLevel))
		return true;
	if (pThisLock->iValue != pOtherLock->iValue)
		return true;
	return false;
}
}   // namespace ns_ExtraLock_CompareImpl

// @f4 0x1400b80f0  shared/extradata/ExtraDataObjects.cpp:858
namespace ns_ExtraLeveledCreature_ctor {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The base and template a leveled actor was built from.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TESActorBase;
class ExtraLeveledCreature : public BSExtraData {
public:
    ExtraLeveledCreature();
    ~ExtraLeveledCreature();

    TESActorBase* originalBase;
    uint8_t templates[0x68];
};

// src: modding community (Buffout 4 PDB)
ExtraLeveledCreature::ExtraLeveledCreature() : BSExtraData(0x2d), originalBase(0)
{
    memset(templates, 0, sizeof(templates));
}
}   // namespace ns_ExtraLeveledCreature_ctor

// @f4 0x1400b8140  shared/extradata/ExtraDataObjects.cpp:869
class ExtraTeleport  // src: RTTI ??_7ExtraTeleport@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraTeleport() {}
    ExtraTeleport() {}
};

ExtraTeleport* ExtraTeleport_ctor(ExtraTeleport* self, uint64_t a)
{
    self->type = 0x2b;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTeleport::ExtraTeleport();
    return self;
}

// @f4 0x1400b8200  shared/extradata/ExtraDataObjects.cpp:880
namespace ns_ExtraTeleport_CompareImpl {

struct MapMarkerData;
extern bool DoorTeleportData_Compare(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool ExtraTeleport_CompareImpl(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::ExtraTeleport_CompareImpl(const BSExtraData& arCompare) const
{
    return DoorTeleportData_Compare(mapMarkerData, static_cast<const ExtraMapMarker&>(arCompare).mapMarkerData);
}
}   // namespace ns_ExtraTeleport_CompareImpl

// @f4 0x1400b8220  shared/extradata/ExtraDataObjects.cpp:888
namespace ns_ExtraTeleportName_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraTeleportName_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraTeleportName_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraTeleportName_CompareImpl

// @f4 0x1400b8240  shared/extradata/ExtraDataObjects.cpp:897
class ExtraMapMarker  // src: RTTI ??_7ExtraMapMarker@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraMapMarker() {}
    ExtraMapMarker() {}
};

ExtraMapMarker* ExtraMapMarker_ctor(ExtraMapMarker* self, uint64_t a)
{
    self->type = 0x2c;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMapMarker::ExtraMapMarker();
    return self;
}

// @f4 0x1400b8300  shared/extradata/ExtraDataObjects.cpp:908
namespace ns_ExtraMapMarker_CompareImpl {

struct MapMarkerData;
extern bool MapMarkerData_Compare(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::CompareImpl(const BSExtraData& arCompare) const
{
    return MapMarkerData_Compare(mapMarkerData, static_cast<const ExtraMapMarker&>(arCompare).mapMarkerData);
}
}   // namespace ns_ExtraMapMarker_CompareImpl

// @f4 0x1400b8320  shared/extradata/ExtraDataObjects.cpp:917
namespace ns_ExtraAction_ctor_ExtraDataObjects {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAction : BSExtraData { unsigned char m18; char pad0[7]; void* m20; ExtraAction(); virtual ~ExtraAction(); };
ExtraAction::ExtraAction() : BSExtraData(0xd), m18(1), m20(0) {}
}   // namespace ns_ExtraAction_ctor_ExtraDataObjects

// @f4 0x1400b8350  shared/extradata/ExtraDataObjects.cpp:925
namespace ns_ExtraAction_ctor_uchar {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI
class TESObjectREFR;
class ExtraAction : public BSExtraData
{
public:
    ExtraAction(uint8_t action);
    virtual ~ExtraAction();

    uint8_t action;   // 18
    TESObjectREFR* actionRef;   // 20
};

ExtraAction::ExtraAction(uint8_t action) : BSExtraData(0xd), action(action), actionRef(0)
{}
}   // namespace ns_ExtraAction_ctor_uchar

// @f4 0x1400b8380  shared/extradata/ExtraDataObjects.cpp:932
namespace ns_ExtraAction_ctor_TESObjectREFR {
class ExtraAction  // src: RTTI ??_7ExtraAction@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
    uint64_t unk20;

    virtual ~ExtraAction() {}
    ExtraAction() {}
};

ExtraAction* ExtraAction_ctor_TESObjectREFR(ExtraAction* self, uint64_t apActionRef)
{
    self->type = 0xd;
    self->unk18 = 1;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraAction::ExtraAction();
    self->unk20 = apActionRef;
    return self;
}
}   // namespace ns_ExtraAction_ctor_TESObjectREFR

// @f4 0x1400b83b0  shared/extradata/ExtraDataObjects.cpp:941
class ExtraAction  // src: RTTI ??_7ExtraAction@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
    uint64_t unk20;

    virtual ~ExtraAction() {}
    ExtraAction() {}
};

ExtraAction* ExtraAction_ctor_uchar_TESObjectREFR(ExtraAction* self, uint8_t a, uint64_t b)
{
    self->type = 0xd;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraAction::ExtraAction();
    self->unk20 = b;
    return self;
}

// @f4 0x1400b83e0  shared/extradata/ExtraDataObjects.cpp:947
namespace ns_ExtraAction_CompareImpl {
// Compares this extra data with another of the same type: true when they differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (ExtraAction)
class ExtraAction : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    uint8_t unknown018;   // 18
};

bool ExtraAction::CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraAction&>(arCompare).unknown018 != unknown018;
}
}   // namespace ns_ExtraAction_CompareImpl

// @f4 0x1400b8400  shared/extradata/ExtraDataObjects.cpp:342
namespace ns_ExtraStartingPosition_ctor {
class BGSLocation;

struct TESObjectREFR {
    char _pad[0xc0];
    uint32_t vC0;
    uint32_t vC4;
    uint32_t vC8;
    char _pad2[4];
    uint32_t vD0;
    uint32_t vD4;
    uint32_t vD8;
    BGSLocation* GetCurrentLocation() const;
};

struct ExtraStartingPositionBase {
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    ExtraStartingPositionBase() {
        unk12 = 0x0e;
        unk08 = 0;
        unk10 = 0;
    }
};

class ExtraStartingPosition : public ExtraStartingPositionBase {
public:
    uint32_t field18;
    uint32_t field1c;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    BGSLocation* location;
    ExtraStartingPosition(TESObjectREFR* refr);
    virtual ~ExtraStartingPosition() {}
};

// src: PDB 1.10.155
ExtraStartingPosition::ExtraStartingPosition(TESObjectREFR* apRef) {
    field18 = apRef->vD0;
    field1c = apRef->vD4;
    field20 = apRef->vD8;
    field24 = apRef->vC0;
    field28 = apRef->vC4;
    field2c = apRef->vC8;
    location = apRef->GetCurrentLocation();
    return;
}
}   // namespace ns_ExtraStartingPosition_ctor

// @f4 0x1400b8480  shared/extradata/ExtraDataObjects.cpp:357
namespace ns_ExtraStartingPosition_CompareImpl {
extern "C" int __cdecl memcmp(const void*, const void*, size_t);

// Position and rotation of the starting placement.
struct Placement
{
    float x, y, z;
    float rx, ry, rz;
};

// ExtraStartingPosition (owner of this virtual, slot 1 = IsNotEqual)
struct StartingPosition
{
    char reserved1[24];
    Placement pos;
    void* location;
};

bool ExtraStartingPosition_CompareImpl(const StartingPosition& self, const StartingPosition& arCompare)
{
    return arCompare.location != self.location || memcmp(&self.pos, &arCompare.pos, sizeof(self.pos)) != 0;
}
}   // namespace ns_ExtraStartingPosition_CompareImpl

// @f4 0x1400b84c0  shared/extradata/ExtraDataObjects.cpp:958
bool ExtraOriginalReference_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400b84d0  shared/extradata/ExtraDataObjects.cpp:1042
extern "C" void TESFile_GetChunkData_uint(void* reader, void* buffer, uint32_t size);

// src: reasoned name
void ReadRecordFields(void* record, void* reader)
{
    uint32_t fields[3];
    fields[0] = 0;
    fields[1] = 0;
    reinterpret_cast<uint8_t*>(fields)[8] = 0;

    TESFile_GetChunkData_uint(reader, fields, sizeof(fields));

    uint8_t* destination = static_cast<uint8_t*>(record);
    *reinterpret_cast<uint64_t*>(destination + 0x18) = fields[0];
    *reinterpret_cast<uint32_t*>(destination + 0x20) = fields[1];
    destination[0x24] = reinterpret_cast<const uint8_t*>(fields)[8];
}

// @f4 0x1400b8520  shared/extradata/ExtraDataObjects.cpp:972
namespace ns_ExtraOwnership_SetOwner {

// src: PDB 1.10.155 (TESForm virtual table layout)
struct TESForm;

struct TESFormVtbl
{
	void* slot0_50[51];
	TESObjectREFR* (*IsReference_2)(TESForm*); // slot 51 -> 0x198
};

// src: PDB 1.10.155
struct TESForm
{
	TESFormVtbl* vtable;
	unsigned char pad0[0xC];
	unsigned int iFormID; // 0x14
};

// src: PDB 1.10.155
struct OWNERSHIP_DATA
{
	TESForm* pOwner;
	unsigned int uiRefOwnerID;
};

// src: PDB 1.10.155
struct ExtraOwnership
{
	unsigned char base[0x18];
	OWNERSHIP_DATA Data; // 0x18
    void SetOwner(TESForm* apOwner);
};

// src: PDB 1.10.155 ExtraOwnership::SetOwner
void ExtraOwnership::SetOwner(TESForm* apOwner)
{
	if (apOwner != nullptr && apOwner->vtable->IsReference_2(apOwner) != nullptr)
	{
		Data.pOwner = nullptr;
		Data.uiRefOwnerID = apOwner->iFormID;
	}
	else
	{
		Data.pOwner = apOwner;
		Data.uiRefOwnerID = 0;
	}
}
}   // namespace ns_ExtraOwnership_SetOwner

// @f4 0x1400b8580  shared/extradata/ExtraDataObjects.cpp:965
namespace ns_ExtraOwnership_SetOwnerFormID {
struct ExtraOwnership
{
	char pad00[0x18];
	unsigned __int64 Data_pOwner;
	int Data_uiRefOwnerID;
    void SetOwnerFormID(unsigned int auiValue);
};

void ExtraOwnership::SetOwnerFormID(unsigned int aiOwner)
{
	Data_uiRefOwnerID = 0;
	Data_pOwner = aiOwner;
}
}   // namespace ns_ExtraOwnership_SetOwnerFormID

// @f4 0x1400b85a0  shared/extradata/ExtraDataObjects.cpp:994
namespace ns_ExtraOwnership_CompareImpl {
struct ExtraCmp85A0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

bool ExtraOwnership_CompareImpl(const ExtraCmp85A0* a, const ExtraCmp85A0* arCompare)
{
    return arCompare->unk18 != a->unk18 || arCompare->unk20 != a->unk20 || arCompare->unk24 != a->unk24;
}
}   // namespace ns_ExtraOwnership_CompareImpl

// @f4 0x1400b85d0  shared/extradata/ExtraDataObjects.cpp:1051
class ExtraLockList  // src: RTTI ??_7ExtraLockList@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraLockList() {}
    ExtraLockList() {}
};

ExtraLockList* ExtraLockList_ctor(ExtraLockList* self, uint64_t a)
{
    self->type = 0xa3;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLockList::ExtraLockList();
    return self;
}

// @f4 0x1400b8600  shared/extradata/ExtraDataObjects.cpp:1059
namespace ns_ExtraLockList_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraLockList_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraLockList_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraLockList_CompareImpl

// @f4 0x1400b8620  shared/extradata/ExtraDataObjects.cpp:1068
namespace ns_ExtraGlobal_ctor {
class ExtraGlobal  // src: RTTI ??_7ExtraGlobal@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraGlobal() {}
    ExtraGlobal() {}
};

ExtraGlobal* ExtraGlobal_ctor(ExtraGlobal* self, uint64_t apGlobal)
{
    self->type = 0x22;
    self->unk18 = apGlobal;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGlobal::ExtraGlobal();
    return self;
}
}   // namespace ns_ExtraGlobal_ctor

// @f4 0x1400b8650  shared/extradata/ExtraDataObjects.cpp:1076
namespace ns_ExtraGlobal_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraGlobal_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraGlobal_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraGlobal_CompareImpl

// @f4 0x1400b8670  shared/extradata/ExtraDataObjects.cpp:1083
class ExtraRank  // src: RTTI ??_7ExtraRank@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint32_t unk18;

    virtual ~ExtraRank() {}
    ExtraRank() {}
};

ExtraRank* ExtraRank_ctor(ExtraRank* self, int a)
{
    self->type = 0x23;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraRank::ExtraRank();
    return self;
}

// @f4 0x1400b86a0  shared/extradata/ExtraDataObjects.cpp:1091
namespace ns_ExtraRank_CompareImpl {
bool ExtraRank_CompareImpl(char* apA, char* arCompare)
{
	return *reinterpret_cast<int*>(arCompare + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace ns_ExtraRank_CompareImpl

// @f4 0x1400b86b0  shared/extradata/ExtraDataObjects.cpp:1097
namespace ns_ExtraCount_ctor {
class ExtraCount  // src: RTTI ??_7ExtraCount@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;

    virtual ~ExtraCount() {}
    ExtraCount() {}
};

ExtraCount* ExtraCount_ctor(ExtraCount* self, short aiCount)
{
    self->type = 0x24;
    self->unk18 = aiCount;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCount::ExtraCount();
    return self;
}
}   // namespace ns_ExtraCount_ctor

// @f4 0x1400b86e0  shared/extradata/ExtraDataObjects.cpp:1105
namespace ns_ExtraCount_CompareImpl {
// Compares this extra data with another of the same type: true when they differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (ExtraCount)
class ExtraCount : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    uint16_t count;   // 18 (our word)
};

bool ExtraCount::CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCount&>(arCompare).count != count;
}
}   // namespace ns_ExtraCount_CompareImpl

// @f4 0x1400b8700  shared/extradata/ExtraDataObjects.cpp:1205
namespace ns_ExtraGhost_ctor_ExtraDataObjects {
class ExtraGhost  // src: RTTI ??_7ExtraGhost@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;

    virtual ~ExtraGhost() {}
    ExtraGhost() {}
};

ExtraGhost* ExtraGhost_ctor_ExtraDataObjects(ExtraGhost* self)
{
    self->type = 0x1f;
    self->unk18 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGhost::ExtraGhost();
    return self;
}
}   // namespace ns_ExtraGhost_ctor_ExtraDataObjects

// @f4 0x1400b8730  shared/extradata/ExtraDataObjects.cpp:1210
namespace ns_ExtraGhost_ctor_bool {
class ExtraGhost  // src: RTTI ??_7ExtraGhost@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;

    virtual ~ExtraGhost() {}
    ExtraGhost() {}
};

ExtraGhost* ExtraGhost_ctor_bool(ExtraGhost* self, bool abGhost)
{
    self->type = 0x1f;
    self->unk18 = abGhost;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGhost::ExtraGhost();
    return self;
}
}   // namespace ns_ExtraGhost_ctor_bool

// @f4 0x1400b8760  shared/extradata/ExtraDataObjects.cpp:1216
class ExtraShouldWear  // src: RTTI ??_7ExtraShouldWear@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;

    virtual ~ExtraShouldWear() {}
    ExtraShouldWear() {}
};

ExtraShouldWear* ExtraShouldWear_ctor(ExtraShouldWear* self)
{
    self->type = 0x96;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraShouldWear::ExtraShouldWear();
    return self;
}

// @f4 0x1400b8790  shared/extradata/ExtraDataObjects.cpp:1220
namespace ns_ExtraShouldWear_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraShouldWear_dtor

// @f4 0x1400b87b0  shared/extradata/ExtraDataObjects.cpp:1225
namespace ns_ExtraCannotWear_ctor {
class ExtraCannotWear  // src: RTTI ??_7ExtraCannotWear@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;

    virtual ~ExtraCannotWear() {}
    ExtraCannotWear() {}
};

ExtraCannotWear* ExtraCannotWear_ctor(ExtraCannotWear* self)
{
    self->type = 0x3d;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCannotWear::ExtraCannotWear();
    return self;
}
}   // namespace ns_ExtraCannotWear_ctor

// @f4 0x1400b87e0  shared/extradata/ExtraDataObjects.cpp:1140
// src: RTTI (class ExtraHealth, type descriptor ??_R0?AVExtraHealth@@@8); method name reasoned from the class.
// Vtable of ExtraHealth, bound by address.
extern char ExtraHealth_vftable[];

struct ExtraHealth {
    void*    vtable;     // 0x00
    uint64_t unk08;      // 0x08
    uint16_t unk10;      // 0x10
    uint8_t  typeTag;    // 0x12
    uint8_t  unk13;      // 0x13
    uint32_t unk14;      // 0x14
    float    health;     // 0x18

    ExtraHealth* Init(float value);
};

ExtraHealth* ExtraHealth::Init(float value) {
    this->health = value;
    this->typeTag = 0x25;
    this->unk08 = 0;
    this->unk10 = 0;
    this->vtable = ExtraHealth_vftable;
    return this;
}

// @f4 0x1400b8830  shared/extradata/ExtraDataObjects.cpp:1154
class ExtraTimeLeft  // src: RTTI ??_7ExtraTimeLeft@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    float unk18;

    virtual ~ExtraTimeLeft() {}
    ExtraTimeLeft() {}
};

ExtraTimeLeft* ExtraTimeLeft_ctor(ExtraTimeLeft* self, float a)
{
    self->unk18 = a;
    self->type = 0x27;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTimeLeft::ExtraTimeLeft();
    return self;
}

// @f4 0x1400b8880  shared/extradata/ExtraDataObjects.cpp:1169
namespace ns_ExtraCharge_ctor {
struct ExtraCharge {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    float unk18;

    ExtraCharge() {}
};

ExtraCharge* ExtraCharge_ctor(ExtraCharge* self, float afCharge) {
    self->unk18 = afCharge;
    self->type12 = 0x28;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCharge::ExtraCharge();
    return self;
}
}   // namespace ns_ExtraCharge_ctor

// @f4 0x1400b88d0  shared/extradata/ExtraDataObjects.cpp:1183
namespace ns_ExtraSoul_ctor {
struct ExtraSoul {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint8_t unk18;

    ExtraSoul() {}
};

ExtraSoul* ExtraSoul_ctor(ExtraSoul* self, uint8_t aeSoul) {
    self->type12 = 0x9c;
    self->unk18 = aeSoul;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraSoul::ExtraSoul();
    return self;
}
}   // namespace ns_ExtraSoul_ctor

// @f4 0x1400b8900  shared/extradata/ExtraDataObjects.cpp:1191
namespace ns_ExtraSoul_CompareImpl {
// The object whose byte at +0x18 is compared.  src: reasoned name
struct ExtraSoul {
    char pad00[0x18];
    uint8_t m_ucTag;   // +0x18
};

// The other object whose byte at +0x18 is compared.  src: reasoned name
struct TaggedB {
    char pad00[0x18];
    uint8_t m_ucTag;   // +0x18
};

// Reports whether the two tags differ.  src: reasoned name
bool ExtraSoul_CompareImpl(const ExtraSoul* pLeft, TaggedB* arCompare)
{
    return arCompare->m_ucTag != pLeft->m_ucTag;
}
}   // namespace ns_ExtraSoul_CompareImpl

// @f4 0x1400b8940  shared/extradata/ExtraDataObjects.cpp:1233
namespace ns_ExtraFavorite_CompareImpl {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char value;
};

// src: reasoned - compares the records' byte values for inequality.
bool RecordBytesDiffer(const Record* left, const Record* arCompare)
{
    return arCompare->value != left->value;
}
}   // namespace ns_ExtraFavorite_CompareImpl

// @f4 0x1400b8960  shared/extradata/ExtraDataObjects.cpp:1240
struct ExtraSeed {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint8_t unk18;

    ExtraSeed() {}
};

ExtraSeed* ExtraSeed_ctor(ExtraSeed* self, uint8_t v) {
    self->type12 = 0x30;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraSeed::ExtraSeed();
    return self;
}

// @f4 0x1400b8990  shared/extradata/ExtraDataObjects.cpp:1248
namespace ns_ExtraSeed_CompareImpl {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char value;
};

// src: reasoned - compares the records' byte values for inequality.
bool RecordBytesDiffer(const Record* left, const Record* arCompare)
{
    return arCompare->value != left->value;
}
}   // namespace ns_ExtraSeed_CompareImpl

// @f4 0x1400b89b0  shared/extradata/ExtraDataObjects.cpp:1252
namespace ns_ExtraPackageStartLocation_ctor_ExtraDataObjects {
struct ExtraPackageStartLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];

    ExtraPackageStartLocation() {}
};

ExtraPackageStartLocation* ExtraPackageStartLocation_ctor_ExtraDataObjects(ExtraPackageStartLocation* self) {
    self->type12 = 0x18;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPackageStartLocation::ExtraPackageStartLocation();
    return self;
}
}   // namespace ns_ExtraPackageStartLocation_ctor_ExtraDataObjects

// @f4 0x1400b89e0  shared/extradata/ExtraDataObjects.cpp:1259
class TESForm;
struct ExtraPackageStartLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2c;

    ExtraPackageStartLocation() {}
};

ExtraPackageStartLocation* ExtraPackageStartLocation_ctor_TESWorldSpace(ExtraPackageStartLocation* self, void* apWorld, void* apIntCell, uint32_t* aPt, float afzrotation) {
    self->type12 = 0x18;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPackageStartLocation::ExtraPackageStartLocation();
    self->unk18 = apWorld ? apWorld : apIntCell;
    self->unk20 = aPt[0];
    self->unk24 = aPt[1];
    self->unk28 = aPt[2];
    self->unk2c = afzrotation;
    return self;
}

// @f4 0x1400b8a30  shared/extradata/ExtraDataObjects.cpp:1273
namespace ns_ExtraPackageStartLocation_CompareImpl {
class TESForm;

// Where a package starts: a location form, a position and an angle.
struct WORLD_LOCATION {
    TESForm* pLocationForm;
    NiPoint3 position;
    float fZRot;
};

// Extra data holding where a package starts.  src: RTTI
class BSExtraData;
class ExtraPackageStartLocation {
public:
    bool CompareImpl(const ExtraPackageStartLocation& other) const;

    void* vtable;
    BSExtraData* next;
    uint64_t unk10;
    WORLD_LOCATION start;
};

// True when the two extras hold a different start location.
bool ExtraPackageStartLocation::CompareImpl(const ExtraPackageStartLocation& arCompare) const {
    return memcmp(&start, &arCompare.start, sizeof(start)) != 0;
}
}   // namespace ns_ExtraPackageStartLocation_CompareImpl

// @f4 0x1400b8a60  shared/extradata/ExtraDataObjects.cpp:1281
namespace ns_ExtraReferenceHandles_CompareImpl {

class ExtraReferenceHandles : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& other) const;
private:
    uint32_t originalRef;
    uint32_t containerRef;
};

bool ExtraReferenceHandles::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraReferenceHandles& handles = static_cast<const ExtraReferenceHandles&>(arCompare);
    return handles.originalRef != originalRef || handles.containerRef != containerRef;
}
}   // namespace ns_ExtraReferenceHandles_CompareImpl

// @f4 0x1400b8a80  shared/extradata/ExtraDataObjects.cpp:1315
namespace ns_ExtraMasterFileCell_ctor {
struct ExtraMasterFileCell {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraMasterFileCell() {}
};

ExtraMasterFileCell* ExtraMasterFileCell_ctor(ExtraMasterFileCell* self, uint64_t apCell) {
    self->type12 = 0x33;
    self->unk18 = apCell;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMasterFileCell::ExtraMasterFileCell();
    return self;
}
}   // namespace ns_ExtraMasterFileCell_ctor

// @f4 0x1400b8ab0  shared/extradata/ExtraDataObjects.cpp:1295
struct ExtraLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraLocation() {}
};

ExtraLocation* ExtraLocation_ctor(ExtraLocation* self, uint64_t v) {
    self->type12 = 0x89;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLocation::ExtraLocation();
    return self;
}

// @f4 0x1400b8ae0  shared/extradata/ExtraDataObjects.cpp:1302
namespace ns_ExtraLocation_CompareImpl {

class BGSLocation;

class ExtraLocation : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& other) const;
private:
    BGSLocation* location;
};

bool ExtraLocation::CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraLocation&>(arCompare).location != location;
}
}   // namespace ns_ExtraLocation_CompareImpl

// @f4 0x1400b8b00  shared/extradata/ExtraDataObjects.cpp:1309
struct ExtraMasterLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraMasterLocation() {}
};

ExtraMasterLocation* ExtraMasterLocation_ctor(ExtraMasterLocation* self, uint64_t v) {
    self->type12 = 0x8a;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMasterLocation::ExtraMasterLocation();
    return self;
}

// @f4 0x1400b8b30  shared/extradata/ExtraDataObjects.cpp:1320
namespace ns_ExtraPackage_ctor_ExtraDataObjects {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ExtraPackage {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint16_t unk28;
    uint8_t unk2a;

    ExtraPackage() {}
};

ExtraPackage* ExtraPackage_ctor(ExtraPackage* self) {
    self->type12 = 0x19;
    self->ExtraPackage::ExtraPackage();
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0xffffffff;
    self->unk24 = BSUntypedPointerHandle_21_5_hNull;
    self->unk28 = 0;
    self->unk2a = 0;
    return self;
}
}   // namespace ns_ExtraPackage_ctor_ExtraDataObjects

// @f4 0x1400b8b70  shared/extradata/ExtraDataObjects.cpp:1326
namespace ns_ExtraPackage_ctor_TESPackage {
// A package attached to a reference as extra data.  The class names, the extra-data type value
// (0x19) and the base vtable come from the executable's RTTI and vtables.  src: RTTI

class BSExtraData
{
public:
    BSExtraData(uint8_t a_type) : next(0), unk10(0), type(a_type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 0x08
    uint16_t unk10;      // 0x10
    uint8_t type;        // 0x12
};

// The four-byte tag an ExtraPackage carries; a package that receives no tag starts with a zeroed one.
class PackageTag
{
public:
    PackageTag() : value(0) {}

    int32_t value;
};

class ExtraPackage : public BSExtraData
{
public:
    ExtraPackage(TESPackage* package, int32_t value, const PackageTag* tag, bool flagA, bool flagB, bool flagC);

    TESPackage* m_package;   // 0x18
    int32_t m_value;         // 0x20
    PackageTag m_tag;        // 0x24
    bool m_flagA;            // 0x28
    bool m_flagB;            // 0x29
    bool m_flagC;            // 0x2a
};

ExtraPackage::ExtraPackage(TESPackage* apPack, int32_t aiIndex, const PackageTag* ahTarget, bool abcomplete, bool abactivated, bool abdoneonce)
    : BSExtraData(0x19)
{
    m_package = apPack;
    m_value = aiIndex;
    m_tag = *ahTarget;
    m_flagA = abcomplete;
    m_flagB = abactivated;
    m_flagC = abdoneonce;
}
}   // namespace ns_ExtraPackage_ctor_TESPackage

// @f4 0x1400b8bc0  shared/extradata/ExtraDataObjects.cpp:1336
struct ExtraTresPassPackage {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraTresPassPackage() {}
};

ExtraTresPassPackage* ExtraTresPassPackage_ctor(ExtraTresPassPackage* self, uint64_t v) {
    self->type12 = 0x1a;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTresPassPackage::ExtraTresPassPackage();
    return self;
}

// @f4 0x1400b8bf0  shared/extradata/ExtraDataObjects.cpp:1341
namespace ns_ExtraTresPassPackage_dtor {
struct TrespassPackage
{
    virtual ~TrespassPackage();
};

struct ExtraTresPassPackage
{
    const void* const* vtable;
    ExtraTresPassPackage* pNext;
    uint8_t type;
    uint32_t flags;
    TrespassPackage* pPack;
};

extern const void* ExtraTresPassPackage_vftable;
extern const void* BSExtraData_vftable;

void TESPackage_SetIsCreated(TrespassPackage* package, bool terminate);

void ExtraTresPassPackage_dtor(ExtraTresPassPackage* extra)
{
    extra->vtable = &ExtraTresPassPackage_vftable;
    if (extra->pPack)
    {
        TESPackage_SetIsCreated(extra->pPack, true);
        delete extra->pPack;
    }
    extra->vtable = &BSExtraData_vftable;
}
}   // namespace ns_ExtraTresPassPackage_dtor

// @f4 0x1400b8c40  shared/extradata/ExtraDataObjects.cpp:1352
namespace ns_ExtraPlayerCrimeList_ctor_ExtraDataObjects {
struct ExtraPlayerCrimeList;
struct Result1;

struct ExtraPlayerCrimeList
{
	void** pVtable;
	unsigned __int64 pNext;
	unsigned short usFlags;
	unsigned char cEtype;
	char pad13[0x5];
	Result1* pCrime;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* ExtraPlayerCrimeList_vftable[];
void MemoryManager_UpdateInitState(void*, void*);

ExtraPlayerCrimeList* ExtraPlayerCrimeList_ctor_ExtraDataObjects(ExtraPlayerCrimeList* apThis)
{
	apThis->cEtype = 0x34;
	apThis->pVtable = ExtraPlayerCrimeList_vftable;
	apThis->pNext = 0;
	apThis->usFlags = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	apThis->pCrime = r1;
	return apThis;
	}
	apThis->pCrime = 0;
	return apThis;
}
}   // namespace ns_ExtraPlayerCrimeList_ctor_ExtraDataObjects

// @f4 0x1400b8cd0  shared/extradata/ExtraDataObjects.cpp:1363
namespace ns_ExtraPlayerCrimeList_dtor {
struct MemoryManager;
struct CrimeList;

class BSExtraData;
struct ExtraPlayerCrimeList
{
    const void* vtable;
    BSExtraData* nextExtra;
    uint8_t extraType;
    uint32_t flags;
    CrimeList* crimes;
};

extern const void* ExtraPlayerCrimeList_vftable[];
extern const void* BSExtraData_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_Crime_dtor(CrimeList* list);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void ExtraPlayerCrimeList_dtor(ExtraPlayerCrimeList* extra)
{
    extra->vtable = ExtraPlayerCrimeList_vftable;
    CrimeList* crimes = extra->crimes;
    if (crimes)
    {
        BSSimpleList_Crime_dtor(crimes);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, crimes, false);
    }
    extra->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraPlayerCrimeList_dtor

// @f4 0x1400b8d60  shared/extradata/ExtraDataObjects.cpp:1357
namespace ns_ExtraPlayerCrimeList_ctor_Crime {
struct Crime;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCrimeNode(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct CrimeNode
{
    Crime* crime;
    CrimeNode* next;

    CrimeNode(Crime* value = nullptr) : crime(value), next(nullptr) {}

};

extern const void* ExtraPlayerCrimeList_vftable[];

struct ExtraPlayerCrimeList
{
    const void** vtable;
    ExtraPlayerCrimeList* next;
    uint16_t flags;
    uint8_t type;
    CrimeNode* crimes;
};

ExtraPlayerCrimeList* ExtraPlayerCrimeList_ctor_Crime(ExtraPlayerCrimeList* extra, Crime* apCrime)
{
    extra->type = 0x34;
    extra->vtable = ExtraPlayerCrimeList_vftable;
    extra->next = nullptr;
    extra->flags = 0;

    void* storage = AllocateCrimeNode(sizeof(CrimeNode));
    extra->crimes = storage ? new (storage) CrimeNode : nullptr;
    if (apCrime)
    {
        CrimeNode* head = extra->crimes;
        if (head->crime)
        {
            void* followingStorage = AllocateCrimeNode(sizeof(CrimeNode));
            CrimeNode* following = followingStorage ? new (followingStorage) CrimeNode(head->crime) : nullptr;
            following->next = head->next;
            head->next = following;
        }
        head->crime = apCrime;
    }
    return extra;
}
}   // namespace ns_ExtraPlayerCrimeList_ctor_Crime

// @f4 0x1400b8e60  shared/extradata/ExtraDataObjects.cpp:1369
namespace ns_ExtraLeveledItem_ctor {
struct ExtraLeveledItem {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint32_t unk18;

    ExtraLeveledItem() {}
};

ExtraLeveledItem* ExtraLeveledItem_ctor(ExtraLeveledItem* self, uint32_t aiLevItemFormID) {
    self->type12 = 0x2e;
    self->unk18 = aiLevItemFormID;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLeveledItem::ExtraLeveledItem();
    return self;
}
}   // namespace ns_ExtraLeveledItem_ctor

// @f4 0x1400b8e90  shared/extradata/ExtraDataObjects.cpp:1374
namespace ns_ExtraOutfitItem_ctor {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// The outfit item an actor wears.  src: RTTI
class ExtraOutfitItem : public BSExtraData {
public:
    ExtraOutfitItem(uint32_t item);
    virtual ~ExtraOutfitItem();

    uint32_t item;
};

ExtraOutfitItem::ExtraOutfitItem(uint32_t item) : BSExtraData(0x8E), item(item)
{
}
}   // namespace ns_ExtraOutfitItem_ctor

// @f4 0x1400b8ec0  shared/extradata/ExtraDataObjects.cpp:1379
namespace ns_ExtraPersistentCell_ctor_ExtraDataObjects {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPersistentCell : BSExtraData { void* m18; ExtraPersistentCell(); virtual ~ExtraPersistentCell(); };
ExtraPersistentCell::ExtraPersistentCell() : BSExtraData(0xb), m18(0) {}
}   // namespace ns_ExtraPersistentCell_ctor_ExtraDataObjects

// @f4 0x1400b8ef0  shared/extradata/ExtraDataObjects.cpp:1385
namespace ns_ExtraPersistentCell_ctor_TESObjectCELL {
struct ExtraPersistentCell {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraPersistentCell() {}
};

ExtraPersistentCell* ExtraPersistentCell_ctor(ExtraPersistentCell* self, uint64_t apCell) {
    self->type12 = 0xb;
    self->unk18 = apCell;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPersistentCell::ExtraPersistentCell();
    return self;
}
}   // namespace ns_ExtraPersistentCell_ctor_TESObjectCELL

// @f4 0x1400b8f20  shared/extradata/ExtraDataObjects.cpp:1399
namespace ns_ExtraPersistentCell_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraPersistentCell_dtor

// @f4 0x1400b8f40  shared/extradata/ExtraDataObjects.cpp:1404
namespace ns_ExtraRagDollData_ctor {
// src: RTTI ??_7ExtraRagDollData@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraRagDollData : public BSExtraData {
public:
    uint64_t unk18;
    ExtraRagDollData() : BSExtraData(0) { unk18 = 0; }
};

ExtraRagDollData* ExtraRagDollData_ctor(ExtraRagDollData* self) {
    self->type12 = 0x14;
    self->ExtraRagDollData::ExtraRagDollData();
    return self;
}
}   // namespace ns_ExtraRagDollData_ctor

// @f4 0x1400b9000  shared/extradata/ExtraDataObjects.cpp:1418
extern "C" bool RagDollData_Compare(const void* left, const void* right);

// src: reasoned name
bool CompareOptionalEntries(const void* const* left, const void* const* right)
{
    const void* leftEntry = left[3];
    if (!leftEntry) {
        if (right[3] != leftEntry) {
            return true;
        }
    } else if (RagDollData_Compare(leftEntry, right[3])) {
        return true;
    }

    return false;
}

// @f4 0x1400b9040  shared/extradata/ExtraDataObjects.cpp:1437
namespace ns_ExtraEncounterZone_ctor {
// ExtraEncounterZone's constructor: an empty extra-data entry of type 0x70 with no zone set.
// src: RTTI (??_7ExtraEncounterZone@@6B@)


class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

class ExtraEncounterZone : public BSExtraData {
public:
    ExtraEncounterZone();

    BGSEncounterZone* zone;
};

ExtraEncounterZone::ExtraEncounterZone() : BSExtraData(0x70), zone(0)
{
}
}   // namespace ns_ExtraEncounterZone_ctor

// @f4 0x1400b9070  shared/extradata/ExtraDataObjects.cpp:1445
namespace ns_ExtraEncounterZone_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraEncounterZone_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraEncounterZone_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraEncounterZone_CompareImpl

// @f4 0x1400b9090  shared/extradata/ExtraDataObjects.cpp:1457
namespace ns_MarkerUsedData_ctor {
// src: PC_PDB_2019 0x1400b9090 (declaration types; members are read and written at byte offsets)

// BSPointerHandle<Actor>: a 32-bit handle into the object handle table.
struct ActorHandle
{
    ActorHandle(const ActorHandle& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

// BSPointerHandle<TESObjectREFR>: built from an actor handle.
struct RefHandle
{
    RefHandle(const RefHandle& a_rhs) : handle(a_rhs.handle) {}
    RefHandle(const ActorHandle& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

extern float AITimer_fTimer;
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;

// A game-time stamp: unset until started.
struct Timer
{
    Timer() : value(-3.402823466e+38F) {}
    void Start(float a_delay) { value = AITimer_fTimer + a_delay; }

    float value;
};

struct LocalActor
{
    ActorHandle Actor_GetActorHandle();
};

// MarkerUsedData(unsigned int, Actor*, float)
struct MarkerUsedData_ctor
{
    RefHandle actor;
    uint32_t marker;
    Timer time;

    MarkerUsedData_ctor(uint32_t a_marker, LocalActor* a_actor, float a_delay);
};

MarkerUsedData_ctor::MarkerUsedData_ctor(uint32_t auiMarkerIndex, LocalActor* apActor, float afSeconds)
    : actor(apActor ? apActor->Actor_GetActorHandle() : BSUntypedPointerHandle_21_5_hNull), marker(auiMarkerIndex)
{
    time.Start(afSeconds);
}
}   // namespace ns_MarkerUsedData_ctor

// @f4 0x1400b9160  shared/extradata/ExtraDataObjects.cpp:1469
namespace ns_ExtraUsedMarkers_HasUsedMarker {
struct ExtraUsedMarkers
{
    unsigned __int64 unk00;
    unsigned __int64 pNext;
    unsigned __int64 unk10;
    unsigned __int64 UsedMarkerArray_pBuffer;
    unsigned __int64 unk20;
    unsigned int UsedMarkerArray_iSize;
    unsigned int HasUsedMarker() const;
};

unsigned int ExtraUsedMarkers::HasUsedMarker() const
{
    return UsedMarkerArray_iSize > 0u;
}
}   // namespace ns_ExtraUsedMarkers_HasUsedMarker

// @f4 0x1400b9170  shared/extradata/ExtraDataObjects.cpp:1477
namespace ns_ExtraUsedMarkers_GetMarkerUsed {
// src: PC_PDB_2019 0x1400b9170
template<unsigned IndexBits, unsigned FlagBits>
class BSUntypedPointerHandle {
    unsigned iBits;
};


template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return const_iterator(empty() ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(empty() ? 0 : GetData() + size); }
};

class ExtraUsedMarkers : public BSExtraData {
public:
    bool GetMarkerUsed(unsigned int auiMarkerIndex) const;
    BSTArray<MarkerUsedData> UsedMarkerArray;
};

bool ExtraUsedMarkers::GetMarkerUsed(unsigned int auiMarkerIndex) const
{
    for (const MarkerUsedData& marker : UsedMarkerArray) {
        if (auiMarkerIndex == marker.uiMarkerId)
            return true;
    }
    return false;
}
}   // namespace ns_ExtraUsedMarkers_GetMarkerUsed

// @f4 0x1400b9330  shared/extradata/ExtraDataObjects.cpp:1496
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ExtraUsedMarkers_GetMarkerUser {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;

struct BSPointerHandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pPointer;
};

extern BSPointerHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct MarkerUsedData {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned int uiMarkerID;
    AITimeStamp TimeStamp;
};

class ExtraUsedMarkers : public BSExtraData {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int auiMarkerIndex) const;

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;
};

static inline bool IsValidActorHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aHandle) {
    bool bValid = false;
    uint32_t uiIndex = aHandle.iBits & 0x1FFFFFu;
    const BSPointerHandleEntry& kEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    if ((kEntry.uiFlags & 0x04000000u) != 0 &&
        (kEntry.uiFlags & 0x03E00000u) == (aHandle.iBits & 0x03E00000u)) {
        bValid = (kEntry.pPointer->m_uiRefCount >> 11) == uiIndex;
    }
    return bValid;
}

// src: PC_PDB_2019 0x1400b9330
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ExtraUsedMarkers::GetMarkerUser(unsigned int auiMarkerIndex) const {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hReturn;
    for (uint32_t i = 0; i < UsedMarkerArray.size; ++i) {
        const MarkerUsedData& rEntry = static_cast<const MarkerUsedData*>(UsedMarkerArray.data)[i];
        if (auiMarkerIndex == rEntry.uiMarkerID) {
            if (IsValidActorHandle(rEntry.hActor)) {
                hReturn = rEntry.hActor;
            }
            break;
        }
    }
    return hReturn;
}
}   // namespace ns_ExtraUsedMarkers_GetMarkerUser
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x1400b9400  shared/extradata/ExtraDataObjects.cpp:1553
namespace ns_ExtraReservedMarkers_GetMarkerReserved {
struct MarkerUsedData
{
    uint32_t unk00;
    uint32_t markerIndex;
    float unk08;
};

struct LocalReservedMarkerArray
{
    MarkerUsedData* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class BSExtraData
{
public:
    virtual ~BSExtraData() {}
};

class ExtraReservedMarkers : public BSExtraData
{
public:
    bool GetMarkerReserved(unsigned int auiMarkerIndex) const;

private:
    uint64_t unk08;
    uint64_t unk10;
    LocalReservedMarkerArray ReservedMarkerArray;
};

extern float AITimer_fTimer;
bool ExtraReservedMarkers::GetMarkerReserved(unsigned int auiMarkerIndex) const
{
    bool result = false;
    unsigned int index = 0;
    unsigned int count = ReservedMarkerArray.size;
    if (count != 0)
    {
        const MarkerUsedData* marker = ReservedMarkerArray.data;
        do
        {
            if (auiMarkerIndex == marker->markerIndex)
            {
                if (marker->unk08 - AITimer_fTimer > 0.0f)
                    result = true;
                break;
            }
            ++index;
            ++marker;
        } while (index < count);
    }
    return result;
}
}   // namespace ns_ExtraReservedMarkers_GetMarkerReserved

// @f4 0x1400b96a0  shared/extradata/ExtraDataObjects.cpp:1573
namespace ns_ExtraReservedMarkers_GetMarkerReserver {
// A handle to a reference: a 21-bit table index, a 5-bit age and a live bit.
struct ReferenceHandle
{
    ReferenceHandle() : value(0) {}

    uint32_t value;
};

struct HandleTarget
{
    void* vtable;
    uint32_t referenceAndIndex;     // 0x08: the owning table index is stored in bits 11 and up
};

struct HandleTableEntry
{
    uint32_t state;
    HandleTarget* object;           // 0x08
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern float AITimer_fTimer;         // the current game time

// True when the handle still names a live object in the handle table.
inline bool IsLiveHandle(const ReferenceHandle& handle)
{
    uint32_t index = handle.value & 0x1fffff;
    const HandleTableEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    if ((entry.state & 0x04000000) && ((handle.value ^ entry.state) & 0x03e00000) == 0)
        return (entry.object->referenceAndIndex >> 11) == index;
    return false;
}

// A reference remembered under a key until a given time.
struct TimedReference
{
    ReferenceHandle handle;
    uint32_t key;                   // 0x04
    float expiresAt;                // 0x08
};

struct ExtraReservedMarkers
{
    ReferenceHandle ExtraReservedMarkers_GetMarkerReserver(uint32_t key) const;

    char pad00[0x18];
    TimedReference* ReservedMarkerArray_pBuffer;        // 0x18
    uint32_t ReservedMarkerArray_iAllocSize;              // 0x20
    uint32_t allocatorState;        // 0x24
    uint32_t ReservedMarkerArray_iSize;                 // 0x28
};

// Returns the reference stored under key if it has not expired and is still live, otherwise an empty handle.
ReferenceHandle ExtraReservedMarkers::ExtraReservedMarkers_GetMarkerReserver(uint32_t auiMarkerIndex) const
{
    ReferenceHandle result;
    for (uint32_t i = 0; i < ReservedMarkerArray_iSize; ++i)
    {
        const TimedReference& entry = ReservedMarkerArray_pBuffer[i];
        if (auiMarkerIndex == entry.key)
        {
            if (entry.expiresAt - AITimer_fTimer > 0.0f && IsLiveHandle(entry.handle))
                result = entry.handle;
            break;
        }
    }
    return result;
}
}   // namespace ns_ExtraReservedMarkers_GetMarkerReserver

// @f4 0x1400b9740  shared/extradata/ExtraDataObjects.cpp:1627
namespace ns_ExtraRunOncePacks_ctor {
extern const unsigned char ExtraRunOncePacks_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* buffer, unsigned* initFence);
void* MemoryManager_Allocate(char* buffer, unsigned size, unsigned align, bool alignFromTop);

struct BSExtraDataVtbl;

struct BSExtraData
{
    BSExtraDataVtbl* __vftable;
    BSExtraData* pNext;
    unsigned __int16 usFlags;
    unsigned __int8 cEtype;
};

struct RunOncePackList
{
    void* m_item;
    RunOncePackList* m_pkNext;
};

struct ExtraRunOncePacks : BSExtraData
{
    RunOncePackList* pPackageList;
};

// ExtraRunOncePacks::ExtraRunOncePacks  // src: PDB 1.10.155
ExtraRunOncePacks* ExtraRunOncePacks_ctor(ExtraRunOncePacks* inst)
{
    inst->cEtype = 27;
    inst->__vftable = (BSExtraDataVtbl*)ExtraRunOncePacks_vftable;
    inst->pNext = 0;
    inst->usFlags = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    RunOncePackList* list = (RunOncePackList*)MemoryManager_Allocate((char*)MemoryManager_Instance_cbuffer, 16u, 0, false);
    if (list != 0)
    {
        list->m_item = 0;
        list->m_pkNext = 0;
        inst->pPackageList = list;
    }
    else
    {
        inst->pPackageList = 0;
    }
    return inst;
}
}   // namespace ns_ExtraRunOncePacks_ctor

// @f4 0x1400b97d0  shared/extradata/ExtraDataObjects.cpp:1632
namespace ns_ExtraRunOncePacks_dtor {
extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraRunOncePacks_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void BSSimpleList_RunOncePackage_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 ExtraRunOncePacks_dtor(__int64 obj)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = *(__int64 *)&((fields::ExtraRunOncePacks *)obj)->pPackageList;
    *(__int64*)obj = (__int64)ExtraRunOncePacks_vftable;
    if (ptr != 0) {
        again:
        value = *(__int64*)ptr;
        if (value != 0) {
            if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value, 0);
            ptr = *(__int64*)((char*)ptr + 8);
            if (ptr != 0) goto again;
        }
        ptr2 = *(__int64 *)&((fields::ExtraRunOncePacks *)obj)->pPackageList;
        if (*(__int64*)(ptr2 + 8) != 0) {
            do {
                ptr3 = *(__int64*)(ptr2 + 8);
                value2 = *(__int64*)(ptr3 + 8);
                *(__int64*)(ptr3 + 8) = 0;
                value3 = *(__int64*)(ptr2 + 8);
                if (value3 != 0) {
                    BSSimpleList_RunOncePackage_dtor(value3);
                    if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value3, 0);
                }
                *(__int64*)(ptr2 + 8) = value2;
            } while (value2 != 0);
        }
        *(__int64*)ptr2 = 0;
        value4 = *(__int64 *)&((fields::ExtraRunOncePacks *)obj)->pPackageList;
        if (value4 != 0) {
            BSSimpleList_RunOncePackage_dtor(value4);
            if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value4, 0);
        }
        *(__int64*)obj = (__int64)BSExtraData_vftable;
        return (__int64)BSExtraData_vftable;
    }
    *(__int64*)obj = (__int64)BSExtraData_vftable;
    return (__int64)BSExtraData_vftable;
}
}   // namespace ns_ExtraRunOncePacks_dtor

// @f4 0x1400b9a80  shared/extradata/ExtraDataObjects.cpp:1683
namespace ns_ExtraDistantData_ctor_ExtraDataObjects {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// Distant (LOD) data of a reference.  src: RTTI
class ExtraDistantData : public BSExtraData {
public:
    ExtraDistantData();
    virtual ~ExtraDistantData();

    struct Values {
        Values() : unk00(nullptr), unk08(0.97f) {}

        void* unk00;
        float unk08;
    } values;
};

ExtraDistantData::ExtraDistantData() : BSExtraData(0x13)
{
}
}   // namespace ns_ExtraDistantData_ctor_ExtraDataObjects

// @f4 0x1400b9ab0  shared/extradata/ExtraDataObjects.cpp:1688
namespace ns_ExtraDistantData_ctor_NiPoint3 {
// src: RTTI ??_7ExtraDistantData@@6B@
class ExtraDistantData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t unk13;
    uint8_t unk14, unk15, unk16, unk17;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    virtual ~ExtraDistantData() {}
    ExtraDistantData() {}
};

struct NiPoint3 { uint32_t a, b, c; };

ExtraDistantData* ExtraDistantData_ctor_NiPoint3(ExtraDistantData* self, const NiPoint3& aNormal) {
    self->type12 = 0x13;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraDistantData::ExtraDistantData();
    self->unk18 = aNormal.a;
    self->unk1c = aNormal.b;
    self->unk20 = aNormal.c;
    return self;
}
}   // namespace ns_ExtraDistantData_ctor_NiPoint3

// @f4 0x1400b9af0  shared/extradata/ExtraDataObjects.cpp:1695
namespace ns_ExtraDistantData_UpdateFromLand {
struct NavigationQuery;
struct NavigationMesh;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct ExtraData
{
    void* vtable;
    ExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

struct ExtraDistantData : ExtraData
{
    NiPoint3 LandNormal;
    void UpdateFromLand(NavigationMesh* mesh, const NavigationQuery& query);
};

bool TESObjectLAND_IsLoaded(const NavigationMesh* mesh);
bool TESObjectLAND_GetLandNormal_TESLand(NavigationMesh* mesh, const NavigationQuery& query, NiPoint3* position,
                   NiPoint3* alternatePosition);

void ExtraDistantData::UpdateFromLand(NavigationMesh* apLand, const NavigationQuery& aCoord)
{
    if (apLand && TESObjectLAND_IsLoaded(apLand))
    {
        NiPoint3 norm;
        NiPoint3 facenorm;
        if (TESObjectLAND_GetLandNormal_TESLand(apLand, aCoord, &norm, &facenorm))
        {
            LandNormal.x = norm.x;
            LandNormal.y = norm.y;
            LandNormal.z = norm.z;
        }
    }
}
}   // namespace ns_ExtraDistantData_UpdateFromLand

// @f4 0x1400b9b70  shared/extradata/ExtraDataObjects.cpp:1706
namespace ns_ExtraEnableStateParent_ctor {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI
class ExtraEnableStateParent : public BSExtraData
{
public:
    ExtraEnableStateParent();
    virtual ~ExtraEnableStateParent();

    bool flag;   // 18
    Field<uint32_t> value;   // 1c
};

ExtraEnableStateParent::ExtraEnableStateParent() : BSExtraData(0x36)
{
    flag = false;
}
}   // namespace ns_ExtraEnableStateParent_ctor

// @f4 0x1400b9ba0  shared/extradata/ExtraDataObjects.cpp:1713
namespace ns_ExtraEnableStateParent_CompareImpl {
struct Obj {
    uint64_t u00, u08, u10;
    uint8_t f18;
    uint8_t u19, u1a, u1b;
    uint32_t f1c;
};

bool ExtraEnableStateParent_CompareImpl(Obj* a, Obj* arCompare) {
    return (arCompare->f1c != a->f1c) || (arCompare->f18 != a->f18);
}
}   // namespace ns_ExtraEnableStateParent_CompareImpl

// @f4 0x1400b9bc0  shared/extradata/ExtraDataObjects.cpp:1721
namespace ns_ExtraEnableStateChildren_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraEnableStateChildren : BSExtraData { unsigned int m18; char pad0[4]; W<void*> m20; ExtraEnableStateChildren(); virtual ~ExtraEnableStateChildren(); };
ExtraEnableStateChildren::ExtraEnableStateChildren() : BSExtraData(0x37), m18(0), m20(0) {}
}   // namespace ns_ExtraEnableStateChildren_ctor

// @f4 0x1400b9bf0  shared/extradata/ExtraDataObjects.cpp:1727
namespace ns_ExtraEnableStateChildren_dtor {
class MemoryManager {
public:
    void Deallocate(void* ptr, bool aligned) throw();
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*) throw();

struct List;
void BSSimpleList_dtor(List* list) throw();

static inline void FreeMemory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(ptr, false);
}

struct List {
    int count;
    List* head;

    __forceinline void Clear() {
        while (head != nullptr)
        {
            List* next = head->head;
            head->head = nullptr;
            delete head;
            head = next;
        }
        count = 0;
    }

    ~List() {
        BSSimpleList_dtor(this);
    }

    void operator delete(void* ptr) {
        FreeMemory(ptr);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    uint64_t a;
    uint64_t b;
};

class ExtraEnableStateChildren : public BSExtraData {
public:
    ~ExtraEnableStateChildren();
    List list;
};

ExtraEnableStateChildren::~ExtraEnableStateChildren()
{
    list.Clear();
}
}   // namespace ns_ExtraEnableStateChildren_dtor

// @f4 0x1400b9cb0  shared/extradata/ExtraDataObjects.cpp:1735
bool ExtraAttachRef_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400b9cc0  shared/extradata/ExtraDataObjects.cpp:1740
namespace ns_ExtraRandomTeleportMarker_ctor {
// src: RTTI ??_7ExtraRandomTeleportMarker@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraRandomTeleportMarker : public BSExtraData {
public:
    uint64_t unk18;

    ExtraRandomTeleportMarker() : BSExtraData(0) { unk18 = 0; }
};

ExtraRandomTeleportMarker* ExtraRandomTeleportMarker_ctor(ExtraRandomTeleportMarker* self) {
    self->type12 = 0x3a;
    self->ExtraRandomTeleportMarker::ExtraRandomTeleportMarker();
    return self;
}
}   // namespace ns_ExtraRandomTeleportMarker_ctor

// @f4 0x1400b9cf0  shared/extradata/ExtraDataObjects.cpp:1747
namespace ns_ExtraRandomTeleportMarker_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraRandomTeleportMarker_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraRandomTeleportMarker_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraRandomTeleportMarker_CompareImpl

// @f4 0x1400b9d10  shared/extradata/ExtraDataObjects.cpp:2069
namespace ns_ExtraAshPileRef_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAshPileRef : BSExtraData { W<unsigned int> m18; ExtraAshPileRef(); virtual ~ExtraAshPileRef(); };
ExtraAshPileRef::ExtraAshPileRef() : BSExtraData(0x85), m18(0) {}
}   // namespace ns_ExtraAshPileRef_ctor

// @f4 0x1400b9dd0  shared/extradata/ExtraDataObjects.cpp:2048
namespace ns_ExtraLocationRefType_CompareImpl {


// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return ((const T*)data)[aiIndex]; }
};

// The location reference types a placed reference carries.  src: PDB 2019-10-20
class ExtraLocationRefType : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> LocRefTypeA; // 0x18
};

// True when the two blocks hold different location reference types.
// src: PC_PDB_2019 0x1400b9dd0
bool ExtraLocationRefType::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraLocationRefType& rhs = (const ExtraLocationRefType&)arCompare;
    bool bEqual = false;
    if (LocRefTypeA.size == rhs.LocRefTypeA.size)
    {
        bEqual = true;
        for (uint32_t i = 0; i < rhs.LocRefTypeA.size && bEqual; ++i)
            bEqual = rhs.LocRefTypeA[i] == LocRefTypeA[i];
    }
    return !bEqual;
}
}   // namespace ns_ExtraLocationRefType_CompareImpl

// @f4 0x1400b9e40  shared/extradata/ExtraDataObjects.cpp:2055
namespace ns_ExtraLeveledItemBase_ctor {
// src: RTTI ??_7ExtraLeveledItemBase@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraLeveledItemBase : public BSExtraData {
public:
    uint64_t unk18;

    ExtraLeveledItemBase() : BSExtraData(0) { unk18 = 0; }
};

ExtraLeveledItemBase* ExtraLeveledItemBase_ctor(ExtraLeveledItemBase* self) {
    self->type12 = 0x90;
    self->ExtraLeveledItemBase::ExtraLeveledItemBase();
    return self;
}
}   // namespace ns_ExtraLeveledItemBase_ctor

// @f4 0x1400b9e70  shared/extradata/ExtraDataObjects.cpp:2062
namespace ns_ExtraLeveledItemBase_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraLeveledItemBase_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraLeveledItemBase_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraLeveledItemBase_CompareImpl

// @f4 0x1400b9e90  shared/extradata/ExtraDataObjects.cpp:1780
namespace ns_ExtraLinkedRef_ctor {
// ExtraLinkedRef vtable.  src: RTTI (??_7ExtraLinkedRef@@6B@)
extern "C" char ExtraLinkedRef_vftable[];

// The array base constructor.  src: traced callee
extern "C" void BSTArrayBase_ctor(void* pBase);

// The extra linked-reference object.  src: RTTI (ExtraLinkedRef)
class BSExtraData;
struct ExtraLinkedRef {
    void* m_pVTable;          // +0x00
    BSExtraData* m_pField08;         // +0x08
    uint16_t m_uField10;      // +0x10
    uint8_t m_ucField12;      // +0x12
    uint8_t m_pad013[5];
    uint32_t m_uField18;      // +0x18
    uint8_t m_pad01c[0x14];
    uint8_t m_pad030[8];
    uint8_t m_ucField38;      // +0x38
};

// Constructs the extra linked-reference object.  src: RTTI (ExtraLinkedRef)
ExtraLinkedRef* ExtraLinkedRef_ctor(ExtraLinkedRef* self)
{
    self->m_ucField12 = 0x50;
    self->m_pField08 = 0;
    self->m_uField10 = 0;

    void** pVTable = &self->m_pVTable;
    *pVTable = ExtraLinkedRef_vftable;
    self->m_uField18 = 0x80000000;

    BSTArrayBase_ctor((char*)self + 0x30);
    self->m_ucField38 = 0;
    return self;
}
}   // namespace ns_ExtraLinkedRef_ctor

// @f4 0x1400b9ee0  shared/extradata/ExtraDataObjects.cpp:2036
namespace ns_ExtraLinkedRef_LinkedRef_IsTransient {
extern void* WorkshopStackedItemParentObject_pForm;
extern void* WorkshopAcousticSpaceKeyword_DO_pForm;

    struct LinkedRef { void* ptr;
    bool IsTransient();
};

bool LinkedRef::IsTransient() {
    void* p = ptr;
    void* a = WorkshopStackedItemParentObject_pForm;
    void* b = WorkshopAcousticSpaceKeyword_DO_pForm;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}
}   // namespace ns_ExtraLinkedRef_LinkedRef_IsTransient

// @f4 0x1400b9f20  shared/extradata/ExtraDataObjects.cpp:1808
namespace ns_ExtraLinkedRef_GetLinkedRef {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void Func00(); virtual void Func01(); virtual void Func02(); virtual void Func03(); virtual void Func04();
    virtual void Func05(); virtual void Func06(); virtual void Func07(); virtual void Func08(); virtual void Func09();
    virtual void Func10(); virtual void Func11(); virtual void Func12(); virtual void Func13(); virtual void Func14();
    virtual void Func15(); virtual void Func16(); virtual void Func17(); virtual void Func18(); virtual void Func19();
    virtual void Func20(); virtual void Func21(); virtual void Func22(); virtual void Func23(); virtual void Func24();
    virtual void Func25(); virtual void Func26(); virtual void Func27(); virtual void Func28(); virtual void Func29();
    virtual void Func30(); virtual void Func31(); virtual void Func32(); virtual void Func33(); virtual void Func34();
    virtual void Func35(); virtual void Func36(); virtual void Func37(); virtual void Func38(); virtual void Func39();
    virtual void Func40(); virtual void Func41(); virtual void Func42(); virtual void Func43(); virtual void Func44();
    virtual void Func45(); virtual void Func46(); virtual void Func47(); virtual void Func48(); virtual void Func49();
    virtual void Func50();
    virtual TESObjectREFR* AsReference();   // 0x198
};
class BGSKeyword : public TESForm {};

extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern BGSKeyword* WorkshopAcousticSpaceKeyword_DO_pForm;


template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* data() const { return (uiCapacity & 0x80000000) ? (T*)&Local : Heap; }
    T* begin() const { return uiSize == 0 ? 0 : data(); }
    T* end() const { return uiSize == 0 ? 0 : data() + uiSize; }
    uint32_t uiCapacity;  // 00
    union
    {
        T* Heap;
        T Local[N];
    };                    // 08
    uint32_t uiSize;      // 18
};

class ExtraLinkedRef : public BSExtraData
{
public:
    struct LinkedRef
    {
        BGSKeyword* pKeyword;
        union
        {
            TESObjectREFR* pRef;
            unsigned int uiFormID;
        };
    };

    static bool IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword)
    {
        const BGSKeyword* pKeyword1 = WorkshopStackedItemParentObject_pForm;
        const BGSKeyword* pKeyword2 = WorkshopAcousticSpaceKeyword_DO_pForm;
        return (pKeyword1 && apKeyword == pKeyword1) || (pKeyword2 && apKeyword == pKeyword2);
    }
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKey, bool abWarn) const;

protected:
    TESObjectREFR* GetReferenceFromData(const LinkedRef& arData, bool abWarn) const
    {
        TESObjectREFR* pRef = 0;
        if (!bTransientRefs && !IsTransientLinkedRefKeyword(arData.pKeyword))
            pRef = arData.pRef;
        else if (arData.uiFormID)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(arData.uiFormID);
            if (pForm)
                pRef = pForm->AsReference();
        }
        return pRef;
    }

public:
    BSTSmallArray<LinkedRef, 1> LinkedRefsA;   // 18
    bool bTransientRefs;                        // 38
};

// src: PC_PDB_2019 0x1400b9f20
TESObjectREFR* ExtraLinkedRef::GetLinkedRef(BGSKeyword* apKey, bool abWarn) const
{
    TESObjectREFR* pResult = 0;
    for (const LinkedRef* pIt = LinkedRefsA.begin(), *pEnd = LinkedRefsA.end(); pIt != pEnd; ++pIt)
    {
        if (pIt->pKeyword == apKey)
        {
            pResult = GetReferenceFromData(*pIt, abWarn);
            break;
        }
    }
    return pResult;
}
}   // namespace ns_ExtraLinkedRef_GetLinkedRef

// @f4 0x1400b9ff0  shared/extradata/ExtraDataObjects.cpp:1827
namespace ns_ExtraLinkedRef_HasLinkedRef {
class BGSKeyword;


template <class T, uint32_t InlineCount>
class BSTSmallArrayHeapAllocator {
public:
    const T* QBuffer() const
    {
        if (capacity & 0x80000000u)
            return reinterpret_cast<const T*>(inlineBuffer);
        return data;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        T* data;
        uint8_t inlineBuffer[sizeof(T) * InlineCount];
    };
};

template <class T, uint32_t InlineCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, InlineCount>, public BSTArrayBase {
public:
    uint32_t QSize() const { return this->size; }

    const T* begin() const
    {
        if (!QSize())
            return 0;
        return this->QBuffer();
    }

    const T* end() const
    {
        if (!QSize())
            return 0;
        return this->QBuffer() + QSize();
    }
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        TESObjectREFR* pLinkedRef;
    };

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;

    bool HasLinkedRef(BGSKeyword* apKey) const;
};

// src: PC_PDB_2019 0x1400b9ff0
bool ExtraLinkedRef::HasLinkedRef(BGSKeyword* apKey) const
{
    bool found = false;
    for (const LinkedRef* it = LinkedRefsA.begin(), *end = LinkedRefsA.end(); it != end; ++it) {
        if (it->pKeyword == apKey) {
            found = it->pLinkedRef != 0;
            break;
        }
    }
    return found;
}
}   // namespace ns_ExtraLinkedRef_HasLinkedRef

// @f4 0x1400ba1d0  shared/extradata/ExtraDataObjects.cpp:2000
namespace ns_ExtraLinkedRef_SaveGame {
class BGSKeyword;

extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern BGSKeyword* WorkshopAcousticSpaceKeyword_DO_pForm;

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
    void SaveVariableSizedValue(unsigned int auiValue);

    uint8_t pad00[0x18];
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint8_t Header[0x10];
    TESForm* pForm;
};


template <class T, uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        T* pData;
        T InlineData[N];
    };

    T* Data() {
        return (uiCapacity & 0x80000000u) ? InlineData : pData;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return this->Data()[auiIndex];
    }
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        union {
            TESObjectREFR* pRef;
            uint32_t uiRefFormID;
        };
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

static inline uint32_t GetArraySize(const BSTSmallArray<ExtraLinkedRef::LinkedRef, 1>* apArray) {
    return apArray ? apArray->size : 0;
}

static inline bool IsTransientKeyword(BGSKeyword* apKeyword) {
    BGSKeyword* pKw1 = WorkshopStackedItemParentObject_pForm;
    BGSKeyword* pKw2 = WorkshopAcousticSpaceKeyword_DO_pForm;
    return (pKw1 && apKeyword == pKw1) || (pKw2 && apKeyword == pKw2);
}

// src: PC_PDB_2019 0x1400ba1d0
void ExtraLinkedRef::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    uint32_t uiCount = GetArraySize(&LinkedRefsA);
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (uint32_t i = 0; i < uiCount; ++i) {
        LinkedRef* pRef = &LinkedRefsA[i];
        apSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(pRef->pKeyword), 0);
        if (bTransientRefs || IsTransientKeyword(pRef->pKeyword)) {
            apSaveGameBuffer->SaveFormID(pRef->uiRefFormID, 0);
        } else {
            apSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(pRef->pRef), 0);
        }
    }
}
}   // namespace ns_ExtraLinkedRef_SaveGame

// @f4 0x1400ba2c0  shared/extradata/ExtraDataObjects.cpp:2015
namespace ns_ExtraLinkedRef_LoadGame {
class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm {};

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& auiFormID);

    template <class T>
    bool LoadFormID(T*& arpForm) {
        unsigned int uiFormID = 0;
        bool bResult = LoadFormID(uiFormID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiFormID));
        return bResult;
    }
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) {
        return static_cast<T*>(this->GetData())[index];
    }
    bool SetSize(unsigned int auiSize);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};


class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        TESObjectREFR* pReference;
    };

    static bool IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword);
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

// Keywords whose linked references are saved as plain form IDs (real names unknown).
extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern BGSKeyword* WorkshopAcousticSpaceKeyword_DO_pForm;

inline bool ExtraLinkedRef::IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword) {
    const BGSKeyword* pFirst = WorkshopStackedItemParentObject_pForm;
    const BGSKeyword* pSecond = WorkshopAcousticSpaceKeyword_DO_pForm;
    return (pFirst && apKeyword == pFirst) || (pSecond && apKeyword == pSecond);
}

// src: PC_PDB_2019 0x1400ba2c0
void ExtraLinkedRef::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    LinkedRefsA.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i) {
        LinkedRef& kRef = LinkedRefsA[i];
        apLoadGameBuffer->LoadFormID(kRef.pKeyword);
        if (bTransientRefs || IsTransientLinkedRefKeyword(kRef.pKeyword)) {
            // Transient references are kept as their form ID until they are looked up.
            unsigned int uirefID = 0;
            apLoadGameBuffer->LoadFormID(uirefID);
            kRef.pReference = reinterpret_cast<TESObjectREFR*>(static_cast<uintptr_t>(uirefID));
        } else {
            apLoadGameBuffer->LoadFormID(kRef.pReference);
        }
    }
}
}   // namespace ns_ExtraLinkedRef_LoadGame

// @f4 0x1400ba410  shared/extradata/ExtraDataObjects.cpp:1771

class BGSKeyword;
extern void* WorkshopStackedItemParentObject_pForm;
extern void* WorkshopAcousticSpaceKeyword_DO_pForm;

bool ExtraLinkedRef::IsTransientLinkedRefKeyword(const BGSKeyword* p) {
    void* a = WorkshopStackedItemParentObject_pForm;
    void* b = WorkshopAcousticSpaceKeyword_DO_pForm;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}


// @f4 0x1400ba440  shared/extradata/ExtraDataObjects.cpp:1787
extern "C" {
void QuickSort_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16(void* data);
bool CompareArrays_ExtraLinkedRef(void* lhs, void* rhs);
}

// src: reasoned name
bool DifferInValueOrData(uint8_t* lhs, uint8_t* rhs)
{
    bool different = *reinterpret_cast<const uint32_t*>(lhs + 0x30) !=
                     *reinterpret_cast<const uint32_t*>(rhs + 0x30);
    if (!different) {
        uint8_t* lhsData = lhs + 0x18;
        QuickSort_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16(lhsData);
        QuickSort_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16(rhs + 0x18);
        different = !CompareArrays_ExtraLinkedRef(lhsData, rhs + 0x18);
    }
    return different;
}

// @f4 0x1400ba4a0  shared/extradata/ExtraDataObjects.cpp:1892
namespace ns_ExtraLinkedRef_GetReferenceFromData {
class TESForm;
struct Result;

class TESForm
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual Result* GetResult();  // slot 51
};

extern TESForm* WorkshopStackedItemParentObject_pForm;
extern TESForm* WorkshopAcousticSpaceKeyword_DO_pForm;

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Entry naming its owner form and either the resolved result or the result's form ID.
struct LinkedRef
{
    TESForm* pKeyword;
    union
    {
        Result* pREFR;
        uint32_t resultFormID;
    };  // 0x08
};

struct ExtraLinkedRef
{
    uint8_t unk00[0x38];
    bool bTransientRefs;  // 0x38

    Result* ExtraLinkedRef_GetReferenceFromData(const LinkedRef* entry);
};

// The entry's result: stored directly unless loading from a save or owned by one of the two special forms,
// in which case it is looked up by form ID.
Result* ExtraLinkedRef::ExtraLinkedRef_GetReferenceFromData(const LinkedRef* arData)
{
    if (!bTransientRefs)
    {
        TESForm* first = WorkshopStackedItemParentObject_pForm;
        TESForm* owner = arData->pKeyword;
        TESForm* second = WorkshopAcousticSpaceKeyword_DO_pForm;
        if (!(first && owner == first) && !(second && owner == second))
            return arData->pREFR;
    }
    uint32_t formID = arData->resultFormID;
    if (formID)
    {
        TESForm* form = TESForm_GetFormByNumericID(formID);
        if (form)
            return form->GetResult();
    }
    return 0;
}
}   // namespace ns_ExtraLinkedRef_GetReferenceFromData

// @f4 0x1400ba670  shared/extradata/ExtraDataObjects.cpp:7271
namespace ns_ExtraPowerLinks_SaveGame {
struct BGSSaveFormBuffer;
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveFormBuffer* buffer, uint32_t count);
void BGSSaveGameBuffer_SaveFormID(BGSSaveFormBuffer* buffer, uint32_t formID, uint32_t flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);

struct BGSSaveFormBuffer {
    __forceinline void WriteUInt32(uint32_t value) {
        uint32_t end = iBufferPosition + 4;
        if (end > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *reinterpret_cast<uint32_t*>(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }

    uint64_t unk00;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct FormCount {
    uint32_t formID;
    uint32_t count;
};

struct FormCountArray {
    FormCount* data;
    uint64_t unk08;
    uint32_t size;
};

struct ExtraPowerLinks {
    void ExtraPowerLinks_SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t unk00[0x18];
    FormCountArray counts;
};

// Saves every form/count pair.
void ExtraPowerLinks::ExtraPowerLinks_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    FormCountArray* array = &counts;
    uint32_t total = array ? counts.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, total);
    for (uint32_t i = 0; i < total; ++i) {
        FormCount* items = array->data;
        BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, items[i].formID, 0);
        apSaveGameBuffer->WriteUInt32(items[i].count);
    }
}
}   // namespace ns_ExtraPowerLinks_SaveGame

// @f4 0x1400ba920  shared/extradata/ExtraDataObjects.cpp:2075
namespace ns_GetActivateDataFromList_ExtraDataObjects {
class TESObjectREFR;

// The engine's pointer handle.  src: PC_PDB_2019
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

// The typed pointer handle.  src: PC_PDB_2019
template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

// The activate data attached to a reference.  src: PC_PDB_2019
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;   // 0x00
    float fActivateDelay;   // 0x04
};

// The reference.  src: PC_PDB_2019
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Finds the activate data for the reference's handle.
// src: PC_PDB_2019 0x1400ba920
REF_ACTIVATE_DATA* GetActivateDataFromList(TESObjectREFR* apRef, BSSimpleList<REF_ACTIVATE_DATA*>* apList)
{
    if (apRef == NULL)
        return NULL;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = apRef->GetHandle();

    if (apList == NULL)
        return NULL;

    BSSimpleList<REF_ACTIVATE_DATA*>* node = apList;
    while (node && (node->m_pkNext || node->m_item))
    {
        REF_ACTIVATE_DATA* item = node->m_item;
        if (item->hActivateRef.m_handle.m_handle == href.m_handle.m_handle)
            return item;
        node = node->m_pkNext;
    }
    return NULL;
}
}   // namespace ns_GetActivateDataFromList_ExtraDataObjects

// @f4 0x1400ba980  shared/extradata/ExtraDataObjects.cpp:2125
namespace ns_FreeActivateList {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Node
{
    void* first;                // 0x00
    Node* next;       // 0x08
};

struct PairTest
{
    void* first;                // 0x00
    Node* second;     // 0x08
};

bool PairTest_IsEmpty(PairTest* pair);
void BSSimpleList_REF_ACTIVATE_DATA_RemoveAll(Node* node, void* a, void* b);

static void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void FreeActivateList(PairTest* apList)
{
    if (apList)
    {
        while (!PairTest_IsEmpty(apList))
        {
            Free(apList->first);
            Node* node = apList->second;
            if (node)
            {
                apList->second = node->next;
                apList->first = node->first;
                node->next = 0;
                BSSimpleList_REF_ACTIVATE_DATA_RemoveAll(node, 0, 0);
                Free(node);
            }
            else
            {
                apList->first = 0;
            }
        }
    }
}
}   // namespace ns_FreeActivateList

// @f4 0x1400baa70  shared/extradata/ExtraDataObjects.cpp:2150
namespace ns_ExtraActivateRef_ctor {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI
class ExtraActivateRef : public BSExtraData
{
public:
    ExtraActivateRef();
    virtual ~ExtraActivateRef();

    bool flag;   // 18
    Field<void*> first;   // 20
    Field<void*> second;   // 28
};

ExtraActivateRef::ExtraActivateRef() : BSExtraData(0x52)
{
    flag = false;
}
}   // namespace ns_ExtraActivateRef_ctor

// @f4 0x1400baaa0  shared/extradata/ExtraDataObjects.cpp:2155
extern "C" { void FreeActivateList(void* a); void BSSimpleList_REF_ACTIVATE_DATA_dtor(void* a); }
void ExtraActivateRef_dtor(char* self)
{
    ((ExtraActivateRef*)self)->ExtraActivateRef::ExtraActivateRef();
    FreeActivateList(self + 0x20);
    BSSimpleList_REF_ACTIVATE_DATA_dtor(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}

// @f4 0x1400bac70  shared/extradata/ExtraDataObjects.cpp:2161
namespace ns_ExtraActivateRef_GetData_ExtraDataObjects {
// 4-byte typed reference handle, a plain bit pattern until resolved.
// src: PDB 1.10.155 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
struct RefHandle {
    unsigned int iBits;
};

// One entry of a reference's activate data: the handle of the activating
// reference and how long its activation stays delayed.
// src: PDB 1.10.155 REF_ACTIVATE_DATA
struct REF_ACTIVATE_DATA {
    RefHandle hActivateRef;
    float fActivateDelay;
};

// Intrusive singly linked list cell used by the extra-data list.
// src: PDB 1.10.155 BSSimpleList<REF_ACTIVATE_DATA *>
struct ActivateRefNode {
    REF_ACTIVATE_DATA* m_item;
    ActivateRefNode* m_pkNext;
};

// Extra data holding the list of activating parents.
// src: PDB 1.10.155 ExtraActivateRef : BSExtraData
struct ExtraActivateRef {
    unsigned char gap0[0x20];    // vtbl, BSExtraData::m_pkNext, cActivateFlags, padding
    ActivateRefNode ParentList;
};

struct TESObjectREFR; // src: PDB 1.10.155

void TESObjectREFR_GetHandle(TESObjectREFR* apRef, RefHandle* ahHandleOut);

// ExtraActivateRef::GetData // src: PDB 1.10.155
REF_ACTIVATE_DATA* ExtraActivateRef_GetData(ExtraActivateRef* apActivateRef, TESObjectREFR* apRef)
{
    if (apRef != nullptr)
    {
        RefHandle handle;
        TESObjectREFR_GetHandle(apRef, &handle);

        ActivateRefNode* node = &apActivateRef->ParentList;
        if (node != nullptr)
        {
            ActivateRefNode* next;
            do
            {
                next = node->m_pkNext;
                if (next == nullptr && node->m_item == nullptr)
                    break;
                REF_ACTIVATE_DATA* item = node->m_item;
                if (item->hActivateRef.iBits == handle.iBits)
                    return item;
                node = next;
            } while (next != nullptr);
        }
    }
    return nullptr;
}
}   // namespace ns_ExtraActivateRef_GetData_ExtraDataObjects

// @f4 0x1400bace0  shared/extradata/ExtraDataObjects.cpp:2166
namespace ns_ExtraActivateRef_GetData_ExtraDataObjects_2 {
// Finds the activation data a reference has in an activate-ref extra data: the reference's handle is compared with
// the handle of each entry of the parent list. No reference, or no matching entry, gives null.
// Names from the PDB (src: PDB 1.10.155): ExtraActivateRef with GetData, cActivateFlags and ParentList,
// REF_ACTIVATE_DATA with hActivateRef and fActivateDelay, BSSimpleList with m_item, m_pkNext, GetItem, GetNext and
// IsEmpty, TESObjectREFR::GetHandle (in a comment), the pointer handle types with iBits and operator==; class names
// also from RTTI. The types are private stand-ins until include/ has them.

// src: PDB 1.10.155 (member and comparison)
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& other) const { return iBits == other.iBits; }

    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: RTTI
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> TESObjectREFR_GetHandle();   // TESObjectREFR::GetHandle (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (members)
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR> hActivateRef;
    float                          fActivateDelay;
};

// src: PDB 1.10.155 (members and methods)
template <class T>
class BSSimpleList
{
public:
    const T& GetItem() const { return m_item; }
    BSSimpleList* GetNext() const { return m_pkNext; }
    bool IsEmpty() const { return !m_pkNext && !m_item; }

    T             m_item;
    BSSimpleList* m_pkNext;
};


// src: RTTI; members from PDB 1.10.155
class ExtraActivateRef : public BSExtraData
{
public:
    const REF_ACTIVATE_DATA* GetData(TESObjectREFR* ref) const;

    uint8_t                         cActivateFlags;   // 18
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;      // 20
};

const REF_ACTIVATE_DATA* ExtraActivateRef::GetData(TESObjectREFR* ref) const
{
    if (ref)
    {
        BSPointerHandle<TESObjectREFR> handle = ref->TESObjectREFR_GetHandle();
        for (const BSSimpleList<REF_ACTIVATE_DATA*>* node = &ParentList; node && !node->IsEmpty(); node = node->GetNext())
        {
            REF_ACTIVATE_DATA* data = node->GetItem();
            if (data->hActivateRef == handle)
                return data;
        }
    }
    return 0;
}
}   // namespace ns_ExtraActivateRef_GetData_ExtraDataObjects_2

// @f4 0x1400baee0  shared/extradata/ExtraDataObjects.cpp:2138
namespace ns_ExtraActivateRefChildren_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraActivateRefChildren : BSExtraData { void* m18; void* m20; W<unsigned int> m28; ExtraActivateRefChildren(); virtual ~ExtraActivateRefChildren(); };
ExtraActivateRefChildren::ExtraActivateRefChildren() : BSExtraData(0x53), m18(0), m20(0), m28(0) {}
}   // namespace ns_ExtraActivateRefChildren_ctor

// @f4 0x1400baf10  shared/extradata/ExtraDataObjects.cpp:2143
extern "C" { void FreeActivateList(void* a); void BSSimpleList_REF_ACTIVATE_DATA_dtor(void* a); }
void ExtraActivateRefChildren_dtor(char* self)
{
    ((ExtraActivateRefChildren*)self)->ExtraActivateRefChildren::ExtraActivateRefChildren();
    FreeActivateList(self + 0x18);
    BSSimpleList_REF_ACTIVATE_DATA_dtor(self + 0x18);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}

// @f4 0x1400bb0c0  shared/extradata/ExtraDataObjects.cpp:2368
namespace ns_ExtraReflectedRefs_ClearReferenceData {
// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// Reflected-reference list: the heap block and the element count of a
// BSTArray<RefHandle, BSTArrayHeapAllocator>.
struct RefList : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PDB 1.10.155 ExtraReflectedRefs : BSExtraData
struct ExtraReflectedRefs
{
    char gap0[0x18];   // vtbl, BSExtraData::m_pkNext, type, flags
    RefList RefListData;

    void ClearReferenceData();   // src: PDB 1.10.155
};

// Drops the reflected-reference list and resets the thread-local marker.
// src: PDB 1.10.155
void ExtraReflectedRefs::ClearReferenceData()
{
    Marker marker;

    RefList *pRefList = &this->RefListData;
    if (pRefList->data != nullptr)
    {
        pRefList->Deallocate();
        pRefList->size = 0;
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_ExtraReflectedRefs_ClearReferenceData

// @f4 0x1400bb130  shared/extradata/ExtraDataObjects.cpp:2341
namespace ns_ExtraReflectedRefs_RemoveReference {
struct ObjectReference;

ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ReferenceHandle* output);
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

struct HandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArray_Remove_BGSProcedureStayAway(uint32_t index, uint32_t count);

    uint32_t Find(const ReferenceHandle& handle) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
        {
            if (entries[index].value == handle.value)
                found = index;
        }
        return found;
    }
};

class BSExtraData;
struct ExtraReflectedRefs
{
    void* vtable;
    BSExtraData* pNext;
    uint8_t type;
    uint32_t flags;
    HandleArray handles;

    void ExtraReflectedRefs_RemoveReference(ObjectReference* reference);
};

void ExtraReflectedRefs::ExtraReflectedRefs_RemoveReference(ObjectReference* reference)
{
    AllocationContext context;
    context.Enter(0x5e);
    if (reference)
    {
        ReferenceHandle handle;
        const uint32_t index = handles.Find(*TESObjectREFR_GetHandle(reference, &handle));
        if (index < UINT32_MAX)
            handles.BSTArray_Remove_BGSProcedureStayAway(index, 1);
    }
    context.Leave();
}
}   // namespace ns_ExtraReflectedRefs_RemoveReference

// @f4 0x1400bb200  shared/extradata/ExtraDataObjects.cpp:2355
namespace ns_ExtraReflectedRefs_AddReference {
class TESObjectREFR;
extern __declspec(thread) int etMemContextS;

int* TESObjectREFR_GetHandle(void* key, void* out) throw();
void BSTArray_Add_ExtraDataObjects(void* arr, void* value) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct ExtraReflectedRefs {
    uint8_t pad0[0x18];
    uint32_t* RefList_pBuffer;
    uint32_t RefList_iAllocSize;
    uint32_t pad24;
    uint32_t RefList_iSize;
    void AddReference(TESObjectREFR* b);
};

void ExtraReflectedRefs::AddReference(TESObjectREFR* b)
{
    ContextGuard guard(0x5e);
    if (b) {
        uint64_t tmp;
        int* key = TESObjectREFR_GetHandle(b, &tmp);
        uint32_t found = 0xffffffff;
        uint32_t n = RefList_iSize;
        for (uint32_t i = 0; i < n; i++) {
            if (found != 0xffffffff)
                break;
            if (RefList_pBuffer[i] == (uint32_t)*key)
                found = i;
        }
        if (found == 0xffffffff) {
            int* k2 = TESObjectREFR_GetHandle(b, &tmp);
            BSTArray_Add_ExtraDataObjects((uint8_t*)this + 0x18, k2);
        }
    }
}
}   // namespace ns_ExtraReflectedRefs_AddReference

// @f4 0x1400bb2c0  shared/extradata/ExtraDataObjects.cpp:2305
// src: reasoned name
bool HaveArrayContentsChanged(const void* left, const void* right)
{
    const char* leftBytes = static_cast<const char*>(left);
    const char* rightBytes = static_cast<const char*>(right);
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(leftBytes + 0x28)->size;

    if (count != reinterpret_cast<const BSTArrayBase*>(rightBytes + 0x28)->size)
        return true;

    uint32_t index = 0;
    if (index < count) {
        const uint32_t* leftItem = static_cast<const uint32_t*>(
            reinterpret_cast<const BSTArrayHeapAllocator*>(leftBytes + 0x18)->data);
        const uint32_t* rightItem = static_cast<const uint32_t*>(
            reinterpret_cast<const BSTArrayHeapAllocator*>(rightBytes + 0x18)->data);

        do {
            if (*leftItem != *rightItem)
                return true;
            ++index;
            ++leftItem;
            ++rightItem;
        } while (index < count);
    }

    return false;
}

// @f4 0x1400bb5c0  shared/extradata/ExtraDataObjects.cpp:2508
namespace ns_ExtraReflectorRefs_ClearReferenceData {
struct ArrayAllocation
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_Deallocate(ArrayAllocation* allocation);

struct ExtraDataArray : ArrayAllocation
{
    uint32_t count;

    void Clear()
    {
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count = 0;
        }
    }
};

struct ExtraReflectorRefs
{
    void* dispatchTable;
    ExtraReflectorRefs* pNext;
    uint8_t type;
    uint32_t flags;
    ExtraDataArray array;

    void ExtraReflectorRefs_ClearReferenceData();
};

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraReflectorRefs::ExtraReflectorRefs_ClearReferenceData()
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    array.Clear();
    scope.Leave();
}
}   // namespace ns_ExtraReflectorRefs_ClearReferenceData

// @f4 0x1400bb630  shared/extradata/ExtraDataObjects.cpp:2481
namespace ns_ExtraReflectorRefs_RemoveReference {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct IdArray
{
    uint32_t* data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

struct Form;

struct ExtraReflectorRefs
{
    char pad00[0x18];
    IdArray RefList;  // 0x18
    void ExtraReflectorRefs_RemoveReference(Form* form);
};

uint32_t* TESObjectREFR_GetHandle(Form* form, void* tmp) throw();
void BSTArray_Remove_BGSProcedureStayAway(IdArray* array, uint32_t index, uint32_t count) throw();

void ExtraReflectorRefs::ExtraReflectorRefs_RemoveReference(Form* form)
{
    ScopedMemoryContext scope(0x5e);
    if (form)
    {
        char tmp[8];
        uint32_t* id = TESObjectREFR_GetHandle(form, tmp);
        IdArray* array = &RefList;
        uint32_t count = array->size;
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < count && found == 0xffffffff; ++i)
        {
            if (array->data[i] == *id)
                found = i;
        }
        if (found < 0xffffffff)
            BSTArray_Remove_BGSProcedureStayAway(array, found, 1);
    }
}
}   // namespace ns_ExtraReflectorRefs_RemoveReference

// @f4 0x1400bb7c0  shared/extradata/ExtraDataObjects.cpp:2456
// src: reasoned name
bool HaveDifferentArrayContents(const uint8_t* left, const uint8_t* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 0x28)->size;
    bool equal = false;

    if (reinterpret_cast<const BSTArrayBase*>(right + 0x28)->size == count) {
        equal = true;
        for (uint32_t index = 0; index < count; ++index) {
            if (!equal)
                break;

            const uint32_t* rightItems = static_cast<const uint32_t*>(
                reinterpret_cast<const BSTArrayHeapAllocator*>(right + 0x18)->data);
            const uint32_t* leftItems = static_cast<const uint32_t*>(
                reinterpret_cast<const BSTArrayHeapAllocator*>(left + 0x18)->data);
            equal = leftItems[index] == rightItems[index];
        }
    }

    return !equal;
}

// @f4 0x1400bb830  shared/extradata/ExtraDataObjects.cpp:2376
namespace ns_ExtraWaterLightRefs_dtor {

extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, uint32_t* fence);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);
void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* list, void (*callback)(TESObjectREFR*, void*), void* arg);
void BSSimpleList_TESObjectREFR_dtor(BSSimpleList<TESObjectREFR*>* list);
}

// The engine's base extra-data object; its destructor restores the base vtable.  src: PC_PDB_2019
class BSExtraData {
public:
    virtual ~BSExtraData() {}
    unsigned char reserved[0x10];
};

// src: PC_PDB_2019 0x1400bb830
class ExtraWaterLightRefs : public BSExtraData {
public:
    virtual ~ExtraWaterLightRefs();
    BSSimpleList<TESObjectREFR*> RefList;
};

ExtraWaterLightRefs::~ExtraWaterLightRefs()
{
    BSSimpleList<TESObjectREFR*>* list = &RefList;
    BSSimpleList<TESObjectREFR*>* const empty = nullptr;
    if (list->m_pkNext) {
        for (;;) {
            BSSimpleList<TESObjectREFR*>* next = list->m_pkNext->m_pkNext;
            list->m_pkNext->m_pkNext = empty;
            BSSimpleList<TESObjectREFR*>* node = list->m_pkNext;
            if (node) {
                BSSimpleList_TESObjectREFR_RemoveAll(node, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
            list->m_pkNext = next;
            if (!next)
                break;
        }
    }
    list->m_item = nullptr;

    if (RefList.m_pkNext) {
        for (;;) {
            BSSimpleList<TESObjectREFR*>* next = RefList.m_pkNext->m_pkNext;
            RefList.m_pkNext->m_pkNext = empty;
            BSSimpleList<TESObjectREFR*>* node = RefList.m_pkNext;
            if (node) {
                BSSimpleList_TESObjectREFR_dtor(node);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
            RefList.m_pkNext = next;
            if (!next)
                break;
        }
    }
    RefList.m_item = nullptr;
}
}   // namespace ns_ExtraWaterLightRefs_dtor

// @f4 0x1400bb950  shared/extradata/ExtraDataObjects.cpp:2406
namespace ns_ExtraWaterLightRefs_Copy {
struct PackageData;

struct PackageDataNode
{
    PackageData* data;
    PackageDataNode* next;

    bool HasData() const
    {
        return next || data;
    }
};

struct PackageDataList
{
    void* vtable;
    void* owner;
    uint16_t index;
    uint8_t type;
    PackageDataNode head;
};

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraWaterLightRefs_ClearReferenceData(PackageDataList* list);
void ExtraWaterLightRefs_AddReference(PackageDataList* list, PackageData* data);

void ExtraWaterLightRefs_Copy(PackageDataList* list, const PackageDataList* apCopy)
{
    AllocationContextScope context;
    context.Enter(0x5e);
    if (list->type == apCopy->type)
    {
        ExtraWaterLightRefs_ClearReferenceData(list);
        for (const PackageDataNode* node = &apCopy->head; node && node->HasData(); node = node->next)
        {
            ExtraWaterLightRefs_AddReference(list, node->data);
        }
    }
    context.Leave();
}
}   // namespace ns_ExtraWaterLightRefs_Copy

// @f4 0x1400bba00  shared/extradata/ExtraDataObjects.cpp:2446
namespace ns_ExtraWaterLightRefs_ClearReferenceData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Thread-local extra-data type marker, at TLS offset 0x9c0.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;


// Extra data holding the water light references a placed water object owns.
// src: PDB 1.10.155 ExtraWaterLightRefs : BSExtraData
struct ExtraWaterLightRefs : BSExtraData {
    BSSimpleList<TESObjectREFR*> RefList;

    void ClearReferenceData();
};

// Saves the thread-local extra-data type on construction and puts a new one on.
// src: PDB 1.10.155
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

extern void BSSimpleList_TESObjectREFR_RemoveAll(void* apList, void* apArg, void* apFunction);  // BSSimpleList<TESObjectREFR*>::RemoveAll
extern void MemoryManager_Deallocate(void* apHeap, void* apBlock, bool abNoFlags);   // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void* apState, void* apFence);                 // MemoryManager::UpdateInitState

// Clears the reference list one node at a time, destroying each node's list
// contents before the node memory goes back to the heap.
// ExtraWaterLightRefs::ClearReferenceData  // src: PDB 1.10.155
void ExtraWaterLightRefs::ClearReferenceData()
{
    // Every node released here belongs to the extra-data type 0x5e.
    AllocationTagScope scope(0x5e);

    BSSimpleList<TESObjectREFR*>* next;
    BSSimpleList<TESObjectREFR*>* node;
    if (RefList.m_pkNext != nullptr)
    {
        do
        {
            next = RefList.m_pkNext->m_pkNext;
            RefList.m_pkNext->m_pkNext = nullptr;
            node = RefList.m_pkNext;
            if (node != nullptr)
            {
                BSSimpleList_TESObjectREFR_RemoveAll(node, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, node, false);
            }
            RefList.m_pkNext = next;
        } while (next != nullptr);
    }

    RefList.m_item = nullptr;
    etMemContextS = scope.saved;
}
}   // namespace ns_ExtraWaterLightRefs_ClearReferenceData

// @f4 0x1400bbad0  shared/extradata/ExtraDataObjects.cpp:2428
namespace ns_ExtraWaterLightRefs_RemoveReference {
struct ExtraWaterLightRefs;

struct ExtraWaterLightRefs
{
	char pad00[0x18];
	Member18_Object k18;
    void RemoveReference(unsigned __int64 auiArg1);
};

extern __declspec(thread) unsigned int etMemContextS;
void BSSimpleList_TESObjectREFR_Remove(void*, void*, unsigned int, unsigned int);

void ExtraWaterLightRefs::RemoveReference(unsigned __int64 apRef)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x5e;
	BSSimpleList_TESObjectREFR_Remove(&k18, &apRef, 0, 0);
	etMemContextS = v0;
}
}   // namespace ns_ExtraWaterLightRefs_RemoveReference

// @f4 0x1400bbb30  shared/extradata/ExtraDataObjects.cpp:2437
namespace ns_ExtraWaterLightRefs_AddReference {

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};


class ExtraWaterLightRefs : public BSExtraData
{
public:
    void AddReference(TESObjectREFR* apRef);

    BSSimpleList<TESObjectREFR*> RefList;    // 0x18
};

static __forceinline BSSimpleList<TESObjectREFR*>* MakeNode(void* memory, TESObjectREFR* item) throw()
{
    BSSimpleList<TESObjectREFR*>* node = (BSSimpleList<TESObjectREFR*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x1400bbb30
void ExtraWaterLightRefs::AddReference(TESObjectREFR* apRef)
{
    ScopedMemoryContext scope(0x5e);
    BSSimpleList<TESObjectREFR*>* head = &RefList;
    for (BSSimpleList<TESObjectREFR*>* node = head; node; node = node->m_pkNext)
    {
        if (node->m_item == apRef)
            return;
    }
    if (apRef)
    {
        if (head->m_item)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x10, 0, false);
            BSSimpleList<TESObjectREFR*>* node = memory ? MakeNode(memory, head->m_item) : 0;
            node->m_pkNext = head->m_pkNext;
            head->m_pkNext = node;
        }
        head->m_item = apRef;
    }
}
}   // namespace ns_ExtraWaterLightRefs_AddReference

// @f4 0x1400bbc20  shared/extradata/ExtraDataObjects.cpp:2384
namespace ns_ExtraWaterLightRefs_CompareImpl {


// src: PC_PDB_2019 0x1400bbc20
class ExtraWaterLightRefs : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSSimpleList<TESObjectREFR*> RefList;
};

bool ExtraWaterLightRefs::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraWaterLightRefs& other = static_cast<const ExtraWaterLightRefs&>(arCompare);
    int countA = 0;
    for (const BSSimpleList<TESObjectREFR*>* n = &RefList; n; n = n->m_pkNext)
        if (n->m_item)
            ++countA;
    int countB = 0;
    for (const BSSimpleList<TESObjectREFR*>* n = &other.RefList; n; n = n->m_pkNext)
        if (n->m_item)
            ++countB;
    if (countA != countB)
        return true;
    const BSSimpleList<TESObjectREFR*>* b = &other.RefList;
    while (b && (b->m_pkNext || b->m_item))
    {
        const BSSimpleList<TESObjectREFR*>* a = &RefList;
        while (a && a->m_item != b->m_item)
            a = a->m_pkNext;
        if (!a)
            return true;
        b = b->m_pkNext;
    }
    return false;
}
}   // namespace ns_ExtraWaterLightRefs_CompareImpl

// @f4 0x1400bbcb0  shared/extradata/ExtraDataObjects.cpp:2516
namespace ns_ExtraLitWaterRefs_dtor {
extern "C" {
    extern void* ExtraLitWaterRefs_vftable;
    extern void* BSExtraData_vftable;
    void BSSimpleList_TESObjectREFR_RemoveAll(void* self, int a, int b);
}

void ExtraLitWaterRefs_dtor(char* self)
{
    *(void**)self = &ExtraLitWaterRefs_vftable;
    BSSimpleList_TESObjectREFR_RemoveAll(self + 0x18, 0, 0);
    *(void**)self = &BSExtraData_vftable;
}
}   // namespace ns_ExtraLitWaterRefs_dtor

// @f4 0x1400bbfc0  shared/extradata/ExtraDataObjects.cpp:2545
namespace ns_ExtraLitWaterRefs_Copy {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

struct ListedForm;

class ExtraFormList
{
public:
	void ExtraLitWaterRefs_ClearReferenceData();  // clear
	void ExtraLitWaterRefs_AddReference(ListedForm* a_form);  // add
	void ExtraLitWaterRefs_Copy(const ExtraFormList* a_source);

	uint64_t                  vtable;  // 00
	uint64_t                  next;    // 08
	uint16_t                  flags;   // 10
	uint8_t                   type;    // 12
	uint8_t                   pad13[5];
	BSSimpleList<ListedForm*> forms;   // 18
};

void ExtraFormList::ExtraLitWaterRefs_Copy(const ExtraFormList* apCopy)
{
	AllocContext context(0x5E);
	if (type == apCopy->type) {
		ExtraLitWaterRefs_ClearReferenceData();
		for (const BSSimpleList<ListedForm*>* node = &apCopy->forms; node && (node->m_pkNext || node->m_item); node = node->m_pkNext)
			ExtraLitWaterRefs_AddReference(node->m_item);
	}
	context.Restore();
}
}   // namespace ns_ExtraLitWaterRefs_Copy

// @f4 0x1400bc140  shared/extradata/ExtraDataObjects.cpp:2567
namespace ns_ExtraLitWaterRefs_RemoveReference {
// Stand-in for one entry of the linked list stored at object + 0x18: the 64-bit
// key compared by the removal helper and the link to the next entry.
struct ListEntry {
    uint64_t key;                       // +0x00: key compared against the caller's value
    ListEntry* next;          // +0x08: next entry
};

// Stand-in for the object whose field at +0x18 starts the list.
struct ExtraLitWaterRefs {
    uint64_t unk00;                     // +0x00
    uint64_t pNext;                     // +0x08
    uint64_t unk10;                     // +0x10
    ListEntry RefList;        // +0x18: list head
    void RemoveReference(uint64_t key);
};

// Per-thread guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int etMemContextS[1];

// Removes the entry whose key equals *key from the list; a nonzero callback is
// invoked with the removed entry and the context instead of the default free.
extern void BSSimpleList_TESObjectREFR_Remove(void* list, const void* key, void (*callback)(void*, void*), void* context);

// src: reasoned name (guard-wrapped list removal, no RTTI provenance)
void ExtraLitWaterRefs::RemoveReference(uint64_t apRef)
{
    int saved = etMemContextS[0];
    etMemContextS[0] = 0x5e;
    BSSimpleList_TESObjectREFR_Remove(&RefList, &apRef, 0, 0);
    etMemContextS[0] = saved;
}
}   // namespace ns_ExtraLitWaterRefs_RemoveReference

// @f4 0x1400bc1a0  shared/extradata/ExtraDataObjects.cpp:2576
namespace ns_ExtraLitWaterRefs_AddReference {
class TESObjectREFR;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ListNode
{
    ListNode(void* i) throw() { next = 0; item = i; }
    void* item;
    ListNode* next;
};

struct ExtraLitWaterRefs
{
    char pad00[0x18];
    ListNode RefList;    // 0x18
    void AddReference(TESObjectREFR* item);
};

void ExtraLitWaterRefs::AddReference(TESObjectREFR* apRef)
{
    ScopedMemoryContext scope(0x5e);
    ListNode* head = &RefList;
    for (ListNode* node = head; node; node = node->next)
    {
        if (node->item == apRef)
            return;
    }
    if (apRef)
    {
        if (head->item)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x10, 0, false);
            ListNode* node = memory ? new (memory) ListNode(head->item) : 0;
            node->next = head->next;
            head->next = node;
        }
        head->item = apRef;
    }
}
}   // namespace ns_ExtraLitWaterRefs_AddReference

// @f4 0x1400bc290  shared/extradata/ExtraDataObjects.cpp:2523
namespace ns_ExtraLitWaterRefs_CompareImpl {
// One node of the reference list: the referenced object and the next link.
struct WaterRefNode {
    void* m_item;
    WaterRefNode* m_pkNext;
};

// ExtraLitWaterRefs  // src: PDB 1.10.155
struct ExtraLitWaterRefs {
    char pad0[0x18];
    WaterRefNode RefList;
};

// CompareImpl  // src: PDB 1.10.155
char ExtraLitWaterRefs_CompareImpl(ExtraLitWaterRefs* this_, const ExtraLitWaterRefs* arCompare) {
    WaterRefNode* pRefList = &this_->RefList;
    int otherCount = 0;
    int thisCount = 0;
    for (WaterRefNode* node = pRefList; node != nullptr; node = node->m_pkNext) {
        void* item = node->m_item;
        if (item != nullptr)
            ++thisCount;
    }

    const WaterRefNode* compareCursor = &arCompare->RefList;
    for (const WaterRefNode* node = compareCursor; node != nullptr; node = node->m_pkNext) {
        if (node->m_item != nullptr)
            ++otherCount;
    }

    if (thisCount != otherCount)
        return 1;

    const WaterRefNode* compareNode = compareCursor;
    if (compareNode != nullptr) {
        do {
            if (compareNode->m_pkNext == nullptr && compareNode->m_item == nullptr)
                break;
            WaterRefNode* refListHead = &this_->RefList;
            WaterRefNode* search = refListHead;
            if (refListHead == nullptr)
                return 1;
            void* targetItem = compareNode->m_item;
            while (search->m_item != targetItem && (search = search->m_pkNext) != nullptr)
                ;
            if (search == nullptr)
                return 1;
            compareNode = compareNode->m_pkNext;
        } while (compareNode != nullptr);
    }
    return 0;
}
}   // namespace ns_ExtraLitWaterRefs_CompareImpl

// @f4 0x1400bc320  shared/extradata/ExtraDataObjects.cpp:2618
namespace ns_ExtraLevCreaModifier_ctor {
// src: RTTI vtable ??_7ExtraLevCreaModifier@@6B@ = 0x142c53570 in f4decomp_symbols.json
extern "C" char ExtraLevCreaModifier_vftable[];

struct ExtraLevCreaModifier {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    int              f18;   // 0x18
};

ExtraLevCreaModifier* ExtraLevCreaModifier_ctor(ExtraLevCreaModifier* self) {
    self->f12 = 0x1e;
    self->f18 = 4;
    self->f08 = 0;
    self->f10 = 0;
    self->vtbl = ExtraLevCreaModifier_vftable;
    return self;
}
}   // namespace ns_ExtraLevCreaModifier_ctor

// @f4 0x1400bc350  shared/extradata/ExtraDataObjects.cpp:2633
namespace ns_ExtraLevCreaModifier_GetMultiplier_LEV_CREA_MODIFIER {
// src: pLevCreaModMult is the table of four value-type records; +8 holds the float
extern "C" char pLevCreaModMult[];
// src: real_3f800000 is the default float returned for out-of-range indices
extern "C" float real_3f800000;

struct Record350 {
    void* f00; // 0x00
    float f08; // 0x08
};

// src: value-type table lookup, with a default for out-of-range indices
float ExtraLevCreaModifier_GetMultiplier_LEV_CREA_MODIFIER(int aeModifier) {
    Record350** table = (Record350**)pLevCreaModMult;
    if ((unsigned)aeModifier <= LCM_VERYHARD) return table[aeModifier]->f08;
    return real_3f800000;
}
}   // namespace ns_ExtraLevCreaModifier_GetMultiplier_LEV_CREA_MODIFIER

// @f4 0x1400bc380  shared/extradata/ExtraDataObjects.cpp:2644
namespace ns_ExtraLevCreaModifier_GetMultiplier_ExtraDataObjects {
// src: pLevCreaModMult is the table of four value-type records; +8 holds the float
extern "C" char pLevCreaModMult[];
// src: real_3f800000 is the default float returned for out-of-range indices
extern "C" float real_3f800000;

struct Record380 {
    void* f00; // 0x00
    float f08; // 0x08
};

// src: holder carries the table index at +0x18
struct ExtraLevCreaModifier {
    unsigned char pad[0x18];
    int           eModifier; // 0x18
    float GetMultiplier();
};

// src: value-type table lookup, with a default for out-of-range indices
float ExtraLevCreaModifier::GetMultiplier() {
    int idx = eModifier;
    Record380** table = (Record380**)pLevCreaModMult;
    if ((unsigned)idx <= 3) return table[idx]->f08;
    return real_3f800000;
}
}   // namespace ns_ExtraLevCreaModifier_GetMultiplier_ExtraDataObjects

// @f4 0x1400bc3b0  shared/extradata/ExtraDataObjects.cpp:2650
namespace ns_ExtraLevCreaModifier_GetAllBelowForce {
// src: holder carries the selector at +0x18
struct ExtraLevCreaModifier {
    unsigned char pad[0x18];
    int           eModifier; // 0x18
    int GetAllBelowForce();
};

// src: map the value-type selector to a compact code
int ExtraLevCreaModifier::GetAllBelowForce() {
    switch (eModifier) {
    case 0: return ALWAYS;
    case 3: return SHIFT_UP;
    case 4: return DEFAULT;
    default: return NEVER;
    }
}
}   // namespace ns_ExtraLevCreaModifier_GetAllBelowForce

// @f4 0x1400bc3e0  shared/extradata/ExtraDataObjects.cpp:2625
bool ExtraLevCreaModifier_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400bc3f0  shared/extradata/ExtraDataObjects.cpp:2678
namespace ns_ExtraPoison_dtor {
struct Global
{
    char pad00[0x360];
    uint32_t flags;         // 0x360
    bool IsBit1() const { return (flags >> 1) & 1; }
};

extern Global* pSaveLoadGame;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

bool TESForm_IsCreated(void* obj) throw();
void BGSCreatedObjectManager_DecrementRef(void* manager, void* obj) throw();

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

class AlchemyItem;
class ExtraPoison : public BSExtraData
{
public:
    virtual ~ExtraPoison() throw();

    char pad10[0x10];
    AlchemyItem* poison;           // 0x20
};

ExtraPoison::~ExtraPoison() throw()
{
    if (poison)
    {
        if (TESForm_IsCreated(poison))
        {
            Global* g = pSaveLoadGame;
            if (!g || !g->IsBit1())
                BGSCreatedObjectManager_DecrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, poison);
        }
        poison = 0;
    }
}
}   // namespace ns_ExtraPoison_dtor

// @f4 0x1400bc460  shared/extradata/ExtraDataObjects.cpp:2693
class AlchemyItem;

AlchemyItem* ExtraPoison::QPoison() {
    return pPoison;
}

// @f4 0x1400bc470  shared/extradata/ExtraDataObjects.cpp:2699
namespace ns_ExtraPoison_SetPoison {
struct ExtraPoison;
struct Type;

struct ExtraPoison
{
	char pad00[0x20];
	unsigned __int64 pPoison;
    void SetPoison(unsigned __int64 auiArg1);
};

struct Type
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type* pSaveLoadGame;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
unsigned char TESForm_IsCreated(unsigned __int64);
void BGSCreatedObjectManager_DecrementRef(unsigned __int64, unsigned __int64);
void BGSCreatedObjectManager_IncrementRef(unsigned __int64, unsigned __int64);

void ExtraPoison::SetPoison(unsigned __int64 apItem)
{
	unsigned __int64 u202 = pPoison;
	if (apItem != u202)
	{
	if (u202)
	{
	unsigned char created = TESForm_IsCreated(u202);
	if ((unsigned char)created)
	{
	Type* v1 = pSaveLoadGame;
	if (!v1 || !((unsigned char)(v1->u360 >> 1) & 1))
	{
	BGSCreatedObjectManager_DecrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, pPoison);
	}
	}
	}
	pPoison = apItem;
	if (apItem)
	{
	unsigned char created2 = TESForm_IsCreated(apItem);
	if ((unsigned char)created2)
	{
	Type* v2 = pSaveLoadGame;
	if (!v2 || !((unsigned char)(pSaveLoadGame->u360 >> 1) & 1))
	{
	BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, pPoison);
	}
	}
	}
	}
}
}   // namespace ns_ExtraPoison_SetPoison

// @f4 0x1400bc510  shared/extradata/ExtraDataObjects.cpp:2686
// src: layout of the ExtraData comparison pair (offsets from the game)
struct Pair510 {
    unsigned char  pad00[0x18]; // 0x00..0x17
    int            f18;         // 0x18
    unsigned char  pad1c[4];    // 0x1c..0x1f
    void*          f20;         // 0x20
};

// src: inequality test shared by the Extra* value types
bool ExtraPoison_CompareImpl(Pair510* a, Pair510* b) {
    return b->f20 != a->f20 || b->f18 != a->f18;
}

// @f4 0x1400bc530  shared/extradata/ExtraDataObjects.cpp:2722
// src: layout of the ExtraData comparison pair (offsets from the game)
struct Pair530 {
    unsigned char  pad00[0x18]; // 0x00..0x17
    unsigned short f18;         // 0x18
    unsigned char  f1a;         // 0x1a
    unsigned char  pad1b[5];    // 0x1b..0x1f
    void*          f20;         // 0x20
};

// src: inequality test shared by the Extra* value types
bool ExtraEnchantment_CompareImpl(Pair530* a, Pair530* b) {
    return b->f20 != a->f20 || b->f18 != a->f18 || b->f1a != a->f1a;
}

// @f4 0x1400bc560  shared/extradata/ExtraDataObjects.cpp:2730
namespace ns_ExtraLastFinishedSequence_ctor {
uint64_t BSFixedString_ctor_char(uint64_t);

extern unsigned char ExtraLastFinishedSequence_vftable[];

uint64_t ExtraLastFinishedSequence_ctor(ExtraLastFinishedSequence* self)
{
    self->cEtype = 0x40;
    self->pNext = 0;
    self->usFlags = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self)) = reinterpret_cast<uintptr_t>(ExtraLastFinishedSequence_vftable);
    BSFixedString_ctor_char((reinterpret_cast<uint64_t>(self) + 0x18));
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_ExtraLastFinishedSequence_ctor

// @f4 0x1400bc5a0  shared/extradata/ExtraDataObjects.cpp:2741
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char ExtraLastFinishedSequence_vftable[];
extern unsigned char BSExtraData_vftable[];

uint64_t ExtraLastFinishedSequence_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x18) = reinterpret_cast<uintptr_t>(ExtraLastFinishedSequence_vftable);
    BSFixedString_dtor((self + 0x18));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSExtraData_vftable);
    return reinterpret_cast<uintptr_t>(BSExtraData_vftable);
}

// @f4 0x1400bc5e0  shared/extradata/ExtraDataObjects.cpp:2736
namespace ns_ExtraLastFinishedSequence_ReplaceSequenceName {
struct ExtraLastFinishedSequence;

struct ExtraLastFinishedSequence
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void ReplaceSequenceName();
};

void BSFixedString_operator_shl(void*);

void ExtraLastFinishedSequence::ReplaceSequenceName()
{
    BSFixedString_operator_shl(&m18);
}
}   // namespace ns_ExtraLastFinishedSequence_ReplaceSequenceName

// @f4 0x1400bc5f0  shared/extradata/ExtraDataObjects.cpp:2748
namespace ns_ExtraLastFinishedSequence_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraLastFinishedSequence_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraLastFinishedSequence_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraLastFinishedSequence_CompareImpl

// @f4 0x1400bc610  shared/extradata/ExtraDataObjects.cpp:2769
namespace ns_ExtraSpawnContainer_ctor {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
};

// src: RTTI
class ExtraSpawnContainer : public BSExtraData
{
public:
    ExtraSpawnContainer();
    virtual ~ExtraSpawnContainer();

    ObjectRefHandle container;   // 18
};

ExtraSpawnContainer::ExtraSpawnContainer() : BSExtraData(0x43)
{
    container.handle = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_ExtraSpawnContainer_ctor

// @f4 0x1400bc640  shared/extradata/ExtraDataObjects.cpp:2775
namespace ns_ExtraSpawnContainer_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraSpawnContainer_dtor

// @f4 0x1400bc660  shared/extradata/ExtraDataObjects.cpp:2782
bool ExtraSpawnContainer_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400bc670  shared/extradata/ExtraDataObjects.cpp:2790
namespace ns_ExtraAcousticParent_ctor {
// src: RTTI vtable ??_7ExtraAcousticParent@@6B@ = 0x142c535d0 in f4decomp_symbols.json
extern "C" char ExtraAcousticParent_vftable[];
// src: global BSUntypedPointerHandle_21_5_hNull read by this constructor
extern "C" int BSUntypedPointerHandle_21_5_hNull;
struct ExtraAcousticParent {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    int              f18;   // 0x18

};

ExtraAcousticParent* ExtraAcousticParent_ctor(ExtraAcousticParent* self) {
    self->f12 = 0xbc;
    self->f08 = 0;
    self->f10 = 0;
    self->vtbl = ExtraAcousticParent_vftable;
    self->f18 = BSUntypedPointerHandle_21_5_hNull;
    return self;
}
}   // namespace ns_ExtraAcousticParent_ctor

// @f4 0x1400bc6a0  shared/extradata/ExtraDataObjects.cpp:2795
namespace ns_ExtraAcousticParent_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraAcousticParent_dtor

// @f4 0x1400bc6c0  shared/extradata/ExtraDataObjects.cpp:2802
bool ExtraAcousticParent_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400bc6d0  shared/extradata/ExtraDataObjects.cpp:2808
namespace ns_ExtraEmittanceSource_ctor {
// src: RTTI vtable ??_7ExtraEmittanceSource@@6B@ = 0x142c535f0 in f4decomp_symbols.json
extern "C" char ExtraEmittanceSource_vftable[];

class TESForm;
struct ExtraEmittanceSource {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    TESForm*            f18;   // 0x18

};

ExtraEmittanceSource* ExtraEmittanceSource_ctor(ExtraEmittanceSource* self) {
    self->f12 = 0x63;
    self->f08 = 0;
    self->vtbl = ExtraEmittanceSource_vftable;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace ns_ExtraEmittanceSource_ctor

// @f4 0x1400bc700  shared/extradata/ExtraDataObjects.cpp:2814
namespace ns_ExtraEmittanceSource_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraEmittanceSource_dtor

// @f4 0x1400bc720  shared/extradata/ExtraDataObjects.cpp:2821
namespace ns_ExtraEmittanceSource_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraEmittanceSource_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraEmittanceSource_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraEmittanceSource_CompareImpl

// @f4 0x1400bc740  shared/extradata/ExtraDataObjects.cpp:2842
namespace ns_ExtraMultiBoundData_ctor {
// src: RTTI vtable ??_7ExtraMultiBoundData@@6B@ = 0x142c53610 in f4decomp_symbols.json
extern "C" char ExtraMultiBoundData_vftable[];

class MultiBoundMarkerData;
struct ExtraMultiBoundData {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    MultiBoundMarkerData*            f18;   // 0x18

};

ExtraMultiBoundData* ExtraMultiBoundData_ctor(ExtraMultiBoundData* self) {
    self->f12 = 0x5f;
    self->f08 = 0;
    self->vtbl = ExtraMultiBoundData_vftable;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace ns_ExtraMultiBoundData_ctor

// @f4 0x1400bc770  shared/extradata/ExtraDataObjects.cpp:2847
namespace ns_ExtraMultiBoundData_dtor {
struct ExtraMultiBoundData;

struct ExtraMultiBoundData
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 pBound;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* ExtraMultiBoundData_vftable[];
extern void* BSExtraData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);

void ExtraMultiBoundData_dtor(ExtraMultiBoundData* apThis)
{
	unsigned __int64 u182 = apThis->pBound;
	apThis->pVtable = ExtraMultiBoundData_vftable;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u182, false);
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraMultiBoundData_dtor

// @f4 0x1400bc7e0  shared/extradata/ExtraDataObjects.cpp:2854
namespace ns_ExtraMultiBoundData_CompareImpl {

struct MapMarkerData;
extern bool MultiBoundMarkerData_Compare(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool ExtraMultiBoundData_CompareImpl(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::ExtraMultiBoundData_CompareImpl(const BSExtraData& arCompare) const
{
    return MultiBoundMarkerData_Compare(mapMarkerData, static_cast<const ExtraMapMarker&>(arCompare).mapMarkerData);
}
}   // namespace ns_ExtraMultiBoundData_CompareImpl

// @f4 0x1400bc800  shared/extradata/ExtraDataObjects.cpp:2827
namespace ns_ExtraMultiBoundRef_ctor {
// src: RTTI vtable ??_7ExtraMultiBoundRef@@6B@ = 0x142c53630 in f4decomp_symbols.json
extern "C" char ExtraMultiBoundRef_vftable[];

class TESObjectREFR;
struct ExtraMultiBoundRef {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    TESObjectREFR*            f18;   // 0x18

};

ExtraMultiBoundRef* ExtraMultiBoundRef_ctor(ExtraMultiBoundRef* self) {
    self->f12 = 0x60;
    self->f08 = 0;
    self->vtbl = ExtraMultiBoundRef_vftable;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace ns_ExtraMultiBoundRef_ctor

// @f4 0x1400bc830  shared/extradata/ExtraDataObjects.cpp:2836
namespace ns_ExtraMultiBoundRef_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraMultiBoundRef_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraMultiBoundRef_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraMultiBoundRef_CompareImpl

// @f4 0x1400bc850  shared/extradata/ExtraDataObjects.cpp:2860
namespace ns_ExtraMultiBound_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraMultiBound : BSExtraData { W<void*> m18; ExtraMultiBound(); virtual ~ExtraMultiBound(); };
ExtraMultiBound::ExtraMultiBound() : BSExtraData(0x5e), m18(0) {}
}   // namespace ns_ExtraMultiBound_ctor

// @f4 0x1400bc880  shared/extradata/ExtraDataObjects.cpp:2864
namespace ns_ExtraMultiBound_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct ExtraMultiBound
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spBound;
};
extern void* ExtraMultiBound_vftable[];
extern void* BSExtraData_vftable[];

void ExtraMultiBound_dtor(ExtraMultiBound* apThis)
{
	apThis->pVtable = ExtraMultiBound_vftable;
	if (NiRefObject* p18 = apThis->spBound)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraMultiBound_dtor

// @f4 0x1400bc8c0  shared/extradata/ExtraDataObjects.cpp:2874
namespace ns_ExtraPortal_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPortal : BSExtraData { W<void*> m18; ExtraPortal(); virtual ~ExtraPortal(); };
ExtraPortal::ExtraPortal() : BSExtraData(0x74), m18(0) {}
}   // namespace ns_ExtraPortal_ctor

// @f4 0x1400bc8f0  shared/extradata/ExtraDataObjects.cpp:2880
namespace ns_ExtraRoom_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraRoom : BSExtraData { W<void*> m18; ExtraRoom(); virtual ~ExtraRoom(); };
ExtraRoom::ExtraRoom() : BSExtraData(0x75), m18(0) {}
}   // namespace ns_ExtraRoom_ctor

// @f4 0x1400bc920  shared/extradata/ExtraDataObjects.cpp:2884
namespace ns_ExtraRoom_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct ExtraRoom
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spRoom;
};
extern void* ExtraRoom_vftable[];
extern void* BSExtraData_vftable[];

void ExtraRoom_dtor(ExtraRoom* apThis)
{
	apThis->pVtable = ExtraRoom_vftable;
	if (NiRefObject* p18 = apThis->spRoom)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraRoom_dtor

// @f4 0x1400bc960  shared/extradata/ExtraDataObjects.cpp:2868
namespace ns_ExtraOcclusionShape_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraOcclusionShape : BSExtraData { W<void*> m18; ExtraOcclusionShape(); virtual ~ExtraOcclusionShape(); };
ExtraOcclusionShape::ExtraOcclusionShape() : BSExtraData(0x6d), m18(0) {}
}   // namespace ns_ExtraOcclusionShape_ctor

// @f4 0x1400bc990  shared/extradata/ExtraDataObjects.cpp:2888
namespace ns_ExtraItemDropper_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraItemDropper : BSExtraData { W<unsigned int> m18; ExtraItemDropper(); virtual ~ExtraItemDropper(); };
ExtraItemDropper::ExtraItemDropper() : BSExtraData(0x38), m18(0) {}
}   // namespace ns_ExtraItemDropper_ctor

// @f4 0x1400bc9c0  shared/extradata/ExtraDataObjects.cpp:2894
namespace ns_ExtraDroppedItemList_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDroppedItemList : BSExtraData { unsigned int m18; char pad0[4]; W<void*> m20; ExtraDroppedItemList(); virtual ~ExtraDroppedItemList(); };
ExtraDroppedItemList::ExtraDroppedItemList() : BSExtraData(0x39), m18(0), m20(0) {}
}   // namespace ns_ExtraDroppedItemList_ctor

// @f4 0x1400bc9f0  shared/extradata/ExtraDataObjects.cpp:2899
namespace ns_ExtraDroppedItemList_dtor {
class MemoryManager {
public:
    void Deallocate(void* p, bool aligned) throw();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* state) throw();

static inline void HeapFree(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    BSExtraData* next; // 08
    uint16_t flags;    // 10
    uint8_t type;      // 12
};

void BSSimpleList_dtor(void* p) throw();

class ExtraDroppedItemList : public BSExtraData {
public:
    virtual ~ExtraDroppedItemList();
    BSSimpleList<uint32_t> items; // 18
};

// src: RTTI (ExtraDroppedItemList destructor)
ExtraDroppedItemList::~ExtraDroppedItemList()
{
    BSSimpleList<uint32_t>* list = &items;
    while (list->m_pkNext) {
        BSSimpleList<uint32_t>* rest = list->m_pkNext->m_pkNext;
        list->m_pkNext->m_pkNext = 0;
        BSSimpleList<uint32_t>* node = list->m_pkNext;
        if (node) {
            BSSimpleList_dtor(node);
            HeapFree(node);
        }
        list->m_pkNext = rest;
    }
    list->m_item = 0;
    BSSimpleList_dtor(&list->m_item);
}
}   // namespace ns_ExtraDroppedItemList_dtor

// @f4 0x1400bcab0  shared/extradata/ExtraDataObjects.cpp:2907
namespace ns_ExtraSavedAnimation_ctor {
// Stand-in for the extra-data base (inline constructor taking the type byte).
class ExtraDataBase
{
public:
    explicit ExtraDataBase(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase();

    ExtraDataBase* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};

struct BGSLoadGameSubBuffer
{
    void* pointer;

    BGSLoadGameSubBuffer() : pointer(0) {}
};

// src: RTTI (vtable ??_7ExtraSavedAnimation@@6B@); extra data type 0x41.
class ExtraSavedAnimation : public ExtraDataBase
{
public:
    ExtraSavedAnimation();
    virtual ~ExtraSavedAnimation();

    BGSLoadGameSubBuffer animation;   // 0x18
};

ExtraSavedAnimation::ExtraSavedAnimation() : ExtraDataBase(0x41)
{
}
}   // namespace ns_ExtraSavedAnimation_ctor

// @f4 0x1400bcb50  shared/extradata/ExtraDataObjects.cpp:2916
namespace ns_ExtraSavedAnimation_DeleteBuffer {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
    struct ExtraSavedAnimation { char pad[0x18]; void* field18;
    void DeleteBuffer();
};

void ExtraSavedAnimation::DeleteBuffer()
{
    void* p = field18;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    field18 = nullptr;
}
}   // namespace ns_ExtraSavedAnimation_DeleteBuffer

// @f4 0x1400bcbb0  shared/extradata/ExtraDataObjects.cpp:2922
namespace ns_ExtraSavedHavokData_ctor {
struct BGSLoadGameSubBuffer { void* p; BGSLoadGameSubBuffer() : p(0) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraSavedHavokData : BSExtraData { BGSLoadGameSubBuffer data; ExtraSavedHavokData(); virtual ~ExtraSavedHavokData(); };
ExtraSavedHavokData::ExtraSavedHavokData() : BSExtraData(0x3c) {  }
}   // namespace ns_ExtraSavedHavokData_ctor

// @f4 0x1400bcc50  shared/extradata/ExtraDataObjects.cpp:2931
namespace ns_ExtraSavedHavokData_DeleteBuffer {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
    struct ExtraSavedHavokData { char pad[0x18]; void* field18;
    void DeleteBuffer();
};

void ExtraSavedHavokData::DeleteBuffer()
{
    void* p = field18;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    field18 = nullptr;
}
}   // namespace ns_ExtraSavedHavokData_DeleteBuffer

// @f4 0x1400bcde0  shared/extradata/ExtraDataObjects.cpp:2960
namespace ns_ExtraFriendHits_GetHitCount {
struct ExtraFriendHits;

struct ExtraFriendHits
{
	char pad00[0x28];
	unsigned int Hits_iSize;
    unsigned int GetHitCount();
};

extern __declspec(thread) unsigned int etMemContextS;
void ExtraFriendHits_RemoveOldHits(ExtraFriendHits*);

unsigned int ExtraFriendHits::GetHitCount()
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x5e;
	ExtraFriendHits_RemoveOldHits(this);
	unsigned int u282 = Hits_iSize;
	etMemContextS = v0;
	return u282;
}
}   // namespace ns_ExtraFriendHits_GetHitCount

// @f4 0x1400bce40  shared/extradata/ExtraDataObjects.cpp:2969
namespace ns_ExtraFriendHits_RemoveOldHits {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  src: reasoned name
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: reasoned name (the AI clock AITimeStamp values are measured against)
extern float AITimer_fTimer;
// src: reasoned name (how long a friendly hit is remembered)
extern float fFriendHitTimer_uValue_str;

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float GetElapsed() const { return AITimer_fTimer - fTime; }

    float fTime;
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return ((T*)allocator.data)[index]; }
    uint32_t GetSize() const { return base.size; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t moveCount = count;
        uint32_t tail = base.size - index - count;
        if (tail < count)
            moveCount = tail;
        base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(T));
        base.size -= count;
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};


// src: PC_PDB_2019 (ExtraFriendHits)
class ExtraFriendHits : public BSExtraData
{
public:
    void RemoveOldHits() throw();

    BSTArray<AITimeStamp> Hits;   // 18
};

// src: PC_PDB_2019 0x1400bce40
void ExtraFriendHits::RemoveOldHits()
{
    MemoryContextScope scope(0x5e);
    for (uint32_t i = 0; i < Hits.GetSize(); ++i)
    {
        AITimeStamp fhitTimeStamp = Hits[i];
        if (fhitTimeStamp.GetElapsed() > fFriendHitTimer_uValue_str)
        {
            Hits.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace ns_ExtraFriendHits_RemoveOldHits

// @f4 0x1400bcf20  shared/extradata/ExtraDataObjects.cpp:2987
class ExtraRefractionProperty  // src: RTTI ??_7ExtraRefractionProperty@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    float unk18;
    virtual ~ExtraRefractionProperty() {}
    ExtraRefractionProperty() {}
};

ExtraRefractionProperty* ExtraRefractionProperty_ctor(ExtraRefractionProperty* self, float a)
{
    self->type = 0x47;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraRefractionProperty::ExtraRefractionProperty();
    return self;
}

// @f4 0x1400bcf50  shared/extradata/ExtraDataObjects.cpp:420
namespace ns_ExtraStartingWorldOrCell_ctor {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// The world space or cell an actor starts in.  src: RTTI
class ExtraStartingWorldOrCell : public BSExtraData {
public:
    ExtraStartingWorldOrCell();
    virtual ~ExtraStartingWorldOrCell();

    TESForm* startingWorldOrCell;
};

ExtraStartingWorldOrCell::ExtraStartingWorldOrCell() : BSExtraData(0x48), startingWorldOrCell(nullptr)
{
}
}   // namespace ns_ExtraStartingWorldOrCell_ctor

// @f4 0x1400bcf80  shared/extradata/ExtraDataObjects.cpp:2995
namespace ns_ExtraEditorRef3DData_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraEditorRef3DData : BSExtraData { void* m18; W<void*> m20; ExtraEditorRef3DData(); virtual ~ExtraEditorRef3DData(); };
ExtraEditorRef3DData::ExtraEditorRef3DData() : BSExtraData(0x4a), m18(0), m20(0) {}
}   // namespace ns_ExtraEditorRef3DData_ctor

// @f4 0x1400bcfb0  shared/extradata/ExtraDataObjects.cpp:2999
namespace ns_ExtraEditorRef3DData_dtor {
extern uint8_t BSExtraData_vftable;
extern uint8_t ExtraEditorRef3DData_vftable;

inline uint32_t decref_15(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void ExtraEditorRef3DData_dtor(uint8_t *self)
{
    int64_t *v1;
    int64_t v2;
    int64_t *v3;

    v2 = *(int64_t *)&((fields::ExtraEditorRef3DData *)self)->m_spData3D_m_pObject;
    *(uint8_t ***)self = (uint8_t **)(&ExtraEditorRef3DData_vftable);
    if (v2 != 0) {
        v3 = *(int64_t **)(v2 + 0x28);
        if (v3 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
        }
        v3 = *(int64_t * *)&((fields::ExtraEditorRef3DData *)self)->m_spData3D_m_pObject;
        if (v3 != (int64_t *)0x0) {
            *(uint64_t *)&((fields::ExtraEditorRef3DData *)self)->m_spData3D_m_pObject = 0;
            v1 = v3 + 1;
            decref_15(v1, v3);
        }
    }
    v2 = *(int64_t *)&((fields::ExtraEditorRef3DData *)self)->m_spDataBound_m_pObject;
    if (v2 != 0) {
        v3 = *(int64_t **)(v2 + 0x28);
        if (v3 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
        }
        v3 = *(int64_t * *)&((fields::ExtraEditorRef3DData *)self)->m_spDataBound_m_pObject;
        if (v3 != (int64_t *)0x0) {
            *(uint64_t *)&((fields::ExtraEditorRef3DData *)self)->m_spDataBound_m_pObject = 0;
            v1 = v3 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
                (*(void (**)(int64_t *))(*v3 + 8))(v3);
            }
        }
    }
    v3 = *(int64_t * *)&((fields::ExtraEditorRef3DData *)self)->m_spDataBound_m_pObject;
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    v3 = *(int64_t * *)&((fields::ExtraEditorRef3DData *)self)->m_spData3D_m_pObject;
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    *(uint8_t ***)self = (uint8_t **)(&BSExtraData_vftable);
    return;
}
}   // namespace ns_ExtraEditorRef3DData_dtor

// @f4 0x1400bd080  shared/extradata/ExtraDataObjects.cpp:3030
extern "C" const uint8_t ExtraEditorRefMoveData_vftable;

// src: vtable identifies ExtraEditorRefMoveData.
void* InitializeExtraEditorRefMoveData(void* storage, const void* reference)
{
    uint8_t* data = static_cast<uint8_t*>(storage);
    data[0x12] = 0x4B;
    *reinterpret_cast<uint64_t*>(data + 0x08) = 0;
    *reinterpret_cast<uint16_t*>(data + 0x10) = 0;
    *reinterpret_cast<const void**>(data) = &ExtraEditorRefMoveData_vftable;

    if (reference) {
        const uint8_t* source = static_cast<const uint8_t*>(reference);
        uint32_t* angles = reinterpret_cast<uint32_t*>(data + 0x18);
        const uint32_t* sourceAngles = reinterpret_cast<const uint32_t*>(source + 0xC0);
        angles[0] = sourceAngles[0];
        angles[1] = sourceAngles[1];
        angles[2] = sourceAngles[2];

        uint32_t* position = reinterpret_cast<uint32_t*>(data + 0x24);
        const uint32_t* sourcePosition = reinterpret_cast<const uint32_t*>(source + 0xD0);
        position[0] = sourcePosition[0];
        position[1] = sourcePosition[1];
        position[2] = sourcePosition[2];

        uint32_t* savedPosition = reinterpret_cast<uint32_t*>(data + 0x30);
        savedPosition[0] = position[0];
        savedPosition[1] = position[1];
        savedPosition[2] = position[2];
    }

    return storage;
}

// @f4 0x1400bd100  shared/extradata/ExtraDataObjects.cpp:3040
namespace ns_ExtraHasNoRumors_ctor {
class ExtraHasNoRumors  // src: RTTI ??_7ExtraHasNoRumors@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraHasNoRumors() {}
    ExtraHasNoRumors() {}
};

ExtraHasNoRumors* ExtraHasNoRumors_ctor(ExtraHasNoRumors* self, bool abVal)
{
    self->type = 0x4d;
    self->unk18 = abVal;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraHasNoRumors::ExtraHasNoRumors();
    return self;
}
}   // namespace ns_ExtraHasNoRumors_ctor

// @f4 0x1400bd130  shared/extradata/ExtraDataObjects.cpp:3046
namespace ns_ExtraSound_ctor {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (CommonLibF4 BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;     // 00
    bool assumeSuccess;   // 04
    int8_t state;         // 05
};

// src: RTTI
class ExtraSound : public BSExtraData
{
public:
    ExtraSound(BSSoundHandle handle);
    virtual ~ExtraSound();

    BSSoundHandle handle;   // 18
};

ExtraSound::ExtraSound(BSSoundHandle apSound) : BSExtraData(0x4e)
{
    this->handle = apSound;
}
}   // namespace ns_ExtraSound_ctor

// @f4 0x1400bd170  shared/extradata/ExtraDataObjects.cpp:3050
namespace ns_ExtraSound_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraSound_dtor

// @f4 0x1400bd190  shared/extradata/ExtraDataObjects.cpp:3057
struct SaveBuffer;

extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t requiredCapacity);
void BGSSaveGameBuffer_SaveDataEndian(SaveBuffer* buffer, const void* data, uint32_t size,
                   uint32_t elementSize, uint32_t flags);
}

// src: reasoned name
void SaveFloatAndField(const void* object, SaveBuffer* buffer)
{
    const uint8_t* fields = static_cast<const uint8_t*>(object);
    uint8_t* storage = reinterpret_cast<uint8_t*>(buffer);
    uint32_t& offset = *reinterpret_cast<uint32_t*>(storage + 0x14);
    const uint32_t end = offset + 4;
    const float value = *reinterpret_cast<const float*>(fields + 0x24);

    if (end > *reinterpret_cast<const uint32_t*>(storage + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);

    uint8_t* data = *reinterpret_cast<uint8_t**>(storage + 0x08);
    *reinterpret_cast<float*>(data + offset) = value;
    offset = end;
    BGSSaveGameBuffer_SaveDataEndian(buffer, fields + 0x28, 4, 4, 0);
}

// @f4 0x1400bd210  shared/extradata/ExtraDataObjects.cpp:3065
namespace ns_ExtraCreatureAwakeSound_LoadGame {
class BGSLoadFormBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t alignment);

struct ExtraCreatureAwakeSound
{
    void ExtraCreatureAwakeSound_LoadGame(BGSLoadFormBuffer* stream);

    char pad0[0x24];
    uint32_t Data_fVolume;     // 0x24
    uint32_t Data_eState;    // 0x28
};

void ExtraCreatureAwakeSound::ExtraCreatureAwakeSound_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &Data_fVolume, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &Data_eState, 4, 4);
}
}   // namespace ns_ExtraCreatureAwakeSound_LoadGame

// @f4 0x1400bd260  shared/extradata/ExtraDataObjects.cpp:3075
extern "C" float real_3a83126f;

// src: reasoned name from the float tolerance and value comparison.
bool DifferInFloatOrValue(const void* left, const void* right)
{
    const uint8_t* lhs = static_cast<const uint8_t*>(left);
    const uint8_t* rhs = static_cast<const uint8_t*>(right);
    const float rightValue = *reinterpret_cast<const float*>(rhs + 0x24);
    const float leftValue = *reinterpret_cast<const float*>(lhs + 0x24);

    const bool withinTolerance = leftValue > rightValue
        ? !(leftValue - rightValue >= real_3a83126f)
        : !(rightValue - leftValue >= real_3a83126f);

    if (withinTolerance &&
        *reinterpret_cast<const uint32_t*>(lhs + 0x28) ==
        *reinterpret_cast<const uint32_t*>(rhs + 0x28))
        return false;

    return true;
}

// @f4 0x1400bd2b0  shared/extradata/ExtraDataObjects.cpp:3083
namespace ns_ExtraCreatureMovementSound_ctor {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (CommonLibF4 BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;     // 00
    bool assumeSuccess;   // 04
    int8_t state;         // 05
};

// src: RTTI
class ExtraCreatureMovementSound : public BSExtraData
{
public:
    ExtraCreatureMovementSound(BSSoundHandle handle);
    virtual ~ExtraCreatureMovementSound();

    BSSoundHandle handle;   // 18
};

ExtraCreatureMovementSound::ExtraCreatureMovementSound(BSSoundHandle apSound) : BSExtraData(0x86)
{
    this->handle = apSound;
}
}   // namespace ns_ExtraCreatureMovementSound_ctor

// @f4 0x1400bd2f0  shared/extradata/ExtraDataObjects.cpp:3088
namespace ns_ExtraActivateLoopSound_ctor {
class __declspec(novtable) BSExtraData  // src: RTTI
{
public:
	BSExtraData(uint8_t a_type) : next(0), unk10(0), type(a_type) {}

	virtual void Unk00();

	BSExtraData* next;   // 08
	uint16_t     unk10;  // 10
	uint8_t      type;   // 12
};

struct BSSoundHandle
{
	BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

	uint32_t soundID;  // 00
	bool     assumeSuccess;  // 04
	uint8_t  state;          // 05
	uint16_t pad06;    // 06
};

// src: RTTI (ExtraActivateLoopSound) - constructor
class ExtraActivateLoopSound : public BSExtraData
{
public:
	ExtraActivateLoopSound(BSSoundHandle a_handle);

	virtual void Unk00();

	BSSoundHandle handle;  // 18
};

ExtraActivateLoopSound::ExtraActivateLoopSound(BSSoundHandle apSound) :
	BSExtraData(0x83)
{
	handle = apSound;
}
}   // namespace ns_ExtraActivateLoopSound_ctor

// @f4 0x1400bd330  shared/extradata/ExtraDataObjects.cpp:3092
namespace ns_ExtraActivateLoopSound_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraActivateLoopSound_dtor

// @f4 0x1400bd350  shared/extradata/ExtraDataObjects.cpp:3100
namespace ns_ExtraCanTalkToPlayer_ctor_ExtraDataObjects {
class ExtraCanTalkToPlayer  // src: RTTI ??_7ExtraCanTalkToPlayer@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraCanTalkToPlayer() {}
    ExtraCanTalkToPlayer() {}
};

ExtraCanTalkToPlayer* ExtraCanTalkToPlayer_ctor_ExtraDataObjects(ExtraCanTalkToPlayer* self)
{
    self->type = 0x54;
    self->unk18 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCanTalkToPlayer::ExtraCanTalkToPlayer();
    return self;
}
}   // namespace ns_ExtraCanTalkToPlayer_ctor_ExtraDataObjects

// @f4 0x1400bd380  shared/extradata/ExtraDataObjects.cpp:3105
namespace ns_ExtraCanTalkToPlayer_ctor_bool {
class ExtraCanTalkToPlayer  // src: RTTI ??_7ExtraCanTalkToPlayer@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraCanTalkToPlayer() {}
    ExtraCanTalkToPlayer() {}
};

ExtraCanTalkToPlayer* ExtraCanTalkToPlayer_ctor_bool(ExtraCanTalkToPlayer* self, bool abTalk)
{
    self->type = 0x54;
    self->unk18 = abTalk;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCanTalkToPlayer::ExtraCanTalkToPlayer();
    return self;
}
}   // namespace ns_ExtraCanTalkToPlayer_ctor_bool

// @f4 0x1400bd3d0  shared/extradata/ExtraDataObjects.cpp:3119
namespace ns_ExtraFactionChanges_ctor_ExtraDataObjects {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

class ExtraDataBase
{
public:
    explicit ExtraDataBase(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase();

    ExtraDataBase* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};

class Array : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_ {};

class ExtraFactionChanges : public ExtraDataBase
{
public:
    ExtraFactionChanges();
    virtual ~ExtraFactionChanges();

    uint8_t flag18;                                     // 0x18
    Array entries;
    uint64_t field38;                                   // 0x38
};

ExtraFactionChanges::ExtraFactionChanges() : ExtraDataBase(0x5b), flag18(0), field38(0)
{
}
}   // namespace ns_ExtraFactionChanges_ctor_ExtraDataObjects

// @f4 0x1400bd430  shared/extradata/ExtraDataObjects.cpp:3123
namespace ns_ExtraFactionChanges_ctor_ExtraDataObjects_2 {
struct ExtraFactionChanges;
struct Arg1;

struct Member20_Object
{
	char data[0x18];
};

struct ExtraFactionChanges
{
	void** pVtable;
	unsigned __int64 pNext;
	unsigned short usFlags;
	unsigned char cEtype;
	char pad13[0x5];
	unsigned char bRemoveCrimeFaction;
	char pad19[0x7];
	Member20_Object FactionChangesA;
	unsigned __int64 pCrimeFaction;
};

struct Member20_Arg1
{
	char data[0x18];
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
	char pad19[0x7];
	Member20_Arg1 k20;
	unsigned __int64 u38;
};

extern void* ExtraFactionChanges_vftable[];
void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects(void*, void*);

ExtraFactionChanges* ExtraFactionChanges_ctor_ExtraDataObjects_2(ExtraFactionChanges* apThis, Arg1* arOther)
{
	apThis->cEtype = 0x5b;
	apThis->pNext = 0;
	apThis->usFlags = 0;
	apThis->pVtable = ExtraFactionChanges_vftable;
	apThis->bRemoveCrimeFaction = (unsigned char)arOther->u18;
	BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects(&apThis->FactionChangesA, &arOther->k20);
	apThis->pCrimeFaction = arOther->u38;
	return apThis;
}
}   // namespace ns_ExtraFactionChanges_ctor_ExtraDataObjects_2

// @f4 0x1400bd4f0  shared/extradata/ExtraDataObjects.cpp:3131


class TESFaction;
extern __declspec(thread) unsigned int etMemContextS;
void ExtraFactionChanges_AddToFaction(void* heap, void* block, unsigned int flags) throw();
struct ContextScope {
    ContextScope(unsigned int context) : saved(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = saved; }
    unsigned int saved;
};
void ExtraFactionChanges::ExpelFromFaction(TESFaction* block)
{
    ContextScope scope(0x5e);
    if (block)
        ExtraFactionChanges_AddToFaction(this, block, -1);
}


// @f4 0x1400bd5e0  shared/extradata/ExtraDataObjects.cpp:3141
namespace ns_ExtraFactionChanges_SetFactionRank {
class TESFaction;
struct Entry
{
    const void* key;
    bool enabled;
    uint32_t metadata;
};

struct ExtraFactionChanges
{
    char listState[0x20];
    Entry* FactionChangesA_pBuffer;
    uint32_t FactionChangesA_iAllocSize;
    uint32_t allocatorFlags;
    uint32_t FactionChangesA_iSize;

    bool ExtraFactionChanges_SetFactionRank(TESFaction* key, bool enabled);
};

bool ExtraFactionChanges::ExtraFactionChanges_SetFactionRank(TESFaction* apFaction, bool aiRank)
{
    uint32_t size = FactionChangesA_iSize;
    Entry* end = 0;
    Entry* current = end;
    if (size)
    {
        current = FactionChangesA_pBuffer;
        end = current + size;
    }
    bool found = false;
    for (; current != end; ++current)
    {
        found = current->key == apFaction;
        if (found)
        {
            current->enabled = aiRank;
            break;
        }
    }
    return found;
}
}   // namespace ns_ExtraFactionChanges_SetFactionRank

// @f4 0x1400bd630  shared/extradata/ExtraDataObjects.cpp:3171
namespace ns_ExtraFactionChanges_GetIsInFaction {
// Finds an entry with the given key in the object's entry range.
// src: PDB 1.10.155

struct Entry
{
    unsigned long long key; // +0x00
    unsigned long long pad; // +0x08
};

struct ExtraFactionChanges
{
    unsigned char pad00[0x20]; // +0x00..+0x1f
    Entry* FactionChangesA_pBuffer;   // +0x20
    unsigned char pad28[8];     // +0x28..+0x2f
    unsigned int FactionChangesA_iSize;         // +0x30
    bool GetIsInFaction(unsigned long long key);
};

bool ExtraFactionChanges::GetIsInFaction(unsigned long long apFaction)
{
    unsigned int count = FactionChangesA_iSize;
    Entry* end = 0;
    Entry* p = end;

    if (count != 0)
    {
        p = FactionChangesA_pBuffer;
        end = p + count;
    }

    bool found = false;
    while (p != end)
    {
        found = (apFaction == p->key);
        if (found)
            break;
        ++p;
    }

    return found;
}
}   // namespace ns_ExtraFactionChanges_GetIsInFaction

// @f4 0x1400bd680  shared/extradata/ExtraDataObjects.cpp:3177
namespace ns_ExtraFactionChanges_GetIsExpelled {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};


struct FACTION_RANK
{
    TESFaction* pFaction;   // 00
    signed char cRank;      // 08
};


class ExtraFactionChanges : public BSExtraData
{
public:
    bool GetIsExpelled(const TESFaction* apFaction) const;
    bool bRemoveCrimeFaction;                    // 18
    BSTArray<FACTION_RANK> FactionChangesA;      // 20
    TESFaction* pCrimeFaction;                   // 38
};

// src: PC_PDB_2019 0x1400bd680
bool ExtraFactionChanges::GetIsExpelled(const TESFaction* apFaction) const
{
    FACTION_RANK* pIter = FactionChangesA.begin();
    FACTION_RANK* pEnd = FactionChangesA.end();
    bool bFound = false;
    for (; pIter != pEnd; ++pIter)
    {
        bFound = apFaction == pIter->pFaction;
        if (bFound)
            break;
    }
    return bFound && pIter->cRank == -1;
}
}   // namespace ns_ExtraFactionChanges_GetIsExpelled

// @f4 0x1400bd6e0  shared/extradata/ExtraDataObjects.cpp:3188
namespace ns_ExtraFactionChanges_GetFactionRank {
class TESFaction;
struct Element {
    void* key;          // +0x00
    int8_t value;       // +0x08
    uint8_t unk09[7];
};

struct ExtraFactionChanges {
    uint8_t unk00[0x20];
    Element* FactionChangesA_pBuffer;      // +0x20
    uint8_t unk28[0x08];
    uint32_t FactionChangesA_iSize;     // +0x30

    Element* begin() const { return FactionChangesA_iSize ? FactionChangesA_pBuffer : nullptr; }
    Element* end() const { return FactionChangesA_iSize ? FactionChangesA_pBuffer + FactionChangesA_iSize : nullptr; }
    bool GetFactionRank(const TESFaction* key, int* out) const;
};

// Looks up `key` and stores the element's value, or -1 when there is no such element.
bool ExtraFactionChanges::GetFactionRank(const TESFaction* apFaction, int* ariRank) const {
    *ariRank = -1;
    Element* end = nullptr;
    Element* it = nullptr;
    if (FactionChangesA_iSize) {
        it = FactionChangesA_pBuffer;
        end = FactionChangesA_pBuffer + FactionChangesA_iSize;
    }
    bool found = false;
    for (; it != end; ++it) {
        found = (apFaction == it->key);
        if (found) {
            *ariRank = it->value;
            break;
        }
    }
    return found;
}
}   // namespace ns_ExtraFactionChanges_GetFactionRank

// @f4 0x1400bd900  shared/extradata/ExtraDataObjects.cpp:3223
namespace ns_ExtraFactionChanges_AddFactionChanges {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFaction;

// A faction and the rank held in it.  src: PC_PDB_2019 0x1400bd900
struct FACTION_RANK {
    TESFaction* pFaction;
    int8_t cRank;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 0x1400bd900
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin() const
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown_Iterator<T>(last);
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};


// The faction changes of a reference.  src: PC_PDB_2019 0x1400bd900
class ExtraFactionChanges : public BSExtraData {
public:
    void AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arOther);

    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;
};

// src: PC_PDB_2019 0x1400bd900
void ExtraFactionChanges::AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arOther)
{
    for (auto& other : arOther) {
        bool bFound = false;
        for (auto& change : FactionChangesA) {
            bFound = change.pFaction == other.pFaction;
            if (bFound) {
                change.cRank = other.cRank;
            }
        }
        if (!bFound) {
            FactionChangesA.Add(other);
        }
    }
}
}   // namespace ns_ExtraFactionChanges_AddFactionChanges

// @f4 0x1400bda20  shared/extradata/ExtraDataObjects.cpp:3338
namespace ns_ExtraAmmo_CompareImpl {
bool ExtraAmmo_CompareImpl(const ExtraAmmo* apA, char* arCompare)
{
	return *reinterpret_cast<int*>(arCompare + 0x18) != apA->uiCount;
}
}   // namespace ns_ExtraAmmo_CompareImpl

// @f4 0x1400bda30  shared/extradata/ExtraDataObjects.cpp:3250
struct RADIO_DATA
{
    uint32_t fRadioStation;
    uint32_t fMinWeakSignalRange;
    uint32_t fMaxWeakSignalRange;
    uint8_t bIgnoreDistanceCheck;
    void Copy(RADIO_DATA* src);
};

void RADIO_DATA::Copy(RADIO_DATA* src)
{
    if (src)
    {
        fRadioStation = src->fRadioStation;
        fMinWeakSignalRange = src->fMinWeakSignalRange;
        fMaxWeakSignalRange = src->fMaxWeakSignalRange;
        bIgnoreDistanceCheck = src->bIgnoreDistanceCheck;
    }
}

// @f4 0x1400bda60  shared/extradata/ExtraDataObjects.cpp:3264
namespace ns_ExtraRadioData_CompareImpl {
struct A
{
    uint8_t unk00[0x18];
    uint64_t f18;
    uint64_t f20;
};

bool ExtraRadioData_CompareImpl(A* a, A* arCompare)
{
    uint64_t d = a->f18 - arCompare->f18;
    if (d == 0)
        d = a->f20 - arCompare->f20;
    return d != 0;
}
}   // namespace ns_ExtraRadioData_CompareImpl

// @f4 0x1400bda80  shared/extradata/ExtraDataObjects.cpp:3274
namespace ns_ExtraCombatStyle_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCombatStyle_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCombatStyle_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraCombatStyle_CompareImpl

// @f4 0x1400bdaa0  shared/extradata/ExtraDataObjects.cpp:3284
namespace ns_ExtraPrimitive_SaveGame {

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};


// the color saved with every primitive (real name unknown)
extern const NiColorA BGSPrimitive_Color;

// src: PC_PDB_2019 (BGSPrimitive)
class BGSPrimitive
{
public:
    // src: PC_PDB_2019 (BGSPrimitive::PRIMITIVE_TYPE)
    enum PRIMITIVE_TYPE
    {
    };

    virtual ~BGSPrimitive();

    // src: reasoned name
    PRIMITIVE_TYPE eType;   // 08
    // src: reasoned name
    NiPoint3 Radii;         // 0c
};


// src: PC_PDB_2019 (ExtraPrimitive)
class ExtraPrimitive : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BGSPrimitive* pPrimitive;   // 18
};

// src: PC_PDB_2019 0x1400bdaa0
void ExtraPrimitive::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    BGSPrimitive::PRIMITIVE_TYPE type = pPrimitive->eType;
    NiPoint3 radii = pPrimitive->Radii;
    NiColorA color = BGSPrimitive_Color;
    apSaveGameBuffer->SaveDataEndian(&type, 4, 4, 0);
    apSaveGameBuffer->Write(radii);
    apSaveGameBuffer->Write(color);
}
}   // namespace ns_ExtraPrimitive_SaveGame

// @f4 0x1400bdbb0  shared/extradata/ExtraDataObjects.cpp:3299
namespace ns_ExtraPrimitive_LoadGame {
struct BGSPrimitive {
    virtual void Destroy(uint32_t flags);
};

class BSExtraData;
struct ExtraPrimitive {
    void* field00;
    BSExtraData* pNext;
    void* field10;
    BGSPrimitive* pPrimitive;
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct Reader;
void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* output, uint32_t size, uint32_t alignment);
BGSPrimitive* BGSPrimitive_CreateAbstract(uint32_t type, Vector3* firstVector, NiColorA* secondVector);

void ExtraPrimitive_LoadGame(ExtraPrimitive* holder, Reader* apLoadGameBuffer)
{
    if (holder->pPrimitive) {
        holder->pPrimitive->Destroy(1);
    }
    holder->pPrimitive = 0;
    uint32_t type;
    Vector3 radii;
    NiColorA color = { 0, 0, 0, 0 };
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &type, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &radii, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &color, 16, 4);
    holder->pPrimitive = BGSPrimitive_CreateAbstract(type, &radii, &color);
}
}   // namespace ns_ExtraPrimitive_LoadGame

// @f4 0x1400bdc60  shared/extradata/ExtraDataObjects.cpp:3319
namespace ns_ExtraPrimitive_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraPrimitive_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraPrimitive_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraPrimitive_CompareImpl

// @f4 0x1400bdc80  shared/extradata/ExtraDataObjects.cpp:5103
namespace ns_ExtraPatrolRefData_dtor {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" char BSExtraData_vftable[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

extern "C" char ExtraPatrolRefData_vftable[];
extern "C" void ExtraPatrolRefData_Clear(void*);
struct ExtraPatrolRefData { void* vtbl; };
void* ExtraPatrolRefData_dtor(ExtraPatrolRefData* self)
{
    self->vtbl = ExtraPatrolRefData_vftable;
    ExtraPatrolRefData_Clear(self);
    self->vtbl = BSExtraData_vftable;
    return self->vtbl;
}
}   // namespace ns_ExtraPatrolRefData_dtor

// @f4 0x1400bdcb0  shared/extradata/ExtraDataObjects.cpp:5109
namespace ns_ExtraPatrolRefData_Clear {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" char BSExtraData_vftable[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

extern "C" void PatrolRefData_dtor(void*);
    struct ExtraPatrolRefData { char pad[0x18]; void* field18;
    void Clear();
};
void ExtraPatrolRefData::Clear()
{
    void* p = field18;
    if (p) {
        PatrolRefData_dtor(p);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
    field18 = nullptr;
}
}   // namespace ns_ExtraPatrolRefData_Clear

// @f4 0x1400bdd30  shared/extradata/ExtraDataObjects.cpp:5117
namespace ns_ExtraPatrolRefData_CompareImpl {
// Compares this patrol extra data with another: when both hold data, PatrolRefData_Compare compares them; when only one
// does, they differ; when neither does, true.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

bool PatrolRefData_Compare(const void* data, const void* otherData);


// src: RTTI (ExtraPatrolRefData); its field is named by its offset
class PatrolRefData;
class ExtraPatrolRefData : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    PatrolRefData* unknown018;   // 18
};

bool ExtraPatrolRefData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraPatrolRefData& other = static_cast<const ExtraPatrolRefData&>(arCompare);
    if (unknown018)
    {
        if (other.unknown018)
            return PatrolRefData_Compare(unknown018, other.unknown018);
        return true;
    }
    return other.unknown018 == NULL ? true : false;
}
}   // namespace ns_ExtraPatrolRefData_CompareImpl

// @f4 0x1400bdd60  shared/extradata/ExtraDataObjects.cpp:3403
struct PatrolSrc_dd60 {
    char pad[0x14];
    uint32_t field14;
};

class ExtraPatrolRefInUseData {
public:
    virtual ~ExtraPatrolRefInUseData();
    BSExtraData* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint32_t unk14;
    uint32_t field18;
};

ExtraPatrolRefInUseData* ExtraPatrolRefInUseData_ctor(ExtraPatrolRefInUseData* self, PatrolSrc_dd60* src)
{
    self->unk08 = nullptr;
    self->type12 = 0x84;
    self->ExtraPatrolRefInUseData::ExtraPatrolRefInUseData();
    self->unk10 = 0;
    if (src) {
        self->field18 = src->field14;
        return self;
    }
    self->field18 = 0;
    return self;
}

// @f4 0x1400bdda0  shared/extradata/ExtraDataObjects.cpp:3406
namespace ns_ExtraPatrolRefInUseData_GetCanBeUsedBy {
// Enumerations from the 1.10.155 symbols (not yet in a shared header).
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// TESForm::GetFormByNumericID (0x140152c90, static; not declared in shared TESForm.h).
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

// Actor::GetProcessLevel (0x140db8920; not bound in the shared symbol map).
PROCESS_TYPE Actor_GetProcessLevel(const Actor* apActor);

// TESObjectREFR's vtable slots beyond TESForm (shared TESObjectREFR.h does not emit a vtable), up to IsDead at slot 192 (+0x600).
class PatrolRefDeadView : public TESObjectREFR
{
public:
    virtual void UnkVFunc4A();
    virtual void UnkVFunc4B();
    virtual void UnkVFunc4C();
    virtual void UnkVFunc4D();
    virtual void UnkVFunc4E();
    virtual void UnkVFunc4F();
    virtual void UnkVFunc50();
    virtual void UnkVFunc51();
    virtual void UnkVFunc52();
    virtual void UnkVFunc53();
    virtual void UnkVFunc54();
    virtual void UnkVFunc55();
    virtual void UnkVFunc56();
    virtual void UnkVFunc57();
    virtual void UnkVFunc58();
    virtual void UnkVFunc59();
    virtual void UnkVFunc5A();
    virtual void UnkVFunc5B();
    virtual void UnkVFunc5C();
    virtual void UnkVFunc5D();
    virtual void UnkVFunc5E();
    virtual void UnkVFunc5F();
    virtual void UnkVFunc60();
    virtual void UnkVFunc61();
    virtual void UnkVFunc62();
    virtual void UnkVFunc63();
    virtual void UnkVFunc64();
    virtual void UnkVFunc65();
    virtual void UnkVFunc66();
    virtual void UnkVFunc67();
    virtual void UnkVFunc68();
    virtual void UnkVFunc69();
    virtual void UnkVFunc6A();
    virtual void UnkVFunc6B();
    virtual void UnkVFunc6C();
    virtual void UnkVFunc6D();
    virtual void UnkVFunc6E();
    virtual void UnkVFunc6F();
    virtual void UnkVFunc70();
    virtual void UnkVFunc71();
    virtual void UnkVFunc72();
    virtual void UnkVFunc73();
    virtual void UnkVFunc74();
    virtual void UnkVFunc75();
    virtual void UnkVFunc76();
    virtual void UnkVFunc77();
    virtual void UnkVFunc78();
    virtual void UnkVFunc79();
    virtual void UnkVFunc7A();
    virtual void UnkVFunc7B();
    virtual void UnkVFunc7C();
    virtual void UnkVFunc7D();
    virtual void UnkVFunc7E();
    virtual void UnkVFunc7F();
    virtual void UnkVFunc80();
    virtual void UnkVFunc81();
    virtual void UnkVFunc82();
    virtual void UnkVFunc83();
    virtual void UnkVFunc84();
    virtual void UnkVFunc85();
    virtual void UnkVFunc86();
    virtual void UnkVFunc87();
    virtual void UnkVFunc88();
    virtual void UnkVFunc89();
    virtual void UnkVFunc8A();
    virtual void UnkVFunc8B();
    virtual void UnkVFunc8C();
    virtual void UnkVFunc8D();
    virtual void UnkVFunc8E();
    virtual void UnkVFunc8F();
    virtual void UnkVFunc90();
    virtual void UnkVFunc91();
    virtual void UnkVFunc92();
    virtual void UnkVFunc93();
    virtual void UnkVFunc94();
    virtual void UnkVFunc95();
    virtual void UnkVFunc96();
    virtual void UnkVFunc97();
    virtual void UnkVFunc98();
    virtual void UnkVFunc99();
    virtual void UnkVFunc9A();
    virtual void UnkVFunc9B();
    virtual void UnkVFunc9C();
    virtual void UnkVFunc9D();
    virtual void UnkVFunc9E();
    virtual void UnkVFunc9F();
    virtual void UnkVFuncA0();
    virtual void UnkVFuncA1();
    virtual void UnkVFuncA2();
    virtual void UnkVFuncA3();
    virtual void UnkVFuncA4();
    virtual void UnkVFuncA5();
    virtual void UnkVFuncA6();
    virtual void UnkVFuncA7();
    virtual void UnkVFuncA8();
    virtual void UnkVFuncA9();
    virtual void UnkVFuncAA();
    virtual void UnkVFuncAB();
    virtual void UnkVFuncAC();
    virtual void UnkVFuncAD();
    virtual void UnkVFuncAE();
    virtual void UnkVFuncAF();
    virtual void UnkVFuncB0();
    virtual void UnkVFuncB1();
    virtual void UnkVFuncB2();
    virtual void UnkVFuncB3();
    virtual void UnkVFuncB4();
    virtual void UnkVFuncB5();
    virtual void UnkVFuncB6();
    virtual void UnkVFuncB7();
    virtual void UnkVFuncB8();
    virtual void UnkVFuncB9();
    virtual void UnkVFuncBA();
    virtual void UnkVFuncBB();
    virtual void UnkVFuncBC();
    virtual void UnkVFuncBD();
    virtual void UnkVFuncBE();
    virtual void UnkVFuncBF();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
};

static inline bool IsFormDisabled(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 11) & 1) != 0;
}

static inline bool IsFormDeleted(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 5) & 1) != 0;
}

static inline Actor* CastToActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

class ExtraPatrolRefInUseData : public BSExtraData
{
public:
    bool GetCanBeUsedBy(const TESObjectREFR* apPotentialUser);

    unsigned int User;   // 0x18: form ID of the reference currently holding the patrol data
};

// src: PC_PDB_2019 0x1400bdda0
// Returns true if apPotentialUser already holds this patrol data, or if the recorded user is no longer a valid
// high-process active actor (in which case User is cleared to 0).
bool ExtraPatrolRefInUseData::GetCanBeUsedBy(const TESObjectREFR* apPotentialUser)
{
    bool bResult = false;
    if (apPotentialUser && apPotentialUser->GetFormID() == User)
    {
        bResult = true;
    }
    else
    {
        TESForm* pForm = TESForm_GetFormByNumericID(User);
        TESObjectREFR* pRef = pForm ? pForm->IsReference() : 0;
        // Q14: manual ref-counting avoids emitting an EH frame under /EHsc (the original unit was built without /EHsc).
        if (pRef)
        {
            pRef->IncRefCount();
        }

        // Q14: splitting the release conditions into three else-if arms causes the constant-zero CSE live range to
        // occupy rsi during register allocation before rematerialization, placing `this` in rbp as in the binary.
        if (!pRef || static_cast<PatrolRefDeadView*>(pRef)->IsDead(false) || IsFormDisabled(pRef) || IsFormDeleted(pRef))
        {
            User = 0;
            bResult = true;
        }
        else if (!CastToActor(pRef))
        {
            User = 0;
            bResult = true;
        }
        else if (CastToActor(pRef)->nLifeState == ACTOR_LIFE_STATE_RESTRAINED
            || CastToActor(pRef)->nLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS
            || Actor_GetProcessLevel(CastToActor(pRef)) != PROCESS_TYPE_HIGH)
        {
            User = 0;
            bResult = true;
        }

        if (pRef)
        {
            pRef->DecRefCount();
        }
    }
    return bResult;
}
}   // namespace ns_ExtraPatrolRefInUseData_GetCanBeUsedBy

// @f4 0x1400bdea0  shared/extradata/ExtraDataObjects.cpp:3452
bool ExtraPatrolRefInUseData_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400bdeb0  shared/extradata/ExtraDataObjects.cpp:3459
struct ExtraOcclusionPlaneRefData {
    uint8_t unknown_00[0x18];
    const uint32_t* values;
};

bool ExtraOcclusionPlaneRefData_CompareImpl(const ExtraOcclusionPlaneRefData* self, const ExtraOcclusionPlaneRefData* other)
{
    if (!self->values && !other->values)
        return false;
    if (!self->values || !other->values)
        return true;

    const uint32_t* lhs = self->values;
    const uint32_t* rhs = other->values;
    for (int64_t i = 0; i < 4; ++i) {
        if (lhs[i] != rhs[i])
            return true;
    }
    return false;
}

// @f4 0x1400bdf00  shared/extradata/ExtraDataObjects.cpp:3480

struct PortalLinkedRefData
{
    uint32_t refs[2];
};

// src: PC_PDB_2019 0x1400bdf00
class ExtraPortalRefData : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    PortalLinkedRefData* pData;     // 0x18
};

bool ExtraPortalRefData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraPortalRefData& other = static_cast<const ExtraPortalRefData&>(arCompare);
    bool differ = false;
    if (!pData && !other.pData)
        return differ;
    if (!pData || !other.pData)
        return true;
    for (int i = 0; i < 2; ++i)
    {
        if (pData->refs[i] != other.pData->refs[i])
            return true;
    }
    return differ;
}

// @f4 0x1400bdf50  shared/extradata/ExtraDataObjects.cpp:4066
namespace ns_ExtraRoomRefData_ctor_ExtraDataObjects {
class BSExtraData;
class ExtraRoomRefData {
public:
    virtual ~ExtraRoomRefData();
    BSExtraData* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint64_t field18;
};

ExtraRoomRefData* ExtraRoomRefData_ctor_ExtraDataObjects(ExtraRoomRefData* self)
{
    self->unk08 = nullptr;
    self->type12 = 0x77;
    self->ExtraRoomRefData::ExtraRoomRefData();
    self->unk10 = 0;
    self->field18 = 0;
    return self;
}
}   // namespace ns_ExtraRoomRefData_ctor_ExtraDataObjects

// @f4 0x1400bdf80  shared/extradata/ExtraDataObjects.cpp:4072
namespace ns_ExtraRoomRefData_ctor_RoomRefData {
class BSExtraData;
class ExtraRoomRefData {
public:
    virtual ~ExtraRoomRefData();
    BSExtraData* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint64_t field18;
};

ExtraRoomRefData* ExtraRoomRefData_ctor_RoomRefData(ExtraRoomRefData* self, uint64_t apData)
{
    self->type12 = 0x77;
    self->field18 = apData;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraRoomRefData::ExtraRoomRefData();
    return self;
}
}   // namespace ns_ExtraRoomRefData_ctor_RoomRefData

// @f4 0x1400bdfb0  shared/extradata/ExtraDataObjects.cpp:4075

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class RoomRefData
{
public:
    BSSimpleList<ObjectRefHandle> PortalList;
    BSSimpleList<ObjectRefHandle> RoomList;
    unsigned char cMaster;
    BGSLightingTemplate* pLightingTemplate;
    TESImageSpace* pImageSpace;
};

class ExtraRoomRefData : public BSExtraData
{
public:
    RoomRefData* pData;

private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// src: PC_PDB_2019 0x1400bdfb0
bool ExtraRoomRefData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraRoomRefData& kOther = static_cast<const ExtraRoomRefData&>(arCompare);
    bool bDifferent = false;

    if (pData || kOther.pData)
    {
        if (!pData || !kOther.pData)
            bDifferent = true;

        if (!bDifferent)
        {
            // Q14: bitwise xor matches the original's byte xor instruction on cMaster
            if (kOther.pData->cMaster ^ pData->cMaster)
                bDifferent = true;
        }

        if (!bDifferent)
        {
            const BSSimpleList<ObjectRefHandle>* pThisNode = &pData->RoomList;
            const BSSimpleList<ObjectRefHandle>* pOtherNode = &kOther.pData->RoomList;

            if ((pThisNode == nullptr) != (pOtherNode == nullptr))
                bDifferent = true;

            if (!bDifferent)
            {
                while (!bDifferent)
                {
                    if (!pThisNode || !pOtherNode)
                        break;
                    if (!(pThisNode->m_item == pOtherNode->m_item))
                        bDifferent = true;
                    pOtherNode = pOtherNode->m_pkNext;
                    pThisNode = pThisNode->m_pkNext;
                }
            }
        }

        if (!bDifferent)
        {
            if (pData->pLightingTemplate != kOther.pData->pLightingTemplate)
                bDifferent = true;
        }

        if (!bDifferent)
        {
            if (pData->pImageSpace != kOther.pData->pImageSpace)
                bDifferent = true;
        }
    }

    return bDifferent;
}

// @f4 0x1400be080  shared/extradata/ExtraDataObjects.cpp:665
namespace ns_ExtraPackageData_dtor {
extern "C" {
extern const uintptr_t ExtraPackageData_vftable[];
extern const uintptr_t BSExtraData_vftable[];
}

// src: reasoned name from ExtraPackageData and BSExtraData vtables
void DestroyExtraPackageData(void* self)
{
    const uintptr_t** vtable = static_cast<const uintptr_t**>(self);
    *vtable = ExtraPackageData_vftable;

    void* packageData = *reinterpret_cast<void**>(static_cast<unsigned char*>(self) + 0x18);
    if (packageData) {
        typedef void* (*DeletingDestructor)(void*, uint32_t);
        DeletingDestructor destroy = (*static_cast<DeletingDestructor**>(packageData))[0];
        destroy(packageData, 1);
    }

    *vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraPackageData_dtor

// @f4 0x1400be0c0  shared/extradata/ExtraDataObjects.cpp:672
namespace ns_ExtraCollisionData_CompareImpl {
struct Object
{
    uint8_t unknown000[0x18];
    uint32_t* unknown018;
};

bool ExtraCollisionData_CompareImpl(const Object* left, const Object* arCompare)
{
    if (left->unknown018 == nullptr && arCompare->unknown018 == nullptr)
        return false;
    if (left->unknown018 == nullptr || arCompare->unknown018 == nullptr)
        return true;
    if (*left->unknown018 != *arCompare->unknown018)
        return true;
    return false;
}
}   // namespace ns_ExtraCollisionData_CompareImpl

// @f4 0x1400be3b0  shared/extradata/ExtraDataObjects.cpp:760
namespace ns_ExtraGuardedRefData_IsEmpty {
struct ExtraGuardedRefData {
    char m_pad_0x0[0x28];
    int Guards_iSize;
    bool IsEmpty();
};

bool ExtraGuardedRefData::IsEmpty() { return Guards_iSize == 0; }
}   // namespace ns_ExtraGuardedRefData_IsEmpty

// @f4 0x1400be3c0  shared/extradata/ExtraDataObjects.cpp:768
namespace ns_ExtraGuardedRefData_NotifyGuardsAboutActivation {
struct TESObjectREFR;
struct UpdateContext;

struct FormVTable
{
    void* inheritedMethods[51];
    TESObjectREFR* (*AsReference)(TESObjectREFR* form);
};

class TESFileArray;
struct TESObjectREFR
{
    const FormVTable* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct Actor : TESObjectREFR
{
    uint64_t referenceState[92];
    ActorState* state;
};

struct PendingActorUpdate
{
    uint32_t formId;
    uint64_t timestamp;
    bool forceUpdate;
};

struct PendingActorUpdateStorage
{
    void* allocator;
    PendingActorUpdate* entries;
    uint32_t capacity;
};

class BSExtraData;
struct ExtraGuardedRefData
{
    void* vtable;
    BSExtraData* pNext;
    PendingActorUpdateStorage storage;
    uint32_t Guards_iSize;
    void NotifyGuardsAboutActivation(UpdateContext* context, TESObjectREFR* target) const;
};

extern uint64_t appTimer_uiLastTime;

TESObjectREFR* TESForm_GetFormByNumericID(uint32_t formId);
void AIProcess_NotifyGuardAboutActivation(ActorState* state, Actor* actor, TESObjectREFR* target, UpdateContext* context, bool forceUpdate);

void ExtraGuardedRefData::NotifyGuardsAboutActivation(UpdateContext* apObject, TESObjectREFR* apActionRef) const
{
    for (uint32_t index = 0; index < Guards_iSize; ++index)
    {
        const PendingActorUpdate& update = storage.entries[index];
        if (update.timestamp - appTimer_uiLastTime < 500 || update.forceUpdate)
        {
            TESObjectREFR* form = TESForm_GetFormByNumericID(update.formId);
            if (form)
            {
                TESObjectREFR* reference = form->vtable->AsReference(form);
                if (reference)
                {
                    const uint8_t actorFormType = 0x41;
                    Actor* actor = reference->cFormType == actorFormType ? static_cast<Actor*>(reference) : 0;
                    if (actor && actor->state)
                    {
                        AIProcess_NotifyGuardAboutActivation(actor->state, actor, apActionRef, apObject, update.forceUpdate);
                    }
                }
            }
        }
    }
}
}   // namespace ns_ExtraGuardedRefData_NotifyGuardsAboutActivation

// @f4 0x1400be490  shared/extradata/ExtraDataObjects.cpp:807
namespace ns_ExtraGuardedRefData_GuardInfo_LoadGame {
struct SaveReader;
void BGSLoadGameBuffer_LoadFormID(SaveReader* reader, uint32_t* formId);
void BGSLoadGameBuffer_LoadDataEndian(SaveReader* reader, void* destination, uint32_t bytes, uint32_t fieldSize);

struct GuardInfo
{
    uint32_t GuardFormID;
    uint64_t value;
    uint8_t flags;

    void ExtraGuardedRefData_GuardInfo_LoadGame(SaveReader* reader);
};

void GuardInfo::ExtraGuardedRefData_GuardInfo_LoadGame(SaveReader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &GuardFormID);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value, sizeof(value), sizeof(value));
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &flags, sizeof(flags), sizeof(flags));
}
}   // namespace ns_ExtraGuardedRefData_GuardInfo_LoadGame

// @f4 0x1400be4f0  shared/extradata/ExtraDataObjects.cpp:816
namespace ns_ExtraGuardedRefData_GuardInfo_SaveGame {
struct BGSSaveFormBuffer;

void BGSSaveGameBuffer_SaveFormID(BGSSaveFormBuffer* buffer, uint32_t formId, uint32_t options);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t required);

struct BGSSaveFormBuffer
{
    void* dispatch;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    template <class T>
    void Write(T value)
    {
        const uint32_t newLength = iBufferPosition + sizeof(value);
        if (newLength > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newLength);
        memcpy(Buffer + iBufferPosition, &value, sizeof(value));
        iBufferPosition = newLength;
    }
};

struct GuardInfo
{
    uint32_t GuardFormID;
    uint64_t iGuardActiveTimeStamp;
    uint8_t bOldStyleGuardPackage;
    void SaveGame(BGSSaveFormBuffer* buffer) const;
};

void GuardInfo::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, GuardFormID, 0);
    apSaveGameBuffer->Write(iGuardActiveTimeStamp);
    apSaveGameBuffer->Write(bOldStyleGuardPackage);
}
}   // namespace ns_ExtraGuardedRefData_GuardInfo_SaveGame

// @f4 0x1400be580  shared/extradata/ExtraDataObjects.cpp:828
bool ExtraGuardedRefData_FindGuardByFormIDFunc(const unsigned int* left, const unsigned int& right)
{
    return *left == right;
}

// @f4 0x1400be590  shared/extradata/ExtraDataObjects.cpp:699
namespace ns_ExtraGuardedRefData_CompareImpl {
// src: PC_PDB_2019 0x1400be590

// One guard of a guarded reference: the form it names, the form it resolves to
// and the guard's flags.
struct GuardInfo
{
    uint32_t uiFormID;   // 0x00
    void*    pForm;      // 0x08
    uint8_t  ucFlags;    // 0x10
};

// The engine's dynamic array: the heap block and its capacity come from the
// allocator, the element count follows them.
template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    uint32_t size;       // 0x10

    T*       GetData()       { return static_cast<T*>(data); }
    const T* GetData() const { return static_cast<const T*>(data); }
};


// The guards of a reference.
class ExtraGuardedRefData : public BSExtraData
{
public:
    virtual bool CompareImpl(BSExtraData const& arCompare) const;

    BSTArray<GuardInfo> Guards;   // 0x18
};

// True when this extra data differs from arCompare: both have to hold the same
// number of guards and every guard here has to appear in arCompare.
bool ExtraGuardedRefData::CompareImpl(BSExtraData const& arCompare) const
{
    const ExtraGuardedRefData& compare = static_cast<const ExtraGuardedRefData&>(arCompare);

    if (compare.Guards.size != Guards.size)
        return true;

    const uint32_t& compareCount = compare.Guards.size;

    for (uint32_t i = 0; i < Guards.size; i++)
    {
        const GuardInfo* guard = Guards.GetData() + i;
        int32_t found = -1;

        for (uint32_t j = 0; j < compareCount && found == -1; j++)
        {
            const GuardInfo* theirs = compare.Guards.GetData() + j;

            if (theirs->uiFormID == guard->uiFormID &&
                theirs->pForm == guard->pForm &&
                theirs->ucFlags == guard->ucFlags)
                found = static_cast<int32_t>(j);
        }

        if (found == -1)
            return true;
    }

    return false;
}
}   // namespace ns_ExtraGuardedRefData_CompareImpl

// @f4 0x1400be640  shared/extradata/ExtraDataObjects.cpp:3345
namespace ns_ExtraSayTopicInfoOnceADay_ctor_ExtraDataObjects {
struct ExtraSayTopicInfoOnceADay;
struct Result1;

struct ExtraSayTopicInfoOnceADay
{
	void** pVtable;
	unsigned __int64 pNext;
	unsigned short usFlags;
	unsigned char cEtype;
	char pad13[0x5];
	Result1* pListofSaidOnceTopicInfos;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* ExtraSayTopicInfoOnceADay_vftable[];
void MemoryManager_UpdateInitState(void*, void*);

ExtraSayTopicInfoOnceADay* ExtraSayTopicInfoOnceADay_ctor(ExtraSayTopicInfoOnceADay* apThis)
{
	apThis->cEtype = 0x6f;
	apThis->pVtable = ExtraSayTopicInfoOnceADay_vftable;
	apThis->pNext = 0;
	apThis->usFlags = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	apThis->pListofSaidOnceTopicInfos = r1;
	return apThis;
	}
	apThis->pListofSaidOnceTopicInfos = 0;
	return apThis;
}
}   // namespace ns_ExtraSayTopicInfoOnceADay_ctor_ExtraDataObjects

// @f4 0x1400be6d0  shared/extradata/ExtraDataObjects.cpp:3350
namespace ns_ExtraSayTopicInfoOnceADay_ctor_SayOnceTopicInfos {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* mgr, int* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct TopicNode {
    void* item;
    TopicNode* next;
};

struct ExtraDataBase {
    virtual void Vfunc0();
    void* link;
    uint16_t flags;
    uint8_t type;
};

struct ExtraSayTopicInfoOnceADay : ExtraDataBase {
    TopicNode* topics;
    ExtraSayTopicInfoOnceADay(void* topic);
    virtual void Vfunc0();
};

inline TopicNode* NewNode() {
    TopicNode* node = (TopicNode*)GetMemoryManager()->Allocate(sizeof(TopicNode), 0, false);
    if (node) {
        node->item = 0;
        node->next = 0;
        return node;
    }
    return 0;
}

ExtraSayTopicInfoOnceADay::ExtraSayTopicInfoOnceADay(void* apInfo) {
    link = 0;
    flags = 0;
    type = 0x6f;
    topics = NewNode();
    if (apInfo) {
        TopicNode* head = topics;
        if (head->item) {
            TopicNode* copy = (TopicNode*)GetMemoryManager()->Allocate(sizeof(TopicNode), 0, false);
            if (copy) {
                copy->item = head->item;
                copy->next = 0;
            } else {
                copy = 0;
            }
            copy->next = head->next;
            head->next = copy;
        }
        head->item = apInfo;
    }
}
}   // namespace ns_ExtraSayTopicInfoOnceADay_ctor_SayOnceTopicInfos

// @f4 0x1400be910  shared/extradata/ExtraDataObjects.cpp:3370
namespace ns_ExtraSayToTopicInfo_ctor_ExtraDataObjects {
// src: PC_PDB_2019 0x1400be910 (class layouts from the same build)
class TESTopic;
class DialogueItem;
class BGSDialogueBranch;
class BGSSoundOutput;
class BGSSoundCategory;
class NiControllerSequence;

class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

class BSSoundHandle
{
public:
    BSSoundHandle() : unk00(0xffffffff), unk04(false), unk05(0) {}

    uint32_t unk00;    // 00
    bool unk04;   // 04
    int8_t unk05;         // 05
};

struct RHandleType
{
    RHandleType() : unk00(0) {}

    void* unk00;   // 00
};

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo();

    TESTopic* pTopic;                          // 18
    DialogueItem* pItem;                       // 20
    BGSDialogueBranch* pExclusiveBranch;       // 28
    BSSoundHandle SoundHandle;                 // 30
    const BGSSoundOutput* pSoundOutput;        // 38
    const BGSSoundCategory* pCategory;         // 40
    float fVoiceTimer;                         // 48
    float fVoiceLengthTotal;                   // 4C
    bool bVoicePaused;                         // 50
    bool bVoiceDone;                           // 51
    unsigned int SoundID;                      // 54
    NiControllerSequence* pTalkingSequence;    // 58
    RHandleType hLipFile;                      // 60
};

ExtraSayToTopicInfo::ExtraSayToTopicInfo()
    : BSExtraData(0x71), pTopic(0), pItem(0), pExclusiveBranch(0), pSoundOutput(0), pCategory(0), fVoiceTimer(0.0f),
      fVoiceLengthTotal(0.0f), bVoicePaused(false), bVoiceDone(true), SoundID(0), pTalkingSequence(0)
{
}
}   // namespace ns_ExtraSayToTopicInfo_ctor_ExtraDataObjects

// @f4 0x1400be970  shared/extradata/ExtraDataObjects.cpp:3376
namespace ns_ExtraSayToTopicInfo_ctor_DialogueItem {
// src: PC_PDB_2019 0x1400be970 (class layouts from the same build)

class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

class BSSoundHandle
{
public:
    BSSoundHandle() : unk00(0xffffffff), unk04(false), unk05(0) {}

    uint32_t unk00;    // 00
    bool unk04;   // 04
    int8_t unk05;         // 05
};

struct RHandleType
{
    RHandleType() : unk00(0) {}

    void* unk00;   // 00
};

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo(DialogueItem* apItem, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory);

    TESTopic* pTopic;                          // 18
    DialogueItem* pItem;                       // 20
    BGSDialogueBranch* pExclusiveBranch;       // 28
    BSSoundHandle SoundHandle;                 // 30
    const BGSSoundOutput* pSoundOutput;        // 38
    const BGSSoundCategory* pCategory;         // 40
    float fVoiceTimer;                         // 48
    float fVoiceLengthTotal;                   // 4C
    bool bVoicePaused;                         // 50
    bool bVoiceDone;                           // 51
    unsigned int SoundID;                      // 54
    NiControllerSequence* pTalkingSequence;    // 58
    RHandleType hLipFile;                      // 60
};

ExtraSayToTopicInfo::ExtraSayToTopicInfo(DialogueItem* apItem, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory)
    : BSExtraData(0x71), pTopic(0), pItem(apItem), pExclusiveBranch(0), pSoundOutput(apOutput), pCategory(apCategory),
      fVoiceTimer(0.0f), fVoiceLengthTotal(0.0f), bVoicePaused(false), bVoiceDone(true), SoundID(0), pTalkingSequence(0)
{
}
}   // namespace ns_ExtraSayToTopicInfo_ctor_DialogueItem

// @f4 0x1400bea70  shared/extradata/ExtraDataObjects.cpp:3386
namespace ns_ExtraSayToTopicInfo_SetTopic {
class TESTopic;
struct ExtraSayToTopicInfo {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    void* pTopic;
    void SetTopic(TESTopic* value);
};

void ExtraSayToTopicInfo::SetTopic(TESTopic* apTopic) {
    pTopic = apTopic;
}
}   // namespace ns_ExtraSayToTopicInfo_SetTopic

// @f4 0x1400bea80  shared/extradata/ExtraDataObjects.cpp:3391
void ExtraSayToTopicInfo_SetVoiceDone(unsigned char* owner, unsigned char value)
{
    owner[0x51] = value;
}

// @f4 0x1400bea90  shared/extradata/ExtraDataObjects.cpp:3397
namespace ns_ExtraIgnoredBySandbox_ctor {
class BSExtraData;
class ExtraIgnoredBySandbox {
public:
    virtual ~ExtraIgnoredBySandbox();
    BSExtraData* unk08;
    uint16_t unk10;
    uint8_t type12;
};

ExtraIgnoredBySandbox* ExtraIgnoredBySandbox_ctor(ExtraIgnoredBySandbox* self)
{
    self->type12 = 0x7c;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraIgnoredBySandbox::ExtraIgnoredBySandbox();
    return self;
}
}   // namespace ns_ExtraIgnoredBySandbox_ctor

// @f4 0x1400beac0  shared/extradata/ExtraDataObjects.cpp:3498
namespace ns_ExtraFollowerSwimBreadcrumb_ctor {
struct ExtraFollowerSwimBreadcrumb;
void* ExtraFollowerSwimBreadcrumb_ctor(ExtraFollowerSwimBreadcrumb* owner)
{
    return owner;
}
}   // namespace ns_ExtraFollowerSwimBreadcrumb_ctor

// @f4 0x1400bead0  shared/extradata/ExtraDataObjects.cpp:3502
// Does nothing (an empty override or callback).
void ExtraFollowerSwimBreadcrumb_dtor()
{
}

// @f4 0x1400beae0  shared/extradata/ExtraDataObjects.cpp:3509
namespace ns_ExtraFollowerSwimBreadcrumbs_ctor {
// src: PC_PDB_2019 0x1400beae0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class ExtraFollowerSwimBreadcrumb;

class BSExtraData
{
public:
    BSExtraData() : unk08(0), unk10(0), unk12((uint8_t)0x87) {}
    virtual ~BSExtraData();

    uint64_t unk08;   // 08
    uint16_t unk10;   // 10
    uint8_t unk12;   // 12
    uint8_t pad13[0x5];
};

struct BREADCRUMB_STATE
{
    BREADCRUMB_STATE() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiPoint3_ZERO;

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    ExtraFollowerSwimBreadcrumbs();

    BREADCRUMB_STATE eLeaderState;   // 18 BREADCRUMB_STATE
    NiPoint3 LeaderLocation;   // 1C NiPoint3
    unsigned int LeaderNavMeshID;   // 28
    BSSimpleList<ExtraFollowerSwimBreadcrumb*> CrumbList;   // 30
};

ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs()
    : eLeaderState(), LeaderLocation(NiPoint3_ZERO), LeaderNavMeshID(0)
{
    CrumbList.m_item = 0;
    CrumbList.m_pkNext = 0;
}
}   // namespace ns_ExtraFollowerSwimBreadcrumbs_ctor

// @f4 0x1400beb40  shared/extradata/ExtraDataObjects.cpp:3514
namespace ns_ExtraFollowerSwimBreadcrumbs_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct SwimBreadcrumb;

// Singly linked list whose head node is stored inline (BSSimpleList).
struct BreadcrumbList
{
    SwimBreadcrumb* item;
    BreadcrumbList* next;  // 0x08
};

void BSSimpleList_ExtraFollowerSwimBreadcrumb_dtor(BreadcrumbList* list) throw();

// Base of every extra-data entry attached to a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;  // 0x08
    uint8_t pad10[0x20];
};

// Breadcrumb trail a follower leaves while swimming.
class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    __forceinline ~ExtraFollowerSwimBreadcrumbs()
    {
        for (BreadcrumbList* node = &breadcrumbs; node; node = node->next)
        {
            if (node->item)
                GameHeapFree(node->item);
        }
        BSSimpleList_ExtraFollowerSwimBreadcrumb_dtor(&breadcrumbs);
    }

    void ExtraFollowerSwimBreadcrumbs_dtor();

    BreadcrumbList breadcrumbs;  // 0x30
};

// Destructor: frees every breadcrumb, then the list nodes.
void ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs_dtor()
{
    this->ExtraFollowerSwimBreadcrumbs::~ExtraFollowerSwimBreadcrumbs();
}
}   // namespace ns_ExtraFollowerSwimBreadcrumbs_dtor

// @f4 0x1400bebe0  shared/extradata/ExtraDataObjects.cpp:3542
namespace ns_ExtraFollowerSwimBreadcrumbs_UpdateLeaderInfo {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

class MemoryManager
{
public:
    void* Allocate(size_t aSize, uint32_t auiAlignment, bool abAlignmentRequired) throw();
};

static __forceinline void* HeapAllocate(size_t aSize) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(aSize, 0, false);
}

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
};

enum BREADCRUMB_STATE
{
    BREADCRUMB_STATE_NONE = 0,
    BREADCRUMB_STATE_ONE = 1,
    BREADCRUMB_STATE_TWO = 2
};

struct ExtraFollowerSwimBreadcrumb
{
    NiPoint3 StartLocation;
    unsigned int StartNavMeshID;
    NiPoint3 EndLocation;
    unsigned int EndNavMeshID;
    bool bSwimming;
};


static __forceinline BSSimpleList<ExtraFollowerSwimBreadcrumb*>* MakeNode(BSSimpleList<ExtraFollowerSwimBreadcrumb*>* node, ExtraFollowerSwimBreadcrumb* item) throw()
{
    node->m_item = item;
    node->m_pkNext = 0;
    return node;
}

static __forceinline void AddTail(BSSimpleList<ExtraFollowerSwimBreadcrumb*>* apList, ExtraFollowerSwimBreadcrumb* apItem) throw()
{
    BSSimpleList<ExtraFollowerSwimBreadcrumb*>* last = apList;
    while (last->m_pkNext)
        last = last->m_pkNext;
    if (last->m_item) {
        BSSimpleList<ExtraFollowerSwimBreadcrumb*>* node = (BSSimpleList<ExtraFollowerSwimBreadcrumb*>*)HeapAllocate(sizeof(BSSimpleList<ExtraFollowerSwimBreadcrumb*>));
        last->m_pkNext = node ? MakeNode(node, apItem) : 0;
    } else {
        last->m_item = apItem;
    }
}

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    bool UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID);

    BREADCRUMB_STATE eLeaderState;                         // 0x18
    NiPoint3 LeaderLocation;                               // 0x1c
    unsigned int LeaderNavMeshID;                          // 0x28
    BSSimpleList<ExtraFollowerSwimBreadcrumb*> CrumbList;  // 0x30
};

// src: PC_PDB_2019 0x1400bebe0
bool ExtraFollowerSwimBreadcrumbs::UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID)
{
    ScopedMemoryContext scope(0x5e);
    if (aeLeaderState == BREADCRUMB_STATE_NONE)
        return false;
    bool bAdded = false;
    if (aeLeaderState != eLeaderState && eLeaderState != BREADCRUMB_STATE_NONE) {
        ExtraFollowerSwimBreadcrumb* pCrumb = (ExtraFollowerSwimBreadcrumb*)HeapAllocate(sizeof(ExtraFollowerSwimBreadcrumb));
        pCrumb->StartLocation = LeaderLocation;
        pCrumb->StartNavMeshID = LeaderNavMeshID;
        pCrumb->EndLocation = aLeaderLocation;
        pCrumb->EndNavMeshID = aLeaderNavMeshID;
        pCrumb->bSwimming = aeLeaderState == BREADCRUMB_STATE_TWO;
        AddTail(&CrumbList, pCrumb);
        bAdded = true;
    }
    LeaderLocation = aLeaderLocation;
    LeaderNavMeshID = aLeaderNavMeshID;
    eLeaderState = aeLeaderState;
    return bAdded;
}
}   // namespace ns_ExtraFollowerSwimBreadcrumbs_UpdateLeaderInfo

// @f4 0x1400bed90  shared/extradata/ExtraDataObjects.cpp:3525
namespace ns_ExtraFollowerSwimBreadcrumbs_GetFirstCrumb {
class ExtraFollowerSwimBreadcrumb;
struct ExtraFollowerSwimBreadcrumbs {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ExtraFollowerSwimBreadcrumb* CrumbList_m_item;
    const ExtraFollowerSwimBreadcrumb* GetFirstCrumb();
};

const ExtraFollowerSwimBreadcrumb* ExtraFollowerSwimBreadcrumbs::GetFirstCrumb() {
    return CrumbList_m_item;
}
}   // namespace ns_ExtraFollowerSwimBreadcrumbs_GetFirstCrumb

// @f4 0x1400befd0  shared/extradata/ExtraDataObjects.cpp:3802
namespace ns_BGSRefAliasInstanceData_SaveGame {
// src: PC_PDB_2019 0x1400befd0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, bases, layouts, the save helpers' layering)


// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (base)
class TESQuest : public TESForm
{
};

// src: PDB 1.10.155 (the virtual destructor, member, QID, the static uiInvalidAliasIDC; its value from the game's
// code; the size, 0x28)
class BGSBaseAlias
{
public:
    static const unsigned int uiInvalidAliasIDC = 0xFFFFFFFF;

    virtual ~BGSBaseAlias();

    unsigned int QID() const { return uiAliasID; }

private:
    uint8_t unknown008[0x10];
    unsigned int uiAliasID;
    uint8_t unknown01c[0xC];
};

// src: PDB 1.10.155 (base)
class BGSRefAlias : public BGSBaseAlias
{
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x18)
struct BGSRefAliasInstanceData
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    uint8_t unknown010[0x8];
};

// Saves the quest, then the alias's id, or the invalid id when there is no alias. The metadata argument is unused by
// these writes and the game's code shows no value for it: written 0.
void BGSRefAliasInstanceData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pQuest, 0);
    unsigned int iid = pAlias ? pAlias->QID() : BGSBaseAlias::uiInvalidAliasIDC;
    apSaveGameBuffer->SaveData(&iid, sizeof(iid), 0);
}
}   // namespace ns_BGSRefAliasInstanceData_SaveGame

// @f4 0x1400bf0a0  shared/extradata/ExtraDataObjects.cpp:3595
namespace ns_ExtraAliasInstanceArray_dtor {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct ExtraAliasInstanceArray {
    void* vftable;
    uint8_t pad8[0x10];
    PtrArr pAliasArrayA;
    uint8_t pad38[0x8];
};

extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraAliasInstanceArray_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(a);
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor((BSTArrayBase*)a);
    BSTArrayHeapAllocator_dtor(a);
}

void ExtraAliasInstanceArray_dtor(ExtraAliasInstanceArray* apThis)
{
    apThis->vftable = ExtraAliasInstanceArray_vftable;
    ClearArr(&apThis->pAliasArrayA);
    DestroyArr(&apThis->pAliasArrayA);
    apThis->vftable = BSExtraData_vftable;
}
}   // namespace ns_ExtraAliasInstanceArray_dtor

// @f4 0x1400bf2a0  shared/extradata/ExtraDataObjects.cpp:3631
namespace ns_ExtraAliasInstanceArray_RemoveAlias {
class BGSRefAlias;
extern __declspec(thread) uint32_t etMemContextS;


void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();  // lock for write
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock) throw();  // unlock for write

struct BSWriteLockerB0 {
    BSWriteLockerB0(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSWriteLockerB0()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
    BSReadWriteLock* lock;
};

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct ExtraAliasInstanceArray {
    char header[0x18];
    char items[0x18];
    BSReadWriteLock lock;
    void RemoveAlias(void* item);
};

void BSTArray_ConditionalRemove_BGSRefAliasInstanceData(void* items, void** item, uint32_t flags) throw();

// src: reasoned name (adds an item to the list under its write lock, in memory context 0x5e)
void ExtraAliasInstanceArray::RemoveAlias(void* apAlias)
{
    ScopedMemoryContext context(0x5e);
    BSWriteLockerB0 locker(&lock);
    void* entry = apAlias;
    BSTArray_ConditionalRemove_BGSRefAliasInstanceData(items, &entry, 0);
}
}   // namespace ns_ExtraAliasInstanceArray_RemoveAlias

// @f4 0x1400bf500  shared/extradata/ExtraDataObjects.cpp:3688
namespace ns_ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage {
class BGSBaseAlias;
class BGSListForm;
class TESPackage;
class Actor;

class TESNPC {
public:
    TESPackage* ComputePackage(Actor* apActor, BGSListForm* apPackageList);
};

class Actor {
public:
    TESNPC* GetNPC() const;
};


struct AutoReadLock {
    BSReadWriteLock* lock;
    void Enter(BSReadWriteLock* apLock) {
        lock = apLock;
        lock->LockForRead();
    }
    void Leave() {
        if (lock) {
            lock->UnlockRead();
        }
    }
};

class TESQuest;
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    BGSBaseAlias* pAlias;
    void* pExtra;
};

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

struct SpectatorOverrideData {
    void* unk00;
    BGSListForm* pPackageList;
};

struct SpectatorOverrideEntry {
    BGSBaseAlias* key;
    SpectatorOverrideData* value;
    SpectatorOverrideEntry* next;
};

struct SpectatorOverrideMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    SpectatorOverrideEntry* sentinel;
    uint64_t allocator;
    SpectatorOverrideEntry* entries;

    SpectatorOverrideEntry* FindEntry(BGSBaseAlias* key) const {
        if (!entries) {
            return 0;
        }
        uint32_t idx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3) & (capacity - 1);
        SpectatorOverrideEntry* entry = &entries[idx];
        if (!entry || !entry->next) {
            return 0;
        }
        SpectatorOverrideEntry* found = 0;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    SpectatorOverrideData* GetValue(BGSBaseAlias* key) const {
        SpectatorOverrideData* value = 0;
        SpectatorOverrideEntry* entry = FindEntry(key);
        if (entry) {
            value = entry->value;
        }
        return value;
    }
};

extern SpectatorOverrideMap BGSRefAlias_AllOverridePacksMap;


class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    TESPackage* FindSpectatorOverrideInteruptPackage(Actor* apActor);
};

// src: PC_PDB_2019 0x1400bf500
TESPackage* ExtraAliasInstanceArray::FindSpectatorOverrideInteruptPackage(Actor* apActor) {
    TESNPC* pNPC = apActor->GetNPC();
    TESPackage* pResult = 0;

    AutoReadLock lock;
    lock.Enter(&AliasArrayLock);

    BGSRefAliasInstanceData* pEnd = pAliasArrayA.end();
    for (BGSRefAliasInstanceData* pIt = pAliasArrayA.begin(); pIt != pEnd && !pResult; ++pIt) {
        if (BGSRefAlias_AllOverridePacksMap.GetValue(pIt->pAlias)) {
            SpectatorOverrideData* pData = BGSRefAlias_AllOverridePacksMap.GetValue(pIt->pAlias);
            pResult = pNPC->ComputePackage(apActor, pData->pPackageList);
        }
    }

    lock.Leave();
    return pResult;
}
}   // namespace ns_ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage

// @f4 0x1400bf690  shared/extradata/ExtraDataObjects.cpp:3705
namespace ns_ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage {
class Actor;
class BGSListForm;
class BGSRefAlias;
class TESNPC;
class TESPackage;
class TESQuest;

class Actor {
public:
  TESNPC *GetNPC() const throw();
};

class TESNPC {
public:
  TESPackage *ComputePackage(Actor *apActor, BGSListForm *apFormList) throw();
};


class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() throw() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

struct BGSRefAliasInstanceData {
  TESQuest *pQuest;
  BGSRefAlias *pAlias;
  void *pInstancedPackages;
};

template <class T> class AliasArray {
public:
  T *begin() const { return uiSize == 0 ? 0 : pData; }
  T *end() const { return uiSize == 0 ? 0 : pData + uiSize; }
  T *pData;
  unsigned int uiCapacity;
  unsigned int uiPad;
  unsigned int uiSize;
};

struct AliasCorpseData {
  void *pUnk00;
  void *pUnk08;
  BGSListForm *pCorpseOverrideList;
};

template <class T> struct AliasMap {
  struct Entry {
    BGSRefAlias *key;
    T value;
    Entry *next;
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(BGSRefAlias *key) const {
    if (!entries)
      return 0;
    unsigned hash = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(key) >> 3);
    Entry *entry = entries + (static_cast<unsigned __int64>(hash) & (capacity - 1));
    if (!entry || !entry->next)
      return 0;
    while (entry) {
      if (entry->key == key)
        break;
      entry = entry->next;
      if (entry && entry == sentinel)
        return 0;
    }
    return entry;
  }
  T get(BGSRefAlias *key) const {
    T value = 0;
    Entry *entry = find(key);
    if (entry)
      value = entry->value;
    return value;
  }
};
extern AliasMap<AliasCorpseData *> BGSRefAlias_AllOverridePacksMap_at_8;

class ExtraAliasInstanceArray {
public:
  char extraData[0x18];
  AliasArray<BGSRefAliasInstanceData> pAliasArrayA;
  BSReadWriteLock AliasArrayLock;
  TESPackage *FindCorpseOverrideInteruptPackage(Actor *apActor);
};

// src: PC_PDB_2019 0x1400bf690
TESPackage *ExtraAliasInstanceArray::FindCorpseOverrideInteruptPackage(Actor *apActor) {
  TESNPC *pNPC = apActor->GetNPC();
  TESPackage *pPackage = 0;
  BSAutoReadLock lock(&AliasArrayLock);
  BGSRefAliasInstanceData *pEnd = pAliasArrayA.end();
  for (BGSRefAliasInstanceData *pInst = pAliasArrayA.begin(); pInst != pEnd && !pPackage; ++pInst) {
    BGSRefAliasInstanceData &rInst = *pInst;
    if (BGSRefAlias_AllOverridePacksMap_at_8.get(rInst.pAlias))
      pPackage = pNPC->ComputePackage(apActor, BGSRefAlias_AllOverridePacksMap_at_8.get(rInst.pAlias)->pCorpseOverrideList);
  }
  return pPackage;
}
}   // namespace ns_ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage

// @f4 0x1400bf820  shared/extradata/ExtraDataObjects.cpp:3724
namespace ns_ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage {
class Actor;
class BGSRefAlias;
class TESQuest;
class TESNPC;

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock *pLock;
};
class TESNPC {
public:
    TESPackage *ComputePackage(Actor *apActor, BGSListForm *apFormList) throw();
};
class Actor {
public:
    TESNPC *GetNPC() const throw();
};

struct BGSRefAliasInstanceData {
    TESQuest *pQuest;
    BGSRefAlias *pAlias;
    void *pInstancedPackages;
};
struct AliasPackageOverrides {
    void *unk00[3];
    BGSListForm *pGuardWarnOverrideList;
};

template <class T> struct AliasMap {
    struct Entry {
        BGSRefAlias *key;
        T value;
        Entry *next;
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *find(BGSRefAlias *key) const {
        if (!entries)
            return 0;
        unsigned hash = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(key) >> 3);
        Entry *entry = entries + (static_cast<unsigned __int64>(hash) & (capacity - 1));
        if (!entry || !entry->next)
            return 0;
        while (entry) {
            if (entry->key == key)
                break;
            entry = entry->next;
            if (entry && entry == sentinel)
                return 0;
        }
        return entry;
    }
    T get(BGSRefAlias *key) const {
        T value = 0;
        Entry *entry = find(key);
        if (entry)
            value = entry->value;
        return value;
    }
};
extern AliasMap<AliasPackageOverrides *> BGSRefAlias_AllOverridePacksMap_at_8;

class ExtraAliasInstanceArray {
public:
    TESPackage *FindGuardWarnOverrideInteruptPackage(Actor *apActor);
    char extraData[0x18];
    BGSRefAliasInstanceData *pAliasesA;
    unsigned int uiCapacity;
    unsigned int uiPad24;
    unsigned int uiSize;
    unsigned int uiPad2c;
    BSReadWriteLock AliasArrayLock;
    BGSRefAliasInstanceData *begin() const { return uiSize == 0 ? 0 : pAliasesA; }
    BGSRefAliasInstanceData *end() const { return uiSize == 0 ? 0 : pAliasesA + uiSize; }
};

// src: PC_PDB_2019 0x1400bf820
TESPackage *ExtraAliasInstanceArray::FindGuardWarnOverrideInteruptPackage(Actor *apActor) {
    TESNPC *npc = apActor->GetNPC();
    TESPackage *package = 0;
    BSAutoReadLock lock(&AliasArrayLock);
    BGSRefAliasInstanceData *e = end();
    for (BGSRefAliasInstanceData *it = begin(); it != e; ++it) {
        if (package)
            break;
        if (BGSRefAlias_AllOverridePacksMap_at_8.get(it->pAlias))
            package = npc->ComputePackage(apActor, BGSRefAlias_AllOverridePacksMap_at_8.get(it->pAlias)->pGuardWarnOverrideList);
    }
    return package;
}
}   // namespace ns_ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage

// @f4 0x1400bf9b0  shared/extradata/ExtraDataObjects.cpp:3741
namespace ns_ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage {

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct HandlerInfo
{
    uint8_t unk00[0x20];
    void* handler;  // 20
};

struct HandlerEntry
{
    const void* key;       // 00
    HandlerInfo* value;    // 08
    HandlerEntry* next;    // 10
};

struct HandlerIterator
{
    HandlerEntry* entry;
    HandlerIterator(HandlerEntry* e) : entry(e) {}
};

struct HandlerTable
{
    uint64_t unk00;          // 00
    uint32_t unk08;          // 08
    uint32_t capacity;       // 0C
    uint32_t free;           // 10
    uint32_t good;           // 14
    HandlerEntry* sentinel;  // 18
    uint64_t unk20;          // 20
    HandlerEntry* entries;   // 28

    HandlerIterator Find(const void* key)
    {
        HandlerEntry* found = 0;
        if (entries)
        {
            uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3);
            HandlerEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return HandlerIterator(found);
    }

    HandlerInfo* GetValue(const void* key)
    {
        HandlerInfo* value = 0;
        HandlerIterator it = Find(key);
        if (it.entry)
            value = it.entry->value;
        return value;
    }
};

extern HandlerTable BGSRefAlias_AllOverridePacksMap;

struct EventSource;
struct EventTarget;

void* Actor_GetNPC(EventSource* source);
EventTarget* TESNPC_ComputePackage(void* context, EventSource* source, void* handler);

struct EventRegistration
{
    uint64_t unk00;     // 00
    const void* key;    // 08
    uint64_t unk10;     // 10
};

struct EventRegistrationArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EventRegistration* begin() { return size == 0 ? 0 : static_cast<EventRegistration*>(data); }
    EventRegistration* end() { return size == 0 ? 0 : static_cast<EventRegistration*>(data) + size; }
};

struct ExtraAliasInstanceArray
{
    uint8_t unk00[0x18];
    EventRegistrationArray registrations;  // 18
    BSReadWriteLock lock;                  // 30

    EventTarget* ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(EventSource* source);
};

EventTarget* ExtraAliasInstanceArray::ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(EventSource* apActor)
{
    void* context = Actor_GetNPC(apActor);
    ReadLockScope scope = { &lock };
    EventTarget* result = 0;
    scope.lock->LockForRead();
    EventRegistration* last = registrations.end();
    for (EventRegistration* current = registrations.begin(); current != last; ++current)
    {
        EventRegistration& registration = *current;
        if (result)
            break;
        HandlerIterator it = BGSRefAlias_AllOverridePacksMap.Find(registration.key);
        if (it.entry && it.entry->value)
        {
            result = TESNPC_ComputePackage(context, apActor, BGSRefAlias_AllOverridePacksMap.GetValue(registration.key)->handler);
        }
    }
    if (scope.lock)
        scope.lock->UnlockRead();
    return result;
}
}   // namespace ns_ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage

// @f4 0x1400c0110  shared/extradata/ExtraDataObjects.cpp:3908
namespace ns_ExtraAliasInstanceArray_HasQuestObject {

struct BGSRefAlias
{
    uint8_t pad00[0x1c];
    uint32_t uiFlags;
};

struct BGSRefAliasInstanceData
{
    uint64_t unk00;
    BGSRefAlias* form;
    uint64_t unk10;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};


struct ExtraAliasInstanceArray : BSExtraData
{
    BGSRefAliasInstanceData* data;   // 0x18
    uint32_t capacity;                         // 0x20
    uint32_t pad24;
    uint32_t size;                             // 0x28
    uint32_t pad2c;
    BSReadWriteLock AliasArrayLock;            // 0x30

    BGSRefAliasInstanceData* begin() const { return size == 0 ? 0 : data; }
    BGSRefAliasInstanceData* end() const { return size == 0 ? 0 : data + size; }

    bool HasQuestObject() const;
};

// src: PC_PDB_2019 0x1400c0110
// src: PC_PDB_2019 0x1400c0110
bool ExtraAliasInstanceArray::HasQuestObject() const
{
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&AliasArrayLock));
    bool result = false;
    BGSRefAliasInstanceData* last = end();
    for (BGSRefAliasInstanceData* it = begin(); it != last && !result; ++it)
    {
        if (it->form)
            result = ((it->form->uiFlags >> 2) & 1) != 0;
    }
    return result;
}
}   // namespace ns_ExtraAliasInstanceArray_HasQuestObject

// @f4 0x1400c01b0  shared/extradata/ExtraDataObjects.cpp:3876
namespace ns_ExtraAliasInstanceArray_HasNonStartsEnabledAlias {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESQuest {
public:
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint32_t unk0F0;
    uint16_t usFlags;

    bool IsStartGameEnabled() const { return (usFlags & 0x10) != 0; }
};

class BGSBaseAlias {
public:
    uint64_t unk000;
    uint64_t unk008;
    TESQuest* pOwningQuest;
};

struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSBaseAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};


class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool HasNonStartsEnabledAlias() const;
};

// src: PC_PDB_2019 0x1400c01b0
bool ExtraAliasInstanceArray::HasNonStartsEnabledAlias() const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias) {
            const TESQuest* quest = it->pAlias->pOwningQuest;
            found = quest && !quest->IsStartGameEnabled();
        }
    }
    return found;
}
}   // namespace ns_ExtraAliasInstanceArray_HasNonStartsEnabledAlias

// @f4 0x1400c0260  shared/extradata/ExtraDataObjects.cpp:3922
namespace ns_ExtraAliasInstanceArray_IsEssential {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BGSBaseAlias {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint32_t unk018;
    uint32_t uiFlags;

    bool IsEssential() const { return (uiFlags & 0x40) != 0; }
};

class TESQuest;
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSBaseAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};


class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool IsEssential() const;
};

// src: PC_PDB_2019 0x1400c0260
bool ExtraAliasInstanceArray::IsEssential() const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias)
            found = it->pAlias->IsEssential();
    }
    return found;
}
}   // namespace ns_ExtraAliasInstanceArray_IsEssential

// @f4 0x1400c0300  shared/extradata/ExtraDataObjects.cpp:3949
namespace ns_ExtraAliasInstanceArray_IsProtected {

struct BGSRefAlias
{
    uint8_t pad00[0x1c];
    uint32_t uiFlags;
};

struct BGSRefAliasInstanceData
{
    uint64_t unk00;
    BGSRefAlias* form;
    uint64_t unk10;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};


struct ExtraAliasInstanceArray : BSExtraData
{
    BGSRefAliasInstanceData* data;   // 0x18
    uint32_t capacity;                         // 0x20
    uint32_t pad24;
    uint32_t size;                             // 0x28
    uint32_t pad2c;
    BSReadWriteLock AliasArrayLock;            // 0x30

    BGSRefAliasInstanceData* begin() const { return size == 0 ? 0 : data; }
    BGSRefAliasInstanceData* end() const { return size == 0 ? 0 : data + size; }

    bool IsProtected() const;
};

// src: PC_PDB_2019 0x1400c0300
bool ExtraAliasInstanceArray::IsProtected() const
{
    bool result = false;
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&AliasArrayLock));
    BGSRefAliasInstanceData* last = end();
    for (BGSRefAliasInstanceData* it = begin(); it != last && !result; ++it)
    {
        if (it->form)
            result = ((it->form->uiFlags >> 10) & 1) != 0;
    }
    return result;
}
}   // namespace ns_ExtraAliasInstanceArray_IsProtected

// @f4 0x1400c03a0  shared/extradata/ExtraDataObjects.cpp:3936
namespace ns_ExtraAliasInstanceArray_GetAliasID {
class TESQuest;


class BGSBaseAlias {
public:
    void* vtable;
    void* aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

struct BGSRefAliasInstanceData {
    TESQuest* quest;
    BGSBaseAlias* alias;
    void* packages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size ? static_cast<const T*>(data) : 0; }
    const T* end() const { return !size ? 0 : static_cast<const T*>(data) + size; }
};


class ExtraAliasInstanceArray : public BSExtraData {
public:
    unsigned int GetAliasID(TESQuest* apQuest) const;

    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400c03a0
unsigned int ExtraAliasInstanceArray::GetAliasID(TESQuest* apQuest) const {
    unsigned int result = 0xFFFFFFFFu;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AliasArrayLock);

    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* iter = pAliasArrayA.begin(); iter != end && result == 0xFFFFFFFFu; ++iter) {
        if (iter->alias && iter->quest == apQuest) {
            result = iter->alias->aliasID;
        }
    }

    return result;
}
}   // namespace ns_ExtraAliasInstanceArray_GetAliasID

// @f4 0x1400c0440  shared/extradata/ExtraDataObjects.cpp:3611
namespace ns_ExtraAliasInstanceArray_PrioritySortFunc {
struct TESQuest {
    char pad[0xf6];
    uint8_t data_ucPriority;
};
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
};

int ExtraAliasInstanceArray_PrioritySortFunc(const BGSRefAliasInstanceData& arAlias1, const BGSRefAliasInstanceData& arAlias2)
{
    uint8_t x = arAlias1.pQuest->data_ucPriority;
    uint8_t y = arAlias2.pQuest->data_ucPriority;
    return y > x ? 1 : (y < x ? -1 : 0);
}
}   // namespace ns_ExtraAliasInstanceArray_PrioritySortFunc

// @f4 0x1400c0590  shared/extradata/ExtraDataObjects.cpp:3972
namespace ns_ExtraPromotedRef_AddOwner {
class TESForm;
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context
extern BSSpinLock ExtraPromotedRef_Lock;                  // guards the shared table

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock
void AddUnique_TESForm_BSTArrayHeapAllocator(void* table, void** key) throw();

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// src: reasoned
struct ExtraPromotedRef
{
    void ExtraPromotedRef_AddOwner(void* key);

    uint8_t unk00[0x18];
    uint8_t table[0x10]; // 0x18
};

// In memory context 0x5E and under the shared lock, adds the key to the owner's table.
void ExtraPromotedRef::ExtraPromotedRef_AddOwner(void* apOwner)
{
    MemoryContextScope context(0x5E);
    BSSpinLock_Lock(&ExtraPromotedRef_Lock, NULL);
    AddUnique_TESForm_BSTArrayHeapAllocator(table, &apOwner);
    uint32_t count = ExtraPromotedRef_Lock.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        ExtraPromotedRef_Lock.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&ExtraPromotedRef_Lock.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&ExtraPromotedRef_Lock.lockCount);
    }
}
}   // namespace ns_ExtraPromotedRef_AddOwner

// @f4 0x1400c0750  shared/extradata/ExtraDataObjects.cpp:4008
namespace ns_ExtraAnimationSequencer_ctor {
struct ExtraAnimationSequencer;
struct BGSAnimationSequencer;

struct ExtraAnimationSequencer
{
	void** pVtable;
	unsigned __int64 pNext;
	unsigned short usFlags;
	unsigned char cEtype;
	char pad13[0x5];
	BGSAnimationSequencer* pSequencer;
};

#pragma pack(push, 1)
struct BGSAnimationSequencer
{
	unsigned int uiNumSequences;
	char pad04[0x10];
	unsigned __int64 u14;
	unsigned int ActionsM_uiLastFree;
	char* ActionsM_pTerminator;
	char pad28[0x8];
	unsigned __int64 ActionsM_pTable;
};
#pragma pack(pop)

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char BSTScatterTableKernel_deadbeef_BGSActionData[];
extern void* ExtraAnimationSequencer_vftable[];
void MemoryManager_UpdateInitState(void*, void*);

ExtraAnimationSequencer* ExtraAnimationSequencer_ctor(ExtraAnimationSequencer* apThis)
{
	apThis->cEtype = 0x8d;
	apThis->pVtable = ExtraAnimationSequencer_vftable;
	apThis->pNext = 0;
	apThis->usFlags = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	BGSAnimationSequencer* r1 = static_cast<BGSAnimationSequencer*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	r1->uiNumSequences = 0;
	r1->u14 = 0;
	r1->ActionsM_uiLastFree = 0;
	r1->ActionsM_pTable = 0;
	r1->ActionsM_pTerminator = BSTScatterTableKernel_deadbeef_BGSActionData;
	apThis->pSequencer = r1;
	return apThis;
	}
	apThis->pSequencer = 0;
	return apThis;
}
}   // namespace ns_ExtraAnimationSequencer_ctor

// @f4 0x1400c0880  shared/extradata/ExtraDataObjects.cpp:4035
namespace ns_ExtraLightData_CompareImpl {
struct S_0880 {
    char pad[0x18];
    uint64_t q18;
    uint64_t q20;
    uint64_t q28;
};

bool ExtraLightData_CompareImpl(S_0880* a, S_0880* arCompare)
{
    uint64_t d = a->q18 - arCompare->q18;
    if (!d) d = a->q20 - arCompare->q20;
    if (!d) d = a->q28 - arCompare->q28;
    return d != 0;
}
}   // namespace ns_ExtraLightData_CompareImpl

// @f4 0x1400c08b0  shared/extradata/ExtraDataObjects.cpp:4045
namespace ns_ExtraSceneData_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraSceneData_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraSceneData_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraSceneData_CompareImpl

// @f4 0x1400c0910  shared/extradata/ExtraDataObjects.cpp:4508
bool ExtraModRank_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400c0920  shared/extradata/ExtraDataObjects.cpp:4622
namespace ns_ExtraTextDisplayData_ParseDisplayName {
class TESQuest;
// Stand-in for the polymorphic source object reached through the second argument.
struct TESFullName {
    virtual void step0();
    virtual void step1();
    virtual void step2();
    virtual void step3();
    virtual void step4();
    virtual void step5();
    virtual void step6();
    virtual void step7();
    virtual const char* GetText();
};

class TESFileArray;
struct BGSMessage {
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    TESFullName functor;
};

struct NameValue {
    void* value;
    int tag;
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* dst, const char* text, void* extra);
const char* TESFullName_GetFullName_TESForm(const char* value);
void ReplaceTagsWithText_BaseNameParserFunc(void* self, NameValue* value);
void MemoryManager_UpdateInitState(void* table, void* data);
void MemoryManager_Deallocate(void* table, void* item, void* extra);
void BGSQuestInstanceText_ParseString(void* self, void* data, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;

void ExtraTextDisplayData_ParseDisplayName(void* arOutString, BGSMessage* arDisplayName, const char* apBaseObject, void* apOwnerQuest, unsigned int auiOwnerInstance)
{
    const char* text = arDisplayName->functor.GetText();
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutString, text, 0);

    if (apBaseObject) {
        const char* resolved = TESFullName_GetFullName_TESForm(apBaseObject);
        NameValue parsefunc;
        parsefunc.value = 0;
        parsefunc.tag = 0;
        if (resolved && *resolved) {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(&parsefunc, resolved, 0);
        }
        ReplaceTagsWithText_BaseNameParserFunc(arOutString, &parsefunc);

        void* item = parsefunc.value;
        if (item) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, 0);
        }
    }

    if (apOwnerQuest) {
        BGSQuestInstanceText_ParseString(arOutString, apOwnerQuest, auiOwnerInstance);
    }
}
}   // namespace ns_ExtraTextDisplayData_ParseDisplayName

// @f4 0x1400c0a00  shared/extradata/ExtraDataObjects.cpp:4595
namespace ns_ExtraTextDisplayData_GetDisplayName {


struct __declspec(align(8)) BSStringT : DynamicMemoryManagementPol {  // src: PDB 1.10.155
    char* pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

struct TESQuest {};  // src: PDB 1.10.155
struct TESBoundObject {};  // src: PDB 1.10.155

struct __declspec(align(8)) ExtraTextDisplayData : BSExtraData {  // src: PDB 1.10.155
    BSFixedStringCS DisplayName;       // offset 0x18
    BGSMessage* pDisplayNameText;      // offset 0x20
    TESQuest* pOwnerQuest;             // offset 0x28
    unsigned int uiOwnerInstance;      // offset 0x30
};

// Callee declarations
extern "C" int __fastcall BSFixedStringCS_QLength(const BSFixedStringCS* a);  // BSFixedStringCS::QLength
extern "C" void __fastcall ExtraTextDisplayData_StripCustomNameSuffix(ExtraTextDisplayData* thisPtr);  // StripCustomNameSuffix
extern "C" void __fastcall ExtraTextDisplayData_BuildDisplayName(ExtraTextDisplayData* thisPtr, BSStringT* outString, TESBoundObject* apBaseObject);  // BuildDisplayName
extern "C" void __fastcall BSFixedStringCS_operator_shl(BSFixedStringCS* dest, const char* src);  // BSFixedStringCS::operator<<
extern "C" void __fastcall MemoryManager_UpdateInitState(void* a, void* b);  // MemoryManager::UpdateInitState
extern "C" void __fastcall MemoryManager_Deallocate(void* a, void* b, int c);  // MemoryManager::Deallocate

extern "C" const char str_empty[];
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

// ExtraTextDisplayData::GetDisplayName  // src: PDB 1.10.155
const BSFixedStringCS* __fastcall ExtraTextDisplayData_GetDisplayName(ExtraTextDisplayData* thisPtr, TESBoundObject* apBaseObject) {
    BSFixedStringCS* pDisplayName = &thisPtr->DisplayName;
    if (BSFixedStringCS_QLength(pDisplayName) == 0) {
        if (thisPtr->pDisplayNameText == nullptr && thisPtr->pOwnerQuest == nullptr && thisPtr->uiOwnerInstance == -2) {
            ExtraTextDisplayData_StripCustomNameSuffix(thisPtr);
        }
        BSStringT displayname;
        displayname.pString = nullptr;
        displayname.sLen = 0;
        displayname.sMaxLen = 0;
        ExtraTextDisplayData_BuildDisplayName(thisPtr, &displayname, apBaseObject);
        const char* pString = str_empty;
        if (displayname.pString != nullptr) {
            pString = displayname.pString;
        }
        BSFixedStringCS_operator_shl(pDisplayName, pString);
        char* pDisplayString = displayname.pString;
        if (pDisplayString != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pDisplayString, 0);
        }
    }
    return pDisplayName;
}
}   // namespace ns_ExtraTextDisplayData_GetDisplayName

// @f4 0x1400c0ad0  shared/extradata/ExtraDataObjects.cpp:4752
extern "C" {
extern uint64_t BSFixedStringCS_QEmptyString_empty;
extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern const char str_empty[];
void atexit_BSFixedStringCS_QEmptyString_empty();

void BSFixedStringCS_ctor_char(uint64_t* string, const char* text);
int atexit_atonexit(void (*callback)());
void BSFixedStringCS_operator_assign(void* destination, const uint64_t* source);
}

// src: reasoned name from the fixed-string initialization and assignment calls.
void AssignStaticFixedString(void* object)
{
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1u) == 0) {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1u;
        BSFixedStringCS_ctor_char(&BSFixedStringCS_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }

    BSFixedStringCS_operator_assign(static_cast<uint8_t*>(object) + 0x18, &BSFixedStringCS_QEmptyString_empty);
}

// @f4 0x1400c0b30  shared/extradata/ExtraDataObjects.cpp:4761
namespace ns_ExtraTextDisplayData_SetCustomName_char {
extern "C" void BSFixedStringCS_operator_shl(void* storage, const char* text);

// src: reasoned name
void InitializeTextIfEmpty(void* self, const char* apName)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    if (*reinterpret_cast<const uint64_t*>(object + 0x20) == 0 &&
        *reinterpret_cast<const uint64_t*>(object + 0x28) == 0) {
        BSFixedStringCS_operator_shl(object + 0x18, apName);
        *reinterpret_cast<uint16_t*>(object + 0x40) =
            static_cast<uint16_t>(strlen(apName));
        *reinterpret_cast<int32_t*>(object + 0x30) = -2;
    }
}
}   // namespace ns_ExtraTextDisplayData_SetCustomName_char

// @f4 0x1400c0b90  shared/extradata/ExtraDataObjects.cpp:4773
namespace ns_ExtraTextDisplayData_SetCustomName_ExtraDataObjects {
extern void (*imp_strncpy_s)(__int64, __int64, __int64, int);
void BSFixedStringCS_operator_shl(__int64, __int64);
void BSFixedStringCS_operator_assign(__int64, __int64);
__declspec(noalias) __int64 BSFixedStringCS_QString(__int64);
unsigned int BSFixedStringCS_QLength(__int64);

struct U_lframe { __int64 q[34]; U_lframe() {} }; void ExtraTextDisplayData_SetCustomName_ExtraDataObjects(__int64 self, __int64 arDisplayData)
{
    U_lframe lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned short v1021;
    __int64 v1022;
    unsigned int length;
    unsigned short v1036;
    unsigned __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 string;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    unsigned int v1056;
    __int64 v1070;
    __int64 v1071;
    v1004 = (__int64)((__int64)(arDisplayData));
    v1005 = (__int64)((__int64)(self));
    if ((__int64)*(__int64*)((char*)((__int64)(arDisplayData)) + 32) == (__int64)0) {
        if ((__int64)*(__int64*)((char*)((__int64)(arDisplayData)) + 40) == (__int64)0) {
            if ((int)*(int*)((char*)((__int64)(arDisplayData)) + 48) == (int)(-2)) {
                v1006 = (__int64)((__int64)(arDisplayData) + (__int64)24);
                v1007 = (__int64)((__int64)(self) + (__int64)24);
                BSFixedStringCS_operator_assign((__int64)(v1007), (__int64)(v1006));
                v1021 = (unsigned int)(*(unsigned short*)((char*)(v1004) + 64));
                *(unsigned short*)((char*)(v1005) + 64) = (unsigned short)((unsigned short)(v1021));
                if ((__int64)*(__int64*)((char*)(v1005) + 32) == (__int64)0) {
                    if ((__int64)*(__int64*)((char*)(v1005) + 40) == (__int64)0) {
                        if ((int)*(int*)((char*)(v1005) + 48) == (int)(-2)) {
                            v1022 = (__int64)(v1005 + (__int64)24);
                            length = (int)BSFixedStringCS_QLength((__int64)(v1022));
                            v1036 = (unsigned int)((unsigned short)(v1021));
                            if (length > v1036) {
                                v1037 = (unsigned int)((int)259);
                                if ((unsigned short)(v1021) < (unsigned short)(v1037)) {
                                    v1037 = (unsigned int)((unsigned short)(v1021));
                                }
                                v1038 = (__int64)(v1005 + (__int64)24);
                                v1039 = (unsigned int)(v1037);
                                string = (__int64)BSFixedStringCS_QString((__int64)(v1038));
                                v1053 = (__int64)(v1039 + (__int64)1);
                                v1054 = (__int64)((__int64)&lframe);
                                v1055 = (__int64)(string);
                                v1056 = (unsigned int)((unsigned int)(v1039));
                                imp_strncpy_s((__int64)(v1054), (__int64)(v1053), (__int64)(v1055), (int)((int)(v1056)));
                                v1070 = (__int64)((__int64)&lframe);
                                v1071 = (__int64)(v1005 + (__int64)24);
                                *(unsigned char*)((char*)((__int64)&lframe) + v1039) = (unsigned char)((unsigned char)0);
                                BSFixedStringCS_operator_shl((__int64)(v1071), (__int64)(v1070));
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
}   // namespace ns_ExtraTextDisplayData_SetCustomName_ExtraDataObjects

// @f4 0x1400c0c70  shared/extradata/ExtraDataObjects.cpp:4682
namespace ns_ExtraTextDisplayData_ReplaceTagsInString {
// The object whose two payloads are forwarded.  src: reasoned name
class TESQuest;
struct ExtraTextDisplayData
{
    uint8_t m_auGap00[0x28];  // 0x00
    TESQuest* pOwnerQuest;           // 0x28
    uint32_t uiOwnerInstance;        // 0x30
    void* pTextPairA;          // 0x38
    void ReplaceTagsInString(void* target);
};

extern "C" void BGSQuestInstanceText_ParseString(void* target, void* payload, uint32_t flags);
extern "C" void ReplaceTagsWithText_TextPairParserFunc(void* target, void* payload);

// Forwards both payloads of the owner to the given target.
// src: reasoned name
void ExtraTextDisplayData::ReplaceTagsInString(void* arInOutString)
{
    if (pOwnerQuest != NULL)
        BGSQuestInstanceText_ParseString(arInOutString, pOwnerQuest, uiOwnerInstance);

    if (pTextPairA != NULL)
    {
        void* func = pTextPairA;
        ReplaceTagsWithText_TextPairParserFunc(arInOutString, &func);
    }
}
}   // namespace ns_ExtraTextDisplayData_ReplaceTagsInString

// @f4 0x1400c0e30  shared/extradata/ExtraDataObjects.cpp:4732
namespace ns_ExtraTextDisplayData_GetTextPairValue {
struct Item {
    uint64_t key;
    void* value;
};

struct Array {
    Item* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct ExtraTextDisplayData {
    uint8_t pad0[0x38];
    Array* pTextPairA;
    void* GetTextPairValue(void** key);
};

void* ExtraTextDisplayData::GetTextPairValue(void** arString)
{
    void* result = 0;
    Array* arr = pTextPairA;
    if (arr) {
        Item* it = arr->size == 0 ? 0 : arr->data;
        Item* last = arr->size == 0 ? 0 : arr->data + arr->size;
        for (; it != last; ++it) {
            if (it->key == (uint64_t)*arString) {
                result = it->value;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_ExtraTextDisplayData_GetTextPairValue

// @f4 0x1400c1170  shared/extradata/ExtraDataObjects.cpp:4840
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExtraTextDisplayData_SaveGame {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400c1170 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (class and base)
class TESQuest : public BGSStoryManagerTreeForm
{
};


namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, member, QLength, QString, operator<< and their parameters)
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char* QString() const;
    BSFixedStringCS& operator<<(const char* apString);

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct template, members at their offsets, the size, 0x10)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};


// src: PDB 1.10.155 (class template over the kit's allocator and base: the element access)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(!size ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(!size ? 0 : static_cast<const T*>(this->data) + size); }
};


// src: PDB 1.10.155 (base, the virtual destructor, SaveFormID, SaveString, SaveVariableSizedValue, ExpandBuffer and
// their parameters, the SaveSimpleData template, members at their offsets, the size, 0x18); SaveSimpleData grows the
// buffer when needed, as the game's own copies of it do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiMinSize);
};

// src: PDB 1.10.155 (base, the virtual slots, members at their offsets, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual class TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x48)
class ExtraTextDisplayData : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    unsigned int uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    unsigned short usCustomNameLength;
};

void ExtraTextDisplayData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(pDisplayNameText, 0);
    apSaveGameBuffer->SaveFormID(pOwnerQuest, 0);
    apSaveGameBuffer->SaveSimpleData(uiOwnerInstance);
    unsigned short uiflags = usFlags;
    apSaveGameBuffer->SaveData(&uiflags, sizeof(uiflags), 0);

    if (pDisplayNameText == 0 && pOwnerQuest == 0 && uiOwnerInstance == 0xfffffffe)
    {
        if (DisplayName.QLength() > usCustomNameLength)
        {
            char acBuffer[260];
            size_t uiLength = (unsigned int)(usCustomNameLength >= sizeof(acBuffer) - 1 ? sizeof(acBuffer) - 1 : usCustomNameLength);
            strncpy_s(acBuffer, uiLength + 1, DisplayName.QString(), uiLength);
            acBuffer[uiLength] = '\0';
            DisplayName << acBuffer;
        }
        apSaveGameBuffer->SaveString(DisplayName.QString(), 0);
    }

    unsigned int uiCount = pTextPairA ? pTextPairA->QSize() : 0; // Q14: the text-pair count, kept for the bytes (the PDB lists no such local)
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    if (uiCount)
    {
        for (const BSTTuple<BSFixedString, TESForm*>& Item : *pTextPairA)
        {
            apSaveGameBuffer->SaveString(Item.First.QString(), 0);
            apSaveGameBuffer->SaveFormID(Item.Second, 0);
        }
    }
}
}   // namespace ns_ExtraTextDisplayData_SaveGame
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400c1310  shared/extradata/ExtraDataObjects.cpp:4642
namespace ns_ExtraTextDisplayData_BuildDisplayName {
typedef __int64 (*Callback)(__int64);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__int64 DynamicMemoryManagementPol_char_1_Allocate(__int64, int, __int64);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(__int64, __int64, int);
void ReplaceTagsWithText_BaseNameParserFunc(__int64, __int64);
__int64 ReplaceTagsWithText_TextPairParserFunc(__int64, __int64);
__int64 TESFullName_GetFullName_TESForm(__int64);
void BGSQuestInstanceText_ParseString(__int64, __int64, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 BSFixedStringCS_QString(__int64);

__int64 ExtraTextDisplayData_BuildDisplayName(__int64 obj, __int64 arOutString, __int64 apBaseObject)
{
    struct Locals {
        __int64 first;
        int second;
        int unused;
    } parsefunc;
    __int64 value2;
    __int64 value3;
    __int64 allocate;
    __int64 value5;
    __int64 value6;
    __int64 ptr;
    __int64 ptr2;
    __int64 value7;
    __int64 ptr3;
    __int64 first2;
    __int64 value9;
    __int64 pOwnerQuest2;
    __int64 result;
    __int64 value11;
    __int64 value12;
    value2 = *(__int64*)arOutString;
    value3 = 1;
    if ((unsigned short)value3 > *(unsigned short*)(arOutString + 0xa)) {
        allocate = DynamicMemoryManagementPol_char_1_Allocate(arOutString, (unsigned int)value3, arOutString);
        value5 = 65535;
        value6 = (unsigned int)((unsigned __int64)allocate <= (unsigned __int64)value5 ? (unsigned short)allocate : (unsigned short)value5);
        *(unsigned short*)(arOutString + 0xa) = (unsigned short)value6;
        value3 = (unsigned __int64)value6 < (unsigned __int64)value3 ? (unsigned int)value6 : (unsigned int)value3;
    }
    ptr = *(__int64*)arOutString;
    if (ptr != 0) {
        if (value3 != 0) {
            *(unsigned char*)ptr = 0;
            *(unsigned short*)(arOutString + 8) = 0;
        } else {
            *(__int64*)arOutString = 0;
            *(int*)(arOutString + 8) = 0;
        }
        if (value2 != *(__int64*)arOutString) {
            if (value2 != 0) {
                if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value2, 0);
            }
        }
    }
    ptr2 = *(__int64 *)&((fields::ExtraTextDisplayData *)obj)->pDisplayNameText;
    if (ptr2 != 0) {
        value7 = ((Callback)*(__int64*)((char*)*(__int64*)(ptr2 + 0x20) + 0x40))(ptr2 + 32);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutString, value7, 0);
        if (apBaseObject == 0) goto done2;
        ptr3 = TESFullName_GetFullName_TESForm(apBaseObject);
        parsefunc.first = 0;
        parsefunc.second = (unsigned int)0;
        if (ptr3 != 0) {
            if (*(unsigned char*)ptr3 != 0) {
                BSStringT_char_1_DynamicMemoryManagementPol_Set((__int64)&parsefunc, ptr3, 0);
            }
        }
        ReplaceTagsWithText_BaseNameParserFunc(arOutString, (__int64)&parsefunc);
        first2 = parsefunc.first;
        if (first2 == 0) goto done2;
        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, first2, 0);
        goto done2;
    }
    if (*(__int64 *)&((fields::ExtraTextDisplayData *)obj)->pOwnerQuest == 0) {
        if (*(int *)&((fields::ExtraTextDisplayData *)obj)->uiOwnerInstance == -2) {
            value9 = BSFixedStringCS_QString(obj + 24);
            goto done;
        }
    }
    if (apBaseObject == 0) goto done2;
    value9 = TESFullName_GetFullName_TESForm(apBaseObject);
    done:
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutString, value9, 0);
    done2:
    pOwnerQuest2 = *(__int64 *)&((fields::ExtraTextDisplayData *)obj)->pOwnerQuest;
    if (pOwnerQuest2 != 0) {
        BGSQuestInstanceText_ParseString(arOutString, pOwnerQuest2, (unsigned int)*(int *)&((fields::ExtraTextDisplayData *)obj)->uiOwnerInstance);
    }
    result = *(__int64 *)&((fields::ExtraTextDisplayData *)obj)->pTextPairA;
    if (result != 0) {
        value11 = (__int64)&value12;
        value12 = result;
        result = ReplaceTagsWithText_TextPairParserFunc(arOutString, value11);
    }
    return result;
}
}   // namespace ns_ExtraTextDisplayData_BuildDisplayName

// @f4 0x1400c14f0  shared/extradata/ExtraDataObjects.cpp:4784
namespace ns_ExtraTextDisplayData_StripCustomNameSuffix {
class BGSMessage;
class TESQuest;
template <class T1, class T2> class BSTTuple;

// Case-sensitive pooled string handle.
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char* QString() const;
    BSFixedStringCS& operator<<(const char* apString);

    const char* pString;
};


class ExtraTextDisplayData : public BSExtraData
{
public:
    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    unsigned int uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    unsigned short usCustomNameLength;

protected:
    void StripCustomNameSuffix();
};

// Cuts the display name back to its first usCustomNameLength characters (at most MAX_PATH - 1).
// src: PC_PDB_2019 0x1400c14f0
void ExtraTextDisplayData::StripCustomNameSuffix()
{
    if (pDisplayNameText == 0 && pOwnerQuest == 0 && uiOwnerInstance == 0xFFFFFFFE)
    {
        unsigned short customName = usCustomNameLength;
        if (DisplayName.QLength() > customName)
        {
            char acBuffer[260];
            size_t uiLength = (unsigned int)(customName >= sizeof(acBuffer) - 1 ? sizeof(acBuffer) - 1 : customName);
            strncpy_s(acBuffer, uiLength + 1, DisplayName.QString(), uiLength);
            acBuffer[uiLength] = '\0';
            DisplayName << acBuffer;
        }
    }
}
}   // namespace ns_ExtraTextDisplayData_StripCustomNameSuffix

// @f4 0x1400c1590  shared/extradata/ExtraDataObjects.cpp:4870
namespace ns_ExtraTextDisplayData_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraTextDisplayData_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraTextDisplayData_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraTextDisplayData_CompareImpl

// @f4 0x1400c15b0  shared/extradata/ExtraDataObjects.cpp:4242
namespace ns_ExtraAttachedArrows3D_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class NiAVObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct DataItem
{
    NiAVObject* object;
    char pad[0x10];
    ~DataItem() throw()
    {
        NiAVObject* p = object;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
};

void ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(DataItem* entry);

class ArrowArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~ArrowArray() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                DataItem* e = (DataItem*)data;
                uint64_t i = n;
                do {
                    e->~DataItem();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

// src: RTTI (vtable ??_7ExtraAttachedArrows3D@@6B@)
class ExtraAttachedArrows3D : public BSExtraData
{
public:
    virtual ~ExtraAttachedArrows3D() throw();

    char pad10[8];
    ArrowArray arrows;    // 0x18
};

ExtraAttachedArrows3D::~ExtraAttachedArrows3D() throw()
{
    for (uint32_t i = 0; i < arrows.size; ++i)
        ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(&((DataItem*)arrows.data)[i]);
}
}   // namespace ns_ExtraAttachedArrows3D_dtor

// @f4 0x1400c1670  shared/extradata/ExtraDataObjects.cpp:4117
namespace ns_ExtraAttachedArrows3D_Add {
struct DataItem
{
    uint8_t unknown000[0x18];
};

struct ExtraAttachedArrows3D
{
    uint8_t unknown000[0x18];
    DataItem* DataArray_pBuffer;
    uint8_t unknown020[0x8];
    uint32_t DataArray_iSize;
    uint8_t unknown02c[0x4];
    uint16_t usNextStorage;
    uint16_t usOldestStorage;
    void Add(uint32_t flags, uint32_t source);
};

bool ExtraAttachedArrows3D_DataItem_ReplaceWith(DataItem* element, uint32_t flags, uint32_t source);

void ExtraAttachedArrows3D::Add(uint32_t ap3D, uint32_t apSource)
{
    DataItem* element = &DataArray_pBuffer[usNextStorage];
    if (ExtraAttachedArrows3D_DataItem_ReplaceWith(element, ap3D, apSource))
    {
        if (++usOldestStorage == DataArray_iSize)
            usOldestStorage = 0;
    }
    if (++usNextStorage == DataArray_iSize)
        usNextStorage = 0;
}
}   // namespace ns_ExtraAttachedArrows3D_Add

// @f4 0x1400c1930  shared/extradata/ExtraDataObjects.cpp:4269
namespace ns_ExtraAttachedArrows3D_SaveGame {
struct ExtraAttachedArrows3D;
struct Object2;
struct BGSSaveFormBuffer;

struct ExtraAttachedArrows3D
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    unsigned short usNextStorage; // +0x30
    unsigned short usOldestStorage; // +0x32
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

struct Object2
{
    void* m0; // +0x0
};

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

void* ExtraAttachedArrows3D_DataItem_SaveGame(void*, void*);
void* BGSSaveGameBuffer_SaveVariableSizedValue(void*, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

void ExtraAttachedArrows3D::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    int value;
    if (&m18 != 0)
    {
        value = m28;
    }
    else
    {
        value = 0;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, value);
    __int64 value7 = 0;
    unsigned __int64 value8 = value;
    if (value != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value;
        do
        {
            Object2* sub = (Object2*)&m18;
            ExtraAttachedArrows3D_DataItem_SaveGame((uint8_t*)sub->m0 + cur, apSaveGameBuffer);
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value7 = cur;
        value8 = cur2;
    }
    int value12 = apSaveGameBuffer->m14 + 2;
    int value13 = usNextStorage;
    if (((unsigned int)(apSaveGameBuffer->m14 + 2)) > apSaveGameBuffer->m10)
    {
        int value9 = apSaveGameBuffer->m14 + 2;
        int usNextStorage2 = usNextStorage;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->m14 + 2);
        value12 = value9;
        value13 = usNextStorage2;
    }
    void* value15 = apSaveGameBuffer->m8;
    (*(unsigned short*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value13;
    apSaveGameBuffer->m14 = value12;
    int value18 = usOldestStorage;
    if (((unsigned int)(value12 + 2)) > apSaveGameBuffer->m10)
    {
        int usOldestStorage2 = usOldestStorage;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, value12 + 2);
        value18 = usOldestStorage2;
    }
    (*(unsigned short*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value18;
    apSaveGameBuffer->m14 = value12 + 2;
}
}   // namespace ns_ExtraAttachedArrows3D_SaveGame

// @f4 0x1400c1a00  shared/extradata/ExtraDataObjects.cpp:4278
namespace ns_ExtraAttachedArrows3D_LoadGame {
class BGSLoadFormBuffer;
// One 0x18-byte serialized element.  src: reasoned name
struct DataItem {
    char data[0x18];
};

// The object rebuilt from the stream.  src: reasoned name
struct ExtraAttachedArrows3D {
    char pad00[0x18];
    DataItem* DataArray_pBuffer;    // +0x18
    char pad20[0x10];
    uint16_t usNextStorage;     // +0x30
    uint16_t usOldestStorage;     // +0x32
    void LoadGame(BGSLoadFormBuffer* reader);
};

extern "C" int32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* reader);
extern "C" void BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize(DataItem** elements, uint32_t count);
extern "C" void ExtraAttachedArrows3D_DataItem_LoadGame(DataItem* element, void* reader);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* reader, void* destination, uint32_t size, uint32_t size2);

// Reads the element array and the two trailing words from the stream.
// src: reasoned name
void ExtraAttachedArrows3D::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t count = (uint32_t)BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize(&DataArray_pBuffer, count);

    if (count != 0) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            ExtraAttachedArrows3D_DataItem_LoadGame((DataItem*)((char*)DataArray_pBuffer + offset), apLoadGameBuffer);
            offset += sizeof(DataItem);
        } while (--remaining != 0);
    }

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usNextStorage, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usOldestStorage, 2, 2);
}
}   // namespace ns_ExtraAttachedArrows3D_LoadGame

// @f4 0x1400c1ab0  shared/extradata/ExtraDataObjects.cpp:4287
namespace ns_ExtraAttachedArrows3D_FinishLoadGame {
class NiAVObject;
struct DataItem { char pad[0x18]; };

void ExtraAttachedArrows3D_DataItem_FinishLoadGame(DataItem* elem, void* arg);

struct ExtraAttachedArrows3D
{
    char pad00[0x18];
    DataItem* DataArray_pBuffer;             // 0x18
    char pad20[8];
    uint32_t DataArray_iSize;                    // 0x28

    DataItem* begin() const { return DataArray_iSize == 0 ? 0 : DataArray_pBuffer; }
    DataItem* end() const { return DataArray_iSize == 0 ? 0 : DataArray_pBuffer + DataArray_iSize; }

    void ExtraAttachedArrows3D_FinishLoadGame(NiAVObject* arg);
};

void ExtraAttachedArrows3D::ExtraAttachedArrows3D_FinishLoadGame(NiAVObject* ap3DRoot)
{
    DataItem* it = begin();
    DataItem* last = end();
    for (; it != last; ++it)
        ExtraAttachedArrows3D_DataItem_FinishLoadGame(it, ap3DRoot);
}
}   // namespace ns_ExtraAttachedArrows3D_FinishLoadGame

// @f4 0x1400c1b10  shared/extradata/ExtraDataObjects.cpp:4172
namespace ns_ExtraAttachedArrows3D_DataItem_ReplaceWith {
// src: PC_PDB_2019 0x1400c1b10
// bool ExtraAttachedArrows3D::DataItem::ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource)
// (Shared/ExtraData/ExtraDataObjects.cpp): in the extra-data memory context, detaches the arrow's old 3D from
// its parent (if it is attached), then stores the new 3D, the time and the source projectile, or clears the
// item when either is missing. Returns whether the item held an arrow before.

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};


class NiNode;


class BGSProjectile;

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apObject);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

// src: PC_PDB_2019 (ExtraAttachedArrows3D::DataItem)
class ExtraAttachedArrows3D
{
public:
    class DataItem
    {
    public:
        bool ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource) throw();

        NiPointer<NiAVObject> spArrow3D;    // 00
        unsigned __int64 uiTimeStamp;       // 08
        BGSProjectile* pSource;             // 10
    };
};

bool ExtraAttachedArrows3D::DataItem::ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource) throw()
{
    MemoryContextScope scope(0x5e);
    bool bReplaced = false;
    if (spArrow3D) {
        bReplaced = true;
        if (spArrow3D->m_pkParent)
            TaskQueueInterface_pInstance->QueueNodeDetach(spArrow3D);
    }

    if (apNew3D && apSource) {
        spArrow3D = apNew3D;
        uiTimeStamp = GetTickCount64();
        pSource = apSource;
    } else {
        spArrow3D = 0;
        uiTimeStamp = 0;
        pSource = 0;
    }
    return bReplaced;
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_ReplaceWith

// @f4 0x1400c1c00  shared/extradata/ExtraDataObjects.cpp:4207
namespace ns_ExtraAttachedArrows3D_DataItem_IsExpired {
// src: timed latch — reports whether an accumulated interval has reached its limit.
extern "C" __declspec(dllimport) unsigned __int64 GetTickCount64(void);

extern float real_5f800000;
extern float fAttachedArrowAgeMax_uValue_str;
extern float real_447a0000;

struct DataItem {
    void* unk00;
    unsigned __int64 lastTick;   // offset 8
    bool IsExpired();
};

bool DataItem::IsExpired()
{
    __int64 delta = (__int64)(GetTickCount64() - lastTick);
    float elapsed = (float)delta;
    if (delta < 0)
        elapsed += real_5f800000;
    return elapsed >= real_447a0000 * fAttachedArrowAgeMax_uValue_str;
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_IsExpired

// @f4 0x1400c1d50  shared/extradata/ExtraDataObjects.cpp:4234
namespace ns_ExtraAttachedArrows3D_DataItem_FadeOut {
// The flag word of a scene object. Individual bits are read through Flags,
// while fade transitions update the whole word through Flags64.
union NiFlags
{
    unsigned int Flags;
    unsigned __int64 Flags64;
};

struct NiAVObject
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* IsFadeNode() { return nullptr; }

    char pad[0x100];
    NiFlags m_uFlags;
};

struct DataItem
{
    NiAVObject* m_pObject;
    void FadeOut();
};

// ExtraAttachedArrows3D::DataItem::FadeOut  // src: PDB 1.10.155
void DataItem::FadeOut()
{
    NiAVObject* pObject = m_pObject;
    if (pObject != nullptr)
    {
        unsigned __int64 flags = pObject->m_uFlags.Flags64;
        if ((unsigned char)(flags >> 0xE) & 1)
        {
            NiAVObject* fadeNode = pObject->IsFadeNode();
            if (fadeNode != nullptr)
            {
                fadeNode->m_uFlags.Flags64 &= ~0x8000ULL;
                fadeNode->m_uFlags.Flags64 |= 0x4000000000ULL;
            }
        }
    }
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_FadeOut

// @f4 0x1400c1da0  shared/extradata/ExtraDataObjects.cpp:4295
namespace ns_ExtraAttachedArrows3D_DataItem_SaveGame {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

// src: PC_PDB_2019 (NiPoint4)
class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};


// src: PC_PDB_2019
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};


// src: PC_PDB_2019 (vtable slots from the code)
// Isolate the 8-aligned prefix from the SIMD transform.
struct SceneObjectRef
{
    virtual ~SceneObjectRef();
    volatile long m_uiRefCount;
    uint8_t pad0c[0x28 - 0x0c];
};
class NiAVObject : public SceneObjectRef
{
public:
    NiNode* m_pkParent;             // 28
    NiTransform m_kLocal;           // 30
};
static_assert(offsetof(NiAVObject, m_uiRefCount) == 8, "references");
static_assert(offsetof(NiAVObject, m_pkParent) == 0x28, "parent");
static_assert(offsetof(NiAVObject, m_kLocal) == 0x30, "local");

// src: PC_PDB_2019
class bhkNPCollisionObject;

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

int GetCollisionObjectIndexInSceneGraph(NiAVObject* apRoot, bhkNPCollisionObject* apCollisionObject, bool abArg3,
                                        bool abArg4, bool abArg5);

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (vtable slots from the code)
class TESObjectREFR : public TESForm
{
public:
    virtual void vr01();
    virtual void vr02();
    virtual void vr03();
    virtual void vr04();
    virtual void vr05();
    virtual void vr06();
    virtual void vr07();
    virtual void vr08();
    virtual void vr09();
    virtual void vr0a();
    virtual void vr0b();
    virtual void vr0c();
    virtual void vr0d();
    virtual void vr0e();
    virtual void vr0f();
    virtual void vr10();
    virtual void vr11();
    virtual void vr12();
    virtual void vr13();
    virtual void vr14();
    virtual void vr15();
    virtual void vr16();
    virtual void vr17();
    virtual void vr18();
    virtual void vr19();
    virtual void vr1a();
    virtual void vr1b();
    virtual void vr1c();
    virtual void vr1d();
    virtual void vr1e();
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual NiAVObject* Get3D() const;                     // slot 0x8c (MSVC orders overloads in reverse)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 0x8b
};

// src: PC_PDB_2019
class PlayerCharacter : public TESObjectREFR
{
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player reference
extern PlayerCharacter* pPlayer_2; // the player

// src: PC_PDB_2019 (vtable slots from the code)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual void vb01();
    virtual void vb02();
    virtual TESObjectREFR* GetReference() const;   // slot 3 (src: reasoned name)

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);
    void SaveData(const NiMatrix3* apMatrix, uint32_t auiSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019
class BGSProjectile : public TESForm
{
};

// src: PC_PDB_2019
class ExtraAttachedArrows3D
{
public:
    // src: PC_PDB_2019
    class DataItem
    {
    public:
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        // Index of the arrow's collision object in the root's scene graph.  src: reasoned name
        bool GetArrowIndex(NiAVObject* apRoot3D, uint16_t& arIndex) const
        {
            bool bfound = false;
            if (spArrow3D.m_pObject && apRoot3D) {
                const int iindex = GetCollisionObjectIndexInSceneGraph(
                    apRoot3D, bhkUtilFunctions::FindFirstCollisionObject((NiAVObject*)spArrow3D->m_pkParent), true,
                    true, true);
                arIndex = (uint16_t)iindex;
                bfound = iindex >= 0;
            }
            return bfound;
        }

        NiPointer<NiAVObject> spArrow3D;    // 00
        uint64_t uiTimeStamp;               // 08
        BGSProjectile* pSource;             // 10
    };
};

// The reference's current 3D (the player's third-person 3D).  src: reasoned name
inline NiAVObject* GetCurrent3D(const TESObjectREFR* apRef)
{
    NiAVObject* p3D;
    if (apRef) {
        if (apRef == TESObjectREFR_pPlayerRefr)
            p3D = pPlayer_2->Get3D(false);
        else
            p3D = apRef->Get3D();
    } else {
        p3D = 0;
    }
    return p3D;
}

// src: PC_PDB_2019 0x1400c1da0
void ExtraAttachedArrows3D::DataItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pSource, 0);
    if (pSource) {
        uint16_t usindex;
        bool bvalid = false;
        if (spArrow3D.m_pObject) {
            NiAVObject* proot3D = GetCurrent3D(apSaveGameBuffer->GetReference());
            bvalid = GetArrowIndex(proot3D, usindex);
        }
        if (!bvalid)
            usindex = 0xffff;
        apSaveGameBuffer->Write(usindex);
        if (bvalid) {
            const uint64_t ielapsed = GetTickCount64() - uiTimeStamp;
            apSaveGameBuffer->Write(ielapsed);
            apSaveGameBuffer->Write(spArrow3D->m_kLocal.m_Translate);
            apSaveGameBuffer->SaveData(&spArrow3D->m_kLocal.m_Rotate, sizeof(NiMatrix3), 0);
            const float fscale = spArrow3D->m_kLocal.m_fScale;
            apSaveGameBuffer->Write(fscale);
        }
    }
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_SaveGame

// @f4 0x1400c1fb0  shared/extradata/ExtraDataObjects.cpp:4346
namespace ns_ExtraAttachedArrows3D_DataItem_LoadGame {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;     // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;          // its initialization fence (2 = ready)


// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned name (Gamebryo absolute value helper)
inline float NiAbs(float afValue)
{
    return afValue < 0.0f ? -afValue : afValue;
}

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

// src: PC_PDB_2019 (NiPoint4)
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }

    void Set(float afX, float afY, float afZ, float afW)
    {
        x = afX;
        y = afY;
        z = afZ;
        w = afW;
    }

    float x, y, z, w;
};

// src: PC_PDB_2019 (NiMatrix3: three NiPoint4 rows)
class NiMatrix3
{
public:
    NiPoint4 entry[3];
};

// src: PC_PDB_2019
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void LoadData(NiMatrix3* apMatrix, uint32_t auiSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: RTTI (BGSProjectile)
class BGSProjectile : public TESForm
{
};

// Reads a form ID and looks the form up.  src: reasoned name
template <class T>
T* LoadFormPointer(BGSLoadGameBuffer* apBuffer)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
}

// src: PC_PDB_2019 (NiRefObject; vtable slots from the code)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();      // slot 1

    volatile long m_uiRefCount;     // 08
    uint8_t pad0c[0x30 - 0x0c];
    NiTransform m_kLocal;           // 30
    uint8_t pad70[0x110 - 0x70];
    uint64_t uiUserIndex;           // 110 (src: reasoned name)
    uint8_t pad118[0x120 - 0x118];
};

// src: PC_PDB_2019
class NiNode : public NiAVObject
{
public:
    NiNode* NiNode_ctor(uint32_t auiChildArraySize);   // the NiNode(uint32_t) constructor

    uint8_t pad120[0x140 - 0x120];
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019
class ExtraAttachedArrows3D
{
public:
    // src: PC_PDB_2019
    class DataItem
    {
    public:
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

        NiPointer<NiAVObject> spArrow3D;    // 00
        uint64_t uiTimeStamp;               // 08
        BGSProjectile* pSource;             // 10
    };
};

// src: PC_PDB_2019 0x1400c1fb0
void ExtraAttachedArrows3D::DataItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    pSource = LoadFormPointer<BGSProjectile>(apLoadGameBuffer);
    if (pSource) {
        uint16_t usindex;
        apLoadGameBuffer->LoadDataEndian(&usindex, sizeof(usindex), sizeof(usindex));
        if (usindex < 0xffff) {
            apLoadGameBuffer->LoadDataEndian(&uiTimeStamp, sizeof(uiTimeStamp), sizeof(uiTimeStamp));
            void* pmemory = MemoryManagerAccess::Get().Allocate(sizeof(NiNode), 16, true);
            spArrow3D = pmemory ? ((NiNode*)pmemory)->NiNode_ctor(0) : 0;
            NiPoint3 translate;
            apLoadGameBuffer->LoadDataEndian(&translate, sizeof(translate), sizeof(float));
            NiMatrix3 rotate;
            apLoadGameBuffer->LoadData(&rotate, sizeof(rotate));
            float fscale;
            apLoadGameBuffer->LoadDataEndian(&fscale, sizeof(fscale), sizeof(fscale));
            spArrow3D->uiUserIndex = usindex;
            spArrow3D->m_kLocal.m_Translate = translate;
            spArrow3D->m_kLocal.m_Rotate = rotate;
            spArrow3D->m_kLocal.m_fScale = NiAbs(fscale);
            return;
        }
    }
    spArrow3D = 0;
    uiTimeStamp = 0;
    pSource = 0;
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_LoadGame

// @f4 0x1400c24e0  shared/extradata/ExtraDataObjects.cpp:4457
namespace ns_ExtraAttachedArrows3D_DataItem_GetTreeIndex {
// src: RTTI
class NiAVObject;
// src: RTTI
class bhkNPCollisionObject;
// src: RTTI
class BGSProjectile;

// src: symbol map
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class NiAVObject
{
public:
    char Pad00[0x28];
    NiAVObject* m_pkParent;
};

namespace bhkUtilFunctions
{
    // src: PC_PDB_2019 0x141d8ce70
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

// src: PC_PDB_2019 0x1401cee10
int GetCollisionObjectIndexInSceneGraph(NiAVObject* apRoot, bhkNPCollisionObject* apObject, bool abA, bool abB, bool abC);

// src: RTTI
class ExtraAttachedArrows3D
{
public:
    class DataItem
    {
    public:
        bool GetTreeIndex(NiAVObject* ap3DRoot, unsigned short& arusIndex) const;

        NiPointer<NiAVObject> spArrow3D;
        unsigned __int64 uiTimeStamp;
        BGSProjectile* pSource;
    };
};

// src: PC_PDB_2019 0x1400c24e0
bool ExtraAttachedArrows3D::DataItem::GetTreeIndex(NiAVObject* ap3DRoot, unsigned short& arusIndex) const
{
    bool bResult = false;
    if (spArrow3D && ap3DRoot)
    {
        bhkNPCollisionObject* pCollision = bhkUtilFunctions::FindFirstCollisionObject(spArrow3D->m_pkParent);
        int iIndex = GetCollisionObjectIndexInSceneGraph(ap3DRoot, pCollision, true, true, true);
        bResult = iIndex >= 0;
        arusIndex = (unsigned short)iIndex;
    }
    return bResult;
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_GetTreeIndex

// @f4 0x1400c2550  shared/extradata/ExtraDataObjects.cpp:4112
namespace ns_ExtraAttachedArrows3D_CompareImpl {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return ((const T*)Allocator::data)[index]; }
};

class ExtraAttachedArrows3D : public BSExtraData {
public:
    // One stored arrow: 24 bytes, the first two 8-byte values take part in the comparison.
    struct DataItem {
        uint64_t uiKey;
        uint64_t uiValue;
        uint64_t uiReserved;
    };

    BSTArray<DataItem, BSTArrayHeapAllocator> DataArray;
    uint16_t usNextStorage;
    uint16_t usOldestStorage;

private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// Reports whether the arrow list of arCompare holds anything this list does not hold.
// src: PC_PDB_2019 0x1400c2550
bool ExtraAttachedArrows3D::CompareImpl(const BSExtraData& arCompare) const
{
    const BSTArray<DataItem, BSTArrayHeapAllocator>& arCompareArray = ((const ExtraAttachedArrows3D&)arCompare).DataArray;
    const BSTArray<DataItem, BSTArrayHeapAllocator>& arThisArray = DataArray;
    uint32_t count = arThisArray.size;
    bool same = false;
    if (arCompareArray.size == count) {
        same = true;
        for (uint32_t i = 0; i < count && same; i++) {
            same = arThisArray[i].uiKey == arCompareArray[i].uiKey &&
                   arThisArray[i].uiValue == arCompareArray[i].uiValue;
        }
    }
    return !same;
}
}   // namespace ns_ExtraAttachedArrows3D_CompareImpl

// @f4 0x1400c25d0  shared/extradata/ExtraDataObjects.cpp:4476
namespace ns_ExtraAlphaCutoff_CompareImpl {
struct S_25d0 {
    char pad[0x18];
    uint8_t b18;
    uint8_t b19;
};

bool ExtraAlphaCutoff_CompareImpl(S_25d0* a, S_25d0* arCompare)
{
    return arCompare->b18 != a->b18 || arCompare->b19 != a->b19;
}
}   // namespace ns_ExtraAlphaCutoff_CompareImpl

// @f4 0x1400c25f0  shared/extradata/ExtraDataObjects.cpp:4484
bool ExtraHorse_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400c2600  shared/extradata/ExtraDataObjects.cpp:4491
bool ExtraForcedTarget_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400c2610  shared/extradata/ExtraDataObjects.cpp:4498
bool ExtraForcedLandingMarker_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}

// @f4 0x1400c2620  shared/extradata/ExtraDataObjects.cpp:2756
struct S_2620 {
    char pad[0x18];
    uint16_t w18;
    uint32_t d1c;
};

bool ExtraUniqueID_CompareImpl(S_2620* a, S_2620* b)
{
    bool ret = false;
    if (b->w18 != a->w18)
        return true;
    if (b->d1c != a->d1c)
        ret = true;
    return ret;
}

// @f4 0x1400c2650  shared/extradata/ExtraDataObjects.cpp:836
namespace ns_ExtraFlags_LoadGame {
class BGSLoadFormBuffer;
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* a, void* b, uint32_t c, uint32_t d);

    struct ExtraFlags { char pad[0x18]; uint32_t flags;
    void LoadGame(BGSLoadFormBuffer* arg);
};

void ExtraFlags::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (char*)this + 0x18, 4, 4);
    flags &= 0xfffffffd;
}
}   // namespace ns_ExtraFlags_LoadGame

// @f4 0x1400c2680  shared/extradata/ExtraDataObjects.cpp:846
namespace ns_ExtraFlags_SaveGame {
struct BGSSaveFormBuffer;
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t requiredCapacity);

struct BGSSaveFormBuffer
{
    void* dispatchTable;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void WriteFlags(uint32_t flags)
    {
        uint32_t nextPosition = iBufferPosition + sizeof(flags);
        if (nextPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, nextPosition);
        memcpy(Buffer + iBufferPosition, &flags, sizeof(flags));
        iBufferPosition = nextPosition;
    }
};

struct ExtraFlags
{
    void* dispatchTable;
    ExtraFlags* pNext;
    uint8_t type;
    uint32_t recordFlags;
    uint32_t uiFlags;

    void ExtraFlags_SaveGame(BGSSaveFormBuffer& buffer);
};

void ExtraFlags::ExtraFlags_SaveGame(BGSSaveFormBuffer& apSaveGameBuffer)
{
    const uint32_t transientFlag = 1u << 1;
    uiFlags &= ~transientFlag;
    apSaveGameBuffer.WriteFlags(uiFlags);
}
}   // namespace ns_ExtraFlags_SaveGame

// @f4 0x1400c26e0  shared/extradata/ExtraDataObjects.cpp:4890
namespace ns_ExtraRefrPath_ctor {
class BSExtraData;
class ExtraRefrPath {
public:
    virtual ~ExtraRefrPath();
    BSExtraData* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint32_t unk14;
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
    uint32_t field68;
};

ExtraRefrPath* ExtraRefrPath_ctor(ExtraRefrPath* self)
{
    self->unk08 = nullptr;
    self->type12 = 0xa1;
    self->ExtraRefrPath::ExtraRefrPath();
    self->unk10 = 0;
    self->field68 = 0;
    return self;
}
}   // namespace ns_ExtraRefrPath_ctor

// @f4 0x1400c3780  shared/extradata/ExtraDataObjects.cpp:5139
namespace ns_ExtraRefrPath_LoadGame {
class BGSLoadFormBuffer;
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

enum PATH_TYPE  // src: PDB 1.10.155
{
    PATH_TYPE_Path = 0,
    PATH_TYPE_Rotate = 1
};

struct ExtraRefrPath  // src: PDB 1.10.155
{
    unsigned char base[0x18];  // BSExtraData
    NiPoint3 StartPos;         // src: PDB 1.10.155
    NiPoint3 StartTangent;     // src: PDB 1.10.155
    NiPoint3 StartEuler;       // src: PDB 1.10.155
    NiPoint3 GoalPos;          // src: PDB 1.10.155
    NiPoint3 GoalTangent;      // src: PDB 1.10.155
    NiPoint3 GoalEuler;        // src: PDB 1.10.155
    float fSpeed;              // src: PDB 1.10.155
    float fMaxRotSpeed;        // src: PDB 1.10.155
    float fCurrentParameter;   // src: PDB 1.10.155
    PATH_TYPE eType;           // src: PDB 1.10.155

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// ExtraRefrPath::LoadGame  // src: PDB 1.10.155
// Restores the reference path from a save-game buffer.
void ExtraRefrPath::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    ExtraRefrPath* apThis = this;
    unsigned int itype;

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartPos, sizeof(apThis->StartPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartTangent, sizeof(apThis->StartTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartEuler, sizeof(apThis->StartEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalPos, sizeof(apThis->GoalPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalTangent, sizeof(apThis->GoalTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalEuler, sizeof(apThis->GoalEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fSpeed, sizeof(apThis->fSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fMaxRotSpeed, sizeof(apThis->fMaxRotSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fCurrentParameter, sizeof(apThis->fCurrentParameter), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &itype, sizeof(itype), sizeof(float));
    apThis->eType = (PATH_TYPE)itype;
}
}   // namespace ns_ExtraRefrPath_LoadGame

// @f4 0x1400c3890  shared/extradata/ExtraDataObjects.cpp:5158
namespace ns_ExtraRefrPath_SaveGame {
// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};


// src: PC_PDB_2019 (ExtraRefrPath)
class ExtraRefrPath : public BSExtraData
{
public:
    // src: PC_PDB_2019 (ExtraRefrPath::PATH_TYPE)
    enum PATH_TYPE
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    NiPoint3 StartPos;          // 18
    NiPoint3 StartTangent;      // 24
    NiPoint3 StartEuler;        // 30
    NiPoint3 GoalPos;           // 3c
    NiPoint3 GoalTangent;       // 48
    NiPoint3 GoalEuler;         // 54
    float fSpeed;               // 60
    float fMaxRotSpeed;         // 64
    float fCurrentParameter;    // 68
    PATH_TYPE eType;            // 6c
};

// src: PC_PDB_2019 0x1400c3890
void ExtraRefrPath::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(StartPos);
    apSaveGameBuffer->Write(StartTangent);
    apSaveGameBuffer->Write(StartEuler);
    apSaveGameBuffer->Write(GoalPos);
    apSaveGameBuffer->Write(GoalTangent);
    apSaveGameBuffer->Write(GoalEuler);
    apSaveGameBuffer->Write(fSpeed);
    apSaveGameBuffer->Write(fMaxRotSpeed);
    apSaveGameBuffer->Write(fCurrentParameter);
    int32_t itype = eType;
    apSaveGameBuffer->Write(itype);
}
}   // namespace ns_ExtraRefrPath_SaveGame

// @f4 0x1400c3ae0  shared/extradata/ExtraDataObjects.cpp:4877
namespace ns_ExtraDecalGroup_ctor {
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDecalGroup : BSExtraData { void* group; ExtraDecalGroup(); virtual ~ExtraDecalGroup(); };
ExtraDecalGroup::ExtraDecalGroup() : BSExtraData(0xa2), group(0) {}
}   // namespace ns_ExtraDecalGroup_ctor

// @f4 0x1400c3ba0  shared/extradata/ExtraDataObjects.cpp:5313
namespace ns_ExtraCellWaterEnvMap_CompareImpl {
// src: reasoned name

void* TESTexture_CompareComponent(void*, void*);

void* ExtraCellWaterEnvMap_CompareImpl(char* rcx, char* arCompare)
{
    return TESTexture_CompareComponent(rcx + 24, arCompare + 24);
}
}   // namespace ns_ExtraCellWaterEnvMap_CompareImpl

// @f4 0x1400c3c20  shared/extradata/ExtraDataObjects.cpp:5174
namespace ns_ExtraInteraction_ctor {
extern "C" {
extern unsigned char ExtraInteraction_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void* BSTArrayHeapAllocator_ctor(void*, const void*);
void* BSTArrayBase_ctor(void*);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
}

struct BSTSmartPointerIntrusiveRefCount {};

struct RefrInteraction {
    uint8_t pad0[8];
    volatile long refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        ptr = other.ptr;
        if (other.ptr != nullptr)
            _InterlockedIncrement(&other.ptr->refCount);
        return *this;
    }
};

struct InteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

struct Functor {
    void* vtable;
    void* allocator;
};

class BSExtraData;
struct ExtraInteraction {
    void* vtable;
    BSExtraData* field8;
    uint16_t field10;
    uint8_t field12;
    uint8_t pad13[5];
    InteractionArray InteractionsA;
};

ExtraInteraction* ExtraInteraction_ctor(ExtraInteraction* thisPtr, const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction)
{
    InteractionArray* interactions = (InteractionArray*)((uint8_t*)thisPtr + 0x18);
    thisPtr->field8 = nullptr;
    thisPtr->field10 = 0;
    thisPtr->field12 = 0xa9;
    thisPtr->vtable = ExtraInteraction_vftable;

    BSTArrayHeapAllocator_ctor(interactions, &arspInteraction);
    BSTArrayBase_ctor(&interactions->size);

    uint32_t capacity = interactions->capacity;
    Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = interactions;

    uint32_t index = BSTArrayBase_AddUninitialized(&interactions->size, &functor, capacity, (uint32_t)sizeof(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>));
    if (index != 0xffffffffu)
    {
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>* slot =
            ((BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>*)interactions->data) + index;
        if (slot != nullptr)
        {
            *slot = arspInteraction;
        }
    }
    return thisPtr;
}
}   // namespace ns_ExtraInteraction_ctor

// @f4 0x1400c3ce0  shared/extradata/ExtraDataObjects.cpp:5202
struct Localm18;
struct ExtraInteraction;
struct Local18;

struct Localm18
{
	void* p0;
	void* p8;
};

struct ExtraInteraction
{
	char pad00[0x18];
	Member18_Object k18;
    unsigned char ShouldSave(unsigned __int64 auiArg1);
};

struct Local18
{
	unsigned char u0;
};

void BSTArray_ForEach_lambda_4842ca24(void*, void*);

unsigned char ExtraInteraction::ShouldSave(unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Local18 kLocal18;
	if (auiArg1)
	{
	kLocalm18.p0 = &auiArg1;
	kLocal18.u0 = 1;
	kLocalm18.p8 = &kLocal18;
	BSTArray_ForEach_lambda_4842ca24(&k18, &kLocalm18);
	return (unsigned char)kLocal18.u0;
	}
	return 0;
}

// @f4 0x1400c3d30  shared/extradata/ExtraDataObjects.cpp:5223
uint64_t RefrInteraction_SaveGame(uint64_t);

void ExtraInteraction_SaveGame(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x28);
    if (!(value1 <= 0)) {
        const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(value61);
        RefrInteraction_SaveGame(value101);
    }
}

// @f4 0x1400c3d50  shared/extradata/ExtraDataObjects.cpp:5233
namespace ns_ExtraInteraction_LoadGame {
class BGSLoadFormBuffer;
extern "C" void RefrInteraction_LoadGame(void* buffer);
// src: PC_PDB_2019 0x1400c3d50
void ExtraInteraction_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) { RefrInteraction_LoadGame(apLoadGameBuffer); }
}   // namespace ns_ExtraInteraction_LoadGame

// @f4 0x1400c3d60  shared/extradata/ExtraDataObjects.cpp:5241
namespace ns_ExtraInteraction_FinishLoadGame {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Context;

struct RefrInteraction
{
    virtual void DeleteThis(int flags);
    volatile long refCount;     // 0x08
    uint32_t pad;
    uint32_t hActor;                // 0x10
};

uint32_t* Actor_GetActorHandle(Context* context, uint32_t* out);
void RefrInteraction_FinishLoadGame(RefrInteraction* item);

struct ExtraInteraction
{
    char pad00[0x18];
    RefrInteraction** InteractionsA_pBuffer;     // 0x18
    char pad20[8];
    uint32_t InteractionsA_iSize;             // 0x28

    void ExtraInteraction_FinishLoadGame(Context* context);
};

void ExtraInteraction::ExtraInteraction_FinishLoadGame(Context* apActor)
{
    if (InteractionsA_iSize > 0) {
        RefrInteraction* item = InteractionsA_pBuffer[0];
        if (item)
            _InterlockedIncrement(&item->refCount);
        if (apActor && item) {
            uint32_t tmp;
            uint32_t id = item->hActor;
            if (*Actor_GetActorHandle(apActor, &tmp) == id)
                RefrInteraction_FinishLoadGame(item);
        }
        if (item && AtomicDecrement(&item->refCount) == 0)
            item->DeleteThis(1);
    }
}
}   // namespace ns_ExtraInteraction_FinishLoadGame

// @f4 0x1400c3df0  shared/extradata/ExtraDataObjects.cpp:5180
// src: reasoned name
bool CompareArrayEntryMismatches(const uint8_t* left, const uint8_t* right)
{
    const BSTArrayBase* leftArray = reinterpret_cast<const BSTArrayBase*>(left + 0x28);
    const BSTArrayBase* rightArray = reinterpret_cast<const BSTArrayBase*>(right + 0x28);
    const uint32_t count = leftArray->size;

    if (count == rightArray->size) {
        const BSTArrayHeapAllocator* leftAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(left + 0x18);
        const BSTArrayHeapAllocator* rightAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(right + 0x18);

        bool different = true;
        for (uint32_t i = 0; i < count; ++i) {
            if (!different)
                break;

            const uint64_t* rightItems = static_cast<const uint64_t*>(rightAllocator->data);
            const uint64_t* leftItems = static_cast<const uint64_t*>(leftAllocator->data);
            different = leftItems[i] != rightItems[i];
        }
        return different;
    }

    return false;
}

// @f4 0x1400c3e40  shared/extradata/ExtraDataObjects.cpp:5323
namespace ns_ExtraWaterData_ctor {
class RefTarget
{
public:
    virtual ~RefTarget() throw();
    volatile long refCount;
};

class Block;

template <class T>
class NiPointer
{
public:
    NiPointer(T* p) throw() : object(p) { if (object) _InterlockedIncrement((long*)&object->refCount); }
    ~NiPointer() throw();
    T* object;
};

class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
    ExtraWaterData(RefTarget* water) throw();
    virtual ~ExtraWaterData() throw();

    NiPointer<RefTarget> ref;      // 0x18
    Block* block;        // 0x20
};

ExtraWaterData::ExtraWaterData(RefTarget* apWater) throw()
    : BSExtraData(0xaa), ref(apWater), block(0)
{
}
}   // namespace ns_ExtraWaterData_ctor

// @f4 0x1400c3e80  shared/extradata/ExtraDataObjects.cpp:5328
namespace ns_ExtraWaterData_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class BGSWaterUpdateI
{
public:
	virtual ~BGSWaterUpdateI() throw();
	volatile long refCount;
};

// Stand-in for the owned block; its destructor is BSCurrent_ActionArray_dtor.
class ActionArray
{
public:
	~ActionArray() throw();

	static void operator delete(void* memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
	}

	char data[16];
};

class BSExtraData
{
public:
	virtual ~BSExtraData() throw() {}
	char pad08[0x18 - 8];
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
	virtual ~ExtraWaterData() throw();

	BGSWaterUpdateI* ref;      // 0x18
	ActionArray* block;    // 0x20
};

ExtraWaterData::~ExtraWaterData() throw()
{
	delete block;
	BGSWaterUpdateI* r = ref;
	if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
		delete r;
}
}   // namespace ns_ExtraWaterData_dtor

// @f4 0x1400c3f10  shared/extradata/ExtraDataObjects.cpp:5334
namespace ns_ExtraWaterData_CompareImpl {
// src: PC_PDB_2019 0x1400c3f10

// The water-current actions of a cell: a block of 16-byte vectors, the block's capacity and its element count.
struct ActionArray {
    __m128* pBuffer;         // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiEffectiveSize;       // 0x0c
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    BSExtraData* pNext;        // 0x08
    uint16_t usFlags;          // 0x10
    uint8_t cEtype;            // 0x12
};

class ExtraWaterData : public BSExtraData {
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    void* spWater;                        // 0x18 (BSTSmartPointer<BGSWaterUpdateI>)
    ActionArray* pCurrentArray;      // 0x20
};

// True when the two components hold different water currents: no array on one side only, a different element
// count, or any action vector whose bytes differ.
bool ExtraWaterData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraWaterData& other = (const ExtraWaterData&)arCompare;
    bool bDiff = false;
    if (!pCurrentArray || !other.pCurrentArray) {
        if (pCurrentArray || other.pCurrentArray)
            bDiff = true;
    } else if (pCurrentArray->uiEffectiveSize != other.pCurrentArray->uiEffectiveSize) {
        bDiff = true;
    } else {
        for (uint32_t i = 0; !bDiff && i < pCurrentArray->uiEffectiveSize; ++i) {
            __m128 vec = pCurrentArray->pBuffer[i];
            __m128 vcomp = other.pCurrentArray->pBuffer[i];
            bDiff = memcmp(&vec, &vcomp, sizeof(vec)) ? 1 : bDiff;
        }
    }
    return bDiff;
}
}   // namespace ns_ExtraWaterData_CompareImpl

// @f4 0x1400c4000  shared/extradata/ExtraDataObjects.cpp:5378
namespace ns_ExtraGroupConstraint_ctor_ExtraDataObjects {
struct ExtraGroupConstraint;

class BSExtraData;
struct ExtraGroupConstraint
{
    void* m0; // +0x0
    BSExtraData* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned char m12; // +0x12
    uint8_t pad13[0x5];
    int iConstraintType; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    float m40; // +0x40
    float m44; // +0x44
    unsigned int uiOriginalCollisionGroupB; // +0x48
    float fDynamicMassScaleB; // +0x4c
    ExtraGroupConstraint();
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char ExtraGroupConstraint_vftable[];
void BSFixedString_ctor(void*);

ExtraGroupConstraint::ExtraGroupConstraint()
{
    this->m12 = 0xae;
    (&this->m0)[0] = ExtraGroupConstraint_vftable;
    this->m8 = 0;
    this->m10 = 0;
    this->iConstraintType = 0;
    this->m1c = BSUntypedPointerHandle_21_5_hNull;
    BSFixedString_ctor(&this->m20);
    BSFixedString_ctor(&this->m28);
    this->m30 = NiPoint3_ZERO;
    this->m34 = NiPoint3_ZERO_y;
    this->m38 = NiPoint3_ZERO_z;
    this->m3c = NiPoint3_ZERO;
    this->m40 = NiPoint3_ZERO_y;
    (&this->m44)[0] = NiPoint3_ZERO_z;
    this->uiOriginalCollisionGroupB = 0;
    this->fDynamicMassScaleB = 1.0f;
}
}   // namespace ns_ExtraGroupConstraint_ctor_ExtraDataObjects

// @f4 0x1400c40b0  shared/extradata/ExtraDataObjects.cpp:5401
namespace ns_ExtraGroupConstraint_ctor_int {
extern uint8_t ExtraGroupConstraint_vftable;

void BSFixedString_ctor_2(void* destination, const void* source);

struct BSFixedString
{
    void* pData;
};

struct NiPoint3
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct ExtraGroupConstraint
{
    void* vtable;
    uint64_t pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    uint8_t unk13;
    uint16_t unk14;
    uint16_t unk16;
    uint32_t iConstraintType;
    uint32_t hEntityB;
    BSFixedString AttachNodeNameA;
    BSFixedString AttachNodeNameB;
    NiPoint3 ConstraintOffsetA;
    NiPoint3 ConstraintOffsetB;
    uint32_t uiOriginalCollisionGroupB;
    float fDynamicMassScaleB;
};

ExtraGroupConstraint* ExtraGroupConstraint_ctor(ExtraGroupConstraint* object, int aiConstraintType,
                                         const uint32_t* ahEntityB, const void* arAttachNodeNameA,
                                         const void* arAttachNodeNameB,
                                         const NiPoint3& arConstraintOffsetA,
                                         const NiPoint3& arConstraintOffsetB,
                                         uint32_t auiOriginalCollisionGroupB, float afDynamicMassScaleB)
{
    object->iConstraintType = aiConstraintType;
    object->cEtype = 0xae;
    object->pNext = 0;
    object->usFlags = 0;
    object->vtable = &ExtraGroupConstraint_vftable;
    object->hEntityB = *ahEntityB;

    BSFixedString_ctor_2(&object->AttachNodeNameA, arAttachNodeNameA);
    BSFixedString_ctor_2(&object->AttachNodeNameB, arAttachNodeNameB);

    __m128 factorReg = _mm_load_ss(&afDynamicMassScaleB);

    object->ConstraintOffsetA.x = arConstraintOffsetA.x;
    object->ConstraintOffsetA.y = arConstraintOffsetA.y;
    object->ConstraintOffsetA.z = arConstraintOffsetA.z;
    object->ConstraintOffsetB.x = arConstraintOffsetB.x;
    object->ConstraintOffsetB.y = arConstraintOffsetB.y;
    object->ConstraintOffsetB.z = arConstraintOffsetB.z;
    object->uiOriginalCollisionGroupB = auiOriginalCollisionGroupB;
    ExtraGroupConstraint* result = object;
    _mm_store_ss(&object->fDynamicMassScaleB, factorReg);
    return result;
}
}   // namespace ns_ExtraGroupConstraint_ctor_int

// @f4 0x1400c4150  shared/extradata/ExtraDataObjects.cpp:5408
namespace ns_ExtraGroupConstraint_LoadGame {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadStringA_BSFixedString(uint64_t, uint64_t);

uint64_t ExtraGroupConstraint_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x18, 4, 4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self + 0x1c);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, self + 0x20);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, self + 0x28);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x30, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x3c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x48, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x4c, 4, 4);
}
}   // namespace ns_ExtraGroupConstraint_LoadGame

// @f4 0x1400c4200  shared/extradata/ExtraDataObjects.cpp:5422
namespace ns_ExtraGroupConstraint_SaveGame {
// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};


// src: PC_PDB_2019 (ExtraGroupConstraint)
class ExtraGroupConstraint : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    int32_t iConstraintType;                // 18
    ObjectRefHandle hEntityB;               // 1c
    BSFixedString AttachNodeNameA;          // 20
    BSFixedString AttachNodeNameB;          // 28
    NiPoint3 ConstraintOffsetA;             // 30
    NiPoint3 ConstraintOffsetB;             // 3c
    uint32_t uiOriginalCollisionGroupB;     // 48
    float fDynamicMassScaleB;               // 4c
};

// src: PC_PDB_2019 0x1400c4200
void ExtraGroupConstraint::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(iConstraintType);
    RefPointer entity = LookupRef(hEntityB);
    apSaveGameBuffer->SaveFormID(entity.m_pointer, 0);
    if (entity.m_pointer)
        entity.m_pointer->DecRefCount();
    apSaveGameBuffer->SaveString(AttachNodeNameA.QString(), 0);
    apSaveGameBuffer->SaveString(AttachNodeNameB.QString(), 0);
    apSaveGameBuffer->Write(ConstraintOffsetA);
    apSaveGameBuffer->Write(ConstraintOffsetB);
    apSaveGameBuffer->Write(uiOriginalCollisionGroupB);
    apSaveGameBuffer->Write(fDynamicMassScaleB);
}
}   // namespace ns_ExtraGroupConstraint_SaveGame

// @f4 0x1400c43c0  shared/extradata/ExtraDataObjects.cpp:5436
// Does nothing (an empty override or callback).
void ExtraGroupConstraint_FinishLoadGame()
{
}

// @f4 0x1400c43d0  shared/extradata/ExtraDataObjects.cpp:5443
// Does nothing (an empty override or callback).
void ExtraGroupConstraint_Revert()
{
}

// @f4 0x1400c43e0  shared/extradata/ExtraDataObjects.cpp:5451
// Does nothing (an empty override or callback).
void ExtraGroupConstraint_ConfigureConstraint()
{
}

// @f4 0x1400c43f0  shared/extradata/ExtraDataObjects.cpp:5464
namespace ns_ExtraScriptedAnimDependence_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ArrayStorage();
};

struct ArrayLength
{
    uint32_t count;

    ArrayLength();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayLength* BSTArrayBase_ctor(ArrayLength* length);

inline ArrayStorage::ArrayStorage()
{
    BSTArrayHeapAllocator_ctor(this);
}

inline ArrayLength::ArrayLength()
{
    BSTArrayBase_ctor(this);
}

struct __declspec(novtable) ExtraRecord
{
    virtual void Release();
    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;

    explicit ExtraRecord(uint8_t recordType)
    {
        type = recordType;
        next = 0;
        flags = 0;
    }
};

struct DependencyArray
{
    ArrayStorage storage;
    ArrayLength length;
};

struct ExtraScriptedAnimDependence : ExtraRecord
{
    virtual void Release();
    DependencyArray dependencies;

    ExtraScriptedAnimDependence() : ExtraRecord(0xaf) {}
    ExtraScriptedAnimDependence* ExtraScriptedAnimDependence_ctor();
};

ExtraScriptedAnimDependence* ExtraScriptedAnimDependence::ExtraScriptedAnimDependence_ctor()
{
    this->ExtraScriptedAnimDependence::ExtraScriptedAnimDependence();
    return this;
}
}   // namespace ns_ExtraScriptedAnimDependence_ctor

// @f4 0x1400c44a0  shared/extradata/ExtraDataObjects.cpp:5476
namespace ns_ExtraScriptedAnimDependence_LoadGame {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct IAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);


// The base of every form.  src: RTTI (TESForm), modding community (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // src: f4decomp_symbols.json (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low ten bits of its count are references.  src: RTTI (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t QRefCount() const { return refCount & 0x3ff; }

    uint32_t refCount;
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.  src: PC_PDB_2019 0x1400c44a0 (BSPointerHandle<TESObjectREFR>)
struct Unknown_Handle {
    Unknown_Handle() {}

    uint32_t handle;
};

// The handle that points at nothing.
extern Unknown_Handle BSUntypedPointerHandle_21_5_hNull;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle.  src: f4decomp_symbols.json
Unknown_Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apObject);

// The handle of an object; the null handle when the object is being destroyed.
inline Unknown_Handle Unknown_GetHandle(TESObjectREFR* apObject)
{
    if (apObject && apObject->QRefCount() == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apObject);
}

// A reference and the value saved with it.  src: PC_PDB_2019 ExtraScriptedAnimDependence (BSTTuple)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Handle& first, uint32_t second) : first(first), second(second) {}
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    Unknown_Handle first;
    uint32_t second;
};

// A BSTArray of tuples on the heap allocator.
struct Unknown_Array {
public:
    void SetAllocSize(uint32_t count)
    {
        IAllocatorFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, sizeof(Unknown_Tuple));
    }

    void Add(const Unknown_Tuple& item)
    {
        IAllocatorFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(allocator.data) + index) Unknown_Tuple(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The value read with each reference.
extern uint32_t uicount;


// src: PC_PDB_2019 0x1400c44a0
class ExtraScriptedAnimDependence : public BSExtraData {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_Array DependentManagerA;
};

// Reads the references this one depends on from a saved game.
// src: PC_PDB_2019 0x1400c44a0
void ExtraScriptedAnimDependence::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uinumDependent = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumDependent, 4, 4);
    DependentManagerA.SetAllocSize(uinumDependent);
    uicount = 0;
    for (uint32_t i = 0; i < uinumDependent; ++i) {
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(formID));
        Unknown_Handle refHandle = Unknown_GetHandle(ref);
        Unknown_Handle handle = refHandle;
        apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
        DependentManagerA.Add(Unknown_Tuple(handle, uicount));
    }
}
}   // namespace ns_ExtraScriptedAnimDependence_LoadGame

// @f4 0x1400c4750  shared/extradata/ExtraDataObjects.cpp:5504
namespace ns_ExtraScriptedAnimDependence_Revert {
// src: PC_PDB_2019 0x1400c4750

struct BSTSmartPointerIntrusiveRefCount {};

template <int N, int M>
class BSUntypedPointerHandle {};


struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {}
};

template <class T, class P>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class TESObjectREFR;
class BSAnimationGraphManager;

class IAnimationGraphManagerHolder {
public:
    virtual void v0() throw();
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual bool GetAnimationGraphManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& out) throw();
};

class TESObjectREFR {
public:
    unsigned char pad0[0x20];
    RefCountedBase m_refObject;
    unsigned char pad1[0x48 - 0x30];
    IAnimationGraphManagerHolder m_graphManagerHolder;
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    RefCountedBase* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(RefCountedBase*))rc->vtbl[1])(rc);
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

class BSAnimationGraphManager {
public:
    bool RemoveDependentManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const& manager) throw();
};

struct DependentManagerEntry {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    unsigned int value;
};

struct RefrRef {
    TESObjectREFR* p;
};

class ExtraScriptedAnimDependence {
public:
    unsigned char pad0[0x18];
    DependentManagerEntry* DependentManagerA;
    unsigned char pad1[0x28 - 0x20];
    unsigned int DependentManagerACount;
    void Revert(TESObjectREFR& arRef) throw();
};

void ExtraScriptedAnimDependence::Revert(TESObjectREFR& arRef) throw()
{
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spselfManager;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spdependentManager;

    if (arRef.m_graphManagerHolder.GetAnimationGraphManager(spselfManager)) {
        unsigned int i = 0;
        if (DependentManagerACount > 0) {
            do {
                NiPointer<TESObjectREFR> spdependentRefr;
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle =
                    DependentManagerA[i].handle;
                spdependentRefr.m_pObject = 0;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spdependentRefr);
                RefrRef refr = { spdependentRefr.m_pObject };
                if (refr.p) {
                    if (refr.p->m_graphManagerHolder.GetAnimationGraphManager(spdependentManager))
                        spselfManager.ptr->RemoveDependentManager(spdependentManager);
                    releaseRefr(refr.p);
                }
                ++i;
            } while (i < DependentManagerACount);
        }
    }
}
}   // namespace ns_ExtraScriptedAnimDependence_Revert

// @f4 0x1400c4860  shared/extradata/ExtraDataObjects.cpp:5519
namespace ns_ExtraScriptedAnimDependence_FinishLoadGame {
struct BSAnimationGraphManager
{
    virtual void unk00(int flags);
    long uiRefCount;
};

struct IAnimationGraphManagerHolder
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool unk20(BSAnimationGraphManager*& manager);
};

struct NiRefObject
{
    virtual void unk00();
    virtual void unk08();
    long m_uiRefCount;
};

struct ReferenceObject
{
    char unk00[0x20];
    NiRefObject handleRef;
    char unk30[0x18];
    IAnimationGraphManagerHolder provider;
};

struct TESObjectREFR
{
    char unk00[0x48];
    IAnimationGraphManagerHolder provider;
};

struct ExtraScriptedAnimDependence
{
    char unk00[0x18];
    uint64_t* DependentManagerA_pBuffer;
    char unk20[0x08];
    uint32_t DependentManagerA_iSize;
    void FinishLoadGame(TESObjectREFR& holder);
};

struct ReferenceSlot
{
    ReferenceObject* pointer;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint64_t* handle, ReferenceObject*& reference);
bool BSAnimationGraphManager_AddDependentManager(BSAnimationGraphManager* self, BSAnimationGraphManager** dependent, bool add);

static inline void ReleaseManager(BSAnimationGraphManager* manager)
{
    if (manager != 0 && _InterlockedDecrement(&manager->uiRefCount) == 0)
        manager->unk00(1);
}

// src: PC_PDB_2019 0x1400c4860
void ExtraScriptedAnimDependence::FinishLoadGame(TESObjectREFR& holder)
{
    ReferenceSlot spdependentRefr;
    BSAnimationGraphManager* spselfManager = 0;
    BSAnimationGraphManager* dependentManager = 0;

    if (holder.provider.unk20(spselfManager))
    {
        uint32_t index = 0;
        if (index < DependentManagerA_iSize)
        {
            do
            {
                spdependentRefr.pointer = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&DependentManagerA_pBuffer[index], spdependentRefr.pointer);
                ReferenceObject* refr = spdependentRefr.pointer;
                if (refr != 0)
                {
                    if (refr->provider.unk20(dependentManager))
                        BSAnimationGraphManager_AddDependentManager(spselfManager, &dependentManager, true);

                    NiRefObject* handleRef = &refr->handleRef;
                    long remaining = _InterlockedExchangeAdd(&handleRef->m_uiRefCount, -1);
                    if ((remaining - 1) & 0x3ff)
                    {
                    }
                    else
                    {
                        handleRef->unk08();
                    }
                }
                ++index;
            } while (index < DependentManagerA_iSize);
        }
    }

    ReleaseManager(dependentManager);
    ReleaseManager(spselfManager);
}
}   // namespace ns_ExtraScriptedAnimDependence_FinishLoadGame

// @f4 0x1400c4970  shared/extradata/ExtraDataObjects.cpp:5541
namespace ns_ExtraScriptedAnimDependence_AddScriptedDependentManager {
struct Object {
    uint32_t key;
    uint32_t count;
};

struct EntryArray {
    Object* entries;
    uint64_t unk08;
    uint32_t count;
};

struct ExtraScriptedAnimDependence {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    EntryArray DependentManagerA;
    void AddScriptedDependentManager(uint32_t* key);
};

void BSTArray_Add_BSPointerHandle_int(EntryArray* array, uint32_t* key, int flags);

void ExtraScriptedAnimDependence::AddScriptedDependentManager(uint32_t* arHandle)
{
    EntryArray* array = &DependentManagerA;
    uint32_t count = array->count;
    uint32_t found = 0xffffffff;
    uint32_t i = 0;
    while (i < count) {
        if (found != 0xffffffff)
            break;
        if (*arHandle == array->entries[i].key)
            found = i;
        ++i;
    }
    if (found != 0xffffffff) {
        ++array->entries[found].count;
    } else {
        uint32_t localKey = *arHandle;
        BSTArray_Add_BSPointerHandle_int(array, &localKey, 1);
    }
}
}   // namespace ns_ExtraScriptedAnimDependence_AddScriptedDependentManager

// @f4 0x1400c49f0  shared/extradata/ExtraDataObjects.cpp:5552
namespace ns_ExtraScriptedAnimDependence_RemoveScriptedDependentManager {
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    Handle kHandle;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    bool IsEmpty() const { return size == 0; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if (arItem == (*this)[i])
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: modding community (BSExtraData header)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char cType;
};

// src: PC_PDB_2019 (ExtraScriptedAnimDependence layout)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    typedef BSTTuple<BSPointerHandle<TESObjectREFR>, unsigned int> DependentManager;   // the manager and its use count

    bool RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR>& arHandle);

    BSTArray<DependentManager> DependentManagerA;   // 0x18
};

// A manager handle matches the tuple that holds it.
inline bool operator==(const BSPointerHandle<TESObjectREFR>& arHandle, const ExtraScriptedAnimDependence::DependentManager& arEntry)
{
    return arHandle == arEntry.first;
}

// Drops one use of a dependent manager, removing it when unused; true when none remain.
// src: PC_PDB_2019 0x1400c49f0
bool ExtraScriptedAnimDependence::RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR>& arHandle)
{
    const uint32_t uiIndex = DependentManagerA.GetItemIndex(arHandle);
    if (uiIndex != (uint32_t)-1)
    {
        --DependentManagerA[uiIndex].second;
        if (DependentManagerA[uiIndex].second == 0)
            DependentManagerA.RemoveFast(uiIndex);
    }
    return DependentManagerA.IsEmpty();
}
}   // namespace ns_ExtraScriptedAnimDependence_RemoveScriptedDependentManager

// @f4 0x1400c4ab0  shared/extradata/ExtraDataObjects.cpp:5567
namespace ns_ExtraRaceData_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraRaceData : BSExtraData { W<void*> m18; ExtraRaceData(); virtual ~ExtraRaceData(); };
ExtraRaceData::ExtraRaceData() : BSExtraData(0xb1), m18(0) {}
}   // namespace ns_ExtraRaceData_ctor

// @f4 0x1400c4ae0  shared/extradata/ExtraDataObjects.cpp:5572
namespace ns_ExtraRaceData_dtor {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface_4f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char ExtraRaceData_vftable[];
extern unsigned char BSExtraData_vftable[];

void ExtraRaceData_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ExtraRaceData_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<IOTask*>(value231)->Invoke(1);
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value561 == 0)) {
        const uint32_t atomicValue651 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value561)->value));
        if (!(atomicValue651 != 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value561);
            reinterpret_cast<DispatchInterface_4f*>(value561)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSExtraData_vftable);
}
}   // namespace ns_ExtraRaceData_dtor

// @f4 0x1400c4b50  shared/extradata/ExtraDataObjects.cpp:5578
namespace ns_ExtraMagicCaster_ctor {
uint64_t MagicCaster_ctor(uint64_t);

extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraMagicCaster_vftable_BSExtraData[];
extern unsigned char ExtraMagicCaster_vftable_MagicCaster[];

uint64_t ExtraMagicCaster_ctor(uint64_t self)
{
    *reinterpret_cast<uint8_t*>(self + 0x12) = 0x31;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSExtraData_vftable);
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>((self + 0x18) - 0x8) = static_cast<uint16_t>(0);
    MagicCaster_ctor((self + 0x18));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ExtraMagicCaster_vftable_BSExtraData);
    *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(ExtraMagicCaster_vftable_MagicCaster);
    return self;
}
}   // namespace ns_ExtraMagicCaster_ctor

// @f4 0x1400c4bb0  shared/extradata/ExtraDataObjects.cpp:5580
namespace ns_ExtraMagicCaster_dtor {
struct ExtraMagicCaster
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
};
extern void* ExtraMagicCaster_vftable_BSExtraData[];
extern void* ExtraMagicCaster_vftable_MagicCaster[];
void MagicCaster_dtor(void* apThis);
extern void* BSExtraData_vftable[];

void ExtraMagicCaster_dtor(ExtraMagicCaster* apThis)
{
	apThis->pVtable = ExtraMagicCaster_vftable_BSExtraData;
	apThis->pVtable18 = ExtraMagicCaster_vftable_MagicCaster;
	MagicCaster_dtor(&apThis->pVtable18);
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraMagicCaster_dtor

// @f4 0x1400c4bf0  shared/extradata/ExtraDataObjects.cpp:5585
namespace ns_ExtraBendableSplineParams_ctor {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

class BSExtraData
{
public:
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}

    virtual void* DeleteThis(uint32_t flags);

    BSExtraData* next;  // 08
    uint16_t flags;     // 10
    uint8_t type;       // 12
};

class ExtraBendableSplineParams : public BSExtraData
{
public:
    ExtraBendableSplineParams();

    virtual void* DeleteThis(uint32_t flags);

    struct Params
    {
        Params() : unk18(0), thickness(10.0f) {}

        uint32_t unk18;   // 18
        float thickness;  // 1C
    } params;

    NiPoint3 offset;  // 20
    bool unk2C;       // 2C
};

ExtraBendableSplineParams::ExtraBendableSplineParams()  // src: RTTI
    : BSExtraData(0xb4), offset(NiPoint3_ZERO), unk2C(false)
{
}
}   // namespace ns_ExtraBendableSplineParams_ctor

// @f4 0x1400c4ca0  shared/extradata/ExtraDataObjects.cpp:5592
namespace ns_ExtraBendableSplineParams_ParamData_Untilv13_ctor {
struct ParamData_Untilv13;

struct ParamData_Untilv13
{
	unsigned int fSlack;
	unsigned int fThickness;
	float HalfExtents_x;
	float HalfExtents_y;
	float HalfExtents_z;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

ParamData_Untilv13* ExtraBendableSplineParams_ParamData_Untilv13_ctor(ParamData_Untilv13* apThis)
{
	apThis->fSlack = 0;
	apThis->fThickness = 0x41200000;
	apThis->HalfExtents_x = NiPoint3_ZERO;
	apThis->HalfExtents_y = NiPoint3_ZERO_y;
	float v0 = NiPoint3_ZERO_z;
	apThis->HalfExtents_z = v0;
	return apThis;
}
}   // namespace ns_ExtraBendableSplineParams_ParamData_Untilv13_ctor

// @f4 0x1400c4ce0  shared/extradata/ExtraDataObjects.cpp:5599
namespace ns_ExtraBendableSplineParams_ParamData_Untilv24_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A point or a direction in 3D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The point (0, 0, 0).  src: reasoned (.data)
extern NiPoint3 NiPoint3_ZERO;

namespace ExtraBendableSplineParams {
// The spline settings saved before version 24.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ParamData_Untilv24 {
public:
    ParamData_Untilv24();

    uint32_t thickness;
    float slack;
    NiPoint3 halfExtents;
    uint32_t unknown14;
    uint32_t unknown18;
    bool detached;
};

// src: modding community (Buffout 4 PDB)
ParamData_Untilv24::ParamData_Untilv24() : thickness(0), slack(10.0f), halfExtents(NiPoint3_ZERO), unknown14(0), unknown18(0), detached(false)
{
}
}
}   // namespace ns_ExtraBendableSplineParams_ParamData_Untilv24_ctor

// @f4 0x1400c4d30  shared/extradata/ExtraDataObjects.cpp:5605
extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

// src: reasoned name from the default field values.
void* InitializeDefaultParameters(void* parameters)
{
    unsigned char* fields = static_cast<unsigned char*>(parameters);
    *reinterpret_cast<uint32_t*>(fields) = 0;
    *reinterpret_cast<float*>(fields + 4) = 10.0f;
    *reinterpret_cast<float*>(fields + 8) = NiPoint3_ZERO;
    *reinterpret_cast<float*>(fields + 0xc) = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>(fields + 0x10) = NiPoint3_ZERO_z;
    fields[0x14] = 0;
    return parameters;
}

// @f4 0x1400c4d80  shared/extradata/ExtraDataObjects.cpp:5631
namespace ns_ExtraBendableSplineParams_LoadGame {
extern NiPoint3 NiPoint3_ZERO;    // the default spline half extents (a global NiPoint3)


class BGSLoadFormData {
public:
    void* pUnknown;
};

// src: PC_PDB_2019 (class key and bases)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};


// src: RTTI
class ExtraBendableSplineParams : public BSExtraData {
public:
    // src: PC_PDB_2019 (class key; field names reasoned from the layout)
    struct ParamData {
        float fThickness;         // 0x00
        float fDPI;               // 0x04
        NiPoint3 kHalfExtents;    // 0x08
        bool bDetached;           // 0x14
    };

    // The layout saved before version 25.  src: PC_PDB_2019 (class key; inline here, kept copy 0x1400c4ce0)
    struct ParamData_Untilv24 {
        ParamData_Untilv24() : fThickness(0.0f), fDPI(10.0f), kHalfExtents(NiPoint3_ZERO), fUnused14(0.0f), fUnused18(0.0f), bDetached(false) {}

        float fThickness;         // 0x00
        float fDPI;               // 0x04
        NiPoint3 kHalfExtents;    // 0x08
        float fUnused14;          // 0x14
        float fUnused18;          // 0x18
        bool bDetached;           // 0x1c
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ParamData Data;               // 0x18
};

// src: PC_PDB_2019 0x1400c4d80
void ExtraBendableSplineParams::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 25) {
        apLoadGameBuffer->LoadDataEndian(&Data, sizeof(ParamData), 1);
    } else if (apLoadGameBuffer->GetVersion() < 13) {
        apLoadGameBuffer->LoadDataEndian(&Data, offsetof(ParamData, bDetached), 1);
        Data.bDetached = false;
    } else {
        ParamData_Untilv24 oldData;
        apLoadGameBuffer->LoadDataEndian(&oldData, sizeof(ParamData_Untilv24), 1);
        memcpy_s(&Data, offsetof(ParamData, bDetached), &oldData, offsetof(ParamData, bDetached));
        Data.bDetached = oldData.bDetached;
    }
}
}   // namespace ns_ExtraBendableSplineParams_LoadGame

// @f4 0x1400c4e80  shared/extradata/ExtraDataObjects.cpp:5655
namespace ns_ExtraBendableSplineParams_SaveGame {
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* stream, void* data, uint32_t size,
                             uint32_t count, uint32_t flags);

// src: reasoned name from the 24-byte field passed to the stream helper.
void SerializePayload(void* object, void* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, static_cast<uint8_t*>(object) + 0x18, 24, 1, 0);
}
}   // namespace ns_ExtraBendableSplineParams_SaveGame

// @f4 0x1400c5120  shared/extradata/ExtraDataObjects.cpp:5712
namespace ns_ExtraKeywords_RemoveOverride {
// src: PC_PDB_2019 0x1400c5120

class BGSKeyword;

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

struct LockRef {
    BSReadWriteLock* p;
};

extern "C" {
    int KeywordComparator(BGSKeyword const*, void const*);
}

struct KeywordOverride {
    BGSKeyword const* keyword;
    bool enabled;
};

struct KeywordOverrides {
    void* data;
    unsigned int capacity;
    unsigned int reserved;
    unsigned int size;
};

class ExtraKeywords {
    char base[24];
    KeywordOverrides Overrides;
    BSReadWriteLock KeywordLock;
public:
    void RemoveOverride(BGSKeyword const& arKeyword);
};

void ExtraKeywords::RemoveOverride(BGSKeyword const& arKeyword)
{
    LockRef lock = { &KeywordLock };
    lock.p->LockForWrite();
    unsigned int size = Overrides.size;
    int result = -1;
    bool found = false;
    if (size == 0) {
        result = 0;
    } else {
        int lower = 0;
        int upper = (int)size - 1;
        while (lower <= upper && result == -1) {
            unsigned int middle = ((upper - lower) >> 1) + lower;
            KeywordOverride const* item = (KeywordOverride const*)Overrides.data + middle;
            int comparison = KeywordComparator(&arKeyword, item);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                result = middle;
                found = true;
            }
        }
        if (result == -1)
            result = lower;
    }
    unsigned int index = found ? (unsigned int)result : (unsigned int)-1;
    if (index != (unsigned int)-1) {
        if (Overrides.size == 1) {
            if (Overrides.data)
                Overrides.size = 0;
        } else {
            unsigned int count = Overrides.size - index - 1;
            BSTArrayBase* array = (BSTArrayBase*)&Overrides.size;
            array->MoveItems(Overrides.data, index, index + 1, count, 0x10);
            --Overrides.size;
        }
    }
    if (lock.p)
        lock.p->UnlockWrite();
}
}   // namespace ns_ExtraKeywords_RemoveOverride

// @f4 0x1400c5500  shared/extradata/ExtraDataObjects.cpp:5827
namespace ns_ExtraKeywords_Copy {
class BSReadWriteLock
{
public:
    void LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Data
{
    char data[8];
};

void BSTArray_CopyTo_bool(Data* dest, Data* source) throw();

struct ExtraKeywords
{
    char pad00[0x18];
    Data Overrides;            // 0x18
    char pad20[0x30 - 0x20];
    BSReadWriteLock KeywordLock;           // 0x30

    void ExtraKeywords_Copy(ExtraKeywords* other);
};

void ExtraKeywords::ExtraKeywords_Copy(ExtraKeywords* arToCopy)
{
    BSAutoWriteLock guard(&KeywordLock);
    BSTArray_CopyTo_bool(&arToCopy->Overrides, &Overrides);
}
}   // namespace ns_ExtraKeywords_Copy

// @f4 0x1400c5560  shared/extradata/ExtraDataObjects.cpp:5782
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraKeywords_LoadGame {
// ExtraKeywords::LoadGame: reads the saved keyword overrides back into the sorted override array under the write lock.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


// holds a write lock for a scope
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    T GetAt(uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    void Clear()
    {
        if (this->QBuffer())
            size = 0;
    }

    // sets the item count, growing the block when it is too small (the new items are not constructed)
    void SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != size && auiSize > this->QAllocSize())
        {
            bool bResult = !this->QAllocSize() ? this->Allocate(auiSize, sizeof(T)) : this->Reallocate(auiSize, size, 0, 0, sizeof(T));
            if (!bResult)
                return;
        }
        size = auiSize;
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class T, class Compare, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh);
template <class T, class Compare, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh);

// the top level of ArrayQuickSortRecursive, which the game's code inlines here
template <class T, class Compare, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Compare& aCompare)
{
    if (arArray.QSize() > 1)
    {
        uint32_t uiHigh = arArray.QSize() - 1;
        uint32_t uiLow = 0;
        if (uiLow < uiHigh)
        {
            uint32_t uiPivot = ArrayPartitionRecursive<T, Compare, Allocator>(arArray, aCompare, uiLow, uiHigh);
            if (uiPivot > uiLow)
                ArrayQuickSortRecursive<T, Compare, Allocator>(arArray, aCompare, uiLow, uiPivot - 1);
            if (uiPivot < arArray.QSize() - 1)
                ArrayQuickSortRecursive<T, Compare, Allocator>(arArray, aCompare, uiPivot + 1, uiHigh);
        }
    }
}


class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm
{
};

class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& auiFormID);
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiCount);

    // loads a form ID and looks the form up
    template <class T>
    void LoadFormPointer(T*& arpForm)
    {
        uint32_t uiFormID = 0;
        LoadFormID(uiFormID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiFormID));
    }
};


typedef BSTTuple<const BGSKeyword*, bool> KeywordOverride;

// `anonymous namespace'::KeywordComparator
int KeywordComparatorTuple(const KeywordOverride& arLeft, const KeywordOverride& arRight);

class ExtraKeywords : public BSExtraData
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    BSTArray<KeywordOverride, BSTArrayHeapAllocator> Overrides;   // 18
    BSReadWriteLock KeywordLock;                                   // 30
};

// src: PC_PDB_2019 0x1400c5560
void ExtraKeywords::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw()
{
    BSAutoWriteLock kLock(&KeywordLock);
    BSScrapArray<const BGSKeyword*> overrideKeywords(16);
    BSScrapArray<bool> overrideValues(16);
    Overrides.Clear();

    uint32_t uiKeywordCount = apLoadGameBuffer->LoadVariableSizedValue();
    overrideKeywords.SetSize(uiKeywordCount);
    for (uint32_t i = 0; i < uiKeywordCount; ++i)
        apLoadGameBuffer->LoadFormPointer(overrideKeywords[i]);

    uint32_t uiValueCount = apLoadGameBuffer->LoadVariableSizedValue();
    overrideValues.SetSize(uiValueCount);
    for (uint32_t i = 0; i < uiValueCount; ++i)
        apLoadGameBuffer->LoadDataEndian(&overrideValues[i], 1, 1);

    const BSScrapArray<const BGSKeyword*>& kKeywords = overrideKeywords;
    const BSScrapArray<bool>& kValues = overrideValues;
    uint32_t uiCount = kKeywords.QSize() < kValues.QSize() ? kKeywords.QSize() : kValues.QSize();
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        const BGSKeyword* pKeyword = kKeywords.GetAt(i);
        if (pKeyword)
            Overrides.Add(KeywordOverride(pKeyword, kValues.GetAt(i)));
    }
    ArrayQuickSort(Overrides, KeywordComparatorTuple);
}
}   // namespace ns_ExtraKeywords_LoadGame
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400c5b50  shared/extradata/ExtraDataObjects.cpp:5836
namespace ns_ExtraKeywords_CompareImpl {
struct BSReadWriteLock;
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

// The lock that guards the extra data's contents.
struct BSReadWriteLock {
    uint64_t state;
};

// Holds a lock for as long as it lives.
struct LockGuard {
    LockGuard(BSReadWriteLock* lock) throw() : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockGuard() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// One keyword with a flag.
struct KeywordEntry {
    bool operator==(const KeywordEntry& other) const throw() { return keyword == other.keyword && flag == other.flag; }

    void* keyword;
    uint8_t flag;
};

struct KeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    const KeywordEntry& operator[](uint32_t index) const throw() { return static_cast<KeywordEntry*>(data)[index]; }

    bool operator==(const KeywordArray& other) const throw()
    {
        bool equal = false;
        if (other.size == size) {
            equal = true;
            for (uint32_t i = 0; i < size && equal; ++i) {
                equal = (*this)[i] == other[i];
            }
        }
        return equal;
    }
};

// src: RTTI
class ExtraKeywords {
public:
    bool CompareImpl(const ExtraKeywords* other) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    KeywordArray keywords;
    BSReadWriteLock lock;
};

// Whether the two sets of keywords differ.
bool ExtraKeywords::CompareImpl(const ExtraKeywords* arCompare) throw()
{
    LockGuard guard(&lock);
    return !(keywords == arCompare->keywords);
}
}   // namespace ns_ExtraKeywords_CompareImpl

// @f4 0x1400c5bf0  shared/extradata/ExtraDataObjects.cpp:5856
namespace ns_ExtraInstanceData_ctor_ExtraDataObjects {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraInstanceData : BSExtraData { void* m18; W<void*> m20; ExtraInstanceData(); virtual ~ExtraInstanceData(); };
ExtraInstanceData::ExtraInstanceData() : BSExtraData(0xba), m18(0), m20(0) {}
}   // namespace ns_ExtraInstanceData_ctor_ExtraDataObjects

// @f4 0x1400c5c20  shared/extradata/ExtraDataObjects.cpp:5864
namespace ns_ExtraInstanceData_ctor_TESBoundObject {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char ExtraInstanceData_vftable[];

uint64_t ExtraInstanceData_ctor_TESBoundObject(uint64_t self, uint64_t apBase, uint64_t apData)
{
    *reinterpret_cast<uint8_t*>(self + 0x12) = 0xba;
    *reinterpret_cast<uint64_t*>(self + 0x18) = apBase;
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(self + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ExtraInstanceData_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x20) = apData;
    if (apData == 0) {
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apData)->value);
    return self;
}
}   // namespace ns_ExtraInstanceData_ctor_TESBoundObject

// @f4 0x1400c5c60  shared/extradata/ExtraDataObjects.cpp:5868
namespace ns_ExtraInstanceData_Copy {
// src: reasoned name
void AssignReferenceCountedMember(void* destination, const void* apCopy)
{
    uint64_t* dest = static_cast<uint64_t*>(destination);
    const uint64_t* src = static_cast<const uint64_t*>(apCopy);

    dest[3] = src[3];
    uint64_t incoming = src[4];
    uint64_t outgoing = dest[4];

    if (incoming != outgoing) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(incoming + 8));

        dest[4] = incoming;

        if (outgoing && _InterlockedDecrement(reinterpret_cast<long*>(outgoing + 8)) == 0) {
            typedef void (*DeletingDestructor)(void*, unsigned int);
            void* object = reinterpret_cast<void*>(outgoing);
            DeletingDestructor* vtable = *static_cast<DeletingDestructor**>(object);
            vtable[0](object, 1);
        }
    }
}
}   // namespace ns_ExtraInstanceData_Copy

// @f4 0x1400c5cb0  shared/extradata/ExtraDataObjects.cpp:5847
namespace ns_ExtraMaterialSwap_CompareImpl {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraMaterialSwap_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraMaterialSwap_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraMaterialSwap_CompareImpl

// @f4 0x1400c5cd0  shared/extradata/ExtraDataObjects.cpp:5253
namespace ns_ExtraPowerArmor_ctor {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t handle;
};

// The power armor frame a reference belongs to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraPowerArmor : public BSExtraData {
public:
    ExtraPowerArmor();
    ~ExtraPowerArmor();

    ObjectRefHandle frame;
    int32_t index;
    TESRace* data;
    bool loaded;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
ExtraPowerArmor::ExtraPowerArmor() : BSExtraData(0xbb), index(-1), data(0), loaded(false), enabled(true)
{
}
}   // namespace ns_ExtraPowerArmor_ctor

// @f4 0x1400c5dc0  shared/extradata/ExtraDataObjects.cpp:5269
namespace ns_ExtraPowerArmor_LoadGame {
struct BGSLoadFormData
{
    uint32_t iFormID;
};

struct BGSLoadFormBuffer
{
    virtual void Close();
    virtual uint8_t GetVersion();

    const void* Buffer_pBuffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t unknown18;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    BGSLoadFormData formState;
};

struct ExtraPowerArmor
{
    void* virtualFunctions;
    uint64_t pNext;
    uint64_t unknown10;
    uint32_t hArmorFurniture;
    uint64_t pArmorRace;
    uint8_t cState;
    bool bAllowExit;
    void LoadGame(BGSLoadFormBuffer* reader);
};

Actor* BGSLoadFormData_GetActor(BGSLoadFormData* state);
bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadFormBuffer* reader, uint32_t* handle);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* reader, void* destination, uint32_t length, uint32_t count);
void PowerArmor_LoadGame(Actor* actor);

void ExtraPowerArmor::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* actor = BGSLoadFormData_GetActor(&apLoadGameBuffer->formState);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hArmorFurniture);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &cState, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0x10 && apLoadGameBuffer->GetVersion() < 0x3d)
    {
        uint8_t bignore;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bignore, 1, 1);
    }
    bAllowExit = true;
    if (actor && cState == 2)
    {
        PowerArmor_LoadGame(actor);
    }
}
}   // namespace ns_ExtraPowerArmor_LoadGame

// @f4 0x1400c5e70  shared/extradata/ExtraDataObjects.cpp:5295
// Does nothing (an empty override or callback).
void ExtraPowerArmor_FinishLoadGame()
{
}

// @f4 0x1400c5e80  shared/extradata/ExtraDataObjects.cpp:5301
namespace ns_ExtraPowerArmorPreload_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPowerArmorPreload : BSExtraData { void* m18; W<unsigned char> m20; ExtraPowerArmorPreload(); virtual ~ExtraPowerArmorPreload(); };
ExtraPowerArmorPreload::ExtraPowerArmorPreload() : BSExtraData(0xcd), m18(0), m20(0) {}
}   // namespace ns_ExtraPowerArmorPreload_ctor

// @f4 0x1400c5eb0  shared/extradata/ExtraDataObjects.cpp:5306
namespace ns_ExtraPowerArmorPreload_dtor {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface_4f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char ExtraPowerArmorPreload_vftable[];
extern unsigned char BSExtraData_vftable[];

void ExtraPowerArmorPreload_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ExtraPowerArmorPreload_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<IOTask*>(value231)->Invoke(1);
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value561 == 0)) {
        const uint32_t atomicValue651 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value561)->value));
        if (!(atomicValue651 != 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value561);
            reinterpret_cast<DispatchInterface_4f*>(value561)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSExtraData_vftable);
}
}   // namespace ns_ExtraPowerArmorPreload_dtor

// @f4 0x1400c5f20  shared/extradata/ExtraDataObjects.cpp:5874
namespace ns_ExtraInputEnableLayer_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraInputEnableLayer : BSExtraData { W<void*> m18; ExtraInputEnableLayer(); virtual ~ExtraInputEnableLayer(); };
ExtraInputEnableLayer::ExtraInputEnableLayer() : BSExtraData(0xbd), m18(0) {}
}   // namespace ns_ExtraInputEnableLayer_ctor

// @f4 0x1400c5f50  shared/extradata/ExtraDataObjects.cpp:5881
namespace ns_ExtraInputEnableLayer_SaveGame {
// src: PC_PDB_2019 0x1400c5f50 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (members, QLayerID, the static uiInvalidLayerIDC; its value from the game's code)
class BSInputEnableLayer
{
public:
    static const unsigned int uiInvalidLayerIDC = 0xFFFFFFFF;

    unsigned int QLayerID() const { return uiLayerID; }

private:
    unsigned int uiLayerID;
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (member, operator!, operator->)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    bool operator!() const { return pPtr == 0; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base, member, SaveGame; the size, 0x20)
class ExtraInputEnableLayer : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pLayer;
};

// Saves the invalid id when the extra data holds no layer, else the layer's id (the game lays the empty case out
// first). The metadata argument is unused by this write and the game's code shows no value for it: written 0.
void ExtraInputEnableLayer::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int uilayerID = !pLayer ? BSInputEnableLayer::uiInvalidLayerIDC : pLayer->QLayerID();
    apSaveGameBuffer->SaveData(&uilayerID, sizeof(uilayerID), 0);
}
}   // namespace ns_ExtraInputEnableLayer_SaveGame

// @f4 0x1400c5fb0  shared/extradata/ExtraDataObjects.cpp:5889
namespace ns_ExtraInputEnableLayer_LoadGame {
class BGSLoadFormBuffer;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BGSLoadGameBuffer_LoadDataEndian(void* source, int* out, int unused, int size);
void BSInputEnableManager_GetLayerFromIDAlways(void* manager, int id, void** slot);
int BSInputEnableLayer_DecRef(void* block);

struct ExtraInputEnableLayer {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    void* pLayer;
    void LoadGame(BGSLoadFormBuffer* source);
};

void ExtraInputEnableLayer::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    int uilayerID = -1;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uilayerID, 4, 4);

    if (uilayerID != -1) {
        BSInputEnableManager_GetLayerFromIDAlways(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, uilayerID, &pLayer);
        return;
    }

    void* block = pLayer;
    if (block) {
        pLayer = 0;
        if (!BSInputEnableLayer_DecRef(block)) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
        }
    }
}
}   // namespace ns_ExtraInputEnableLayer_LoadGame

// @f4 0x1400c6060  shared/extradata/ExtraDataObjects.cpp:5903
// name: vtable ExtraInputEnableLayer slot 1 (BSExtraData compare)

struct TESFormComponent {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* form;
};

// src: reasoned name (compares the form IDs of two components; true when either is missing or they differ)
bool ExtraInputEnableLayer_IsNotEqual(TESFormComponent* lhs, TESFormComponent* rhs)
{
    void* lhsForm = lhs->form;
    if (lhsForm) {
        void* rhsForm = rhs->form;
        if (rhsForm) {
            if (*(uint32_t*)lhsForm == *(uint32_t*)rhsForm)
                return false;
        }
    }
    return true;
}

// @f4 0x1400c6090  shared/extradata/ExtraDataObjects.cpp:5909
namespace ns_ExtraDirectAtTarget_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDirectAtTarget : BSExtraData { W<unsigned int> m18; ExtraDirectAtTarget(); virtual ~ExtraDirectAtTarget(); };
ExtraDirectAtTarget::ExtraDirectAtTarget() : BSExtraData(0xc3), m18(0) {}
}   // namespace ns_ExtraDirectAtTarget_ctor

// @f4 0x1400c6130  shared/extradata/ExtraDataObjects.cpp:5923
namespace ns_ExtraDirectAtTarget_LoadGame {
struct ExtraDirectAtTarget {
    char m_pad_0[0x18];
    char m_arr[1];
    void LoadGame(unsigned __int64 a);
};

extern "C" void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned __int64, void*);
void ExtraDirectAtTarget::LoadGame(unsigned __int64 apLoadGameBuffer) { BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, m_arr); }
}   // namespace ns_ExtraDirectAtTarget_LoadGame

// @f4 0x1400c6150  shared/extradata/ExtraDataObjects.cpp:5932
namespace ns_ExtraProjectedDecalData_CompareImpl {
// src: PC_PDB_2019 0x1400c6150
class BSExtraData
{
public:
	virtual ~BSExtraData();
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
	BSExtraData* pNext;
	unsigned short usFlags;
	unsigned char cEtype;
};

class ExtraProjectedDecalData : public BSExtraData
{
public:
	struct ProjectedDecalData
	{
		void* pDecal;

	};
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
	ProjectedDecalData Data;
};

bool ExtraProjectedDecalData::CompareImpl(const BSExtraData& arCompare) const
{
	return memcmp(&Data, &static_cast<const ExtraProjectedDecalData&>(arCompare).Data, sizeof(Data)) != 0;
}
}   // namespace ns_ExtraProjectedDecalData_CompareImpl

// @f4 0x1400c61a0  shared/extradata/ExtraDataObjects.cpp:5953
namespace ns_ExtraSoundOutputOverride_CompareImpl {
struct Value
{
    char reserved1[24];
    uint64_t component1;
};

bool ExtraSoundOutputOverride_CompareImpl(const Value& left, const Value& arCompare)
{
    return left.component1 != arCompare.component1;
}
}   // namespace ns_ExtraSoundOutputOverride_CompareImpl

// @f4 0x1400c61c0  shared/extradata/ExtraDataObjects.cpp:5964
namespace ns_ExtraRadioReceiver_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t size);
extern "C" void BGSSaveGameBuffer_SaveFormID(void* buffer, uint32_t value, uint32_t unused);

// The byte buffer being written.  src: reasoned name
struct BGSSaveFormBuffer
{
    uint8_t m_auGap00[8];
    uint8_t* Buffer;      // 0x08
    uint32_t iBufferSize;  // 0x10
    uint32_t iBufferPosition;      // 0x14
};

// The object referenced by the payload.  src: reasoned name
struct BGSSoundOutput
{
    uint8_t m_auGap00[0x14];
    uint32_t iFormID;  // 0x14
};

// The value source.  src: reasoned name
struct ExtraRadioReceiver
{
    uint8_t m_auGap00[0x18];
    BGSSoundOutput* Data_pOutputOverride;  // 0x18
    float Data_fFrequency;              // 0x20
    float Data_fVolume;              // 0x24
    uint8_t Data_bActive;            // 0x28
    void SaveGame(BGSSaveFormBuffer* writer);
};

// Appends one value to the buffer.  src: reasoned name
template <class T>
static inline void WriteValue(BGSSaveFormBuffer* writer, T value)
{
    uint32_t offset = writer->iBufferPosition;
    uint32_t next = offset + sizeof(T);

    if (next > writer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(writer, next);

    *(T*)(writer->Buffer + writer->iBufferPosition) = value;
    writer->iBufferPosition = next;
}

// src: reasoned name — serialises the payload.
void ExtraRadioReceiver::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    WriteValue(apSaveGameBuffer, Data_fFrequency);
    WriteValue(apSaveGameBuffer, Data_fVolume);
    WriteValue(apSaveGameBuffer, Data_bActive);

    uint32_t value = Data_pOutputOverride ? Data_pOutputOverride->iFormID : 0;
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, value, 0);
}
}   // namespace ns_ExtraRadioReceiver_SaveGame

// @f4 0x1400c6290  shared/extradata/ExtraDataObjects.cpp:5974
namespace ns_ExtraRadioReceiver_LoadGame {
class BGSSoundOutput : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Read buffer: data pointer at +0x08, read offset at +0x24.
struct BGSLoadFormBuffer
{
    void BGSLoadGameBuffer_LoadDataEndian(void* destination, uint32_t size, uint32_t elementSize);
    bool BGSLoadGameBuffer_LoadFormID(uint32_t& formID);
};

class BSExtraData;
struct ExtraRadioReceiver
{
    void* unk00;
    BSExtraData* pNext;
    void* unk10;
    BGSSoundOutput* Data_pOutputOverride;
    uint32_t Data_fFrequency;
    uint32_t Data_fVolume;
    uint8_t Data_bActive;

    void ExtraRadioReceiver_LoadGame(BGSLoadFormBuffer* buffer);
};

// Reads two dwords and a byte, then the output form id, resolved to a BGSSoundOutput.
void ExtraRadioReceiver::ExtraRadioReceiver_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&Data_fFrequency, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&Data_fVolume, 4, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&Data_bActive, 1, 1);
    uint32_t formID = 0;
    apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(formID);
    Data_pOutputOverride = dynamic_cast<BGSSoundOutput*>(TESForm_GetFormByNumericID(formID));
}
}   // namespace ns_ExtraRadioReceiver_LoadGame

// @f4 0x1400c6490  shared/extradata/ExtraDataObjects.cpp:6004
namespace ns_ExtraRadioRepeater_LoadGame {
struct SaveReader;

struct ExtraRadioRepeater
{
    const void* vtable;
    uint64_t pNext;
    uint64_t state10;
    uint32_t TransmitterToRepeat;
    uint32_t InnerRadius;
    uint32_t OuterRadius;
    uint8_t UnlimitedRange;
    void LoadGame(SaveReader* reader);
};

bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(SaveReader* reader, uint32_t* handle);
void BGSLoadGameBuffer_LoadDataEndian(SaveReader* reader, void* destination, uint32_t size, uint32_t capacity);

template <class Value>
inline void ReadSavedValue(SaveReader* reader, Value& value)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &value, sizeof(value), sizeof(value));
}

void ExtraRadioRepeater::LoadGame(SaveReader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &TransmitterToRepeat);
    ReadSavedValue(apLoadGameBuffer, InnerRadius);
    ReadSavedValue(apLoadGameBuffer, OuterRadius);
    ReadSavedValue(apLoadGameBuffer, UnlimitedRange);
}
}   // namespace ns_ExtraRadioRepeater_LoadGame

// @f4 0x1400c6500  shared/extradata/ExtraDataObjects.cpp:6026
namespace ns_ExtraRadioRepeater_FinishLoadGame {
struct TESObjectREFR; // src: PDB 1.10.155

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int handle;
};

struct BSPointerHandleSmartPointer // src: PDB 1.10.155
{
    TESObjectREFR *m_pObject;
};

extern "C" void __fastcall BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *a_handle, BSPointerHandleSmartPointer *a_out);
extern "C" void __fastcall RadioManager_RegisterRadioTransmitter(TESObjectREFR *a_ref, int a_unknown, TESObjectREFR *a_source);

struct BSHandleRefObject // src: PDB 1.10.155
{
    void *__vftable;
    volatile long m_uiRefCount;
};


struct TESObjectREFR // src: PDB 1.10.155
{
    void *__vftable;
    unsigned int m_uiRefCount;
    char pad[0x10];
    BSHandleRefObject BSHandleRefObject;
};

void __fastcall ExtraRadioRepeater_FinishLoadGame(ExtraRadioRepeater *a_this, TESObjectREFR& arRef) // src: PDB 1.10.155 ExtraRadioRepeater::FinishLoadGame
{
    BSPointerHandleSmartPointer spsourceRef;
    spsourceRef.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&a_this->TransmitterToRepeat, &spsourceRef);
    TESObjectREFR *sourceRef = spsourceRef.m_pObject;
    if (sourceRef != nullptr)
    {
        RadioManager_RegisterRadioTransmitter(&arRef, 0, sourceRef);
        BSHandleRefObject *pHandleRef = &sourceRef->BSHandleRefObject;
        long newRefCount = _InterlockedDecrement(&pHandleRef->m_uiRefCount);
        if ((newRefCount & 0x3FF) == 0)
        {
            ((void (__fastcall *)(BSHandleRefObject *))((void **)pHandleRef->__vftable)[1])(pHandleRef);
        }
    }
}
}   // namespace ns_ExtraRadioRepeater_FinishLoadGame

// @f4 0x1400c65b0  shared/extradata/ExtraDataObjects.cpp:6037
namespace ns_ExtraAnimSounds_SaveGame {
extern "C" {
void BGSSaveGameBuffer_SaveVariableSizedValue(void* output, uint32_t count);
void BSTScatterTableBase_ForEachImpl_lambda_16ee2c42(void* range, void*** outputRef);
}

// src: reasoned name
void CollectRangeEntries(void* self, void* apSaveGameBuffer)
{
    uint8_t* range = static_cast<uint8_t*>(self) + 0x20;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, *reinterpret_cast<uint32_t*>(range + 4)
                       - *reinterpret_cast<uint32_t*>(range + 8));
    void** outputRef = &apSaveGameBuffer;
    BSTScatterTableBase_ForEachImpl_lambda_16ee2c42(range, &outputRef);
}
}   // namespace ns_ExtraAnimSounds_SaveGame

// @f4 0x1400c6600  shared/extradata/ExtraDataObjects.cpp:6048
namespace ns_ExtraAnimSounds_LoadGame {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;     // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;          // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (constructors and destructor as placeholders: the function has no handler)
class BSFixedString
{
public:
    void BSFixedString_ctor();                               // BSFixedString::BSFixedString()
    void BSFixedString_ctor_2(const BSFixedString& arOther);   // BSFixedString::BSFixedString(const BSFixedString&)
    void BSFixedString_dtor();                               // BSFixedString::~BSFixedString()

    const char* m_data;         // 00
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void LoadStringA(BSFixedString& arString);     // loads a string
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};


// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; released explicitly here)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(T* apPointer)
    {
        T* pold = m_pointer;
        if (pold != apPointer) {
            if (apPointer)
                _InterlockedIncrement(&apPointer->m_refCount);
            m_pointer = apPointer;
            if (pold && _InterlockedDecrement(&pold->m_refCount) == 0)
                delete pold;
        }
        return *this;
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        T* ppointer = m_pointer;
        if (ppointer && _InterlockedDecrement(&ppointer->m_refCount) == 0)
            delete ppointer;
    }

    T* operator->() const { return m_pointer; }

    T* m_pointer;
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy)
    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& arKey, const Value& arValue)
    {
        apEntry->key.BSFixedString_ctor_2(arKey);
        apEntry->value.m_pointer = arValue.m_pointer;
        if (arValue.m_pointer)
            _InterlockedIncrement(&arValue.m_pointer->m_refCount);
        apEntry->next = apNext;
    }

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            ConstructEntry(entry, this->m_sentinel, arKey, arValue);
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key.m_data == arKey.m_data) {
                iter->value = arValue.m_pointer;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            ConstructEntry(free, entry->next, arKey, arValue);
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            ConstructEntry(entry, this->m_sentinel, arKey, arValue);
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

// src: PC_PDB_2019
class ExtraAnimSounds : public BSExtraData
{
public:
    // src: PC_PDB_2019
    class SoundData
    {
    public:
        // The inline constructor, on allocated memory.  src: reasoned name
        SoundData* Construct()
        {
            m_refCount = 0;
            sSound.BSFixedString_ctor();
            fValue = 0;
            return this;
        }

        ~SoundData() { sSound.BSFixedString_dtor(); }

        static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

        volatile long m_refCount;   // 00
        BSFixedString sSound;       // 08
        uint32_t fValue;            // 10
    };

    typedef BSTSmartPointer<SoundData, BSTSmartPointerIntrusiveRefCount> SoundDataPointer;
    typedef BSTScatterTableTraits<BSFixedString, SoundDataPointer, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, SoundDataPointer,
                                                                                    BSTScatterTableDefaultKVStorage> >,
                                  8>
        SoundTraits;
    typedef BSTScatterTable<SoundTraits> SoundTable;

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BSTSmartPointer<SoundData>, BSTDefaultScatterTable>)
    struct SoundMap
    {
        uint8_t pad00[0x08];
        SoundTable m_table;         // 08
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    SoundMap SoundsMap;             // 18
};

// src: PC_PDB_2019 0x1400c6600
void ExtraAnimSounds::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        BSFixedString soundKey;
        soundKey.BSFixedString_ctor();
        SoundDataPointer spdata;
        apLoadGameBuffer->LoadStringA(soundKey);
        void* pmemory = GetMemoryManager().Allocate(sizeof(SoundData), 0, false);
        spdata = pmemory ? static_cast<SoundData*>(pmemory)->Construct() : 0;
        apLoadGameBuffer->LoadStringA(spdata->sSound);
        apLoadGameBuffer->LoadDataEndian(&spdata->fValue, sizeof(spdata->fValue), sizeof(spdata->fValue));
        SoundsMap.m_table.SetAt(soundKey, spdata);
        spdata.Release();
        soundKey.BSFixedString_dtor();
    }
}
}   // namespace ns_ExtraAnimSounds_LoadGame

// @f4 0x1400c67e0  shared/extradata/ExtraDataObjects.cpp:6061
namespace ns_ExtraAnimSounds_CompareImpl {
// src: PC_PDB_2019 0x1400c67e0

class BSExtraData {
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    BSExtraData* pNext;        // 0x08
    uint16_t usFlags;          // 0x10
    uint8_t cEtype;            // 0x12
};

// One bucket of the sound map's scatter table: the key, its value and the link to the next bucket of the chain.
// A bucket is free while the link is null.
struct AnimSoundEntry {
    void* pKey;                 // 0x00
    void* pValue;               // 0x08
    AnimSoundEntry* pNext;      // 0x10
};

// The sound map: a scatter table of sound entries, indexed by (capacity - 1) & crc.
struct AnimSoundMap {
    uint64_t unk00;             // 0x00
    uint32_t unk08;             // 0x08
    uint32_t uiCapacity;        // 0x0c  total buckets
    uint32_t uiFreeCount;       // 0x10  free buckets
    uint32_t unk14;             // 0x14
    void* pSentinel;            // 0x18  end of every bucket chain
    void* unk20;                // 0x20
    AnimSoundEntry* pArray;     // 0x28

    uint32_t GetSize() const { return uiCapacity - uiFreeCount; }

    // Walks the buckets in order, over the free ones.
    class iterator {
    public:
        iterator() : pCurrent(0), pEnd(0) {}
        iterator(AnimSoundEntry* apCurrent, AnimSoundEntry* apEnd) : pCurrent(apCurrent), pEnd(apEnd) {}
        AnimSoundEntry* operator->() const { return pCurrent; }
        AnimSoundEntry& operator*() const { return *pCurrent; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
        AnimSoundEntry* pCurrent;
        AnimSoundEntry* pEnd;
    };

    // The first bucket that holds a sound, or the end of the table when every bucket is free. The array is tested
    // again here so that a table without a block walks nowhere rather than reading through a stale end.
    iterator begin() const
    {
        AnimSoundEntry* p = 0;
        AnimSoundEntry* e = 0;
        if (pArray) {
            e = pArray + uiCapacity;
            p = pArray;
            while (pArray && p < e && !p->pNext)
                ++p;
        }
        return iterator(p, e);
    }

    // One past the last bucket.
    iterator end() const
    {
        AnimSoundEntry* e = pArray ? pArray + uiCapacity : 0;
        return iterator(e, e);
    }
};

class ExtraAnimSounds : public BSExtraData {
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    AnimSoundMap SoundsMap;     // 0x18
};

// Looks one of this side's sounds up on the other side and records whether the two differ.
extern int ExtraDataObjects_lambda_59bfd909_operator_call(void* apContext, const AnimSoundEntry* apEntry, const void* apValue);

struct AnimSoundCompareContext {
    bool* pbDifferent;                  // 0x00
    const ExtraAnimSounds** ppCompare;  // 0x08
};

// True when the two components hold different sounds: a different number of them, or any sound whose data differs.
bool ExtraAnimSounds::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraAnimSounds* pcomp = (const ExtraAnimSounds*)&arCompare;
    bool bdifferent = SoundsMap.GetSize() != pcomp->SoundsMap.GetSize();
    if (!bdifferent) {
        AnimSoundCompareContext context = { &bdifferent, &pcomp };
        AnimSoundMap::iterator it = SoundsMap.begin();
        AnimSoundMap::iterator end = SoundsMap.end();
        int bsame = 1;
        while (it != end && bsame == 1) {
            bsame = ExtraDataObjects_lambda_59bfd909_operator_call(&context, &*it, &it->pValue);
            ++it;
        }
    }
    return bdifferent;
}
}   // namespace ns_ExtraAnimSounds_CompareImpl

// @f4 0x1400c68e0  shared/extradata/ExtraDataObjects.cpp:6082
namespace ns_ExtraRefWeaponSounds_ctor {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// A playing sound.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class BGSSoundKeywordMapping;

// The weapon sounds a reference plays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraRefWeaponSounds : public BSExtraData {
public:
    ExtraRefWeaponSounds(BGSSoundKeywordMapping& mapping);
    ~ExtraRefWeaponSounds();

    BGSSoundKeywordMapping* mapping;
    BSSoundHandle sound;
    BSSoundHandle tailSound;
};

// src: modding community (Buffout 4 PDB)
ExtraRefWeaponSounds::ExtraRefWeaponSounds(BGSSoundKeywordMapping& mapping) : BSExtraData(0xd2), mapping(&mapping)
{
}
}   // namespace ns_ExtraRefWeaponSounds_ctor

// @f4 0x1400c6920  shared/extradata/ExtraDataObjects.cpp:6086
namespace ns_ExtraRefWeaponSounds_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraRefWeaponSounds_dtor

// @f4 0x1400c6940  shared/extradata/ExtraDataObjects.cpp:6108
namespace ns_ExtraActorValueStorage_SaveGame {
struct ExtraActorValueStorage;

struct ExtraActorValueStorage
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void SaveGame();
};

void ActorValueStorage_SaveGame(void*);

void ExtraActorValueStorage::SaveGame()
{
    ActorValueStorage_SaveGame(&m18);
}
}   // namespace ns_ExtraActorValueStorage_SaveGame

// @f4 0x1400c6950  shared/extradata/ExtraDataObjects.cpp:6115
namespace ns_ExtraActorValueStorage_LoadGame {
struct ExtraActorValueStorage;

struct ExtraActorValueStorage
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void LoadGame();
};

void ActorValueStorage_LoadGame(void*);

void ExtraActorValueStorage::LoadGame()
{
    ActorValueStorage_LoadGame(&m18);
}
}   // namespace ns_ExtraActorValueStorage_LoadGame

// @f4 0x1400c6960  shared/extradata/ExtraDataObjects.cpp:6131
namespace ns_ExtraActorValueStorage_Revert {
struct ExtraActorValueStorage;

struct ExtraActorValueStorage
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void Revert();
};

void ActorValueStorage_Revert(void*);

void ExtraActorValueStorage::Revert()
{
    ActorValueStorage_Revert(&m18);
}
}   // namespace ns_ExtraActorValueStorage_Revert

// @f4 0x1400c6970  shared/extradata/ExtraDataObjects.cpp:6123
// src: reasoned name

void* ActorValueStorage_Compare(void*, void*);

void* ExtraActorValueStorage_CompareImpl(char* rcx, char* rdx)
{
    return ActorValueStorage_Compare(rcx + 24, rdx + 24);
}

// @f4 0x1400c6990  shared/extradata/ExtraDataObjects.cpp:6481
namespace ns_BreakableFXManager_InitSDM {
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
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESForm;

// src: reasoned (the data handler: the forms the breakable effects are built from at 0x9f8)
class TESDataHandler
{
public:
    char cData[0x9f8];
    BSTArray<TESForm*> kForms;   // 0x9f8
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler

namespace BreakableFXManager
{
    // Registers the breakable effects of each form.
    struct FormVisitor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm)
        {
            if (!apForm)
                return BSContainer::Continue;
            return ExtraDataObjects_lambda_41d616da_operator_call(apForm);
        }

        BSContainer::ForEachResult ExtraDataObjects_lambda_41d616da_operator_call(TESForm* apForm) throw();   // registers one form
    };

    void InitSDM();
}

// Builds the breakable effect data from the loaded forms.
// src: PC_PDB_2019 0x1400c6990
void BreakableFXManager::InitSDM()
{
    ScopedMemoryContext kContext(0x5c);
    FormVisitor kVisitor;
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->kForms.ForEach(kVisitor);
}
}   // namespace ns_BreakableFXManager_InitSDM

// @f4 0x1400c6a30  shared/extradata/ExtraDataObjects.cpp:6546
namespace ns_BreakableFXManager_KillSDM {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0f450
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);

public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool aligned);
};

// src: PC_PDB_2019 0x1401cc960
class BSMagicShaderParticles {
public:
    void Remove();
    ~BSMagicShaderParticles();

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton()->Deallocate(memory, false);
    }
};

// src: reasoned from the active effects array element layout
struct ActiveBreakableEffect {
    BSMagicShaderParticles* particles;
    void* source;
    void* target;
    float startTime;
    float stopTime;
    float expireTime;
    unsigned flags;
};

// src: reasoned from the heap allocator and element count
struct ActiveBreakableEffects : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern ActiveBreakableEffects BreakableFXManager_ActiveBreakableFXA;

// src: PC_PDB_2019 0x1400dab80
class BGSMaterialType;
template <class T, unsigned Capacity>
class BSTSmallArray;

typedef BSTSmallArray<BSMagicShaderParticles*, 5> CachedParticles;

// src: reasoned from the key, value, and chain link
struct MaterialParticleEntry {
    const BGSMaterialType* material;
    CachedParticles* particles;
    MaterialParticleEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BSMagicShaderParticles(const BGSMaterialType* const& material, CachedParticles* const& particles);

// src: reasoned from the material-to-particle scatter table
struct MaterialParticleCache {
    unsigned allocatorFlags;
    unsigned capacity;
    unsigned freeCount;
    unsigned freeOffset;
    MaterialParticleEntry* sentinel;
    unsigned allocatorSize;
    MaterialParticleEntry* entries;

    void Clear()
    {
        if (entries) {
            MaterialParticleEntry* entry = entries;
            unsigned remaining = capacity;
            if (remaining != 0) {
                do {
                    --remaining;
                    if (entry->next) {
                        BSTScatterTableKernel_NoOpFunctor_BSMagicShaderParticles(entry->material, entry->particles);
                        entry->next = nullptr;
                    }
                    ++entry;
                } while (remaining);
                freeCount = capacity;
                freeOffset = capacity;
            } else {
                freeCount = capacity;
                freeOffset = capacity;
            }
        } else {
            capacity = 0;
            freeCount = 0;
            freeOffset = 0;
        }
    }
};

// src: reasoned from visiting the cached particle arrays before clearing the table
struct DestroyCachedParticles {
    void operator()(const BGSMaterialType* const& material, CachedParticles* const& particles) const;
};

void BSTScatterTableBase_ForEachImpl_BGSMaterialType(MaterialParticleCache* cache, const DestroyCachedParticles& destroy);
extern MaterialParticleCache BreakableFXManager_LoadedBreakableFXMap_at_8;

// src: PC_PDB_2019 0x1400c6a30
namespace BreakableFXManager {
    void KillSDM()
    {
        ActiveBreakableEffect* data = static_cast<ActiveBreakableEffect*>(BreakableFXManager_ActiveBreakableFXA.data);
        unsigned count = BreakableFXManager_ActiveBreakableFXA.size;
        ActiveBreakableEffect* first = count == 0 ? nullptr : data;
        ActiveBreakableEffect* last = count == 0 ? nullptr : data + count;
        for (ActiveBreakableEffect* effect = first; effect != last; ++effect) {
            effect->particles->Remove();
            delete effect->particles;
        }
        BreakableFXManager_ActiveBreakableFXA.Clear();

        DestroyCachedParticles destroy;
        BSTScatterTableBase_ForEachImpl_BGSMaterialType(&BreakableFXManager_LoadedBreakableFXMap_at_8, destroy);
        BreakableFXManager_LoadedBreakableFXMap_at_8.Clear();
    }
}
}   // namespace ns_BreakableFXManager_KillSDM

// @f4 0x1400c6ba0  shared/extradata/ExtraDataObjects.cpp:6582
namespace ns_BreakableFXManager_Update {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class BSMagicShaderParticles {
public:
  void Stop();
  void Remove();
};
struct BreakableEffect {
  BSMagicShaderParticles *particles;
  unsigned __int64 key;
  unsigned __int64 removeTime, stopTime;
  bool stopped;
};
struct EffectIterator {
  BreakableEffect *current;
  explicit EffectIterator(unsigned index);
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  ~EffectIterator() {}
  EffectIterator &operator=(const EffectIterator &rhs) {
    if (this != &rhs)
      current = rhs.current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const {
    return current != rhs.current;
  }
};
extern long BreakableFXManager_ActiveFXLock;
struct EffectArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BreakableEffect *data() const {
    return static_cast<BreakableEffect *>(allocator.data);
  }
};
extern EffectArray BreakableFXManager_ActiveBreakableFXA;
extern unsigned __int64 appTimer_uiLastTime;
extern unsigned BreakableFXManager_LoadedBreakableFXMap_uiSize;
struct EffectBucket {
  unsigned __int64 key;
  void *effects;
  EffectBucket *next;
};
extern EffectBucket *BreakableFXManager_LoadedBreakableFXMap_pTerminator, *BreakableFXManager_LoadedBreakableFXMap_pTable;
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern unsigned BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Add(void *, BSMagicShaderParticles *const &);
inline EffectIterator::EffectIterator(unsigned index) {
  current = !BreakableFXManager_ActiveBreakableFXA.count.size ? 0 : BreakableFXManager_ActiveBreakableFXA.data() + index;
}
enum VisitAction { StopVisit, ContinueVisit };
struct UpdateEffect {
  VisitAction operator()(BreakableEffect &effect, bool &remove) const;
};
inline bool FindEffects(const unsigned __int64 &key, void *&result) {
  unsigned hash;
  BSCRC32_GenerateCRC_uint64(hash, key, 0);
  EffectBucket *found = 0;
  if (BreakableFXManager_LoadedBreakableFXMap_pTable) {
    EffectBucket *entry = BreakableFXManager_LoadedBreakableFXMap_pTable + ((BreakableFXManager_LoadedBreakableFXMap_uiSize - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->key == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != BreakableFXManager_LoadedBreakableFXMap_pTerminator);
    }
  }
  bool present = found != 0;
  if (present)
    result = found->effects;
  return present;
}
inline VisitAction UpdateEffect::operator()(BreakableEffect &effect,
                                            bool &remove) const {
  if (effect.removeTime <= appTimer_uiLastTime) {
    if (effect.particles) {
      effect.particles->Stop();
      effect.particles->Remove();
    }
    void *effects;
    if (FindEffects(effect.key, effects) && effects)
      BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Add(effects, effect.particles);
    remove = true;
  } else {
    if (!effect.stopped && effect.stopTime <= appTimer_uiLastTime) {
      effect.stopped = true;
      if (effect.particles)
        effect.particles->Stop();
    }
    remove = false;
  }
  return ContinueVisit;
}
namespace BreakableFXManager {
// src: PC_PDB_2019 0x1400c6ba0
void Update() {
  if (!BreakableFXManager_ActiveBreakableFXA.count.size)
    return;
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&BreakableFXManager_ActiveFXLock, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  UpdateEffect visit;
  VisitAction action = ContinueVisit;
  EffectIterator it(0);
  while (it != EffectIterator(BreakableFXManager_ActiveBreakableFXA.count.size) &&
         action == ContinueVisit) {
    BreakableEffect &effect = *it.current;
    bool remove;
    action = visit(effect, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(it.current - BreakableFXManager_ActiveBreakableFXA.data());
      unsigned remaining = BreakableFXManager_ActiveBreakableFXA.count.size - index - 1;
      unsigned moved = remaining < 1 ? remaining : 1;
      BreakableFXManager_ActiveBreakableFXA.count.MoveItems(BreakableFXManager_ActiveBreakableFXA.data(), index,
                                    BreakableFXManager_ActiveBreakableFXA.count.size - moved, moved,
                                    sizeof(effect));
      --BreakableFXManager_ActiveBreakableFXA.count.size;
      it = EffectIterator(index);
    } else {
      ++it.current;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&BreakableFXManager_ActiveFXLock, 0);
}
} // namespace BreakableFXManager
}   // namespace ns_BreakableFXManager_Update

// @f4 0x1400c6f80  shared/extradata/ExtraDataObjects.cpp:6150
namespace ns_ExtraObjectBreakable_ContainsBreakableData {
struct NiAVObject {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46(void*);
};

extern char DestructionNodeNameSC;

bool ExtraObjectBreakable_ContainsBreakableData(NiAVObject& ar3d)
{
    return ar3d.f46(&DestructionNodeNameSC) != nullptr;
}
}   // namespace ns_ExtraObjectBreakable_ContainsBreakableData

// @f4 0x1400c6fd0  shared/extradata/ExtraDataObjects.cpp:6219
namespace ns_ExtraObjectBreakable_DamageBodyHealth {

struct NiCollisionObject;
struct CollisionVtbl
{
    void* pad[25];
    bhkNPCollisionObject* (*asNP)(NiCollisionObject*);
};

struct NiCollisionObject
{
    CollisionVtbl* vtbl;
};

struct NiAVObject;
struct SceneVtbl
{
    void* pad[46];
    NiAVObject* (*find)(NiAVObject*, const BSFixedString&);
};


struct NiAVObject
{
    SceneVtbl* vtbl;
    char pad08[0x20];
    NiNode* m_pkParent;
    char pad30[0xd0];
    NiCollisionObject* m_spCollisionObject;
};

struct TESObjectREFR;
struct RefVtbl
{
    void* pad[140];
    NiAVObject* (*get3D)(const TESObjectREFR*);
};

struct TESObjectREFR
{
    RefVtbl* vtbl;
};

class ExtraObjectBreakable
{
    char pad0[0x18];
    float* BodyHealthA_data;
    char pad20[0x08];
    uint32_t BodyHealthA_size;

    void BreakOffBody(bhkNPCollisionObject& body) const;

public:
    bool DamageBodyHealth(float afDamageAmount, const TESObjectREFR& arRefr, NiAVObject& arBody3d);
};

struct DamageVisitor
{
    const NiAVObject* arBody3d;
    uint32_t* uicolObjIdx;
    ExtraObjectBreakable* owner;
    float* afDamageAmount;
    bool* bbreak;
};

struct SupportVisitor
{
    ExtraObjectBreakable* owner;
};

extern BSFixedString DestructionNodeNameSC;
extern BSFixedString supportNodeName;
extern unsigned S74_ExtraDataObjects;
extern void atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName();

extern "C" void BSFixedString_ctor_char(BSFixedString*, const char*);
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_6cca8e7b(NiAVObject*, DamageVisitor*);
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_fc3a8d3d(NiAVObject*, SupportVisitor*);
extern "C" int atexit(void (*fn)());

// src: PC_PDB_2019 0x1400c6fd0
bool ExtraObjectBreakable::DamageBodyHealth(float afDamageAmount, const TESObjectREFR& arRefr, NiAVObject& arBody3d)
{
    NiCollisionObject* object = arBody3d.m_spCollisionObject;
    bhkNPCollisionObject* collision;
    if (object)
        collision = object->vtbl->asNP(object);
    else
        collision = nullptr;

    bool bbreak = false;
    NiAVObject* root = arRefr.vtbl->get3D(&arRefr);
    NiAVObject* destruction = root->vtbl->find(root, DestructionNodeNameSC);

    if (collision && destruction)
    {
        uint32_t uicolObjIdx = 0;
        DamageVisitor visitor;
        visitor.uicolObjIdx = &uicolObjIdx;
        visitor.afDamageAmount = &afDamageAmount;
        visitor.arBody3d = &arBody3d;
        visitor.bbreak = &bbreak;
        visitor.owner = this;
        BSVisit_TraverseScenegraphNPCollision_lambda_6cca8e7b(destruction, &visitor);

        if (bbreak)
        {
            BreakOffBody(*collision);

            if (!(S74_ExtraDataObjects & 1))
            {
                S74_ExtraDataObjects |= 1;
                BSFixedString_ctor_char(&supportNodeName, "DestructionSupportNode");
                atexit(atexit_ExtraObjectBreakable_DamageBodyHealth_supportNodeName);
            }

            NiNode* parent = arBody3d.m_pkParent;
            if (parent && parent->m_kName.pData == supportNodeName.pData && BodyHealthA_size != 0)
            {
                BodyHealthA_data[0] = 0.0f;
                SupportVisitor supportVisitor;
                supportVisitor.owner = this;
                BSVisit_TraverseScenegraphNPCollision_lambda_fc3a8d3d(destruction, &supportVisitor);
            }
        }
    }
    return bbreak;
}
}   // namespace ns_ExtraObjectBreakable_DamageBodyHealth

// @f4 0x1400c7130  shared/extradata/ExtraDataObjects.cpp:6800
namespace ns_ExtraObjectBreakable_SaveGame {
struct BGSSaveFormBuffer;
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);

// A growable byte buffer for save data.
struct BGSSaveFormBuffer {
    void WriteFloat(float value) {
        uint32_t newSize = size + 4;
        if (newSize > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, newSize);
        }
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint64_t unk00;
    char* data;
    uint32_t iBufferSize;
    uint32_t size;
};

void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveFormBuffer* buffer, uint32_t count);

struct FloatArray {
    float* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

struct ExtraObjectBreakable {
    void ExtraObjectBreakable_SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t unk00[0x18];
    FloatArray values;
};

// Saves the record's float values with their count.
void ExtraObjectBreakable::ExtraObjectBreakable_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    const FloatArray* array = &values;
    uint32_t count = array ? values.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
    for (uint32_t i = 0; i < count; ++i) {
        apSaveGameBuffer->WriteFloat(array->data[i]);
    }
}
}   // namespace ns_ExtraObjectBreakable_SaveGame

// @f4 0x1400c71e0  shared/extradata/ExtraDataObjects.cpp:6807
namespace ns_ExtraObjectBreakable_LoadGame {

// The save game buffer of one form.  src: PC_PDB_2019 0x1400c71e0 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};


// A BSTArray<float> on the heap allocator.  src: f4decomp_symbols.json (FloatArray::SetSize)
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    float& operator[](uint32_t auiIndex) { return static_cast<float*>(data)[auiIndex]; }
};

// The health of each part of a breakable object.  src: PC_PDB_2019 ExtraObjectBreakable
class ExtraObjectBreakable : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    FloatArray BodyHealthA;
};

// Reads the health of each body part from a save game.  src: PC_PDB_2019 0x1400c71e0
void ExtraObjectBreakable::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BodyHealthA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        apLoadGameBuffer->LoadDataEndian(&BodyHealthA[i], 4, 4);
    }
}
}   // namespace ns_ExtraObjectBreakable_LoadGame

// @f4 0x1400c7260  shared/extradata/ExtraDataObjects.cpp:6848
namespace ns_ExtraObjectBreakable_FinishLoadGame {
class ExtraObjectBreakable;
struct TESObjectREFR {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
    virtual void* f129();
    virtual void* f130();
    virtual void* f131();
    virtual void* f132();
    virtual void* f133();
    virtual void* f134();
    virtual void* f135();
    virtual void* f136();
    virtual void* f137();
    virtual void* f138();
    virtual void* f139();
    virtual void* f140();
};
extern void ExtraObjectBreakable_AttachBodiesBasedOnHealth(void*, void*);

void ExtraObjectBreakable_FinishLoadGame(ExtraObjectBreakable* self, TESObjectREFR& arRefr)
{
    void* q = arRefr.f140();
    if (q)
        ExtraObjectBreakable_AttachBodiesBasedOnHealth(self, q);
}
}   // namespace ns_ExtraObjectBreakable_FinishLoadGame

// @f4 0x1400c72a0  shared/extradata/ExtraDataObjects.cpp:6814
namespace ns_ExtraObjectBreakable_Revert {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};


class NiNode;
class BSFixedString;
class NiAVObject {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual void ObjectMethod4();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual NiAVObject *GetObjectByName(const BSFixedString &) throw();
};
class TESObjectREFR {
public:
  virtual void RefMethod0();
  virtual void RefMethod1();
  virtual void RefMethod2();
  virtual void RefMethod3();
  virtual void RefMethod4();
  virtual void RefMethod5();
  virtual void RefMethod6();
  virtual void RefMethod7();
  virtual void RefMethod8();
  virtual void RefMethod9();
  virtual void RefMethod10();
  virtual void RefMethod11();
  virtual void RefMethod12();
  virtual void RefMethod13();
  virtual void RefMethod14();
  virtual void RefMethod15();
  virtual void RefMethod16();
  virtual void RefMethod17();
  virtual void RefMethod18();
  virtual void RefMethod19();
  virtual void RefMethod20();
  virtual void RefMethod21();
  virtual void RefMethod22();
  virtual void RefMethod23();
  virtual void RefMethod24();
  virtual void RefMethod25();
  virtual void RefMethod26();
  virtual void RefMethod27();
  virtual void RefMethod28();
  virtual void RefMethod29();
  virtual void RefMethod30();
  virtual void RefMethod31();
  virtual void RefMethod32();
  virtual void RefMethod33();
  virtual void RefMethod34();
  virtual void RefMethod35();
  virtual void RefMethod36();
  virtual void RefMethod37();
  virtual void RefMethod38();
  virtual void RefMethod39();
  virtual void RefMethod40();
  virtual void RefMethod41();
  virtual void RefMethod42();
  virtual void RefMethod43();
  virtual void RefMethod44();
  virtual void RefMethod45();
  virtual void RefMethod46();
  virtual void RefMethod47();
  virtual void RefMethod48();
  virtual void RefMethod49();
  virtual void RefMethod50();
  virtual void RefMethod51();
  virtual void RefMethod52();
  virtual void RefMethod53();
  virtual void RefMethod54();
  virtual void RefMethod55();
  virtual void RefMethod56();
  virtual void RefMethod57();
  virtual void RefMethod58();
  virtual void RefMethod59();
  virtual void RefMethod60();
  virtual void RefMethod61();
  virtual void RefMethod62();
  virtual void RefMethod63();
  virtual void RefMethod64();
  virtual void RefMethod65();
  virtual void RefMethod66();
  virtual void RefMethod67();
  virtual void RefMethod68();
  virtual void RefMethod69();
  virtual void RefMethod70();
  virtual void RefMethod71();
  virtual void RefMethod72();
  virtual void RefMethod73();
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual NiAVObject *Get3D() const throw();
};
extern BSFixedString DestructionNodeNameSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBSWorld;
struct CollectBodies {
  hknpBSWorld *&world;
  hkLocalArray<hknpBodyId> &bodies;
  CollectBodies(hknpBSWorld *&w, hkLocalArray<hknpBodyId> &b)
      : world(w), bodies(b) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_e8289b39(NiAVObject *, const CollectBodies &) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();
extern void hknpBSWorld_detachBodies(hknpBSWorld *, const hknpBodyId *, int, int) throw();

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world) {
        if (mode == Write)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class BSExtraData {
public:
  virtual ~BSExtraData();
  BSExtraData *next;
  unsigned short flags;
  unsigned char type;
};
class HealthArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void clear() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class ExtraObjectBreakable : public BSExtraData {
public:
  HealthArray BodyHealthA;
  void Revert(TESObjectREFR &arRefr) throw();
};

// src: PC_PDB_2019 0x1400c72a0
void ExtraObjectBreakable::Revert(TESObjectREFR &arRefr) throw() {
  BodyHealthA.clear();
  NiAVObject *p3d = arRefr.Get3D();
  if (p3d) {
    NiAVObject *root = p3d->GetObjectByName(DestructionNodeNameSC);
    hkLocalArray<hknpBodyId> bodyA(BodyHealthA.size);
    hknpBSWorld *pphysicsWorld = 0;
    BSVisit_TraverseScenegraphNPCollision_lambda_e8289b39(root, CollectBodies(pphysicsWorld, bodyA));
    if (bodyA.getSize() && pphysicsWorld) {
      WorldLock lock(pphysicsWorld);
      hknpBSWorld_detachBodies(pphysicsWorld, bodyA.begin(), bodyA.getSize(), 2);
    }
  }
}
}   // namespace ns_ExtraObjectBreakable_Revert

// @f4 0x1400c74b0  shared/extradata/ExtraDataObjects.cpp:6791
namespace ns_ExtraObjectBreakable_CompareImpl {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template<class Left, class Right>
struct ArrayEqualFunctor {
    bool operator()(const Left& left, const Right& right) const {
        return left == right;
    }
};

template<class T, class Compare, class LeftAllocator, class RightAllocator>
bool CompareArrays(const BSTArray<T, LeftAllocator>& left, const BSTArray<T, RightAllocator>& right, const Compare& compare) {
    if (left.size != right.size)
        return false;
    bool equal = true;
    for (int i = 0; i < static_cast<int>(left.size) && equal; ++i) {
        equal = compare(static_cast<const T*>(left.data)[i], static_cast<const T*>(right.data)[i]);
    }
    return equal;
}

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const = 0;
};

class ExtraObjectBreakable : public BSExtraData {
    BSTArray<float, BSTArrayHeapAllocator> BodyHealthA;
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// src: PC_PDB_2019 0x1400c74b0
bool ExtraObjectBreakable::CompareImpl(const BSExtraData& arCompare) const {
    const ExtraObjectBreakable& other = static_cast<const ExtraObjectBreakable&>(arCompare);
    ArrayEqualFunctor<float, float> compare;
    return CompareArrays(other.BodyHealthA, BodyHealthA, compare);
}
}   // namespace ns_ExtraObjectBreakable_CompareImpl

// @f4 0x1400c7970  shared/extradata/ExtraDataObjects.cpp:6299
extern "C" {
extern uint8_t DestructionNodeNameSC;
void BSVisit_TraverseScenegraphNPCollision_lambda_75d33986(void* source, void** context);
void ExtraObjectBreakable_AttachBodiesBasedOnHealth(void* self, void* owner);
}

// src: reasoned name
bool ValidateAndProcessEntries(void* self, void* owner)
{
    typedef void* (*GetEntrySource)(void*, const void*);
    GetEntrySource* slots = *static_cast<GetEntrySource**>(owner);
    bool valid = true;
    void* source = slots[46](owner, &DestructionNodeNameSC);

    void* context[2] = { self, &valid };
    BSVisit_TraverseScenegraphNPCollision_lambda_75d33986(source, context);

    if (valid && *reinterpret_cast<const uint32_t*>(
                     static_cast<const uint8_t*>(self) + 0x28) != 0) {
        valid = true;
        ExtraObjectBreakable_AttachBodiesBasedOnHealth(self, owner);
        return valid;
    }

    return false;
}

// @f4 0x1400c80a0  shared/extradata/ExtraDataObjects.cpp:6903
namespace ns_ExtraObjectSavedDynamicIdles_StoreSavedIdles {
struct Object;

struct Member18_Object
{
	char data[0x18];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member30_Object k30;
};

void BSFixedString_operator_assign(void*);
void BSTObjectArena_CopyTo_BSFixedString_BSTArray(unsigned __int64, void*);

void ExtraObjectSavedDynamicIdles_StoreSavedIdles(Object* apThis, void*, unsigned __int64 arSavedIdleA)
{
	BSFixedString_operator_assign(&apThis->k30);
	BSTObjectArena_CopyTo_BSFixedString_BSTArray(arSavedIdleA, &apThis->k18);
}
}   // namespace ns_ExtraObjectSavedDynamicIdles_StoreSavedIdles

// @f4 0x1400c80e0  shared/extradata/ExtraDataObjects.cpp:6911
namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs {
struct ExtraObjectSavedUnrecoverableSubgraphs;

struct Member18_Object
{
	char data[0x98];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct ExtraObjectSavedUnrecoverableSubgraphs
{
	char pad00[0x18];
	Member18_Object SavedActiveButReleasedSubgraphA;
	Memberb0_Object SavedLoadedButToBeReplacedSubgraphA;
    void StoreSavedUnrecoverableSubgraphs(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

void BSTObjectArena_CopyTo_SubGraphData(unsigned __int64, void*);

void ExtraObjectSavedUnrecoverableSubgraphs::StoreSavedUnrecoverableSubgraphs(unsigned __int64 arSavedActiveButReleasedSubgraphAC, unsigned __int64 arLoadedButToBeReplacedBehaviorRootAC)
{
	BSTObjectArena_CopyTo_SubGraphData(arSavedActiveButReleasedSubgraphAC, &SavedActiveButReleasedSubgraphA);
	BSTObjectArena_CopyTo_SubGraphData(arLoadedButToBeReplacedBehaviorRootAC, &SavedLoadedButToBeReplacedSubgraphA);
}
}   // namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs

// @f4 0x1400c8120  shared/extradata/ExtraDataObjects.cpp:6920
namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedActiveButReleasedSubgraphHandles {
struct ExtraObjectSavedUnrecoverableSubgraphs {
    char m_pad_0[0x98];
    char m_arr[1];
    void StoreSavedActiveButReleasedSubgraphHandles(unsigned __int64 a);
};

extern "C" void BSTObjectArena_CopyTo_SubgraphHandle(unsigned __int64, void*);
void ExtraObjectSavedUnrecoverableSubgraphs::StoreSavedActiveButReleasedSubgraphHandles(unsigned __int64 arSavedActiveButReleasedSubgraphHandleAC) { BSTObjectArena_CopyTo_SubgraphHandle(arSavedActiveButReleasedSubgraphHandleAC, m_arr); }
}   // namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedActiveButReleasedSubgraphHandles

// @f4 0x1400c8140  shared/extradata/ExtraDataObjects.cpp:6929
namespace ns_ExtraIgnoredAttractKeywords_SaveGame {


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) const { return ((T*)this->data)[index]; }
};


class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BSTArray<const BGSKeyword*, BSTArrayHeapAllocator> IgnoredKeywordsA;    // 0x18
};

// src: PC_PDB_2019 0x1400c8140
void ExtraIgnoredAttractKeywords::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    uint32_t count = &IgnoredKeywordsA ? IgnoredKeywordsA.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(IgnoredKeywordsA[i], 0);
}
}   // namespace ns_ExtraIgnoredAttractKeywords_SaveGame

// @f4 0x1400c81c0  shared/extradata/ExtraDataObjects.cpp:6936
namespace ns_ExtraIgnoredAttractKeywords_LoadGame {
// src: PC_PDB_2019 0x1400c81c0
// ExtraIgnoredAttractKeywords::LoadGame (Shared/ExtraData/ExtraDataObjects.cpp): reads the keyword count, then each
// keyword form ID.

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);

    T& operator[](unsigned int auiIndex) { T* pData = (T*)this->data; return pData[auiIndex]; }
};

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& auiFormID);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSExtraData* pNext;     // 08
    char unk10[0x08];       // 10
};

// src: PC_PDB_2019 (ExtraIgnoredAttractKeywords)
class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTArray<const BGSKeyword*> IgnoredKeywords;   // 18
};

void ExtraIgnoredAttractKeywords::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoredKeywords.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        const BGSKeyword*& rpKeyword = IgnoredKeywords[i];
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        rpKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uiFormID));
    }
}
}   // namespace ns_ExtraIgnoredAttractKeywords_LoadGame

// @f4 0x1400c8270  shared/extradata/ExtraDataObjects.cpp:6944
namespace ns_ExtraInteriorLODWorldspace_LoadFrom {
struct ScrapStreamer {
    uint8_t unk00[0x10];
    const uint8_t* pLoc;
};

struct ExtraInteriorLODWorldspace {
    uint8_t unk00[0x18];
    uint64_t pWorldSpace;
    uint8_t first[4];
    uint8_t second[4];
    uint8_t third[4];
    void LoadFrom(ScrapStreamer* stream);
};

static inline void ReadFour(ScrapStreamer* stream, uint8_t* dest)
{
    dest[0] = *stream->pLoc++;
    dest[1] = *stream->pLoc++;
    dest[2] = *stream->pLoc++;
    dest[3] = *stream->pLoc++;
}

void ExtraInteriorLODWorldspace::LoadFrom(ScrapStreamer* arStreamer)
{
    uint32_t uiid = 0;
    ReadFour(arStreamer, (uint8_t*)&uiid);
    ReadFour(arStreamer, first);
    ReadFour(arStreamer, second);
    ReadFour(arStreamer, third);
    pWorldSpace = uiid;
}
}   // namespace ns_ExtraInteriorLODWorldspace_LoadFrom

// @f4 0x1400d8870  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 40); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_Allocate

// @f4 0x1400d8880  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 112); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_Allocate

// @f4 0x1400d8890  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSMagicShaderParticles {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>: one slot of the hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry {
    void* key;
    void* value;
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>>
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSMagicShaderParticles(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSMagicShaderParticles(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSMagicShaderParticles

// @f4 0x1400d88e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ExtraAnimSounds {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_ExtraAnimSounds(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_ExtraAnimSounds(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ExtraAnimSounds

// @f4 0x1400d8a00  bscore/BSTObjectArena.h:554
// Two-pointer value handed back by the cursor walk below.
struct PointerPair {
    void* first;
    void* second;

    PointerPair() {}
    PointerPair(const PointerPair& other)
    {
        first = other.first;
        second = other.second;
    }
};

// Cursor storage: seven pointer slots, of which the walk reads the four at
// 0x08, 0x18, 0x28 and 0x30.
struct UnkCursor {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

// The two markers are equal, so the walk stays on the current block: report
// the block's position, or the link stored at the end of the block when the
// position has reached it.
static PointerPair AtEnd(UnkCursor* cursor)
{
    PointerPair pair;
    void* position = cursor->unk28;

    if (cursor->unk18) {
        char* blockEnd = (char*)cursor->unk18 + 0xe00;
        if (position >= blockEnd) {
            void* link = *(void**)blockEnd;
            if (link)
                position = link;
        }
    }
    pair.first = position;
    pair.second = 0;
    return pair;
}

// The two markers differ, so the walk reports the element marker together
// with the pointer the cursor holds at 0x08; a null element yields a null
// position.
static PointerPair AtElement(UnkCursor* cursor)
{
    PointerPair pair;
    void* element = cursor->unk08;

    pair.second = element;
    pair.first = element ? cursor->unk30 : 0;
    return pair;
}

// Writes the current cursor position to out and returns out.
PointerPair* BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Begin(UnkCursor* cursor, PointerPair* out)
{
    *out = (cursor->unk30 == cursor->unk28) ? AtEnd(cursor) : AtElement(cursor);
    return out;
}
