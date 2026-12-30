// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include <stddef.h>
#include "shared/ManagedObject.h"
#include "shared/ReferenceHandle.h"
#include "shared/SavedContext.h"
#include "shared/ListNode.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSTArray_inst.h"
#include "shared/ReadWriteLock.h"
#include "shared/FACTION_RANK.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "fields/BSExtraData.h"
#include "types/BaseExtraList.h"
#include "types/ExtraCulledBone.h"
#include "types/REFR_LIGHT.h"
#include "types/ExtraCharge.h"
#include "types/RagDollData.h"
#include "types/BGSMessage.h"
#include "types/TESFaction.h"
#include "types/ExtraFactionChanges.h"
#include "types/BGSSoundOutput.h"
#include "types/TESCombatStyle.h"
#include "types/BGSRefAlias.h"
#include "types/TESObjectCELL.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraRefractionProperty.h"
#include "types/BGSKeyword.h"
#include "types/BSLight.h"
#include "types/TESTopic.h"
#include "types/BGSDialogueBranch.h"
#include "types/NiControllerSequence.h"
#include "types/BGSMusicType.h"
#include "types/TESImageSpace.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "BSSoundHandle.h"
#include "shared/Form.h"
#include "types/BGSOutfit.h"
#include "types/Crime.h"
#include "AIProcess.h"
#include "enums/BSContainer.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "enums/LeveledListAllBelowForce.h"
#include "enums/OBJECT_ACTION.h"
#include "types/ExtraDataList.h"
#include "types/BSAnimationGraphManager.h"

// @f4 0x14007fc10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExtraDataList_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataList_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExtraDataList_lambda_3917b636_operator_call

// @f4 0x14007fc60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExtraDataList_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataList_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ExtraDataList_lambda_4b841932_operator_call

// @f4 0x14007fcd0  bsmain/Setting.h:704
namespace ns_ExtraDataList_lambda_b4f61d57_operator_call {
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

int ExtraDataList_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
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
}   // namespace ns_ExtraDataList_lambda_b4f61d57_operator_call

// @f4 0x14007fd30  bsmain/Setting.h:728
namespace ns_ExtraDataList_lambda_8070c6ed_operator_call {
// ExtraDataList_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t ExtraDataList_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::ExtraDataList_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataList_lambda_8070c6ed_operator_call

// @f4 0x14007fd70  shared/extradata/ExtraDataList.cpp:260
namespace ns_BSExtraData_Compare {
struct BSExtraData {
    virtual void slot0();
    virtual bool isEqual();
    uint64_t pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    bool Compare(const BSExtraData* other);
};

bool BSExtraData::Compare(const BSExtraData* apCompare)
{
    if (apCompare && cEtype == apCompare->cEtype)
        return isEqual();
    return true;
}
}   // namespace ns_BSExtraData_Compare

// @f4 0x14007fd90  shared/extradata/ExtraDataList.cpp:272
namespace ns_BSExtraData_CompareImpl {
// Always false (a trivial override).
bool BSExtraData_CompareImpl()
{
    return false;
}
}   // namespace ns_BSExtraData_CompareImpl

// @f4 0x14007fda0  shared/extradata/ExtraDataList.cpp:2699
namespace ns_BSExtraData_CompareForUI {
struct BSExtraData {
    virtual void slot0();
    virtual bool isEqual();
    uint64_t pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

bool BSExtraData_CompareForUI(BSExtraData* self, BSExtraData* apCompare)
{
    if (apCompare && self->cEtype == apCompare->cEtype)
        return self->isEqual();
    return true;
}
}   // namespace ns_BSExtraData_CompareForUI

// @f4 0x14007fdc0  shared/extradata/ExtraDataList.cpp:549
namespace ns_BaseExtraList_SetHasExtra {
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


struct ExtraFlags
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint16_t d;
    uint8_t e;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;         // 0x00
    BSExtraData** ppTail;       // 0x08
    uint8_t* pFlags;            // 0x10

    void SetHasExtra(unsigned char acType);
};

// src: PC_PDB_2019 0x14007fdc0
void BaseExtraList::SetHasExtra(unsigned char acType)
{
    ScopedMemoryContext scope(0x5e);
    uint32_t index = acType >> 3;
    if (index < 0x1b)
    {
        if (!pFlags)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x1b, 0, false);
            ExtraFlags* flags = (ExtraFlags*)memory;
            pFlags = (uint8_t*)flags;
            flags->a = 0;
            flags->b = 0;
            flags->c = 0;
            flags->d = 0;
            flags->e = 0;
        }
        pFlags[index] |= (uint8_t)(1 << (acType & 7));
    }
}
}   // namespace ns_BaseExtraList_SetHasExtra

// @f4 0x14007fed0  shared/extradata/ExtraDataList.cpp:371
namespace ns_BaseExtraList_GetLastExtra {
// src: PC_PDB_2019 0x14007fed0
// One change from v3: name the TLS slots g_<address> (standards data names).

enum EXTRA_DATA_TYPE : int {};

class BSExtraData;

class BaseExtraList {
public:
	BSExtraData* pHead;
	BSExtraData** ppTail;
	unsigned char* pFlags;

protected:
	static BSExtraData* GetLastExtra(const BaseExtraList* apList, EXTRA_DATA_TYPE aeType);
	static void CheckDirty();
};

extern __declspec(thread) const BaseExtraList* BaseExtraList_pLastExtraList_global;
extern __declspec(thread) BSExtraData* BaseExtraList_ppLastExtraData_global[0xd6];

BSExtraData* BaseExtraList::GetLastExtra(const BaseExtraList* apList, EXTRA_DATA_TYPE aeType)
{
	BSExtraData* pretval = 0;
	if (apList == BaseExtraList_pLastExtraList_global) {
		CheckDirty();
		if ((unsigned int)aeType <= EXTRA_VOICE_TYPE) {
			pretval = BaseExtraList_ppLastExtraData_global[aeType];
		}
	}
	return pretval;
}
}   // namespace ns_BaseExtraList_GetLastExtra

// @f4 0x14007ff40  shared/extradata/ExtraDataList.cpp:396
namespace ns_BaseExtraList_SetLastExtra {
struct ExtraDataList;

struct BSExtraData
{
    void* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

const size_t extraTypeCount = 214;
extern __declspec(thread) ExtraDataList* BaseExtraList_pLastExtraList;
extern __declspec(thread) BSExtraData* BaseExtraList_ppLastExtraData[extraTypeCount];

void BaseExtraList_SetLastExtra(ExtraDataList* apList, BSExtraData* apExtra)
{
    if (!apList)
        return;

    if (apExtra)
    {
        if (apList != BaseExtraList_pLastExtraList)
        {
            memset(BaseExtraList_ppLastExtraData, 0, sizeof(BaseExtraList_ppLastExtraData));
            BaseExtraList_pLastExtraList = apList;
        }
        BaseExtraList_ppLastExtraData[apExtra->cEtype] = apExtra;
    }
}
}   // namespace ns_BaseExtraList_SetLastExtra

// @f4 0x140080040  shared/extradata/ExtraDataList.cpp:325
namespace ns_BaseExtraList_ClearLastExtraAll {
struct CachedForm;
extern int32_t BaseExtraList_iDirty;
extern __declspec(thread) int32_t BaseExtraList_iThreadDirty;
extern __declspec(thread) CachedForm* BaseExtraList_pLastExtraList;
extern __declspec(thread) unsigned char BaseExtraList_ppLastExtraData[0x6b0];

void BaseExtraList_ClearLastExtraAll(CachedForm* apList)
{
    ++BaseExtraList_iDirty;
    ++BaseExtraList_iThreadDirty;
    CachedForm*& cachedForm = BaseExtraList_pLastExtraList;
    if (apList == cachedForm)
    {
        memset(BaseExtraList_ppLastExtraData, 0, sizeof(BaseExtraList_ppLastExtraData));
        cachedForm = 0;
    }
}
}   // namespace ns_BaseExtraList_ClearLastExtraAll

// @f4 0x1400800a0  shared/extradata/ExtraDataList.cpp:338
namespace ns_BaseExtraList_CheckDirty {
typedef unsigned int code_t(...);


extern __declspec(thread) uint32_t BaseExtraList_iThreadDirty;
extern __declspec(thread) int64_t BaseExtraList_pLastExtraList;
extern __declspec(thread) unsigned int BaseExtraList_ppLastExtraData;
extern uint32_t BaseExtraList_iDirty;

void BaseExtraList_CheckDirty(void)
{
  int i2;

  i2 = (uint32_t)(BaseExtraList_iDirty);
  if (BaseExtraList_iThreadDirty != BaseExtraList_iDirty) {
    BaseExtraList_pLastExtraList = 0;
    memset((void *)((int64_t)&BaseExtraList_ppLastExtraData),0,1712);
    BaseExtraList_iThreadDirty = i2;
  }
  return;
}
}   // namespace ns_BaseExtraList_CheckDirty

// @f4 0x140080410  shared/extradata/ExtraDataList.cpp:605
namespace ns_BaseExtraList_AddExtra {
struct BSExtraData
{
    const void* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

struct BaseExtraList
{
    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;
    BSExtraData* AddExtra(BSExtraData* record);
};

void BaseExtraList_SetHasExtra(BaseExtraList* records, uint8_t type);

BSExtraData*BaseExtraList::AddExtra(BSExtraData* apExtra)
{
    BSExtraData* first = pHead;
    if (first)
    {
        const uint32_t type = apExtra->cEtype;
        switch (type)
        {
        case 0x0b:
        case 0x0d:
        case 0x2b:
            apExtra->pNext = first;
            pHead = apExtra;
            BaseExtraList_SetHasExtra(this, apExtra->cEtype);
            return apExtra;
        }
    }

    *ppTail = apExtra;
    ppTail = &apExtra->pNext;
    apExtra->pNext = 0;
    BaseExtraList_SetHasExtra(this, apExtra->cEtype);
    return apExtra;
}
}   // namespace ns_BaseExtraList_AddExtra

// @f4 0x140080480  shared/extradata/ExtraDataList.cpp:680
namespace ns_BaseExtraList_RemoveExtra_BSExtraData {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
uint64_t BaseExtraList_UnlinkExtra(uint64_t, uint64_t);

void BaseExtraList_RemoveExtra_BSExtraData(uint64_t self,int64_t apExtra,bool abDelete)

{

  uint64_t *value1;

  if (((apExtra != 0) &&

      (value1 = (uint64_t *)BaseExtraList_UnlinkExtra((uint64_t)(self),(uint64_t)(((fields::BSExtraData *)apExtra)->cEtype)),

      value1 != (uint64_t *)0x0)) && (abDelete != '\0')) {

    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(1));

  }

  return;

}
}   // namespace ns_BaseExtraList_RemoveExtra_BSExtraData

// @f4 0x1400804c0  shared/extradata/ExtraDataList.cpp:697
namespace ns_BaseExtraList_RemoveExtra_uchar {

// The list of extra data of an object, with one bit per kind that is present.
class BaseExtraList {
public:
    // One bit for every kind of extra data.
    struct PresenceBitfield {
        bool HasType(unsigned int auiType) const
        {
            const unsigned int uiIndex = auiType >> 3;
            if (uiIndex >= 0x1B) {
                return false;
            }
            return (m_aucBits[uiIndex] & (1 << (auiType % 8))) != 0;
        }

        unsigned char m_aucBits[0x1B];
    };

    bool HasType(unsigned char acType) const
    {
        return m_pPresence ? m_pPresence->HasType(acType) : false;
    }

    bool RemoveExtra(unsigned char acType);
    BSExtraData* UnlinkExtra(unsigned char acType);

    BSExtraData* m_pHead;
    BSExtraData** m_ppTail;
    PresenceBitfield* m_pPresence;
};

// src: PC_PDB_2019 0x1400804c0
bool BaseExtraList::RemoveExtra(unsigned char acType)
{
    bool bRemoved = false;
    if (HasType(acType)) {
        delete UnlinkExtra(acType);
        bRemoved = true;
    }
    return bRemoved;
}
}   // namespace ns_BaseExtraList_RemoveExtra_uchar

// @f4 0x140080530  shared/extradata/ExtraDataList.cpp:648
namespace ns_BaseExtraList_UnlinkExtra {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct BSExtraData
{
    void* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

struct BaseExtraList
{
    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;

    void ClearType(uint8_t type)
    {
        uint8_t* group = pFlags;
        if (group)
        {
            uint32_t byteIndex = type >> 3;
            if (byteIndex < 27)
            {
                group += byteIndex;
                *group &= static_cast<uint8_t>(~(1 << (type & 7)));
            }
        }
    }

    BSExtraData* BaseExtraList_UnlinkExtra(uint8_t type);
};

BSExtraData* BaseExtraList::BaseExtraList_UnlinkExtra(uint8_t acType)
{
    AllocationContext context;
    context.Enter(0x5e);
    BSExtraData* removed = 0;
    BSExtraData** link = &pHead;
    for (BSExtraData* record = *link; record && !removed; record = *link)
    {
        if (record->cEtype == acType)
        {
            if (&record->pNext == ppTail)
            {
                ppTail = link;
            }
            *link = record->pNext;
            removed = record;
            record->pNext = 0;
            ClearType(acType);
        }
        else
        {
            link = &record->pNext;
        }
    }
    context.Leave();
    return removed;
}
}   // namespace ns_BaseExtraList_UnlinkExtra

// @f4 0x140080600  shared/extradata/ExtraDataList.cpp:723
namespace ns_BaseExtraList_MoveExtraToList {
extern "C" {
void BaseExtraList_UnlinkExtra(void* owner, uint32_t type);
void BaseExtraList_SetHasExtra(void* list, uint32_t type);
}

// src: reasoned name
void InsertNodeByType(void* owner, uint8_t* apExtra, void** apNewList)
{
    if (apExtra) {
        if (apNewList) {
            BaseExtraList_UnlinkExtra(owner, apExtra[0x12]);

            void* head = apNewList[0];
            if (head) {
                const uint32_t type = apExtra[0x12];
                if (((type - 0x0B) & 0xFFFFFFDDu) == 0 && type != 0x2D) {
                    *reinterpret_cast<void**>(apExtra + 8) = head;
                    apNewList[0] = apExtra;
                    BaseExtraList_SetHasExtra(apNewList, apExtra[0x12]);
                    return;
                }
            }

            *static_cast<void**>(apNewList[1]) = apExtra;
            void** next = reinterpret_cast<void**>(apExtra + 8);
            apNewList[1] = next;
            *next = 0;
            BaseExtraList_SetHasExtra(apNewList, apExtra[0x12]);
        }
    }
}
}   // namespace ns_BaseExtraList_MoveExtraToList

// @f4 0x140080680  shared/extradata/ExtraDataList.cpp:739
namespace ns_BaseExtraList_GetExtraData {
struct BSExtraData {
    virtual ~BSExtraData() {}
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

struct BaseExtraList {
    BSExtraData* pHead;
    char pad08[8];
    uint8_t* pFlags;
    BSExtraData* GetExtraData(uint8_t type);
};

BSExtraData* BaseExtraList::GetExtraData(uint8_t acType)
{
    uint8_t* bits = pFlags;
    BSExtraData* found = nullptr;
    uint8_t wanted = acType;
    BaseExtraList* holder = this;
    if (!bits) return found;
    uint32_t idx = acType;
    uint32_t byte = idx >> 3;
    if (byte >= 0x1b) return found;
    bool present = (bits[byte] & (1u << (idx & 7))) != 0;
    bool* p = &present;
    if (!*p) return found;
    BSExtraData* node = holder->pHead;
    for (; node; node = node->pNext) {
        if (found) break;
        if (node->cEtype == wanted) found = node;
    }
    return found;
}
}   // namespace ns_BaseExtraList_GetExtraData

// @f4 0x1400806e0  shared/extradata/ExtraDataList.cpp:492
namespace ns_BaseExtraList_ItemsInList {

struct BaseExtraList {
    ListNode* pHead;
    uint32_t ItemsInList();
};

uint32_t BaseExtraList::ItemsInList()
{
    ListNode* p = pHead;
    uint32_t n = 0;
    while (p) {
        p = p->next;
        n++;
    }
    return n;
}
}   // namespace ns_BaseExtraList_ItemsInList

// @f4 0x140080710  shared/extradata/ExtraDataList.cpp:512
namespace ns_BaseExtraList_HasExtra {
struct BaseExtraList {
    char pad10[0x10];
    uint8_t* pFlags;
    bool HasExtra(uint8_t index);
};

bool BaseExtraList::HasExtra(uint8_t acType)
{
    uint8_t* d = pFlags;
    bool result = false;
    if (d) {
        uint32_t byte = acType >> 3;
        if (byte < 0x1b)
            result = (d[byte] & (1u << (acType & 7))) != 0;
    }
    return result;
}
}   // namespace ns_BaseExtraList_HasExtra

// @f4 0x140080750  shared/extradata/ExtraDataList.cpp:780
namespace ns_ExtraDataList_ctor {
class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class BaseExtraList
{
public:
    BaseExtraList() throw() : m_head(0), m_tail(&m_head), m_presence(0) {}

    void* m_head;           // 0x00
    void** m_tail;          // 0x08
    void* m_presence;       // 0x10
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraDataList() throw();

    BaseExtraList ExtraData;        // 0x08
    BSReadWriteLock ExtraRWLock;    // 0x20
};

// src: PC_PDB_2019 0x140080750
ExtraDataList::ExtraDataList() throw()
{
}
}   // namespace ns_ExtraDataList_ctor

// @f4 0x140080790  shared/extradata/ExtraDataList.cpp:786
namespace ns_ExtraDataList_dtor {
struct List;
struct Record
{
    unsigned __int64 field00;
    List* first;
};
extern void BaseExtraList_RemoveAll(void* list, bool destroyElements);

// src: reasoned - clears the embedded list while destroying its elements.
void ClearEmbeddedList(Record* record)
{
    BaseExtraList_RemoveAll(&record->first, true);
}
}   // namespace ns_ExtraDataList_dtor

// @f4 0x1400807b0  shared/extradata/ExtraDataList.cpp:2277
namespace ns_ExtraDataList_IsCopyableExtra {
uint8_t ExtraDataList_IsCopyableExtra(int64_t apExtra)

{

  uint8_t value1;

  value1 = 1;

  if (apExtra != 0) {

    switch(((fields::BSExtraData *)apExtra)->cEtype) {

    case 1:

    case 2:

    case 4:

    case 0xb:

    case 0xe:

    case 0xf:

    case 0x10:

    case 0x11:

    case 0x15:

    case 0x16:

    case 0x17:

    case 0x29:

    case 0x33:

    case 0x37:

    case 0x3f:

    case 0x4a:

    case 0x51:

    case 0x53:

    case 0x54:

    case 0x8a:

    case 0xa2:

    case 0xa7:

    case 0xad:

    case 0xae:

    case 0xbd:

    case 0xc3:

    case 0xc5:

    case 0xc6:

    case 0xd4:

      value1 = 0;

    }

  }

  return value1;

}
}   // namespace ns_ExtraDataList_IsCopyableExtra

// @f4 0x1400824e0  shared/extradata/ExtraDataList.cpp:2417
namespace ns_ExtraDataList_ShouldClearFor {
enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_FIRST = 0
};

class ExtraDataList
{
public:
    enum CLEAR_FOR
    {
        CLEAR_FOR_FIRST = 0
    };

    // src: PC_PDB_2019 0x1400824e0
    static bool ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor);
};

// src: PC_PDB_2019 0x1400824e0
bool ExtraDataList::ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor)
{
    bool result = false;
    switch (aeType) {
    case EXTRA_PERSISTENT_CELL:
    case EXTRA_KEYWORDS:
    case EXTRA_STARTINGPOSITION:
    case EXTRA_OWNERSHIP:
    case EXTRA_GLOBAL:
    case EXTRA_RANK:
    case EXTRA_HEALTH:
    case EXTRA_TIMELEFT:
    case EXTRA_CHARGE:
    case EXTRA_LEVELITEM:
    case EXTRA_OBJECTINSTANCE:
    case EXTRA_POISON:
    case EXTRA_STARTINGWORLDORCELL:
    case EXTRA_ALIAS_INSTANCE_ARRAY:
    case EXTRA_PROMOTED_REF:
    case EXTRA_OUTFIT_ITEM:
    case EXTRA_SHOULD_WEAR:
    case EXTRA_TEXTDISPLAY_DATA:
    case EXTRA_ENCHANTMENT:
    case EXTRA_UNIQUE_ID:
    case EXTRA_FLAGS:
    case EXTRA_INSTANCE_DATA:
    case EXTRA_MODRANK:
        break;
    case EXTRA_REFERENCE_HANDLE:
    case EXTRA_SCALE:
    case EXTRA_CANNOTWEAR:
    case EXTRA_BOUND_ARMOR:
    case EXTRA_FAVORITE:
    case EXTRA_FROMALIAS:
        result = aeFor != ::ExtraDataList::CF_CONTAINER;
        break;
    case EXTRA_LIGHT_DATA:
        result = aeFor != ::ExtraDataList::CF_REFERENCE;
        break;
    default:
        result = true;
        break;
    }
    return result;
}
}   // namespace ns_ExtraDataList_ShouldClearFor

// @f4 0x1400828b0  shared/extradata/ExtraDataList.cpp:2639
namespace ns_ExtraDataList_CompareListForContainer {
class ExtraDataList;
void ExtraDataList_CompareList(void*, void*, void (*)());
void ComparisonQualifiers_ContainerQualifier();

void ExtraDataList_CompareListForContainer(void* apArg1, void* arCompare)
{
    ExtraDataList_CompareList(apArg1, arCompare, ComparisonQualifiers_ContainerQualifier);
}
}   // namespace ns_ExtraDataList_CompareListForContainer

// @f4 0x1400828d0  shared/extradata/ExtraDataList.cpp:2647
namespace ns_ExtraDataList_CompareListForUI {
class ExtraDataList;
void ExtraDataList_CompareList(void*, void*, void (*)());
void ComparisonQualifiers_UIQualifier();

void ExtraDataList_CompareListForUI(void* apArg1, void* arCompare)
{
    ExtraDataList_CompareList(apArg1, arCompare, ComparisonQualifiers_UIQualifier);
}
}   // namespace ns_ExtraDataList_CompareListForUI

// @f4 0x140085bb0  shared/extradata/ExtraDataList.cpp:6423
namespace ns_ExtraDataList_SetAnimationGraphManager {
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
    void ExtraDataList_AddExtra(BSExtraData* data) throw();
public:
    BSExtraData* SetAnimationGraphManager(void* source);
};

void ExtraAnimGraphManager_SetAnimationGraphManager(BSExtraData* data, void* source);
BSExtraData* ExtraAnimGraphManager_ctor(void* memory, void* source);

BSExtraData* ExtraDataList::SetAnimationGraphManager(void* arspAnimationGraphManager)
{
    ContextSave context(0x5e);
    BSExtraData* data = GetByType(0x10);
    if (data) {
        ExtraAnimGraphManager_SetAnimationGraphManager(data, arspAnimationGraphManager);
    } else {
        void* block = HeapAllocate(0x28);
        if (block)
            data = ExtraAnimGraphManager_ctor(block, arspAnimationGraphManager);
        else
            data = 0;
        ExtraDataList_AddExtra(data);
    }
    context.Restore();
    return data;
}
}   // namespace ns_ExtraDataList_SetAnimationGraphManager

// @f4 0x140085c90  shared/extradata/ExtraDataList.cpp:6440
namespace ns_ExtraDataList_AddScriptedAnimDependentRefr {
// src: PC_PDB_2019 0x140085c90 (Shared/ExtraData/ExtraDataList.cpp)
// ExtraDataList::AddScriptedAnimDependentRefr: in the extra-data memory context, finds or adds the
// ExtraScriptedAnimDependence entry and records the reference's handle in it.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern char MemoryManager_Instance_cbuffer;            // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init fence

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

class BSUntypedPointerHandleBase {};
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle : public BSUntypedPointerHandleBase {};


// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};


// src: PC_PDB_2019 (ExtraScriptedAnimDependence, extra data type 0xAF, 0x30 bytes)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    ExtraScriptedAnimDependence() throw();
    void AddScriptedDependentManager(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) throw();

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    BSTArrayHeapAllocator kDependentRefsAllocator;   // 18 (BSTArray<BSPointerHandle<TESObjectREFR>>)
    BSTArrayBase kDependentRefs;                     // 28
};

class ExtraDataList;
// ExtraDataList::GetByType (its symbol spells BSExtraData as a struct, unlike AddExtra's)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, uint8_t aeType) throw();

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();

    void AddScriptedAnimDependentRefr(TESObjectREFR& arRefr);
};

void ExtraDataList::AddScriptedAnimDependentRefr(TESObjectREFR& arRefr)
{
    MemoryContextScope kScope(0x5e);
    ExtraScriptedAnimDependence* pExtra = static_cast<ExtraScriptedAnimDependence*>(ExtraDataList_GetExtraData(this, 0xaf));
    if (!pExtra)
    {
        pExtra = new ExtraScriptedAnimDependence();
        AddExtra(pExtra);
    }
    if (pExtra)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refrHandle = arRefr.GetHandle();
        pExtra->AddScriptedDependentManager(refrHandle);
    }
}
}   // namespace ns_ExtraDataList_AddScriptedAnimDependentRefr

// @f4 0x140085e90  shared/extradata/ExtraDataList.cpp:6481
namespace ns_ExtraDataList_AddCulledBone {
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

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

struct Param;

BSExtraData* ExtraCulledBone_ctor_BSFixedString(void* memory, void* a, Param* b) throw();
void ExtraCulledBone_AddCulledBone(BSExtraData* extra, void* a, Param* b) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_AddCulledBone(ExtraDataList* list, void* aCulledBoneC, Param* arParentBoneC)
{
    ScopedMemoryContext scope(0x5e);
    BSExtraData* extra = list->GetByType(0xc1);
    if (extra)
    {
        ExtraCulledBone_AddCulledBone(extra, aCulledBoneC, arParentBoneC);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
        extra = memory ? ExtraCulledBone_ctor_BSFixedString(memory, aCulledBoneC, arParentBoneC) : 0;
        ExtraDataList_AddExtra(list, extra);
    }
}
}   // namespace ns_ExtraDataList_AddCulledBone

// @f4 0x140085f70  shared/extradata/ExtraDataList.cpp:6498
namespace ns_ExtraDataList_RemoveCulledBone {
extern __declspec(thread) uint32_t etMemContextS;


struct WriteLockScope
{
    BSReadWriteLock* lock;

    void Unlock()
    {
        if (lock)
            lock->UnlockWrite();
    }
};

class BSExtraData
{
public:
    virtual void* Destroy(uint32_t flags);
};

struct ItemList
{
    void ExtraCulledBone_RemoveCulledBone(void* item);

    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t count;
};

struct BaseExtraList
{
    BSExtraData* BaseExtraList_UnlinkExtra(uint8_t type);
};

struct ExtraDataList
{
    ItemList* ExtraDataList_GetExtraData(uint8_t type);
    void ExtraDataList_RemoveCulledBone(void* item);

    const void* const* vtable;
    BaseExtraList map;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    BSReadWriteLock lock;
};

void ExtraDataList::ExtraDataList_RemoveCulledBone(void* aCulledBoneC)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x5e;
    ItemList* list = ExtraDataList_GetExtraData(0xc1);
    if (list)
    {
        list->ExtraCulledBone_RemoveCulledBone(aCulledBoneC);
        if (list->count == 0)
        {
            WriteLockScope scope = { &lock };
            scope.lock->LockForWrite();
            BSExtraData* removed = map.BaseExtraList_UnlinkExtra(list->type);
            if (removed)
                removed->Destroy(1);
            scope.Unlock();
        }
    }
    etMemContextS = saved.value;
}
}   // namespace ns_ExtraDataList_RemoveCulledBone

// @f4 0x140086040  shared/extradata/ExtraDataList.cpp:6514
namespace ns_ExtraDataList_RemoveCulledBonesForParent {
typedef uint64_t vfunc_t(...);

class ExtraDataList;
class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    BSExtraData * GetExtraData(unsigned char) const;
    void RemoveCulledBonesForParent(BSFixedString const & arParentBoneC);
};

// src: PC_PDB_2019 0x140086040
void ExtraDataList::RemoveCulledBonesForParent(BSFixedString const & arParentBoneC)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arParentBoneC;
    struct { uint8_t *v; } w_this_00;
    bool v1;
    uint8_t *v2;

    v1 = ((ExtraDataList *)(self))->HasExtra(0xc1);
    if (((v1) && (v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xc1))), v2 != (uint8_t *)0x0)) && (((ExtraCulledBone *)(v2))->RemoveCulledBonesForParent(*(BSFixedString const *)(a1)), *(int *)(v2 + 0x28) == 0)) {
        w_this_00.v = (uint8_t *)(self + 0x20);
        ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
        v2 = ((uint8_t *)(((BaseExtraList *)((uint8_t *)(self + 8)))->UnlinkExtra((uint8_t)v2[0x12])));
        if (v2 != (uint8_t *)0x0) {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
        }
        if (w_this_00.v != (uint8_t *)0x0) {
            ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
        }
    }
    return;
}
}   // namespace ns_ExtraDataList_RemoveCulledBonesForParent

// @f4 0x1400861c0  shared/extradata/ExtraDataList.cpp:6550
namespace ns_ExtraDataList_SetLight {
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


struct ExtraLight
{
    char header[0x18];
    char LightData[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    ExtraLight* SetLight(const REFR_LIGHT& arLightData);
};

ExtraLight* ExtraLight_ctor(void* memory, const REFR_LIGHT* light) throw();
void REFR_LIGHT_operator_assign(void* dest, const REFR_LIGHT* src) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraLight* extra) throw();

// src: PC_PDB_2019 0x1400861c0
ExtraLight* ExtraDataList::SetLight(const REFR_LIGHT& arLightData)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLight* extra = (ExtraLight*)GetByType(0x29);
    if (extra)
    {
        REFR_LIGHT_operator_assign(extra->LightData, &arLightData);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
        extra = memory ? ExtraLight_ctor(memory, &arLightData) : 0;
        ExtraDataList_AddExtra(this, extra);
    }
    return extra;
}
}   // namespace ns_ExtraDataList_SetLight

// @f4 0x140086890  shared/extradata/ExtraDataList.cpp:6699
namespace ns_ExtraDataList_SetOwnershipFormID {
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
class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : pNext(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw();
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;
};
// ownership payload of ExtraOwnership (neutral stand-in name)
struct OWNERSHIP_DATA
{
    OWNERSHIP_DATA() throw() : pOwner(0), uiOwner(0), bNoCrime(false) {}

    TESForm* pOwner;       // 0x18
    uint32_t uiOwner;   // 0x20
    bool bNoCrime;      // 0x24
};
class ExtraOwnership : public BSExtraData
{
public:
    ExtraOwnership() throw() : BSExtraData(0x21) {}
    virtual ~ExtraOwnership() throw();
    void SetOwnerFormID(uint32_t auiOwner) throw();
    OWNERSHIP_DATA d;
};
class ExtraDataList
{
public:
    void SetOwnershipFormID(uint32_t auiOwner, bool abNoCrime);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(uint8_t type) throw();
};

// src: PC_PDB_2019 0x140086890
void ExtraDataList::SetOwnershipFormID(uint32_t auiOwner, bool abNoCrime)
{
    ScopedMemoryContext scope(0x5e);
    if (auiOwner)
    {
        ExtraOwnership* extra = (ExtraOwnership*)GetExtraData(0x21);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
            extra = memory ? new (memory) ExtraOwnership() : 0;
            AddExtra(extra);
        }
        extra->SetOwnerFormID(auiOwner);
        extra->d.bNoCrime = abNoCrime;
    }
    else
    {
        RemoveExtra(0x21);
    }
}
}   // namespace ns_ExtraDataList_SetOwnershipFormID

// @f4 0x1400869a0  shared/extradata/ExtraDataList.cpp:6721
namespace ns_ExtraDataList_SetOwnedNoCrime {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t k);

struct S { char pad[0x24]; uint8_t f24; };

void ExtraDataList_SetOwnedNoCrime(ExtraDataList* unused, bool abNoCrime)
{
    uint8_t v = abNoCrime;
    void* p = ExtraDataList_GetExtraData(unused, 0x21);
    if (p)
        ((S*)p)->f24 = v;
}
}   // namespace ns_ExtraDataList_SetOwnedNoCrime

// @f4 0x1400869d0  shared/extradata/ExtraDataList.cpp:6747
namespace ns_ExtraDataList_SetGlobal {
struct MemoryManager;
class TESGlobal;

// Extra-data record of type 0x22 holding a TESGlobal pointer.
struct ExtraGlobal
{
    void* vtable;
    ExtraGlobal* next;
    uint8_t type;
    uint32_t flags;
    TESGlobal* global;
};

class ExtraDataList
{
public:
    void SetGlobal(TESGlobal* apGlobal);
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraGlobal* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraGlobal* extra);
ExtraGlobal* ExtraGlobal_ctor(void* memory, TESGlobal* global);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves and restores the thread's active allocation context.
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

// src: PC_PDB_2019 0x1400869d0
void ExtraDataList::SetGlobal(TESGlobal* apGlobal)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (apGlobal)
    {
        ExtraGlobal* extra = ExtraDataList_GetExtraData(this, 0x22);
        if (extra)
        {
            extra->global = apGlobal;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraGlobal));
            ExtraDataList_AddExtra(this, memory ? ExtraGlobal_ctor(memory, apGlobal) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(this, 0x22);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetGlobal

// @f4 0x140086ab0  shared/extradata/ExtraDataList.cpp:6763
namespace ns_ExtraDataList_SetRank {
struct MemoryManager;
struct ExtraDataList;

// An extra-data record of type 0x23 that carries one 32-bit value.
struct ExtraValue
{
    void* vtable;
    ExtraValue* next;
    uint8_t type;
    uint32_t flags;
    int32_t value;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

ExtraValue* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraValue* extra);
ExtraValue* ExtraRank_ctor(void* memory, int32_t value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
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

// Stores the value in the list's type-0x23 record, creating the record when it is missing; -1 removes it.
// The thread's allocation context is switched for the duration of the call.
void ExtraDataList_SetRank(ExtraDataList* list, int32_t aiRank)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (aiRank != -1)
    {
        ExtraValue* extra = ExtraDataList_GetExtraData(list, 0x23);
        if (extra)
        {
            extra->value = aiRank;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraValue));
            ExtraDataList_AddExtra(list, memory ? ExtraRank_ctor(memory, aiRank) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, 0x23);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetRank

// @f4 0x140086e60  shared/extradata/ExtraDataList.cpp:6781
namespace ns_ExtraDataList_SetHealth {
// Resolves the source object for the request.  src: reasoned name
extern "C" void* ExtraDataList_GetInstanceData(void* owner);
// Counts the uses of the resolved object.  src: reasoned name
extern "C" uint32_t TESHealthForm_GetFormHealth(void* request, void* object);
// Applies the computed volume scale to the owner.  src: reasoned name
extern "C" void ExtraDataList_SetHealthPerc(void* owner, float scale);

// Scales the requested volume by the object's use count, when it has one.
// src: reasoned name
void ScaleVolumeByUseCount(void* owner, void* apObj, float afHealth)
{
    void* object = ExtraDataList_GetInstanceData(owner);
    uint32_t count = TESHealthForm_GetFormHealth(apObj, object);

    if (count != 0) {
        float scale = afHealth / (float)count;
        ExtraDataList_SetHealthPerc(owner, scale);
    }
}
}   // namespace ns_ExtraDataList_SetHealth

// @f4 0x140087160  shared/extradata/ExtraDataList.cpp:6838
namespace ns_ExtraDataList_SetCurrentCharge {
struct MemoryManager;
struct ExtraDataList;


extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraCharge* ExtraDataList_GetExtraData(ExtraDataList* apList, uint8_t aucType);
ExtraCharge* ExtraDataList_AddExtra(ExtraDataList* apList, ExtraCharge* apExtra);
ExtraCharge* ExtraCharge_ctor(void* apMemory, float afCharge);
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);
void* MemoryManager_Allocate(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateExtra(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

struct AllocationContextScope
{
    int32_t iPrevious;

    void Enter(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave()
    {
        etMemContextS = iPrevious;
    }
};

// src: PC_PDB_2019 0x140087160
struct ExtraDataList
{
    void SetCurrentCharge(float afCharge);
};

void ExtraDataList::SetCurrentCharge(float afCharge)
{
    AllocationContextScope kScope;
    kScope.Enter(0x5e);
    ExtraCharge* pExtra = ExtraDataList_GetExtraData(this, 0x28);
    if (pExtra)
    {
        pExtra->fCharge = afCharge;
    }
    else
    {
        void* pMemory = AllocateExtra(sizeof(ExtraCharge));
        ExtraDataList_AddExtra(this, pMemory ? ExtraCharge_ctor(pMemory, afCharge) : 0);
    }
    kScope.Leave();
}
}   // namespace ns_ExtraDataList_SetCurrentCharge

// @f4 0x140087510  shared/extradata/ExtraDataList.cpp:7021
namespace ns_ExtraDataList_SetSound {
class ExtraDataList;
struct LocalTagEntry;

extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The pair stored with the entry; the first word is -1 when there is nothing to keep.
struct BSSoundHandle {
    uint32_t iSoundID;
    uint32_t second;
};

// The 0x20-byte entry kept for the tag: its pair sits at 0x18.
struct TagEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSSoundHandle pair;
};

TagEntry* ExtraSound_ctor(void* memory, BSSoundHandle pair);
void ExtraDataList_AddExtra(void*,LocalTagEntry*);
void ExtraDataList_RemoveExtra_uchar(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetSound(ExtraDataList* owner, const BSSoundHandle* afSound)
{
    AllocationContext scope;
    scope.Enter(0x5e);
    if (afSound->iSoundID != 0xffffffff) {
        TagEntry* entry = (TagEntry*)ExtraDataList_GetExtraData(owner, (char)0x4e);
        if (entry) {
            entry->pair = *afSound;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            TagEntry* created = memory ? ExtraSound_ctor(memory, *afSound) : 0;
            ExtraDataList_AddExtra(owner, (LocalTagEntry*)created);
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(owner, (char)0x4e);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetSound

// @f4 0x140087810  shared/extradata/ExtraDataList.cpp:6985
namespace ns_ExtraDataList_SetCreatureMovementSound {
struct MemoryManager;
struct ExtraDataList;


struct ExtraDataHeader
{
    void* dispatch;
    ExtraDataHeader* next;
    uint16_t linkFlags;
    uint8_t type;
};

struct ExtraCreatureMovementSound : ExtraDataHeader
{
    BSSoundHandle sound;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraCreatureMovementSound* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraCreatureMovementSound* extra);
ExtraCreatureMovementSound* ExtraCreatureMovementSound_ctor(void* memory, BSSoundHandle sound);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ExtraDataList_SetCreatureMovementSound(ExtraDataList* list, const BSSoundHandle& afSound)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    const uint8_t type = 0x86;
    if (afSound.iSoundID != uint32_t(-1))
    {
        ExtraCreatureMovementSound* extra = ExtraDataList_GetExtraData(list, type);
        if (extra)
        {
            extra->sound = afSound;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraCreatureMovementSound));
            ExtraDataList_AddExtra(list, memory ? ExtraCreatureMovementSound_ctor(memory, afSound) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, type);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetCreatureMovementSound

// @f4 0x1400878f0  shared/extradata/ExtraDataList.cpp:7003
namespace ns_ExtraDataList_SetActivateLoopSound {
class ExtraDataList;
struct LocalTagEntry;

extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The pair stored with the entry; the first word is -1 when there is nothing to keep.
struct BSSoundHandle {
    uint32_t iSoundID;
    uint32_t second;
};

// The 0x20-byte entry kept for the tag: its pair sits at 0x18.
struct TagEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSSoundHandle pair;
};

TagEntry* ExtraActivateLoopSound_ctor(void* memory, BSSoundHandle pair);
void ExtraDataList_AddExtra(void*,LocalTagEntry*);
void ExtraDataList_RemoveExtra_uchar(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetActivateLoopSound(ExtraDataList* owner, const BSSoundHandle* afSound)
{
    AllocationContext scope;
    scope.Enter(0x5e);
    if (afSound->iSoundID != 0xffffffff) {
        TagEntry* entry = (TagEntry*)ExtraDataList_GetExtraData(owner, (char)0x83);
        if (entry) {
            entry->pair = *afSound;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            TagEntry* created = memory ? ExtraActivateLoopSound_ctor(memory, *afSound) : 0;
            ExtraDataList_AddExtra(owner, (LocalTagEntry*)created);
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(owner, (char)0x83);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetActivateLoopSound

// @f4 0x1400879d0  shared/extradata/ExtraDataList.cpp:7076
namespace ns_ExtraDataList_SetSeedIndex {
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

struct BSExtraData
{
    char pad00[0x18];
    uint8_t value;          // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void SetSeedIndex(uint8_t value);
};

BSExtraData* ExtraSeed_ctor(void* memory, uint8_t value) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type) throw();

void ExtraDataList::SetSeedIndex(uint8_t aiSeed)
{
    ScopedMemoryContext scope(0x5e);
    if (aiSeed != 0xff)
    {
        BSExtraData* extra = GetByType(0x30);
        if (extra)
        {
            extra->value = aiSeed;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? ExtraSeed_ctor(memory, aiSeed) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(this, 0x30);
    }
}
}   // namespace ns_ExtraDataList_SetSeedIndex

// @f4 0x140087cd0  shared/extradata/ExtraDataList.cpp:7845
namespace ns_ExtraDataList_SetOriginalReferenceHandle {
struct ExtraDataList;

class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool Differs(const BSExtraData* other) const;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;

    BSExtraData(uint8_t recordType) : next(0), flags(0), type(recordType) {}
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    virtual ~ExtraReferenceHandles();
    virtual bool Differs(const BSExtraData* other) const;

    union
    {
        uint64_t bothHandles;
        struct
        {
            ReferenceHandle handle;
            ReferenceHandle auxiliaryHandle;
        };
    };

    ExtraReferenceHandles() : BSExtraData(0x1c), bothHandles(0) {}
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

bool CheckOKtoStoreHandle(ReferenceHandle* handle);
ExtraReferenceHandles* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraReferenceHandles* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

inline void* AllocateExtra(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

void ExtraDataList_SetOriginalReferenceHandle(ExtraDataList* list, const ReferenceHandle& handle)
{
    ReferenceHandle candidate = handle;
    if (CheckOKtoStoreHandle(&candidate))
    {
        AllocationContext context;
        context.Enter(0x5e);

        ExtraReferenceHandles* extra = ExtraDataList_GetExtraData(list, 0x1c);
        if (!extra && handle.value)
        {
            void* memory = AllocateExtra(sizeof(ExtraReferenceHandles));
            extra = memory ? new (memory) ExtraReferenceHandles : 0;
            ExtraDataList_AddExtra(list, extra);
        }
        if (extra)
            extra->handle = handle;

        context.Leave();
    }
}
}   // namespace ns_ExtraDataList_SetOriginalReferenceHandle

// @f4 0x140087dd0  shared/extradata/ExtraDataList.cpp:7866
namespace ns_ExtraDataList_SetContainerReferenceHandle {

template <uint32_t Bits, uint32_t GenBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;

    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
};


class BSExtraData
{
public:
    BSExtraData(uint8_t aType) : next(0), flags(0), type(aType) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    uint32_t refHandle;
    uint32_t containerHandle;

    ExtraReferenceHandles() : BSExtraData(0x1c), refHandle(0), containerHandle(0) {}
};

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    void SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef);
};

extern __declspec(thread) int32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

bool CheckOKtoStoreHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x140087dd0
void ExtraDataList::SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContRef)
{
    if (!CheckOKtoStoreHandle(ahContRef))
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraReferenceHandles* extra = static_cast<ExtraReferenceHandles*>(ExtraDataList_GetExtraData(this, 0x1c));
    if (!extra && ahContRef.handle != 0)
    {
        void* memory = AllocateExtra(sizeof(ExtraReferenceHandles));
        extra = memory ? new (memory) ExtraReferenceHandles() : 0;
        AddExtra(extra);
    }

    if (extra)
    {
        extra->containerHandle = ahContRef.handle;
    }

    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetContainerReferenceHandle

// @f4 0x140088060  shared/extradata/ExtraDataList.cpp:7942
namespace ns_ExtraDataList_SetPackageExtraTarget {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t x);
void ExtraDataList_SetPackageExtraTarget(ExtraDataList* a, int* ahRef)
{
    void* r = ExtraDataList_GetExtraData(a, 0x19);
    if (r) *(int*)((char*)r + 0x24) = *ahRef;
}
}   // namespace ns_ExtraDataList_SetPackageExtraTarget

// @f4 0x140088090  shared/extradata/ExtraDataList.cpp:7951
namespace ns_ExtraDataList_SetPackageExtraIndex {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t x);
void ExtraDataList_SetPackageExtraIndex(ExtraDataList* a, int aiIndex)
{
    uint32_t t = aiIndex;
    void* r = ExtraDataList_GetExtraData(a, 0x19);
    if (r) *(uint32_t*)((char*)r + 0x20) = t;
}
}   // namespace ns_ExtraDataList_SetPackageExtraIndex

// @f4 0x140088300  shared/extradata/ExtraDataList.cpp:8145
namespace ns_ExtraDataList_SetLevelItemExtra {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool alignedBlock) throw();

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class ExtraLeveledItem;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
ExtraLeveledItem* ExtraLeveledItem_ctor(ExtraLeveledItem* extra, uint32_t levItemFormID) throw();


// src: RTTI (ExtraLeveledItem, extra data type 0x2E).
class ExtraLeveledItem : public BSExtraData
{
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t levItemFormID;  // 18
};

class ExtraDataList
{
public:
    void SetLeveledItem(uint32_t levItemFormID);
};

// Reasoned name: updates or adds the ExtraLeveledItem entry of the list.
void ExtraDataList::SetLeveledItem(uint32_t aiLevItemFormID)
{
    MemoryContextScope scope(0x5e);
    ExtraLeveledItem* extra = (ExtraLeveledItem*)ExtraDataList_GetExtraData(this, 0x2e);
    if (!extra)
    {
        ExtraLeveledItem* memory = (ExtraLeveledItem*)ExtraLeveledItem::operator new(sizeof(ExtraLeveledItem));
        ExtraDataList_AddExtra(this, memory ? ExtraLeveledItem_ctor(memory, aiLevItemFormID) : 0);
    }
    else
        extra->levItemFormID = aiLevItemFormID;
}
}   // namespace ns_ExtraDataList_SetLevelItemExtra

// @f4 0x1400883d0  shared/extradata/ExtraDataList.cpp:8184
namespace ns_ExtraDataList_SetPersistentCell {
class TESObjectCELL;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct BSExtraData {
    void* vtable;
    BSExtraData* next;
    uint8_t type;
    void* owner;       // +0x18
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
public:
    void SetPersistentCell(TESObjectCELL* owner);
};

class ExtraOwner_ExtraPersistentCell_ctor : public BSExtraData {
public:
    ExtraOwner_ExtraPersistentCell_ctor(void* owner) throw();
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
};
extern void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
extern void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);

void ExtraDataList::SetPersistentCell(TESObjectCELL* apCell)
{
    ContextSave context(0x5e);
    if (apCell) {
        BSExtraData* existing = GetByType(0xb);
        if (!existing) {
            ExtraOwner_ExtraPersistentCell_ctor* created = new ExtraOwner_ExtraPersistentCell_ctor(apCell);
            ExtraDataList_AddExtra(this, created);
        } else {
            existing->owner = apCell;
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(this, 0xb);
    }
    context.Restore();
}
}   // namespace ns_ExtraDataList_SetPersistentCell

// @f4 0x140088830  shared/extradata/ExtraDataList.cpp:8262
namespace ns_ExtraDataList_SetRagDollDataFromCopy {
class ExtraDataList;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern "C" unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra_uchar(void* aList, unsigned char aType);
// ExtraRagDollData::ExtraRagDollData  // src: PDB 1.10.155
extern void* ExtraRagDollData_ctor(void* aMemory);
// RagDollData::RagDollData  // src: PDB 1.10.155
extern void* RagDollData_ctor(void* aMemory);
// RagDollData::Copy  // src: PDB 1.10.155
extern void RagDollData_Copy(void* aThis, void* apRagData);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

class RagDollData;
struct ExtraRagDollData
{
    char pad[0x18];
    void* pRagDollData; // src: PDB 1.10.155
};

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetRagDollDataFromCopy - ExtraDataList::SetRagDollDataFromCopy  // src: PC_PDB_2019 0x140088830
void ExtraDataList_SetRagDollDataFromCopy(ExtraDataList* aList, RagDollData* apRagData)
{
    Marker marker;

    if (apRagData != nullptr)
    {
        void* found = ExtraDataList_GetExtraData(aList, 0x14);
        ExtraRagDollData* extra;
        if (found == nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
            void* ragData = nullptr;
            if (memory)
                extra = (ExtraRagDollData*)ExtraRagDollData_ctor(memory);
            else
                extra = nullptr;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* ragMemory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
            if (ragMemory)
                ragData = RagDollData_ctor(ragMemory);
            extra->pRagDollData = ragData;
            ExtraDataList_AddExtra(aList, extra);
        }
        else
        {
            extra = (ExtraRagDollData*)found;
        }
        RagDollData_Copy(extra->pRagDollData, apRagData);
        etMemContextS = marker.saved;
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(aList, 0x14);
        etMemContextS = marker.saved;
    }
}
}   // namespace ns_ExtraDataList_SetRagDollDataFromCopy

// @f4 0x140088a50  shared/extradata/ExtraDataList.cpp:8003
namespace ns_ExtraDataList_GetPackageExtraDoneOnce {
uint64_t ExtraDataList_GetExtraData(uint64_t, uint8_t);

uint64_t ExtraDataList_GetPackageExtraDoneOnce(uint64_t self)
{
    const uint64_t callResult1 = ExtraDataList_GetExtraData(self, 0x19);
    if (!(callResult1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x2a);
        return static_cast<uint64_t>(static_cast<uint32_t>(value2));
    }
    return callResult1;
}
}   // namespace ns_ExtraDataList_GetPackageExtraDoneOnce

// @f4 0x140088a80  shared/extradata/ExtraDataList.cpp:7987
namespace ns_ExtraDataList_SetPackageExtraActionComplete {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetPackageExtraActionComplete(ExtraDataList* self, bool abFlag)
{
    uint8_t v = abFlag;
    void* p = ExtraDataList_GetExtraData(self, 0x19);
    if (p)
        *(uint8_t*)((char*)p + 0x28) = v;
}
}   // namespace ns_ExtraDataList_SetPackageExtraActionComplete

// @f4 0x140088ab0  shared/extradata/ExtraDataList.cpp:8405
namespace ns_ExtraDataList_SetDistantDataNormal {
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


class ExtraDistantData : public BSExtraData
{
public:
    ExtraDistantData() throw();
    NiPoint3 vNormal;       // 0x18
};

class ExtraDataList
{
public:
    void SetDistantDataNormal(const NiPoint3& aNormal);
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
};

// src: PC_PDB_2019 0x140088ab0
void ExtraDataList::SetDistantDataNormal(const NiPoint3& aNormal)
{
    ScopedMemoryContext scope(0x5e);
    ExtraDistantData* extra = (ExtraDistantData*)GetExtraData(0x13);
    if (!extra)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraDistantData() : 0;
        AddExtra(extra);
    }
    extra->vNormal.x = aNormal.x;
    extra->vNormal.y = aNormal.y;
    extra->vNormal.z = aNormal.z;
}
}   // namespace ns_ExtraDataList_SetDistantDataNormal

// @f4 0x140088b90  shared/extradata/ExtraDataList.cpp:8422
namespace ns_ExtraDataList_UpdateDistantData {
class ExtraDataList;
class TESObjectLAND;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra_uchar(void* aList, unsigned char aType);
// ExtraDistantData::ExtraDistantData  // src: PDB 1.10.155
extern void* ExtraDistantData_ctor_ExtraDataObjects(void* aMemory);
// ExtraDistantData::UpdateFromLand  // src: PDB 1.10.155
extern void ExtraDistantData_UpdateFromLand(void* aExtra, void* apLand, const void* aCoord);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_UpdateDistantData - ExtraDataList::UpdateDistantData  // src: PDB 1.10.155
void ExtraDataList_UpdateDistantData(ExtraDataList* aList, TESObjectLAND* apLand, const void* aCoord)
{
    Marker marker;

    if (apLand != nullptr)
    {
        void* extra = ExtraDataList_GetExtraData(aList, 0x13);
        if (extra == nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
            if (memory)
                extra = ExtraDistantData_ctor_ExtraDataObjects(memory);
            else
                extra = nullptr;
            ExtraDataList_AddExtra(aList, extra);
        }
        ExtraDistantData_UpdateFromLand(extra, apLand, aCoord);
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(aList, 0x13);
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_ExtraDataList_UpdateDistantData

// @f4 0x140088d60  shared/extradata/ExtraDataList.cpp:8169
namespace ns_ExtraDataList_SetOutfitItemExtra {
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

struct BSExtraData
{
    char pad00[0x18];
    uint32_t value;         // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraOutfitItem : public BSExtraData
{
public:
    ExtraOutfitItem(uint32_t item) throw();
};


void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList_SetOutfitItemExtra(ExtraDataList* list, BGSOutfit* apOutfit)
{
    ScopedMemoryContext scope(0x5e);
    BSExtraData* extra = list->GetByType(0x8e);
    if (!extra)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraOutfitItem(apOutfit->iFormID) : 0;
        ExtraDataList_AddExtra(list, extra);
    }
    else
    {
        extra->value = apOutfit->iFormID;
    }
}
}   // namespace ns_ExtraDataList_SetOutfitItemExtra

// @f4 0x140089110  shared/extradata/ExtraDataList.cpp:11540
namespace ns_ExtraDataList_HasFollower {

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
	uint32_t iBits;	// 00
};


// Takes the read lock and keeps its address for the matching unlock.  src: reasoned
struct ReadLockScope
{
	explicit ReadLockScope(BSReadWriteLock* pLock_) : pLock(pLock_) { pLock->LockForRead(); }

	BSReadWriteLock* pLock;
};

class BSIntrusiveRefCounted
{
public:
	uint32_t refCount;	// 00
	uint32_t pad04;		// 04
};

// One entry of an extra data block's handle array: 8 bytes, the handle in the low half.
struct ExtraFollowerHandle
{
	uint32_t iBits;	// 00
	uint32_t pad04;	// 04
};


// The extra data block that holds the follower handles of an extra data list.
class ExtraFollower : public BSExtraData
{
public:
	ExtraFollowerHandle* pHandles;	// 18
	uint32_t uiCapacity;		// 20
	uint32_t pad24;			// 24
	uint32_t uiCount;		// 28
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	char pad08[0x18];			// the extra data chain
	mutable BSReadWriteLock ExtraRWLock;	// 20

	BSExtraData* GetExtraData(uint8_t ucType) const;
	bool HasFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > const& ahActor) const;
};

// src: PC_PDB_2019 0x140089110
bool ExtraDataList::HasFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > const& ahActor) const
{
	bool bHasFollower;

	ReadLockScope scope(&ExtraRWLock);

	ExtraFollower* pFollowers = static_cast<ExtraFollower*>(GetExtraData(0x1D));
	if (pFollowers != nullptr)
	{
		uint32_t uiCount = pFollowers->uiCount;
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < uiCount; ++i)
		{
			if (uiIndex != (uint32_t)-1)
				break;
			if (pFollowers->pHandles[i].iBits == ahActor.iBits)
				uiIndex = i;
		}
		if (uiIndex != (uint32_t)-1)
			bHasFollower = true;
		else
			bHasFollower = false;
	}
	else
	{
		bHasFollower = false;
	}

	if (scope.pLock != nullptr)
		scope.pLock->UnlockRead();

	return bHasFollower;
}
}   // namespace ns_ExtraDataList_HasFollower

// @f4 0x1400891b0  shared/extradata/ExtraDataList.cpp:11569
namespace ns_ExtraDataList_GetFollowerExtra {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFollower and the locked ExtraDataList lookup.
BSExtraData* GetFollowerExtraData(ExtraDataList* list)
{
    const unsigned char followerType = 0x1d;
    return ExtraDataList_GetExtraData(list, followerType);
}
}   // namespace ns_ExtraDataList_GetFollowerExtra

// @f4 0x1400891c0  shared/extradata/ExtraDataList.cpp:11575
namespace ns_ExtraDataList_RemoveFollowerExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFollower type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveFollowerExtraData(ExtraDataList* list)
{
    const unsigned char followerType = 0x1d;
    return ExtraDataList_RemoveExtra_uchar(list, followerType);
}
}   // namespace ns_ExtraDataList_RemoveFollowerExtra

// @f4 0x1400891d0  shared/extradata/ExtraDataList.cpp:11550
namespace ns_ExtraDataList_RemoveFollower {
// src: PC_PDB_2019 0x1400891d0

extern __declspec(thread) uint32_t etMemContextS;


template <unsigned BITS, unsigned SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t value;
    BSUntypedPointerHandle() throw() : value(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : value(o.value) {}
};

template <class T, class H>
class BSPointerHandle {
public:
    H handle;
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& o) throw() : handle(o.handle) {}
};


class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(uint8_t aeType) throw();
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) throw();

    BaseExtraList ExtraData;      // +0x08
    BSReadWriteLock ExtraRWLock;  // +0x20
};

struct AutoAllocContext {
    uint32_t prev;
    explicit AutoAllocContext(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

void ExtraDataList::RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) throw()
{
    AutoAllocContext ctx(0x5e);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(ExtraRWLock);

    BSExtraData* extra = GetByType(0x1d);
    if (extra) {
        uint32_t found = 0xffffffff;
        uint32_t i = 0;
        uint32_t count = *(uint32_t*)((char*)extra + 0x28);
        if (count != 0) do {
            if (found != 0xffffffff) break;
            if (*(uint32_t*)(*(char**)((char*)extra + 0x18) + (size_t)i * 8) == ahActor.handle.value) found = i;
            ++i;
        } while (i < count);
        if (found != 0xffffffff) {
            uint32_t remaining = count - found - 1;
            uint32_t toMove = remaining < 1 ? remaining : 1;
            BSTArrayBase* array = (BSTArrayBase*)((char*)extra + 0x28);
            array->MoveItems(*(void**)((char*)extra + 0x18), found, count - toMove, toMove, 8);
            --*(uint32_t*)((char*)extra + 0x28);
        }
    }
}
}   // namespace ns_ExtraDataList_RemoveFollower

// @f4 0x1400892e0  shared/extradata/ExtraDataList.cpp:11381
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTextDisplayData and the locked ExtraDataList lookup.
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list)
{
    const unsigned char textDisplayDataType = 0x99;
    return ExtraDataList_GetExtraData(list, textDisplayDataType);
}

// @f4 0x1400892f0  shared/extradata/ExtraDataList.cpp:11388
namespace ns_ExtraDataList_UnlinkTextData {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_UnlinkExtra(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTextDisplayData and the list unlink operation.
BSExtraData* DetachTextDisplayData(ExtraDataList* list)
{
    const unsigned char textDisplayDataType = 0x99;
    return ExtraDataList_UnlinkExtra(list, textDisplayDataType);
}
}   // namespace ns_ExtraDataList_UnlinkTextData

// @f4 0x140089300  shared/extradata/ExtraDataList.cpp:11397
namespace ns_ExtraDataList_SetTextData {
// src: PC_PDB_2019 0x140089300
// ExtraDataList::SetTextData

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
    extern char str_empty[];
    void atexit_BSFixedStringCS_QEmptyString_empty();
    int atexit(void (*fn)());
    void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* self, size_t size, unsigned int align, bool debug);
    void* ExtraDataList_GetExtraData(void* self, unsigned char type);
    void* ExtraDataList_AddExtra(void* self, void* extra);
    void* ExtraTextDisplayData_ctor_BGSMessage(void* mem, void* msg, void* quest, unsigned int inst);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text) throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& other) throw();
    char data[8];
};
extern "C" BSFixedStringCS BSFixedStringCS_QEmptyString_empty;

class TESQuest;


class BGSMessage;
struct ExtraTextDisplayData {
    void* vtable;
    char pad[0x10];
    BSFixedStringCS name;   // +0x18
    BGSMessage* message;          // +0x20
    TESQuest* quest;            // +0x28
    unsigned int instance;  // +0x30
};

struct ExtraDataList {
    BSIntrusiveRefCounted refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    void SetTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, unsigned int auiOwnerInstance) throw();
};

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS; etMemContextS = 0x5e; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

void ExtraDataList::SetTextData(BGSMessage* apDisplayNameText, TESQuest* apOwnerQuest, unsigned int auiOwnerInstance) throw()
{
    AutoAllocContext ctx;

    void* existing = ExtraDataList_GetExtraData(this, 0x99);
    if (!existing) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
        void* data = mem ? ExtraTextDisplayData_ctor_BGSMessage(mem, apDisplayNameText, apOwnerQuest, auiOwnerInstance) : mem;
        ExtraDataList_AddExtra(this, data);
    } else {
        if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            BSFixedStringCS_QEmptyString_empty.BSFixedStringCS::BSFixedStringCS(str_empty);
            atexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        ExtraTextDisplayData* p = (ExtraTextDisplayData*)existing;
        p->name = BSFixedStringCS_QEmptyString_empty;
        p->message = apDisplayNameText;
        p->quest = apOwnerQuest;
        p->instance = auiOwnerInstance;
    }
}
}   // namespace ns_ExtraDataList_SetTextData

// @f4 0x140089440  shared/extradata/ExtraDataList.cpp:11418
namespace ns_ExtraDataList_SetOverrideName {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    char pad00[0x10];
    uint16_t flags;         // 0x10
    char pad12[0x06];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void SetOverrideName(const char* text);
};

class ExtraTextDisplayData : public BSExtraData
{
public:
    ExtraTextDisplayData() throw();
};

void InitializeTextIfEmpty(void* extra, const char* text) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::SetOverrideName(const char* apName)
{
    if (apName && *apName)
    {
        BSExtraData* extra = GetByType(0x99);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x48, 0, false);
            extra = memory ? new (memory) ExtraTextDisplayData() : 0;
            ExtraDataList_AddExtra(this, extra);
        }
        InitializeTextIfEmpty(extra, apName);
        extra->flags |= 1;
    }
}
}   // namespace ns_ExtraDataList_SetOverrideName

// @f4 0x140089600  shared/extradata/ExtraDataList.cpp:11351
namespace ns_ExtraDataList_GetModRank {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint32_t ExtraDataList_GetModRank(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0xc9);
    uint32_t result = 0xffffffff;
    if (p)
        result = *(uint32_t*)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetModRank

// @f4 0x140089630  shared/extradata/ExtraDataList.cpp:11362
namespace ns_ExtraDataList_SetModRank {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct BSExtraData
{
    BSExtraData() throw() : next(0), pad10(0) {}
    virtual void v0();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraModRank : public BSExtraData
{
public:
    ExtraModRank() throw() : rank(0) { type = 0xc9; }
    virtual void v0();
    uint32_t rank;              // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void ExtraDataList_AddExtra(BSExtraData* node) throw();
    void ExtraDataList_RemoveExtra_uchar(uint8_t type) throw();

    void SetModRank(uint32_t value) throw();
};

void ExtraDataList::SetModRank(uint32_t auiRank) throw()
{
    if (auiRank == 0xffffffff)
    {
        ExtraDataList_RemoveExtra_uchar(0xc9);
        return;
    }
    ExtraModRank* extra = (ExtraModRank*)GetByType(0xc9);
    if (!extra)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraModRank() : 0;
        ExtraDataList_AddExtra(extra);
    }
    extra->rank = auiRank;
}
}   // namespace ns_ExtraDataList_SetModRank

// @f4 0x1400896f0  shared/extradata/ExtraDataList.cpp:11461
namespace ns_ExtraDataList_SetActivateText {

// src: reasoned names for the extra-data kind and its allocation context
enum : unsigned char
{
    kActivateText = 0xC4
};

enum : unsigned int
{
    kExtraDataAllocationContext = 0x5E,
    kMemoryManagerInitialized = 2
};

// src: PC_PDB_2019 0x141b0efd0, 0x141b0f450
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

    static MemoryManager& GetSingleton() throw()
    {
        if (MemoryManager_Instance_uiinitFence != kMemoryManagerInitialized)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence) throw();

private:
    static char MemoryManager_Instance_cbuffer[];
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// src: RTTI for BSExtraData and ExtraActivateText, reasoned field names
class BSExtraData
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
    explicit BSExtraData(unsigned char type) throw() : next(nullptr), flags(0), type(type) {}
    virtual ~BSExtraData();

private:
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
};

class ExtraActivateText : public BSExtraData
{
public:
    ExtraActivateText() throw() : BSExtraData(kActivateText), text(nullptr) {}
    ~ExtraActivateText() override;

    BGSMessage* text;
};

// src: PC_PDB_2019 0x1400436a0, 0x140042fa0, 0x140043ea0
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    bool RemoveExtra(unsigned char type) throw();
    void SetActivateText(BGSMessage* apText);
};

// src: reasoned name for the active thread-local allocation context
extern __declspec(thread) unsigned int etMemContextS;

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    explicit AutoMemContext(unsigned int context) throw() : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() throw() { etMemContextS = previous; }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x1400896f0
void ExtraDataList::SetActivateText(BGSMessage* apText)
{
    AutoMemContext context(kExtraDataAllocationContext);

    if (apText)
    {
        ExtraActivateText* extra = static_cast<ExtraActivateText*>(GetExtraData(kActivateText));
        if (!extra)
        {
            extra = new ExtraActivateText;
            AddExtra(extra);
        }
        extra->text = apText;
    }
    else
    {
        RemoveExtra(kActivateText);
    }
}
}   // namespace ns_ExtraDataList_SetActivateText

// @f4 0x1400897f0  shared/extradata/ExtraDataList.cpp:11616
namespace ns_ExtraDataList_AddLargeRefOwnerCell {
class ExtraDataList;


struct ExtraLargeRefOwnerCells
{
    char pad[0x18];
    BSTArray<TESForm*, BSTArrayHeapAllocator> cells;
};

extern "C" ExtraLargeRefOwnerCells* ExtraLargeRefOwnerCells_ctor(ExtraLargeRefOwnerCells* pThis);

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aAligned);
protected:
    friend class ExtraDataList;
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern "C" BSExtraData* ExtraDataList_AddExtra(ExtraDataList* pList, BSExtraData* apData);

extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSpinLock ExtraLargeRefOwnerCells_Lock;

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);

    // src: PC_PDB_2019 0x1400897f0
    void AddLargeRefOwnerCell(TESObjectCELL* apCell);
};

void ExtraDataList::AddLargeRefOwnerCell(TESObjectCELL* apCell)
{
    struct Locals { uint32_t saved; } locals;
    locals.saved = etMemContextS;
    etMemContextS = 0x5e;
    if (apCell) {
        BSExtraData* data = GetByType(0xa5);
        if (!data) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* fresh = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
            ExtraLargeRefOwnerCells* made = fresh ? ExtraLargeRefOwnerCells_ctor((ExtraLargeRefOwnerCells*)fresh) : 0;
            ExtraDataList_AddExtra(this, (BSExtraData*)made);
            data = (BSExtraData*)made;
        }
        TESForm* const cell = apCell;
        ExtraLargeRefOwnerCells_Lock.Lock();
        AddUnique<TESForm*, BSTArrayHeapAllocator>(((ExtraLargeRefOwnerCells*)data)->cells, cell);
        ExtraLargeRefOwnerCells_Lock.Unlock();
    }
    etMemContextS = locals.saved;
}
}   // namespace ns_ExtraDataList_AddLargeRefOwnerCell

// @f4 0x140089d30  shared/extradata/ExtraDataList.cpp:17050
namespace ns_ExtraDataList_ApplyKeywordOverrides_BSScrapArray {
class BGSKeyword;
template <class T> class BSScrapArray { public: T* pData; unsigned uCount; unsigned uCapacity; };
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};
class ExtraKeywords : public BSExtraData { public: void ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const throw(); };
struct PresenceBitfield
{
    unsigned char bits[0x18];
    bool HasType(unsigned t) const { return (bool)((bits[t >> 3] >> (t & 7)) & 1); }
};
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    PresenceBitfield* pPresence;
    bool HasType(unsigned t) const { if (pPresence) return pPresence->HasType(t); return false; }
    BSExtraData* GetByType(unsigned t) const
    {
        BSExtraData* pFound = 0;
        if (HasType(t))
        {
            for (BSExtraData* p = pHead; p && !pFound; p = p->pNext)
                if (p->ucType == t)
                    pFound = p;
        }
        return pFound;
    }
};
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    void ApplyKeywordOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};
// src: PC_PDB_2019 0x140089d30
void ExtraDataList::ApplyKeywordOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const
{
    BSAutoReadLock lock(&ExtraRWLock);
    const ExtraKeywords* pKeywords = (const ExtraKeywords*)ExtraData.GetByType(0xC);
    if (pKeywords)
        pKeywords->ApplyOverrides(arOutKeywords);
}
}   // namespace ns_ExtraDataList_ApplyKeywordOverrides_BSScrapArray

// @f4 0x140089f10  shared/extradata/ExtraDataList.cpp:17491
namespace ns_ExtraDataList_GetLegendaryMod {
extern "C" {
void* ExtraDataList_GetExtraData(void* object, uint8_t type);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6(void* collection, void* visitor);
}

// src: reasoned name from the type lookup and visitor result.
void* FindEntryInType35Collection(void* object)
{
    void* pretmod = 0;
    void* collection = ExtraDataList_GetExtraData(object, 0x35);
    if (collection) {
        bool active = true;
        void** output = &pretmod;
        void* state[] = { &active, &output };
        void** visitor = state;
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_1460dde6(collection, &visitor);
    }
    return pretmod;
}
}   // namespace ns_ExtraDataList_GetLegendaryMod

// @f4 0x14008a080  shared/extradata/ExtraDataList.cpp:17528
namespace ns_ExtraDataList_DecTransCellCount {

class BSExtraData {
public:
    virtual void Release(uint32_t flags);
};

struct ExtraDataList_DecTransCellCount_Entry {
    char unknown0[0x12];
    uint8_t kind;
    char unknown13[5];
    uint32_t count;
};

struct ExtraDataList {
    char unknown0[8];
    char registry[0x18];
    BSReadWriteLock lock;

    uint32_t ExtraDataList_DecTransCellCount();
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
ExtraDataList_DecTransCellCount_Entry* ExtraDataList_GetExtraData(ExtraDataList* owner, uint8_t kind);
BSExtraData* BaseExtraList_UnlinkExtra(void* registry, uint32_t kind);

// Drops one count from the entry registered under kind 0x7f and, when it reaches zero, releases its handler, under the write lock.
uint32_t ExtraDataList::ExtraDataList_DecTransCellCount()
{
    BSReadWriteLock* outer = &lock;
    BSReadWriteLock_LockForWrite(outer);
    ExtraDataList_DecTransCellCount_Entry* entry = ExtraDataList_GetExtraData(this, 0x7f);
    uint32_t remaining = 0;
    if (entry) {
        uint32_t count = entry->count;
        if (count) {
            remaining = count - 1;
            entry->count = remaining;
        }
        if (!count || remaining == 0) {
            BSReadWriteLock* inner = &lock;
            BSReadWriteLock_LockForWrite(inner);
            BSExtraData* handler = BaseExtraList_UnlinkExtra(registry, entry->kind);
            if (handler) {
                handler->Release(1);
            }
            if (inner) {
                inner->UnlockWrite();
            }
        }
    }
    if (outer) {
        outer->UnlockWrite();
    }
    return remaining;
}
}   // namespace ns_ExtraDataList_DecTransCellCount

// @f4 0x14008a130  shared/extradata/ExtraDataList.cpp:17550
namespace ns_ExtraDataList_GetTransCellCount {
// The object holding the lock at +0x20.  src: reasoned name
struct ExtraDataList
{
    uint8_t    pad000[0x20];
    BSSpinLock lock;   // +0x20
    uint32_t GetTransCellCount();
};

// The record returned by the lookup.  src: reasoned name
struct Record
{
    uint8_t  pad000[0x18];
    uint32_t field18;   // +0x18
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" Record* ExtraDataList_GetExtraData(ExtraDataList* self, uint8_t kind);

// Holds the lock for the length of the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Returns the lookup record's value under the object's lock.  src: reasoned name
uint32_t ExtraDataList::GetTransCellCount()
{
    LockGuard guard(lock);

    Record* record = ExtraDataList_GetExtraData(this, 0x7f);
    uint32_t value = record != NULL ? record->field18 : 0;
    return value;
}
}   // namespace ns_ExtraDataList_GetTransCellCount

// @f4 0x14008a180  shared/extradata/ExtraDataList.cpp:6730
namespace ns_ExtraDataList_SetLockList {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
struct MemoryScope {
    explicit MemoryScope(uint32_t value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~MemoryScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
	void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Child
{
	char pad[0x18];
	void* value;
};

struct Owner;

Child* ExtraDataList_GetExtraData(Owner* self, uint8_t kind) throw();
Child* ExtraLockList_ctor(void* memory, void* value) throw();
void ExtraDataList_AddExtra(Owner* self, Child* child) throw();
void ExtraDataList_RemoveExtra_uchar(Owner* self, uint8_t kind) throw();

void ExtraDataList_SetLockList(Owner* self, TESForm* apList)
{
	MemoryScope scope(0x5e);

	if (apList) {
		Child* child = ExtraDataList_GetExtraData(self, 0xa3);
		if (child) {
			child->value = apList;
		} else {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
			child = memory ? ExtraLockList_ctor(memory, apList) : 0;
			ExtraDataList_AddExtra(self, child);
		}
	} else {
		ExtraDataList_RemoveExtra_uchar(self, 0xa3);
	}

}
}   // namespace ns_ExtraDataList_SetLockList

// @f4 0x14008a430  shared/extradata/ExtraDataList.cpp:17200
namespace ns_ExtraDataList_GetInstanceData {

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* pLock) : pLock(pLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};


class TESBoundObject;
class ExtraInstanceData : public BSExtraData
{
public:
    TESBoundObject* pad18;
    TBO_InstanceData* pData;
};

class BaseExtraList
{
public:
    struct PresenceBitfield
    {
        bool HasType(unsigned char ucType) const
        {
            unsigned int uiIndex = ucType >> 3;
            if (uiIndex < 0x1b)
                return (ucBits[uiIndex] & (1 << (ucType & 7))) != 0;
            return false;
        }

        unsigned char ucBits[0x1b];
    };

    BSExtraData* GetExtraData(unsigned char ucType) const
    {
        BSExtraData* pFound = 0;
        if (pPresence && pPresence->HasType(ucType))
        {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
            {
                if (pExtra->ucType == ucType)
                    pFound = pExtra;
            }
        }
        return pFound;
    }

    BSExtraData* pHead;
    BSExtraData** ppTail;
    PresenceBitfield* pPresence;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    void* vtbl;
    BaseExtraList kExtraData;
    mutable BSReadWriteLock kExtraRWLock;
};

// src: PC_PDB_2019 0x14008a430
TBO_InstanceData* ExtraDataList::GetInstanceData() const
{
    BSAutoReadLock kLock(&kExtraRWLock);
    TBO_InstanceData* pData = 0;
    ExtraInstanceData* pExtra = static_cast<ExtraInstanceData*>(kExtraData.GetExtraData(0xba));
    if (pExtra)
        pData = pExtra->pData;
    return pData;
}
}   // namespace ns_ExtraDataList_GetInstanceData

// @f4 0x14008a5e0  shared/extradata/ExtraDataList.cpp:14314
namespace ns_ExtraDataList_SetFavorite {

struct BSExtraData
{
    const void* vtable;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
    uint8_t pad13;
    uint32_t pad14;
    char quickkeyIndex;
    uint8_t pad19[7];
};

class ExtraDataList
{
public:
    void SetFavorite(char acQuickkeyIndex);
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* ExtraFavorite_vftable;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline BSExtraData* InitExtraFavorite(BSExtraData* extra, char quickkeyIndex)
{
    extra->next = 0;
    extra->flags = 0;
    extra->vtable = &ExtraFavorite_vftable;
    extra->type = 0x49;
    extra->quickkeyIndex = quickkeyIndex;
    return extra;
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x14008a5e0
void ExtraDataList::SetFavorite(char acQuickkeyIndex)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);

    BSExtraData* extra = ExtraDataList_GetExtraData(this, 0x49);
    if (acQuickkeyIndex == -2)
    {
        ExtraDataList_RemoveExtra_uchar(this, 0x49);
    }
    else if (!extra)
    {
        BSExtraData* memory = static_cast<BSExtraData*>(AllocateExtra(sizeof(BSExtraData)));
        ExtraDataList_AddExtra(this, memory ? InitExtraFavorite(memory, acQuickkeyIndex) : 0);
    }
    else
    {
        extra->quickkeyIndex = acQuickkeyIndex;
    }

    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetFavorite

// @f4 0x14008a6d0  shared/extradata/ExtraDataList.cpp:14345
namespace ns_ExtraDataList_IsFavorite {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
bool ExtraDataList_IsFavorite(void* a)
{
    uint8_t v = 0xfe;
    void* r = ExtraDataList_GetExtraData(a, 0x49);
    if (r) v = *(uint8_t*)((char*)r + 0x18);
    return v != 0xfe;
}
}   // namespace ns_ExtraDataList_IsFavorite

// @f4 0x14008a700  shared/extradata/ExtraDataList.cpp:14333
namespace ns_ExtraDataList_GetQuickkeyIndex {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint8_t ExtraDataList_GetQuickkeyIndex(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x49);
    if (r) return *(uint8_t*)((char*)r + 0x18);
    return 0xfe;
}
}   // namespace ns_ExtraDataList_GetQuickkeyIndex

// @f4 0x14008a730  shared/extradata/ExtraDataList.cpp:14350
namespace ns_ExtraDataList_ClearFavorite {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFavorite type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveFavoriteExtraData(ExtraDataList* list)
{
    const unsigned char favoriteType = 0x49;
    return ExtraDataList_RemoveExtra_uchar(list, favoriteType);
}
}   // namespace ns_ExtraDataList_ClearFavorite

// @f4 0x14008a740  shared/extradata/ExtraDataList.cpp:14359
namespace ns_ExtraDataList_GetFromAlias {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFromAlias type and the extra-data presence test.
bool ContainsFromAliasExtraData(const ExtraDataList* list)
{
    const unsigned char fromAliasType = 0x95;
    return ExtraDataList_HasExtra(list, fromAliasType);
}
}   // namespace ns_ExtraDataList_GetFromAlias

// @f4 0x14008a750  shared/extradata/ExtraDataList.cpp:14367
namespace ns_ExtraDataList_SetFromAlias {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void MemoryManager_UpdateInitState(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct BSExtraData  // src: RTTI
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);

	BSExtraData* next;   // 08
	uint16_t     flags;  // 10
	uint8_t      type;   // 12
};

class TESQuest;
class ExtraFromAlias : public BSExtraData  // src: RTTI
{
public:
	ExtraFromAlias() : BSExtraData(0x95), alias(0), aliasID(static_cast<uint32_t>(-1)) {}

	virtual void Unk00();

	void*    alias;    // 18
	uint32_t aliasID;  // 20
};

class ExtraDataList  // src: RTTI
{
public:
	BSExtraData* GetByType(uint8_t a_type);
	void ExtraDataList_AddExtra(BSExtraData* a_extra);  // add
	void ExtraDataList_RemoveExtra_uchar(uint8_t a_type);  // remove by type
	void SetFromAlias(TESQuest* a_alias, uint32_t a_aliasID);
};

void ExtraDataList::SetFromAlias(TESQuest* apQuest, uint32_t auiAliasID)
{
	AllocContext context(0x5E);
	if (apQuest) {
		ExtraFromAlias* extra = static_cast<ExtraFromAlias*>(GetByType(0x95));
		if (!extra) {
			extra = new ExtraFromAlias();
			ExtraDataList_AddExtra(extra);
		}
		extra->alias = apQuest;
		extra->aliasID = auiAliasID;
	} else {
		ExtraDataList_RemoveExtra_uchar(0x95);
	}
	context.Restore();
}
}   // namespace ns_ExtraDataList_SetFromAlias

// @f4 0x14008a850  shared/extradata/ExtraDataList.cpp:11582
namespace ns_ExtraDataList_AddFriendHit {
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


class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void AddFriendHit();
};

class ExtraFriendHits : public BSExtraData
{
public:
    ExtraFriendHits() throw();
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraFriendHits_AddHit(BSExtraData* extra) throw();
void ExtraFriendHits_GetHitCount(BSExtraData* extra) throw();

void ExtraDataList::AddFriendHit()
{
    ScopedMemoryContext scope(0x5e);
    BSExtraData* extra = GetByType(0x44);
    if (!extra)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
        extra = memory ? new (memory) ExtraFriendHits() : 0;
        ExtraDataList_AddExtra(this, extra);
    }
    ExtraFriendHits_AddHit(extra);
    ExtraFriendHits_GetHitCount(extra);
}
}   // namespace ns_ExtraDataList_AddFriendHit

// @f4 0x14008a920  shared/extradata/ExtraDataList.cpp:11600
namespace ns_ExtraDataList_GetFriendHitCount {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
unsigned int ExtraFriendHits_GetHitCount(BSExtraData* hits);

// src: CommonLibF4 kFriendHits and the count after expired hit times are removed.
unsigned int CountRecentFriendHits(const ExtraDataList* list)
{
    const unsigned char friendHitsType = 0x44;
    BSExtraData* hits = ExtraDataList_GetExtraData(list, friendHitsType);
    return hits ? ExtraFriendHits_GetHitCount(hits) : 0;
}
}   // namespace ns_ExtraDataList_GetFriendHitCount

// @f4 0x14008a950  shared/extradata/ExtraDataList.cpp:11607
namespace ns_ExtraDataList_RemoveFriendHitsExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFriendHits type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveFriendHitsExtraData(ExtraDataList* list)
{
    const unsigned char friendHitsType = 0x44;
    return ExtraDataList_RemoveExtra_uchar(list, friendHitsType);
}
}   // namespace ns_ExtraDataList_RemoveFriendHitsExtra

// @f4 0x14008aa90  shared/extradata/ExtraDataList.cpp:6909
namespace ns_ExtraDataList_GetHeadTrackTargetExtra {
// src: RTTI (class key)

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


// An extra-data entry that holds the head-tracking target handle (type 0x45).  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> handle;  // src: reasoned (read at +0x18)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetHeadTrackTargetExtra() const;
};

// The head-tracking target, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetHeadTrackTargetExtra() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(ExtraDataList_GetExtraData(0x45));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->handle) : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_ExtraDataList_GetHeadTrackTargetExtra

// @f4 0x14008aad0  shared/extradata/ExtraDataList.cpp:11658
namespace ns_ExtraDataList_SetRefractionPropertyExtra {
class ExtraDataList;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra_uchar(void* aList, unsigned char aType);
// ExtraRefractionProperty::ExtraRefractionProperty  // src: PDB 1.10.155
extern void* ExtraRefractionProperty_ctor(void* aMemory, float aRefractionPower);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);


// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetRefractionPropertyExtra - ExtraDataList::SetRefractionPropertyExtra  // src: PDB 1.10.155
void ExtraDataList_SetRefractionPropertyExtra(ExtraDataList* aList, bool abflag, float afRefractionPower)
{
    Marker marker;

    if (abflag)
    {
        void* extra = ExtraDataList_GetExtraData(aList, 0x47);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
            if (memory)
                extra = ExtraRefractionProperty_ctor(memory, afRefractionPower);
            else
                extra = nullptr;
            ExtraDataList_AddExtra(aList, extra);
        }
        ((ExtraRefractionProperty*)extra)->fRefractionPower = afRefractionPower;
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(aList, 0x47);
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_ExtraDataList_SetRefractionPropertyExtra

// @f4 0x14008abc0  shared/extradata/ExtraDataList.cpp:11680
namespace ns_ExtraDataList_GetRefractionPropertyExtra {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kRefractionProperty and the locked ExtraDataList lookup.
BSExtraData* GetRefractionPropertyExtraData(ExtraDataList* list)
{
    const unsigned char refractionPropertyType = 0x47;
    return ExtraDataList_GetExtraData(list, refractionPropertyType);
}
}   // namespace ns_ExtraDataList_GetRefractionPropertyExtra

// @f4 0x14008acc0  shared/extradata/ExtraDataList.cpp:6065
namespace ns_ExtraDataList_GetOriginalReference {
// src: RTTI (class key)

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


// The extra data that records the reference an object was made from.  src: RTTI
class ExtraOriginalReference : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;  // src: reasoned (read at +0x18)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

// The reference this object was made from, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetOriginalReference() const
{
    ExtraOriginalReference* extra = static_cast<ExtraOriginalReference*>(ExtraDataList_GetExtraData(0x20));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->originalRef) : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_ExtraDataList_GetOriginalReference

// @f4 0x14008ad00  shared/extradata/ExtraDataList.cpp:5892
namespace ns_ExtraDataList_GetAnimationGraphManager {
class ExtraDataList;
struct ExtraAnimGraphManager {
    void** vtable;
    volatile long refCount;
};

extern "C" ExtraAnimGraphManager* ExtraDataList_GetExtraData(void* owner, unsigned char size);
extern "C" bool ExtraAnimGraphManager_QAnimationGraphManager(ExtraAnimGraphManager* obj, ExtraAnimGraphManager** result);

static ExtraAnimGraphManager* AddRef(ExtraAnimGraphManager* p)
{
    if (p)
        _InterlockedIncrement(&p->refCount);
    return p;
}

bool ExtraDataList_GetAnimationGraphManager(void* owner, ExtraAnimGraphManager** out)
{
    ExtraAnimGraphManager* obj = ExtraDataList_GetExtraData(owner, 0x10);
    ExtraAnimGraphManager* local = nullptr;
    if (obj)
        ExtraAnimGraphManager_QAnimationGraphManager(obj, &local);

    ExtraAnimGraphManager* old = *out;
    if (local != old)
    {
        *out = AddRef(local);
        if (old)
        {
            if (_InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
                delete reinterpret_cast<BSAnimationGraphManager*>(old);
        }
    }

    bool result = (*out != nullptr);
    ExtraAnimGraphManager* dying = local;
    if (dying)
    {
        if (_InterlockedDecrement(&dying->refCount) == 0)
            delete reinterpret_cast<BSAnimationGraphManager*>(dying);
    }
    return result;
}
}   // namespace ns_ExtraDataList_GetAnimationGraphManager

// @f4 0x14008adb0  shared/extradata/ExtraDataList.cpp:5879
namespace ns_ExtraDataList_GetStartingPosition {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetStartingPosition(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xe);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetStartingPosition

// @f4 0x14008ade0  shared/extradata/ExtraDataList.cpp:5906
namespace ns_ExtraDataList_GetBiped {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
void atexit_ExtraDataList_GetBiped_spanim();
int atexit_atonexit(void (*callback)());
extern uint64_t spanim_ExtraDataList;
extern uint32_t S29_ExtraDataList;
}

// src: reasoned name from the type ID and shared fallback slot.
uint64_t* GetType17ExtraDataSlot(void* owner)
{
    uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x11);
    uint32_t flags = S29_ExtraDataList;
    if (!(flags & 1)) {
        flags |= 1;
        spanim_ExtraDataList = 0;
        S29_ExtraDataList = flags;
        atexit_atonexit(atexit_ExtraDataList_GetBiped_spanim);
    }

    return extra ? reinterpret_cast<uint64_t*>(extra + 0x18) : &spanim_ExtraDataList;
}
}   // namespace ns_ExtraDataList_GetBiped

// @f4 0x14008ae40  shared/extradata/ExtraDataList.cpp:5916
namespace ns_ExtraDataList_GetLight {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
void REFR_LIGHT_operator_assign(void* output, const void* value);
}

// src: reasoned name
bool TryCopyExtraDataValue(void* owner, void* aLightOut)
{
    const uint8_t* extraData = ExtraDataList_GetExtraData(owner, 0x29);
    if (extraData)
        REFR_LIGHT_operator_assign(aLightOut, extraData + 0x18);

    return extraData != nullptr;
}
}   // namespace ns_ExtraDataList_GetLight

// @f4 0x14008ae80  shared/extradata/ExtraDataList.cpp:5941
namespace ns_ExtraDataList_GetLock {
struct REFR_LOCK;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetLock(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x2a); return r ? r->v : nullptr; }
}   // namespace ns_ExtraDataList_GetLock

// @f4 0x14008aeb0  shared/extradata/ExtraDataList.cpp:5949
namespace ns_ExtraDataList_GetRadioData {
struct RADIO_DATA;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetRadioData(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x64); return r ? (char*)r + 0x18 : nullptr; }
}   // namespace ns_ExtraDataList_GetRadioData

// @f4 0x14008aee0  shared/extradata/ExtraDataList.cpp:5976
namespace ns_ExtraDataList_GetTeleport {
class DoorTeleportData;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetTeleport(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x2b); return r ? r->v : nullptr; }
}   // namespace ns_ExtraDataList_GetTeleport

// @f4 0x14008af10  shared/extradata/ExtraDataList.cpp:6020
namespace ns_ExtraDataList_GetMapMarkerData {
class MapMarkerData;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetMapMarkerData(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x2c); return r ? r->v : nullptr; }
}   // namespace ns_ExtraDataList_GetMapMarkerData

// @f4 0x14008af40  shared/extradata/ExtraDataList.cpp:6029
namespace ns_ExtraDataList_GetOwnerNPC {
class TESNPC;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetOwnerNPC(ExtraDataList* a) { void* r = ExtraDataList_GetExtraData(a, 0x21); if (r) { void* p = *(void**)((char*)r + 0x18); if (p) { if (*(uint8_t*)((char*)p + 0x1a) == 0x2d) return p; } } return nullptr; }
}   // namespace ns_ExtraDataList_GetOwnerNPC

// @f4 0x14008af70  shared/extradata/ExtraDataList.cpp:6073
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetOwnerFaction(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x21); if (r) { void* p = *(void**)((char*)r + 0x18); if (p) { if (*(uint8_t*)((char*)p + 0x1a) == 0xe) return p; } } return nullptr; }

// @f4 0x14008afa0  shared/extradata/ExtraDataList.cpp:6085
namespace ns_ExtraDataList_GetOwner {
class TESNPC;


class TESNPC : public TESForm {};
class Actor : public TESForm {
public:
    TESNPC* GetNPC() const;
};

// Only ownership fields are accessed here; the extra-data base is opaque.
class ExtraOwnership {
public:
    unsigned char extraDataBase[24];
    TESForm* owner;
    uint32_t ownerReferenceID;

    TESForm* ResolveOwner() const
    {
        Actor* actor = 0;
        TESForm* reference = TESForm::GetFormByNumericID(ownerReferenceID);
        if (reference)
            actor = reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor)
            return actor->GetNPC();
        return owner;
    }
};

class ExtraDataList {
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    TESForm* GetOwner() const;
};

// src: PC_PDB_2019 0x14008afa0
TESForm* ExtraDataList::GetOwner() const
{
    TESForm* owner = 0;
    ExtraOwnership* ownership = reinterpret_cast<ExtraOwnership*>(GetExtraData(0x21));
    if (ownership)
        owner = ownership->ResolveOwner();
    return owner;
}
}   // namespace ns_ExtraDataList_GetOwner

// @f4 0x14008b090  shared/extradata/ExtraDataList.cpp:6137
namespace ns_ExtraDataList_GetOwnerAsRef {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(const void* owner, uint8_t type);
void* TESForm_GetFormByNumericID(uint32_t formID);
}

// src: reasoned name
void* ResolveType41FormFromExtraData(const void* owner)
{
    void* result = 0;
    const uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x21);
    if (extra) {
        const uint32_t formID = *reinterpret_cast<const uint32_t*>(extra + 0x20);
        if (formID) {
            void* form = TESForm_GetFormByNumericID(formID);
            if (form && static_cast<const uint8_t*>(form)[0x1a] == 0x41)
                result = form;
        }
    }
    return result;
}
}   // namespace ns_ExtraDataList_GetOwnerAsRef

// @f4 0x14008b0d0  shared/extradata/ExtraDataList.cpp:6158
namespace ns_ExtraDataList_HasOwnerRef {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
bool ExtraDataList_HasOwnerRef(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x21); return r && *(uint32_t*)((char*)r + 0x20) != 0; }
}   // namespace ns_ExtraDataList_HasOwnerRef

// @f4 0x14008b100  shared/extradata/ExtraDataList.cpp:6170
namespace ns_ExtraDataList_GetOwnedNoCrime {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; uint8_t v; };
bool ExtraDataList_GetOwnedNoCrime(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x21); return r && *(uint8_t*)((char*)r + 0x24) != 0; }
}   // namespace ns_ExtraDataList_GetOwnedNoCrime

// @f4 0x14008b130  shared/extradata/ExtraDataList.cpp:6179
namespace ns_ExtraDataList_GetLockList {
class TESForm;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetLockList(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0xa3); return r ? r->v : nullptr; }
}   // namespace ns_ExtraDataList_GetLockList

// @f4 0x14008b160  shared/extradata/ExtraDataList.cpp:6187
namespace ns_ExtraDataList_GetGlobal {
class TESGlobal;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* ExtraDataList_GetGlobal(void* a) { R* r = (R*)ExtraDataList_GetExtraData(a, 0x22); return r ? r->v : nullptr; }
}   // namespace ns_ExtraDataList_GetGlobal

// @f4 0x14008b190  shared/extradata/ExtraDataList.cpp:6194
namespace ns_ExtraDataList_GetRank {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
int32_t ExtraDataList_GetRank(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x23); if (r) return *(int32_t*)((char*)r + 0x18); else return -1; }
}   // namespace ns_ExtraDataList_GetRank

// @f4 0x14008b1d0  shared/extradata/ExtraDataList.cpp:6387
namespace ns_ExtraDataList_GetGhost {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint8_t ExtraDataList_GetGhost(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x1f); if (r) return *(uint8_t*)((char*)r + 0x18); else return 0; }
}   // namespace ns_ExtraDataList_GetGhost

// @f4 0x14008b220  shared/extradata/ExtraDataList.cpp:6253
namespace ns_ExtraDataList_HasLeveledItem {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLevelItem type and the extra-data presence test.
bool ContainsLevelItemExtraData(const ExtraDataList* list)
{
    const unsigned char levelItemType = 0x2e;
    return ExtraDataList_HasExtra(list, levelItemType);
}
}   // namespace ns_ExtraDataList_HasLeveledItem

// @f4 0x14008b230  shared/extradata/ExtraDataList.cpp:6247
namespace ns_ExtraDataList_GetOutfitItem {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kOutfitItem and the locked ExtraDataList lookup.
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* list)
{
    const unsigned char outfitItemType = 0x8e;
    return ExtraDataList_GetExtraData(list, outfitItemType);
}
}   // namespace ns_ExtraDataList_GetOutfitItem

// @f4 0x14008b240  shared/extradata/ExtraDataList.cpp:6201
namespace ns_ExtraDataList_IsBroken {
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t type);

// src: reasoned name
uint32_t HasNonpositiveType25Value(void* self)
{
    void* entry = ExtraDataList_GetExtraData(self, 0x25);
    if (entry)
        return 0.0f >= *reinterpret_cast<const float*>(static_cast<const char*>(entry) + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_IsBroken

// @f4 0x14008b270  shared/extradata/ExtraDataList.cpp:6208
namespace ns_ExtraDataList_IsDamaged {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t id);
extern float real_3f800000;
}

// src: reasoned name
bool IsEntry25ValueBelowThreshold(void* owner)
{
    const uint8_t* entry = ExtraDataList_GetExtraData(owner, 0x25);
    if (entry)
        return real_3f800000 > *reinterpret_cast<const float*>(entry + 0x18);
    return false;
}
}   // namespace ns_ExtraDataList_IsDamaged

// @f4 0x14008b2b0  shared/extradata/ExtraDataList.cpp:6217
namespace ns_ExtraDataList_GetHealth {
extern "C" {
void* ExtraDataList_GetInstanceData(void* owner);
uint32_t TESHealthForm_GetFormHealth(void* context, void* object);
const void* ExtraDataList_GetExtraData(void* owner, uint8_t type);
extern const float real_bf800000;
}

// src: reasoned name
float GetScaledCount(void* owner, void* apObj)
{
    uint32_t count = TESHealthForm_GetFormHealth(apObj, ExtraDataList_GetInstanceData(owner));
    if (count != 0) {
        const void* modifier = ExtraDataList_GetExtraData(owner, 0x25);
        float value = static_cast<float>(static_cast<int64_t>(count));
        if (modifier)
            return value * *reinterpret_cast<const float*>(
                static_cast<const uint8_t*>(modifier) + 0x18);
        return value;
    }
    return real_bf800000;
}
}   // namespace ns_ExtraDataList_GetHealth

// @f4 0x14008b320  shared/extradata/ExtraDataList.cpp:6233
namespace ns_ExtraDataList_GetHealthPerc {
class ExtraDataList;
extern float real_bf800000;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
float ExtraDataList_GetHealthPerc(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x25); if (r) return *(float*)((char*)r + 0x18); else return real_bf800000; }
}   // namespace ns_ExtraDataList_GetHealthPerc

// @f4 0x14008b350  shared/extradata/ExtraDataList.cpp:6260
namespace ns_ExtraDataList_GetCount {
extern "C" const uint8_t* ExtraDataList_GetExtraData(const void* extraDataList, uint8_t type);

// src: reasoned name from the ExtraCount lookup and default stack count.
int32_t GetExtraDataStackCount(const void* extraDataList)
{
    const uint8_t* extraCount = ExtraDataList_GetExtraData(extraDataList, 0x24);
    if (extraCount)
        return *reinterpret_cast<const int16_t*>(extraCount + 0x18);
    return 1;
}
}   // namespace ns_ExtraDataList_GetCount

// @f4 0x14008b380  shared/extradata/ExtraDataList.cpp:6268
namespace ns_ExtraDataList_GetTimeLeft {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float real_bf800000; }
float ExtraDataList_GetTimeLeft(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x27);
    return p ? *(float*)((char*)p + 0x18) : real_bf800000;
}
}   // namespace ns_ExtraDataList_GetTimeLeft

// @f4 0x14008b3b0  shared/extradata/ExtraDataList.cpp:6275
namespace ns_ExtraDataList_GetCurrentCharge {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float real_bf800000; }
float ExtraDataList_GetCurrentCharge(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x28);
    return p ? *(float*)((char*)p + 0x18) : real_bf800000;
}
}   // namespace ns_ExtraDataList_GetCurrentCharge

// @f4 0x14008b3e0  shared/extradata/ExtraDataList.cpp:6283
namespace ns_ExtraDataList_GetSoul {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
int ExtraDataList_GetSoul(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x9c);
    return p ? *(int8_t*)((char*)p + 0x18) : 0;
}
}   // namespace ns_ExtraDataList_GetSoul

// @f4 0x14008b410  shared/extradata/ExtraDataList.cpp:6323
namespace ns_ExtraDataList_GetCached3DScale {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float real_3f800000; }
float ExtraDataList_GetCached3DScale(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xb0);
    return p ? *(float*)((char*)p + 0x18) : real_3f800000;
}
}   // namespace ns_ExtraDataList_GetCached3DScale

// @f4 0x14008b440  shared/extradata/ExtraDataList.cpp:6331
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float real_3f800000; }
float ExtraDataList_GetCachedRefScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xb0);
    return p ? *(float*)((char*)p + 0x1c) : real_3f800000;
}

// @f4 0x14008b470  shared/extradata/ExtraDataList.cpp:6315
namespace ns_ExtraDataList_GetScale {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a, uint8_t id); extern float real_3f800000; }
float ExtraDataList_GetScale(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x2f);
    return p ? *(float*)((char*)p + 0x18) : real_3f800000;
}
}   // namespace ns_ExtraDataList_GetScale

// @f4 0x14008b4a0  shared/extradata/ExtraDataList.cpp:6340
namespace ns_ExtraDataList_GetSound {


struct ExtraHandle_14008b4a0 : public BSExtraData
{
    BSSoundHandle handle;    // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    bool GetSound(BSSoundHandle* out);
};

bool ExtraDataList::GetSound(BSSoundHandle* arResult)
{
    BSExtraData* extra = GetByType(0x4e);
    if (extra)
        *arResult = static_cast<ExtraHandle_14008b4a0*>(extra)->handle;
    else
    {
        arResult->iSoundID = 0xffffffff;
        arResult->bAssumeSuccess = 0;
        arResult->eState = 0;
    }
    return extra != 0;
}
}   // namespace ns_ExtraDataList_GetSound

// @f4 0x14008b4f0  shared/extradata/ExtraDataList.cpp:6353
namespace ns_ExtraDataList_GetCreatureAwakeSound {
class ExtraDataList;
// Stand-in for the record looked up by tag: only the five dwords copied out matter here.
struct TaggedRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    int32_t unk18;
    int32_t unk1C;
    int32_t unk20;
    int32_t unk24;
    int32_t unk28;
};

// Stand-in for the small result block the caller receives.
struct BGSAwakeSoundData
{
    int32_t hSound_iSoundID;
    int32_t unk04;
    int32_t uiSoundFormID;
    int32_t fVolume;
    int32_t eState;
};

TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// Copies the five values of the record tagged 'y' into out; true when such a record exists.
bool ExtraDataList_GetCreatureAwakeSound(void* owner, BGSAwakeSoundData* arData)
{
    TaggedRecord* record = ExtraDataList_GetExtraData(owner, 'y');
    if (record)
    {
        arData->hSound_iSoundID = record->unk18;
        arData->unk04 = record->unk1C;
        arData->uiSoundFormID = record->unk20;
        arData->fVolume = record->unk24;
        arData->eState = record->unk28;
    }
    return record != 0;
}
}   // namespace ns_ExtraDataList_GetCreatureAwakeSound

// @f4 0x14008b540  shared/extradata/ExtraDataList.cpp:6363
namespace ns_ExtraDataList_GetCreatureMovementSound {
// The value produced by a lookup: a 32-bit id followed by a 16-bit qualifier.
// A failed lookup is reported with the id set to -1 and the qualifier cleared.
struct RecordHandle {
    uint32_t id;
    uint8_t qualifierLow;
    uint8_t qualifierHigh;
    uint16_t reserved;
};

extern "C" void* ExtraDataList_GetExtraData(void* arg, char code);

// ResolveRecordHandle: src: reasoned name (looks up a record by code and copies its stored handle).
void ResolveRecordHandle(void* arg, RecordHandle* result) {
    void* record = ExtraDataList_GetExtraData(arg, (char)0x86);
    if (record) {
        *result = *(const RecordHandle*)((const char*)record + 0x18);
        return;
    }
    result->id = 0xffffffffu;
    result->qualifierLow = 0;
    result->qualifierHigh = 0;
}
}   // namespace ns_ExtraDataList_GetCreatureMovementSound

// @f4 0x14008b580  shared/extradata/ExtraDataList.cpp:6375
namespace ns_ExtraDataList_GetActivateLoopSound {
class ExtraDataList;
struct T
{
    uint8_t m_auGap00[0x18];
    void*   m_pField18;
};


extern "C" T* ExtraDataList_GetExtraData(void* self, uint8_t c);

void ExtraDataList_GetActivateLoopSound(void* self, BSSoundHandle* result)
{
    T* p = ExtraDataList_GetExtraData(self, 0x83);
    if (p)
    {
        *(void**)result = p->m_pField18;
    }
    else
    {
        result->iSoundID = 0xffffffff;
        result->bAssumeSuccess = 0;
        result->eState = 0;
    }
}
}   // namespace ns_ExtraDataList_GetActivateLoopSound

// @f4 0x14008b5c0  shared/extradata/ExtraDataList.cpp:6406
namespace ns_ExtraDataList_GetSeedIndex {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint8_t ExtraDataList_GetSeedIndex(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x30);
    return p ? *(uint8_t*)((char*)p + 0x18) : 0xff;
}
}   // namespace ns_ExtraDataList_GetSeedIndex

// @f4 0x14008b5f0  shared/extradata/ExtraDataList.cpp:6413
namespace ns_ExtraDataList_GetPackageStartLocation {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetPackageStartLocation(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x18);
    return p ? (char*)p + 0x18 : nullptr;
}
}   // namespace ns_ExtraDataList_GetPackageStartLocation

// @f4 0x14008b620  shared/extradata/ExtraDataList.cpp:7887
namespace ns_ExtraDataList_GetOriginalReferenceHandle {
// src: RTTI (class key)

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


// The extra-data entry of type 0x1C: the original reference and the container reference.  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;   // src: reasoned (read at +0x18)
    BSPointerHandle<TESObjectREFR> containerRef;  // src: reasoned (read at +0x1C)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// The original reference handle, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetOriginalReferenceHandle() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(ExtraDataList_GetExtraData(0x1C));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->originalRef) : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_ExtraDataList_GetOriginalReferenceHandle

// @f4 0x14008b660  shared/extradata/ExtraDataList.cpp:7896
namespace ns_ExtraDataList_GetContainerReferenceHandle {
// src: RTTI (class key)

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


// The extra-data entry of type 0x1C: the original reference and the container reference.  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;   // src: reasoned (read at +0x18)
    BSPointerHandle<TESObjectREFR> containerRef;  // src: reasoned (read at +0x1C)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

// The container reference, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetContainerReferenceHandle() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(ExtraDataList_GetExtraData(0x1C));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->containerRef) : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_ExtraDataList_GetContainerReferenceHandle

// @f4 0x14008b6a0  shared/extradata/ExtraDataList.cpp:7960
namespace ns_ExtraDataList_GetPackageExtra {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetPackageExtra(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x19);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace ns_ExtraDataList_GetPackageExtra

// @f4 0x14008b6d0  shared/extradata/ExtraDataList.cpp:7981
namespace ns_ExtraDataList_GetPackageExtraComplete {
// ExtraDataList_GetPackageExtraComplete: returns the byte value of the type-0x19 extra data, or 0 when there is none.

struct ExtraData19
{
    unsigned char pad00[0x28];
    uint8_t value;
};

struct ExtraDataList
{
    uint8_t ExtraDataList_GetPackageExtraComplete();
    ExtraData19* ExtraDataList_GetExtraData(uint8_t a_type);
};

uint8_t ExtraDataList::ExtraDataList_GetPackageExtraComplete()
{
    ExtraData19* extra = ExtraDataList_GetExtraData(0x19);
    if (extra) {
        return extra->value;
    }
    return 0;
}
}   // namespace ns_ExtraDataList_GetPackageExtraComplete

// @f4 0x14008b700  shared/extradata/ExtraDataList.cpp:7996
namespace ns_ExtraDataList_GetPackageExtraActivate {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint32_t ExtraDataList_GetPackageExtraActivate(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x19);
    return p ? *(uint8_t*)((char*)p + 0x29) : 0;
}
}   // namespace ns_ExtraDataList_GetPackageExtraActivate

// @f4 0x14008b730  shared/extradata/ExtraDataList.cpp:8037
namespace ns_ExtraDataList_GetTrespassPackage {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetTrespassPackage(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x1a);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace ns_ExtraDataList_GetTrespassPackage

// @f4 0x14008b760  shared/extradata/ExtraDataList.cpp:7967
namespace ns_ExtraDataList_GetPackageExtraIndex {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint32_t ExtraDataList_GetPackageExtraIndex(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x19);
    return p ? *(uint32_t*)((char*)p + 0x20) : 0;
}
}   // namespace ns_ExtraDataList_GetPackageExtraIndex

// @f4 0x14008b790  shared/extradata/ExtraDataList.cpp:7974
namespace ns_ExtraDataList_GetPackageExtraTarget {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* object, uint8_t type);
extern const uint32_t BSUntypedPointerHandle_21_5_hNull;
}

// src: reasoned name based on the type 0x19 lookup and fallback value
uint32_t* CopyType19Value(void* object, uint32_t* result)
{
    const uint8_t* entry = ExtraDataList_GetExtraData(object, 0x19);
    const uint32_t* value = entry
        ? reinterpret_cast<const uint32_t*>(entry + 0x24)
        : &BSUntypedPointerHandle_21_5_hNull;
    *result = *value;
    return result;
}
}   // namespace ns_ExtraDataList_GetPackageExtraTarget

// @f4 0x14008b7d0  shared/extradata/ExtraDataList.cpp:8093
namespace ns_ExtraDataList_GetPlayerCrimeList {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetPlayerCrimeList(ExtraDataList* self)
{
    void* p = ExtraDataList_GetExtraData(self, 52);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetPlayerCrimeList

// @f4 0x14008b800  shared/extradata/ExtraDataList.cpp:8161
namespace ns_ExtraDataList_GetExtraLevelItemFormID {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint32_t ExtraDataList_GetExtraLevelItemFormID(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 46);
    uint32_t result = 0;
    if (p)
        result = *(uint32_t*)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetExtraLevelItemFormID

// @f4 0x14008b830  shared/extradata/ExtraDataList.cpp:8201
namespace ns_ExtraDataList_GetPersistentCell {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetPersistentCell(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 11);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetPersistentCell

// @f4 0x14008b860  shared/extradata/ExtraDataList.cpp:8283
namespace ns_ExtraDataList_GetRagDollData {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetRagDollData(ExtraDataList* self)
{
    void* p = ExtraDataList_GetExtraData(self, 20);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetRagDollData

// @f4 0x14008b890  shared/extradata/ExtraDataList.cpp:11707
namespace ns_ExtraDataList_GetLastFinishedSequence {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

extern void BSFixedString_QString(void*);

void ExtraDataList_GetLastFinishedSequence(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x40);
    if (p)
        BSFixedString_QString((char*)p + 0x18);
}
}   // namespace ns_ExtraDataList_GetLastFinishedSequence

// @f4 0x14008b8c0  shared/extradata/ExtraDataList.cpp:5984
namespace ns_ExtraDataList_GetTeleportName {
extern "C" {
void* ExtraDataList_GetExtraData(void* form, uint8_t type);
void BGSLocalizedString_ctor_char(void* string, const char* text);
int atexit_atonexit(void (*callback)());
void atexit_BGSLocalizedString_QEmptyString_empty();

extern const char str_empty[];
extern const char* BGSLocalizedString_QEmptyString_empty;
extern uint32_t BGSLocalizedString_QEmptyString_local_static_guard;
}

// src: reasoned name
const char* const* GetFormStringOrDefault(void* form)
{
    const unsigned char* typedForm =
        static_cast<const unsigned char*>(ExtraDataList_GetExtraData(form, 0xA8));
    if (typedForm) {
        const unsigned char* data =
            *reinterpret_cast<const unsigned char* const*>(typedForm + 0x18);
        if (data)
            return reinterpret_cast<const char* const*>(data + 0x28);
    }

    if ((BGSLocalizedString_QEmptyString_local_static_guard & 1) == 0) {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        BGSLocalizedString_ctor_char(&BGSLocalizedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    return &BGSLocalizedString_QEmptyString_empty;
}
}   // namespace ns_ExtraDataList_GetTeleportName

// @f4 0x14008b930  shared/extradata/ExtraDataList.cpp:5991
namespace ns_ExtraDataList_GetTeleportNameMessage {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetTeleportNameMessage(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 168);
    void* result = 0;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetTeleportNameMessage

// @f4 0x14008b960  shared/extradata/ExtraDataList.cpp:6002
namespace ns_ExtraDataList_SetTeleportNameMessage {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BGSMessage;

class BSExtraData
{
public:
    BSExtraData() throw() : next(0), flags(0) {}
    virtual ~BSExtraData();
    virtual uint8_t GetType() const;

    BSExtraData* next;              // 0x08
    uint16_t flags;                 // 0x10
    uint8_t type;                   // 0x12
};

class ExtraTeleportName : public BSExtraData
{
public:
    ExtraTeleportName() throw() : message(0) { type = 0xa8; }
    virtual ~ExtraTeleportName();
    virtual uint8_t GetType() const;

    BGSMessage* message;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    bool RemoveExtra(uint8_t type) throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();

    // src: PC_PDB_2019 0x14008b960
    void SetTeleportNameMessage(BGSMessage* apName);
};

void ExtraDataList::SetTeleportNameMessage(BGSMessage* apName)
{
    if (apName)
    {
        ExtraTeleportName* extra = (ExtraTeleportName*)GetExtraData(0xa8);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraTeleportName() : 0;
            AddExtra(extra);
        }
        extra->message = apName;
    }
    else
    {
        RemoveExtra(0xa8);
    }
}
}   // namespace ns_ExtraDataList_SetTeleportNameMessage

// @f4 0x14008ba20  shared/extradata/ExtraDataList.cpp:8356
namespace ns_ExtraDataList_GetExtraRunOnceDay {
extern "C" void* ExtraDataList_GetExtraData(void* form, uint8_t type);

// One keyed entry: the key pointer and a byte payload.
// src: reasoned name
struct Entry {
    void* key;      // +0x00
    uint8_t value;  // +0x08
};

// A node of the bucket's chain.
// src: reasoned name
struct Node {
    Entry* entry;  // +0x00
    Node* next;    // +0x08
};

// The per-type lookup table hangs its first chain at +0x18.
// src: reasoned name
struct LookupTable {
    char pad0[0x18];
    Node* head;  // +0x18
};

// Finds the payload recorded for the key in the table of the given type.
// src: reasoned name
uint8_t LookupByKey(void* form, void* apPackage)
{
    LookupTable* table = reinterpret_cast<LookupTable*>(ExtraDataList_GetExtraData(form, 0x1b));
    if (!table)
        return 0xff;
    for (Node* node = table->head; node != NULL; node = node->next) {
        Entry* entry = node->entry;
        if (!entry)
            return 0xff;
        if (entry->key == apPackage)
            return entry->value;
    }
    return 0xff;
}
}   // namespace ns_ExtraDataList_GetExtraRunOnceDay

// @f4 0x14008bc20  shared/extradata/ExtraDataList.cpp:8305
namespace ns_ExtraDataList_CheckRemoveRunOnceDayPackage {
// src: PC_PDB_2019 0x14008bc20

class MemoryManager
{
public:
    static void MemoryManager_UpdateInitState(char* manager, uint32_t* initFence);
    void MemoryManager_Deallocate(void* memory, bool aligned);
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->MemoryManager_Deallocate(memory, false);
}

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

class PackageSchedule
{
public:
    float PackageSchedule_GetPackageStartTime();

    uint8_t unknown00[8];
    int32_t hour;
};

class TESPackage
{
public:
    uint8_t unknown00[0x50];
    PackageSchedule schedule;
};

// A package that runs once on a given day.
struct RunOncePackage
{
    TESPackage* package;
    char day;
};

typedef BSSimpleList<RunOncePackage*> RunOnceList;

void BSSimpleList_RunOncePackage_dtor(RunOnceList* list);

inline void DeleteNode(RunOnceList* node)
{
    BSSimpleList_RunOncePackage_dtor(node);
    FreeMemory(node);
}


struct ExtraRunOncePacks : BSExtraData
{
    RunOnceList* packs;
};

class ExtraDataList
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type);

    void CheckRemoveRunOnceDayPackage(char acday);
};

void ExtraDataList::CheckRemoveRunOnceDayPackage(char acday)
{
    ExtraRunOncePacks* extra = static_cast<ExtraRunOncePacks*>(ExtraDataList_GetExtraData(0x1b));
    if (!extra)
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);
    RunOnceList* node = extra->packs;
    while (node)
    {
        RunOncePackage* runOnce = node->m_item;
        if (!runOnce)
        {
            break;
        }
        bool bpastDay = false;
        TESPackage* package = runOnce->package;
        if (package)
        {
            const int32_t hour = package->schedule.hour;
            if (package->schedule.PackageSchedule_GetPackageStartTime() + static_cast<float>(hour) >= 21.0f)
            {
                bpastDay = true;
            }
        }
        if (runOnce->day == acday && !bpastDay)
        {
            node = node->m_pkNext;
        }
        else
        {
            RunOnceList* list = extra->packs;
            RunOnceList* next = list->m_pkNext;
            if (next || list->m_item)
            {
                RunOnceList* found = list;
                RunOnceList* previous = list;
                while (found && found->m_item != runOnce)
                {
                    previous = found;
                    found = found->m_pkNext;
                }
                if (found)
                {
                    if (found == list)
                    {
                        if (next)
                        {
                            list->m_pkNext = next->m_pkNext;
                            list->m_item = next->m_item;
                            next->m_pkNext = 0;
                            DeleteNode(next);
                        }
                        else
                        {
                            list->m_item = 0;
                        }
                    }
                    else
                    {
                        previous->m_pkNext = found->m_pkNext;
                        found->m_pkNext = 0;
                        DeleteNode(found);
                    }
                }
            }
            FreeMemory(runOnce);
            node = extra->packs;
        }
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_CheckRemoveRunOnceDayPackage

// @f4 0x14008be50  shared/extradata/ExtraDataList.cpp:8337
namespace ns_ExtraDataList_IsInRunOnceDayPackageList {
class ExtraDataList;
class TESPackage;
struct ListItem {
    void* target;
};

struct ListItemNode {
    ListItem* item;
    ListItemNode* next;
};

struct TaggedRecord {
    uint8_t unk00[0x18];
    ListItemNode* items;
};

TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// Whether the owner's tag-0x1b record lists the target.
bool ExtraDataList_IsInRunOnceDayPackageList(ExtraDataList* owner, TESPackage* apPackage) {
    TaggedRecord* record = ExtraDataList_GetExtraData(owner, 0x1b);
    if (record) {
        for (ListItemNode* node = record->items; node; node = node->next) {
            ListItem* item = node->item;
            if (!item) {
                break;
            }
            if (item->target == apPackage) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_ExtraDataList_IsInRunOnceDayPackageList

// @f4 0x14008bea0  shared/extradata/ExtraDataList.cpp:8442
namespace ns_ExtraDataList_GetDistantDataNormal {
struct ExtraDataList;

extern "C" BSExtraData* ExtraDataList_GetExtraData(ExtraDataList*, uint8_t);

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    NiPoint3(float aX, float aY, float aZ)
    {
        x = aX;
        y = aY;
        z = aZ;
    }
};

struct ExtraDistantData
{
    void* vftable;
    uint64_t typeAndRefCount;
    uint64_t flags;
    NiPoint3 normal;
};

struct ExtraDataList
{
    NiPoint3 ExtraDataList_GetDistantDataNormal();
};

NiPoint3 ExtraDataList::ExtraDataList_GetDistantDataNormal()
{
    ExtraDistantData* pDistantData = reinterpret_cast<ExtraDistantData*>(ExtraDataList_GetExtraData(this, static_cast<uint8_t>(0x13)));
    if (pDistantData != 0)
    {
        return pDistantData->normal;
    }
    return NiPoint3(0.0f, 0.0f, 0.97f);
}
}   // namespace ns_ExtraDataList_GetDistantDataNormal

// @f4 0x14008bef0  shared/extradata/ExtraDataList.cpp:8458
namespace ns_ExtraDataList_GetEnableStateParent {
extern "C" {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

// A game form: the fields this routine reads and writes.
struct GameForm {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t formId;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t sourceId;
};

// Dispatch table of the resolver returned by the id lookup: the dispatch
// entry for the reference conversion sits at its published offset.
typedef void* VTableSlot;
struct ResolverVTable {
    VTableSlot slot00, slot01, slot02, slot03, slot04, slot05, slot06, slot07;
    VTableSlot slot08, slot09, slot0a, slot0b, slot0c, slot0d, slot0e, slot0f;
    VTableSlot slot10, slot11, slot12, slot13, slot14, slot15, slot16, slot17;
    VTableSlot slot18, slot19, slot1a, slot1b, slot1c, slot1d, slot1e, slot1f;
    VTableSlot slot20, slot21, slot22, slot23, slot24, slot25, slot26, slot27;
    VTableSlot slot28, slot29, slot2a, slot2b, slot2c, slot2d, slot2e, slot2f;
    VTableSlot slot30, slot31, slot32;
    void* (*resolveReference)(void* self);
};

struct ReferenceResolver {
    ResolverVTable* vtable;
};

extern "C" {
GameForm* ExtraDataList_GetExtraData(GameForm* form, uint8_t code);
bool ExtraDataList_HasExtra(GameForm* form, uint8_t code);
ReferenceResolver* TESForm_GetFormByNumericID(uint32_t id);
uint32_t* TESObjectREFR_GetHandle(void* reference, uint32_t* out);
}

// Resolves the form id held by a form, following a secondary lookup when the
// primary id is still the default, and writes the resolved id to the caller.
uint32_t* ExtraDataList_GetEnableStateParent(GameForm* form, uint32_t* __restrict out)
{
    *out = BSUntypedPointerHandle_21_5_hNull;
    GameForm* primary = ExtraDataList_GetExtraData(form, 0x36);
    if (primary) {
        uint32_t id = primary->formId;
        *out = id;
        if (id == BSUntypedPointerHandle_21_5_hNull) {
            if (ExtraDataList_HasExtra(form, 0xb3)) {
                GameForm* secondary = ExtraDataList_GetExtraData(form, 0xb3);
                ReferenceResolver* resolver = TESForm_GetFormByNumericID(secondary->sourceId);
                if (resolver) {
                    void* reference = resolver->vtable->resolveReference(resolver);
                    if (reference) {
                        uint32_t resolved;
                        uint32_t* result = TESObjectREFR_GetHandle(reference, &resolved);
                        uint32_t value = *result;
                        *out = value;
                        primary->formId = value;
                    }
                }
            }
        }
    }
    return out;
}
}   // namespace ns_ExtraDataList_GetEnableStateParent

// @f4 0x14008c080  shared/extradata/ExtraDataList.cpp:8510
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint8_t ExtraDataList_IsEnableStateInverse(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 0) & 1;
    }
    return result;
}

// @f4 0x14008c0b0  shared/extradata/ExtraDataList.cpp:8517
namespace ns_ExtraDataList_SetEnableStateInverse {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetEnableStateInverse(ExtraDataList* self, bool abVal)
{    uint8_t v = abVal;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x1;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfe;
    }
}
}   // namespace ns_ExtraDataList_SetEnableStateInverse

// @f4 0x14008c0f0  shared/extradata/ExtraDataList.cpp:8526
namespace ns_ExtraDataList_ShouldPopInWhenEnabledByParent {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint8_t ExtraDataList_ShouldPopInWhenEnabledByParent(ExtraDataList* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 1) & 1;
    }
    return result;
}
}   // namespace ns_ExtraDataList_ShouldPopInWhenEnabledByParent

// @f4 0x14008c120  shared/extradata/ExtraDataList.cpp:8534
namespace ns_ExtraDataList_SetPopInWhenEnabledByParent {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetPopInWhenEnabledByParent(ExtraDataList* self, bool abVal)
{    uint8_t v = abVal;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x2;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfd;
    }
}
}   // namespace ns_ExtraDataList_SetPopInWhenEnabledByParent

// @f4 0x14008c160  shared/extradata/ExtraDataList.cpp:8543
namespace ns_ExtraDataList_ShouldPopOutWhenDisabledByParent {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

uint8_t ExtraDataList_ShouldPopOutWhenDisabledByParent(ExtraDataList* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 2) & 1;
    }
    return result;
}
}   // namespace ns_ExtraDataList_ShouldPopOutWhenDisabledByParent

// @f4 0x14008c190  shared/extradata/ExtraDataList.cpp:8551
namespace ns_ExtraDataList_SetPopOutWhenDisabledByParent {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetPopOutWhenDisabledByParent(ExtraDataList* self, bool abVal)
{    uint8_t v = abVal;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x4;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfb;
    }
}
}   // namespace ns_ExtraDataList_SetPopOutWhenDisabledByParent

// @f4 0x14008c1d0  shared/extradata/ExtraDataList.cpp:8560
namespace ns_ExtraDataList_SetEnableStateParentFlags {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetEnableStateParentFlags(ExtraDataList* self, uint8_t acFlags)
{    uint8_t v = acFlags;
    void* p = ExtraDataList_GetExtraData(self, 0x36);
    if (p)
        *(uint8_t*)((char*)p + 0x18) = v;
}
}   // namespace ns_ExtraDataList_SetEnableStateParentFlags

// @f4 0x14008c200  shared/extradata/ExtraDataList.cpp:8569
namespace ns_ExtraDataList_GetEnableStateChildren {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetEnableStateChildren(ExtraDataList* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x37);
    if (p)
        return (char*)p + 0x18;
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetEnableStateChildren

// @f4 0x14008c480  shared/extradata/ExtraDataList.cpp:8616
namespace ns_ExtraDataList_GetAttachRef {
class ExtraDataList;
struct Object;
struct TESObjectREFR;
struct NiRefObject;
struct Object4;
struct TESForm;
struct Object6;
struct Object7;

struct Object
{
    TESObjectREFR* m0; // +0x0
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(Object*);
    int m_uiRefCount; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x1b];
    int m34; // +0x34
};

struct TESForm
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void* vf51();
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    int m0; // +0x0
};


void* NiPointer_TESObjectREFR_operator_assign_BGSAIWorldLocationPrimitive(Object*, void*);
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, Object*);
unsigned char ExtraDataList_HasExtra(void*, unsigned char);
Object4* ExtraDataList_GetExtraData(void*, unsigned char);
TESForm* TESForm_GetFormByNumericID(int);
Object6* TESObjectREFR_GetHandle(void*, void*);

void ExtraDataList_GetAttachRef(void* apThis, Object* arspOutRef)
{
    int tmp;
    if (arspOutRef->m0 != 0)
    {
        NiRefObject* value = (NiRefObject*)&arspOutRef->m0->m20;
        arspOutRef->m0 = 0;
        long result = _InterlockedExchangeAdd((long*)&value->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            value->DeleteThis(arspOutRef);
        }
    }
    Object4* result3 = (Object4*)(ExtraDataList_GetExtraData(apThis, 0xac));
    void* value19 = 0;
    if (result3 != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&result3->m18, arspOutRef);
        void* value17 = 0;
        Object7* value18 = (Object7*)&result3->m18;
        if (arspOutRef->m0 == 0)
        {
            unsigned char result5 = ExtraDataList_HasExtra(apThis, 0xb3);
            void* value15 = 0;
            Object7* value16 = (Object7*)&result3->m18;
            if (result5 != 0)
            {
                Object4* result6 = (Object4*)(ExtraDataList_GetExtraData(apThis, 0xb3));
                TESForm* result7 = TESForm_GetFormByNumericID(result6->m34);
                void* value10 = 0;
                if (result7 != 0)
                {
                    void* result8 = result7->vf51();
                    value10 = result8;
                }
                NiPointer_TESObjectREFR_operator_assign_BGSAIWorldLocationPrimitive(arspOutRef, value10);
                Object7* value14 = (Object7*)&result3->m18;
                if (arspOutRef->m0 != 0)
                {
                    Object6* result10 = (Object6*)(TESObjectREFR_GetHandle(arspOutRef->m0, &tmp));
                    Object7* sub = (Object7*)&result3->m18;
                    sub->m0 = result10->m0;
                    value14 = sub;
                }
                value15 = value10;
                value16 = value14;
            }
            value17 = value15;
            value18 = value16;
        }
        value19 = value17;
    }
}
}   // namespace ns_ExtraDataList_GetAttachRef

// @f4 0x14008c660  shared/extradata/ExtraDataList.cpp:8657
namespace ns_ExtraDataList_GetAttachRefChildren {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetAttachRefChildren(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xad);
    if (p)
        return (char*)p + 0x60;
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetAttachRefChildren

// @f4 0x14008c690  shared/extradata/ExtraDataList.cpp:8671
namespace ns_ExtraDataList_GetAttachNodeInitialTransform {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


// Extra data type 0xAD: the initial transform of an attach node. Its class name is not known; it holds one transform.
class ExtraAttachNodeTransform : public BSExtraData
{
public:
    NiTransform kTransform;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;
    bool GetAttachNodeInitialTransform(NiTransform& arOutTrans) const;
};

// src: PC_PDB_2019 0x14008c690
bool ExtraDataList::GetAttachNodeInitialTransform(NiTransform& arOutTrans) const
{
    ExtraAttachNodeTransform* pExtra = static_cast<ExtraAttachNodeTransform*>(GetExtraData(0xad));
    if (pExtra)
    {
        if (pExtra->kTransform.m_fScale <= 0.0f)
            return false;
        arOutTrans = pExtra->kTransform;
        return true;
    }
    return false;
}
}   // namespace ns_ExtraDataList_GetAttachNodeInitialTransform

// @f4 0x14008ca60  shared/extradata/ExtraDataList.cpp:8718
namespace ns_ExtraDataList_RemoveAttachRefChild {
class ExtraDataList;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::Remove  // src: PDB 1.10.155
extern void BSSimpleList_Remove(void* aList, void* aItem, void* aPos, void* aBefore);

struct BSUntypedPointerHandle_21_5
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR : BSUntypedPointerHandle_21_5
{
};

// Saves the thread-local marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList::RemoveAttachRefChild  // src: PC_PDB_2019 0x14008ca60
void ExtraDataList_RemoveAttachRefChild(ExtraDataList* aThis, BSPointerHandle_TESObjectREFR* ahChild)
{
    Marker marker;

    if (ahChild->iBits != 0)
    {
        void* extra = ExtraDataList_GetExtraData(aThis, 0xAD);
        if (extra != nullptr)
            BSSimpleList_Remove((char*)extra + 0x60, ahChild, nullptr, nullptr);
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_ExtraDataList_RemoveAttachRefChild

// @f4 0x14008cae0  shared/extradata/ExtraDataList.cpp:8738
namespace ns_ExtraDataList_GetItemDropper {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

struct Out { uint32_t v; };

Out* ExtraDataList_GetItemDropper(void* a, Out* out)
{
    out->v = 0;
    void* p = ExtraDataList_GetExtraData(a, 0x38);
    if (p)
        out->v = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace ns_ExtraDataList_GetItemDropper

// @f4 0x14008cc40  shared/extradata/ExtraDataList.cpp:8859
namespace ns_ExtraDataList_GetDroppedItemList {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetDroppedItemList(ExtraDataList* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x39);
    if (p)
        return (char*)p + 0x18;
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetDroppedItemList

// @f4 0x14008cc70  shared/extradata/ExtraDataList.cpp:8871
namespace ns_ExtraDataList_RemoveDroppedItemList {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDroppedItemList type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveDroppedItemListExtraData(ExtraDataList* list)
{
    const unsigned char droppedItemListType = 0x39;
    return ExtraDataList_RemoveExtra_uchar(list, droppedItemListType);
}
}   // namespace ns_ExtraDataList_RemoveDroppedItemList

// @f4 0x14008cc80  shared/extradata/ExtraDataList.cpp:8878
namespace ns_ExtraDataList_AddDroppedItem {
class ExtraDataList;
class TESObjectREFR;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned tls_index;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

struct BSUntypedPointerHandle {
    unsigned int iBits;
};


// Extra data record 0x39: the list of items this reference has dropped.  // src: PDB 1.10.155
struct ExtraDroppedItemList : BSExtraData {
    BSSimpleList<BSUntypedPointerHandle> DroppedItemList;
};

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, void* aExtra);
// ExtraDroppedItemList::ExtraDroppedItemList  // src: PDB 1.10.155
extern void* ExtraDroppedItemList_ctor(void* aMemory);
// TESObjectREFR::GetHandle  // src: PDB 1.10.155
extern BSUntypedPointerHandle* TESObjectREFR_GetHandle(void* aRef, BSUntypedPointerHandle* aResult);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker {
    int saved;
    Marker()
        : saved(etMemContextS)
    {
        etMemContextS = 0x5e;
    }
};

// ExtraDataList_AddDroppedItem - ExtraDataList::AddDroppedItem  // src: PDB 1.10.155
void ExtraDataList_AddDroppedItem(ExtraDataList* aList, TESObjectREFR* apItem)
{
    Marker marker;

    if (apItem != nullptr) {
        ExtraDroppedItemList* extra = (ExtraDroppedItemList*)ExtraDataList_GetExtraData(aList, 0x39);
        if (extra == nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
            if (memory)
                extra = (ExtraDroppedItemList*)ExtraDroppedItemList_ctor(memory);
            else
                extra = nullptr;
            ExtraDataList_AddExtra(aList, extra);
        }

        BSUntypedPointerHandle handle;
        BSUntypedPointerHandle* pHandle = TESObjectREFR_GetHandle(apItem, &handle);
        BSSimpleList<BSUntypedPointerHandle>* pList = &extra->DroppedItemList;

        for (BSSimpleList<BSUntypedPointerHandle>* pNode = pList; pNode != nullptr; pNode = pNode->m_pkNext) {
            if (pNode->m_item.iBits == pHandle->iBits)
                goto done;
        }

        pHandle = TESObjectREFR_GetHandle(apItem, &handle);
        if (pHandle->iBits != 0) {
            if (pList->m_item.iBits != 0) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* memory10 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
                BSSimpleList<BSUntypedPointerHandle>* pNew;
                if (memory10 != nullptr) {
                    // The new node takes over the old head item; the link below sets its next pointer.
                    pNew = (BSSimpleList<BSUntypedPointerHandle>*)memory10;
                    BSUntypedPointerHandle& newItem = pNew->m_item;
                    BSSimpleList<BSUntypedPointerHandle>*& newNext = pNew->m_pkNext;
                    newItem = pList->m_item;
                    newNext = nullptr;
                } else {
                    pNew = nullptr;
                }
                pNew->m_pkNext = pList->m_pkNext;
                pList->m_pkNext = pNew;
                pList->m_item.iBits = pHandle->iBits;
            } else {
                pList->m_item.iBits = pHandle->iBits;
            }
        }
    }

done:
    etMemContextS = marker.saved;
}
}   // namespace ns_ExtraDataList_AddDroppedItem

// @f4 0x14008d170  shared/extradata/ExtraDataList.cpp:8817
namespace ns_ExtraDataList_GetDroppedShieldTorchStaff {
// src: PC_PDB_2019 (memory manager and singleton state)
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* block, bool aligned) throw();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence) throw();
};

// src: PC_PDB_2019 (reference, form, and pointer types)
class TESFile;
class TESObjectREFR;

enum FormType {
    kArmor = 0x1d,
    kLight = 0x22,
    kWeapon = 0x2b
};

enum WeaponType {
    kStaff = 8
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {
};

// src: reasoned partial layout of the weapon's form components and instance data.
class TESObjectWEAP : public TESBoundObject {
public:
    std::aligned_storage<0x2af, 1>::type weaponDataPrefix;
    uint8_t weaponType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

struct OBJ_REFR {
    float angles[3];
    float position[3];
    TESBoundObject* objectReference;
};

// src: reasoned partial layout of the reference's secondary interfaces and state.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    std::aligned_storage<0x98, 8>::type referenceState;
    OBJ_REFR data;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}

    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        T* oldObject = m_pObject;
        if (oldObject != other.m_pObject) {
            if (other.m_pObject) {
                other.m_pObject->IncRefCount();
            }
            m_pObject = other.m_pObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    void Acquire(T* const& other) throw()
    {
        other->IncRefCount();
        m_pObject = other;
    }

    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }

private:
    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> DroppedItemList;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, TESObjectREFR*& result) throw();

typedef void (*RemoveHandleCallback)(DroppedItemList*, void*);

void BSSimpleList_RemoveAll(DroppedItemList* list, RemoveHandleCallback callback, void* context) throw();

// src: reasoned name for the extra data that holds dropped item handles.
enum ExtraDataType {
    kDroppedItemList = 0x39
};


class ExtraDroppedItemList : public BSExtraData {
public:
    DroppedItemList items;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& aspDroppedShieldTorchStaffOut);
};

// src: PC_PDB_2019 0x14008d170
void ExtraDataList::GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& aspDroppedShieldTorchStaffOut)
{
    NiPointer<TESObjectREFR> sptemp;
    ExtraDroppedItemList* extra = static_cast<ExtraDroppedItemList*>(GetByType(kDroppedItemList));
    if (extra) {
        DroppedItemList* item = &extra->items;
        while (!sptemp && item && (item->m_pkNext || item->m_item.handle)) {
            TESObjectREFR* reference = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(item->m_item, reference);
            if (reference) {
                TESBoundObject* base = reference->data.objectReference;
                unsigned int formType = base->formType;
                if (formType == kArmor || formType == kLight ||
                    (formType == kWeapon && static_cast<TESObjectWEAP*>(base)->weaponType == kStaff)) {
                    sptemp.Acquire(reference);
                }
                item = item->m_pkNext;
                reference->DecRefCount();
            } else {
                DroppedItemList* next = item->m_pkNext;
                if (next) {
                    item->m_pkNext = next->m_pkNext;
                    item->m_item = next->m_item;
                    next->m_pkNext = nullptr;
                    BSSimpleList_RemoveAll(next, nullptr, nullptr);
                    MemoryManager::GetSingleton().Deallocate(next, false);
                } else {
                    item->m_item.handle = 0;
                }
                continue;
            }
            if (sptemp) {
                break;
            }
        }
    }
    aspDroppedShieldTorchStaffOut = sptemp;
}
}   // namespace ns_ExtraDataList_GetDroppedShieldTorchStaff

// @f4 0x14008d320  shared/extradata/ExtraDataList.cpp:8916
namespace ns_ExtraDataList_GetWaterType {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetWaterType(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 3);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetWaterType

// @f4 0x14008d350  shared/extradata/ExtraDataList.cpp:8924
namespace ns_ExtraDataList_SetWaterType {
class ExtraDataList;
class TESWaterForm;
extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d350 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d350* ExtraCellWaterType_ctor(void* memory);
void ExtraDataList_AddExtra(void* owner, TagEntry_14008d350* entry);
void ExtraDataList_RemoveExtra_uchar(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d350 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetWaterType(ExtraDataList* owner, TESWaterForm* apWater)
{
    AllocationContext_14008d350 scope;
    scope.Enter(0x5e);
    if (apWater) {
        TagEntry_14008d350* entry = (TagEntry_14008d350*)ExtraDataList_GetExtraData(owner, 3);
        if (entry) {
            entry->payload = apWater;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            TagEntry_14008d350* created = memory ? ExtraCellWaterType_ctor(memory) : 0;
            created->payload = apWater;
            ExtraDataList_AddExtra(owner, created);
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(owner, 3);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetWaterType

// @f4 0x14008d430  shared/extradata/ExtraDataList.cpp:8948
namespace ns_ExtraDataList_GetDecalGroup {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetDecalGroup(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0xa2);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetDecalGroup

// @f4 0x14008d600  shared/extradata/ExtraDataList.cpp:9104
namespace ns_ExtraDataList_AddLocationRefType {
class BGSLocationRefType;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) uint32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct ContextSave
{
    void Enter(uint32_t context)
    {
        old = etMemContextS;
        etMemContextS = context;
    }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};


// Extra data holding a list of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ExtraPointerList : BSExtraData
{
    PointerArray array;
};

struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type);
    void AddLocationRefType(void* item);
};

void AddUnique_BGSLocationRefType_BSTArrayHeapAllocator(PointerArray* list, void** item);
ExtraPointerList* ExtraLocationRefType_ctor(void* memory);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* data);

void ExtraDataList::AddLocationRefType(void* apType)
{
    if (!apType)
        return;
    void* value = apType;
    ContextSave save;
    save.Enter(0x5e);
    ExtraPointerList* extra = static_cast<ExtraPointerList*>(GetByType(0x8b));
    if (extra)
    {
        AddUnique_BGSLocationRefType_BSTArrayHeapAllocator(&extra->array, &apType);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
        if (memory)
            extra = ExtraLocationRefType_ctor(memory);
        else
            extra = 0;
        PointerArray* array = &extra->array;
        uint32_t capacity = extra->array.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        uint32_t index = array->AddUninitialized(functor, capacity, sizeof(void*));
        if (index != 0xFFFFFFFF)
        {
            void** slot = &static_cast<void**>(array->data)[index];
            if (slot)
                *slot = value;
        }
        ExtraDataList_AddExtra(this, extra);
    }
    save.Restore();
}
}   // namespace ns_ExtraDataList_AddLocationRefType

// @f4 0x14008d730  shared/extradata/ExtraDataList.cpp:9127
namespace ns_ExtraDataList_RemoveLocationRefType {
class BGSLocationRefType;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return data[index]; }
    uint32_t GetSize() const { return size; }
    void Remove(uint32_t index, uint32_t count);

    uint32_t Find(const BGSLocationRefType* value) const
    {
        uint32_t count = size;
        uint32_t found = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < count && found == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<T*>(data)[i] == value)
            {
                found = i;
            }
        }
        return found;
    }
};

struct ExtraLocationRefType : BSExtraData
{
    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> locRefTypes;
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

    void Leave()
    {
        etMemContextS = previous;
    }
};

class ExtraDataList;
void ExtraDataList_RemoveExtra_BSExtraData(ExtraDataList* list, BSExtraData* extra, bool freeExtra);

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void RemoveLocationRefType(BGSLocationRefType const* apType);
};

// src: PC_PDB_2019 0x14008d730
void ExtraDataList::RemoveLocationRefType(BGSLocationRefType const* apType)
{
    if (!apType)
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraLocationRefType* extra = static_cast<ExtraLocationRefType*>(GetByType(0x8b));
    if (extra)
    {
        uint32_t found = extra->locRefTypes.Find(apType);
        if (found != static_cast<uint32_t>(-1))
        {
            extra->locRefTypes.Remove(found, 1);
            if (extra->locRefTypes.GetSize() == 0)
            {
                ExtraDataList_RemoveExtra_BSExtraData(this, extra, true);
            }
        }
    }

    scope.Leave();
}
}   // namespace ns_ExtraDataList_RemoveLocationRefType

// @f4 0x14008d810  shared/extradata/ExtraDataList.cpp:9181
namespace ns_ExtraDataList_GetRandomTeleportMarker {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetRandomTeleportMarker(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x3a);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetRandomTeleportMarker

// @f4 0x14008d840  shared/extradata/ExtraDataList.cpp:9189
namespace ns_ExtraDataList_SetRandomTeleportMarker {
class ExtraDataList;
class TESObjectREFR;
struct TagEntry_14008d350;

extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d840 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d840* ExtraRandomTeleportMarker_ctor(void* memory);
void ExtraDataList_AddExtra(void*,TagEntry_14008d350*);
void ExtraDataList_RemoveExtra_uchar(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d840 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetRandomTeleportMarker(ExtraDataList* owner, TESObjectREFR* apMarker)
{
    AllocationContext_14008d840 scope;
    scope.Enter(0x5e);
    if (apMarker) {
        TagEntry_14008d840* entry = (TagEntry_14008d840*)ExtraDataList_GetExtraData(owner, 0x3a);
        if (entry) {
            entry->payload = apMarker;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            TagEntry_14008d840* created = memory ? ExtraRandomTeleportMarker_ctor(memory) : 0;
            created->payload = apMarker;
            ExtraDataList_AddExtra(owner, (TagEntry_14008d350*)created);
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(owner, 0x3a);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetRandomTeleportMarker

// @f4 0x14008d920  shared/extradata/ExtraDataList.cpp:9149
namespace ns_ExtraDataList_GetLeveledItemBase {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetLeveledItemBase(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x90);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetLeveledItemBase

// @f4 0x14008d950  shared/extradata/ExtraDataList.cpp:9157
namespace ns_ExtraDataList_SetLeveledItemBase {
class ExtraDataList;
class TESLevItem;
struct TagEntry_14008d350;

extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d950 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d950* ExtraLeveledItemBase_ctor(void* memory);
void ExtraDataList_AddExtra(void*,TagEntry_14008d350*);
void ExtraDataList_RemoveExtra_uchar(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d950 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetLeveledItemBase(ExtraDataList* owner, TESLevItem* apItem)
{
    AllocationContext_14008d950 scope;
    scope.Enter(0x5e);
    if (apItem) {
        TagEntry_14008d950* entry = (TagEntry_14008d950*)ExtraDataList_GetExtraData(owner, (char)0x90);
        if (entry) {
            entry->payload = apItem;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            TagEntry_14008d950* created = memory ? ExtraLeveledItemBase_ctor(memory) : 0;
            created->payload = apItem;
            ExtraDataList_AddExtra(owner, (TagEntry_14008d350*)created);
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(owner, (char)0x90);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetLeveledItemBase

// @f4 0x14008da30  shared/extradata/ExtraDataList.cpp:9212
namespace ns_ExtraDataList_GetOrCreateMissingIDExtra {

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const ExtraMissingRefIDs_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

class BSExtraData
{
public:
    const void* const* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

struct ActivateParentArray
{
    uint32_t uiCapacity;
    uint64_t ullLocalOrHeap;
    BSTArrayBase base;

    inline void Construct()
    {
        uiCapacity = 0x80000000u;
        BSTArrayBase_ctor(&base);
    }
};

class ExtraMissingRefIDs : public BSExtraData
{
public:
    ActivateParentArray ActivateParentA;
    uint32_t uiEnableParentID;
    uint32_t uiAttachRefID;

    inline ExtraMissingRefIDs* Construct()
    {
        pNext = 0;
        usFlags = 0;
        ucType = 0xb3;
        vtable = ExtraMissingRefIDs_vftable;
        ActivateParentA.Construct();
        uiEnableParentID = 0;
        uiAttachRefID = 0;
        return this;
    }
};

class ExtraDataList
{
public:
    ExtraMissingRefIDs* GetOrCreateMissingIDExtra();
};

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);

// src: PC_PDB_2019 0x14008da30
ExtraMissingRefIDs* ExtraDataList::GetOrCreateMissingIDExtra()
{
    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraMissingRefIDs* extra = static_cast<ExtraMissingRefIDs*>(ExtraDataList_GetExtraData(this, 0xb3));
    if (!extra)
    {
        ExtraMissingRefIDs* memory = static_cast<ExtraMissingRefIDs*>(AllocateExtra(sizeof(ExtraMissingRefIDs)));
        extra = memory ? memory->Construct() : 0;
        ExtraDataList_AddExtra(this, extra);
    }

    scope.Leave();
    return extra;
}
}   // namespace ns_ExtraDataList_GetOrCreateMissingIDExtra

// @f4 0x14008db30  shared/extradata/ExtraDataList.cpp:9228
namespace ns_ExtraDataList_GetAshPileRef {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

uint32_t* ExtraDataList_GetAshPileRef(void* a1, uint32_t* out)
{
    *out = 0;
    void* p = ExtraDataList_GetExtraData(a1, 0x85);
    if (p) *out = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace ns_ExtraDataList_GetAshPileRef

// @f4 0x14008db60  shared/extradata/ExtraDataList.cpp:9241
namespace ns_ExtraDataList_SetAshPileRef {
// src: PC_PDB_2019 0x14008db60

extern "C" {
    extern char         MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    bool   BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* handle, void* out);
    void*  ExtraDataList_GetExtraData(void* self, unsigned char type);
    void*  ExtraDataList_AddExtra(void* self, void* extra);
    bool   ExtraDataList_RemoveExtra_uchar(void* self, unsigned char type);
    void   MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
    void*  MemoryManager_Allocate(char* manager, size_t size, int align, bool init);
    void*  ExtraAshPileRef_ctor(void* extra);
}

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};
class TESObjectREFR {
public:
    char pad0[0x20];
    BSHandleRefObject m_refObject;
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle { public: unsigned int m_handle; };

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(BSPointerHandle const& other) : H(other) {}
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};


class ExtraAshPileRef {
public:
    char pad0[0x18];
    unsigned int ref;
};

class BSExtraData;
class ExtraDataList {
public:
    char pad0[8];
    BSExtraData* ExtraData;
    char pad10[0x18];
    void SetAshPileRef(BSPointerHandle<TESObjectREFR> ahRef) throw();
};

extern __declspec(thread) unsigned int etMemContextS;

struct AutoAllocContext {
    unsigned int prev;
    explicit AutoAllocContext(unsigned int ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

static inline void releaseRef(TESObjectREFR* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

void ExtraDataList::SetAshPileRef(BSPointerHandle<TESObjectREFR> ahRef) throw() // src: PC_PDB_2019 0x14008db60
{
    AutoAllocContext ctx(0x5e);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&ahRef, &spref);
    struct RefW { TESObjectREFR* p; };
    RefW refw = { spref };
    if (refw.p) {
        BSExtraData* extra = (BSExtraData*)ExtraDataList_GetExtraData(this, 0x85);
        if (!extra) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
            if (mem) {
                extra = (BSExtraData*)ExtraAshPileRef_ctor(mem);
            } else {
                extra = 0;
            }
            ExtraDataList_AddExtra(this, extra);
        }
        ((ExtraAshPileRef*)extra)->ref = *(unsigned int*)&ahRef;
        releaseRef(refw.p);
    } else {
        ExtraDataList_RemoveExtra_uchar(this, 0x85);
    }
}
}   // namespace ns_ExtraDataList_SetAshPileRef

// @f4 0x14008dc80  shared/extradata/ExtraDataList.cpp:9294
namespace ns_ExtraDataList_GetLinkedRef {
struct Ref;
struct Obj;

extern void* LinkedRefFinder_vftable;

Obj* ExtraDataList_GetExtraData(Ref* self, uint8_t type);
void ExtraAliasInstanceArray_ForEachAlias(Obj* obj, void* finder);
Ref* ExtraLinkedRef_GetLinkedRef(Obj* obj, Ref* key, uint8_t flag);

struct LinkedRefFinder
{
    void* vtable;
    Ref* found;
    Ref* key;
};

Ref* ExtraDataList_GetLinkedRef(Ref* self, Ref* apKeyword, bool abWarn)
{
    Ref* result = nullptr;
    Obj* a = ExtraDataList_GetExtraData(self, 0x88);
    if (a)
    {
        LinkedRefFinder finder;
        finder.vtable = &LinkedRefFinder_vftable;
        finder.found = nullptr;
        finder.key = apKeyword;
        ExtraAliasInstanceArray_ForEachAlias(a, &finder);
        result = finder.found;
        if (result)
        {
            return result;
        }
    }
    Obj* b = ExtraDataList_GetExtraData(self, 0x50);
    if (b)
    {
        return ExtraLinkedRef_GetLinkedRef(b, apKeyword, abWarn);
    }
    return result;
}
}   // namespace ns_ExtraDataList_GetLinkedRef

// @f4 0x14008dd20  shared/extradata/ExtraDataList.cpp:9379
uint64_t ExtraDataList_GetExtraData(uint64_t, uint8_t);
uint64_t BSTArray_ForEach_lambda_348cf5da(uint64_t, uint64_t);

uint32_t ExtraDataList_GetIsLinkedTo(uint64_t self, uint64_t apRef, uint64_t appByKeyword)
{
    uint8_t localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState2 localState2;
    struct LocalHelperState3 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState3 localState3;
    uint8_t localState4;
    localState4 = 0;
    const uint64_t callResult1 = ExtraDataList_GetExtraData(self, 0x50);
    if (callResult1 == 0) {
        const uint8_t value3 = localState4;
        return static_cast<uint32_t>(value3);
    }
    localState2.value2 = apRef;
    localState2.value1 = reinterpret_cast<uintptr_t>(&localState4);
    localState2.value3 = appByKeyword;
    localState3.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1 = 1;
    localState3.value3 = reinterpret_cast<uintptr_t>(&localState1);
    localState3.value2 = callResult1;
    BSTArray_ForEach_lambda_348cf5da(callResult1 + 0x18, reinterpret_cast<uintptr_t>(&localState3));
    const uint8_t value11 = localState4;
    return static_cast<uint32_t>(value11);
}

// @f4 0x14008df50  shared/extradata/ExtraDataList.cpp:9432
namespace ns_ExtraDataList_RemoveLinkedRefChild {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    bool operator==(const BSPointerHandle& o) const throw() { return this->uiHandle == o.uiHandle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <uint32_t Bytes> class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;
    uint32_t bLocal : 1;
    union {
        void* heap;
        char local[Bytes];
    };

    void* GetData() const throw() { return bLocal ? (void*)local : heap; }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline T* GetData() const throw() { return (T*)Allocator::GetData(); }

    T& operator[](uint32_t i) const throw() { return GetData()[i]; }

    void RemoveAtSwap(uint32_t index) throw()
    {
        uint32_t count = 1;
        if (size - index - 1 < count)
            count = size - index - 1;
        uint32_t src = size - count;
        MoveItems(GetData(), index, src, count, sizeof(T));
        --size;
    }
};

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;
        ObjectRefHandle hChild;
    };

    BSTArray<LinkedRefChild, BSTSmallArrayHeapAllocator<16> > LinkedChildren;   // 0x18
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void RemoveLinkedRefChild(ObjectRefHandle ahChild, BGSKeyword* apKeyword);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra

// src: PC_PDB_2019 0x14008df50
void ExtraDataList::RemoveLinkedRefChild(ObjectRefHandle ahChild, BGSKeyword* apKeyword)
{
    if (!ahChild.uiHandle)
        return;
    ScopedMemoryContext scope(0x5e);
    ExtraLinkedRefChildren* pExtra = (ExtraLinkedRefChildren*)GetByType(0x51);
    if (!pExtra)
        return;
    for (uint32_t i = 0; i < pExtra->LinkedChildren.size;)
    {
        if (pExtra->LinkedChildren[i].hChild == ahChild && (!apKeyword || pExtra->LinkedChildren[i].pKeyword == apKeyword))
            pExtra->LinkedChildren.RemoveAtSwap(i);
        else
            ++i;
    }
    if (!pExtra->LinkedChildren.size)
    {
        BSAutoWriteLock lock(&kExtraRWLock);
        BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
        if (pOld)
            pOld->DeleteThis();
    }
}
}   // namespace ns_ExtraDataList_RemoveLinkedRefChild

// @f4 0x14008e0d0  shared/extradata/ExtraDataList.cpp:9327
namespace ns_ExtraDataList_SetLinkedRefData {
// The thread-local allocation tag.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Ensures the memory manager is initialised.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* memoryManager, uint32_t* state);

// Allocates a block from the memory manager.  src: reasoned name
extern "C" void* MemoryManager_Allocate(void* memoryManager, uint32_t size, uint32_t alignment, bool aligned);

// Looks an object up through the parent's lock.  src: reasoned name
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t type);

// Builds a linked-reference object in the allocated block.  src: reasoned name
extern "C" void* ExtraLinkedRef_ctor(void* memory);

// Installs a linked reference on the parent.  src: reasoned name
extern "C" void ExtraDataList_AddExtra(void* self, void* object);

// Attaches data to the object.  src: reasoned name
extern "C" void ExtraLinkedRef_SetLinkedRef(void* object, void* data, void* source, bool flag);

// Saves the thread's allocation tag while the object is built.  src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Finds or creates the linked reference and attaches the payload.  src: reasoned name
void AttachLinkedReference(void* self, void* apRef, void* apKeyword, bool aIsFormID)
{
    TagScope scope;
    scope.savedTag = etMemContextS;
    etMemContextS = 0x5e;

    void* object = ExtraDataList_GetExtraData(self, 0x50);

    if (apRef != NULL) {
        if (object == NULL) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
            if (memory != NULL)
                object = ExtraLinkedRef_ctor(memory);
            else
                object = NULL;

            ExtraDataList_AddExtra(self, object);
        }

        ExtraLinkedRef_SetLinkedRef(object, apKeyword, apRef, aIsFormID);
    } else if (object != NULL) {
        ExtraLinkedRef_SetLinkedRef(object, apKeyword, NULL, aIsFormID);
    }

    etMemContextS = scope.savedTag;
}
}   // namespace ns_ExtraDataList_SetLinkedRefData

// @f4 0x14008e1d0  shared/extradata/ExtraDataList.cpp:9354
namespace ns_ExtraDataList_SetLinkedRefsTransient {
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


class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void SetLinkedRefsTransient(bool abVal);
};

class ExtraLinkedRef : public BSExtraData
{
public:
    ExtraLinkedRef() throw();
    char pad18[0x38 - 0x18];
    bool transient;     // 0x38
    char pad39[7];
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14008e1d0
void ExtraDataList::SetLinkedRefsTransient(bool abVal)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLinkedRef* extra = (ExtraLinkedRef*)GetByType(0x50);
    if (abVal)
    {
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x40, 0, false);
            extra = memory ? new (memory) ExtraLinkedRef() : 0;
            ExtraDataList_AddExtra(this, extra);
        }
        extra->transient = true;
    }
    else if (extra)
    {
        extra->transient = false;
    }
}
}   // namespace ns_ExtraDataList_SetLinkedRefsTransient

// @f4 0x14008e2c0  shared/extradata/ExtraDataList.cpp:15939
namespace ns_ExtraDataList_CleanUpLinkedRefs {


class ExtraDataList
{
public:
    uint8_t pad00[8];
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    void CleanUpLinkedRefs(TESObjectREFR* apOwner, bool abRemoveFromChildren);
};

struct RSSExtraData
{
    uint8_t pad00[0x12];
    uint8_t type;
    uint8_t pad13[5];
    uint32_t flags;
    uint8_t pad1c[4];
    void* data;
    uint8_t pad28[8];
    uint32_t count;
    uint8_t pad34[4];
};

// Small-array layout at child+0x18: flags word, inline/heap data pointer, count.
struct RefArray
{
    uint32_t flags;
    uint8_t pad0[4];
    void* data;
    uint8_t pad1[8];
    uint32_t count;
    uint8_t pad2[4];

    uint8_t* first() throw()
    {
        uint32_t n = count;
        if (!n) return 0;
        if (flags & 0x80000000) return (uint8_t*)&data;
        return (uint8_t*)data;
    }
    uint8_t* last() throw()
    {
        uint32_t n = count;
        if (!n) return 0;
        uint8_t* base = (flags & 0x80000000) ? (uint8_t*)&data : (uint8_t*)data;
        return base + ((uint64_t)n << 4);
    }
};

extern "C" {
    RSSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type) throw();
    void BSTArray_ForEach_lambda_fd7f5e64(void* array, void* functor) throw();
    uint32_t ExtraDataList_lambda_64c9473d_operator_call(void* context, void* element) throw();
    void* BaseExtraList_UnlinkExtra(BaseExtraList* list, uint8_t type) throw();
    void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();
    void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock) throw();
}

struct IterSteps
{
    TESObjectREFR** owner;
    RSSExtraData* extra;
    bool* removed;
};

struct RSSGuard
{
    BSReadWriteLock* pLock;
    explicit RSSGuard(BSReadWriteLock& lock) throw() : pLock(&lock) { BSReadWriteLock_LockForWrite(pLock); }
    ~RSSGuard() throw() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
};

// src: PC_PDB_2019 0x14008e2c0
void ExtraDataList::CleanUpLinkedRefs(TESObjectREFR* apOwner, bool abRemoveFromChildren) throw()
{
    RSSExtraData* linked = ExtraDataList_GetExtraData(this, 0x50);
    if (linked && apOwner)
    {
        TESObjectREFR* owner = apOwner;
        bool removed = false;
        IterSteps steps = { &owner, linked, &removed };
        BSTArray_ForEach_lambda_fd7f5e64(&linked->flags, &steps);

        RSSGuard guard(ExtraRWLock);
        void* extra = BaseExtraList_UnlinkExtra(&ExtraData, linked->type);
        if (extra)
        {
            void** vtbl = *(void***)extra;
            delete reinterpret_cast<BSExtraData*>(extra);
        }
    }

    if (abRemoveFromChildren)
    {
        RSSExtraData* child = ExtraDataList_GetExtraData(this, 0x51);
        if (child)
        {
            TESObjectREFR** ctx = &apOwner;
            RefArray* refs = (RefArray*)((uint8_t*)child + 0x18);
            uint8_t* begin = refs->first();
            uint8_t* end = refs->last();
            while (begin != end)
            {
                if (ExtraDataList_lambda_64c9473d_operator_call(&ctx, begin) != 1)
                    break;
                begin += 0x10;
            }

            RSSGuard guard2(ExtraRWLock);
            void* extra = BaseExtraList_UnlinkExtra(&ExtraData, child->type);
            if (extra)
            {
                void** vtbl = *(void***)extra;
                delete reinterpret_cast<BSExtraData*>(extra);
            }
        }
    }
}
}   // namespace ns_ExtraDataList_CleanUpLinkedRefs

// @f4 0x14008e440  shared/extradata/ExtraDataList.cpp:16003
namespace ns_ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t id);
extern "C" void BSTArray_ForEach_ForEachLinkedRefChildFunctor(void* p, void* arg);

void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(ExtraDataList* self, void* arFunc)
{
    void* p = ExtraDataList_GetExtraData(self, 0x51);
    if (p) {
        void* func = arFunc;
        BSTArray_ForEach_ForEachLinkedRefChildFunctor((char*)p + 0x18, &func);
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef

// @f4 0x14008e480  shared/extradata/ExtraDataList.cpp:9496
namespace ns_ExtraDataList_GetLinkedRefChild {
class BGSKeyword;
class ExtraDataList;
class TESObjectREFR;
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t id);
extern "C" void BSTArray_ForEach_ForEachLinkedRefChildFunctor(void* p, void** arg);
extern "C" char SearchLinkedRefChildrenFunctor_vftable[];

struct Functor {
    void* vtbl;
    void* f8;
    void* f10;
    void* result;
};

void* ExtraDataList_GetLinkedRefChild(ExtraDataList* self, BGSKeyword* a, TESObjectREFR* apFindAfter)
{
    Functor func;
    func.vtbl = SearchLinkedRefChildrenFunctor_vftable;
    func.f8 = a;
    func.f10 = apFindAfter;
    func.result = nullptr;
    void* p = ExtraDataList_GetExtraData(self, 0x51);
    if (p) {
        Functor* pf = &func;
        BSTArray_ForEach_ForEachLinkedRefChildFunctor((char*)p + 0x18, (void**)&pf);
    }
    return func.result;
}
}   // namespace ns_ExtraDataList_GetLinkedRefChild

// @f4 0x14008e780  shared/extradata/ExtraDataList.cpp:9546
namespace ns_ExtraDataList_IsPowerLink {

struct Element { uint32_t formID; uint32_t linkType; };

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    Element* GetData() { return static_cast<Element*>(data); }
    uint32_t Size() const { return size; }
    Element* begin() { return !size ? 0 : GetData(); }
    Element* end() { return !size ? 0 : GetData() + size; }
};

struct ExtraPowerLinks : BSExtraData { Arr connections; };

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aType);
    bool IsPowerLink(uint32_t aFormID) const;
};

// src: PC_PDB_2019 0x14008e780
bool ExtraDataList::IsPowerLink(uint32_t aFormID) const {
    ExtraPowerLinks* links = static_cast<ExtraPowerLinks*>(const_cast<ExtraDataList*>(this)->GetByType(0xD0));
    if (!links) return false;
    Element* first = links->connections.begin();
    Element* last = links->connections.end();
    for (; first != last; ++first) if (first->formID == aFormID) return true;
    return false;
}
}   // namespace ns_ExtraDataList_IsPowerLink

// @f4 0x14008e7f0  shared/extradata/ExtraDataList.cpp:9624
namespace ns_ExtraDataList_GetActivateParentList {
class ExtraDataList;
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

void* ExtraDataList_GetActivateParentList(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x52);
    if (p) return (char*)p + 0x20;
    return 0;
}
}   // namespace ns_ExtraDataList_GetActivateParentList

// @f4 0x14008e820  shared/extradata/ExtraDataList.cpp:9631
namespace ns_ExtraDataList_GetActivateData {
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
extern void* operator_new(unsigned __int64 aSize) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR
{
public:
    void* vfptr;
    char pad08[0xc];
    uint32_t formID;    // 0x14
    ObjectRefHandle GetHandle() throw();
};

struct REF_ACTIVATE_DATA
{
    ObjectRefHandle hActivateRef;
    float fDelay;
    REF_ACTIVATE_DATA() throw() : fDelay(0.0f) {}
    static void* operator new(size_t size) throw() { return operator_new(size); }
};


class ExtraActivateRef : public BSExtraData
{
public:
    ExtraActivateRef() throw();
    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef) throw();
    static void* operator new(size_t size) throw() { return operator_new(size); }

    void* pad18;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;    // 0x20
};

struct ActivateChild
{
    uint32_t uiFormID;
    float fDelay;
};

class ExtraActivateRefChildren : public BSExtraData
{
public:
    uint32_t uiCapacity : 31;    // 0x18
    uint32_t bLocal : 1;
    uint32_t pad1c;
    union {
        ActivateChild* pHeap;
        ActivateChild kLocal[1];
    };                           // 0x20
    uint32_t uiSize;             // 0x28

    __forceinline ActivateChild* GetData() throw() { return bLocal ? kLocal : pHeap; }
    ActivateChild& operator[](uint32_t i) throw() { return GetData()[i]; }
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    bool HasExtra(unsigned char acType) const throw();
    REF_ACTIVATE_DATA* GetActivateData(TESObjectREFR* apRef);
};

extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

static __forceinline BSSimpleList<REF_ACTIVATE_DATA*>* MakeNode(void* memory, REF_ACTIVATE_DATA* item) throw()
{
    BSSimpleList<REF_ACTIVATE_DATA*>* node = (BSSimpleList<REF_ACTIVATE_DATA*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x14008e820
REF_ACTIVATE_DATA* ExtraDataList::GetActivateData(TESObjectREFR* apRef)
{
    REF_ACTIVATE_DATA* pData = 0;
    if (apRef)
    {
        ExtraActivateRef* pExtra = (ExtraActivateRef*)GetByType(0x52);
        if (pExtra)
            pData = pExtra->GetData(apRef);
        if (!pData && HasExtra(0xb3))
        {
            ScopedMemoryContext scope(0x5e);
            float fDelay = 0.0f;
            ExtraActivateRefChildren* pChildren = (ExtraActivateRefChildren*)GetByType(0xb3);
            uint32_t uiFormID = apRef->formID;
            bool bFound = false;
            for (uint32_t i = 0; i < pChildren->uiSize; ++i)
            {
                ActivateChild& rChild = pChildren->GetData()[i];
                if (rChild.uiFormID == uiFormID)
                {
                    i = pChildren->uiSize;
                    fDelay = rChild.fDelay;
                    bFound = true;
                }
            }
            if (bFound)
            {
                pData = new REF_ACTIVATE_DATA;
                pData->hActivateRef = apRef->GetHandle();
                pData->fDelay = fDelay;
                if (!pExtra)
                {
                    pExtra = new ExtraActivateRef;
                    ExtraDataList_AddExtra(this, pExtra);
                }
                BSSimpleList<REF_ACTIVATE_DATA*>* head = &pExtra->ParentList;
                if (head->m_item)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x10, 0, false);
                    BSSimpleList<REF_ACTIVATE_DATA*>* node = memory ? MakeNode(memory, head->m_item) : 0;
                    node->m_pkNext = head->m_pkNext;
                    head->m_pkNext = node;
                }
                head->m_item = pData;
            }
        }
    }
    return pData;
}
}   // namespace ns_ExtraDataList_GetActivateData

// @f4 0x14008ed20  shared/extradata/ExtraDataList.cpp:9726
namespace ns_ExtraDataList_GetActivateDelay {
class ExtraDataList;
class TESObjectREFR;
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t id);
extern "C" void* ExtraActivateRef_GetData(void* p, void* arg);

float ExtraDataList_GetActivateDelay(ExtraDataList* self, TESObjectREFR* apRef)
{
    float r = 0.0f;
    void* p = ExtraDataList_GetExtraData(self, 0x52);
    if (p) {
        void* q = ExtraActivateRef_GetData(p, apRef);
        if (q) r = *(float*)((char*)q + 4);
    }
    return r;
}
}   // namespace ns_ExtraDataList_GetActivateDelay

// @f4 0x14008ef30  shared/extradata/ExtraDataList.cpp:9772
namespace ns_ExtraDataList_IsActivateParentOnly {
extern "C" const uint8_t* ExtraDataList_GetExtraData(const void* form, uint8_t type);

// src: reasoned name from the type 0x52 lookup and low-bit flag test.
bool HasType52Flag(const void* form)
{
    const uint8_t* data = ExtraDataList_GetExtraData(form, 0x52);
    if (data && (data[0x18] & 1))
        return true;
    return false;
}
}   // namespace ns_ExtraDataList_IsActivateParentOnly

// @f4 0x14008f050  shared/extradata/ExtraDataList.cpp:9802
namespace ns_ExtraDataList_GetActivateRefChildren {
class ExtraDataList;
struct Extra {
    uint8_t pad00[0x18];
    uint8_t data[8];   // 18
};
// Find the extra data of a type.
Extra* ExtraDataList_GetExtraData(void* list, uint8_t type);

// The data of the list's extra of type 0x53, or null.
void* ExtraDataList_GetActivateRefChildren(ExtraDataList* list)
{
    Extra* extra = ExtraDataList_GetExtraData(list, 0x53);
    return extra != NULL ? extra->data : NULL;
}
}   // namespace ns_ExtraDataList_GetActivateRefChildren

// @f4 0x14008f080  shared/extradata/ExtraDataList.cpp:9810
namespace ns_ExtraDataList_AddActivateRefChild {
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

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle() throw();
};

struct ActivateRefChild
{
    ObjectRefHandle hChild;
    float fDelay;
    ActivateRefChild() throw() : fDelay(0.0f) {}
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }
};


class ExtraActivateRefChildren : public BSExtraData
{
public:
    ExtraActivateRefChildren() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    BSSimpleList<ActivateRefChild*> ChildList;    // 0x18
    void* pad28;
};

class ExtraDataList;
extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList const* self, unsigned char acType) throw();  // ExtraDataList::GetExtraData

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    void AddActivateRefChild(TESObjectREFR* apChild);
};

static __forceinline BSSimpleList<ActivateRefChild*>* MakeNode(void* memory, ActivateRefChild* item) throw()
{
    BSSimpleList<ActivateRefChild*>* node = (BSSimpleList<ActivateRefChild*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x14008f080
void ExtraDataList::AddActivateRefChild(TESObjectREFR* apChild)
{
    if (apChild)
    {
        ScopedMemoryContext scope(0x5e);
        ExtraActivateRefChildren* pExtra = (ExtraActivateRefChildren*)ExtraDataList_GetExtraData(this, 0x53);
        if (!pExtra)
        {
            pExtra = new ExtraActivateRefChildren;
            AddExtra(pExtra);
        }
        bool bFound = false;
        ObjectRefHandle hchild = apChild->GetHandle();
        BSSimpleList<ActivateRefChild*>* head = &pExtra->ChildList;
        BSSimpleList<ActivateRefChild*>* node = head;
        while (node && (node->m_pkNext || node->m_item) && !bFound)
        {
            if (node->m_item->hChild.uiHandle == hchild.uiHandle)
                bFound = true;
            node = node->m_pkNext;
        }
        if (!bFound)
        {
            ActivateRefChild* pChild = new ActivateRefChild;
            pChild->hChild = hchild;
            if (head->m_item)
            {
                void* memory = MemoryManagerAllocate(0x10);
                BSSimpleList<ActivateRefChild*>* newNode = memory ? MakeNode(memory, head->m_item) : 0;
                newNode->m_pkNext = head->m_pkNext;
                head->m_pkNext = newNode;
            }
            head->m_item = pChild;
        }
    }
}
}   // namespace ns_ExtraDataList_AddActivateRefChild

// @f4 0x14008f400  shared/extradata/ExtraDataList.cpp:9882
namespace ns_ExtraDataList_SetActivateChildrenTimer {
extern "C" void* ExtraDataList_GetExtraData(void* owner, uint8_t type);

// src: reasoned name from the type lookup and float assignment
void SetType53ExtraDataValue(void* owner, float afTimer)
{
    void* extraData = ExtraDataList_GetExtraData(owner, 0x53);
    if (extraData)
        *reinterpret_cast<float*>(static_cast<char*>(extraData) + 0x28) = afTimer;
}
}   // namespace ns_ExtraDataList_SetActivateChildrenTimer

// @f4 0x14008f430  shared/extradata/ExtraDataList.cpp:9890
namespace ns_ExtraDataList_GetActivateChildrenTimer {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(const void* form, uint8_t type);
extern float real_bf800000;
}

// src: reasoned name from the extra-data type and fallback value
float GetExtraData53Float(const void* form)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(form, 0x53);
    if (extra)
        return *reinterpret_cast<const float*>(extra + 0x28);

    return real_bf800000;
}
}   // namespace ns_ExtraDataList_GetActivateChildrenTimer

// @f4 0x14008f460  shared/extradata/ExtraDataList.cpp:9592
namespace ns_ExtraDataList_GetOpenCloseActivateRef {
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

uint32_t* ExtraDataList_GetOpenCloseActivateRef(void* a1, uint32_t* out)
{
    *out = 0;
    void* p = ExtraDataList_GetExtraData(a1, 0x68);
    if (p) *out = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace ns_ExtraDataList_GetOpenCloseActivateRef

// @f4 0x14008f490  shared/extradata/ExtraDataList.cpp:9605
namespace ns_ExtraDataList_SetOpenCloseActivateRef {
// src: PC_PDB_2019 0x14008f490 (Shared/ExtraData/ExtraDataList.cpp)
// ExtraDataList::SetOpenCloseActivateRef: stores the handle of the reference that opens or closes this one in the
// list's ExtraOpenCloseActivateRef (creating it when missing), or removes that extra when the handle is not valid.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { uiHandle = arOther.uiHandle; return *this; }

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kOpenCloseActivateRef = 0x68
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    BSExtraData(EXTRA_DATA_TYPE aeType) : pNext(0), usFlags(0), eType((uint8_t)aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;      // 08
    uint16_t usFlags;        // 10
    uint8_t eType;           // 12
};

// src: PC_PDB_2019 (ExtraOpenCloseActivateRef)
class ExtraOpenCloseActivateRef : public BSExtraData
{
public:
    ExtraOpenCloseActivateRef() : BSExtraData(kOpenCloseActivateRef) {}
    virtual ~ExtraOpenCloseActivateRef();

    BSPointerHandle<TESObjectREFR> hActivateRef;   // 18
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR> ahRef) throw();

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x14008f490
void ExtraDataList::SetOpenCloseActivateRef(BSPointerHandle<TESObjectREFR> ahRef) throw()
{
    MemoryContextScope scope(0x5e);
    TESObjectREFR* pRef;
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
        pRef = spRef;
    }
    if (pRef)
    {
        ExtraOpenCloseActivateRef* pExtra = (ExtraOpenCloseActivateRef*)ExtraDataList_GetExtraData(this, kOpenCloseActivateRef);
        if (!pExtra)
        {
            pExtra = new ExtraOpenCloseActivateRef();
            AddExtra(pExtra);
        }
        pExtra->hActivateRef = ahRef;
    }
    else
    {
        RemoveExtra(kOpenCloseActivateRef);
    }
}
}   // namespace ns_ExtraDataList_SetOpenCloseActivateRef

// @f4 0x14008f5c0  shared/extradata/ExtraDataList.cpp:14756
namespace ns_ExtraDataList_GetSayToExtra {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSayToTopicInfo and the locked ExtraDataList lookup.
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list)
{
    const unsigned char sayToTopicInfoType = 0x71;
    return ExtraDataList_GetExtraData(list, sayToTopicInfoType);
}
}   // namespace ns_ExtraDataList_GetSayToExtra

// @f4 0x14008f5d0  shared/extradata/ExtraDataList.cpp:10774
namespace ns_ExtraDataList_GetLevCreaMultiplier {
extern "C" {
void* ExtraDataList_GetExtraData(void* owner, uint8_t type);
float ExtraLevCreaModifier_GetMultiplier_ExtraDataObjects(void* entry);
uint32_t ExtraLevCreaModifier_GetAllBelowForce(void* entry);
}

// src: reasoned name from the type-specific lookup and default outputs.
void GetType30EntryValues(void* owner, float* afOutMult, uint32_t* aeOutAllBelowForce)
{
    *afOutMult = 1.0f;
    *aeOutAllBelowForce = DEFAULT;
    void* entry = ExtraDataList_GetExtraData(owner, 0x1e);
    if (entry) {
        *afOutMult = ExtraLevCreaModifier_GetMultiplier_ExtraDataObjects(entry);
        *aeOutAllBelowForce = ExtraLevCreaModifier_GetAllBelowForce(entry);
    }
}
}   // namespace ns_ExtraDataList_GetLevCreaMultiplier

// @f4 0x14008f630  shared/extradata/ExtraDataList.cpp:10788
namespace ns_ExtraDataList_GetLevCreaModifier {
class ExtraDataList;
extern "C" {
    void* ExtraDataList_GetExtraData(void* a1, uint8_t type);
}

uint32_t ExtraDataList_GetLevCreaModifier(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x1e);
    if (p) return *(uint32_t*)((char*)p + 0x18);
    return 4;
}
}   // namespace ns_ExtraDataList_GetLevCreaModifier

// @f4 0x14008f660  shared/extradata/ExtraDataList.cpp:10795
namespace ns_ExtraDataList_SetLevCreaModifier {
// src: PC_PDB_2019 0x14008f660

struct MemoryManager;
class ExtraDataList;

// The level-modifier extra (type 0x1e) of a levelled creature.
class BSExtraData;
struct ExtraLevCreaModifier
{
    void* vtable;
    BSExtraData* next;
    uint8_t type;
    uint32_t flags;
    int32_t iModifier;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

ExtraLevCreaModifier* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);   // ExtraDataList::GetByType
bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);                    // ExtraDataList::RemoveExtra
void* ExtraDataList_AddExtra(ExtraDataList* list, ExtraLevCreaModifier* extra);    // ExtraDataList::AddExtra
ExtraLevCreaModifier* ExtraLevCreaModifier_ctor(void* memory);                        // ExtraLevCreaModifier::ExtraLevCreaModifier
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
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

enum { LEV_CREA_MODIFIER_NONE = 4 };

// Stores the levelled-creature modifier in the list, removing the record for the "none" value.
void ExtraDataList_SetLevCreaModifier(ExtraDataList* list, int32_t aiVal)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (aiVal != LEV_CREA_MODIFIER_NONE)
    {
        ExtraLevCreaModifier* extra = ExtraDataList_GetExtraData(list, 0x1e);
        if (extra)
        {
            extra->iModifier = aiVal;
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraLevCreaModifier));
            extra = memory ? ExtraLevCreaModifier_ctor(memory) : 0;
            extra->iModifier = aiVal;
            ExtraDataList_AddExtra(list, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, 0x1e);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetLevCreaModifier

// @f4 0x14008f740  shared/extradata/ExtraDataList.cpp:10819
namespace ns_ExtraDataList_SetNoRumors {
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

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Extra
{
    Extra* ExtraHasNoRumors_ctor(uint8_t value) throw(); // constructor

    uint8_t unk00[0x18];
    uint8_t value; // 0x18
    uint8_t unk19[7];
};

struct ExtraDataList
{
    Extra* ExtraDataList_GetExtraData(uint8_t type) throw();
    void             ExtraDataList_AddExtra(Extra* extra) throw();
    void             ExtraDataList_SetNoRumors(bool value);
};

// Sets the value of the owner's type-0x4D extra data, adding the extra data when it is missing.
void ExtraDataList::ExtraDataList_SetNoRumors(bool abVal)
{
    MemoryContextScope scope(0x5E);
    Extra* extra = ExtraDataList_GetExtraData(0x4D);
    if (extra)
    {
        extra->value = abVal;
    }
    else
    {
        Extra* created = static_cast<Extra*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(Extra), 0, false));
        ExtraDataList_AddExtra(created ? created->ExtraHasNoRumors_ctor(abVal) : NULL);
    }
}
}   // namespace ns_ExtraDataList_SetNoRumors

// @f4 0x14008f800  shared/extradata/ExtraDataList.cpp:10836
namespace ns_ExtraDataList_ClearRumorsExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNoRumors type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveNoRumorsExtraData(ExtraDataList* list)
{
    const unsigned char noRumorsType = 0x4d;
    return ExtraDataList_RemoveExtra_uchar(list, noRumorsType);
}
}   // namespace ns_ExtraDataList_ClearRumorsExtra

// @f4 0x14008f810  shared/extradata/ExtraDataList.cpp:10843
namespace ns_ExtraDataList_HasLevCreaCalced {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLeveledCreature type and the extra-data presence test.
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list)
{
    const unsigned char leveledCreatureType = 0x2d;
    return ExtraDataList_HasExtra(list, leveledCreatureType);
}
}   // namespace ns_ExtraDataList_HasLevCreaCalced

// @f4 0x14008f820  shared/extradata/ExtraDataList.cpp:10854
namespace ns_ExtraDataList_GetLevCreaOriginalBase {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLevCreaOriginalBase(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x2d);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetLevCreaOriginalBase

// @f4 0x14008f850  shared/extradata/ExtraDataList.cpp:10863
namespace ns_ExtraDataList_GetLevCreaTemplate {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLevCreaTemplate(void* a, uint32_t auiTemplateUseFlag)
{
    void* r = ExtraDataList_GetExtraData(a, 0x2d);
    if (r) return *(void**)((char*)r + (uint64_t)auiTemplateUseFlag * 8 + 0x20);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetLevCreaTemplate

// @f4 0x14008f990  shared/extradata/ExtraDataList.cpp:10897
namespace ns_ExtraDataList_GetDetachTime {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint32_t ExtraDataList_GetDetachTime(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xa);
    if (r) return *(uint32_t*)((char*)r + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetDetachTime

// @f4 0x14008f9c0  shared/extradata/ExtraDataList.cpp:10905
namespace ns_ExtraDataList_SetDetachTime {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Entry
{
    char pad00[0x18];
    uint32_t value;         // 0x18
    uint32_t pad1c;
};

struct ExtraDataList
{
    Entry* ExtraDataList_GetExtraData(uint8_t key) throw();
    void ExtraDataList_AddExtra(Entry* entry) throw();
    void ExtraDataList_RemoveExtra_uchar(uint8_t key) throw();

    void ExtraDataList_SetDetachTime(uint32_t value) throw();
};

Entry* ExtraDetachTime_ctor(Entry* self) throw();

void ExtraDataList::ExtraDataList_SetDetachTime(uint32_t aiTime) throw()
{
    ScopedMemoryContext scope(0x5e);
    if (aiTime != 0)
    {
        Entry* entry = ExtraDataList_GetExtraData(0xa);
        if (entry)
        {
            entry->value = aiTime;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            Entry* memory = (Entry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            Entry* node = memory ? ExtraDetachTime_ctor(memory) : 0;
            node->value = aiTime;
            ExtraDataList_AddExtra(node);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(0xa);
    }
}
}   // namespace ns_ExtraDataList_SetDetachTime

// @f4 0x14008fb90  shared/extradata/ExtraDataList.cpp:10762
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetSceneExtra(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x92);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}

// @f4 0x14008fbc0  shared/extradata/ExtraDataList.cpp:15714
namespace ns_ExtraDataList_AddBadPositionExtra {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    BSExtraData() throw() : next(0), pad10(0) {}
    virtual void v0();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraBadPosition : public BSExtraData
{
public:
    ExtraBadPosition() throw() { type = 0x93; }
    virtual void v0();
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void ExtraDataList_AddExtra(BSExtraData* node) throw();

    void AddBadPositionExtra() throw();
};

void ExtraDataList::AddBadPositionExtra() throw()
{
    ScopedMemoryContext scope(0x5e);
    if (!GetByType(0x93))
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
        BSExtraData* node = memory ? new (memory) ExtraBadPosition() : 0;
        ExtraDataList_AddExtra(node);
    }
}
}   // namespace ns_ExtraDataList_AddBadPositionExtra

// @f4 0x14008fc80  shared/extradata/ExtraDataList.cpp:15727
namespace ns_ExtraDataList_RemoveBadPositionExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kBadPosition type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveBadPositionExtraData(ExtraDataList* list)
{
    const unsigned char badPositionType = 0x93;
    return ExtraDataList_RemoveExtra_uchar(list, badPositionType);
}
}   // namespace ns_ExtraDataList_RemoveBadPositionExtra

// @f4 0x14008fc90  shared/extradata/ExtraDataList.cpp:15732
namespace ns_ExtraDataList_HasBadPosition {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kBadPosition type and the extra-data presence test.
bool ContainsBadPositionExtraData(const ExtraDataList* list)
{
    const unsigned char badPositionType = 0x93;
    return ExtraDataList_HasExtra(list, badPositionType);
}
}   // namespace ns_ExtraDataList_HasBadPosition

// @f4 0x14008fca0  shared/extradata/ExtraDataList.cpp:6307
namespace ns_ExtraDataList_GetPoisonExtra {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPoison and the locked ExtraDataList lookup.
BSExtraData* GetPoisonExtraData(const ExtraDataList* list)
{
    const unsigned char poisonType = 0x3e;
    return ExtraDataList_GetExtraData(list, poisonType);
}
}   // namespace ns_ExtraDataList_GetPoisonExtra

// @f4 0x14008fcb0  shared/extradata/ExtraDataList.cpp:6293
namespace ns_ExtraDataList_GetPoison {
class ExtraDataList;
class BSExtraData;
class AlchemyItem;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
AlchemyItem* ExtraPoison_QPoison(const BSExtraData* poison);

// src: CommonLibF4 kPoison and the caller that caches the applied poison.
AlchemyItem* GetAppliedPoison(const ExtraDataList* list)
{
    const unsigned char poisonType = 0x3e;
    BSExtraData* poison = ExtraDataList_GetExtraData(list, poisonType);
    return poison ? ExtraPoison_QPoison(poison) : 0;
}
}   // namespace ns_ExtraDataList_GetPoison

// @f4 0x14008fdf0  shared/extradata/ExtraDataList.cpp:6300
namespace ns_ExtraDataList_GetPoisonDoses {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint32_t ExtraDataList_GetPoisonDoses(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x3e);
    if (r) return *(uint32_t*)((char*)r + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetPoisonDoses

// @f4 0x14008fe20  shared/extradata/ExtraDataList.cpp:5929
namespace ns_ExtraDataList_GetSpellEffectLight {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* object, uint8_t type);
void REFR_LIGHT_operator_assign(void* output, const void* value);
}

// src: reasoned name
bool TryCopyType63Value(void* object, void* aLightOut)
{
    uint8_t* entry = ExtraDataList_GetExtraData(object, 0x3f);
    if (entry)
        REFR_LIGHT_operator_assign(aLightOut, entry + 0x18);
    return entry != 0;
}
}   // namespace ns_ExtraDataList_GetSpellEffectLight

// @f4 0x14008fe60  shared/extradata/ExtraDataList.cpp:6568
namespace ns_ExtraDataList_SetSpellEffectLight {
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

class NiLight;
struct REFR_LIGHT
{
    REFR_LIGHT& operator=(const REFR_LIGHT& other) throw();

    NiLight* spLight;      // 0x00
    BSLight* spBSLight;    // 0x08
    float fWantDimmer;  // 0x10
};

struct BSExtraData
{
    char pad00[0x12];
    uint8_t type;       // 0x12
    char pad13[0x5];
};

class ExtraLight : public BSExtraData
{
public:
    ExtraLight(const REFR_LIGHT& lightData) throw();

    REFR_LIGHT LightData;   // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    ExtraLight* SetSpellEffectLight(const REFR_LIGHT& arLightData);
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14008fe60
ExtraLight* ExtraDataList::SetSpellEffectLight(const REFR_LIGHT& arLightData)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLight* extra = (ExtraLight*)GetByType(0x3f);
    if (extra)
    {
        extra->LightData = arLightData;
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
        extra = memory ? new (memory) ExtraLight(arLightData) : 0;
        extra->type = 0x3f;
        ExtraDataList_AddExtra(this, extra);
    }
    return extra;
}
}   // namespace ns_ExtraDataList_SetSpellEffectLight

// @f4 0x14008ff50  shared/extradata/ExtraDataList.cpp:10997
namespace ns_ExtraDataList_GetSpawnContainer {
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
void* ExtraDataList_GetSpawnContainer(void* a, uint32_t* out)
{
    *out = BSUntypedPointerHandle_21_5_hNull;
    void* r = ExtraDataList_GetExtraData(a, 0x43);
    if (r) *out = *(uint32_t*)((char*)r + 0x18);
    return out;
}
}   // namespace ns_ExtraDataList_GetSpawnContainer

// @f4 0x14008ff90  shared/extradata/ExtraDataList.cpp:11010
namespace ns_ExtraDataList_SetSpawnContainer {
struct MemoryManager;
struct ExtraDataList;

struct ExtraReference
{
    const void* dispatch;
    ExtraReference* next;
    uint16_t flags;
    uint8_t type;
    uint32_t state;
    uint32_t handle;
};

extern __declspec(thread) int32_t etMemContextS;
extern const uint32_t BSUntypedPointerHandle_21_5_hNull;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraReference* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraReference* extra);
ExtraReference* ExtraSpawnContainer_ctor(void* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline ExtraReference* SetReferenceHandle(ExtraReference* extra, const uint32_t& handle)
{
    extra->handle = handle;
    return extra;
}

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

void ExtraDataList_SetSpawnContainer(ExtraDataList* list, const uint32_t& ahCont)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    const uint8_t recordType = 0x43;
    if (ahCont != BSUntypedPointerHandle_21_5_hNull)
    {
        ExtraReference* extra = ExtraDataList_GetExtraData(list, recordType);
        if (extra)
        {
            extra->handle = ahCont;
        }
        else
        {
            void* storage = AllocateExtra(sizeof(ExtraReference));
            ExtraDataList_AddExtra(list, SetReferenceHandle(storage ? ExtraSpawnContainer_ctor(storage) : 0, ahCont));
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, recordType);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetSpawnContainer

// @f4 0x140090080  shared/extradata/ExtraDataList.cpp:11034
namespace ns_ExtraDataList_GetAcousticParent {
class BSExtraData;
class ExtraDataList;
uint8_t * ExtraDataList_GetAcousticParent(uint8_t *self, uint8_t *a1);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint8_t * ExtraDataList_GetAcousticParent(uint8_t *self, uint8_t *a1)
{
    struct { uint32_t v; } w_v1;
    uint8_t *v2;

    w_v1.v = BSUntypedPointerHandle_21_5_hNull;
    v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0xbc)));
    if (v2 != (uint8_t *)0x0) {
        *(uint32_t *)a1 = *(uint32_t *)(v2 + 0x18);
        return a1;
    }
    *(uint32_t *)a1 = w_v1.v;
    return a1;
}
}   // namespace ns_ExtraDataList_GetAcousticParent

// @f4 0x1400901c0  shared/extradata/ExtraDataList.cpp:11069
namespace ns_ExtraDataList_GetEncounterZone {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetEncounterZone(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x70);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetEncounterZone

// @f4 0x140090360  shared/extradata/ExtraDataList.cpp:11105
namespace ns_ExtraDataList_GetLocation {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLocation(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x89);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetLocation

// @f4 0x140090470  shared/extradata/ExtraDataList.cpp:11132
namespace ns_ExtraDataList_GetEditorLocation {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetEditorLocation(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0xe);
    if (p)
        return *(void**)((char*)p + 0x30);
    return 0;
}
}   // namespace ns_ExtraDataList_GetEditorLocation

// @f4 0x1400905d0  shared/extradata/ExtraDataList.cpp:11159
namespace ns_ExtraDataList_GetEmittanceSource {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetEmittanceSource(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x63);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetEmittanceSource

// @f4 0x140090600  shared/extradata/ExtraDataList.cpp:11167
namespace ns_ExtraDataList_SetEmittanceSource {
class ExtraDataList;
class TESForm;
extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry* ExtraEmittanceSource_ctor(void* memory);
void ExtraDataList_AddExtra(void* owner, TagEntry* entry);
void ExtraDataList_RemoveExtra_uchar(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraDataList_SetEmittanceSource(ExtraDataList* owner, TESForm* apSource)
{
    AllocationContext scope;
    scope.Enter(0x5e);
    if (apSource) {
        TagEntry* entry = (TagEntry*)ExtraDataList_GetExtraData(owner, 0x63);
        if (entry) {
            entry->payload = apSource;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            TagEntry* created = memory ? ExtraEmittanceSource_ctor(memory) : 0;
            created->payload = apSource;
            ExtraDataList_AddExtra(owner, created);
        }
    } else {
        ExtraDataList_RemoveExtra_uchar(owner, 0x63);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetEmittanceSource

// @f4 0x1400906e0  shared/extradata/ExtraDataList.cpp:11191
namespace ns_ExtraDataList_GetMultiBoundRef {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetMultiBoundRef(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x60);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetMultiBoundRef

// @f4 0x140090710  shared/extradata/ExtraDataList.cpp:11199
namespace ns_ExtraDataList_SetMultiBoundRef {
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);


// src: RTTI
struct ExtraMultiBoundRef : BSExtraData
{
    TESObjectREFR* multiBoundRef;

    ExtraMultiBoundRef* ExtraMultiBoundRef_ctor();
};

class ExtraDataList
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type);
    void ExtraDataList_AddExtra(BSExtraData* data);
    void ExtraDataList_RemoveExtra_uchar(uint8_t type);

    void SetMultiBoundRef(TESObjectREFR* ref);
};

// Sets the multibound reference extra data, creating it when missing; a null reference removes it.
void ExtraDataList::SetMultiBoundRef(TESObjectREFR* apRef)
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x5e;
    if (apRef)
    {
        ExtraMultiBoundRef* extra = static_cast<ExtraMultiBoundRef*>(ExtraDataList_GetExtraData(0x60));
        if (extra)
        {
            extra->multiBoundRef = apRef;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(ExtraMultiBoundRef), 0, false);
            extra = memory ? static_cast<ExtraMultiBoundRef*>(memory)->ExtraMultiBoundRef_ctor() : 0;
            extra->multiBoundRef = apRef;
            ExtraDataList_AddExtra(extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(0x60);
    }
    etMemContextS = saved.value;
}
}   // namespace ns_ExtraDataList_SetMultiBoundRef

// @f4 0x1400907f0  shared/extradata/ExtraDataList.cpp:11223
namespace ns_ExtraDataList_GetMultiBoundData {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetMultiBoundData(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x5f);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetMultiBoundData

// @f4 0x140090820  shared/extradata/ExtraDataList.cpp:11231
namespace ns_ExtraDataList_SetMultiBoundData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void FreeDefaultAlignedAllocation(void* p) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    char pad00[0x18];
    void* value;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void ExtraDataList_AddExtra(BSExtraData* node) throw();
    void ExtraDataList_RemoveExtra_uchar(uint8_t key) throw();

    void SetMultiBoundData(void* value) throw();
};

BSExtraData* ExtraMultiBoundData_ctor(void* self) throw();

void ExtraDataList::SetMultiBoundData(void* apData) throw()
{
    ScopedMemoryContext scope(0x5e);
    if (apData != 0)
    {
        BSExtraData* extra = GetByType(0x5f);
        if (extra)
        {
            if (extra->value)
                FreeDefaultAlignedAllocation(extra->value);
            extra->value = apData;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            BSExtraData* node = memory ? ExtraMultiBoundData_ctor(memory) : 0;
            node->value = apData;
            ExtraDataList_AddExtra(node);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(0x5f);
    }
}
}   // namespace ns_ExtraDataList_SetMultiBoundData

// @f4 0x140090b10  shared/extradata/ExtraDataList.cpp:11290
namespace ns_ExtraDataList_GetOcclusionShape {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetOcclusionShape(ExtraDataList* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x6d);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetOcclusionShape

// @f4 0x140091060  shared/extradata/ExtraDataList.cpp:10171
namespace ns_ExtraDataList_GetLinkedPlaneRef {
void* ExtraDataList_GetExtraData(void*, uint8_t);

uint32_t* ExtraDataList_GetLinkedPlaneRef(void* self, uint32_t* out, int aiEdge)
{
    *out = 0;
    void* p = ExtraDataList_GetExtraData(self, 0x72);
    if (p) {
        uint32_t* arr = *(uint32_t**)((char*)p + 0x18);
        if (arr)
            *out = arr[aiEdge];
    }
    return out;
}
}   // namespace ns_ExtraDataList_GetLinkedPlaneRef

// @f4 0x1400911f0  shared/extradata/ExtraDataList.cpp:10165
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetOcclusionPlaneLinkedRefData(void* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x72);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}

// @f4 0x140091330  shared/extradata/ExtraDataList.cpp:10438
namespace ns_ExtraDataList_GetPortalLinkedRoomRef {
// src: reasoned name (reads the value at an index of a form's value list).

extern "C" void* ExtraDataList_GetExtraData(void* form, char type);

extern "C" int32_t BSUntypedPointerHandle_21_5_hNull;

struct ValueList
{
    uint8_t m_auPad00[0x18];
    int32_t* m_pValues;  // 0x18
};

int32_t* ExtraDataList_GetPortalLinkedRoomRef(void* form, int32_t* result, int32_t aiWhich)
{
    ValueList* list = (ValueList*)ExtraDataList_GetExtraData(form, 0x73);
    int32_t* value;
    if (list && list->m_pValues)
        value = &list->m_pValues[aiWhich];
    else
        value = &BSUntypedPointerHandle_21_5_hNull;
    *result = *value;
    return result;
}
}   // namespace ns_ExtraDataList_GetPortalLinkedRoomRef

// @f4 0x140091520  shared/extradata/ExtraDataList.cpp:10244
namespace ns_ExtraDataList_GetRoomLinkedRoomRefList {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetRoomLinkedRoomRefList(ExtraDataList* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return (char*)q + 0x10;
    }
    return 0;
}
}   // namespace ns_ExtraDataList_GetRoomLinkedRoomRefList

// @f4 0x140091680  shared/extradata/ExtraDataList.cpp:10304
namespace ns_ExtraDataList_GetRoomLinkedPortalRefList {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetRoomLinkedPortalRefList(ExtraDataList* arg)
{
    void* p = ExtraDataList_GetExtraData(arg, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return q;
    }
    return 0;
}
}   // namespace ns_ExtraDataList_GetRoomLinkedPortalRefList

// @f4 0x1400917c0  shared/extradata/ExtraDataList.cpp:10502
namespace ns_ExtraDataList_RemoveRoomLinkedPortalRef {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    char pad00[0x18];
    void* value;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void RemoveRoomLinkedPortalRef(void* target);
};

void BSSimpleList_Remove(void* value, void* target, uint64_t a, uint64_t b) throw();

void ExtraDataList::RemoveRoomLinkedPortalRef(void* ahRef)
{
    ScopedMemoryContext scope(0x5e);
    BSExtraData* extra = GetByType(0x77);
    if (extra && extra->value)
        BSSimpleList_Remove(extra->value, ahRef, 0, 0);
}
}   // namespace ns_ExtraDataList_RemoveRoomLinkedPortalRef

// @f4 0x140091920  shared/extradata/ExtraDataList.cpp:10514
namespace ns_ExtraDataList_GetRoomIsLinked {
class BSExtraData;
class ExtraDataList;
uint8_t ExtraDataList_GetRoomIsLinked(uint8_t *self,int *a2);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

uint8_t ExtraDataList_GetRoomIsLinked(uint8_t *self,int *ahRef)
{
    uint8_t *v1;
    int *v2;

    v1 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('w')));
    if ((v1 == (uint8_t *)0x0) || (*(int64_t *)(v1 + 0x18) == 0)) {
        return false;
    }
    v2 = (int *)(*(int64_t *)(v1 + 0x18) + 0x10);
    if (v2 != (int *)0x0) {
        do {
            if (*v2 == *ahRef) break;
            v2 = *(int **)(v2 + 2);
        } while (v2 != (int *)0x0);
    }
    return v2 != (int *)0x0;
}
}   // namespace ns_ExtraDataList_GetRoomIsLinked

// @f4 0x140091970  shared/extradata/ExtraDataList.cpp:10326
namespace ns_ExtraDataList_GetRoomIsMaster {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

bool ExtraDataList_GetRoomIsMaster(ExtraDataList* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        char* q = (char*)*(void**)((char*)p + 0x18);
        if (*(uint8_t*)(q + 0x20) == 0) {
            if (*(void**)(q + 0x18) != nullptr || *(uint32_t*)(q + 0x10) != 0)
                return false;
        }
    }
    return true;
}
}   // namespace ns_ExtraDataList_GetRoomIsMaster

// @f4 0x1400919b0  shared/extradata/ExtraDataList.cpp:10334
namespace ns_ExtraDataList_SetRoomIsMaster {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void ExtraDataList_SetRoomIsMaster(ExtraDataList* self, bool abValue)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        *(uint8_t*)((char*)q + 0x20) = (abValue != 0);
    }
}
}   // namespace ns_ExtraDataList_SetRoomIsMaster

// @f4 0x1400919e0  shared/extradata/ExtraDataList.cpp:10400
namespace ns_ExtraDataList_GetMasterRoom {
class ObjectRefHandle {
public:
    ObjectRefHandle() : value(0) {}

    uint32_t value;
};

struct ExtraRefChainData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t headHandle;
    uint32_t pad14;
    void* nextNode;
    uint8_t isTerminal;
};

struct ExtraRefChain {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ExtraRefChainData* data;
};

struct ScrapBTreeNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* firstChild;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t keyCount;
    uint32_t unk6C;
    uint64_t unk70;
    uint64_t unk78;
};

struct ScrapHandleSet {
    void* scrapHeap;
    uint32_t size;
    uint32_t capacity;
    ScrapBTreeNode* root;
    void* freeList;
};

class ExtraDataList {
public:
    // src: reasoned name
    ObjectRefHandle FindTerminalRefHandle();
};

extern ExtraRefChain* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
extern void BSTObjectArenaScrapAllocBase_ctor(ScrapHandleSet* set);
extern ScrapBTreeNode* BSTObjectArenaScrapAlloc_Allocate(ScrapHandleSet* set, uint32_t bytes);
extern ObjectRefHandle GetMasterRoomRecurse(ExtraDataList* list, ScrapHandleSet* visited);
extern void BSTBTreePolicy_dtor_BSPointerHandle(ScrapHandleSet* set);

// Walks the extra-data 0x77 reference chain with a scrap-allocated visited set
// and returns the first terminal reference handle, or an empty handle if none.
// src: reasoned name
ObjectRefHandle ExtraDataList::FindTerminalRefHandle() {
    ObjectRefHandle result;
    ExtraRefChain* extra = ExtraDataList_GetExtraData(this, 0x77);
    if (extra) {
        ExtraRefChainData* data = extra->data;
        if (!data->isTerminal && (data->nextNode != nullptr || data->headHandle != 0)) {
            ScrapHandleSet RoomsTouchedMap;
            BSTObjectArenaScrapAllocBase_ctor(&RoomsTouchedMap);
            RoomsTouchedMap.size = 0;
            RoomsTouchedMap.capacity = 8;
            RoomsTouchedMap.root = nullptr;
            RoomsTouchedMap.freeList = nullptr;
            ScrapBTreeNode* rootNode = BSTObjectArenaScrapAlloc_Allocate(&RoomsTouchedMap, 0x80);
            rootNode->keyCount = 0;
            rootNode->firstChild = nullptr;
            RoomsTouchedMap.root = rootNode;
            result = GetMasterRoomRecurse(this, &RoomsTouchedMap);
            BSTBTreePolicy_dtor_BSPointerHandle(&RoomsTouchedMap);
        }
    }
    return result;
}
}   // namespace ns_ExtraDataList_GetMasterRoom

// @f4 0x140091a90  shared/extradata/ExtraDataList.cpp:10289
namespace ns_ExtraDataList_GetRoomLightingTemplate {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetRoomLightingTemplate(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return *(void**)((char*)q + 0x28);
    }
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetRoomLightingTemplate

// @f4 0x140091ac0  shared/extradata/ExtraDataList.cpp:10296
namespace ns_ExtraDataList_GetRoomImageSpace {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetRoomImageSpace(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return *(void**)((char*)q + 0x30);
    }
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetRoomImageSpace

// @f4 0x140091d70  shared/extradata/ExtraDataList.cpp:10216
namespace ns_ExtraDataList_GetPortalLinkedRefData {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetPortalLinkedRefData(ExtraDataList* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x73);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetPortalLinkedRefData

// @f4 0x140091eb0  shared/extradata/ExtraDataList.cpp:10312
namespace ns_ExtraDataList_GetRoomLinkedRefData {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetRoomLinkedRefData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x77);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetRoomLinkedRefData

// @f4 0x140091fe0  shared/extradata/ExtraDataList.cpp:10611
namespace ns_ExtraDataList_GetCollisionData {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
void* ExtraDataList_GetCollisionData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x6e);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetCollisionData

// @f4 0x140092210  shared/extradata/ExtraDataList.cpp:11342
namespace ns_ExtraDataList_GetRadius {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetRadius(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x59);
    if (p)
        return *(float*)((char*)p + 0x18);
    return 0.0f;
}
}   // namespace ns_ExtraDataList_GetRadius

// @f4 0x140092430  shared/extradata/ExtraDataList.cpp:15549
namespace ns_ExtraDataList_GetLightFOV {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightFOV(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x18);
    return 0.0f;
}
}   // namespace ns_ExtraDataList_GetLightFOV

// @f4 0x140092660  shared/extradata/ExtraDataList.cpp:15578
namespace ns_ExtraDataList_GetLightFade {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightFade(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x1c);
    return 0.0f;
}
}   // namespace ns_ExtraDataList_GetLightFade

// @f4 0x140092890  shared/extradata/ExtraDataList.cpp:15607
namespace ns_ExtraDataList_GetLightEndDistanceCap {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightEndDistanceCap(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x20);
    return 0.0f;
}
}   // namespace ns_ExtraDataList_GetLightEndDistanceCap

// @f4 0x140092ac0  shared/extradata/ExtraDataList.cpp:15636
namespace ns_ExtraDataList_GetLightShadowDepthBias {
class ExtraDataList;
extern float real_3f800000;
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightShadowDepthBias(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x24);
    return real_3f800000;
}
}   // namespace ns_ExtraDataList_GetLightShadowDepthBias

// @f4 0x140092cf0  shared/extradata/ExtraDataList.cpp:15669
namespace ns_ExtraDataList_GetLightSpotNearClip {
class ExtraDataList;
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightSpotNearClip(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x28);
    return 0.0f;
}
}   // namespace ns_ExtraDataList_GetLightSpotNearClip

// @f4 0x140092f20  shared/extradata/ExtraDataList.cpp:15702
void* ExtraDataList_GetExtraData(void*, uint8_t);
float ExtraDataList_GetLightVolumetricIntensity(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x2c);
    return 0.0f;
}

// @f4 0x140092f50  shared/extradata/ExtraDataList.cpp:9898
namespace ns_ExtraDataList_GetReflectedRefs {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetReflectedRefs(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x61);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetReflectedRefs

// @f4 0x140092f80  shared/extradata/ExtraDataList.cpp:9907
namespace ns_ExtraDataList_GetReflectorRefs {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetReflectorRefs(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x62);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetReflectorRefs

// @f4 0x140093250  shared/extradata/ExtraDataList.cpp:9969
namespace ns_ExtraDataList_RemoveAllReflectedByRefs {
extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};


struct ReflectedByArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct ExtraReflectedBy : public BSExtraData
{
    ReflectedByArray aRefs;
};

extern "C" {
BSExtraData* ExtraDataList_GetExtraData(void* list, uint8_t type);
void BSTArrayHeapAllocator_Deallocate(void* alloc);
}

class ExtraDataList
{
public:
    void RemoveAllReflectedByRefs();
};

// src: PC_PDB_2019 0x140093250
void ExtraDataList::RemoveAllReflectedByRefs()
{
    MemoryContextGuard guard;
    guard.Enter(0x5e);

    ExtraReflectedBy* pExtra = static_cast<ExtraReflectedBy*>(ExtraDataList_GetExtraData(this, 0x62));
    if (pExtra)
    {
        ReflectedByArray* pArray = &pExtra->aRefs;
        if (pArray && pArray->data != 0)
        {
            BSTArrayHeapAllocator_Deallocate(pArray);
            pArray->size = 0;
        }
    }

    guard.Leave();
}
}   // namespace ns_ExtraDataList_RemoveAllReflectedByRefs

// @f4 0x1400932e0  shared/extradata/ExtraDataList.cpp:9980
namespace ns_ExtraDataList_GetWaterLightRefs {

// Interface implemented by the extra-data entry of type 0x80.
class ExtraDataInterface
{
public:
    virtual ~ExtraDataInterface();
};

// The extra-data entry of type 0x80.
class TypedExtraData : public BSExtraData, public ExtraDataInterface
{
};

struct ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

// Returns the interface of the list's type-0x80 entry, or null.
ExtraDataInterface* ExtraDataList_GetWaterLightRefs(ExtraDataList* list)
{
    return static_cast<TypedExtraData*>(ExtraDataList_GetExtraData(list, 0x80));
}
}   // namespace ns_ExtraDataList_GetWaterLightRefs

// @f4 0x140093310  shared/extradata/ExtraDataList.cpp:9989
namespace ns_ExtraDataList_GetLitWaterRefs {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetLitWaterRefs(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x81);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetLitWaterRefs

// @f4 0x140093340  shared/extradata/ExtraDataList.cpp:9997
namespace ns_ExtraDataList_SetWaterLightRef {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

static void ensureMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

template <class T> struct BSSimpleList {
  T item;
  BSSimpleList *next;
  BSSimpleList(T entry = 0) : item(entry), next(0) {}

  static void *operator new(size_t n) throw() {
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, false);
  }
  bool contains(T entry) const {
    for (const BSSimpleList *node = this; node; node = node->next)
      if (node->item == entry)
        return true;
    return false;
  }
};
typedef BSSimpleList<TESObjectREFR *> WaterLights;
struct BSExtraData {
  BSExtraData *next;
  unsigned short flags;
  unsigned char type;
  BSExtraData(unsigned char kind) : next(0), flags(0), type(kind) {}
  virtual ~BSExtraData();
};
struct ExtraWaterLightRefs : BSExtraData {
  WaterLights lights;
  ExtraWaterLightRefs() : BSExtraData(128) {}
  virtual ~ExtraWaterLightRefs();
  static void *operator new(size_t n) throw() {
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, false);
  }
};
struct ExtraDataList {
  BSExtraData *ExtraDataList_GetExtraData(unsigned char kind);
  void AddExtra(BSExtraData *item);
    void SetWaterLightRef(TESObjectREFR *light, bool add);
};
extern void BSSimpleList_TESObjectREFR_Remove(WaterLights *, TESObjectREFR *const &, bool, bool);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  void restore() { etMemContextS = previous; }
};
void ExtraDataList::SetWaterLightRef(TESObjectREFR *apRef, bool bValue) {
  TESObjectREFR *entry = apRef;
  MemoryContext context(94);
  ExtraWaterLightRefs *extra =
      static_cast<ExtraWaterLightRefs *>(ExtraDataList_GetExtraData(128));
  if (extra) {
    WaterLights *existing = &extra->lights;
    if (bValue) {
      if (!existing->contains(entry)) {
        WaterLights *head = existing;
        if (entry) {
          if (head->item) {
            ensureMemoryManager();
            WaterLights *displaced = new WaterLights(head->item);
            displaced->next = head->next;
            head->next = displaced;
            head->item = entry;
          } else {
            head->item = entry;
          }
        }
      }
    } else {
      BSSimpleList_TESObjectREFR_Remove(existing, apRef, false, false);
    }
  } else if (bValue) {
    ensureMemoryManager();
    extra = new ExtraWaterLightRefs;
    AddExtra(extra);
    WaterLights *head = &extra->lights;
    if (entry) {
      if (head->item) {
        ensureMemoryManager();
        WaterLights *displaced = new WaterLights(head->item);
        displaced->next = head->next;
        head->next = displaced;
        head->item = entry;
      } else {
        head->item = entry;
      }
    }
  }
  context.restore();
}
}   // namespace ns_ExtraDataList_SetWaterLightRef

// @f4 0x1400937e0  shared/extradata/ExtraDataList.cpp:10058
namespace ns_ExtraDataList_RemoveAllLitWaterRefs {
// src: PC_PDB_2019 0x1400937e0
// ExtraDataList::RemoveAllLitWaterRefs -- release every water reference held in
// the extra data of type 0x81, freeing the chained list nodes.

typedef BSSimpleList<TESObjectREFR*> WaterRefList;

struct BSExtraData;

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char type);
    void RemoveAllLitWaterRefs();
};

struct BSExtraData {
    char pad[0x18];
    WaterRefList refs;
};

extern __declspec(thread) int etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESObjectREFR_RemoveAll(void* list, void* cb, void* ctx);
void MemoryManager_UpdateInitState(char* manager, unsigned int* fence);
void MemoryManager_Deallocate(char* manager, void* block, bool zero);

struct TlsSavedValue {
    int value;
};

void ExtraDataList::RemoveAllLitWaterRefs()
{
    TlsSavedValue saved;
    saved.value = etMemContextS;
    etMemContextS = 0x5e;

    BSExtraData* const extra = GetByType(0x81);
    if (extra) {
        WaterRefList* const list = &extra->refs;
        if (list) {
            while (list->m_pkNext) {
                WaterRefList* const next = list->m_pkNext->m_pkNext;
                list->m_pkNext->m_pkNext = 0;
                if (WaterRefList* const node = list->m_pkNext) {
                    BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, node, false);
                }
                list->m_pkNext = next;
            }
            list->m_item = 0;
        }
    }
    etMemContextS = saved.value;
}
}   // namespace ns_ExtraDataList_RemoveAllLitWaterRefs

// @f4 0x140093a10  shared/extradata/ExtraDataList.cpp:10093
namespace ns_ExtraDataList_GetPrimitive {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetPrimitive(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x67);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetPrimitive

// @f4 0x140093b50  shared/extradata/ExtraDataList.cpp:10128
namespace ns_ExtraDataList_GetPatrolRefData {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetPatrolRefData(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x6b);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetPatrolRefData

// @f4 0x140093b90  shared/extradata/ExtraDataList.cpp:10618
namespace ns_ExtraDataList_SetActorPackageData {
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

class ActorPackageData;

class BSExtraData
{
public:
    explicit BSExtraData(uint8_t extraType) throw() : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData() throw();

    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
};

class ExtraPackageData : public BSExtraData
{
public:
    ExtraPackageData(ActorPackageData* data) throw() : BSExtraData(0x6c), packageData(data) {}
    virtual ~ExtraPackageData() throw();

    ActorPackageData* packageData;   // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    void SetActorPackageData(ActorPackageData* apData) throw();
};

// src: PC_PDB_2019 0x140093b90
void ExtraDataList::SetActorPackageData(ActorPackageData* apData) throw()
{
    ScopedMemoryContext scope(0x5e);
    BSExtraData* extra = GetExtraData(0x6c);
    if (extra)
    {
        ((ExtraPackageData*)extra)->packageData = apData;
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraPackageData(apData) : 0;
        AddExtra(extra);
    }
}
}   // namespace ns_ExtraDataList_SetActorPackageData

// @f4 0x140093c70  shared/extradata/ExtraDataList.cpp:10634
namespace ns_ExtraDataList_GetActorPackageData {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetActorPackageData(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x6c);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetActorPackageData

// @f4 0x140093ca0  shared/extradata/ExtraDataList.cpp:10641
namespace ns_ExtraDataList_RemoveActorPackageData {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackageData type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemovePackageDataExtraData(ExtraDataList* list)
{
    const unsigned char packageDataType = 0x6c;
    return ExtraDataList_RemoveExtra_uchar(list, packageDataType);
}
}   // namespace ns_ExtraDataList_RemoveActorPackageData

// @f4 0x140093f60  shared/extradata/ExtraDataList.cpp:14779
namespace ns_ExtraDataList_SetExtraSayToTopicOnExtra {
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


class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo() throw();
    void SetTopic(TESTopic* apTopic) throw();
    char pad18[0x68 - 0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetExtraSayToTopicOnExtra(TESTopic* apTopic);
};

// src: PC_PDB_2019 0x140093f60
void ExtraDataList::SetExtraSayToTopicOnExtra(TESTopic* apTopic)
{
    ScopedMemoryContext scope(0x5e);
    if (!apTopic)
    {
        RemoveExtra(0x71);
    }
    else
    {
        ExtraSayToTopicInfo* extra = (ExtraSayToTopicInfo*)GetExtraData(0x71);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x68, 0, false);
            extra = memory ? new (memory) ExtraSayToTopicInfo() : 0;
            AddExtra(extra);
        }
        extra->SetTopic(apTopic);
    }
}
}   // namespace ns_ExtraDataList_SetExtraSayToTopicOnExtra

// @f4 0x140094050  shared/extradata/ExtraDataList.cpp:14731
namespace ns_ExtraDataList_GetExtraSayToTopic {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetExtraSayToTopic(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x71);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetExtraSayToTopic

// @f4 0x140094080  shared/extradata/ExtraDataList.cpp:14741
namespace ns_ExtraDataList_GetExtraSayToTopicDialogueItem {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x71);
    if (r) return *(void**)((char*)r + 0x20);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetExtraSayToTopicDialogueItem

// @f4 0x1400940b0  shared/extradata/ExtraDataList.cpp:14797
namespace ns_ExtraDataList_GetExtraSayToTopicInfo {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetExtraSayToTopicInfo(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x71);
    if (r) {
        void* p = *(void**)((char*)r + 0x20);
        if (p) return *(void**)((char*)p + 0x18);
    }
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetExtraSayToTopicInfo

// @f4 0x1400940e0  shared/extradata/ExtraDataList.cpp:14766
namespace ns_ExtraDataList_SetExtraSayToTopicSoundID {
struct MemoryManager;
struct ExtraDataList;

struct DialogueTopic;
struct DialogueTopicInfo;

struct ExtraSayToTopicInfo {
    const void* dispatch;
    ExtraSayToTopicInfo* next;
    uint16_t extraFlags;
    uint8_t type;
    uint64_t dialogueState;
    DialogueTopic* topic;
    BGSDialogueBranch* response;
    int32_t responseIndex;
    uint16_t responseFlags;
    DialogueTopicInfo* topicInfo;
    Actor* speaker;
    Actor* listener;
    bool started;
    bool enabled;
    uint32_t playbackState;
    NiControllerSequence* voice;
    void* subtitle;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraSayToTopicInfo* ExtraDataList_GetExtraData(ExtraDataList*, uint8_t);
void ExtraDataList_AddExtra(ExtraDataList*, ExtraSayToTopicInfo*);
ExtraSayToTopicInfo* ExtraSayToTopicInfo_ctor_ExtraDataObjects(void*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() const { etMemContextS = previous; }
};

void ExtraDataList_SetExtraSayToTopicSoundID(ExtraDataList* list, uint32_t aSoundID)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraSayToTopicInfo* extra = ExtraDataList_GetExtraData(list, 0x71);
    if (!extra) {
        void* memory = AllocateExtra(sizeof(ExtraSayToTopicInfo));
        ExtraSayToTopicInfo* added = memory ? ExtraSayToTopicInfo_ctor_ExtraDataObjects(memory) : nullptr;
        ExtraDataList_AddExtra(list, added);
        added->playbackState = aSoundID;
    } else {
        extra->playbackState = aSoundID;
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetExtraSayToTopicSoundID

// @f4 0x1400943f0  shared/extradata/ExtraDataList.cpp:14967
namespace ns_ExtraDataList_GetOrCreateExtraFollowerSwimBreadcrumbs {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();

class ExtraDataList;
class BSExtraData;
class ExtraFollowerSwimBreadcrumbs;

extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type) throw();
extern ExtraFollowerSwimBreadcrumbs* ExtraFollowerSwimBreadcrumbs_ctor(void* storage) throw();
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList {
public:
    ExtraFollowerSwimBreadcrumbs* GetOrCreateExtraFollowerSwimBreadcrumbs();
};

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x1400943f0
ExtraFollowerSwimBreadcrumbs* ExtraDataList::GetOrCreateExtraFollowerSwimBreadcrumbs()
{
    ScopedMemoryContext context(0x5e);

    BSExtraData* result = ExtraDataList_GetExtraData(this, 0x87);
    if (result == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
        ExtraFollowerSwimBreadcrumbs* extra;
        if (storage != nullptr)
            extra = ExtraFollowerSwimBreadcrumbs_ctor(storage);
        else
            extra = nullptr;

        ExtraDataList_AddExtra(this, (BSExtraData*)extra);
        result = (BSExtraData*)extra;
    }

    return (ExtraFollowerSwimBreadcrumbs*)result;
}
}   // namespace ns_ExtraDataList_GetOrCreateExtraFollowerSwimBreadcrumbs

// @f4 0x1400944c0  shared/extradata/ExtraDataList.cpp:14988
namespace ns_ExtraDataList_RemoveFollowerSwimBreadcrumbs {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 follower record types and the conditional removal call.
bool RemoveFollowerIfSwimBreadcrumbsPresent(ExtraDataList* list)
{
    const unsigned char swimBreadcrumbsType = 0x87;
    const unsigned char followerType = 0x1d;
    return ExtraDataList_GetExtraData(list, swimBreadcrumbsType)
        ? ExtraDataList_RemoveExtra_uchar(list, followerType)
        : false;
}
}   // namespace ns_ExtraDataList_RemoveFollowerSwimBreadcrumbs

// @f4 0x1400944f0  shared/extradata/ExtraDataList.cpp:10964
namespace ns_ExtraDataList_GetNorthRotation {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
float ExtraDataList_GetNorthRotation(ExtraDataList* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0x42);
    if (r) return *(float*)((char*)r + 0x18);
    return 0.0f;
}
}   // namespace ns_ExtraDataList_GetNorthRotation

// @f4 0x140094600  shared/extradata/ExtraDataList.cpp:10930
namespace ns_ExtraDataList_GetSeenData {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetSeenData(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 5);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetSeenData

// @f4 0x140094750  shared/extradata/ExtraDataList.cpp:7126
namespace ns_ExtraDataList_RemoveScriptedAnimDependentRefr {
class ExtraDataList;
// src: RTTI / symbols in the executable
extern "C" void*  ExtraDataList_GetExtraData(void* self, uint8_t type);
extern "C" void*  TESObjectREFR_GetHandle(void* self, void* out);
extern "C" bool   ExtraScriptedAnimDependence_RemoveScriptedDependentManager(void* self, void* out);
extern "C" void   BSReadWriteLock_LockForWrite(void* self);
extern "C" void*  BaseExtraList_UnlinkExtra(void* self, uint8_t type);
extern "C" void   BSReadWriteLock_UnlockWrite(void* self);

struct Handle { uint64_t w; };

void ExtraDataList_RemoveScriptedAnimDependentRefr(ExtraDataList* list, void* arRefr)
{
    void* extra = ExtraDataList_GetExtraData(list, 0xaf);
    if (!extra)
        return;
    Handle refrHandle;
    TESObjectREFR_GetHandle(arRefr, &refrHandle);
    if (!ExtraScriptedAnimDependence_RemoveScriptedDependentManager(extra, &refrHandle))
        return;
    void* lock = (char*)list + 0x20;
    BSReadWriteLock_LockForWrite(lock);
    uint8_t type = *(uint8_t*)((char*)extra + 0x12);
    void* unlinked = BaseExtraList_UnlinkExtra((char*)list + 8, type);
    if (unlinked) {
        delete reinterpret_cast<BSExtraData*>(unlinked);
    }
    if (lock)
        BSReadWriteLock_UnlockWrite(lock);
}
}   // namespace ns_ExtraDataList_RemoveScriptedAnimDependentRefr

// @f4 0x140094810  shared/extradata/ExtraDataList.cpp:7148
namespace ns_ExtraDataList_RemoveLightPtr {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLight type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveLightExtraData(ExtraDataList* list)
{
    const unsigned char lightType = 0x29;
    return ExtraDataList_RemoveExtra_uchar(list, lightType);
}
}   // namespace ns_ExtraDataList_RemoveLightPtr

// @f4 0x140094820  shared/extradata/ExtraDataList.cpp:7153
namespace ns_ExtraDataList_RemoveSpellEffectLightPtr {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kMagicLight type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveMagicLightExtraData(ExtraDataList* list)
{
    const unsigned char magicLightType = 0x3f;
    return ExtraDataList_RemoveExtra_uchar(list, magicLightType);
}
}   // namespace ns_ExtraDataList_RemoveSpellEffectLightPtr

// @f4 0x140094830  shared/extradata/ExtraDataList.cpp:7158
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLock type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveLockExtraData(ExtraDataList* list)
{
    const unsigned char lockType = 0x2a;
    return ExtraDataList_RemoveExtra_uchar(list, lockType);
}

// @f4 0x140094840  shared/extradata/ExtraDataList.cpp:7163
namespace ns_ExtraDataList_RemoveTeleportPtr {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTeleport type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveTeleportExtraData(ExtraDataList* list)
{
    const unsigned char teleportType = 0x2b;
    return ExtraDataList_RemoveExtra_uchar(list, teleportType);
}
}   // namespace ns_ExtraDataList_RemoveTeleportPtr

// @f4 0x140094850  shared/extradata/ExtraDataList.cpp:7168
namespace ns_ExtraDataList_RemoveActionPtr {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kAction type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveActionExtraData(ExtraDataList* list)
{
    const unsigned char actionType = 0xd;
    return ExtraDataList_RemoveExtra_uchar(list, actionType);
}
}   // namespace ns_ExtraDataList_RemoveActionPtr

// @f4 0x140094860  shared/extradata/ExtraDataList.cpp:7173
namespace ns_ExtraDataList_RemoveOwnership {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 ownership type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveOwnershipExtraData(ExtraDataList* list)
{
    const unsigned char ownershipType = 0x21;
    return ExtraDataList_RemoveExtra_uchar(list, ownershipType);
}
}   // namespace ns_ExtraDataList_RemoveOwnership

// @f4 0x140094870  shared/extradata/ExtraDataList.cpp:7178
namespace ns_ExtraDataList_RemoveGlobal {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 global type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveGlobalExtraData(ExtraDataList* list)
{
    const unsigned char globalType = 0x22;
    return ExtraDataList_RemoveExtra_uchar(list, globalType);
}
}   // namespace ns_ExtraDataList_RemoveGlobal

// @f4 0x140094880  shared/extradata/ExtraDataList.cpp:7183
namespace ns_ExtraDataList_RemoveRank {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 rank type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveRankExtraData(ExtraDataList* list)
{
    const unsigned char rankType = 0x23;
    return ExtraDataList_RemoveExtra_uchar(list, rankType);
}
}   // namespace ns_ExtraDataList_RemoveRank

// @f4 0x140094890  shared/extradata/ExtraDataList.cpp:7230
namespace ns_ExtraDataList_RemoveGhost {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kGhost type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveGhostExtraData(ExtraDataList* list)
{
    const unsigned char ghostType = 0x1f;
    return ExtraDataList_RemoveExtra_uchar(list, ghostType);
}
}   // namespace ns_ExtraDataList_RemoveGhost

// @f4 0x1400948a0  shared/extradata/ExtraDataList.cpp:7189
namespace ns_ExtraDataList_RemoveHealth {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 health type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveHealthExtraData(ExtraDataList* list)
{
    const unsigned char healthType = 0x25;
    return ExtraDataList_RemoveExtra_uchar(list, healthType);
}
}   // namespace ns_ExtraDataList_RemoveHealth

// @f4 0x1400948b0  shared/extradata/ExtraDataList.cpp:7195
namespace ns_ExtraDataList_RemoveCount {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCount type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveCountExtraData(ExtraDataList* list)
{
    const unsigned char countType = 0x24;
    return ExtraDataList_RemoveExtra_uchar(list, countType);
}
}   // namespace ns_ExtraDataList_RemoveCount

// @f4 0x1400948c0  shared/extradata/ExtraDataList.cpp:7200
namespace ns_ExtraDataList_RemoveTimeLeft {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTimeLeft type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveTimeLeftExtraData(ExtraDataList* list)
{
    const unsigned char timeLeftType = 0x27;
    return ExtraDataList_RemoveExtra_uchar(list, timeLeftType);
}
}   // namespace ns_ExtraDataList_RemoveTimeLeft

// @f4 0x1400948d0  shared/extradata/ExtraDataList.cpp:7205
namespace ns_ExtraDataList_RemoveCharge {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCharge type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveChargeExtraData(ExtraDataList* list)
{
    const unsigned char chargeType = 0x28;
    return ExtraDataList_RemoveExtra_uchar(list, chargeType);
}
}   // namespace ns_ExtraDataList_RemoveCharge

// @f4 0x1400948e0  shared/extradata/ExtraDataList.cpp:7210
namespace ns_ExtraDataList_RemovePoison {
struct BSExtraData
{
    const void* const* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;

    void Delete()
    {
        typedef void (*DeletingDestructor)(BSExtraData* record, uint32_t flags);
        reinterpret_cast<DeletingDestructor>(vtable[0])(this, 1);
    }
};

struct CountedExtraData : BSExtraData
{
    uint32_t count;

    void Decrement()
    {
        if (count)
            --count;
    }
};

struct BaseExtraList
{
    BSExtraData* pHead;
    BSExtraData** ppTail;
    const uint8_t* pFlags;
};


struct ExtraDataList
{
    uint32_t references;
    BaseExtraList records;
    ReadWriteLock lock;
    void RemovePoison();
};

extern __declspec(thread) int32_t etMemContextS;

CountedExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* records, uint8_t type);
void BSReadWriteLock_LockForWrite(ReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(ReadWriteLock* lock);

struct WriteScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& resource)
    {
        lock = &resource;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ExtraDataList::RemovePoison()
{
    AllocationContextScope allocationScope;
    allocationScope.Enter(0x5e);

    CountedExtraData* record = ExtraDataList_GetExtraData(this, 0x3e);
    if (record)
    {
        record->Decrement();
        if (record->count == 0)
        {
            WriteScope scope;
            scope.Enter(lock);
            BSExtraData* removed = BaseExtraList_UnlinkExtra(&records, record->cEtype);
            if (removed)
                removed->Delete();
            scope.Leave();
        }
    }
    allocationScope.Leave();
}
}   // namespace ns_ExtraDataList_RemovePoison

// @f4 0x1400949e0  shared/extradata/ExtraDataList.cpp:7247
namespace ns_ExtraDataList_RemovePackageStartLocation {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackagesStartLoc type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemovePackagesStartLocExtraData(ExtraDataList* list)
{
    const unsigned char packagesStartLocType = 0x18;
    return ExtraDataList_RemoveExtra_uchar(list, packagesStartLocType);
}
}   // namespace ns_ExtraDataList_RemovePackageStartLocation

// @f4 0x1400949f0  shared/extradata/ExtraDataList.cpp:7904
namespace ns_ExtraDataList_RemoveReferenceHandle {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kReferenceHandle type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveReferenceHandleExtraData(ExtraDataList* list)
{
    const unsigned char referenceHandleType = 0x1c;
    return ExtraDataList_RemoveExtra_uchar(list, referenceHandleType);
}
}   // namespace ns_ExtraDataList_RemoveReferenceHandle

// @f4 0x140094a00  shared/extradata/ExtraDataList.cpp:8009
namespace ns_ExtraDataList_RemovePackageExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPackage type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemovePackageExtraData(ExtraDataList* list)
{
    const unsigned char packageType = 0x19;
    return ExtraDataList_RemoveExtra_uchar(list, packageType);
}
}   // namespace ns_ExtraDataList_RemovePackageExtra

// @f4 0x140094a10  shared/extradata/ExtraDataList.cpp:8048
namespace ns_ExtraDataList_RemoveTrespassPackage {
struct ExtraDataList;

void *ExtraDataList_UnlinkExtra(ExtraDataList *owner, char kind);
void TESPackage_SetIsCreated(void *object, char flag);

struct ExtraTresPassPackage
{
    virtual ~ExtraTresPassPackage();

    void *pNext;
    void *unk10;
    void *pPack;
};

struct ExtraDataList
{
    void *unk00;
    void RemoveTrespassPackage();
};

void ExtraDataList::RemoveTrespassPackage()
{
    ExtraTresPassPackage *entry = (ExtraTresPassPackage *)ExtraDataList_UnlinkExtra(this, 0x1A);
    if (entry)
    {
        TESPackage_SetIsCreated(entry->pPack, 1);
        entry->pPack = 0;
        delete entry;
    }
}
}   // namespace ns_ExtraDataList_RemoveTrespassPackage

// @f4 0x140094a60  shared/extradata/ExtraDataList.cpp:8099
namespace ns_ExtraDataList_RemovePlayerCrimeListExtra {
struct Owner;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, bool aligned);

struct CrimeNode;
struct Object;

struct CrimeNode {
    Crime* crime;
    CrimeNode* next;
};

struct ExtraPlayerCrimeList {
    virtual void unk00(uint32_t flags);
    uint8_t unk08[0x10];
    CrimeNode* pCrime;
};


struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};
void* ExtraDataList_UnlinkExtra(Owner*, char);
Crime* AIProcess_GetCrimeReaction(AIProcess* process);
void AIProcess_SetCrimeReaction(AIProcess* process, Crime* crime);
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* handle, Actor* actor);
void Crime_RemoveActorKnowList(Crime* crime, const uint32_t* handle);
void BSSimpleList_Crime_dtor(CrimeNode* node);

static inline void FreeCrimeNode(CrimeNode* node)
{
    if (node)
    {
        BSSimpleList_Crime_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}

void ExtraDataList_RemovePlayerCrimeListExtra(Object* list, Actor* apActor)
{
    ExtraPlayerCrimeList* extra = reinterpret_cast<ExtraPlayerCrimeList*>(ExtraDataList_UnlinkExtra(reinterpret_cast<Owner*>(list), 0x34));
    if (extra)
    {
        if (extra->pCrime)
        {
            AllocationContextScope scope;
            scope.Enter(0x5e);

            CrimeNode* node = extra->pCrime;
            while (node)
            {
                Crime* crime = node->crime;
                if (!crime)
                    break;
                if (apActor)
                {
                    if (apActor->pCurrentProcess && AIProcess_GetCrimeReaction(apActor->pCurrentProcess) == crime)
                        AIProcess_SetCrimeReaction(apActor->pCurrentProcess, 0);
                    uint32_t handle;
                    if ((apActor->m_uiRefCount & 0x3ff) == 0)
                        handle = BSUntypedPointerHandle_21_5_hNull;
                    else
                        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, apActor);
                    Crime_RemoveActorKnowList(crime, &handle);
                }
                node = node->next;
            }

            CrimeNode* head = extra->pCrime;
            while (head->next != 0)
            {
                CrimeNode* after = head->next->next;
                head->next->next = 0;
                FreeCrimeNode(head->next);
                head->next = after;
            }
            head->crime = 0;
            FreeCrimeNode(extra->pCrime);
            extra->pCrime = 0;

            scope.Leave();
        }
        extra->unk00(1);
    }
}
}   // namespace ns_ExtraDataList_RemovePlayerCrimeListExtra

// @f4 0x140094c30  shared/extradata/ExtraDataList.cpp:8133
namespace ns_ExtraDataList_RemoveLevelItemExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLevelItem type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveLevelItemExtraData(ExtraDataList* list)
{
    const unsigned char levelItemType = 0x2e;
    return ExtraDataList_RemoveExtra_uchar(list, levelItemType);
}
}   // namespace ns_ExtraDataList_RemoveLevelItemExtra

// @f4 0x140094c40  shared/extradata/ExtraDataList.cpp:8138
namespace ns_ExtraDataList_RemoveOutfitItemExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kOutfitItem type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveOutfitItemExtraData(ExtraDataList* list)
{
    const unsigned char outfitItemType = 0x8e;
    return ExtraDataList_RemoveExtra_uchar(list, outfitItemType);
}
}   // namespace ns_ExtraDataList_RemoveOutfitItemExtra

// @f4 0x140094c50  shared/extradata/ExtraDataList.cpp:8398
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kRunOncePackages type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveRunOncePackagesExtraData(ExtraDataList* list)
{
    const unsigned char runOncePackagesType = 0x1b;
    return ExtraDataList_RemoveExtra_uchar(list, runOncePackagesType);
}

// @f4 0x140094c60  shared/extradata/ExtraDataList.cpp:7236
namespace ns_ExtraDataList_RemoveCannotWearExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kCannotWear type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveCannotWearExtraData(ExtraDataList* list)
{
    const unsigned char cannotWearType = 0x3d;
    return ExtraDataList_RemoveExtra_uchar(list, cannotWearType);
}
}   // namespace ns_ExtraDataList_RemoveCannotWearExtra

// @f4 0x140094c70  shared/extradata/ExtraDataList.cpp:11713
namespace ns_ExtraDataList_RemoveLastFinishedSequence {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kLastFinishedSequence type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveLastFinishedSequenceExtraData(ExtraDataList* list)
{
    const unsigned char lastFinishedSequenceType = 0x40;
    return ExtraDataList_RemoveExtra_uchar(list, lastFinishedSequenceType);
}
}   // namespace ns_ExtraDataList_RemoveLastFinishedSequence

// @f4 0x140094c80  shared/extradata/ExtraDataList.cpp:14751
namespace ns_ExtraDataList_RemoveSayToInfoExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSayToTopicInfo type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveSayToTopicInfoExtraData(ExtraDataList* list)
{
    const unsigned char sayToTopicInfoType = 0x71;
    return ExtraDataList_RemoveExtra_uchar(list, sayToTopicInfoType);
}
}   // namespace ns_ExtraDataList_RemoveSayToInfoExtra

// @f4 0x140094c90  shared/extradata/ExtraDataList.cpp:8063
namespace ns_ExtraDataList_ClearTrespassPackage {
class ExtraDataList;
class TESPackage;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void ExtraDataList_ClearTrespassPackage(ExtraDataList* a, TESPackage* apPackage)
{
    void* p = ExtraDataList_GetExtraData(a, 0x1a);
    if (p && *(void**)((char*)p + 0x18) == apPackage)
        *(void**)((char*)p + 0x18) = nullptr;
}
}   // namespace ns_ExtraDataList_ClearTrespassPackage

// @f4 0x1400952f0  shared/extradata/ExtraDataList.cpp:7634
namespace ns_ExtraDataList_GetRegionList {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetRegionList(ExtraDataList* a)
{
    void* p = ExtraDataList_GetExtraData(a, 4);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetRegionList

// @f4 0x140095320  shared/extradata/ExtraDataList.cpp:7641
namespace ns_ExtraDataList_SetMusicType {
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


struct BSExtraData
{
    char pad00[0x18];
    BGSMusicType* musicType;            // 0x18
};

class ExtraCellMusicType : public BSExtraData
{
public:
    ExtraCellMusicType(BGSMusicType* type) throw();
    char pad20[8];
};

class ExtraDataList;
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();

    // src: PC_PDB_2019 0x140095320
    void SetMusicType(BGSMusicType* apType);
};

void ExtraDataList::SetMusicType(BGSMusicType* apType)
{
    ScopedMemoryContext scope(0x5e);
    if (apType)
    {
        BSExtraData* extra = GetByType(7);
        if (extra)
        {
            extra->musicType = apType;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraCellMusicType(apType) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
    else
    {
        RemoveExtra(7);
    }
}
}   // namespace ns_ExtraDataList_SetMusicType

// @f4 0x140095400  shared/extradata/ExtraDataList.cpp:7657
namespace ns_ExtraDataList_GetMusicType {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetMusicType(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 7);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetMusicType

// @f4 0x140095430  shared/extradata/ExtraDataList.cpp:7665
namespace ns_ExtraDataList_SetAcousticSpace {
struct MemoryManager;
struct ExtraDataList;
struct BGSAcousticSpace;

struct ExtraCellAcousticSpace
{
    const void* dispatch;
    ExtraCellAcousticSpace* next;
    uint16_t linkFlags;
    uint8_t type;
    BGSAcousticSpace* acousticSpace;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraCellAcousticSpace* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraCellAcousticSpace* extra);
ExtraCellAcousticSpace* ExtraCellAcousticSpace_ctor(void* storage, BGSAcousticSpace* acousticSpace);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ExtraDataList_SetAcousticSpace(ExtraDataList* list, BGSAcousticSpace* apSpace)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (apSpace)
    {
        ExtraCellAcousticSpace* extra = ExtraDataList_GetExtraData(list, 0x7d);
        if (extra)
        {
            extra->acousticSpace = apSpace;
        }
        else
        {
            void* storage = AllocateExtra(sizeof(ExtraCellAcousticSpace));
            ExtraDataList_AddExtra(list, storage ? ExtraCellAcousticSpace_ctor(storage, apSpace) : 0);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, 0x7d);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetAcousticSpace

// @f4 0x140095510  shared/extradata/ExtraDataList.cpp:7681
namespace ns_ExtraDataList_GetAcousticSpace {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetAcousticSpace(ExtraDataList* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x7d);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetAcousticSpace

// @f4 0x140095620  shared/extradata/ExtraDataList.cpp:7707
namespace ns_ExtraDataList_GetSkyRegion {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

void* ExtraDataList_GetSkyRegion(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 8);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetSkyRegion

// @f4 0x140095650  shared/extradata/ExtraDataList.cpp:7720
namespace ns_ExtraDataList_SetImageSpace {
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


struct BSExtraData
{
    char pad00[0x18];
    TESImageSpace* imageSpace;      // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetImageSpace(TESImageSpace* apImageSpace);
};

class ExtraCellImageSpace : public BSExtraData
{
public:
    ExtraCellImageSpace(TESImageSpace* imageSpace) throw();
};

BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::SetImageSpace(TESImageSpace* apImageSpace)
{
    ScopedMemoryContext scope(0x5e);
    if (apImageSpace)
    {
        BSExtraData* extra = GetByType(0x56);
        if (extra)
        {
            extra->imageSpace = apImageSpace;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraCellImageSpace(apImageSpace) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
    else
    {
        RemoveExtra(0x56);
    }
}
}   // namespace ns_ExtraDataList_SetImageSpace

// @f4 0x140095730  shared/extradata/ExtraDataList.cpp:7736
namespace ns_ExtraDataList_GetImageSpace {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetImageSpace(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x56);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetImageSpace

// @f4 0x140095760  shared/extradata/ExtraDataList.cpp:7744
namespace ns_ExtraDataList_SetGodRays {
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

struct Target;

struct BSExtraData
{
    char pad00[0x18];
    Target* target;       // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void SetGodRays(Target* target);
};

BSExtraData* ExtraCellGodRays_ctor(void* memory, Target* target) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type) throw();

void ExtraDataList::SetGodRays(Target* apGodRays)
{
    ScopedMemoryContext scope(0x5e);
    if (apGodRays)
    {
        BSExtraData* extra = GetByType(0x76);
        if (extra)
        {
            extra->target = apGodRays;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? ExtraCellGodRays_ctor(memory, apGodRays) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(this, 0x76);
    }
}
}   // namespace ns_ExtraDataList_SetGodRays

// @f4 0x140095840  shared/extradata/ExtraDataList.cpp:7760
namespace ns_ExtraDataList_GetGodRays {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetGodRays(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x76);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetGodRays

// @f4 0x140095870  shared/extradata/ExtraDataList.cpp:14425
namespace ns_ExtraDataList_SetModelSwap {
struct ExtraDataList;
struct MemoryManager;
struct ModelSwapVTable;
struct Model;
struct MaterialSwap;

struct ExtraModelSwap
{
    const ModelSwapVTable* vtable;
    ExtraModelSwap* next;
    uint16_t flags;
    uint8_t type;
    Model* model;
    MaterialSwap* materialSwap;

    void SetModels(Model* replacement, MaterialSwap* materials)
    {
        model = replacement;
        materialSwap = materials;
    }
};

extern const ModelSwapVTable ExtraModelSwap_vftable;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

ExtraModelSwap* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraModelSwap* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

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

inline ExtraModelSwap* AllocateModelSwap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<ExtraModelSwap*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ExtraModelSwap), 0, false));
}

inline ExtraModelSwap* InitializeModelSwap(ExtraModelSwap* extra, Model* model, MaterialSwap* materials)
{
    extra->next = 0;
    extra->flags = 0;
    extra->vtable = &ExtraModelSwap_vftable;
    extra->type = 0x58;
    extra->SetModels(model, materials);
    return extra;
}

void ExtraDataList_SetModelSwap(ExtraDataList* list, Model* apModelSwap, MaterialSwap* apModelSwapForm)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraModelSwap* extra = ExtraDataList_GetExtraData(list, 0x58);
    if (!extra)
    {
        ExtraModelSwap* memory = AllocateModelSwap();
        ExtraDataList_AddExtra(list, memory ? InitializeModelSwap(memory, apModelSwap, apModelSwapForm) : 0);
    }
    else
    {
        extra->SetModels(apModelSwap, apModelSwapForm);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetModelSwap

// @f4 0x140095970  shared/extradata/ExtraDataList.cpp:14444
namespace ns_ExtraDataList_GetModelSwap {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetModelSwap(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x58);
    void* result = nullptr;
    if (p)
        result = *(void**)((char*)p + 0x18);
    return result;
}
}   // namespace ns_ExtraDataList_GetModelSwap

// @f4 0x1400959a0  shared/extradata/ExtraDataList.cpp:14450
namespace ns_ExtraDataList_RemoveModelSwap {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kModelSwap type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveModelSwapExtraData(ExtraDataList* list)
{
    const unsigned char modelSwapType = 0x58;
    return ExtraDataList_RemoveExtra_uchar(list, modelSwapType);
}
}   // namespace ns_ExtraDataList_RemoveModelSwap

// @f4 0x1400959b0  shared/extradata/ExtraDataList.cpp:14458
namespace ns_ExtraDataList_GetNavMeshPortal {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNavmeshPortal and the locked ExtraDataList lookup.
BSExtraData* GetNavmeshPortalExtraData(const ExtraDataList* list)
{
    const unsigned char navmeshPortalType = 0x57;
    return ExtraDataList_GetExtraData(list, navmeshPortalType);
}
}   // namespace ns_ExtraDataList_GetNavMeshPortal

// @f4 0x140095aa0  shared/extradata/ExtraDataList.cpp:14483
namespace ns_ExtraDataList_RemoveNavMeshPortal {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kNavmeshPortal type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveNavmeshPortalExtraData(ExtraDataList* list)
{
    const unsigned char navmeshPortalType = 0x57;
    return ExtraDataList_RemoveExtra_uchar(list, navmeshPortalType);
}
}   // namespace ns_ExtraDataList_RemoveNavMeshPortal

// @f4 0x140095bb0  shared/extradata/ExtraDataList.cpp:11744
namespace ns_ExtraDataList_GetSavedAnimation {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetSavedAnimation(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x41);
    void* result = nullptr;
    if (p)
        result = (char*)p + 0x18;
    return result;
}
}   // namespace ns_ExtraDataList_GetSavedAnimation

// @f4 0x140095be0  shared/extradata/ExtraDataList.cpp:11750
namespace ns_ExtraDataList_RestoreSavedAnimation {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread


// Extra data holding a saved animation graph state.
class ExtraAnimGraphPreload : public BSExtraData
{
public:
    BGSLoadGameSubBuffer kBuffer;
};

class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* pList, uint8_t ucType);
bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* pList, uint8_t ucType);
void BGSLoadGameSubBuffer_LoadAnimation(BGSLoadGameSubBuffer* pBuffer, TESObjectREFR* pRef);

// Swaps the thread's allocation context while the extra list is edited.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class ExtraDataList
{
public:
    bool RestoreSavedAnimation(TESObjectREFR* apRef);

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x140095be0
bool ExtraDataList::RestoreSavedAnimation(TESObjectREFR* apRef)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    ExtraAnimGraphPreload* pPreload = static_cast<ExtraAnimGraphPreload*>(ExtraDataList_GetExtraData(this, 0x41));
    const bool bFound = pPreload != 0;
    if (bFound)
    {
        BGSLoadGameSubBuffer_LoadAnimation(&pPreload->kBuffer, apRef);
        ExtraDataList_RemoveExtra_uchar(this, 0x41);
    }
    scope.Leave();
    return bFound;
}
}   // namespace ns_ExtraDataList_RestoreSavedAnimation

// @f4 0x140095c80  shared/extradata/ExtraDataList.cpp:11764
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSavedAnimation type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveSavedAnimationExtraData(ExtraDataList* list)
{
    const unsigned char savedAnimationType = 0x41;
    return ExtraDataList_RemoveExtra_uchar(list, savedAnimationType);
}

// @f4 0x140095c90  shared/extradata/ExtraDataList.cpp:11770
namespace ns_ExtraDataList_SetSavedHavokData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char str_SetSavedHavokData_is_being_called_when_t;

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

struct BSExtraData
{
    char pad00[0x18];
    uint64_t value;             // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void SetSavedHavokData(const uint64_t* value);
};

class ExtraSavedHavokData : public BSExtraData
{
public:
    ExtraSavedHavokData() throw();
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type) throw();
void SaveGameWarning_char(void* arg) throw();
void ExtraSavedHavokData_DeleteBuffer(BSExtraData* extra) throw();

void ExtraDataList::SetSavedHavokData(const uint64_t* arBuffer)
{
    ScopedMemoryContext scope(0x5e);
    if (*arBuffer == 0)
    {
        ExtraDataList_RemoveExtra_uchar(this, 0x3c);
    }
    else
    {
        BSExtraData* extra = GetByType(0x3c);
        if (extra)
        {
            SaveGameWarning_char(&str_SetSavedHavokData_is_being_called_when_t);
            ExtraSavedHavokData_DeleteBuffer(extra);
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraSavedHavokData() : 0;
            ExtraDataList_AddExtra(this, extra);
        }
        extra->value = *arBuffer;
    }
}
}   // namespace ns_ExtraDataList_SetSavedHavokData

// @f4 0x140095d90  shared/extradata/ExtraDataList.cpp:11796
namespace ns_ExtraDataList_GetSavedHavokData {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

extern char EmptySubBuffer;

void* ExtraDataList_GetSavedHavokData(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x3c);
    void* result = &EmptySubBuffer;
    if (p)
        result = (char*)p + 0x18;
    return result;
}
}   // namespace ns_ExtraDataList_GetSavedHavokData

// @f4 0x140095dc0  shared/extradata/ExtraDataList.cpp:11802
namespace ns_ExtraDataList_RestoreSavedHavokData {

struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

struct FormBufferRecord : BSExtraData
{
    BGSLoadGameSubBuffer buffer;
};

struct BaseExtraList
{
    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;
};


struct ExtraDataList
{
    void* allocator;
    BaseExtraList records;
    BSReadWriteLock lock;
    bool RestoreSavedHavokData(Form* form);
};

extern __declspec(thread) int32_t etMemContextS;

FormBufferRecord* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void BGSLoadGameSubBuffer_LoadHavokData(BGSLoadGameSubBuffer* buffer, Form* form);
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* records, uint8_t type);

struct ExclusiveExtraListAccess
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* listLock)
    {
        lock = listLock;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

inline void RemoveRecord(BaseExtraList& list, BSExtraData* record)
{
    if (record)
    {
        BSExtraData* removed = BaseExtraList_UnlinkExtra(&list, record->cEtype);
        if (removed)
        {
            delete removed;
        }
    }
}

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    void Leave() { etMemContextS = previous; }
};

bool ExtraDataList::RestoreSavedHavokData(Form* apRef)
{
    AllocationContext context;
    context.Enter(0x5e);

    FormBufferRecord* record = ExtraDataList_GetExtraData(this, 0x3c);
    const bool found = record ? true : false;
    if (found)
    {
        BGSLoadGameSubBuffer_LoadHavokData(&record->buffer, apRef);
        ExclusiveExtraListAccess access;
        access.Enter(&lock);
        RemoveRecord(records, record);
        access.Leave();
    }
    context.Leave();
    return found;
}
}   // namespace ns_ExtraDataList_RestoreSavedHavokData

// @f4 0x140095e90  shared/extradata/ExtraDataList.cpp:11816
namespace ns_ExtraDataList_RemoveSavedHavokData {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kSavedHavokData type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveSavedHavokDataExtraData(ExtraDataList* list)
{
    const unsigned char savedHavokDataType = 0x3c;
    return ExtraDataList_RemoveExtra_uchar(list, savedHavokDataType);
}
}   // namespace ns_ExtraDataList_RemoveSavedHavokData

// @f4 0x140095ea0  shared/extradata/ExtraDataList.cpp:14394
namespace ns_ExtraDataList_SetTalkToPlayer {
class ExtraDataList;
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// Its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
// The one-time initialiser.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* aOnce, void* aState);

// Looks the object up by kind.  src: reasoned name
extern "C" void* ExtraDataList_GetExtraData(void* aSelf, unsigned char aKind);
// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* ExtraCanTalkToPlayer_ctor_bool(void* aMemory, unsigned char aValue);
// Stores the result on the target.  src: reasoned name
extern "C" void ExtraDataList_AddExtra(void* aTarget, void* aValue);

// The per-thread flag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

// The looked-up object.
// src: reasoned name
struct FoundObject
{
    char pad0[0x18];
    unsigned char m_ucField18;  // +0x18
};

// The saved thread flag.
// src: reasoned name
struct TlsState
{
    unsigned int m_saved;  // +0x00
};

// Looks the object up and stores the value on it, creating it when absent.
// src: reasoned name
void ExtraDataList_SetTalkToPlayer(ExtraDataList* self, bool abTalk)
{
    TlsState state;
    state.m_saved = etMemContextS;
    etMemContextS = 0x5E;

    FoundObject* found = (FoundObject*)ExtraDataList_GetExtraData(self, 0x54);
    if (found)
    {
        found->m_ucField18 = abTalk;
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* memory = MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
        if (memory)
            memory = ExtraCanTalkToPlayer_ctor_bool(memory, abTalk);
        ExtraDataList_AddExtra(self, memory);
    }

    etMemContextS = state.m_saved;
}
}   // namespace ns_ExtraDataList_SetTalkToPlayer

// @f4 0x140095f60  shared/extradata/ExtraDataList.cpp:14411
namespace ns_ExtraDataList_GetTalkToPlayer {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTalkToPlayer and the locked ExtraDataList lookup.
BSExtraData* GetTalkToPlayerExtraData(const ExtraDataList* list)
{
    const unsigned char talkToPlayerType = 0x54;
    return ExtraDataList_GetExtraData(list, talkToPlayerType);
}
}   // namespace ns_ExtraDataList_GetTalkToPlayer

// @f4 0x140095f70  shared/extradata/ExtraDataList.cpp:14416
namespace ns_ExtraDataList_RemoveTalkToPlayer {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kTalkToPlayer type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveTalkToPlayerExtraData(ExtraDataList* list)
{
    const unsigned char talkToPlayerType = 0x54;
    return ExtraDataList_RemoveExtra_uchar(list, talkToPlayerType);
}
}   // namespace ns_ExtraDataList_RemoveTalkToPlayer

// @f4 0x140095f80  shared/extradata/ExtraDataList.cpp:7774
namespace ns_ExtraDataList_RemoveEditorID {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kEditorID type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveEditorIDExtraData(ExtraDataList* list)
{
    const unsigned char editorIDType = 0x6;
    return ExtraDataList_RemoveExtra_uchar(list, editorIDType);
}
}   // namespace ns_ExtraDataList_RemoveEditorID

// @f4 0x140095f90  shared/extradata/ExtraDataList.cpp:7780
namespace ns_ExtraDataList_SetEditorID {
struct ExtraDataList;

// Pooled, reference-counted string.
struct BSFixedString
{
    BSFixedString* BSFixedString_ctor_char(const char* text);
    void BSFixedString_dtor();
    BSFixedString* BSFixedString_operator_assign_2(const BSFixedString& other);

    const char* data;
};

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 6 holding the editor identifier of a form.
struct ExtraEditorID : BSExtraData
{
    ExtraEditorID() : BSExtraData(6) {}
    virtual ~ExtraEditorID();

    BSFixedString editorID;
};

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

ExtraEditorID* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Builds the record in the given memory and stores the name in it.
__forceinline ExtraEditorID* ConstructEditorID(void* memory, const char* name)
{
    ExtraEditorID* extra = new (memory) ExtraEditorID();
    extra->editorID.BSFixedString_ctor_char(name);
    return extra;
}

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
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

// Stores the editor identifier in the list's type-6 record, creating the record when missing; a null name removes it.
void ExtraDataList_SetEditorID(ExtraDataList* list, const char* name)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    if (name)
    {
        ExtraEditorID* extra = ExtraDataList_GetExtraData(list, 6);
        if (extra)
        {
            BSFixedString newID;
            extra->editorID.BSFixedString_operator_assign_2(*newID.BSFixedString_ctor_char(name));
            newID.BSFixedString_dtor();
        }
        else
        {
            void* memory = AllocateExtra(sizeof(ExtraEditorID));
            extra = memory ? ConstructEditorID(memory, name) : 0;
            ExtraDataList_AddExtra(list, extra);
        }
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(list, 6);
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetEditorID

// @f4 0x1400960c0  shared/extradata/ExtraDataList.cpp:7796
namespace ns_ExtraDataList_GetEditorID {
class ExtraDataList;
extern void* ExtraDataList_GetExtraData(void*, uint8_t);

extern void BSFixedString_QString(void*);

void ExtraDataList_GetEditorID(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 6);
    if (p)
        BSFixedString_QString((char*)p + 0x18);
}
}   // namespace ns_ExtraDataList_GetEditorID

// @f4 0x1400960f0  shared/extradata/ExtraDataList.cpp:7255
namespace ns_ExtraDataList_GetStartingAngle {
extern void* ExtraDataList_SetStartingPositionPtr(void*, void*, void*);

struct Out { uint32_t a, b, c; };

Out* ExtraDataList_GetStartingAngle(void* a, Out* out, void* apObject)
{
    void* p = ExtraDataList_SetStartingPositionPtr(a, apObject, apObject);
    char* q = (char*)p + 0x24;
    out->a = *(uint32_t*)q;
    uint32_t second = *(uint32_t*)(q + 4);
    uint32_t third = *(uint32_t*)(q + 8);
    out->c = third;
    out->b = second;
    return out;
}
}   // namespace ns_ExtraDataList_GetStartingAngle

// @f4 0x140096130  shared/extradata/ExtraDataList.cpp:7263
namespace ns_ExtraDataList_GetStartingLocation {
extern void* ExtraDataList_SetStartingPositionPtr(void*, void*, void*);

struct Out { uint32_t a, b, c; };

Out* ExtraDataList_GetStartingLocation(void* a, Out* out, void* apObject)
{
    void* p = ExtraDataList_SetStartingPositionPtr(a, apObject, apObject);
    char* q = (char*)p + 0x18;
    out->a = *(uint32_t*)q;
    uint32_t second = *(uint32_t*)(q + 4);
    uint32_t third = *(uint32_t*)(q + 8);
    out->c = third;
    out->b = second;
    return out;
}
}   // namespace ns_ExtraDataList_GetStartingLocation

// @f4 0x140096170  shared/extradata/ExtraDataList.cpp:7271
namespace ns_ExtraDataList_GetStartingAnglePtr {
extern void* ExtraDataList_SetStartingPositionPtr();

void* ExtraDataList_GetStartingAnglePtr()
{
    return (char*)ExtraDataList_SetStartingPositionPtr() + 0x24;
}
}   // namespace ns_ExtraDataList_GetStartingAnglePtr

// @f4 0x140096190  shared/extradata/ExtraDataList.cpp:7279
namespace ns_ExtraDataList_GetStartingLocationPtr {
extern void* ExtraDataList_SetStartingPositionPtr();

void* ExtraDataList_GetStartingLocationPtr()
{
    return (char*)ExtraDataList_SetStartingPositionPtr() + 0x18;
}
}   // namespace ns_ExtraDataList_GetStartingLocationPtr

// @f4 0x140096250  shared/extradata/ExtraDataList.cpp:7302
namespace ns_ExtraDataList_SetStartingWorldOrCell {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class ExtraStartingWorldOrCell;

extern bool ExtraDataList_RemoveExtra_uchar(void* list, uint8_t type) throw();
extern BSExtraData* ExtraDataList_GetExtraData(void* list, uint8_t type) throw();
extern BSExtraData* ExtraDataList_AddExtra(void* list, BSExtraData* extra) throw();
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern ExtraStartingWorldOrCell* ExtraStartingWorldOrCell_ctor(ExtraStartingWorldOrCell* extra) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class ExtraStartingWorldOrCell : public BSExtraData {
public:
    TESForm* worldOrCell;
};

class ExtraDataList {
public:
    void SetStartingWorldOrCell(TESForm* apWorldOrCell);
private:
    uint8_t pad08[0x20];
};

// src: PC_PDB_2019 0x140096250
void ExtraDataList::SetStartingWorldOrCell(TESForm* apWorldOrCell)
{
    ScopedMemoryContext context(0x5e);

    if (!apWorldOrCell) {
        ExtraDataList_RemoveExtra_uchar(this, 0x48);
        return;
    }

    ExtraStartingWorldOrCell* extra = (ExtraStartingWorldOrCell*)ExtraDataList_GetExtraData(this, 0x48);
    if (!extra) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
        if (memory)
            extra = ExtraStartingWorldOrCell_ctor((ExtraStartingWorldOrCell*)memory);
        else
            extra = nullptr;
        ExtraDataList_AddExtra(this, extra);
    }
    extra->worldOrCell = apWorldOrCell;
}
}   // namespace ns_ExtraDataList_SetStartingWorldOrCell

// @f4 0x140096330  shared/extradata/ExtraDataList.cpp:7324
namespace ns_ExtraDataList_SetStartingWorldOrCellForRef {
extern "C" void ExtraDataList_SetStartingWorldOrCell(void* receiver, void* object);

 // src: reasoned name
void ForwardResolvedObject(void* receiver, void* apRef)
{
    typedef uint8_t* (*ResolveObject)(void*);
    ResolveObject* slots = *static_cast<ResolveObject**>(apRef);
    uint8_t* object = slots[0x5F0 / sizeof(ResolveObject)](apRef);
    if (object) {
        void* selected;
        if ((object[0x40] & 1) != 0 ||
            (selected = *reinterpret_cast<void**>(object + 0xC8)) == 0) {
            selected = object;
        }
        ExtraDataList_SetStartingWorldOrCell(receiver, selected);
    }
}
}   // namespace ns_ExtraDataList_SetStartingWorldOrCellForRef

// @f4 0x140096380  shared/extradata/ExtraDataList.cpp:7341
namespace ns_ExtraDataList_GetStartingWorldOrCell {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetStartingWorldOrCell(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x48);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace ns_ExtraDataList_GetStartingWorldOrCell

// @f4 0x1400963c0  shared/extradata/ExtraDataList.cpp:7356
namespace ns_ExtraDataList_GetActionFlag {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

int ExtraDataList_GetActionFlag(void* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd);
    return p ? *(uint8_t*)((char*)p + 0x18) : 1;
}
}   // namespace ns_ExtraDataList_GetActionFlag

// @f4 0x1400963f0  shared/extradata/ExtraDataList.cpp:7363
namespace ns_ExtraDataList_GetAction {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

bool ExtraDataList_GetAction(void* unused, uint32_t aeType)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd);
    uint32_t v = p ? *(uint8_t*)((char*)p + 0x18) : 1;
    return (aeType & v) != 0;
}
}   // namespace ns_ExtraDataList_GetAction

// @f4 0x140096750  shared/extradata/ExtraDataList.cpp:7422
namespace ns_ExtraDataList_ToggleAction {
struct Object;
struct ExtraDataList;
struct BSExtraData;

struct Object
{
    uint8_t pad0[0x12];
    unsigned char m12;
    uint8_t pad13[0x5];
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
};

struct ExtraDataList
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x17];
    unsigned char m20;
    void ToggleAction(int aeType);
};

struct BSExtraData
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void* ExtraDataList_AddExtra(void*, void*);
extern "C" Object* ExtraDataList_GetExtraData(void*, unsigned char);
extern "C" BSExtraData* BaseExtraList_UnlinkExtra(void*, int);
extern "C" void* ExtraAction_ctor_uchar(void*, unsigned char);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void* MemoryManager_UpdateInitState(void*, void*);
extern "C" void* BSReadWriteLock_LockForWrite(void*);
extern "C" void BSReadWriteLock_UnlockWrite(void*);

void ExtraDataList::ToggleAction(int aeType)
{
    Object* result;
    void* result2;
    BSExtraData* result3;
    void* result4;
    int value6;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    result = (Object*)(ExtraDataList_GetExtraData(this, 0xd));
    if (result != 0)
    {
        int value2;
        if ((aeType & result->m18) != 0)
        {
            value2 = ~aeType & result->m18;
        }
        else
        {
            value2 = aeType | result->m18;
        }
        if (value2 == 1 && result->m20 == 0)
        {
            result2 = BSReadWriteLock_LockForWrite(&m20);
            result3 = (BSExtraData*)(BaseExtraList_UnlinkExtra(&m8, result->m12));
            if (result3 != 0)
            {
                result4 = result3->vf0(1);
            }
            if (&m20 == 0)
            {
                return;
            }
            BSReadWriteLock_UnlockWrite(&m20);
            return;
        }
        value6 = result->m18;
        result->m18 = (unsigned char)value2;
        return;
    }
    void* value15;
    if (aeType == OBJECT_ACTION_USE_DEFAULT)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result5 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result6 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0);
        if (result6 == 0)
        {
            goto L_12d;
        }
        result7 = ExtraAction_ctor_uchar(result6, 0);
        value15 = result7;
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result8 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result9 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0);
        void* value14;
        if (result9 != 0)
        {
            unsigned char value13 = (unsigned char)aeType;
            value13 = (unsigned char)(value13 | 1);
            result10 = ExtraAction_ctor_uchar(result9, value13);
            value14 = result10;
        }
        else
        {
            L_12d: ;
            value14 = 0;
        }
        value15 = value14;
    }
    result11 = ExtraDataList_AddExtra(this, value15);
}
}   // namespace ns_ExtraDataList_ToggleAction

// @f4 0x140096ac0  shared/extradata/ExtraDataList.cpp:7487
namespace ns_ExtraDataList_GetActionRef {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetActionRef(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0xd);
    return p ? *(void**)((char*)p + 0x20) : nullptr;
}
}   // namespace ns_ExtraDataList_GetActionRef

// @f4 0x140096af0  shared/extradata/ExtraDataList.cpp:7495
namespace ns_ExtraDataList_GetObjectHealth {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

extern "C" float real_bf800000;
float ExtraDataList_GetObjectHealth(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x55);
    return p ? *(float*)((char*)p + 0x18) : real_bf800000;
}
}   // namespace ns_ExtraDataList_GetObjectHealth

// @f4 0x140096b20  shared/extradata/ExtraDataList.cpp:7503
namespace ns_ExtraDataList_SetObjectHealth {
class ExtraDataList;
struct BSExtraDataVtbl;

class BSExtraData;
struct ExtraObjectHealth
{
    BSExtraDataVtbl* __vftable; // 0x00
    BSExtraData* pNext;               // 0x08
    unsigned __int16 usFlags;  // 0x10
    unsigned __int8 cEtype;    // 0x12
    char pad[5];               // 0x13
    float fHealth;             // 0x18
};

extern "C" {
extern const unsigned char ExtraObjectHealth_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern ExtraObjectHealth* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, ExtraObjectHealth* aExtra);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
}

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetObjectHealth - ExtraDataList::SetObjectHealth  // src: PC_PDB_2019 0x140096b20
void ExtraDataList_SetObjectHealth(ExtraDataList* aList, float afHealth)
{
    Marker marker;

    ExtraObjectHealth* extra = ExtraDataList_GetExtraData(aList, 0x55);
    if (extra != nullptr)
    {
        extra->fHealth = afHealth;
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ExtraObjectHealth* created = (ExtraObjectHealth*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
        if (created != nullptr)
        {
            extra = created;
            extra->pNext = nullptr;
            extra->usFlags = 0;
            extra->cEtype = 85;
            extra->fHealth = afHealth;
            extra->__vftable = (BSExtraDataVtbl*)ExtraObjectHealth_vftable;
        }
        else
        {
            extra = nullptr;
        }
        ExtraDataList_AddExtra(aList, extra);
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_ExtraDataList_SetObjectHealth

// @f4 0x140096c00  shared/extradata/ExtraDataList.cpp:7513
namespace ns_ExtraDataList_RemoveObjectHealth {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kObjectHealth type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveObjectHealthExtraData(ExtraDataList* list)
{
    const unsigned char objectHealthType = 0x55;
    return ExtraDataList_RemoveExtra_uchar(list, objectHealthType);
}
}   // namespace ns_ExtraDataList_RemoveObjectHealth

// @f4 0x140096cc0  shared/extradata/ExtraDataList.cpp:14501
namespace ns_ExtraDataList_AddFactionChangesExtra_ExtraFactionChanges {
extern __declspec(thread) int32_t etMemContextS;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

struct MemoryContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void MemoryManager_UpdateInitState(void* buffer, uint32_t* fence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}


class ExtraDataList;
BSExtraData* ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra);
ExtraFactionChanges* ExtraFactionChanges_ctor_ExtraDataObjects_2(void* memory, const ExtraFactionChanges& other);

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void AddFactionChangesExtra(const ExtraFactionChanges& arCopyFrom);
};

// src: PC_PDB_2019 0x140096cc0
void ExtraDataList::AddFactionChangesExtra(const ExtraFactionChanges& arCopyFrom)
{
    MemoryContext context;
    context.Enter(0x5e);

    ExtraFactionChanges* existing = static_cast<ExtraFactionChanges*>(GetByType(0x5b));
    if (!existing)
    {
        void* memory = AllocateExtra(sizeof(ExtraFactionChanges));
        ExtraDataList_AddExtra(this, memory ? ExtraFactionChanges_ctor_ExtraDataObjects_2(memory, arCopyFrom) : nullptr);
    }
    else
    {
        existing->AddFactionChanges(arCopyFrom.FactionChangesA);
        existing->pCrimeFaction = arCopyFrom.pCrimeFaction;
    }

    context.Leave();
}
}   // namespace ns_ExtraDataList_AddFactionChangesExtra_ExtraFactionChanges

// @f4 0x140096db0  shared/extradata/ExtraDataList.cpp:14518
namespace ns_ExtraDataList_GetFactionChangesExtra {
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFactionChanges and the locked ExtraDataList lookup.
BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list)
{
    const unsigned char factionChangesType = 0x5b;
    return ExtraDataList_GetExtraData(list, factionChangesType);
}
}   // namespace ns_ExtraDataList_GetFactionChangesExtra

// @f4 0x140096dc0  shared/extradata/ExtraDataList.cpp:14523
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFactionChanges type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveFactionChangesExtraData(ExtraDataList* list)
{
    const unsigned char factionChangesType = 0x5b;
    return ExtraDataList_RemoveExtra_uchar(list, factionChangesType);
}

// @f4 0x140096eb0  shared/extradata/ExtraDataList.cpp:17374
namespace ns_ExtraDataList_AddOverrideRangeExtra {
class ExtraDataList;
struct TagEntry;
// src: symbol map (MemoryManager::Allocate)
struct TaggedRecord;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

struct Object {
	void* vtable;
	uint64_t unk08;
	uint16_t unk10;
	uint8_t unk12;
	uint8_t unk13;
	uint8_t unk14;
	uint8_t unk15;
	uint8_t unk16;
	uint8_t unk17;
	float minDist;
	float maxDist;
};

extern void* ExtraRangedDistOverride_vftable;
TaggedRecord* ExtraDataList_GetExtraData(void*, char);
void ExtraDataList_AddExtra(void*, TagEntry*);

void ExtraDataList_AddOverrideRangeExtra(ExtraDataList* owner, float afMinDist, float afMaxDist)
{
	Object* extra =
		static_cast<Object*>(reinterpret_cast<void*>(ExtraDataList_GetExtraData(owner, 0x26)));

	if (extra == 0) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
		extra = static_cast<Object*>(memory);
		if (memory != 0) {
			extra->unk08 = 0;
			extra->unk10 = 0;
			extra->unk12 = 0x26;
			extra->vtable = &ExtraRangedDistOverride_vftable;
		} else {
			extra = static_cast<Object*>(memory);
		}
		ExtraDataList_AddExtra(owner, reinterpret_cast<TagEntry*>(extra));
	}

	extra->maxDist = afMaxDist;
	extra->minDist = afMinDist;
}
}   // namespace ns_ExtraDataList_AddOverrideRangeExtra

// @f4 0x140096fa0  shared/extradata/ExtraDataList.cpp:17401
namespace ns_ExtraDataList_GetOverrideRangeMaxDistance {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

float ExtraDataList_GetOverrideRangeMaxDistance(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x26);
    return p ? *(float*)((char*)p + 0x1c) : 0.0f;
}
}   // namespace ns_ExtraDataList_GetOverrideRangeMaxDistance

// @f4 0x140096fd0  shared/extradata/ExtraDataList.cpp:17413
namespace ns_ExtraDataList_GetOverrideRangeMinDistance {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

float ExtraDataList_GetOverrideRangeMinDistance(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x26);
    return p ? *(float*)((char*)p + 0x18) : 0.0f;
}
}   // namespace ns_ExtraDataList_GetOverrideRangeMinDistance

// @f4 0x140097000  shared/extradata/ExtraDataList.cpp:17425
namespace ns_ExtraDataList_AddSoundOutputOverrideExtra {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void* ExtraDataList_GetExtraData(void* self, unsigned char type);
    void* ExtraDataList_AddExtra(void* self, void* extra);
    void* MemoryManager_Allocate(void* self, unsigned __int64 size, int align, bool init);
    void MemoryManager_UpdateInitState(char* buf, unsigned int* fence);
}

class BSExtraData {
public:
    BSExtraData() : next(0), usFlags(0), type(0x9e) {}
    virtual ~BSExtraData() {}
    BSExtraData* next;
    unsigned short usFlags;
    unsigned char type;
    char pad14[5];
};
class ExtraSoundOutputOverride : public BSExtraData {
public:
    ExtraSoundOutputOverride() : sound(0) {}
    BGSSoundOutput* sound;
    void* operator new(unsigned __int64 size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

class ExtraDataList {
    char pad0[8];
    BSExtraData* BaseExtraList;
    char pad1[0x18];
public:
    void AddSoundOutputOverrideExtra(BGSSoundOutput* apSound);
};
void ExtraDataList::AddSoundOutputOverrideExtra(BGSSoundOutput* apSound)
{
    void* existing = ExtraDataList_GetExtraData(this, 0x9e);
    if (!existing) {
        ExtraSoundOutputOverride* p = new ExtraSoundOutputOverride();
        ExtraDataList_AddExtra(this, p);
        p->sound = apSound;
    } else
        ((ExtraSoundOutputOverride*)existing)->sound = apSound;
}
}   // namespace ns_ExtraDataList_AddSoundOutputOverrideExtra

// @f4 0x1400970d0  shared/extradata/ExtraDataList.cpp:17451
namespace ns_ExtraDataList_GetSoundOutputOverride {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void*, uint8_t);

void* ExtraDataList_GetSoundOutputOverride(ExtraDataList* unused)
{
    void* p = ExtraDataList_GetExtraData(unused, 0x9e);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace ns_ExtraDataList_GetSoundOutputOverride

// @f4 0x1400971c0  shared/extradata/ExtraDataList.cpp:14556
namespace ns_ExtraDataList_GetDismembermentExtra {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDismemberedLimbs and the locked ExtraDataList lookup.
BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list)
{
    const unsigned char dismemberedLimbsType = 0x5c;
    return ExtraDataList_GetExtraData(list, dismemberedLimbsType);
}
}   // namespace ns_ExtraDataList_GetDismembermentExtra

// @f4 0x1400971d0  shared/extradata/ExtraDataList.cpp:14560
namespace ns_ExtraDataList_RemoveDismembermentExtra {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDismemberedLimbs type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveDismemberedLimbsExtraData(ExtraDataList* list)
{
    const unsigned char dismemberedLimbsType = 0x5c;
    return ExtraDataList_RemoveExtra_uchar(list, dismemberedLimbsType);
}
}   // namespace ns_ExtraDataList_RemoveDismembermentExtra

// @f4 0x1400971e0  shared/extradata/ExtraDataList.cpp:14565
namespace ns_ExtraDataList_GetActorCauseExtra {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kActorCause and the locked ExtraDataList lookup.
BSExtraData* GetActorCauseExtraData(const ExtraDataList* list)
{
    const unsigned char actorCauseType = 0x5d;
    return ExtraDataList_GetExtraData(list, actorCauseType);
}
}   // namespace ns_ExtraDataList_GetActorCauseExtra

// @f4 0x140097380  shared/extradata/ExtraDataList.cpp:14591
namespace ns_ExtraDataList_GetCombatStyle {
class TESCombatStyle;
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
void* ExtraDataList_GetCombatStyle(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x65); if (r) return *(void**)((char*)r + 0x18); else return nullptr; }
}   // namespace ns_ExtraDataList_GetCombatStyle

// @f4 0x1400973b0  shared/extradata/ExtraDataList.cpp:14597
namespace ns_ExtraDataList_SetCombatStyle {
class ExtraDataList;
struct BSExtraDataVtbl;

class BSExtraData;
struct ExtraCombatStyle
{
    BSExtraDataVtbl* __vftable; // 0x00
    BSExtraData* pNext;               // 0x08
    unsigned __int16 usFlags;  // 0x10
    unsigned __int8 cEtype;    // 0x12
    char pad[5];               // 0x13
    void* pCombatStyle;        // 0x18
};

extern "C" {
extern const unsigned char ExtraCombatStyle_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern ExtraCombatStyle* ExtraDataList_GetExtraData(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void ExtraDataList_AddExtra(void* aList, ExtraCombatStyle* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void ExtraDataList_RemoveExtra_uchar(void* aList, unsigned char aType);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
}

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// ExtraDataList_SetCombatStyle - ExtraDataList::SetCombatStyle  // src: PDB 1.10.155
void ExtraDataList_SetCombatStyle(ExtraDataList* aList, TESCombatStyle* apCombatStyle)
{
    Marker marker;

    if (apCombatStyle == nullptr)
    {
        ExtraDataList_RemoveExtra_uchar(aList, 0x65);
    }
    else
    {
        ExtraCombatStyle* extra = ExtraDataList_GetExtraData(aList, 0x65);
        if (extra != nullptr)
        {
            extra->pCombatStyle = apCombatStyle;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ExtraCombatStyle* created = (ExtraCombatStyle*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
            if (created != nullptr)
            {
                extra = created;
                extra->pNext = nullptr;
                extra->usFlags = 0;
                extra->cEtype = 101;
                extra->pCombatStyle = apCombatStyle;
                extra->__vftable = (BSExtraDataVtbl*)ExtraCombatStyle_vftable;
            }
            else
            {
                extra = nullptr;
            }
            ExtraDataList_AddExtra(aList, extra);
        }
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_ExtraDataList_SetCombatStyle

// @f4 0x140097490  shared/extradata/ExtraDataList.cpp:14673
namespace ns_ExtraDataList_GetAmmoCount {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
uint32_t ExtraDataList_GetAmmoCount(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x6a); if (r) return *(uint32_t*)((char*)r + 0x18); else return 0; }
}   // namespace ns_ExtraDataList_GetAmmoCount

// @f4 0x1400977e0  shared/extradata/ExtraDataList.cpp:10684
namespace ns_ExtraDataList_NotifyGuardsAboutActivation {
struct ExtraGuardedRefData
{
    virtual ~ExtraGuardedRefData();
    ExtraGuardedRefData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};
struct ExtraDataList
{
    void* vtable;
    ExtraGuardedRefData* head;
    ExtraGuardedRefData** tailLink;
    uint8_t* presence;
    BSReadWriteLock lock;
};
struct RecordContext;
struct RecordVisitor;

ExtraGuardedRefData* ExtraDataList_UnlinkExtra(ExtraDataList* list, uint8_t type);
void ExtraGuardedRefData_NotifyGuardsAboutActivation(ExtraGuardedRefData* records, RecordContext* context, RecordVisitor* visitor);
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

inline bool HasExtraData(const uint8_t* presence, uint8_t type)
{
    if (!presence || type / 8 >= 0x1b)
        return false;
    const uint8_t bit = static_cast<uint8_t>(1u << (type % 8));
    return (presence[type / 8] & bit) != 0;
}

inline ExtraGuardedRefData* FindExtraData(const ExtraDataList* list, uint8_t type)
{
    ExtraGuardedRefData* found = 0;
    if (HasExtraData(list->presence, type))
    {
        for (ExtraGuardedRefData* entry = list->head; entry && !found; entry = entry->pNext)
        {
            if (entry->cEtype == type)
                found = entry;
        }
    }
    return found;
}

struct ExtraDataReadScope
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void ExtraDataList_NotifyGuardsAboutActivation(ExtraDataList* list, RecordContext* apObject, RecordVisitor* apActionRef, bool abRemoveOnNotify)
{
    const uint8_t type = 0x78;
    if (abRemoveOnNotify)
    {
        ExtraGuardedRefData* records = ExtraDataList_UnlinkExtra(list, type);
        if (records)
        {
            ExtraGuardedRefData_NotifyGuardsAboutActivation(records, apObject, apActionRef);
            delete records;
        }
    }
    else
    {
        ExtraDataReadScope scope;
        scope.Enter(&list->lock);
        ExtraGuardedRefData* records = FindExtraData(list, type);
        if (records)
            ExtraGuardedRefData_NotifyGuardsAboutActivation(records, apObject, apActionRef);
        scope.Leave();
    }
}
}   // namespace ns_ExtraDataList_NotifyGuardsAboutActivation

// @f4 0x1400978b0  shared/extradata/ExtraDataList.cpp:14887
namespace ns_ExtraDataList_SetIgnoredBySandbox {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;   // 08
    char unk10[0x8];      // 10 (fields this function does not touch)
};

// src: PC_PDB_2019 (ExtraIgnoredBySandbox)
class ExtraIgnoredBySandbox : public BSExtraData
{
public:
    ExtraIgnoredBySandbox() throw();
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kIgnoredBySandbox = 0x7c
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetIgnoredBySandbox(bool abVal);

    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    bool RemoveExtra(unsigned char aeType) throw();
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char aeType) throw();

// src: PC_PDB_2019 0x1400978b0
// void ExtraDataList::SetIgnoredBySandbox(bool abVal) (Shared/ExtraData/ExtraDataList.cpp): adds or removes the
// ignored-by-sandbox marker.
void ExtraDataList::SetIgnoredBySandbox(bool abVal)
{
    MemoryContextScope scope(0x5e);
    if (abVal) {
        if (!ExtraDataList_GetExtraData(this, kIgnoredBySandbox))
            AddExtra(new ExtraIgnoredBySandbox);
    } else {
        RemoveExtra(kIgnoredBySandbox);
    }
}
}   // namespace ns_ExtraDataList_SetIgnoredBySandbox

// @f4 0x1400979a0  shared/extradata/ExtraDataList.cpp:14905
namespace ns_ExtraDataList_GetIgnoredBySandbox {
class ExtraDataList;

bool ExtraDataList_HasExtra(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kIgnoredBySandbox type and the extra-data presence test.
bool ContainsIgnoredBySandboxExtraData(const ExtraDataList* list)
{
    const unsigned char ignoredBySandboxType = 0x7c;
    return ExtraDataList_HasExtra(list, ignoredBySandboxType);
}
}   // namespace ns_ExtraDataList_GetIgnoredBySandbox

// @f4 0x140097ac0  shared/extradata/ExtraDataList.cpp:15760
namespace ns_ExtraDataList_GetHeadTrackingWeight {
class ExtraDataList;
extern float real_3f800000;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
float ExtraDataList_GetHeadTrackingWeight(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x94); if (r) return *(float*)((char*)r + 0x18); else return real_3f800000; }
}   // namespace ns_ExtraDataList_GetHeadTrackingWeight

// @f4 0x140097bf0  shared/extradata/ExtraDataList.cpp:15788
namespace ns_ExtraDataList_GetFavorCost {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t id);
float ExtraDataList_GetFavorCost(void* a) { void* r = ExtraDataList_GetExtraData(a, 0x97); if (r) return *(float*)((char*)r + 0x18); else return 0.0f; }
}   // namespace ns_ExtraDataList_GetFavorCost

// @f4 0x140097c20  shared/extradata/ExtraDataList.cpp:16042
namespace ns_ExtraDataList_GetUniqueID {
// Reads the two values of the list's type-0x9F extra data, or zeroes when the list has none.


class ExtraValuePair : public BSExtraData
{
public:
	uint16_t first;   // 18
	uint16_t unk1A;   // 1A
	uint32_t second;  // 1C
};

class ExtraDataList
{
public:
	BSExtraData* ExtraDataList_GetExtraData(uint8_t a_type);
	void GetUniqueID(uint16_t* a_first, uint32_t* a_second);
};

void ExtraDataList::GetUniqueID(uint16_t* ausOutUniqueID, uint32_t* auiOutBaseID)
{
	ExtraValuePair* extra = static_cast<ExtraValuePair*>(ExtraDataList_GetExtraData(0x9F));
	if (extra) {
		*ausOutUniqueID = extra->first;
		*auiOutBaseID = extra->second;
	} else {
		*ausOutUniqueID = 0;
		*auiOutBaseID = 0;
	}
}
}   // namespace ns_ExtraDataList_GetUniqueID

// @f4 0x140097e80  shared/extradata/ExtraDataList.cpp:15872
namespace ns_ExtraDataList_GetHorse {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* extraDataList, uint8_t type);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

// src: reasoned name from the type 0x7B lookup and default value.
uint32_t* CopyExtraData7BValue(void* extraDataList, uint32_t* result)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(extraDataList, 0x7B);
    const uint32_t* value = extra
        ? reinterpret_cast<const uint32_t*>(extra + 0x18)
        : &BSUntypedPointerHandle_21_5_hNull;
    *result = *value;
    return result;
}
}   // namespace ns_ExtraDataList_GetHorse

// @f4 0x140097fc0  shared/extradata/ExtraDataList.cpp:15903
namespace ns_ExtraDataList_GetForcedLandingMarker {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

// src: reasoned name
uint32_t* GetTypeA4ValueOrDefault(void* owner, uint32_t* result)
{
    const uint8_t* record = ExtraDataList_GetExtraData(owner, 0xA4);
    const uint32_t* value = record
        ? reinterpret_cast<const uint32_t*>(record + 0x18)
        : &BSUntypedPointerHandle_21_5_hNull;
    *result = *value;
    return result;
}
}   // namespace ns_ExtraDataList_GetForcedLandingMarker

// @f4 0x140098000  shared/extradata/ExtraDataList.cpp:15911
namespace ns_ExtraDataList_SetForcedTarget {
class ExtraDataList;
struct TagEntry;

extern __declspec(thread) int32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* ExtraDataList_GetExtraData(void* owner, char tag);
void ExtraDataList_RemoveExtra_uchar(void* owner, char tag);

// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
};

struct TargetHandle {
    uint32_t value;
    TargetHandle(const TargetHandle& o) : value(o.value) {}
};

// src: RTTI
class ExtraForcedTarget : public BSExtraData {
public:
    ExtraForcedTarget(TargetHandle h) : BSExtraData(0x9d), hTarget(h) {}
    virtual ~ExtraForcedTarget();
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*) {}

    TargetHandle hTarget;     // 0x18  // src: PC_PDB_2019 ExtraForcedTarget
};
void ExtraDataList_AddExtra(void*,TagEntry*);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140098000
void ExtraDataList_SetForcedTarget(ExtraDataList* owner, const TargetHandle& ahRef)
{
    AllocationContext scope;
    scope.Enter(0x5e);
    if (ahRef.value == BSUntypedPointerHandle_21_5_hNull) {
        ExtraDataList_RemoveExtra_uchar(owner, (char)0x9d);
    } else {
        ExtraForcedTarget* extra = (ExtraForcedTarget*)ExtraDataList_GetExtraData(owner, (char)0x9d);
        if (!extra) {
            ExtraForcedTarget* created = new ExtraForcedTarget(ahRef);
            ExtraDataList_AddExtra(owner, (TagEntry*)created);
        } else {
            extra->hTarget = ahRef;
        }
    }
    scope.Leave();
}
}   // namespace ns_ExtraDataList_SetForcedTarget

// @f4 0x140098100  shared/extradata/ExtraDataList.cpp:15933
namespace ns_ExtraDataList_GetForcedTarget {
extern "C" {
const uint8_t* ExtraDataList_GetExtraData(void* owner, uint8_t type);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

// src: reasoned name
uint32_t* CopyExtraDataValue9D(void* owner, uint32_t* result)
{
    const uint8_t* extra = ExtraDataList_GetExtraData(owner, 0x9D);
    const uint32_t* value = extra
        ? reinterpret_cast<const uint32_t*>(extra + 0x18)
        : &BSUntypedPointerHandle_21_5_hNull;
    *result = *value;
    return result;
}
}   // namespace ns_ExtraDataList_GetForcedTarget

// @f4 0x140098140  shared/extradata/ExtraDataList.cpp:15796
namespace ns_ExtraDataList_AddAttachedArrow3D {
class BGSProjectile;
// Under memory context 0x5E and the owner's lock: finds the owner's entry of
// kind 0x98, creating and adding a new one when it is missing, then passes
// the key and value on to that entry.

extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t iMaxAttachedArrows_uValue_str;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

struct ExtraDataList
{
    void* vtbl;
    char list[0x18];
    BSReadWriteLock ExtraRWLock;
    void AddAttachedArrow3D(void** key, BGSProjectile* value);
};

struct ContextSave_ExtraDataList_AddAttachedArrow3D
{
    explicit ContextSave_ExtraDataList_AddAttachedArrow3D(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_ExtraDataList_AddAttachedArrow3D
{
    explicit LockGuard_ExtraDataList_AddAttachedArrow3D(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
    BSReadWriteLock* lock;
};

void* ExtraDataList_GetExtraData(ExtraDataList* owner, uint8_t kind);
void* ExtraAttachedArrows3D_ctor(void* memory, uint32_t id);
void BaseExtraList_AddExtra(void* list, void* entry);
void ExtraAttachedArrows3D_Add(void* entry, void* key, void* value);

void ExtraDataList::AddAttachedArrow3D(void** arsp3D, BGSProjectile* apSource)
{
    ContextSave_ExtraDataList_AddAttachedArrow3D save(0x5e);
    LockGuard_ExtraDataList_AddAttachedArrow3D guard(&ExtraRWLock);
    void* entry = ExtraDataList_GetExtraData(this, 0x98);
    if (!entry)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
        if (memory)
            entry = ExtraAttachedArrows3D_ctor(memory, iMaxAttachedArrows_uValue_str);
        else
            entry = 0;
        BaseExtraList_AddExtra(list, entry);
    }
    ExtraAttachedArrows3D_Add(entry, *arsp3D, apSource);
    guard.Release();
    save.Restore();
}
}   // namespace ns_ExtraDataList_AddAttachedArrow3D

// @f4 0x140098260  shared/extradata/ExtraDataList.cpp:15819
namespace ns_ExtraDataList_SetAlphaCutoff {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(NULL), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint16_t     flags; // 0x10
    uint8_t      type;  // 0x12
};

// src: RTTI
class ExtraAlphaCutoff : public BSExtraData
{
public:
    ExtraAlphaCutoff() : BSExtraData(0x9A), cutoff(0), enabled(0) {}
    virtual ~ExtraAlphaCutoff();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void  operator delete(void*) {}

    uint8_t cutoff;  // 0x18
    uint8_t enabled; // 0x19
};

// src: Bethesda's ExtraDataList
class ExtraDataList
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t type) throw(); // GetByType
    void         ExtraDataList_AddExtra(BSExtraData* data) throw(); // Add
    void         SetAlphaCutoff(uint8_t cutoff, uint8_t enabled);
};

// Sets the alpha cutoff extra data, adding it when missing (in memory context 0x5E).
void ExtraDataList::SetAlphaCutoff(uint8_t aucCutoff, uint8_t aucOriginalCutoff)
{
    MemoryContextScope context(0x5E);
    ExtraAlphaCutoff* extra = static_cast<ExtraAlphaCutoff*>(ExtraDataList_GetExtraData(0x9A));
    if (!extra)
    {
        extra = new ExtraAlphaCutoff;
        ExtraDataList_AddExtra(extra);
    }
    extra->cutoff = aucCutoff;
    extra->enabled = aucOriginalCutoff;
}
}   // namespace ns_ExtraDataList_SetAlphaCutoff

// @f4 0x140098350  shared/extradata/ExtraDataList.cpp:15842
namespace ns_ExtraDataList_GetAlphaCutoff {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

uint8_t ExtraDataList_GetAlphaCutoff(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x9a);
    if (p)
        return *(uint8_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetAlphaCutoff

// @f4 0x140098380  shared/extradata/ExtraDataList.cpp:15835
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t type);

uint8_t ExtraDataList_GetAlphaCutoffOriginal(void* a)
{
    void* p = ExtraDataList_GetExtraData(a, 0x9a);
    if (p)
        return *(uint8_t*)((char*)p + 0x19);
    return 0;
}

// @f4 0x140098530  shared/extradata/ExtraDataList.cpp:16087
namespace ns_ExtraDataList_GetExtraFlag {
struct BSExtraData {
    void* vtable;
    BSExtraData* next;
    uint16_t usFlags;
    uint8_t type;
    uint8_t pad13[5];
    uint32_t flags;
};

struct BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;

    bool HasType(uint8_t aType) const {
        if (!pFlags) return false;
        const uint8_t ucBits = pFlags[aType >> 3];
        return (ucBits & (1 << (aType & 7))) != 0;
    }
};


struct BSAutoLockRead {
    BSReadWriteLock* pLock;
    explicit BSAutoLockRead(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForRead(); }
    ~BSAutoLockRead() { if (pLock) pLock->UnlockRead(); }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList Extra;
    BSReadWriteLock ExtraRWLock;
    bool GetExtraFlag(int aeFlag) const;
};

// src: PC_PDB_2019 0x140098530
bool ExtraDataList::GetExtraFlag(int aeFlag) const {
    BSAutoLockRead lock(const_cast<ExtraDataList*>(this)->ExtraRWLock);
    bool bResult;
    BSExtraData* pFound = 0;
    if (Extra.HasType(0xA0)) {
        for (BSExtraData* pCur = Extra.pHead; pCur && !pFound; pCur = pCur->next) {
            if (pCur->type == 0xA0) pFound = pCur;
        }
        if (pFound) bResult = (pFound->flags & (uint32_t)aeFlag) != 0;
        else bResult = false;
    }
    else { bResult = false; }
    return bResult;
}
}   // namespace ns_ExtraDataList_GetExtraFlag

// @f4 0x1400985c0  shared/extradata/ExtraDataList.cpp:14999
namespace ns_ExtraDataList_GetExtraAliasInstanceArray {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kAliasInstanceArray and the locked ExtraDataList lookup.
BSExtraData* GetAliasInstanceArrayExtraData(const ExtraDataList* list)
{
    const unsigned char aliasInstanceArrayType = 0x88;
    return ExtraDataList_GetExtraData(list, aliasInstanceArrayType);
}
}   // namespace ns_ExtraDataList_GetExtraAliasInstanceArray

// @f4 0x1400986c0  shared/extradata/ExtraDataList.cpp:15023
namespace ns_ExtraDataList_RemoveAliasFromExtraInstanceArray {
class BGSRefAlias;
struct Object;
struct ExtraDataList;
struct BSExtraData;

struct Object
{
    uint8_t pad0[0x12];
    unsigned char m12; // +0x12
    uint8_t pad13[0x15];
    int m28; // +0x28
};

struct ExtraDataList
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
    void RemoveAliasFromExtraInstanceArray(void* apAlias);
};

struct BSExtraData
{
    virtual void* vf0(int);
};

extern __declspec(thread) unsigned int BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) int etMemContextS;
Object* ExtraDataList_GetExtraData(void*, unsigned char);
BSExtraData* BaseExtraList_UnlinkExtra(void*, int);
void* ExtraAliasInstanceArray_RemoveAlias(Object*, void*);
void* BSReadWriteLock_LockForWrite(void*);
void* BSReadWriteLock_UnlockWrite(void*);

void ExtraDataList::RemoveAliasFromExtraInstanceArray(void* apAlias)
{
    int value = etMemContextS;
    etMemContextS = 0x5e;
    Object* result = (Object*)(ExtraDataList_GetExtraData(this, 0x88));
    void* value10 = apAlias;
    if (result != 0)
    {
        ExtraAliasInstanceArray_RemoveAlias(result, apAlias);
        void* value9 = apAlias;
        if (result->m28 == 0)
        {
            void* value8 = apAlias;
            if ((((uint8_t)(BGSSaveLoadGame_iThreadSpecificFlags >> 3) & 1)) == 0)
            {
                BSReadWriteLock_LockForWrite(&m20);
                BSExtraData* result4 = (BSExtraData*)(BaseExtraList_UnlinkExtra(&m8, result->m12));
                if (result4 != 0)
                {
                    result4->vf0(1);
                }
                if (&m20 != 0)
                {
                    BSReadWriteLock_UnlockWrite(&m20);
                }
                value8 = &m20;
            }
            value9 = value8;
        }
        value10 = value9;
    }
    etMemContextS = value;
}
}   // namespace ns_ExtraDataList_RemoveAliasFromExtraInstanceArray

// @f4 0x1400987b0  shared/extradata/ExtraDataList.cpp:15144
namespace ns_ExtraDataList_PrinttoDebugTextAliasInstancePackageLists {
class BSExtraData;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
void ExtraAliasInstanceArray_PrinttoDebugtxtPackageList(BSExtraData* instances, void* output);

// src: quest, alias and package list diagnostic strings in the output helper.
void PrintQuestAliasPackages(const ExtraDataList* list, void* apDebugText)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    if (instances)
        ExtraAliasInstanceArray_PrinttoDebugtxtPackageList(instances, apDebugText);
}
}   // namespace ns_ExtraDataList_PrinttoDebugTextAliasInstancePackageLists

// @f4 0x1400988c0  shared/extradata/ExtraDataList.cpp:15406
namespace ns_ExtraDataList_HasKeyWordOnAlias {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Acquire()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ExtraDataList;

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    NiRefObject handle;

    bool UsesReferenceData() const
    {
        return (flags & 0x20) ? true : false;
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(
            reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceHandle
{
    uint32_t value;
    explicit ReferenceHandle(uint32_t handle) : value(handle) {}
};

struct ExtraReferenceHandle
{
    void* vtable;
    void* next;
    uint16_t flags;
    uint8_t type;
    uint32_t state;
    ReferenceHandle reference;
};

struct ExtraReferenceList;
struct ReferenceSearch;

void* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

struct OwnedReference
{
    ObjectReference* reference;

    ExtraReferenceList* FindList(ExtraDataList* fallback) const
    {
        if (reference && reference->UsesReferenceData())
            return static_cast<ExtraReferenceList*>(ExtraDataList_GetExtraData(reference->GetExtraData(), 0x88));
        return static_cast<ExtraReferenceList*>(ExtraDataList_GetExtraData(fallback, 0x88));
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

extern const ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle* handle, ObjectReference** reference);
bool ExtraAliasInstanceArray_HasKeyWord(ExtraReferenceList* list, const ReferenceSearch* search);

bool ExtraDataList_HasKeyWordOnAlias(ExtraDataList* list, const ReferenceSearch* apKeyword)
{
    const ExtraReferenceHandle* extra = static_cast<const ExtraReferenceHandle*>(ExtraDataList_GetExtraData(list, 0x1c));
    const ReferenceHandle& selected = extra
        ? ReferenceHandle(extra->reference.value)
        : ReferenceHandle(BSUntypedPointerHandle_21_5_hNull.value);
    ReferenceHandle handle = selected;
    OwnedReference spref = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spref.reference);
    OwnedReference reference = spref;

    ExtraReferenceList* references = reference.FindList(list);
    const bool found = references && ExtraAliasInstanceArray_HasKeyWord(references, apKeyword);
    reference.Release();
    return found;
}
}   // namespace ns_ExtraDataList_HasKeyWordOnAlias

// @f4 0x140098b40  shared/extradata/ExtraDataList.cpp:15454
namespace ns_ExtraDataList_IsEssentialFromAlias {
class BSExtraData;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraAliasInstanceArray_IsEssential(BSExtraData* instances);

// src: CommonLibF4 BGSBaseAlias::FLAGS::kEssential and the alias instance scan.
bool HasEssentialAlias(const ExtraDataList* list)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_IsEssential(instances) : false;
}
}   // namespace ns_ExtraDataList_IsEssentialFromAlias

// @f4 0x140098b70  shared/extradata/ExtraDataList.cpp:15468
namespace ns_ExtraDataList_IsProtectedFromAlias {
class BSExtraData;
class ExtraDataList;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraAliasInstanceArray_IsProtected(BSExtraData* instances);

// src: CommonLibF4 BGSBaseAlias::FLAGS::kProtected and the alias instance scan.
bool HasProtectedAlias(const ExtraDataList* list)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_IsProtected(instances) : false;
}
}   // namespace ns_ExtraDataList_IsProtectedFromAlias

// @f4 0x140098ba0  shared/extradata/ExtraDataList.cpp:15070
namespace ns_ExtraDataList_GetAliasID {
class BSExtraData;
class ExtraDataList;
class TESQuest;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
unsigned int ExtraAliasInstanceArray_GetAliasID(BSExtraData* instances, const TESQuest* quest);

// src: CommonLibF4 aliasID and the quest-keyed alias instance search.
unsigned int FindAliasIDForQuest(const ExtraDataList* list, const TESQuest* apQuest)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_GetAliasID(instances, apQuest) : 0xffffffffu;
}
}   // namespace ns_ExtraDataList_GetAliasID

// @f4 0x140098be0  shared/extradata/ExtraDataList.cpp:15129
namespace ns_ExtraDataList_GetForcedVoiceType {
uint64_t ExtraDataList_ForEachAliasInExtraInstanceArray(uint64_t, uint64_t);

extern unsigned char VoiceTypeFinder_vftable[];

uint64_t ExtraDataList_GetForcedVoiceType(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 finder;
    finder.value2 = 0;
    finder.value1 = reinterpret_cast<uintptr_t>(VoiceTypeFinder_vftable);
    ExtraDataList_ForEachAliasInExtraInstanceArray(self, reinterpret_cast<uintptr_t>(&finder));
    const uint64_t value22 = finder.value2;
    return value22;
}
}   // namespace ns_ExtraDataList_GetForcedVoiceType

// @f4 0x140098c20  shared/extradata/ExtraDataList.cpp:15084
namespace ns_ExtraDataList_IsInAlias {
class TESQuest;


struct BGSRefAliasInstanceData {
    TESQuest* quest;
    const BGSRefAlias* alias;
    void* instancedPackages;

    bool operator==(const BGSRefAlias* other) const { return alias == other; }
};

template <class T>
class AliasArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(data)[index];
    }

    template <class Key>
    unsigned int Find(const Key& key) const {
        const unsigned int count = size;
        unsigned int found = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < count && found == static_cast<unsigned int>(-1); ++i) {
            if ((*this)[i] == key)
                found = i;
        }
        return found;
    }
};

struct ExtraAliasInstanceArray : public BSExtraData {
    AliasArray<BGSRefAliasInstanceData> aliases;
};

enum { kExtraAliasInstanceArray = 0x88 };

class ExtraDataList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    bool IsInAlias(const BGSRefAlias* apAlias) const;
};

// src: PC_PDB_2019 0x140098c20
bool ExtraDataList::IsInAlias(const BGSRefAlias* apAlias) const
{
    const ExtraAliasInstanceArray* extra =
        static_cast<const ExtraAliasInstanceArray*>(GetExtraData(kExtraAliasInstanceArray));
    bool found = false;
    if (extra)
        found = extra->aliases.Find(apAlias) != static_cast<unsigned int>(-1);
    return found;
}
}   // namespace ns_ExtraDataList_IsInAlias

// @f4 0x140098c90  shared/extradata/ExtraDataList.cpp:15138
namespace ns_ExtraDataList_GetCurrentAliasPackage {
class ExtraDataList;
class BSExtraData;
class TESPackage;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
TESPackage* ExtraAliasInstanceArray_FindCurrentPackage(BSExtraData* instances, void* context);

// src: CommonLibF4 BGSRefAliasInstanceData::instancedPackages and the package search.
TESPackage* FindMatchingAliasPackage(const ExtraDataList* list, void* apActor)
{
    const unsigned char aliasInstanceType = 0x88;
    BSExtraData* instances = ExtraDataList_GetExtraData(list, aliasInstanceType);
    return instances ? ExtraAliasInstanceArray_FindCurrentPackage(instances, apActor) : 0;
}
}   // namespace ns_ExtraDataList_GetCurrentAliasPackage

// @f4 0x140098e80  shared/extradata/ExtraDataList.cpp:15519
namespace ns_ExtraDataList_IsPromotedRefOwner {
class ExtraDataList;
class BSExtraData;

BSExtraData* ExtraDataList_GetExtraData(const ExtraDataList* list, unsigned char type);
bool ExtraPromotedRef_IsOwner(BSExtraData* record, const void* entry);

// src: CommonLibF4 kPromotedRef and the locked pointer membership test.
bool ContainsPromotedRefEntry(const ExtraDataList* list, const void* apOwner)
{
    const unsigned char promotedRefType = 0x8c;
    BSExtraData* record = ExtraDataList_GetExtraData(list, promotedRefType);
    return record && ExtraPromotedRef_IsOwner(record, apOwner);
}
}   // namespace ns_ExtraDataList_IsPromotedRefOwner

// @f4 0x140098ec0  shared/extradata/ExtraDataList.cpp:14648
namespace ns_ExtraDataList_SetEnchantmentData {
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

class EnchantmentItem;

struct BSExtraData
{
    BSExtraData(uint8_t extraType) throw() : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData() throw() {}
    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

class ExtraEnchantment : public BSExtraData
{
public:
    ExtraEnchantment(EnchantmentItem* ench, uint16_t charge, bool remove) throw()
        : BSExtraData(0x9b), usCharge(charge), removeOnUnequip(remove), enchantment(ench)
    {
    }

    uint16_t usCharge;           // 0x18
    uint8_t removeOnUnequip;     // 0x1a
    EnchantmentItem* enchantment; // 0x20
};

class ExtraDataList;
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    bool RemoveExtra(uint8_t type) throw();
    void SetEnchantmentData(EnchantmentItem* apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip);
};

// src: PC_PDB_2019 0x140098ec0
void ExtraDataList::SetEnchantmentData(EnchantmentItem* apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip)
{
    ScopedMemoryContext scope(0x5e);
    if (!apEnchantment)
    {
        RemoveExtra(0x9b);
    }
    else
    {
        ExtraEnchantment* extra = (ExtraEnchantment*)GetByType(0x9b);
        if (extra)
        {
            extra->enchantment = apEnchantment;
            extra->usCharge = ausCharge;
            extra->removeOnUnequip = abRemoveOnUnequip;
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
            extra = memory ? new (memory) ExtraEnchantment(apEnchantment, ausCharge, abRemoveOnUnequip) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
}
}   // namespace ns_ExtraDataList_SetEnchantmentData

// @f4 0x140098fd0  shared/extradata/ExtraDataList.cpp:14620
namespace ns_ExtraDataList_GetEnchantment {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
void* ExtraDataList_GetEnchantment(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x9b);
    if (p) return *(void**)((char*)p + 0x20);
    return 0;
}
}   // namespace ns_ExtraDataList_GetEnchantment

// @f4 0x140099000  shared/extradata/ExtraDataList.cpp:14628
namespace ns_ExtraDataList_GetBaseCharge {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
uint32_t ExtraDataList_GetBaseCharge(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x9b);
    if (p) return *(uint16_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace ns_ExtraDataList_GetBaseCharge

// @f4 0x140099030  shared/extradata/ExtraDataList.cpp:14637
namespace ns_ExtraDataList_GetRemoveEnchantmentOnUnequip {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
uint32_t ExtraDataList_GetRemoveEnchantmentOnUnequip(void* self)
{
    void* p = ExtraDataList_GetExtraData(self, 0x9b);
    if (p) return *(uint8_t*)((char*)p + 0x1a);
    return 0;
}
}   // namespace ns_ExtraDataList_GetRemoveEnchantmentOnUnequip

// @f4 0x140099060  shared/extradata/ExtraDataList.cpp:16096
namespace ns_ExtraDataList_GetWaterEnvMapName {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* form, uint8_t type);
const char* BSFixedString_QString(const void* name);
extern const char* TESObjectCELL_sDefaultInteriorCubeMapName_uValue_str;
}

// src: reasoned name from the nonempty name check and fallback.
const char* GetFormNameOrDefault(void* form)
{
    const uint8_t* component = ExtraDataList_GetExtraData(form, 0xA6);
    if (component) {
        const void* name = component + 0x20;
        const char* text = BSFixedString_QString(name);
        if (text && *text)
            return BSFixedString_QString(name);
    }
    return TESObjectCELL_sDefaultInteriorCubeMapName_uValue_str;
}
}   // namespace ns_ExtraDataList_GetWaterEnvMapName

// @f4 0x1400990b0  shared/extradata/ExtraDataList.cpp:16103
namespace ns_ExtraDataList_SetWaterEnvMap {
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

// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct NameExtra
{
    char pad00[0x20];
    BSFixedString name;     // 0x20
};


class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void SetWaterEnvMap(const char* name);
};

NameExtra* ExtraCellWaterEnvMap_ctor(void* memory) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, NameExtra* extra) throw();
void ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type) throw();

void ExtraDataList::SetWaterEnvMap(const char* apName)
{
    if (apName && *apName)
    {
        NameExtra* extra = (NameExtra*)GetByType(0xa6);
        if (!extra)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
            extra = memory ? ExtraCellWaterEnvMap_ctor(memory) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
        ScopedMemoryContext scope(0x62);
        extra->name = apName;
    }
    else
    {
        ExtraDataList_RemoveExtra_uchar(this, 0xa6);
    }
}
}   // namespace ns_ExtraDataList_SetWaterEnvMap

// @f4 0x1400991b0  shared/extradata/ExtraDataList.cpp:16165
namespace ns_ExtraDataList_GetGIDBuffer {
struct ExtraDataList;
struct SourceObject;

struct ExtraSource
{
    void* vtable;
    ExtraSource* next;
    uint8_t type;
    uint32_t flags;
    SourceObject* source;
    uint32_t sourceId;
};

ExtraSource* ExtraDataList_GetExtraData(const ExtraDataList* list, uint8_t type);

bool ExtraDataList_GetGIDBuffer(ExtraDataList* list, SourceObject*& arpOutBuffer, uint32_t& arOutBufferSize)
{
    const ExtraSource* extra = ExtraDataList_GetExtraData(list, 0xb2);
    if (extra)
    {
        arpOutBuffer = extra->source;
        arOutBufferSize = extra->sourceId;
    }
    else
    {
        arpOutBuffer = 0;
        arOutBufferSize = 0;
    }
    return arpOutBuffer && arOutBufferSize;
}
}   // namespace ns_ExtraDataList_GetGIDBuffer

// @f4 0x140099200  shared/extradata/ExtraDataList.cpp:16183
namespace ns_ExtraDataList_FreeGIDBuffer {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kGIDBuffer type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemoveGIDBufferExtraData(ExtraDataList* list)
{
    const unsigned char gIDBufferType = 0xb2;
    return ExtraDataList_RemoveExtra_uchar(list, gIDBufferType);
}
}   // namespace ns_ExtraDataList_FreeGIDBuffer

// @f4 0x1400996d0  shared/extradata/ExtraDataList.cpp:16251
namespace ns_ExtraDataList_GetInteraction {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(NiRefObject* incoming) {
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct ExtraHolder {
    uint8_t unk00[0x18];
    NiRefObject** current;
    uint8_t unk20[8];
    uint32_t count;
};

class ExtraDataList;
extern BSSpinLock ExtraInteraction_Lock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
ExtraHolder* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

// Copies the current object from the list's 0xa9 extra data into out, under the global lock.
void ExtraDataList_GetInteraction(ExtraDataList* list, NiObjectPointer* arspOut) {
    BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
    ExtraHolder* holder = ExtraDataList_GetExtraData(list, 0xa9);
    if (holder && holder->count) {
        *arspOut = *holder->current;
    }
    uint32_t count = ExtraInteraction_Lock.lockCount;
    if (count - 1 == 0) {
        ExtraInteraction_Lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&ExtraInteraction_Lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&ExtraInteraction_Lock.lockCount);
    }
}
}   // namespace ns_ExtraDataList_GetInteraction

// @f4 0x140099780  shared/extradata/ExtraDataList.cpp:16288
namespace ns_ExtraDataList_RevertInteraction {
extern "C" {
uint8_t* ExtraDataList_GetExtraData(void* form, uint8_t type);
void BSTArray_ForEach_lambda_aa2ddf94(void* entries, void*** entry);
}

// src: reasoned name
void AddEntryToTypedForm(void* form, void* apActor)
{
    uint8_t* typedForm = ExtraDataList_GetExtraData(form, 0xA9);
    if (apActor && typedForm) {
        void** entryRef = &apActor;
        BSTArray_ForEach_lambda_aa2ddf94(typedForm + 0x18, &entryRef);
    }
}
}   // namespace ns_ExtraDataList_RevertInteraction

// @f4 0x1400997c0  shared/extradata/ExtraDataList.cpp:16307
namespace ns_ExtraDataList_AddInteraction {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock ExtraInteraction_Lock;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

struct Value
{
    void* ptr;
};

struct BSExtraData
{
    char pad00[0x18];
    char value[0x18];       // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void AddInteraction(Value* value);
};

void BSTArray_Add_RefrInteraction(void* dst, Value* src) throw();
BSExtraData* ExtraInteraction_ctor(void* memory, Value* src) throw();
void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::AddInteraction(Value* arspInteraction)
{
    if (arspInteraction->ptr)
    {
        BSAutoLock guard(&ExtraInteraction_Lock);
        BSExtraData* extra = GetByType(0xa9);
        if (extra)
        {
            BSTArray_Add_RefrInteraction(extra->value, arspInteraction);
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
            extra = memory ? ExtraInteraction_ctor(memory, arspInteraction) : 0;
            ExtraDataList_AddExtra(this, extra);
        }
    }
}
}   // namespace ns_ExtraDataList_AddInteraction

// @f4 0x140099a60  shared/extradata/ExtraDataList.cpp:16354
namespace ns_ExtraDataList_CreatePowerArmorExtraData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
struct ObjectRefHandle
{
    uint32_t id;

    ObjectRefHandle& operator=(const ObjectRefHandle& other) throw() { id = other.id; return *this; }
};

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;      // the null handle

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


class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void CreatePowerArmorExtraData();
};

// src: RTTI
class ExtraPowerArmor : public BSExtraData
{
public:
    ExtraPowerArmor() throw();

    ObjectRefHandle handle; // 0x18
    int32_t index;          // 0x1c
    uint64_t pArmorRace;     // 0x20
    bool flag28;            // 0x28
    bool flag29;            // 0x29
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::CreatePowerArmorExtraData()
{
    ScopedMemoryContext scope(0x5e);
    ExtraPowerArmor* extra = (ExtraPowerArmor*)GetByType(0xbb);
    if (extra)
    {
        extra->handle = BSUntypedPointerHandle_21_5_hNull;
        extra->index = -1;
        extra->pArmorRace = 0;
        extra->flag28 = false;
        extra->flag29 = true;
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
        ExtraDataList_AddExtra(this, memory ? new (memory) ExtraPowerArmor() : 0);
    }
}
}   // namespace ns_ExtraDataList_CreatePowerArmorExtraData

// @f4 0x140099b40  shared/extradata/ExtraDataList.cpp:16374
namespace ns_ExtraDataList_DestroyPowerArmorExtraData {
class ExtraDataList;

bool ExtraDataList_RemoveExtra_uchar(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPowerArmor type and the extra-data removal (ExtraDataList_RemoveExtra_uchar takes the write lock and unlinks the record).
bool RemovePowerArmorExtraData(ExtraDataList* list)
{
    const unsigned char powerArmorType = 0xbb;
    return ExtraDataList_RemoveExtra_uchar(list, powerArmorType);
}
}   // namespace ns_ExtraDataList_DestroyPowerArmorExtraData

// @f4 0x140099b50  shared/extradata/ExtraDataList.cpp:16403
namespace ns_ExtraDataList_SetPowerArmorHandle {
class ExtraDataList;
// Looks the entry up by key.  src: reasoned name
extern "C" void* ExtraDataList_GetExtraData(void* aSelf, unsigned char aKey);

// The map entry.  src: reasoned name
struct Entry
{
    char pad000[0x18];
    int m_i18;  // 0x18
};

// Stores the value in the entry for key 0xbb.
// src: reasoned name
bool ExtraDataList_SetPowerArmorHandle(ExtraDataList* self, int* arPowerArmorFurnitureHandle)
{
    bool result = false;
    Entry* entry = (Entry*)ExtraDataList_GetExtraData(self, 0xbb);
    if (entry != NULL)
    {
        entry->m_i18 = *arPowerArmorFurnitureHandle;
        result = true;
    }
    return result;
}
}   // namespace ns_ExtraDataList_SetPowerArmorHandle

// @f4 0x140099b90  shared/extradata/ExtraDataList.cpp:16382
namespace ns_ExtraDataList_GetPowerArmorHandle {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* self, uint8_t c);
extern "C" int BSUntypedPointerHandle_21_5_hNull;

struct Result
{
    uint8_t m_auGap00[0x18];
    int32_t m_iField18;   // 0x18
};

bool ExtraDataList_GetPowerArmorHandle(void* self, int* arPowerArmorFurnitureHandle)
{
    Result* p = (Result*)ExtraDataList_GetExtraData(self, 0xbb);
    bool ok = false;
    if (p)
    {
        *arPowerArmorFurnitureHandle = p->m_iField18;
        ok = true;
    }
    else
    {
        *arPowerArmorFurnitureHandle = BSUntypedPointerHandle_21_5_hNull;
    }
    return ok;
}
}   // namespace ns_ExtraDataList_GetPowerArmorHandle

// @f4 0x140099bd0  shared/extradata/ExtraDataList.cpp:16437
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
void ExtraDataList_SetPowerArmorCollisionGroup(void* self, uint32_t v)
{
    void* p = ExtraDataList_GetExtraData(self, 0xbb);
    if (p) *(uint32_t*)((char*)p + 0x1c) = v;
}

// @f4 0x140099c00  shared/extradata/ExtraDataList.cpp:16420
namespace ns_ExtraDataList_GetPowerArmorCollisionGroup {
class ExtraDataList;
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
bool ExtraDataList_GetPowerArmorCollisionGroup(void* self, uint32_t* arArmorCollisionGroup)
{
    void* p = ExtraDataList_GetExtraData(self, 0xbb);
    if (p) { *arArmorCollisionGroup = *(uint32_t*)((char*)p + 0x1c); return true; }
    return false;
}
}   // namespace ns_ExtraDataList_GetPowerArmorCollisionGroup

// @f4 0x140099c30  shared/extradata/ExtraDataList.cpp:16466
namespace ns_ExtraDataList_SetPowerArmorRace {
class ExtraDataList;
class TESRace;
extern "C" { void* ExtraDataList_GetExtraData(void* a1, uint8_t type); }
void ExtraDataList_SetPowerArmorRace(ExtraDataList* self, TESRace* pRace)
{
    void* p = ExtraDataList_GetExtraData(self, 0xbb);
    if (p) *(void**)((char*)p + 0x20) = pRace;
}
}   // namespace ns_ExtraDataList_SetPowerArmorRace

// @f4 0x140099c60  shared/extradata/ExtraDataList.cpp:16450
namespace ns_ExtraDataList_GetPowerArmorRace {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void* ExtraDataList_GetPowerArmorRace(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) return *(void**)((char*)r + 0x20);
    return nullptr;
}
}   // namespace ns_ExtraDataList_GetPowerArmorRace

// @f4 0x140099c90  shared/extradata/ExtraDataList.cpp:16478
namespace ns_ExtraDataList_GetPowerArmorState {
class ExtraDataList;
struct Found
{
    unsigned char pad28[0x28];
    int8_t kind;              // 0x28
};

extern "C" Found* ExtraDataList_GetExtraData(void* owner, uint8_t kind);

extern "C" int8_t ExtraDataList_GetPowerArmorState(void* owner)
{
    Found* found = ExtraDataList_GetExtraData(owner, 0xbb);
    int v = 7;
    if (found != 0)
        v = found->kind;
    return (int8_t)v;
}
}   // namespace ns_ExtraDataList_GetPowerArmorState

// @f4 0x140099cc0  shared/extradata/ExtraDataList.cpp:16487
namespace ns_ExtraDataList_SetPowerArmorState {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void ExtraDataList_SetPowerArmorState(ExtraDataList* a, char acNewState)
{
    uint8_t t = acNewState;
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) *(uint8_t*)((char*)r + 0x28) = t;
}
}   // namespace ns_ExtraDataList_SetPowerArmorState

// @f4 0x140099cf0  shared/extradata/ExtraDataList.cpp:16499
namespace ns_ExtraDataList_GetCanExitPowerArmor {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
uint8_t ExtraDataList_GetCanExitPowerArmor(void* a)
{
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) return *(uint8_t*)((char*)r + 0x29);
    return 1;
}
}   // namespace ns_ExtraDataList_GetCanExitPowerArmor

// @f4 0x140099d20  shared/extradata/ExtraDataList.cpp:16508
namespace ns_ExtraDataList_SetCanExitPowerArmor {
class ExtraDataList;
extern "C" void* ExtraDataList_GetExtraData(void* a, uint8_t tag);
void ExtraDataList_SetCanExitPowerArmor(ExtraDataList* a, bool abCanExit)
{
    uint8_t t = abCanExit;
    void* r = ExtraDataList_GetExtraData(a, 0xbb);
    if (r) *(uint8_t*)((char*)r + 0x29) = t;
}
}   // namespace ns_ExtraDataList_SetCanExitPowerArmor

// @f4 0x140099d50  shared/extradata/ExtraDataList.cpp:16522
namespace ns_ExtraDataList_SetWater {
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

class BGSWaterUpdateI
{
public:
    virtual void* DeleteThis(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* p) throw()
    {
        T* old = object;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }
    T* object;
};


// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
    ExtraWaterData(BGSWaterUpdateI* water) throw();

    NiPointer<BGSWaterUpdateI> ref;   // 0x18
    void* block;                                    // 0x20
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
public:
    void SetWater(BGSWaterUpdateI* water);
};

void ExtraDataList_AddExtra(ExtraDataList* list, BSExtraData* extra) throw();

void ExtraDataList::SetWater(BGSWaterUpdateI* apWater)
{
    ScopedMemoryContext scope(0x5e);
    ExtraWaterData* extra = (ExtraWaterData*)GetByType(0xaa);
    if (extra)
    {
        extra->ref = apWater;
    }
    else if (apWater)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraWaterData(0) : 0;
        extra->ref = apWater;
        ExtraDataList_AddExtra(this, extra);
    }
}
}   // namespace ns_ExtraDataList_SetWater
