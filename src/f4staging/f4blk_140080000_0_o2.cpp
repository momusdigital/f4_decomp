// src/f4staging/f4blk_140080000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140080040
namespace f4m_140080040 {
struct CachedForm;
extern int32_t DAT_1458d0620;
extern __declspec(thread) int32_t DAT_146a8c010;
extern __declspec(thread) CachedForm* DAT_146a8c018;
extern __declspec(thread) unsigned char DAT_146a8c020[0x6b0];

void FUN_140080040(CachedForm* form)
{
    ++DAT_1458d0620;
    ++DAT_146a8c010;
    CachedForm*& cachedForm = DAT_146a8c018;
    if (form == cachedForm)
    {
        memset(DAT_146a8c020, 0, sizeof(DAT_146a8c020));
        cachedForm = 0;
    }
}
}   // namespace f4m_140080040

// @f4 0x1400800a0
namespace f4m_1400800a0 {
typedef unsigned int code_t(...);


extern __declspec(thread) uint32_t DAT_146a8c010;
extern __declspec(thread) int64_t DAT_146a8c018;
extern __declspec(thread) unsigned int DAT_146a8c020;
extern uint32_t DAT_1458d0620;

void FUN_1400800a0(void)
{
  int i2;
  
  i2 = (uint32_t)(DAT_1458d0620);
  if (DAT_146a8c010 != DAT_1458d0620) {
    DAT_146a8c018 = 0;
    memset((void *)((int64_t)&DAT_146a8c020),0,1712);
    DAT_146a8c010 = i2;
  }
  return;
}
}   // namespace f4m_1400800a0

// @f4 0x140080410
namespace f4m_140080410 {
struct ExtraData
{
    const void* vtable;
    ExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct ExtraDataRecords
{
    ExtraData* head;
    ExtraData** tail;
    uint8_t* presenceBits;
};

void FUN_14007fdc0(ExtraDataRecords* records, uint8_t type);

ExtraData* FUN_140080410(ExtraDataRecords* records, ExtraData* record)
{
    ExtraData* first = records->head;
    if (first)
    {
        const uint32_t type = record->type;
        switch (type)
        {
        case 0x0b:
        case 0x0d:
        case 0x2b:
            record->next = first;
            records->head = record;
            FUN_14007fdc0(records, record->type);
            return record;
        }
    }

    *records->tail = record;
    records->tail = &record->next;
    record->next = 0;
    FUN_14007fdc0(records, record->type);
    return record;
}
}   // namespace f4m_140080410

// @f4 0x140080480
namespace f4m_140080480 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
uint64_t FUN_140080530(uint64_t, uint64_t);

void FUN_140080480(uint64_t argument1,int64_t argument2,char argument3)



{

  uint64_t *value1;

  

  if (((argument2 != 0) &&

      (value1 = (uint64_t *)FUN_140080530((uint64_t)(argument1),(uint64_t)(*(uint8_t *)(argument2 + 0x12))),

      value1 != (uint64_t *)0x0)) && (argument3 != '\0')) {

    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(1));

  }

  return;

}
}   // namespace f4m_140080480

// @f4 0x1400804c0
namespace f4m_1400804c0 {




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
}   // namespace f4m_1400804c0

// @f4 0x140080530
namespace f4m_140080530 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct ExtraRecord
{
    void* vtable;
    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;
};

struct ExtraData
{
    ExtraRecord* head;
    ExtraRecord** tailLink;
    uint8_t* presence;

    void ClearType(uint8_t type)
    {
        uint8_t* group = presence;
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

    ExtraRecord* FUN_140080530(uint8_t type);
};

ExtraRecord* ExtraData::FUN_140080530(uint8_t type)
{
    AllocationContext context;
    context.Enter(0x5e);
    ExtraRecord* removed = 0;
    ExtraRecord** link = &head;
    for (ExtraRecord* record = *link; record && !removed; record = *link)
    {
        if (record->type == type)
        {
            if (&record->next == tailLink)
            {
                tailLink = link;
            }
            *link = record->next;
            removed = record;
            record->next = 0;
            ClearType(type);
        }
        else
        {
            link = &record->next;
        }
    }
    context.Leave();
    return removed;
}
}   // namespace f4m_140080530

// @f4 0x140080600
namespace f4m_140080600 {
extern "C" {
void FUN_140080530(void* owner, uint32_t type);
void FUN_14007fdc0(void* list, uint32_t type);
}

// src: reasoned name
void InsertNodeByType(void* owner, uint8_t* node, void** list)
{
    if (node) {
        if (list) {
            FUN_140080530(owner, node[0x12]);

            void* head = list[0];
            if (head) {
                const uint32_t type = node[0x12];
                if (((type - 0x0B) & 0xFFFFFFDDu) == 0 && type != 0x2D) {
                    *reinterpret_cast<void**>(node + 8) = head;
                    list[0] = node;
                    FUN_14007fdc0(list, node[0x12]);
                    return;
                }
            }

            *static_cast<void**>(list[1]) = node;
            void** next = reinterpret_cast<void**>(node + 8);
            list[1] = next;
            *next = 0;
            FUN_14007fdc0(list, node[0x12]);
        }
    }
}
}   // namespace f4m_140080600

// @f4 0x140080680
namespace f4m_140080680 {
struct ExtraListNode {
    virtual ~ExtraListNode() {}
    ExtraListNode* next;
    uint16_t unk10;
    uint8_t type;
};

struct ExtraListHolder {
    ExtraListNode* head;
    char pad08[8];
    uint8_t* bits;
};

ExtraListNode* FUN_140080680(ExtraListHolder* self, uint8_t type)
{
    uint8_t* bits = self->bits;
    ExtraListNode* found = nullptr;
    uint8_t wanted = type;
    ExtraListHolder* holder = self;
    if (!bits) return found;
    uint32_t idx = type;
    uint32_t byte = idx >> 3;
    if (byte >= 0x1b) return found;
    bool present = (bits[byte] & (1u << (idx & 7))) != 0;
    bool* p = &present;
    if (!*p) return found;
    ExtraListNode* node = holder->head;
    for (; node; node = node->next) {
        if (found) break;
        if (node->type == wanted) found = node;
    }
    return found;
}
}   // namespace f4m_140080680

// @f4 0x1400806e0
namespace f4m_1400806e0 {
struct ListNode {
    char pad08[8];
    ListNode* next;
};

struct ListHolder {
    ListNode* head;
};

uint32_t FUN_1400806e0(ListHolder* self)
{
    ListNode* p = self->head;
    uint32_t n = 0;
    while (p) {
        p = p->next;
        n++;
    }
    return n;
}
}   // namespace f4m_1400806e0

// @f4 0x140080710
namespace f4m_140080710 {
struct BitSet {
    char pad10[0x10];
    uint8_t* data;
};

bool FUN_140080710(BitSet* self, uint8_t index)
{
    uint8_t* d = self->data;
    bool result = false;
    if (d) {
        uint32_t byte = index >> 3;
        if (byte < 0x1b)
            result = (d[byte] & (1u << (index & 7))) != 0;
    }
    return result;
}
}   // namespace f4m_140080710

// @f4 0x140080750
namespace f4m_140080750 {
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
}   // namespace f4m_140080750

// @f4 0x140080790
namespace f4m_140080790 {
struct List_140080790;
struct Record_140080790
{
    unsigned __int64 field00;
    List_140080790* first;
};
extern void FUN_140080160(void* list, bool destroyElements);

// src: reasoned - clears the embedded list while destroying its elements.
void ClearEmbeddedList(Record_140080790* record)
{
    FUN_140080160(&record->first, true);
}
}   // namespace f4m_140080790

// @f4 0x1400807b0
namespace f4m_1400807b0 {
uint8_t FUN_1400807b0(int64_t argument1)



{

  uint8_t value1;

  

  value1 = 1;

  if (argument1 != 0) {

    switch(*(uint8_t *)(argument1 + 0x12)) {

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
}   // namespace f4m_1400807b0
